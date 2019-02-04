//------------------------------------------------------------------------
//  XFX Distortion Pack
//  Copyright (C) 2019  Blamsoft, Inc.
//------------------------------------------------------------------------
#define BATCH_SIZE 64
#define PI 3.14159265359

namespace XFXTube {

class tone_stack_circuit_t {
private:
	static const double C1;
	static const double C2;
	static const double C3;
	static const double R1;
	static const double R2;
	static const double R3;
	static const double R4;
	// variables
	double B0, B1, B2, B3;
	double A0, A1, A2, A3;
	double x_n_1, x_n_2, x_n_3;
	double y_n_1, y_n_2, y_n_3;
	double bass_prev, mid_prev, treble_prev;
	int system_sample_rate_prev_pots;
	int system_sample_rate_prev_tick;
	// functions
public:
	tone_stack_circuit_t(void);
	void set_pot_values(int system_sample_rate, double bass, double mid, double treble);
	double tick(int system_sample_rate, double input); // ??? add left and right
};

class bass_boost_t {
private:
	double x_n_1;
	double y_n_1;
	double fc;
	double fc_prev;
	double glo;
	double glo_prev;
	double glo_1_2;
	double inv_glo_1_2;
	double cot_opt;
public:
	bass_boost_t(void);
	double tick(int system_sample_rate, double input, int model);
};

class dsp_t {
private:
	int trace_line;
	class circular_buffer_t *in_samples_l;
	class circular_buffer_t *in_samples_r;
	class circular_buffer_t *up_samples_l;
	class circular_buffer_t *up_samples_r;
	class circular_buffer_t *dist_samples_l;
	class circular_buffer_t *dist_samples_r;
	class circular_buffer_t *out_samples_l;
	class circular_buffer_t *out_samples_r;
	class circular_buffer_t *dry_delay_l;
	class circular_buffer_t *dry_delay_r;
	class resample_t *resampler;
	double d_up_l;
	double d_dn_l;
	double d_up_r;
	double d_dn_r;
	tone_stack_circuit_t *tone_stack_l;
	tone_stack_circuit_t *tone_stack_r;
	class simulation_t *simulation_l;
	class simulation_t *simulation_r;
	bass_boost_t *bass_boost_l;
	bass_boost_t *bass_boost_r;
	int model_prev;
	int quality_prev;
	int onoffbypass_prev;
	bool silent[2];
	double my_dist;
	double my_level;
	double dist_with_cv_value_prev;
	double level_with_cv_value_prev;
	// tables
	bool tables_loaded;
	float *ua_table;
	float *uk_table;
	// GUI Interface
	class data_t const *const properties;
	class outputs_t *const outputs;
	// functions
	bool load_tables(int internal_sample_rate);
public:
	// Public Interface
	dsp_t(data_t const *const properties_init, outputs_t *const outputs_init);
	~dsp_t();
	void reset(void);
	void init(dsp_t const *const prev);
	void process(TJBox_AudioSample **input_buffers, TJBox_AudioSample **output_buffers, int batch_size);
	void transport(double play_position);
};

}
