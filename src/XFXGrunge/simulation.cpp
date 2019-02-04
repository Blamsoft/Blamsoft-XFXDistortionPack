//------------------------------------------------------------------------
//  XFX Distortion Pack
//  Copyright (C) 2019  Blamsoft, Inc.
//------------------------------------------------------------------------
#include <math.h>
//#include <stdio.h>
#include "../common/types.h"
#include "simulation.h"
//#define WriteDebug printf
void WriteDebug(...) {}
namespace XFXGrunge {
//#include "I1_Lookup_48000.h"
//#include "I2_Lookup_48000.h"
//#include "I1_Lookup_96000.h"
//#include "I2_Lookup_96000.h"
#include "I1_Lookup_192000.h"
#include "I2_Lookup_192000.h"
//#include "I1_Lookup_384000.h"
//#include "I2_Lookup_384000.h"
//#include "I_Lookup_48000.h"
//#include "I_Lookup_96000.h"
#include "I_Lookup_192000.h"
//#include "I_Lookup_384000.h"

static double I_Lookup_48000(double p) { return 0.0; }
static double I_Lookup_96000(double p) { return 0.0; }
static double I_Lookup_384000(double p) { return 0.0; }

static double I1_Lookup_48000(double p1, double p2) { return 0.0; }
static double I2_Lookup_48000(double p1, double p2) { return 0.0; }
static double I1_Lookup_96000(double p1, double p2) { return 0.0; }
static double I2_Lookup_96000(double p1, double p2) { return 0.0; }
static double I1_Lookup_384000(double p1, double p2) { return 0.0; }
static double I2_Lookup_384000(double p1, double p2) { return 0.0; }

inline double pow_opt_t::pow_opt(double x, double y) {
	if (x == x_prev && y == y_prev) {
		return r_prev;
	}
	else {
		x_prev = x;
		y_prev = y;
		r_prev = pow(x, y);
		return r_prev;
	}
}

output_buffer_t::output_buffer_t(void) : 
	x_prev(0), x_prev_prev(0), y_prev(0), y_prev_prev(0) {
	double R1a = 1e6;
	double R1b = 45*100e3;
	double R1 = R1a*R1b/(R1a + R1b);
	tao_1 = 0.047e-6*R1;
	tao_2 = 1e-6*100e3;
}

inline double output_buffer_t::tick(int system_sample_rate, double input) {
	double T = 1.0/system_sample_rate;
	double b2 = 4*tao_1*tao_2;
	double b1 = -8*tao_1*tao_2;
	double b0 = 4*tao_1*tao_2;
	double a2 = 4*tao_1*tao_2 - 2*T*tao_2 - 2*T*tao_1 + T*T;
	double a1 = 2*T*T - 8*tao_1*tao_2;
	double a0 = 2*T*tao_1 + 2*T*tao_2 + 4*tao_1*tao_2 + T*T;
	b2 /= a0;
	b1 /= a0;
	b0 /= a0;
	a2 /= a0;
	a1 /= a0;
	double x = input;
	double fir = b0*x + b1*x_prev + b2*x_prev_prev;
	double y = fir - a1*y_prev - a2*y_prev_prev;
	x_prev_prev = x_prev;
	x_prev = x;
	y_prev_prev = y_prev;
	y_prev = y;
	return y;
}

inline double gain_t::tick(int system_sample_rate, double input) {
	if (system_sample_rate) {
	}
	return level*level*level*input;
}

gain_t::gain_t(void) :
	level(1.0) {
}

inline double mixer_t::tick(int system_sample_rate, double input1, double input2) {
	if (system_sample_rate) {
	}
	double mix_mix = mix*mix;
	return (1 - mix_mix)*3*input1 + 3.0*mix_mix*input2;
}

mixer_t::mixer_t(void) :
	mix(1.0) {
}

inline double tone_filter_t::tick(int system_sample_rate, double input) {
	double b2, b1, b0;
	b2 = b1 = b0 = 0.0;
	double a2, a1;
	a2 = a1 = 0.0;
	if (system_sample_rate == 48000) {
		b2 = -1.133458216970464e-02 + 6.302138662893789e-01*tone;
		b1 =  1.758678427444452e-03 - 1.266691758130629e+00*tone;
		b0 =  1.309326059714910e-02 + 6.338398742000838e-01*tone;
		a2 =  8.361634955937728e-01;
		a1 = -1.831583603855636e+00;
	}
	else if (system_sample_rate == 96000) {
		b2 = -6.144057185717254e-03 + 6.591805121809468e-01*tone;
		b1 =  4.588580673555831e-04 - 1.320941440184310e+00*tone;
		b0 =  6.602915253072837e-03 + 6.610726409023296e-01*tone;
		a2 =  9.145065969980912e-01;
		a1 = -1.913311654114353e+00;
	}
	else if (system_sample_rate == 192000) {
		b2 = -3.585464166568015e-03 + 6.743669486369489e-01*tone;
		b1 =  1.265949991806628e-04 - 1.350007015892310e+00*tone;
		b0 =  3.712059165748678e-03 + 6.754501747565896e-01*tone;
		a2 =  9.565591410688413e-01;
		a1 = -1.956229466591808e+00;
	}
	else if (system_sample_rate == 384000) {
		b2 = -1.631804960953615e-03 + 6.821109064342416e-01*tone;
		b1 =  2.963709557351934e-05 - 1.364755109866001e+00*tone;
		b0 =  1.661442056527135e-03 + 6.825997477883989e-01*tone;
		a2 =  9.779123320614130e-01;
		a1 = -1.977835152125024e+00;
	}
	double x = input;
	double fir = b0*x + b1*x_prev + b2*x_prev_prev;
	double y = fir - a1*y_prev - a2*y_prev_prev;
	x_prev_prev = x_prev;
	x_prev = x;
	y_prev_prev = y_prev;
	y_prev = y;
	return y;
}

tone_filter_t::tone_filter_t(void) :
	x_prev(0), x_prev_prev(0), y_prev(0), y_prev_prev(0), tone(0.5) {
}

inline double diode_clipper_t::tick(int system_sample_rate, double input) {
	double u = input;
	double p = 0;

	CONST_DOUBLE_TYPE (*D_H_alpha_I_A)[2] = D_H_alpha_I_A_48000;
	TABLE_DOUBLE_TYPE D_H_B_E = D_H_B_E_48000;
	TABLE_DOUBLE_TYPE D_H_B = D_H_B_48000;
	TABLE_DOUBLE_TYPE D_H_C = D_H_C_48000;

	if (system_sample_rate == 48000) {
		D_H_alpha_I_A = D_H_alpha_I_A_48000;
		D_H_B_E = D_H_B_E_48000;
		D_H_B = D_H_B_48000;
		D_H_C = D_H_C_48000;
	}
	else if (system_sample_rate == 96000) {
		D_H_alpha_I_A = D_H_alpha_I_A_96000;
		D_H_B_E = D_H_B_E_96000;
		D_H_B = D_H_B_96000;
		D_H_C = D_H_C_96000;
	}
	else if (system_sample_rate == 192000) {
		D_H_alpha_I_A = D_H_alpha_I_A_192000;
		D_H_B_E = D_H_B_E_192000;
		D_H_B = D_H_B_192000;
		D_H_C = D_H_C_192000;
	}
	else if (system_sample_rate == 384000) {
		D_H_alpha_I_A = D_H_alpha_I_A_384000;
		D_H_B_E = D_H_B_E_384000;
		D_H_B = D_H_B_384000;
		D_H_C = D_H_C_384000;
	}

	// D*H*(alpha*eye(2) + A)*xprev
	p = *(double*)&D_H_alpha_I_A[0][0]*x_prev[0] + *(double*)&D_H_alpha_I_A[0][1]*x_prev[1];

	// (D*H*B + E)*u
	p += *(double*)&D_H_B_E*u;

	// D*H*B*uprev
	p += *(double*)&D_H_B*u_prev;

	// D*H*C*iprev
	p += *(double*)&D_H_C*i_prev;

	double i = 0.0;
	if (system_sample_rate == 48000) {
		i = I_Lookup_48000(p);
	}
	else if (system_sample_rate == 96000) {
		i = I_Lookup_96000(p);
	}
	else if (system_sample_rate == 192000) {
		i = I_Lookup_192000(p);
	}
	else if (system_sample_rate == 384000) {
		i = I_Lookup_384000(p);
	}

	double x[2] = {0, 0};

	CONST_DOUBLE_TYPE (*H_alpha_I_A)[2] = H_alpha_I_A_48000;
	CONST_DOUBLE_TYPE (*H_B)[1] = H_B_48000;
	CONST_DOUBLE_TYPE (*H_C)[1] = H_C_48000;

	if (system_sample_rate == 48000) {
		H_alpha_I_A = H_alpha_I_A_48000;
		H_B = H_B_48000;
		H_C = H_C_48000;
	}
	else if (system_sample_rate == 96000) {
		H_alpha_I_A = H_alpha_I_A_96000;
		H_B = H_B_96000;
		H_C = H_C_96000;
	}
	else if (system_sample_rate == 192000) {
		H_alpha_I_A = H_alpha_I_A_192000;
		H_B = H_B_192000;
		H_C = H_C_192000;
	}
	else if (system_sample_rate == 384000) {
		H_alpha_I_A = H_alpha_I_A_384000;
		H_B = H_B_384000;
		H_C = H_C_384000;
	}

	// H*(alpha*eye(2) + A)*xprev
	x[0] = *(double*)&H_alpha_I_A[0][0]*x_prev[0] + *(double*)&H_alpha_I_A[0][1]*x_prev[1];
	x[1] = *(double*)&H_alpha_I_A[1][0]*x_prev[0] + *(double*)&H_alpha_I_A[1][1]*x_prev[1];

	// H*B*(u + uprev)
	x[0] += *(double*)&H_B[0][0]*(u + u_prev);
	x[1] += *(double*)&H_B[1][0]*(u + u_prev);

	// H*C*(i + iprev)
	x[0] += *(double*)&H_C[0][0]*(i + i_prev);
	x[1] += *(double*)&H_C[1][0]*(i + i_prev);

	double output = x[0];

	u_prev = u;
	i_prev = i;
	x_prev[0] = x[0];
	x_prev[1] = x[1];

	return output;
}

diode_clipper_t::diode_clipper_t(void) :
	u_prev(0), i_prev(0) {
	x_prev[0] = 0;
	x_prev[1] = 0;
}

// 48000
CONST_DOUBLE_TYPE diode_clipper_t::D_H_alpha_I_A_48000[1][2] = {
	{ 0x3fd725f0339f6e04, 0xbfe46d07e63048f8 },
};
CONST_DOUBLE_TYPE diode_clipper_t::D_H_B_E_48000 = 0x3fd46d07e63048f8;
CONST_DOUBLE_TYPE diode_clipper_t::D_H_B_48000 = 0x3fd46d07e63048f8;
CONST_DOUBLE_TYPE diode_clipper_t::D_H_C_48000 = 0xc08629b5f0cb8632;
CONST_DOUBLE_TYPE diode_clipper_t::H_alpha_I_A_48000[2][2] = {
	{ 0x3fd725f0339f6e04, 0xbfe46d07e63048f8 },
	{ 0xbf8bd061e7bf06d5, 0x3fef90be786103e4 },
};
CONST_DOUBLE_TYPE diode_clipper_t::H_B_48000[2][1] = {
	{ 0x3fd46d07e63048f8 },
	{ 0x3f7bd061e7bf06b0 },
};
CONST_DOUBLE_TYPE diode_clipper_t::H_C_48000[2][1] = {
	{ 0xc08629b5f0cb8632 },
	{ 0x401c4b3a42d3e804 },
};

// 96000
CONST_DOUBLE_TYPE diode_clipper_t::D_H_alpha_I_A_96000[1][2] = {
	{ 0x3fe3cc6d863f44d9, 0xbfd86724f381764c },
};
CONST_DOUBLE_TYPE diode_clipper_t::D_H_B_E_96000 = 0x3fc86724f381764c;
CONST_DOUBLE_TYPE diode_clipper_t::D_H_B_96000 = 0x3fc86724f381764c;
CONST_DOUBLE_TYPE diode_clipper_t::D_H_C_96000 = 0xc07a589a34fd6e25;
CONST_DOUBLE_TYPE diode_clipper_t::H_alpha_I_A_96000[2][2] = {
	{ 0x3fe3cc6d863f44d9, 0xbfd86724f381764c },
	{ 0xbf809d5ff77e456d, 0x3fefbd8a802206ea },
};
CONST_DOUBLE_TYPE diode_clipper_t::H_B_96000[2][1] = {
	{ 0x3fc86724f381764c },
	{ 0x3f709d5ff77e45ca },
};
CONST_DOUBLE_TYPE diode_clipper_t::H_C_96000[2][1] = {
	{ 0xc07a589a34fd6e25 },
	{ 0x4000e6c1b4ae0816 },
};

// 192000
CONST_DOUBLE_TYPE diode_clipper_t::D_H_alpha_I_A_192000[1][2] = {
	{ 0x3fe93dc5d5bcffea, 0xbfcb08e8a90c004f },
};
CONST_DOUBLE_TYPE diode_clipper_t::D_H_B_E_192000 = 0x3fbb08e8a90c0048;
CONST_DOUBLE_TYPE diode_clipper_t::D_H_B_192000 = 0x3fbb08e8a90c0048;
CONST_DOUBLE_TYPE diode_clipper_t::D_H_C_192000 = 0xc06d1d4b55168153;
CONST_DOUBLE_TYPE diode_clipper_t::H_alpha_I_A_192000[2][2] = {
	{ 0x3fe93dc5d5bcffea, 0xbfcb08e8a90c004f },
	{ 0xbf72681baf02ba0d, 0x3fefdb2fc8a1fa8d },
};
CONST_DOUBLE_TYPE diode_clipper_t::H_B_192000[2][1] = {
	{ 0x3fbb08e8a90c0048 },
	{ 0x3f62681baf02b937 },
};
CONST_DOUBLE_TYPE diode_clipper_t::H_C_192000[2][1] = {
	{ 0xc06d1d4b55168153 },
	{ 0x3fe2b9677e9d06f1 },
};

// 384000
CONST_DOUBLE_TYPE diode_clipper_t::D_H_alpha_I_A_384000[1][2] = {
	{ 0x3fec6d9347deb10c, 0xbfbc9365c10a77a0 },
};
CONST_DOUBLE_TYPE diode_clipper_t::D_H_B_E_384000 = 0x3fac9365c10a779d;
CONST_DOUBLE_TYPE diode_clipper_t::D_H_B_384000 = 0x3fac9365c10a779d;
CONST_DOUBLE_TYPE diode_clipper_t::D_H_C_384000 = 0xc05ebc3b9e83644c;
CONST_DOUBLE_TYPE diode_clipper_t::H_alpha_I_A_384000[2][2] = {
	{ 0x3fec6d9347deb10c, 0xbfbc9365c10a77a0 },
	{ 0xbf6374b2372d409a, 0x3fefec8b4dc8d2be },
};
CONST_DOUBLE_TYPE diode_clipper_t::H_B_384000[2][1] = {
	{ 0x3fac9365c10a779d },
	{ 0x3f5374b2372d4128 },
};
CONST_DOUBLE_TYPE diode_clipper_t::H_C_384000[2][1] = {
	{ 0xc05ebc3b9e83644c },
	{ 0x3fc3caa04a4b9d3b },
};

inline double opamp_gain_t::tick(int system_sample_rate, double input) {
	double b2, b1, b0;
	b2 = b1 = b0 = 0.0;
	double a2, a1, a0;
	a2 = a1 = a0 = 0.0;
	if (system_sample_rate == 48000) {
		b2 = -9.998010385786196e-01 + 2.399522492588687e+00*dist - 2.292035574302143e+00*dist*dist;
		b1 =  1.989614213803943e-04 - 4.799522492588688e+00*dist + 4.584071148604286e+00*dist*dist;
		b0 =  1.000000000000000e+00 + 2.400000000000000e+00*dist - 2.292035574302143e+00*dist*dist;
		a2 = -9.998010385786196e-01 + 3.354537315214580e+00*dist - 2.292035574302143e+00*dist*dist;
		a1 =  1.989614213803943e-04 - 4.799522492588688e+00*dist + 4.584071148604286e+00*dist*dist;
		a0 =  1.000000000000000e+00 + 1.444985177374107e+00*dist - 2.292035574302143e+00*dist*dist;
	}
	else if (system_sample_rate == 96000) {
		b2 = -9.999005143408578e-01 + 4.799522468836118e+00*dist - 4.584299173274173e+00*dist*dist;
		b1 =  9.948565914223465e-05 - 9.599522468836119e+00*dist + 9.168598346548345e+00*dist*dist;
		b0 =  1.000000000000000e+00 + 4.800000000000001e+00*dist - 4.584299173274173e+00*dist*dist;
		a2 = -9.999005143408578e-01 + 5.754584796601570e+00*dist - 4.584299173274173e+00*dist*dist;
		a1 =  9.948565914223465e-05 - 9.599522468836119e+00*dist + 9.168598346548345e+00*dist*dist;
		a0 =  1.000000000000000e+00 + 3.844937672234548e+00*dist - 4.584299173274173e+00*dist*dist;
	}
	else if (system_sample_rate == 192000) {
		b2 = -9.999502559332236e-01 + 9.599522456958948e+00*dist - 9.168826388232544e+00*dist*dist;
		b1 =  4.974406677643524e-05 - 1.919952245695895e+01*dist + 1.833765277646509e+01*dist*dist;
		b0 =  1.000000000000000e+00 + 9.600000000000001e+00*dist - 9.168826388232544e+00*dist*dist;
		a2 = -9.999502559332236e-01 + 1.055460853906650e+01*dist - 9.168826388232544e+00*dist*dist;
		a1 =  4.974406677643524e-05 - 1.919952245695895e+01*dist + 1.833765277646509e+01*dist*dist;
		a0 =  1.000000000000000e+00 + 8.644913917892444e+00*dist - 9.168826388232544e+00*dist*dist;
	}
	else if (system_sample_rate == 384000) {
		b2 = -9.999751276572989e-01 + 1.919952245102014e+01*dist - 1.833788082665718e+01*dist*dist;
		b1 =  2.487234270108667e-05 - 3.839952245102014e+01*dist + 3.667576165331437e+01*dist*dist;
		b0 =  1.000000000000000e+00 + 1.920000000000000e+01*dist - 1.833788082665718e+01*dist*dist;
		a2 = -9.999751276572989e-01 + 2.015462041074187e+01*dist - 1.833788082665718e+01*dist*dist;
		a1 =  2.487234270108667e-05 - 3.839952245102014e+01*dist + 3.667576165331437e+01*dist*dist;
		a0 =  1.000000000000000e+00 + 1.824490204027827e+01*dist - 1.833788082665718e+01*dist*dist;
	}
	b2 /= a0;
	b1 /= a0;
	b0 /= a0;
	a2 /= a0;
	a1 /= a0;
	double x = input;
	double fir = b0*x + b1*x_prev + b2*x_prev_prev;
	double y = fir - a1*y_prev - a2*y_prev_prev;
	x_prev_prev = x_prev;
	x_prev = x;
	y_prev_prev = y_prev;
	y_prev = y;
	return 0.4*y + 0.6*dist*y;
}

opamp_gain_t::opamp_gain_t(void) :
	x_prev(0), x_prev_prev(0), y_prev(0), y_prev_prev(0), dist(0.5) {
}

inline double transistor_amplifier_t::tick(int system_sample_rate, double input) {
	double u[2];
	u[0] = input;
	u[1] = 9;
	double p[2] = {0, 0};

	CONST_DOUBLE_TYPE (*D_H_alpha_I_A)[3] = D_H_alpha_I_A_48000;
	CONST_DOUBLE_TYPE (*D_H_B_E)[2] = D_H_B_E_48000;
	CONST_DOUBLE_TYPE (*D_H_B)[2] = D_H_B_48000;
	CONST_DOUBLE_TYPE (*D_H_C)[2] = D_H_C_48000;

	if (system_sample_rate == 48000) {
		D_H_alpha_I_A = D_H_alpha_I_A_48000;
		D_H_B_E = D_H_B_E_48000;
		D_H_B = D_H_B_48000;
		D_H_C = D_H_C_48000;
	}
	else if (system_sample_rate == 96000) {
		D_H_alpha_I_A = D_H_alpha_I_A_96000;
		D_H_B_E = D_H_B_E_96000;
		D_H_B = D_H_B_96000;
		D_H_C = D_H_C_96000;
	}
	else if (system_sample_rate == 192000) {
		D_H_alpha_I_A = D_H_alpha_I_A_192000;
		D_H_B_E = D_H_B_E_192000;
		D_H_B = D_H_B_192000;
		D_H_C = D_H_C_192000;
	}
	else if (system_sample_rate == 384000) {
		D_H_alpha_I_A = D_H_alpha_I_A_384000;
		D_H_B_E = D_H_B_E_384000;
		D_H_B = D_H_B_384000;
		D_H_C = D_H_C_384000;
	}

	// D*H*(alpha*eye(3) + A)*xprev
	p[0] = *(double*)&D_H_alpha_I_A[0][0]*x_prev[0] + *(double*)&D_H_alpha_I_A[0][1]*x_prev[1] + *(double*)&D_H_alpha_I_A[0][2]*x_prev[2];
	p[1] = *(double*)&D_H_alpha_I_A[1][0]*x_prev[0] + *(double*)&D_H_alpha_I_A[1][1]*x_prev[1] + *(double*)&D_H_alpha_I_A[1][2]*x_prev[2];
	
	// (D*H*B + E)*u
	p[0] += *(double*)&D_H_B_E[0][0]*u[0] + *(double*)&D_H_B_E[0][1]*u[1];
	p[1] += *(double*)&D_H_B_E[1][0]*u[0] + *(double*)&D_H_B_E[1][1]*u[1];

	// D*H*B*uprev
	p[0] += *(double*)&D_H_B[0][0]*u_prev[0] + *(double*)&D_H_B[0][1]*u_prev[1];
	p[1] += *(double*)&D_H_B[1][0]*u_prev[0] + *(double*)&D_H_B[1][1]*u_prev[1];

	// D*H*C*iprev
	p[0] += *(double*)&D_H_C[0][0]*i_prev[0] + *(double*)&D_H_C[0][1]*i_prev[1];
	p[1] += *(double*)&D_H_C[1][0]*i_prev[0] + *(double*)&D_H_C[1][1]*i_prev[1];

	double i[2] = {0.0, 0.0};
	if (system_sample_rate == 48000) {
		i[0] = I1_Lookup_48000(p[0], p[1]);
		i[1] = I2_Lookup_48000(p[0], p[1]);
	}
	if (system_sample_rate == 96000) {
		i[0] = I1_Lookup_96000(p[0], p[1]);
		i[1] = I2_Lookup_96000(p[0], p[1]);
	}
	else if (system_sample_rate == 192000) {
		i[0] = I1_Lookup_192000(p[0], p[1]);
		i[1] = I2_Lookup_192000(p[0], p[1]);
	}
	else if (system_sample_rate == 384000) {
		i[0] = I1_Lookup_384000(p[0], p[1]);
		i[1] = I2_Lookup_384000(p[0], p[1]);
	}

	double x[3] = {0, 0, 0};

	CONST_DOUBLE_TYPE (*H_alpha_I_A)[3] = H_alpha_I_A_48000;
	CONST_DOUBLE_TYPE (*H_B)[2] = H_B_48000;
	CONST_DOUBLE_TYPE (*H_C)[2] = H_C_48000;

	if (system_sample_rate == 48000) {
		H_alpha_I_A = H_alpha_I_A_48000;
		H_B = H_B_48000;
		H_C = H_C_48000;
	}
	else if (system_sample_rate == 96000) {
		H_alpha_I_A = H_alpha_I_A_96000;
		H_B = H_B_96000;
		H_C = H_C_96000;
	}
	else if (system_sample_rate == 192000) {
		H_alpha_I_A = H_alpha_I_A_192000;
		H_B = H_B_192000;
		H_C = H_C_192000;
	}
	else if (system_sample_rate == 384000) {
		H_alpha_I_A = H_alpha_I_A_384000;
		H_B = H_B_384000;
		H_C = H_C_384000;
	}

	// H*(alpha*eye(3) + A)*xprev
	x[0] = *(double*)&H_alpha_I_A[0][0]*x_prev[0] + *(double*)&H_alpha_I_A[0][1]*x_prev[1] + *(double*)&H_alpha_I_A[0][2]*x_prev[2];
	x[1] = *(double*)&H_alpha_I_A[1][0]*x_prev[0] + *(double*)&H_alpha_I_A[1][1]*x_prev[1] + *(double*)&H_alpha_I_A[1][2]*x_prev[2];
	x[2] = *(double*)&H_alpha_I_A[2][0]*x_prev[0] + *(double*)&H_alpha_I_A[2][1]*x_prev[1] + *(double*)&H_alpha_I_A[2][2]*x_prev[2];

	// H*B*(u + uprev)
	x[0] += *(double*)&H_B[0][0]*(u[0] + u_prev[0]) + *(double*)&H_B[0][1]*(u[1] + u_prev[1]);
	x[1] += *(double*)&H_B[1][0]*(u[0] + u_prev[0]) + *(double*)&H_B[1][1]*(u[1] + u_prev[1]);
	x[2] += *(double*)&H_B[2][0]*(u[0] + u_prev[0]) + *(double*)&H_B[2][1]*(u[1] + u_prev[1]);

	// H*C*(i + iprev)
	x[0] += *(double*)&H_C[0][0]*(i[0] + i_prev[0]) + *(double*)&H_C[0][1]*(i[1] + i_prev[1]);
	x[1] += *(double*)&H_C[1][0]*(i[0] + i_prev[0]) + *(double*)&H_C[1][1]*(i[1] + i_prev[1]);
	x[2] += *(double*)&H_C[2][0]*(i[0] + i_prev[0]) + *(double*)&H_C[2][1]*(i[1] + i_prev[1]);

	double output = input - x[0] - x[1] - x[2];

	u_prev[0] = u[0];
	i_prev[0] = i[0];
	i_prev[1] = i[1];
	x_prev[0] = x[0];
	x_prev[1] = x[1];
	x_prev[2] = x[2];

	return output;
}

transistor_amplifier_t::transistor_amplifier_t(void) {
	x_prev[0] = -0.655481753;
	x_prev[1] = -4.06590807;
	x_prev[2] = 4.72138982;
	u_prev[0] = 0;
	u_prev[1] = 9;
	i_prev[0] = 2.0960507e-6;
	i_prev[1] = 4.1921015e-4;
}

// 48000
CONST_DOUBLE_TYPE transistor_amplifier_t::D_H_alpha_I_A_48000[2][3] = {
	{ 0xbfef8fcbfe66f3c0, 0x3f817c2028c647a8, 0x3f4bae7e1a0a9316 },
	{ 0xbff9ae4f3be3385a, 0xbfe47edad9a07b94, 0xbfc2b6f295e5459e },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::D_H_B_E_48000[2][2] = {
	{ 0x3fefc7e5ff3379e1, 0x3f714e0a1b8e593c },
	{ 0x3fe9ae4f3be3385d, 0xbfe7660303f334e4 },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::D_H_B_48000[2][2] = {
	{ 0xbf7c0d0066430f64, 0x3f714e0a1b8e593c },
	{ 0x3fe9ae4f3be3385d, 0xbfe7660303f334e4 },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::D_H_C_48000[2][2] = {
	{ 0xc06b83a0fa2c7006, 0xc0451fc356a343f0 },
	{ 0xc0663bb024839f76, 0x40bc9006ae52620f },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::H_alpha_I_A_48000[3][3] = {
	{ 0x3fef8fcbfe66f3c0, 0xbf817c2028c647a8, 0xbf4bae7e1a0a9316 },
	{ 0xbff9ae4f3be3385a, 0xbfe47edad9a07b94, 0xbfc2b6f295e5459e },
	{ 0xbf162531ae6ea55e, 0xbf14631328313814, 0x3feffca2f397aec1 },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::H_B_48000[3][2] = {
	{ 0x3f7c0d0066430f64, 0xbf714e0a1b8e593c },
	{ 0x3fe9ae4f3be3385d, 0xbfe7660303f334e4 },
	{ 0x3f062531ae6e9da8, 0x3f255bf2b2d58498 },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::H_C_48000[3][2] = {
	{ 0x406b83a0fa2c7006, 0x40451fc356a343f0 },
	{ 0xc0663bb024839f76, 0x40bc9006ae52620f },
	{ 0xbf832c165103a5b3, 0xbffa12bdc34da45b },
};

// 96000
CONST_DOUBLE_TYPE transistor_amplifier_t::D_H_alpha_I_A_96000[2][3] = {
	{ 0xbfefafb7fad26252, 0x3f7dc96b724050ea, 0x3f469effc3e1dbd8 },
	{ 0xbff5dfeae7e73a94, 0xbfd94f8563ed82e9, 0xbfbfd98a22e17782 },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::D_H_B_E_96000[2][2] = {
	{ 0x3fefd7dbfd693123, 0x3f6c478d0f9fe8d4 },
	{ 0x3fe5dfeae7e73a91, 0xbfe3e886e6c645d4 },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::D_H_B_96000[2][2] = {
	{ 0xbf7412014b676e7b, 0x3f6c478d0f9fe8d4 },
	{ 0x3fe5dfeae7e73a91, 0xbfe3e886e6c645d4 },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::D_H_C_96000[2][2] = {
	{ 0xc05b917269bae9ea, 0xc04142abd8c959dc },
	{ 0xc052f01c7d563e0e, 0x40b84d58acb5083d },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::H_alpha_I_A_96000[3][3] = {
	{ 0x3fefafb7fad26252, 0xbf7dc96b724050ea, 0xbf469effc3e1dbd8 },
	{ 0xbff5dfeae7e73a94, 0xbfd94f8563ed82e9, 0xbfbfd98a22e17782 },
	{ 0xbf1218cc9cb4c1ce, 0xbf115913aec71160, 0x3feffe4c53e0b165 },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::H_B_96000[3][2] = {
	{ 0x3f7412014b676e7b, 0xbf6c478d0f9fe8d4 },
	{ 0x3fe5dfeae7e73a91, 0xbfe3e886e6c645d4 },
	{ 0x3f0218cc9cb4b296, 0x3f122bca8417629d },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::H_C_96000[3][2] = {
	{ 0x405b917269bae9ea, 0x404142abd8c959dc },
	{ 0xc052f01c7d563e0e, 0x40b84d58acb5083d },
	{ 0xbf6f55a9c624ff5b, 0xbfe62e74b63e8be0 },
};

// 192000
CONST_DOUBLE_TYPE transistor_amplifier_t::D_H_alpha_I_A_192000[2][3] = {
	{ 0xbfefc80871df4cb8, 0x3f76f38a6eac1e68, 0x3f410f9b32110aaf },
	{ 0xbff0dad9a9466642, 0xbfb314177358204b, 0xbfb8874e9679d956 },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::D_H_B_E_192000[2][2] = {
	{ 0x3fefe40438efa65a, 0x3f6553cf6f2dce54 },
	{ 0x3fe0dad9a9466645, 0xbfdea99191e9f53b },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::D_H_B_192000[2][2] = {
	{ 0xbf6bfbc71059a58f, 0x3f6553cf6f2dce54 },
	{ 0x3fe0dad9a9466645, 0xbfdea99191e9f53b },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::D_H_C_192000[2][2] = {
	{ 0xc04b9bf8d19372a1, 0xc03a08ceb7376a5d },
	{ 0xc03d2f22ebef7c1e, 0x40b2b6ff194f0bec },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::H_alpha_I_A_192000[3][3] = {
	{ 0x3fefc80871df4cb8, 0xbf76f38a6eac1e68, 0xbf410f9b32110aaf },
	{ 0xbff0dad9a9466642, 0xbfb314177358204b, 0xbfb8874e9679d956 },
	{ 0xbf0b4c2b834ec48c, 0xbf0ab86fc155eb36, 0x3fefff22cf2230f3 },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::H_B_192000[3][2] = {
	{ 0x3f6bfbc71059a58f, 0xbf6553cf6f2dce54 },
	{ 0x3fe0dad9a9466645, 0xbfdea99191e9f53b },
	{ 0x3efb4c2b834ecfa0, 0x3efbfc2cb5a2a0bc },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::H_C_192000[3][2] = {
	{ 0x404b9bf8d19372a1, 0x403a08ceb7376a5d },
	{ 0xc03d2f22ebef7c1e, 0x40b2b6ff194f0bec },
	{ 0xbf57a1fc89531033, 0xbfd114aa49dc829a },
};

// 384000
CONST_DOUBLE_TYPE transistor_amplifier_t::D_H_alpha_I_A_384000[2][3] = {
	{ 0xbfefdbabeb153e42, 0x3f6f737322e39821, 0x3f3720570363aaf5 },
	{ 0xbfe718c88d9f2434, 0x3fd0e5a9633cf415, 0xbfb0cd4a0344b84c },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::D_H_B_E_384000[2][2] = {
	{ 0x3fefedd5f58a9f22, 0x3f5ce8a14078141f },
	{ 0x3fd718c88d9f2432, 0xbfd500c2a5e05e58 },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::D_H_B_384000[2][2] = {
	{ 0xbf622a0a7560ddaf, 0x3f5ce8a14078141f },
	{ 0x3fd718c88d9f2432, 0xbfd500c2a5e05e58 },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::D_H_C_384000[2][2] = {
	{ 0xc03ba4791414907c, 0xc031a4fc6b994a48 },
	{ 0xc023fef950f68e6e, 0x40a9a36d9b7c632b },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::H_alpha_I_A_384000[3][3] = {
	{ 0x3fefdbabeb153e42, 0xbf6f737322e39821, 0xbf3720570363aaf5 },
	{ 0xbfe718c88d9f2434, 0x3fd0e5a9633cf415, 0xbfb0cd4a0344b84c },
	{ 0xbf0280459c4f982a, 0xbf024da8dd6eca83, 0x3fefff8fa3633bb8 },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::H_B_384000[3][2] = {
	{ 0x3f622a0a7560ddaf, 0xbf5ce8a14078141f },
	{ 0x3fd718c88d9f2432, 0xbfd500c2a5e05e58 },
	{ 0x3ef280459c4fc934, 0x3ee32b2359bcd93e },
};
CONST_DOUBLE_TYPE transistor_amplifier_t::H_C_384000[3][2] = {
	{ 0x403ba4791414907c, 0x4031a4fc6b994a48 },
	{ 0xc023fef950f68e6e, 0x40a9a36d9b7c632b },
	{ 0xbf400469a7bc840c, 0xbfb76628a70b072f },
};

input_buffer_t::input_buffer_t(void) : 
	x_prev(0), x_prev_prev(0), y_prev(0), y_prev_prev(0) {
	double R1a = 470e3;
	double R1b = 88*10e3;
	double R1 = R1a*R1b/(R1a + R1b);
	tao_1 = 0.047e-6*R1;
	tao_2 = 0.47e-6*100e3;
}

inline double input_buffer_t::tick(int system_sample_rate, double input) {
	double T = 1.0/system_sample_rate;
	double b2 = 4*tao_1*tao_2;
	double b1 = -8*tao_1*tao_2;
	double b0 = 4*tao_1*tao_2;
	double a2 = 4*tao_1*tao_2 - 2*T*tao_2 - 2*T*tao_1 + T*T;
	double a1 = 2*T*T - 8*tao_1*tao_2;
	double a0 = 2*T*tao_1 + 2*T*tao_2 + 4*tao_1*tao_2 + T*T;
	b2 /= a0;
	b1 /= a0;
	b0 /= a0;
	a2 /= a0;
	a1 /= a0;
	double x = input;
	double fir = b0*x + b1*x_prev + b2*x_prev_prev;
	double y = fir - a1*y_prev - a2*y_prev_prev;
	x_prev_prev = x_prev;
	x_prev = x;
	y_prev_prev = y_prev;
	y_prev = y;
	return y;
}

simulation_t::simulation_t() {
	pow_opt = new pow_opt_t;
	input_buffer = new input_buffer_t;
	transistor_amplifier = new transistor_amplifier_t;
	opamp_gain = new opamp_gain_t;
	diode_clipper = new diode_clipper_t;
	tone_filter = new tone_filter_t;
	gain = new gain_t;
	mixer = new mixer_t;
	output_buffer = new output_buffer_t;
}

simulation_t::~simulation_t() {
	delete pow_opt;
	delete input_buffer;
	delete transistor_amplifier;
	delete opamp_gain;
	delete diode_clipper;
	delete tone_filter;
	delete gain;
	delete mixer;
	delete output_buffer;
}

void simulation_t::set_dist(double dist) {
	opamp_gain->dist = dist;
}

void simulation_t::set_tone(double tone) {
	tone_filter->tone = pow_opt->pow_opt(tone, 1.2);
}

void simulation_t::set_level(double level) {
	gain->level = level;
}

void simulation_t::set_mix(double mix){
	mixer->mix = mix;
}


double simulation_t::tick(int system_sample_rate, double input) {
	double signal = input;
	signal = input_buffer->tick(system_sample_rate, signal);
	signal = transistor_amplifier->tick(system_sample_rate, signal);
	signal = opamp_gain->tick(system_sample_rate, signal);
	signal = diode_clipper->tick(system_sample_rate, signal);
	signal = tone_filter->tick(system_sample_rate, signal);
	signal = output_buffer->tick(system_sample_rate, signal);
	signal = mixer->tick(system_sample_rate, input, signal);
	signal = gain->tick(system_sample_rate, signal);
	return signal;
}

}
