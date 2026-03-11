#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2905270819770462568);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3985447515558546148);
void pose_H_mod_fun(double *state, double *out_6067696127253380901);
void pose_f_fun(double *state, double dt, double *out_1422399225774364142);
void pose_F_fun(double *state, double dt, double *out_7462322658772070429);
void pose_h_4(double *state, double *unused, double *out_693096552391114196);
void pose_H_4(double *state, double *unused, double *out_2793474048462431648);
void pose_h_10(double *state, double *unused, double *out_311028293544580148);
void pose_H_10(double *state, double *unused, double *out_910859474374309849);
void pose_h_13(double *state, double *unused, double *out_5358223288353405319);
void pose_H_13(double *state, double *unused, double *out_6005747873794764449);
void pose_h_14(double *state, double *unused, double *out_5283717050537290129);
void pose_H_14(double *state, double *unused, double *out_6756714904801916177);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}