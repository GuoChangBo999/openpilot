"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""

from cereal import messaging, custom
from opendbc.car import structs
from openpilot.common.constants import CV
from openpilot.selfdrive.car.cruise import V_CRUISE_MAX

from dragonpilot.selfdrive.controls.lib.dynamic_personality.dynamic_follow import FollowDistanceController
from dragonpilot.selfdrive.controls.lib.dtsc import DTSC
from opendbc.car.interfaces import ACCEL_MIN

LongitudinalPlanSource = custom.LongitudinalPlanDP.LongitudinalPlanSource


class LongitudinalPlannerDP:
  def __init__(self, CP: structs.CarParams, mpc):
    self.dynamic_follow = FollowDistanceController()
    # self.acm = ACM()
    self.dtsc = DTSC() # 修正：統一正名為 dtsc
    self.source = LongitudinalPlanSource.cruise
    self.output_v_target = 0.0
    self.output_a_target = 0.0

  # dynamic_follow 根據車速調整跟車距離
  def get_t_follow(self, v_ego: float) -> float | None:
    if self.dynamic_follow.is_enabled():
      return self.dynamic_follow.get_follow_distance_multiplier(v_ego)
    return None

  def update(self, sm: messaging.SubMaster) -> None:
    # 刷新各模組
    # self.acm.update(sm, self.CP)
    self.dynamic_follow.update()

    # 使用範例 Smart Cruise Control
    # self.scc.update(sm, long_enabled, long_override, v_ego, a_ego, v_cruise)

  # LongitudinalPlannerDP 核心邏輯：收集各來源目標並選出最保守的縱向控制目標
  def update_targets(self, sm: messaging.SubMaster, v_ego: float, a_ego: float, v_cruise: float) -> tuple[float, float]:
    # 缺少的參數可以 從sm 拿取
    CS = sm['carState']
    CC = sm['carControl']

    self.dtsc.update(sm, v_ego, a_ego, v_cruise) # 修正：dtsc

    # 控制參考來源
    # output_v_target = 目標巡航速度
    # output_a_target = 目標加速度
    targets = {
      LongitudinalPlanSource.cruise: (v_cruise, a_ego),
      # LongitudinalPlanSource.acm: (self.acm.output_v_target, self.acm.output_a_target),
      LongitudinalPlanSource.dtsc: (self.dtsc.output_v_target, self.dtsc.output_a_target), # 修正：dtsc
      # 使用範例 Smart Cruise Control
      # LongitudinalPlanSource.sccVision: (self.scc.vision.output_v_target, self.scc.vision.output_a_target),
      # LongitudinalPlanSource.sccMap: (self.scc.map.output_v_target, self.scc.map.output_a_target),
    }

    # 選出最小的 target 來源
    self.source = min(targets, key=lambda k: targets[k][0])
    # 取出該 target 的速度與加速度
    self.output_v_target, self.output_a_target = targets[self.source]
    # 回傳結果
    return self.output_v_target, self.output_a_target
