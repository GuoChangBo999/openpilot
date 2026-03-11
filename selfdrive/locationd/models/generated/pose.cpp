#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_2905270819770462568) {
   out_2905270819770462568[0] = delta_x[0] + nom_x[0];
   out_2905270819770462568[1] = delta_x[1] + nom_x[1];
   out_2905270819770462568[2] = delta_x[2] + nom_x[2];
   out_2905270819770462568[3] = delta_x[3] + nom_x[3];
   out_2905270819770462568[4] = delta_x[4] + nom_x[4];
   out_2905270819770462568[5] = delta_x[5] + nom_x[5];
   out_2905270819770462568[6] = delta_x[6] + nom_x[6];
   out_2905270819770462568[7] = delta_x[7] + nom_x[7];
   out_2905270819770462568[8] = delta_x[8] + nom_x[8];
   out_2905270819770462568[9] = delta_x[9] + nom_x[9];
   out_2905270819770462568[10] = delta_x[10] + nom_x[10];
   out_2905270819770462568[11] = delta_x[11] + nom_x[11];
   out_2905270819770462568[12] = delta_x[12] + nom_x[12];
   out_2905270819770462568[13] = delta_x[13] + nom_x[13];
   out_2905270819770462568[14] = delta_x[14] + nom_x[14];
   out_2905270819770462568[15] = delta_x[15] + nom_x[15];
   out_2905270819770462568[16] = delta_x[16] + nom_x[16];
   out_2905270819770462568[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3985447515558546148) {
   out_3985447515558546148[0] = -nom_x[0] + true_x[0];
   out_3985447515558546148[1] = -nom_x[1] + true_x[1];
   out_3985447515558546148[2] = -nom_x[2] + true_x[2];
   out_3985447515558546148[3] = -nom_x[3] + true_x[3];
   out_3985447515558546148[4] = -nom_x[4] + true_x[4];
   out_3985447515558546148[5] = -nom_x[5] + true_x[5];
   out_3985447515558546148[6] = -nom_x[6] + true_x[6];
   out_3985447515558546148[7] = -nom_x[7] + true_x[7];
   out_3985447515558546148[8] = -nom_x[8] + true_x[8];
   out_3985447515558546148[9] = -nom_x[9] + true_x[9];
   out_3985447515558546148[10] = -nom_x[10] + true_x[10];
   out_3985447515558546148[11] = -nom_x[11] + true_x[11];
   out_3985447515558546148[12] = -nom_x[12] + true_x[12];
   out_3985447515558546148[13] = -nom_x[13] + true_x[13];
   out_3985447515558546148[14] = -nom_x[14] + true_x[14];
   out_3985447515558546148[15] = -nom_x[15] + true_x[15];
   out_3985447515558546148[16] = -nom_x[16] + true_x[16];
   out_3985447515558546148[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6067696127253380901) {
   out_6067696127253380901[0] = 1.0;
   out_6067696127253380901[1] = 0.0;
   out_6067696127253380901[2] = 0.0;
   out_6067696127253380901[3] = 0.0;
   out_6067696127253380901[4] = 0.0;
   out_6067696127253380901[5] = 0.0;
   out_6067696127253380901[6] = 0.0;
   out_6067696127253380901[7] = 0.0;
   out_6067696127253380901[8] = 0.0;
   out_6067696127253380901[9] = 0.0;
   out_6067696127253380901[10] = 0.0;
   out_6067696127253380901[11] = 0.0;
   out_6067696127253380901[12] = 0.0;
   out_6067696127253380901[13] = 0.0;
   out_6067696127253380901[14] = 0.0;
   out_6067696127253380901[15] = 0.0;
   out_6067696127253380901[16] = 0.0;
   out_6067696127253380901[17] = 0.0;
   out_6067696127253380901[18] = 0.0;
   out_6067696127253380901[19] = 1.0;
   out_6067696127253380901[20] = 0.0;
   out_6067696127253380901[21] = 0.0;
   out_6067696127253380901[22] = 0.0;
   out_6067696127253380901[23] = 0.0;
   out_6067696127253380901[24] = 0.0;
   out_6067696127253380901[25] = 0.0;
   out_6067696127253380901[26] = 0.0;
   out_6067696127253380901[27] = 0.0;
   out_6067696127253380901[28] = 0.0;
   out_6067696127253380901[29] = 0.0;
   out_6067696127253380901[30] = 0.0;
   out_6067696127253380901[31] = 0.0;
   out_6067696127253380901[32] = 0.0;
   out_6067696127253380901[33] = 0.0;
   out_6067696127253380901[34] = 0.0;
   out_6067696127253380901[35] = 0.0;
   out_6067696127253380901[36] = 0.0;
   out_6067696127253380901[37] = 0.0;
   out_6067696127253380901[38] = 1.0;
   out_6067696127253380901[39] = 0.0;
   out_6067696127253380901[40] = 0.0;
   out_6067696127253380901[41] = 0.0;
   out_6067696127253380901[42] = 0.0;
   out_6067696127253380901[43] = 0.0;
   out_6067696127253380901[44] = 0.0;
   out_6067696127253380901[45] = 0.0;
   out_6067696127253380901[46] = 0.0;
   out_6067696127253380901[47] = 0.0;
   out_6067696127253380901[48] = 0.0;
   out_6067696127253380901[49] = 0.0;
   out_6067696127253380901[50] = 0.0;
   out_6067696127253380901[51] = 0.0;
   out_6067696127253380901[52] = 0.0;
   out_6067696127253380901[53] = 0.0;
   out_6067696127253380901[54] = 0.0;
   out_6067696127253380901[55] = 0.0;
   out_6067696127253380901[56] = 0.0;
   out_6067696127253380901[57] = 1.0;
   out_6067696127253380901[58] = 0.0;
   out_6067696127253380901[59] = 0.0;
   out_6067696127253380901[60] = 0.0;
   out_6067696127253380901[61] = 0.0;
   out_6067696127253380901[62] = 0.0;
   out_6067696127253380901[63] = 0.0;
   out_6067696127253380901[64] = 0.0;
   out_6067696127253380901[65] = 0.0;
   out_6067696127253380901[66] = 0.0;
   out_6067696127253380901[67] = 0.0;
   out_6067696127253380901[68] = 0.0;
   out_6067696127253380901[69] = 0.0;
   out_6067696127253380901[70] = 0.0;
   out_6067696127253380901[71] = 0.0;
   out_6067696127253380901[72] = 0.0;
   out_6067696127253380901[73] = 0.0;
   out_6067696127253380901[74] = 0.0;
   out_6067696127253380901[75] = 0.0;
   out_6067696127253380901[76] = 1.0;
   out_6067696127253380901[77] = 0.0;
   out_6067696127253380901[78] = 0.0;
   out_6067696127253380901[79] = 0.0;
   out_6067696127253380901[80] = 0.0;
   out_6067696127253380901[81] = 0.0;
   out_6067696127253380901[82] = 0.0;
   out_6067696127253380901[83] = 0.0;
   out_6067696127253380901[84] = 0.0;
   out_6067696127253380901[85] = 0.0;
   out_6067696127253380901[86] = 0.0;
   out_6067696127253380901[87] = 0.0;
   out_6067696127253380901[88] = 0.0;
   out_6067696127253380901[89] = 0.0;
   out_6067696127253380901[90] = 0.0;
   out_6067696127253380901[91] = 0.0;
   out_6067696127253380901[92] = 0.0;
   out_6067696127253380901[93] = 0.0;
   out_6067696127253380901[94] = 0.0;
   out_6067696127253380901[95] = 1.0;
   out_6067696127253380901[96] = 0.0;
   out_6067696127253380901[97] = 0.0;
   out_6067696127253380901[98] = 0.0;
   out_6067696127253380901[99] = 0.0;
   out_6067696127253380901[100] = 0.0;
   out_6067696127253380901[101] = 0.0;
   out_6067696127253380901[102] = 0.0;
   out_6067696127253380901[103] = 0.0;
   out_6067696127253380901[104] = 0.0;
   out_6067696127253380901[105] = 0.0;
   out_6067696127253380901[106] = 0.0;
   out_6067696127253380901[107] = 0.0;
   out_6067696127253380901[108] = 0.0;
   out_6067696127253380901[109] = 0.0;
   out_6067696127253380901[110] = 0.0;
   out_6067696127253380901[111] = 0.0;
   out_6067696127253380901[112] = 0.0;
   out_6067696127253380901[113] = 0.0;
   out_6067696127253380901[114] = 1.0;
   out_6067696127253380901[115] = 0.0;
   out_6067696127253380901[116] = 0.0;
   out_6067696127253380901[117] = 0.0;
   out_6067696127253380901[118] = 0.0;
   out_6067696127253380901[119] = 0.0;
   out_6067696127253380901[120] = 0.0;
   out_6067696127253380901[121] = 0.0;
   out_6067696127253380901[122] = 0.0;
   out_6067696127253380901[123] = 0.0;
   out_6067696127253380901[124] = 0.0;
   out_6067696127253380901[125] = 0.0;
   out_6067696127253380901[126] = 0.0;
   out_6067696127253380901[127] = 0.0;
   out_6067696127253380901[128] = 0.0;
   out_6067696127253380901[129] = 0.0;
   out_6067696127253380901[130] = 0.0;
   out_6067696127253380901[131] = 0.0;
   out_6067696127253380901[132] = 0.0;
   out_6067696127253380901[133] = 1.0;
   out_6067696127253380901[134] = 0.0;
   out_6067696127253380901[135] = 0.0;
   out_6067696127253380901[136] = 0.0;
   out_6067696127253380901[137] = 0.0;
   out_6067696127253380901[138] = 0.0;
   out_6067696127253380901[139] = 0.0;
   out_6067696127253380901[140] = 0.0;
   out_6067696127253380901[141] = 0.0;
   out_6067696127253380901[142] = 0.0;
   out_6067696127253380901[143] = 0.0;
   out_6067696127253380901[144] = 0.0;
   out_6067696127253380901[145] = 0.0;
   out_6067696127253380901[146] = 0.0;
   out_6067696127253380901[147] = 0.0;
   out_6067696127253380901[148] = 0.0;
   out_6067696127253380901[149] = 0.0;
   out_6067696127253380901[150] = 0.0;
   out_6067696127253380901[151] = 0.0;
   out_6067696127253380901[152] = 1.0;
   out_6067696127253380901[153] = 0.0;
   out_6067696127253380901[154] = 0.0;
   out_6067696127253380901[155] = 0.0;
   out_6067696127253380901[156] = 0.0;
   out_6067696127253380901[157] = 0.0;
   out_6067696127253380901[158] = 0.0;
   out_6067696127253380901[159] = 0.0;
   out_6067696127253380901[160] = 0.0;
   out_6067696127253380901[161] = 0.0;
   out_6067696127253380901[162] = 0.0;
   out_6067696127253380901[163] = 0.0;
   out_6067696127253380901[164] = 0.0;
   out_6067696127253380901[165] = 0.0;
   out_6067696127253380901[166] = 0.0;
   out_6067696127253380901[167] = 0.0;
   out_6067696127253380901[168] = 0.0;
   out_6067696127253380901[169] = 0.0;
   out_6067696127253380901[170] = 0.0;
   out_6067696127253380901[171] = 1.0;
   out_6067696127253380901[172] = 0.0;
   out_6067696127253380901[173] = 0.0;
   out_6067696127253380901[174] = 0.0;
   out_6067696127253380901[175] = 0.0;
   out_6067696127253380901[176] = 0.0;
   out_6067696127253380901[177] = 0.0;
   out_6067696127253380901[178] = 0.0;
   out_6067696127253380901[179] = 0.0;
   out_6067696127253380901[180] = 0.0;
   out_6067696127253380901[181] = 0.0;
   out_6067696127253380901[182] = 0.0;
   out_6067696127253380901[183] = 0.0;
   out_6067696127253380901[184] = 0.0;
   out_6067696127253380901[185] = 0.0;
   out_6067696127253380901[186] = 0.0;
   out_6067696127253380901[187] = 0.0;
   out_6067696127253380901[188] = 0.0;
   out_6067696127253380901[189] = 0.0;
   out_6067696127253380901[190] = 1.0;
   out_6067696127253380901[191] = 0.0;
   out_6067696127253380901[192] = 0.0;
   out_6067696127253380901[193] = 0.0;
   out_6067696127253380901[194] = 0.0;
   out_6067696127253380901[195] = 0.0;
   out_6067696127253380901[196] = 0.0;
   out_6067696127253380901[197] = 0.0;
   out_6067696127253380901[198] = 0.0;
   out_6067696127253380901[199] = 0.0;
   out_6067696127253380901[200] = 0.0;
   out_6067696127253380901[201] = 0.0;
   out_6067696127253380901[202] = 0.0;
   out_6067696127253380901[203] = 0.0;
   out_6067696127253380901[204] = 0.0;
   out_6067696127253380901[205] = 0.0;
   out_6067696127253380901[206] = 0.0;
   out_6067696127253380901[207] = 0.0;
   out_6067696127253380901[208] = 0.0;
   out_6067696127253380901[209] = 1.0;
   out_6067696127253380901[210] = 0.0;
   out_6067696127253380901[211] = 0.0;
   out_6067696127253380901[212] = 0.0;
   out_6067696127253380901[213] = 0.0;
   out_6067696127253380901[214] = 0.0;
   out_6067696127253380901[215] = 0.0;
   out_6067696127253380901[216] = 0.0;
   out_6067696127253380901[217] = 0.0;
   out_6067696127253380901[218] = 0.0;
   out_6067696127253380901[219] = 0.0;
   out_6067696127253380901[220] = 0.0;
   out_6067696127253380901[221] = 0.0;
   out_6067696127253380901[222] = 0.0;
   out_6067696127253380901[223] = 0.0;
   out_6067696127253380901[224] = 0.0;
   out_6067696127253380901[225] = 0.0;
   out_6067696127253380901[226] = 0.0;
   out_6067696127253380901[227] = 0.0;
   out_6067696127253380901[228] = 1.0;
   out_6067696127253380901[229] = 0.0;
   out_6067696127253380901[230] = 0.0;
   out_6067696127253380901[231] = 0.0;
   out_6067696127253380901[232] = 0.0;
   out_6067696127253380901[233] = 0.0;
   out_6067696127253380901[234] = 0.0;
   out_6067696127253380901[235] = 0.0;
   out_6067696127253380901[236] = 0.0;
   out_6067696127253380901[237] = 0.0;
   out_6067696127253380901[238] = 0.0;
   out_6067696127253380901[239] = 0.0;
   out_6067696127253380901[240] = 0.0;
   out_6067696127253380901[241] = 0.0;
   out_6067696127253380901[242] = 0.0;
   out_6067696127253380901[243] = 0.0;
   out_6067696127253380901[244] = 0.0;
   out_6067696127253380901[245] = 0.0;
   out_6067696127253380901[246] = 0.0;
   out_6067696127253380901[247] = 1.0;
   out_6067696127253380901[248] = 0.0;
   out_6067696127253380901[249] = 0.0;
   out_6067696127253380901[250] = 0.0;
   out_6067696127253380901[251] = 0.0;
   out_6067696127253380901[252] = 0.0;
   out_6067696127253380901[253] = 0.0;
   out_6067696127253380901[254] = 0.0;
   out_6067696127253380901[255] = 0.0;
   out_6067696127253380901[256] = 0.0;
   out_6067696127253380901[257] = 0.0;
   out_6067696127253380901[258] = 0.0;
   out_6067696127253380901[259] = 0.0;
   out_6067696127253380901[260] = 0.0;
   out_6067696127253380901[261] = 0.0;
   out_6067696127253380901[262] = 0.0;
   out_6067696127253380901[263] = 0.0;
   out_6067696127253380901[264] = 0.0;
   out_6067696127253380901[265] = 0.0;
   out_6067696127253380901[266] = 1.0;
   out_6067696127253380901[267] = 0.0;
   out_6067696127253380901[268] = 0.0;
   out_6067696127253380901[269] = 0.0;
   out_6067696127253380901[270] = 0.0;
   out_6067696127253380901[271] = 0.0;
   out_6067696127253380901[272] = 0.0;
   out_6067696127253380901[273] = 0.0;
   out_6067696127253380901[274] = 0.0;
   out_6067696127253380901[275] = 0.0;
   out_6067696127253380901[276] = 0.0;
   out_6067696127253380901[277] = 0.0;
   out_6067696127253380901[278] = 0.0;
   out_6067696127253380901[279] = 0.0;
   out_6067696127253380901[280] = 0.0;
   out_6067696127253380901[281] = 0.0;
   out_6067696127253380901[282] = 0.0;
   out_6067696127253380901[283] = 0.0;
   out_6067696127253380901[284] = 0.0;
   out_6067696127253380901[285] = 1.0;
   out_6067696127253380901[286] = 0.0;
   out_6067696127253380901[287] = 0.0;
   out_6067696127253380901[288] = 0.0;
   out_6067696127253380901[289] = 0.0;
   out_6067696127253380901[290] = 0.0;
   out_6067696127253380901[291] = 0.0;
   out_6067696127253380901[292] = 0.0;
   out_6067696127253380901[293] = 0.0;
   out_6067696127253380901[294] = 0.0;
   out_6067696127253380901[295] = 0.0;
   out_6067696127253380901[296] = 0.0;
   out_6067696127253380901[297] = 0.0;
   out_6067696127253380901[298] = 0.0;
   out_6067696127253380901[299] = 0.0;
   out_6067696127253380901[300] = 0.0;
   out_6067696127253380901[301] = 0.0;
   out_6067696127253380901[302] = 0.0;
   out_6067696127253380901[303] = 0.0;
   out_6067696127253380901[304] = 1.0;
   out_6067696127253380901[305] = 0.0;
   out_6067696127253380901[306] = 0.0;
   out_6067696127253380901[307] = 0.0;
   out_6067696127253380901[308] = 0.0;
   out_6067696127253380901[309] = 0.0;
   out_6067696127253380901[310] = 0.0;
   out_6067696127253380901[311] = 0.0;
   out_6067696127253380901[312] = 0.0;
   out_6067696127253380901[313] = 0.0;
   out_6067696127253380901[314] = 0.0;
   out_6067696127253380901[315] = 0.0;
   out_6067696127253380901[316] = 0.0;
   out_6067696127253380901[317] = 0.0;
   out_6067696127253380901[318] = 0.0;
   out_6067696127253380901[319] = 0.0;
   out_6067696127253380901[320] = 0.0;
   out_6067696127253380901[321] = 0.0;
   out_6067696127253380901[322] = 0.0;
   out_6067696127253380901[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_1422399225774364142) {
   out_1422399225774364142[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_1422399225774364142[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_1422399225774364142[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_1422399225774364142[3] = dt*state[12] + state[3];
   out_1422399225774364142[4] = dt*state[13] + state[4];
   out_1422399225774364142[5] = dt*state[14] + state[5];
   out_1422399225774364142[6] = state[6];
   out_1422399225774364142[7] = state[7];
   out_1422399225774364142[8] = state[8];
   out_1422399225774364142[9] = state[9];
   out_1422399225774364142[10] = state[10];
   out_1422399225774364142[11] = state[11];
   out_1422399225774364142[12] = state[12];
   out_1422399225774364142[13] = state[13];
   out_1422399225774364142[14] = state[14];
   out_1422399225774364142[15] = state[15];
   out_1422399225774364142[16] = state[16];
   out_1422399225774364142[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7462322658772070429) {
   out_7462322658772070429[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7462322658772070429[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7462322658772070429[2] = 0;
   out_7462322658772070429[3] = 0;
   out_7462322658772070429[4] = 0;
   out_7462322658772070429[5] = 0;
   out_7462322658772070429[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7462322658772070429[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7462322658772070429[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7462322658772070429[9] = 0;
   out_7462322658772070429[10] = 0;
   out_7462322658772070429[11] = 0;
   out_7462322658772070429[12] = 0;
   out_7462322658772070429[13] = 0;
   out_7462322658772070429[14] = 0;
   out_7462322658772070429[15] = 0;
   out_7462322658772070429[16] = 0;
   out_7462322658772070429[17] = 0;
   out_7462322658772070429[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7462322658772070429[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7462322658772070429[20] = 0;
   out_7462322658772070429[21] = 0;
   out_7462322658772070429[22] = 0;
   out_7462322658772070429[23] = 0;
   out_7462322658772070429[24] = 0;
   out_7462322658772070429[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7462322658772070429[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7462322658772070429[27] = 0;
   out_7462322658772070429[28] = 0;
   out_7462322658772070429[29] = 0;
   out_7462322658772070429[30] = 0;
   out_7462322658772070429[31] = 0;
   out_7462322658772070429[32] = 0;
   out_7462322658772070429[33] = 0;
   out_7462322658772070429[34] = 0;
   out_7462322658772070429[35] = 0;
   out_7462322658772070429[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7462322658772070429[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7462322658772070429[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7462322658772070429[39] = 0;
   out_7462322658772070429[40] = 0;
   out_7462322658772070429[41] = 0;
   out_7462322658772070429[42] = 0;
   out_7462322658772070429[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7462322658772070429[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7462322658772070429[45] = 0;
   out_7462322658772070429[46] = 0;
   out_7462322658772070429[47] = 0;
   out_7462322658772070429[48] = 0;
   out_7462322658772070429[49] = 0;
   out_7462322658772070429[50] = 0;
   out_7462322658772070429[51] = 0;
   out_7462322658772070429[52] = 0;
   out_7462322658772070429[53] = 0;
   out_7462322658772070429[54] = 0;
   out_7462322658772070429[55] = 0;
   out_7462322658772070429[56] = 0;
   out_7462322658772070429[57] = 1;
   out_7462322658772070429[58] = 0;
   out_7462322658772070429[59] = 0;
   out_7462322658772070429[60] = 0;
   out_7462322658772070429[61] = 0;
   out_7462322658772070429[62] = 0;
   out_7462322658772070429[63] = 0;
   out_7462322658772070429[64] = 0;
   out_7462322658772070429[65] = 0;
   out_7462322658772070429[66] = dt;
   out_7462322658772070429[67] = 0;
   out_7462322658772070429[68] = 0;
   out_7462322658772070429[69] = 0;
   out_7462322658772070429[70] = 0;
   out_7462322658772070429[71] = 0;
   out_7462322658772070429[72] = 0;
   out_7462322658772070429[73] = 0;
   out_7462322658772070429[74] = 0;
   out_7462322658772070429[75] = 0;
   out_7462322658772070429[76] = 1;
   out_7462322658772070429[77] = 0;
   out_7462322658772070429[78] = 0;
   out_7462322658772070429[79] = 0;
   out_7462322658772070429[80] = 0;
   out_7462322658772070429[81] = 0;
   out_7462322658772070429[82] = 0;
   out_7462322658772070429[83] = 0;
   out_7462322658772070429[84] = 0;
   out_7462322658772070429[85] = dt;
   out_7462322658772070429[86] = 0;
   out_7462322658772070429[87] = 0;
   out_7462322658772070429[88] = 0;
   out_7462322658772070429[89] = 0;
   out_7462322658772070429[90] = 0;
   out_7462322658772070429[91] = 0;
   out_7462322658772070429[92] = 0;
   out_7462322658772070429[93] = 0;
   out_7462322658772070429[94] = 0;
   out_7462322658772070429[95] = 1;
   out_7462322658772070429[96] = 0;
   out_7462322658772070429[97] = 0;
   out_7462322658772070429[98] = 0;
   out_7462322658772070429[99] = 0;
   out_7462322658772070429[100] = 0;
   out_7462322658772070429[101] = 0;
   out_7462322658772070429[102] = 0;
   out_7462322658772070429[103] = 0;
   out_7462322658772070429[104] = dt;
   out_7462322658772070429[105] = 0;
   out_7462322658772070429[106] = 0;
   out_7462322658772070429[107] = 0;
   out_7462322658772070429[108] = 0;
   out_7462322658772070429[109] = 0;
   out_7462322658772070429[110] = 0;
   out_7462322658772070429[111] = 0;
   out_7462322658772070429[112] = 0;
   out_7462322658772070429[113] = 0;
   out_7462322658772070429[114] = 1;
   out_7462322658772070429[115] = 0;
   out_7462322658772070429[116] = 0;
   out_7462322658772070429[117] = 0;
   out_7462322658772070429[118] = 0;
   out_7462322658772070429[119] = 0;
   out_7462322658772070429[120] = 0;
   out_7462322658772070429[121] = 0;
   out_7462322658772070429[122] = 0;
   out_7462322658772070429[123] = 0;
   out_7462322658772070429[124] = 0;
   out_7462322658772070429[125] = 0;
   out_7462322658772070429[126] = 0;
   out_7462322658772070429[127] = 0;
   out_7462322658772070429[128] = 0;
   out_7462322658772070429[129] = 0;
   out_7462322658772070429[130] = 0;
   out_7462322658772070429[131] = 0;
   out_7462322658772070429[132] = 0;
   out_7462322658772070429[133] = 1;
   out_7462322658772070429[134] = 0;
   out_7462322658772070429[135] = 0;
   out_7462322658772070429[136] = 0;
   out_7462322658772070429[137] = 0;
   out_7462322658772070429[138] = 0;
   out_7462322658772070429[139] = 0;
   out_7462322658772070429[140] = 0;
   out_7462322658772070429[141] = 0;
   out_7462322658772070429[142] = 0;
   out_7462322658772070429[143] = 0;
   out_7462322658772070429[144] = 0;
   out_7462322658772070429[145] = 0;
   out_7462322658772070429[146] = 0;
   out_7462322658772070429[147] = 0;
   out_7462322658772070429[148] = 0;
   out_7462322658772070429[149] = 0;
   out_7462322658772070429[150] = 0;
   out_7462322658772070429[151] = 0;
   out_7462322658772070429[152] = 1;
   out_7462322658772070429[153] = 0;
   out_7462322658772070429[154] = 0;
   out_7462322658772070429[155] = 0;
   out_7462322658772070429[156] = 0;
   out_7462322658772070429[157] = 0;
   out_7462322658772070429[158] = 0;
   out_7462322658772070429[159] = 0;
   out_7462322658772070429[160] = 0;
   out_7462322658772070429[161] = 0;
   out_7462322658772070429[162] = 0;
   out_7462322658772070429[163] = 0;
   out_7462322658772070429[164] = 0;
   out_7462322658772070429[165] = 0;
   out_7462322658772070429[166] = 0;
   out_7462322658772070429[167] = 0;
   out_7462322658772070429[168] = 0;
   out_7462322658772070429[169] = 0;
   out_7462322658772070429[170] = 0;
   out_7462322658772070429[171] = 1;
   out_7462322658772070429[172] = 0;
   out_7462322658772070429[173] = 0;
   out_7462322658772070429[174] = 0;
   out_7462322658772070429[175] = 0;
   out_7462322658772070429[176] = 0;
   out_7462322658772070429[177] = 0;
   out_7462322658772070429[178] = 0;
   out_7462322658772070429[179] = 0;
   out_7462322658772070429[180] = 0;
   out_7462322658772070429[181] = 0;
   out_7462322658772070429[182] = 0;
   out_7462322658772070429[183] = 0;
   out_7462322658772070429[184] = 0;
   out_7462322658772070429[185] = 0;
   out_7462322658772070429[186] = 0;
   out_7462322658772070429[187] = 0;
   out_7462322658772070429[188] = 0;
   out_7462322658772070429[189] = 0;
   out_7462322658772070429[190] = 1;
   out_7462322658772070429[191] = 0;
   out_7462322658772070429[192] = 0;
   out_7462322658772070429[193] = 0;
   out_7462322658772070429[194] = 0;
   out_7462322658772070429[195] = 0;
   out_7462322658772070429[196] = 0;
   out_7462322658772070429[197] = 0;
   out_7462322658772070429[198] = 0;
   out_7462322658772070429[199] = 0;
   out_7462322658772070429[200] = 0;
   out_7462322658772070429[201] = 0;
   out_7462322658772070429[202] = 0;
   out_7462322658772070429[203] = 0;
   out_7462322658772070429[204] = 0;
   out_7462322658772070429[205] = 0;
   out_7462322658772070429[206] = 0;
   out_7462322658772070429[207] = 0;
   out_7462322658772070429[208] = 0;
   out_7462322658772070429[209] = 1;
   out_7462322658772070429[210] = 0;
   out_7462322658772070429[211] = 0;
   out_7462322658772070429[212] = 0;
   out_7462322658772070429[213] = 0;
   out_7462322658772070429[214] = 0;
   out_7462322658772070429[215] = 0;
   out_7462322658772070429[216] = 0;
   out_7462322658772070429[217] = 0;
   out_7462322658772070429[218] = 0;
   out_7462322658772070429[219] = 0;
   out_7462322658772070429[220] = 0;
   out_7462322658772070429[221] = 0;
   out_7462322658772070429[222] = 0;
   out_7462322658772070429[223] = 0;
   out_7462322658772070429[224] = 0;
   out_7462322658772070429[225] = 0;
   out_7462322658772070429[226] = 0;
   out_7462322658772070429[227] = 0;
   out_7462322658772070429[228] = 1;
   out_7462322658772070429[229] = 0;
   out_7462322658772070429[230] = 0;
   out_7462322658772070429[231] = 0;
   out_7462322658772070429[232] = 0;
   out_7462322658772070429[233] = 0;
   out_7462322658772070429[234] = 0;
   out_7462322658772070429[235] = 0;
   out_7462322658772070429[236] = 0;
   out_7462322658772070429[237] = 0;
   out_7462322658772070429[238] = 0;
   out_7462322658772070429[239] = 0;
   out_7462322658772070429[240] = 0;
   out_7462322658772070429[241] = 0;
   out_7462322658772070429[242] = 0;
   out_7462322658772070429[243] = 0;
   out_7462322658772070429[244] = 0;
   out_7462322658772070429[245] = 0;
   out_7462322658772070429[246] = 0;
   out_7462322658772070429[247] = 1;
   out_7462322658772070429[248] = 0;
   out_7462322658772070429[249] = 0;
   out_7462322658772070429[250] = 0;
   out_7462322658772070429[251] = 0;
   out_7462322658772070429[252] = 0;
   out_7462322658772070429[253] = 0;
   out_7462322658772070429[254] = 0;
   out_7462322658772070429[255] = 0;
   out_7462322658772070429[256] = 0;
   out_7462322658772070429[257] = 0;
   out_7462322658772070429[258] = 0;
   out_7462322658772070429[259] = 0;
   out_7462322658772070429[260] = 0;
   out_7462322658772070429[261] = 0;
   out_7462322658772070429[262] = 0;
   out_7462322658772070429[263] = 0;
   out_7462322658772070429[264] = 0;
   out_7462322658772070429[265] = 0;
   out_7462322658772070429[266] = 1;
   out_7462322658772070429[267] = 0;
   out_7462322658772070429[268] = 0;
   out_7462322658772070429[269] = 0;
   out_7462322658772070429[270] = 0;
   out_7462322658772070429[271] = 0;
   out_7462322658772070429[272] = 0;
   out_7462322658772070429[273] = 0;
   out_7462322658772070429[274] = 0;
   out_7462322658772070429[275] = 0;
   out_7462322658772070429[276] = 0;
   out_7462322658772070429[277] = 0;
   out_7462322658772070429[278] = 0;
   out_7462322658772070429[279] = 0;
   out_7462322658772070429[280] = 0;
   out_7462322658772070429[281] = 0;
   out_7462322658772070429[282] = 0;
   out_7462322658772070429[283] = 0;
   out_7462322658772070429[284] = 0;
   out_7462322658772070429[285] = 1;
   out_7462322658772070429[286] = 0;
   out_7462322658772070429[287] = 0;
   out_7462322658772070429[288] = 0;
   out_7462322658772070429[289] = 0;
   out_7462322658772070429[290] = 0;
   out_7462322658772070429[291] = 0;
   out_7462322658772070429[292] = 0;
   out_7462322658772070429[293] = 0;
   out_7462322658772070429[294] = 0;
   out_7462322658772070429[295] = 0;
   out_7462322658772070429[296] = 0;
   out_7462322658772070429[297] = 0;
   out_7462322658772070429[298] = 0;
   out_7462322658772070429[299] = 0;
   out_7462322658772070429[300] = 0;
   out_7462322658772070429[301] = 0;
   out_7462322658772070429[302] = 0;
   out_7462322658772070429[303] = 0;
   out_7462322658772070429[304] = 1;
   out_7462322658772070429[305] = 0;
   out_7462322658772070429[306] = 0;
   out_7462322658772070429[307] = 0;
   out_7462322658772070429[308] = 0;
   out_7462322658772070429[309] = 0;
   out_7462322658772070429[310] = 0;
   out_7462322658772070429[311] = 0;
   out_7462322658772070429[312] = 0;
   out_7462322658772070429[313] = 0;
   out_7462322658772070429[314] = 0;
   out_7462322658772070429[315] = 0;
   out_7462322658772070429[316] = 0;
   out_7462322658772070429[317] = 0;
   out_7462322658772070429[318] = 0;
   out_7462322658772070429[319] = 0;
   out_7462322658772070429[320] = 0;
   out_7462322658772070429[321] = 0;
   out_7462322658772070429[322] = 0;
   out_7462322658772070429[323] = 1;
}
void h_4(double *state, double *unused, double *out_693096552391114196) {
   out_693096552391114196[0] = state[6] + state[9];
   out_693096552391114196[1] = state[7] + state[10];
   out_693096552391114196[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2793474048462431648) {
   out_2793474048462431648[0] = 0;
   out_2793474048462431648[1] = 0;
   out_2793474048462431648[2] = 0;
   out_2793474048462431648[3] = 0;
   out_2793474048462431648[4] = 0;
   out_2793474048462431648[5] = 0;
   out_2793474048462431648[6] = 1;
   out_2793474048462431648[7] = 0;
   out_2793474048462431648[8] = 0;
   out_2793474048462431648[9] = 1;
   out_2793474048462431648[10] = 0;
   out_2793474048462431648[11] = 0;
   out_2793474048462431648[12] = 0;
   out_2793474048462431648[13] = 0;
   out_2793474048462431648[14] = 0;
   out_2793474048462431648[15] = 0;
   out_2793474048462431648[16] = 0;
   out_2793474048462431648[17] = 0;
   out_2793474048462431648[18] = 0;
   out_2793474048462431648[19] = 0;
   out_2793474048462431648[20] = 0;
   out_2793474048462431648[21] = 0;
   out_2793474048462431648[22] = 0;
   out_2793474048462431648[23] = 0;
   out_2793474048462431648[24] = 0;
   out_2793474048462431648[25] = 1;
   out_2793474048462431648[26] = 0;
   out_2793474048462431648[27] = 0;
   out_2793474048462431648[28] = 1;
   out_2793474048462431648[29] = 0;
   out_2793474048462431648[30] = 0;
   out_2793474048462431648[31] = 0;
   out_2793474048462431648[32] = 0;
   out_2793474048462431648[33] = 0;
   out_2793474048462431648[34] = 0;
   out_2793474048462431648[35] = 0;
   out_2793474048462431648[36] = 0;
   out_2793474048462431648[37] = 0;
   out_2793474048462431648[38] = 0;
   out_2793474048462431648[39] = 0;
   out_2793474048462431648[40] = 0;
   out_2793474048462431648[41] = 0;
   out_2793474048462431648[42] = 0;
   out_2793474048462431648[43] = 0;
   out_2793474048462431648[44] = 1;
   out_2793474048462431648[45] = 0;
   out_2793474048462431648[46] = 0;
   out_2793474048462431648[47] = 1;
   out_2793474048462431648[48] = 0;
   out_2793474048462431648[49] = 0;
   out_2793474048462431648[50] = 0;
   out_2793474048462431648[51] = 0;
   out_2793474048462431648[52] = 0;
   out_2793474048462431648[53] = 0;
}
void h_10(double *state, double *unused, double *out_311028293544580148) {
   out_311028293544580148[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_311028293544580148[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_311028293544580148[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_910859474374309849) {
   out_910859474374309849[0] = 0;
   out_910859474374309849[1] = 9.8100000000000005*cos(state[1]);
   out_910859474374309849[2] = 0;
   out_910859474374309849[3] = 0;
   out_910859474374309849[4] = -state[8];
   out_910859474374309849[5] = state[7];
   out_910859474374309849[6] = 0;
   out_910859474374309849[7] = state[5];
   out_910859474374309849[8] = -state[4];
   out_910859474374309849[9] = 0;
   out_910859474374309849[10] = 0;
   out_910859474374309849[11] = 0;
   out_910859474374309849[12] = 1;
   out_910859474374309849[13] = 0;
   out_910859474374309849[14] = 0;
   out_910859474374309849[15] = 1;
   out_910859474374309849[16] = 0;
   out_910859474374309849[17] = 0;
   out_910859474374309849[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_910859474374309849[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_910859474374309849[20] = 0;
   out_910859474374309849[21] = state[8];
   out_910859474374309849[22] = 0;
   out_910859474374309849[23] = -state[6];
   out_910859474374309849[24] = -state[5];
   out_910859474374309849[25] = 0;
   out_910859474374309849[26] = state[3];
   out_910859474374309849[27] = 0;
   out_910859474374309849[28] = 0;
   out_910859474374309849[29] = 0;
   out_910859474374309849[30] = 0;
   out_910859474374309849[31] = 1;
   out_910859474374309849[32] = 0;
   out_910859474374309849[33] = 0;
   out_910859474374309849[34] = 1;
   out_910859474374309849[35] = 0;
   out_910859474374309849[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_910859474374309849[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_910859474374309849[38] = 0;
   out_910859474374309849[39] = -state[7];
   out_910859474374309849[40] = state[6];
   out_910859474374309849[41] = 0;
   out_910859474374309849[42] = state[4];
   out_910859474374309849[43] = -state[3];
   out_910859474374309849[44] = 0;
   out_910859474374309849[45] = 0;
   out_910859474374309849[46] = 0;
   out_910859474374309849[47] = 0;
   out_910859474374309849[48] = 0;
   out_910859474374309849[49] = 0;
   out_910859474374309849[50] = 1;
   out_910859474374309849[51] = 0;
   out_910859474374309849[52] = 0;
   out_910859474374309849[53] = 1;
}
void h_13(double *state, double *unused, double *out_5358223288353405319) {
   out_5358223288353405319[0] = state[3];
   out_5358223288353405319[1] = state[4];
   out_5358223288353405319[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6005747873794764449) {
   out_6005747873794764449[0] = 0;
   out_6005747873794764449[1] = 0;
   out_6005747873794764449[2] = 0;
   out_6005747873794764449[3] = 1;
   out_6005747873794764449[4] = 0;
   out_6005747873794764449[5] = 0;
   out_6005747873794764449[6] = 0;
   out_6005747873794764449[7] = 0;
   out_6005747873794764449[8] = 0;
   out_6005747873794764449[9] = 0;
   out_6005747873794764449[10] = 0;
   out_6005747873794764449[11] = 0;
   out_6005747873794764449[12] = 0;
   out_6005747873794764449[13] = 0;
   out_6005747873794764449[14] = 0;
   out_6005747873794764449[15] = 0;
   out_6005747873794764449[16] = 0;
   out_6005747873794764449[17] = 0;
   out_6005747873794764449[18] = 0;
   out_6005747873794764449[19] = 0;
   out_6005747873794764449[20] = 0;
   out_6005747873794764449[21] = 0;
   out_6005747873794764449[22] = 1;
   out_6005747873794764449[23] = 0;
   out_6005747873794764449[24] = 0;
   out_6005747873794764449[25] = 0;
   out_6005747873794764449[26] = 0;
   out_6005747873794764449[27] = 0;
   out_6005747873794764449[28] = 0;
   out_6005747873794764449[29] = 0;
   out_6005747873794764449[30] = 0;
   out_6005747873794764449[31] = 0;
   out_6005747873794764449[32] = 0;
   out_6005747873794764449[33] = 0;
   out_6005747873794764449[34] = 0;
   out_6005747873794764449[35] = 0;
   out_6005747873794764449[36] = 0;
   out_6005747873794764449[37] = 0;
   out_6005747873794764449[38] = 0;
   out_6005747873794764449[39] = 0;
   out_6005747873794764449[40] = 0;
   out_6005747873794764449[41] = 1;
   out_6005747873794764449[42] = 0;
   out_6005747873794764449[43] = 0;
   out_6005747873794764449[44] = 0;
   out_6005747873794764449[45] = 0;
   out_6005747873794764449[46] = 0;
   out_6005747873794764449[47] = 0;
   out_6005747873794764449[48] = 0;
   out_6005747873794764449[49] = 0;
   out_6005747873794764449[50] = 0;
   out_6005747873794764449[51] = 0;
   out_6005747873794764449[52] = 0;
   out_6005747873794764449[53] = 0;
}
void h_14(double *state, double *unused, double *out_5283717050537290129) {
   out_5283717050537290129[0] = state[6];
   out_5283717050537290129[1] = state[7];
   out_5283717050537290129[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6756714904801916177) {
   out_6756714904801916177[0] = 0;
   out_6756714904801916177[1] = 0;
   out_6756714904801916177[2] = 0;
   out_6756714904801916177[3] = 0;
   out_6756714904801916177[4] = 0;
   out_6756714904801916177[5] = 0;
   out_6756714904801916177[6] = 1;
   out_6756714904801916177[7] = 0;
   out_6756714904801916177[8] = 0;
   out_6756714904801916177[9] = 0;
   out_6756714904801916177[10] = 0;
   out_6756714904801916177[11] = 0;
   out_6756714904801916177[12] = 0;
   out_6756714904801916177[13] = 0;
   out_6756714904801916177[14] = 0;
   out_6756714904801916177[15] = 0;
   out_6756714904801916177[16] = 0;
   out_6756714904801916177[17] = 0;
   out_6756714904801916177[18] = 0;
   out_6756714904801916177[19] = 0;
   out_6756714904801916177[20] = 0;
   out_6756714904801916177[21] = 0;
   out_6756714904801916177[22] = 0;
   out_6756714904801916177[23] = 0;
   out_6756714904801916177[24] = 0;
   out_6756714904801916177[25] = 1;
   out_6756714904801916177[26] = 0;
   out_6756714904801916177[27] = 0;
   out_6756714904801916177[28] = 0;
   out_6756714904801916177[29] = 0;
   out_6756714904801916177[30] = 0;
   out_6756714904801916177[31] = 0;
   out_6756714904801916177[32] = 0;
   out_6756714904801916177[33] = 0;
   out_6756714904801916177[34] = 0;
   out_6756714904801916177[35] = 0;
   out_6756714904801916177[36] = 0;
   out_6756714904801916177[37] = 0;
   out_6756714904801916177[38] = 0;
   out_6756714904801916177[39] = 0;
   out_6756714904801916177[40] = 0;
   out_6756714904801916177[41] = 0;
   out_6756714904801916177[42] = 0;
   out_6756714904801916177[43] = 0;
   out_6756714904801916177[44] = 1;
   out_6756714904801916177[45] = 0;
   out_6756714904801916177[46] = 0;
   out_6756714904801916177[47] = 0;
   out_6756714904801916177[48] = 0;
   out_6756714904801916177[49] = 0;
   out_6756714904801916177[50] = 0;
   out_6756714904801916177[51] = 0;
   out_6756714904801916177[52] = 0;
   out_6756714904801916177[53] = 0;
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

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_2905270819770462568) {
  err_fun(nom_x, delta_x, out_2905270819770462568);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3985447515558546148) {
  inv_err_fun(nom_x, true_x, out_3985447515558546148);
}
void pose_H_mod_fun(double *state, double *out_6067696127253380901) {
  H_mod_fun(state, out_6067696127253380901);
}
void pose_f_fun(double *state, double dt, double *out_1422399225774364142) {
  f_fun(state,  dt, out_1422399225774364142);
}
void pose_F_fun(double *state, double dt, double *out_7462322658772070429) {
  F_fun(state,  dt, out_7462322658772070429);
}
void pose_h_4(double *state, double *unused, double *out_693096552391114196) {
  h_4(state, unused, out_693096552391114196);
}
void pose_H_4(double *state, double *unused, double *out_2793474048462431648) {
  H_4(state, unused, out_2793474048462431648);
}
void pose_h_10(double *state, double *unused, double *out_311028293544580148) {
  h_10(state, unused, out_311028293544580148);
}
void pose_H_10(double *state, double *unused, double *out_910859474374309849) {
  H_10(state, unused, out_910859474374309849);
}
void pose_h_13(double *state, double *unused, double *out_5358223288353405319) {
  h_13(state, unused, out_5358223288353405319);
}
void pose_H_13(double *state, double *unused, double *out_6005747873794764449) {
  H_13(state, unused, out_6005747873794764449);
}
void pose_h_14(double *state, double *unused, double *out_5283717050537290129) {
  h_14(state, unused, out_5283717050537290129);
}
void pose_H_14(double *state, double *unused, double *out_6756714904801916177) {
  H_14(state, unused, out_6756714904801916177);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
