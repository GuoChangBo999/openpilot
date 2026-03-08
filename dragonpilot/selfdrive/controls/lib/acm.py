import time
import numpy as np
from cereal import log
from openpilot.common.swaglog import cloudlog

# 匯入 Openpilot 原廠 MPC (模型預測控制) 相關的安全距離與參數計算公式
from openpilot.selfdrive.controls.lib.longitudinal_mpc_lib.long_mpc import (
  COMFORT_BRAKE, STOP_DISTANCE, get_safe_obstacle_distance,
  get_stopped_equivalence_factor, get_T_FOLLOW
)

# =========================================================
# ACM (Active Coasting Management) 主動滑行管理系統 - 參數設定區
# =========================================================

# --- 滑行速度容許範圍 ---
SPEED_OFFSET_MIN_KPH = 1.0             # 低於巡航速度多少時允許滑行 (km/h)
SPEED_OFFSET_MAX_FLAT_KPH = 15.0       # 平地時，允許超過巡航速度的最大滑行容許值 (km/h)
SPEED_OFFSET_MAX_DOWNHILL_KPH = 5.0    # 下坡時，允許超過巡航速度的最大滑行容許值 (較為保守) (km/h)

# --- 坡度判斷門檻 ---
PITCH_UPHILL_THRESHOLD = 0.015         # 判斷為上坡的門檻值 (超過此值不啟用滑行)
PITCH_DOWNHILL_THRESHOLD = -0.030      # 判斷為下坡的門檻值 (低於此值套用下坡限速)

# --- TTC (Time To Collision) 碰撞時間設定 ---
TTC_BP = [10., 30.]                    # 速度參考點 (m/s)
TTC_V  = [2.0, 3.0]                    # 對應的 TTC 門檻值 (秒)。速度越快，要求的安全碰撞時間越長

# --- 緊急狀況解除滑行設定 ---
EMERGENCY_TTC = 2.0                    # 緊急碰撞時間門檻 (秒)，低於此值立即交還煞車控制權
EMERGENCY_RELATIVE_SPEED = 10.0        # 緊急相對速度 (m/s)，若本車比前車快超過此值，立即解除滑行
EMERGENCY_DECEL_THRESHOLD = -1.5       # 緊急減速度門檻 (m/s²)，若原廠 MPC 要求大於此煞車力道，ACM 立即退出

# --- 系統冷卻與安全距離設定 ---
LEAD_COOLDOWN_TIME = 0.5               # 偵測到前車後的冷卻時間 (秒)，避免系統頻繁切換
SPEED_BP = [0., 10., 20., 30.]         # 速度參考點 (m/s)
MIN_DIST_V = [5., 10., 15., 20.]       # 對應的最短安全距離 (公尺)，低於此距離可能觸發緊急介入

# --- Soft Hold (柔和跟車/滑行介入) 設定 ---
SOFT_HOLD_ACCEL = -0.00                # 柔和跟車時的目標加速度 (0.0 代表純滑行不給油)
SOFT_HOLD_RANGE_MIN = 0.76             # 觸發 Soft Hold 的最小距離比例 (實際距離/安全距離)
SOFT_HOLD_RANGE_MAX = 1.00             # 觸發 Soft Hold 的最大距離比例 (超過此比例代表距離夠遠，不干預)

SOFT_HOLD_ENABLE_KPH = 60.0            # 車速高於此值時，允許啟用 Soft Hold (km/h)
SOFT_HOLD_DISABLE_KPH = 50.0           # 車速低於此值時，禁用 Soft Hold (km/h)
SOFT_HOLD_EXCEPTION_LEAD_KPH = 10.0    # 例外情況：若前車速度極慢(低於10km/h)，無視上述車速限制強制作動

# --- Soft Stop (柔和煞停) 設定 ---
SOFT_STOP_SPEED_MAX = 5.0              # 車速低於此值 (5 m/s = 18 km/h) 時，啟用柔和煞停邏輯
SOFT_STOP_MAX_DECEL = -1.35            # 柔和煞停時，將最大煞車力道限制於此數值 (m/s²)，避免頓挫
SOFT_STOP_RANGE_CRITICAL = 0.50        # 距離極度逼近的危險比例值 (低於 50% 安全距離則取消防護)


class ACM:
  def __init__(self):
    # 系統基礎狀態
    self.enabled = False                  # 總開關
    self._is_in_coast_window = False      # 是否處於允許滑行的速度區間
    self._has_lead = False                # 前方是否有車
    self._active_prev = False             # 前一個運算週期的作動狀態
    self._last_lead_time = 0.0            # 最後一次偵測到前車的時間點

    self.active = False                   # 當前 ACM 是否作動中
    self.just_disabled = False            # 是否剛剛才解除作動

    self.current_ttc_threshold = 3.0      # 當前動態計算的 TTC 門檻
    self.current_pitch = 0.0              # 當前車輛坡度
    self.current_max_offset = 0.0         # 當前允許的超速滑行寬容值

    self._soft_hold_allowed_speed = False # 當前車速是否允許 Soft Hold
    self.personality = log.LongitudinalPersonality.standard # 駕駛風格 (標準/積極/悠哉)
    self._dtsc_is_active = False          # 記錄 DTSC 是否作動中

    # [平滑過濾器核心] EMA (指數移動平均) 因子，用於消除「拉橡皮筋」的頓挫感
    # 1.0 代表完全由原廠 MPC 控制，0.0 代表完全由 ACM 控制滑行
    self._soft_hold_factor = 1.0

  def _check_emergency_conditions(self, lead, v_ego, current_time):
    """檢查是否發生需要立即中斷滑行的緊急狀況"""
    if not lead or not lead.status:
      return False

    self.lead_ttc = lead.dRel / max(v_ego, 0.1) # 計算碰撞時間 (距離 / 相對速度)
    relative_speed = v_ego - lead.vLead         # 計算本車與前車的速差

    # 根據當前車速計算應該保持的最短絕對距離
    min_dist_for_speed = np.interp(v_ego, SPEED_BP, MIN_DIST_V)

    # 觸發條件：距離太近，且 (快撞上了 OR 追近速度太快)
    if lead.dRel < min_dist_for_speed and (
        self.lead_ttc < EMERGENCY_TTC or
        relative_speed > EMERGENCY_RELATIVE_SPEED):

      self._last_lead_time = current_time
      if self.active:
        cloudlog.warning(f"ACM emergency disable: dRel={lead.dRel:.1f}m, TTC={self.lead_ttc:.1f}s")
      return True

    return False

  def _update_lead_status(self, lead, v_ego, current_time):
    """更新前車狀態與動態 TTC 門檻"""
    if lead and lead.status:
      self.lead_ttc = lead.dRel / max(v_ego, 0.1)
      self.current_ttc_threshold = np.interp(v_ego, TTC_BP, TTC_V) # 依車速動態決定安全的 TTC

      # 如果預期碰撞時間小於安全門檻，標記為「有前車威脅」
      if self.lead_ttc < self.current_ttc_threshold:
        self._has_lead = True
        self._last_lead_time = current_time
      else:
        self._has_lead = False
    else:
      self._has_lead = False
      self.lead_ttc = float('inf')

  def _check_cooldown(self, current_time):
    """檢查是否仍在前車消失後的冷卻時間內"""
    time_since_lead = current_time - self._last_lead_time
    return time_since_lead < LEAD_COOLDOWN_TIME

  def _should_activate(self, user_ctrl_lon, v_ego, v_cruise, in_cooldown, pitch, dtsc_is_active):
    """判斷 ACM 是否應該啟動的核心邏輯"""

    # 如果 DTSC (動態轉向速度控制) 正在作動，禁止 ACM 滑行，避免彎中失去循跡性
    if dtsc_is_active:
        self._is_in_coast_window = False
        return False

    # 上坡時不滑行，交給原廠 MPC 補油門防溜車
    if pitch > PITCH_UPHILL_THRESHOLD:
        self._is_in_coast_window = False
        return False

    # 判斷是下坡還是平地，套用不同的超速寬容值
    if pitch < PITCH_DOWNHILL_THRESHOLD:
        self.current_max_offset = SPEED_OFFSET_MAX_DOWNHILL_KPH
    else:
        self.current_max_offset = SPEED_OFFSET_MAX_FLAT_KPH

    # 計算滑行允許的速度區間
    lower_bound = v_cruise - (SPEED_OFFSET_MIN_KPH / 3.6)
    upper_bound = v_cruise + (self.current_max_offset / 3.6)

    # 檢查當前車速是否落在允許滑行的範圍內
    self._is_in_coast_window = lower_bound < v_ego < upper_bound

    # 啟動條件：使用者未踩油門/煞車 + 沒有具威脅的前車 + 不在冷卻期 + 速度在範圍內
    return (not user_ctrl_lon and
            not self._has_lead and
            not in_cooldown and
            self._is_in_coast_window)

  def update_states(self, cc, rs, user_ctrl_lon, v_ego, v_cruise, personality=log.LongitudinalPersonality.standard, dtsc_is_active=False):
    """每回合由 Planner 呼叫的主更新函數"""
    self.personality = personality
    self._dtsc_is_active = dtsc_is_active # [新增] 記錄 DTSC 狀態供後續防護使用

    # 系統未啟用或感測器資料不全時，強制關閉
    if not self.enabled or len(cc.orientationNED) != 3:
      self.active = False
      return

    self.current_pitch = cc.orientationNED[1] # 取得車輛俯仰角(坡度)
    current_time = time.monotonic()
    lead = rs.leadOne

    # 1. 檢查緊急狀況
    if self._check_emergency_conditions(lead, v_ego, current_time):
      self.active = False
      self._active_prev = self.active
      return

    # 2. 更新前車狀態與冷卻時間
    self._update_lead_status(lead, v_ego, current_time)
    in_cooldown = self._check_cooldown(current_time)

    # 3. 判斷本回合是否啟動 ACM
    self.active = self._should_activate(user_ctrl_lon, v_ego, v_cruise, in_cooldown, self.current_pitch, dtsc_is_active)

    # 4. 狀態改變時的 Log 記錄
    self.just_disabled = self._active_prev and not self.active
    if self.active and not self._active_prev:
      pitch_deg = self.current_pitch * 57.2958
      cloudlog.info(f"ACM ON: v={v_ego*3.6:.0f}, pitch={pitch_deg:.1f}deg, Max+{self.current_max_offset:.0f}kph")
    elif self.just_disabled:
      cloudlog.info("ACM OFF")

    self._active_prev = self.active

  def _apply_soft_hold(self, a_desired_trajectory, v_ego, lead, t_follow):
    """處理跟車時的柔和介入 (Soft Hold) 以及低速柔和煞停 (Soft Stop)"""
    target_factor = 1.0   # 預設完全由原廠 MPC 控制 (1.0)
    ratio = 10.0          # 預設距離極遠

    if lead is not None and lead.status:
        # 只有在平地或下坡才允許 Soft Hold (上坡需防溜車)
        if self.current_pitch <= PITCH_UPHILL_THRESHOLD:

            # 計算 MPC 認定的安全距離，以及實際的前車距離
            desired_dist = get_safe_obstacle_distance(v_ego, t_follow)
            lead_obstacle_dist = lead.dRel + get_stopped_equivalence_factor(lead.vLead)

            # 計算距離比例 (實際距離 / 安全距離)
            if desired_dist < 0.1:
                ratio = 10.0
            else:
                ratio = lead_obstacle_dist / desired_dist

            v_ego_kph = v_ego * 3.6

            # 判斷車速是否滿足 Soft Hold 的啟動條件 (具備滯後區間防頻繁切換)
            if v_ego_kph > SOFT_HOLD_ENABLE_KPH:
                self._soft_hold_allowed_speed = True
            elif v_ego_kph < SOFT_HOLD_DISABLE_KPH:
                self._soft_hold_allowed_speed = False

            # 前車速度極慢的例外處理
            lead_v_kph = lead.vLead * 3.6
            is_exception = lead_v_kph < SOFT_HOLD_EXCEPTION_LEAD_KPH

            run_soft_hold = self._soft_hold_allowed_speed or is_exception

            distance_factor = 1.0 # 預設不干預

            if run_soft_hold:
                # [核心邏輯] 如果距離比例落入設定的區間內，請求 ACM 介入 (設為 0.0)
                if SOFT_HOLD_RANGE_MIN < ratio < SOFT_HOLD_RANGE_MAX:
                    distance_factor = 0.0

            # 考慮前車相對速度：如果前車正在加速遠離 (vRel 為正或大於 -0.5)，強制交還給 MPC 補油門
            v_rel_factor = np.interp(lead.vRel, [-2.5, -0.5], [0.0, 1.0])

            # 綜合距離與速差，取較保守(較接近 1.0 原廠控制)的決定
            target_factor = max(distance_factor, v_rel_factor)

    # =========================================================================
    # EMA 平滑過濾器 (Exponential Moving Average) - 徹底消除拉橡皮筋的頓挫感
    # =========================================================================
    # 當目標是退出版(>目前狀態)，代表需要補油門，alpha 給小一點(0.10)，讓釋放更和緩
    # 當目標是介入滑行(<目前狀態)，代表需要收油門，alpha 給大一點(0.20)，反應較快
    if target_factor > self._soft_hold_factor:
        alpha = 0.10
    else:
        alpha = 0.20

    # 計算本回合的平滑因子
    self._soft_hold_factor = (1.0 - alpha) * self._soft_hold_factor + alpha * target_factor

    # 如果平滑因子小於 0.99 (代表 ACM 正在介入中)
    if self._soft_hold_factor < 0.99:
        # 動態計算混合後的加速度限制 (MPC 原始輸出 與 純滑行 之間的平滑過渡)
        dynamic_limit = np.maximum(a_desired_trajectory, 0.0) * self._soft_hold_factor + SOFT_HOLD_ACCEL * (1.0 - self._soft_hold_factor)
        # 限制目標加速度，達到柔和滑行的效果
        a_desired_trajectory = np.minimum(a_desired_trajectory, dynamic_limit)

    # =========================================================================
    # Soft Stop 邏輯 (低速柔和煞停) - 已修正融合 v23 防頓挫與 v22 安全檢查
    # =========================================================================
    if lead is not None and lead.status:
        # 條件 1：車速低於 5m/s (18km/h) 且 車距大於 50% 安全距離 (排除極度逼近狀況)
        if (0.1 < v_ego < SOFT_STOP_SPEED_MAX) and (ratio > SOFT_STOP_RANGE_CRITICAL):
            # 條件 2 (v22 安全防護)：確認前車沒有極端急煞 (相對速度大於 -2.0 m/s)
            # 若前車急煞 (vRel <= -2.0)，跳過防護交還給 MPC 緊急重煞
            if lead.vRel > -2.0:
                # [核心修正] 套用 v23 邏輯：強制將大於 -1.35 的過度煞車力道，封頂限制在 -1.35。
                # np.maximum 取最大值。由於煞車是負數，若原廠 MPC 給出 -2.0，
                # np.maximum(-2.0, -1.35) 會輸出 -1.35，藉此達到削弱煞車力道、防止頓挫的目的。
                a_desired_trajectory = np.maximum(a_desired_trajectory, SOFT_STOP_MAX_DECEL)

    return a_desired_trajectory

  def update_a_desired_trajectory(self, a_desired_trajectory, v_ego=0.0, lead=None, t_follow=None):
    """修改最終的期望加速度軌跡"""

    # [核心修正] 完美互斥機制：如果 DTSC 正在作動，ACM 徹底放手不干預任何軌跡修改，
    # 確保不會因為 Soft Stop 的防頓挫邏輯而削弱過彎煞車或前車防碰撞的煞車力道。
    if getattr(self, '_dtsc_is_active', False):
        return a_desired_trajectory

    traj = a_desired_trajectory

    if self.active:
      min_accel = np.min(traj)

      # 若原廠 MPC 判定需要大於門檻的煞車力道，ACM 立即解除
      if min_accel < EMERGENCY_DECEL_THRESHOLD:
        cloudlog.warning(f"ACM aborting: MPC requested {min_accel:.2f} m/s² braking")
        self.active = False
      else:
        # [優化] 在沒有前車時，過濾掉原廠微小的引擎煞車 (-0.3 到 0 之間)，實現純淨滑行
        if not (lead is not None and lead.status):
          modified_trajectory = np.copy(traj)
          for i in range(len(modified_trajectory)):
            if -0.3 < modified_trajectory[i] < 0:
              modified_trajectory[i] = 0.0
          traj = modified_trajectory

    # 取得當前的安全跟車時間 (T_Follow)
    if t_follow is None:
        t_follow = get_T_FOLLOW(self.personality)

    # 進行 Soft Hold 軌跡處理
    traj = self._apply_soft_hold(traj, v_ego, lead, t_follow)

    return traj
