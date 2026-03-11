#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_7076046224563597474);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2006663364242511501);
void car_H_mod_fun(double *state, double *out_8132646840656410291);
void car_f_fun(double *state, double dt, double *out_4362289298882758021);
void car_F_fun(double *state, double dt, double *out_2551814038144053215);
void car_h_25(double *state, double *unused, double *out_6996184802263906044);
void car_H_25(double *state, double *unused, double *out_6064121554895697535);
void car_h_24(double *state, double *unused, double *out_5740938253354137933);
void car_H_24(double *state, double *unused, double *out_5807050712222335980);
void car_h_30(double *state, double *unused, double *out_6850664978043251073);
void car_H_30(double *state, double *unused, double *out_5465932177322237326);
void car_h_26(double *state, double *unused, double *out_6594405828005454898);
void car_H_26(double *state, double *unused, double *out_2322618236021641311);
void car_h_27(double *state, double *unused, double *out_7939694655165568479);
void car_H_27(double *state, double *unused, double *out_3760019295952032554);
void car_h_29(double *state, double *unused, double *out_474539682519226687);
void car_H_29(double *state, double *unused, double *out_2046656569082481521);
void car_h_28(double *state, double *unused, double *out_2938021387504722834);
void car_H_28(double *state, double *unused, double *out_4010286840647807772);
void car_h_31(double *state, double *unused, double *out_1643692674454635840);
void car_H_31(double *state, double *unused, double *out_6094767516772657963);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_mass(double x);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}