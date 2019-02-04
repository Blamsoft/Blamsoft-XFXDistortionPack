//------------------------------------------------------------------------
//  XFX Distortion Pack
//  Copyright (C) 2019  Blamsoft, Inc.
//------------------------------------------------------------------------
#define CONST_DOUBLE_TYPE unsigned long long int
#define TABLE_DOUBLE_TYPE unsigned long long int

namespace XFXGrunge {   

class pow_opt_t {
private:
	double x_prev;
	double y_prev;
	double r_prev;
public:
	inline double pow_opt(double x, double y);
	pow_opt_t(void) : x_prev(0), y_prev(0), r_prev(0) {
	}
};

class output_buffer_t {
private:
	double tao_1, tao_2;
	double x_prev, x_prev_prev;
	double y_prev, y_prev_prev;
public:
	double tick(int system_sample_rate, double input);
	output_buffer_t(void);
};

class gain_t {
private:
public:
	double level;
	double tick(int system_sample_rate, double input);
	gain_t(void);
};

class mixer_t {
private:
public:
	double mix;
	double tick(int system_sample_rate, double input1, double input2);
	mixer_t(void);
};

class tone_filter_t {
private:
	double x_prev, x_prev_prev;
	double y_prev, y_prev_prev;
public:
	double tone;
	double tick(int system_sample_rate, double input);
	tone_filter_t(void);
};

class diode_clipper_t {
private:
	// 48000
	static CONST_DOUBLE_TYPE D_H_alpha_I_A_48000[1][2];
	static CONST_DOUBLE_TYPE D_H_B_E_48000;
	static CONST_DOUBLE_TYPE D_H_B_48000;
	static CONST_DOUBLE_TYPE D_H_C_48000;
	static CONST_DOUBLE_TYPE H_alpha_I_A_48000[2][2];
	static CONST_DOUBLE_TYPE H_B_48000[2][1];
	static CONST_DOUBLE_TYPE H_C_48000[2][1];
	// 96000
	static CONST_DOUBLE_TYPE D_H_alpha_I_A_96000[1][2];
	static CONST_DOUBLE_TYPE D_H_B_E_96000;
	static CONST_DOUBLE_TYPE D_H_B_96000;
	static CONST_DOUBLE_TYPE D_H_C_96000;
	static CONST_DOUBLE_TYPE H_alpha_I_A_96000[2][2];
	static CONST_DOUBLE_TYPE H_B_96000[2][1];
	static CONST_DOUBLE_TYPE H_C_96000[2][1];
	// 192000
	static CONST_DOUBLE_TYPE D_H_alpha_I_A_192000[1][2];
	static CONST_DOUBLE_TYPE D_H_B_E_192000;
	static CONST_DOUBLE_TYPE D_H_B_192000;
	static CONST_DOUBLE_TYPE D_H_C_192000;
	static CONST_DOUBLE_TYPE H_alpha_I_A_192000[2][2];
	static CONST_DOUBLE_TYPE H_B_192000[2][1];
	static CONST_DOUBLE_TYPE H_C_192000[2][1];
	// 384000
	static CONST_DOUBLE_TYPE D_H_alpha_I_A_384000[1][2];
	static CONST_DOUBLE_TYPE D_H_B_E_384000;
	static CONST_DOUBLE_TYPE D_H_B_384000;
	static CONST_DOUBLE_TYPE D_H_C_384000;
	static CONST_DOUBLE_TYPE H_alpha_I_A_384000[2][2];
	static CONST_DOUBLE_TYPE H_B_384000[2][1];
	static CONST_DOUBLE_TYPE H_C_384000[2][1];
	double x_prev[2];
	double u_prev;
	double i_prev;
public:
	double tick(int system_sample_rate, double input);
	diode_clipper_t(void);
};

class opamp_gain_t {
private:
	double x_prev, x_prev_prev;
	double y_prev, y_prev_prev;
public:
	double dist;
	double tick(int system_sample_rate, double input);
	opamp_gain_t(void);
};

class transistor_amplifier_t {
private:
	// 48000
	static CONST_DOUBLE_TYPE D_H_alpha_I_A_48000[2][3];
	static CONST_DOUBLE_TYPE D_H_B_E_48000[2][2];
	static CONST_DOUBLE_TYPE D_H_B_48000[2][2];
	static CONST_DOUBLE_TYPE D_H_C_48000[2][2];
	static CONST_DOUBLE_TYPE H_alpha_I_A_48000[3][3];
	static CONST_DOUBLE_TYPE H_B_48000[3][2];
	static CONST_DOUBLE_TYPE H_C_48000[3][2];
	// 96000
	static CONST_DOUBLE_TYPE D_H_alpha_I_A_96000[2][3];
	static CONST_DOUBLE_TYPE D_H_B_E_96000[2][2];
	static CONST_DOUBLE_TYPE D_H_B_96000[2][2];
	static CONST_DOUBLE_TYPE D_H_C_96000[2][2];
	static CONST_DOUBLE_TYPE H_alpha_I_A_96000[3][3];
	static CONST_DOUBLE_TYPE H_B_96000[3][2];
	static CONST_DOUBLE_TYPE H_C_96000[3][2];
	// 192000
	static CONST_DOUBLE_TYPE D_H_alpha_I_A_192000[2][3];
	static CONST_DOUBLE_TYPE D_H_B_E_192000[2][2];
	static CONST_DOUBLE_TYPE D_H_B_192000[2][2];
	static CONST_DOUBLE_TYPE D_H_C_192000[2][2];
	static CONST_DOUBLE_TYPE H_alpha_I_A_192000[3][3];
	static CONST_DOUBLE_TYPE H_B_192000[3][2];
	static CONST_DOUBLE_TYPE H_C_192000[3][2];
	// 384000
	static CONST_DOUBLE_TYPE D_H_alpha_I_A_384000[2][3];
	static CONST_DOUBLE_TYPE D_H_B_E_384000[2][2];
	static CONST_DOUBLE_TYPE D_H_B_384000[2][2];
	static CONST_DOUBLE_TYPE D_H_C_384000[2][2];
	static CONST_DOUBLE_TYPE H_alpha_I_A_384000[3][3];
	static CONST_DOUBLE_TYPE H_B_384000[3][2];
	static CONST_DOUBLE_TYPE H_C_384000[3][2];
	double x_prev[3];
	double u_prev[2];
	double i_prev[2];
public:
	double tick(int system_sample_rate, double input);
	transistor_amplifier_t(void);
};

class input_buffer_t {
private:
	double tao_1, tao_2;
	double x_prev, x_prev_prev;
	double y_prev, y_prev_prev;
public:
	double tick(int system_sample_rate, double input);
	input_buffer_t(void);
};

class simulation_t {
private:
	pow_opt_t *pow_opt;
	input_buffer_t *input_buffer;
	transistor_amplifier_t *transistor_amplifier;
	opamp_gain_t *opamp_gain;
	diode_clipper_t *diode_clipper;
	tone_filter_t *tone_filter;
	gain_t *gain;
	mixer_t *mixer;
	output_buffer_t *output_buffer;
public:
	void set_dist(double dist);
	void set_tone(double tone);
	void set_level(double level);
	void set_mix(double mix);
	double tick(int system_sample_rate, double input);
	simulation_t();
	~simulation_t();
};

inline int quickFloor(double value) {
	if (value < 0) {
		return (int)value - 1;
	}
	else {
		return (int)value;
	}
}

}
