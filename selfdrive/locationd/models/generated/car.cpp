#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double mass;

void set_mass(double x){ mass = x;}

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_7076046224563597474) {
   out_7076046224563597474[0] = delta_x[0] + nom_x[0];
   out_7076046224563597474[1] = delta_x[1] + nom_x[1];
   out_7076046224563597474[2] = delta_x[2] + nom_x[2];
   out_7076046224563597474[3] = delta_x[3] + nom_x[3];
   out_7076046224563597474[4] = delta_x[4] + nom_x[4];
   out_7076046224563597474[5] = delta_x[5] + nom_x[5];
   out_7076046224563597474[6] = delta_x[6] + nom_x[6];
   out_7076046224563597474[7] = delta_x[7] + nom_x[7];
   out_7076046224563597474[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2006663364242511501) {
   out_2006663364242511501[0] = -nom_x[0] + true_x[0];
   out_2006663364242511501[1] = -nom_x[1] + true_x[1];
   out_2006663364242511501[2] = -nom_x[2] + true_x[2];
   out_2006663364242511501[3] = -nom_x[3] + true_x[3];
   out_2006663364242511501[4] = -nom_x[4] + true_x[4];
   out_2006663364242511501[5] = -nom_x[5] + true_x[5];
   out_2006663364242511501[6] = -nom_x[6] + true_x[6];
   out_2006663364242511501[7] = -nom_x[7] + true_x[7];
   out_2006663364242511501[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_8132646840656410291) {
   out_8132646840656410291[0] = 1.0;
   out_8132646840656410291[1] = 0.0;
   out_8132646840656410291[2] = 0.0;
   out_8132646840656410291[3] = 0.0;
   out_8132646840656410291[4] = 0.0;
   out_8132646840656410291[5] = 0.0;
   out_8132646840656410291[6] = 0.0;
   out_8132646840656410291[7] = 0.0;
   out_8132646840656410291[8] = 0.0;
   out_8132646840656410291[9] = 0.0;
   out_8132646840656410291[10] = 1.0;
   out_8132646840656410291[11] = 0.0;
   out_8132646840656410291[12] = 0.0;
   out_8132646840656410291[13] = 0.0;
   out_8132646840656410291[14] = 0.0;
   out_8132646840656410291[15] = 0.0;
   out_8132646840656410291[16] = 0.0;
   out_8132646840656410291[17] = 0.0;
   out_8132646840656410291[18] = 0.0;
   out_8132646840656410291[19] = 0.0;
   out_8132646840656410291[20] = 1.0;
   out_8132646840656410291[21] = 0.0;
   out_8132646840656410291[22] = 0.0;
   out_8132646840656410291[23] = 0.0;
   out_8132646840656410291[24] = 0.0;
   out_8132646840656410291[25] = 0.0;
   out_8132646840656410291[26] = 0.0;
   out_8132646840656410291[27] = 0.0;
   out_8132646840656410291[28] = 0.0;
   out_8132646840656410291[29] = 0.0;
   out_8132646840656410291[30] = 1.0;
   out_8132646840656410291[31] = 0.0;
   out_8132646840656410291[32] = 0.0;
   out_8132646840656410291[33] = 0.0;
   out_8132646840656410291[34] = 0.0;
   out_8132646840656410291[35] = 0.0;
   out_8132646840656410291[36] = 0.0;
   out_8132646840656410291[37] = 0.0;
   out_8132646840656410291[38] = 0.0;
   out_8132646840656410291[39] = 0.0;
   out_8132646840656410291[40] = 1.0;
   out_8132646840656410291[41] = 0.0;
   out_8132646840656410291[42] = 0.0;
   out_8132646840656410291[43] = 0.0;
   out_8132646840656410291[44] = 0.0;
   out_8132646840656410291[45] = 0.0;
   out_8132646840656410291[46] = 0.0;
   out_8132646840656410291[47] = 0.0;
   out_8132646840656410291[48] = 0.0;
   out_8132646840656410291[49] = 0.0;
   out_8132646840656410291[50] = 1.0;
   out_8132646840656410291[51] = 0.0;
   out_8132646840656410291[52] = 0.0;
   out_8132646840656410291[53] = 0.0;
   out_8132646840656410291[54] = 0.0;
   out_8132646840656410291[55] = 0.0;
   out_8132646840656410291[56] = 0.0;
   out_8132646840656410291[57] = 0.0;
   out_8132646840656410291[58] = 0.0;
   out_8132646840656410291[59] = 0.0;
   out_8132646840656410291[60] = 1.0;
   out_8132646840656410291[61] = 0.0;
   out_8132646840656410291[62] = 0.0;
   out_8132646840656410291[63] = 0.0;
   out_8132646840656410291[64] = 0.0;
   out_8132646840656410291[65] = 0.0;
   out_8132646840656410291[66] = 0.0;
   out_8132646840656410291[67] = 0.0;
   out_8132646840656410291[68] = 0.0;
   out_8132646840656410291[69] = 0.0;
   out_8132646840656410291[70] = 1.0;
   out_8132646840656410291[71] = 0.0;
   out_8132646840656410291[72] = 0.0;
   out_8132646840656410291[73] = 0.0;
   out_8132646840656410291[74] = 0.0;
   out_8132646840656410291[75] = 0.0;
   out_8132646840656410291[76] = 0.0;
   out_8132646840656410291[77] = 0.0;
   out_8132646840656410291[78] = 0.0;
   out_8132646840656410291[79] = 0.0;
   out_8132646840656410291[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_4362289298882758021) {
   out_4362289298882758021[0] = state[0];
   out_4362289298882758021[1] = state[1];
   out_4362289298882758021[2] = state[2];
   out_4362289298882758021[3] = state[3];
   out_4362289298882758021[4] = state[4];
   out_4362289298882758021[5] = dt*((-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]))*state[6] - 9.8100000000000005*state[8] + stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*state[1]) + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*state[4])) + state[5];
   out_4362289298882758021[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_4362289298882758021[7] = state[7];
   out_4362289298882758021[8] = state[8];
}
void F_fun(double *state, double dt, double *out_2551814038144053215) {
   out_2551814038144053215[0] = 1;
   out_2551814038144053215[1] = 0;
   out_2551814038144053215[2] = 0;
   out_2551814038144053215[3] = 0;
   out_2551814038144053215[4] = 0;
   out_2551814038144053215[5] = 0;
   out_2551814038144053215[6] = 0;
   out_2551814038144053215[7] = 0;
   out_2551814038144053215[8] = 0;
   out_2551814038144053215[9] = 0;
   out_2551814038144053215[10] = 1;
   out_2551814038144053215[11] = 0;
   out_2551814038144053215[12] = 0;
   out_2551814038144053215[13] = 0;
   out_2551814038144053215[14] = 0;
   out_2551814038144053215[15] = 0;
   out_2551814038144053215[16] = 0;
   out_2551814038144053215[17] = 0;
   out_2551814038144053215[18] = 0;
   out_2551814038144053215[19] = 0;
   out_2551814038144053215[20] = 1;
   out_2551814038144053215[21] = 0;
   out_2551814038144053215[22] = 0;
   out_2551814038144053215[23] = 0;
   out_2551814038144053215[24] = 0;
   out_2551814038144053215[25] = 0;
   out_2551814038144053215[26] = 0;
   out_2551814038144053215[27] = 0;
   out_2551814038144053215[28] = 0;
   out_2551814038144053215[29] = 0;
   out_2551814038144053215[30] = 1;
   out_2551814038144053215[31] = 0;
   out_2551814038144053215[32] = 0;
   out_2551814038144053215[33] = 0;
   out_2551814038144053215[34] = 0;
   out_2551814038144053215[35] = 0;
   out_2551814038144053215[36] = 0;
   out_2551814038144053215[37] = 0;
   out_2551814038144053215[38] = 0;
   out_2551814038144053215[39] = 0;
   out_2551814038144053215[40] = 1;
   out_2551814038144053215[41] = 0;
   out_2551814038144053215[42] = 0;
   out_2551814038144053215[43] = 0;
   out_2551814038144053215[44] = 0;
   out_2551814038144053215[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/(mass*state[1]) + (-stiffness_front - stiffness_rear)*state[5]/(mass*state[4]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/(mass*state[4]));
   out_2551814038144053215[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*pow(state[1], 2));
   out_2551814038144053215[47] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_2551814038144053215[48] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_2551814038144053215[49] = dt*((-1 - (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*pow(state[4], 2)))*state[6] - (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*pow(state[4], 2)));
   out_2551814038144053215[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/(mass*state[4]) + 1;
   out_2551814038144053215[51] = dt*(-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]));
   out_2551814038144053215[52] = dt*stiffness_front*state[0]/(mass*state[1]);
   out_2551814038144053215[53] = -9.8100000000000005*dt;
   out_2551814038144053215[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_2551814038144053215[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_2551814038144053215[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2551814038144053215[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2551814038144053215[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_2551814038144053215[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_2551814038144053215[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_2551814038144053215[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2551814038144053215[62] = 0;
   out_2551814038144053215[63] = 0;
   out_2551814038144053215[64] = 0;
   out_2551814038144053215[65] = 0;
   out_2551814038144053215[66] = 0;
   out_2551814038144053215[67] = 0;
   out_2551814038144053215[68] = 0;
   out_2551814038144053215[69] = 0;
   out_2551814038144053215[70] = 1;
   out_2551814038144053215[71] = 0;
   out_2551814038144053215[72] = 0;
   out_2551814038144053215[73] = 0;
   out_2551814038144053215[74] = 0;
   out_2551814038144053215[75] = 0;
   out_2551814038144053215[76] = 0;
   out_2551814038144053215[77] = 0;
   out_2551814038144053215[78] = 0;
   out_2551814038144053215[79] = 0;
   out_2551814038144053215[80] = 1;
}
void h_25(double *state, double *unused, double *out_6996184802263906044) {
   out_6996184802263906044[0] = state[6];
}
void H_25(double *state, double *unused, double *out_6064121554895697535) {
   out_6064121554895697535[0] = 0;
   out_6064121554895697535[1] = 0;
   out_6064121554895697535[2] = 0;
   out_6064121554895697535[3] = 0;
   out_6064121554895697535[4] = 0;
   out_6064121554895697535[5] = 0;
   out_6064121554895697535[6] = 1;
   out_6064121554895697535[7] = 0;
   out_6064121554895697535[8] = 0;
}
void h_24(double *state, double *unused, double *out_5740938253354137933) {
   out_5740938253354137933[0] = state[4];
   out_5740938253354137933[1] = state[5];
}
void H_24(double *state, double *unused, double *out_5807050712222335980) {
   out_5807050712222335980[0] = 0;
   out_5807050712222335980[1] = 0;
   out_5807050712222335980[2] = 0;
   out_5807050712222335980[3] = 0;
   out_5807050712222335980[4] = 1;
   out_5807050712222335980[5] = 0;
   out_5807050712222335980[6] = 0;
   out_5807050712222335980[7] = 0;
   out_5807050712222335980[8] = 0;
   out_5807050712222335980[9] = 0;
   out_5807050712222335980[10] = 0;
   out_5807050712222335980[11] = 0;
   out_5807050712222335980[12] = 0;
   out_5807050712222335980[13] = 0;
   out_5807050712222335980[14] = 1;
   out_5807050712222335980[15] = 0;
   out_5807050712222335980[16] = 0;
   out_5807050712222335980[17] = 0;
}
void h_30(double *state, double *unused, double *out_6850664978043251073) {
   out_6850664978043251073[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5465932177322237326) {
   out_5465932177322237326[0] = 0;
   out_5465932177322237326[1] = 0;
   out_5465932177322237326[2] = 0;
   out_5465932177322237326[3] = 0;
   out_5465932177322237326[4] = 1;
   out_5465932177322237326[5] = 0;
   out_5465932177322237326[6] = 0;
   out_5465932177322237326[7] = 0;
   out_5465932177322237326[8] = 0;
}
void h_26(double *state, double *unused, double *out_6594405828005454898) {
   out_6594405828005454898[0] = state[7];
}
void H_26(double *state, double *unused, double *out_2322618236021641311) {
   out_2322618236021641311[0] = 0;
   out_2322618236021641311[1] = 0;
   out_2322618236021641311[2] = 0;
   out_2322618236021641311[3] = 0;
   out_2322618236021641311[4] = 0;
   out_2322618236021641311[5] = 0;
   out_2322618236021641311[6] = 0;
   out_2322618236021641311[7] = 1;
   out_2322618236021641311[8] = 0;
}
void h_27(double *state, double *unused, double *out_7939694655165568479) {
   out_7939694655165568479[0] = state[3];
}
void H_27(double *state, double *unused, double *out_3760019295952032554) {
   out_3760019295952032554[0] = 0;
   out_3760019295952032554[1] = 0;
   out_3760019295952032554[2] = 0;
   out_3760019295952032554[3] = 1;
   out_3760019295952032554[4] = 0;
   out_3760019295952032554[5] = 0;
   out_3760019295952032554[6] = 0;
   out_3760019295952032554[7] = 0;
   out_3760019295952032554[8] = 0;
}
void h_29(double *state, double *unused, double *out_474539682519226687) {
   out_474539682519226687[0] = state[1];
}
void H_29(double *state, double *unused, double *out_2046656569082481521) {
   out_2046656569082481521[0] = 0;
   out_2046656569082481521[1] = 1;
   out_2046656569082481521[2] = 0;
   out_2046656569082481521[3] = 0;
   out_2046656569082481521[4] = 0;
   out_2046656569082481521[5] = 0;
   out_2046656569082481521[6] = 0;
   out_2046656569082481521[7] = 0;
   out_2046656569082481521[8] = 0;
}
void h_28(double *state, double *unused, double *out_2938021387504722834) {
   out_2938021387504722834[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4010286840647807772) {
   out_4010286840647807772[0] = 1;
   out_4010286840647807772[1] = 0;
   out_4010286840647807772[2] = 0;
   out_4010286840647807772[3] = 0;
   out_4010286840647807772[4] = 0;
   out_4010286840647807772[5] = 0;
   out_4010286840647807772[6] = 0;
   out_4010286840647807772[7] = 0;
   out_4010286840647807772[8] = 0;
}
void h_31(double *state, double *unused, double *out_1643692674454635840) {
   out_1643692674454635840[0] = state[8];
}
void H_31(double *state, double *unused, double *out_6094767516772657963) {
   out_6094767516772657963[0] = 0;
   out_6094767516772657963[1] = 0;
   out_6094767516772657963[2] = 0;
   out_6094767516772657963[3] = 0;
   out_6094767516772657963[4] = 0;
   out_6094767516772657963[5] = 0;
   out_6094767516772657963[6] = 0;
   out_6094767516772657963[7] = 0;
   out_6094767516772657963[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_7076046224563597474) {
  err_fun(nom_x, delta_x, out_7076046224563597474);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2006663364242511501) {
  inv_err_fun(nom_x, true_x, out_2006663364242511501);
}
void car_H_mod_fun(double *state, double *out_8132646840656410291) {
  H_mod_fun(state, out_8132646840656410291);
}
void car_f_fun(double *state, double dt, double *out_4362289298882758021) {
  f_fun(state,  dt, out_4362289298882758021);
}
void car_F_fun(double *state, double dt, double *out_2551814038144053215) {
  F_fun(state,  dt, out_2551814038144053215);
}
void car_h_25(double *state, double *unused, double *out_6996184802263906044) {
  h_25(state, unused, out_6996184802263906044);
}
void car_H_25(double *state, double *unused, double *out_6064121554895697535) {
  H_25(state, unused, out_6064121554895697535);
}
void car_h_24(double *state, double *unused, double *out_5740938253354137933) {
  h_24(state, unused, out_5740938253354137933);
}
void car_H_24(double *state, double *unused, double *out_5807050712222335980) {
  H_24(state, unused, out_5807050712222335980);
}
void car_h_30(double *state, double *unused, double *out_6850664978043251073) {
  h_30(state, unused, out_6850664978043251073);
}
void car_H_30(double *state, double *unused, double *out_5465932177322237326) {
  H_30(state, unused, out_5465932177322237326);
}
void car_h_26(double *state, double *unused, double *out_6594405828005454898) {
  h_26(state, unused, out_6594405828005454898);
}
void car_H_26(double *state, double *unused, double *out_2322618236021641311) {
  H_26(state, unused, out_2322618236021641311);
}
void car_h_27(double *state, double *unused, double *out_7939694655165568479) {
  h_27(state, unused, out_7939694655165568479);
}
void car_H_27(double *state, double *unused, double *out_3760019295952032554) {
  H_27(state, unused, out_3760019295952032554);
}
void car_h_29(double *state, double *unused, double *out_474539682519226687) {
  h_29(state, unused, out_474539682519226687);
}
void car_H_29(double *state, double *unused, double *out_2046656569082481521) {
  H_29(state, unused, out_2046656569082481521);
}
void car_h_28(double *state, double *unused, double *out_2938021387504722834) {
  h_28(state, unused, out_2938021387504722834);
}
void car_H_28(double *state, double *unused, double *out_4010286840647807772) {
  H_28(state, unused, out_4010286840647807772);
}
void car_h_31(double *state, double *unused, double *out_1643692674454635840) {
  h_31(state, unused, out_1643692674454635840);
}
void car_H_31(double *state, double *unused, double *out_6094767516772657963) {
  H_31(state, unused, out_6094767516772657963);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_mass(double x) {
  set_mass(x);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "mass", car_set_mass },
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
