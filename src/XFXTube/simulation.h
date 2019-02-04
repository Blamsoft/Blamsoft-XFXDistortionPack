//------------------------------------------------------------------------
//  XFX Distortion Pack
//  Copyright (C) 2019  Blamsoft, Inc.
//------------------------------------------------------------------------
#define TABLE_SAMPLE_COUNT 1001

class tube_circuit_t {
private:
	// tables
	float *ua_table;
	float *uk_table;
	// circuit
	double R1;
	double R2;
	double Rg;
	double Rk;
	double Ra;
	double Ck;
	double UN;
	double RL;
	// test
	int counter;
	double Uc1m_min;
	double Uc1m_max;
	double Uin_min;
	double Uin_max;
	// tube model
	int model;
	double MU;
	double EX;
	double KG1;
	double KP;
	double KVB;
	// variables
	double RGI;
	double Ia;
	double Ig;
	double Ua;
	double Ug;
	double Uk;
	double Uc1m;
	double Ua_prev;
	double Uk_prev;
	// optimization
	double Ia_opt;
	double Ua_opt;
	double Uk_opt;
	double Ug_opt;
	double Uin_prev;
	double output_prev;
	// functions
	double grid_current(double Ug, double Uk, double Ig); 
	double plate_current(int system_sample_rate, double Ug, double Uk, double Ua, double Uk_prev, double Uin);
	double Ua_lookup(double Uk_prev, double Uin);
	double Uk_lookup(double Uk_prev, double Uin);
	double Uc1m_lookup(int system_sample_rate, double Uk_prev, double Uin);
	double Ug_lookup(int system_sample_rate, double Uk_prev, double Uin);
	double Ig_lookup(int system_sample_rate, double Uk_prev, double Uin);
	double Ia_lookup(int system_sample_rate, double Uk_prev, double Uin);
public:
	double output_bias;
	double input_gain;
	double output_gain;
	tube_circuit_t(void);
	void set_tables(float *my_ua_table, float *my_uk_table);
	void set_tube_model(int system_sample_rate, int model);
	double tick(int system_sample_rate, double input);
};

class simulation_t {
private:
	tube_circuit_t *tube_circuit;
public:
	simulation_t();
	~simulation_t();
	void set_tables(float *my_ua_table, float *my_uk_table);
	void set_tube_model(int system_sample_rate, int my_model);
	double tick(int system_sample_rate, double input);
};

