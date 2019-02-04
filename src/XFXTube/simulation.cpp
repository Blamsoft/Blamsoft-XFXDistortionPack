//------------------------------------------------------------------------
//  XFX Distortion Pack
//  Copyright (C) 2019  Blamsoft, Inc.
//------------------------------------------------------------------------
#include <math.h>
#include <string>
#include "../common/types.h"
#include "simulation.h"
#include "properties.h"

#define fabs(x) ((x) > 0 ? (x) : -(x))
#define sign(x) (((x) > 0) ? 1.0 : -1.0)

// --- Private ---
/*
inline double pow_lookup(double x, double y) {
	double findex = x/POW_STEP_SIZE;
	if (x < 0) {
		return 0.0;
	}
	#if BLAM_DEBUG
	if (x > 20) {
		WriteDebug("findex: %f\n", x);
	}
	#endif
	int floored = (int)findex;
	double frac = findex - floored; 
	double val_1;
	double val_2;
	if (y == 1.3) {
		val_1 = *(double*)(pow130_table+floored);
		val_2 = *(double*)(pow130_table+floored+1);
	}
	else if (y == 1.35) {
		val_1 = *(double*)(pow135_table+floored);
		val_2 = *(double*)(pow135_table+floored+1);
	}
	else if (y == 1.4) {
		val_1 = *(double*)(pow140_table+floored);
		val_2 = *(double*)(pow140_table+floored+1);
	}
	else {
		return 0.0;
	}
	return (1 - frac)*val_1 + frac*val_2;
}
*/

inline double Uin_index_lookup(double Uin) {
	return ((TABLE_SAMPLE_COUNT-1)/100.0)*(Uin + 50.0);
}

double tube_circuit_t::Ua_lookup(double my_Uc1m, double Uin) {
	double my_Ua;
	double Uc1m_index = ((TABLE_SAMPLE_COUNT-1)/7.0)*my_Uc1m;
	if (Uc1m_index < 1.0) {
		Uc1m_index = 1.0;
		//WriteDebug("Ua, Uc1m_index < 0: %d\n", (int)(Uc1m_index + 0.5));
	}
	else if (Uc1m_index > TABLE_SAMPLE_COUNT-2) {
		Uc1m_index = TABLE_SAMPLE_COUNT-2;
		//WriteDebug("Ua, Uc1m_index > TABLE_SAMPLE_COUNT-1: %d\n", (int)(Uc1m_index + 0.5));
	}
	int j = (int)(Uc1m_index + 0.5);
	double delta_j = Uc1m_index - j + 1.0;
	double delta_1_j = delta_j - 1.0;
	double delta_2_j = delta_j - 2.0;
	double Uin_index = Uin_index_lookup(Uin);
	if (Uin_index < 1.0) {
		Uin_index = 1.0;
		//WriteDebug("Ua, Uin_index < 1.0: %d\n", (int)(Uin_index + 0.5));
	}
	else if (Uin_index > TABLE_SAMPLE_COUNT-2) {
		Uin_index = TABLE_SAMPLE_COUNT-2;
		//WriteDebug("Ua, Uin_index > TABLE_SAMPLE_COUNT-1: %d\n", (int)(Uin_index + 0.5));
	}
	int i = (int)(Uin_index + 0.5);
	double delta_i = Uin_index - i + 1.0;
	double delta_1_i = delta_i - 1.0;
	double delta_2_i = delta_i - 2.0;
	double Ua1, Ua2, Ua3;
	Ua1 = 0.5*delta_1_i*delta_2_i*ua_table[(i-1)*TABLE_SAMPLE_COUNT + j-1] - delta_i*delta_2_i*ua_table[i*TABLE_SAMPLE_COUNT + j-1] + 0.5*delta_i*delta_1_i*ua_table[(i+1)*TABLE_SAMPLE_COUNT + j-1];
	Ua2 = 0.5*delta_1_i*delta_2_i*ua_table[(i-1)*TABLE_SAMPLE_COUNT + j+0] - delta_i*delta_2_i*ua_table[i*TABLE_SAMPLE_COUNT + j+0] + 0.5*delta_i*delta_1_i*ua_table[(i+1)*TABLE_SAMPLE_COUNT + j+0];
	Ua3 = 0.5*delta_1_i*delta_2_i*ua_table[(i-1)*TABLE_SAMPLE_COUNT + j+1] - delta_i*delta_2_i*ua_table[i*TABLE_SAMPLE_COUNT + j+1] + 0.5*delta_i*delta_1_i*ua_table[(i+1)*TABLE_SAMPLE_COUNT + j+1];
	my_Ua = 0.5*delta_1_j*delta_2_j*Ua1 - delta_j*delta_2_j*Ua2 + 0.5*delta_j*delta_1_j*Ua3;
	return my_Ua;
}


double tube_circuit_t::Uk_lookup(double my_Uc1m, double Uin) {
	double my_Uk;
	double Uc1m_index = ((TABLE_SAMPLE_COUNT-1)/7.0)*my_Uc1m;
	if (Uc1m_index < 1.0) {
		Uc1m_index = 1.0;
		//WriteDebug("Uk, Uc1m_index < 0: %d\n", (int)(Uc1m_index + 0.5));
	}
	else if (Uc1m_index > TABLE_SAMPLE_COUNT-2) {
		Uc1m_index = TABLE_SAMPLE_COUNT-2;
		//WriteDebug("Uk, Uc1m_index > TABLE_SAMPLE_COUNT-1: %d\n", (int)(Uc1m_index + 0.5));
	}
	int j = (int)(Uc1m_index + 0.5);
	double delta_j = Uc1m_index - j + 1.0;
	double delta_1_j = delta_j - 1.0;
	double delta_2_j = delta_j - 2.0;
	double Uin_index = Uin_index_lookup(Uin);
	if (Uin_index < 1.0) {
		Uin_index = 1.0;
		//WriteDebug("Uk, Uin_index < 1.0: %d\n", (int)(Uin_index + 0.5));
	}
	else if (Uin_index > TABLE_SAMPLE_COUNT-2) {
		Uin_index = TABLE_SAMPLE_COUNT-2;
		//WriteDebug("Uk, Uin_index > TABLE_SAMPLE_COUNT-1: %d\n", (int)(Uin_index + 0.5));
	}
	int i = (int)(Uin_index + 0.5);
	double delta_i = Uin_index - i + 1.0;
	double delta_1_i = delta_i - 1.0;
	double delta_2_i = delta_i - 2.0;
	double Uk1, Uk2, Uk3;
	Uk1 = 0.5*delta_1_i*delta_2_i*uk_table[(i-1)*TABLE_SAMPLE_COUNT + j-1] - delta_i*delta_2_i*uk_table[i*TABLE_SAMPLE_COUNT + j-1] + 0.5*delta_i*delta_1_i*uk_table[(i+1)*TABLE_SAMPLE_COUNT + j-1];
	Uk2 = 0.5*delta_1_i*delta_2_i*uk_table[(i-1)*TABLE_SAMPLE_COUNT + j+0] - delta_i*delta_2_i*uk_table[i*TABLE_SAMPLE_COUNT + j+0] + 0.5*delta_i*delta_1_i*uk_table[(i+1)*TABLE_SAMPLE_COUNT + j+0];
	Uk3 = 0.5*delta_1_i*delta_2_i*uk_table[(i-1)*TABLE_SAMPLE_COUNT + j+1] - delta_i*delta_2_i*uk_table[i*TABLE_SAMPLE_COUNT + j+1] + 0.5*delta_i*delta_1_i*uk_table[(i+1)*TABLE_SAMPLE_COUNT + j+1];
	my_Uk = 0.5*delta_1_j*delta_2_j*Uk1 - delta_j*delta_2_j*Uk2 + 0.5*delta_j*delta_1_j*Uk3;
	return my_Uk;
}

/*
double tube_circuit_t::Uc1m_lookup(int system_sample_rate, int model, double my_Uc1m, double Uin) {
	double my_value;
	double Uc1m_index = (TABLE_SAMPLE_COUNT/7.0)*my_Uc1m;
	if (Uc1m_index < 0) {
		Uc1m_index = 0;
		//WriteDebug("Uc1m, Uc1m_index < 0: %f %f\n", my_Uc1m, Uin);
	}
	else if (Uc1m_index > TABLE_SAMPLE_COUNT) {
		Uc1m_index = TABLE_SAMPLE_COUNT;
		//WriteDebug("Uc1m, Uc1m_index > TABLE_SAMPLE_COUNT: %f %f\n", my_Uc1m, Uin);
	}
	int i = (int)Uc1m_index;
	double Uin_index = Uin_index_lookup(model, Uin);
	if (Uin_index < 0) {
		Uin_index = 0;
		//WriteDebug("Uc1m, Uin_index < 0: %f %f\n", my_Uc1m, Uin);
	}
	else if (Uin_index > TABLE_SAMPLE_COUNT) {
		Uin_index = TABLE_SAMPLE_COUNT;
		//WriteDebug("Uc1m, Uin_index > TABLE_SAMPLE_COUNT: %f %f\n", my_Uc1m, Uin);
	}
	int j = (int)Uin_index;
	double frac = Uc1m_index - i;
	double value1, value2;
	switch(model) {
		case MODEL_12AT7:
			switch(system_sample_rate) {
				case 48000:
					value1 = (1-frac)*(*(double*)&Ua_table_a_48000[i][j]) + frac*(*(double*)&Ua_table_a_48000[i+1][j]);
					value2 = (1-frac)*(*(double*)&Ua_table_a_48000[i][j+1]) + frac*(*(double*)&Ua_table_a_48000[i+1][j+1]);
					break;
				case 96000:
					value1 = (1-frac)*(*(double*)&Ua_table_a_96000[i][j]) + frac*(*(double*)&Ua_table_a_96000[i+1][j]);
					value2 = (1-frac)*(*(double*)&Ua_table_a_96000[i][j+1]) + frac*(*(double*)&Ua_table_a_96000[i+1][j+1]);
					break;
				case 192000:
					value1 = (1-frac)*(*(double*)&Ua_table_a_192000[i][j]) + frac*(*(double*)&Ua_table_a_192000[i+1][j]);
					value2 = (1-frac)*(*(double*)&Ua_table_a_192000[i][j+1]) + frac*(*(double*)&Ua_table_a_192000[i+1][j+1]);
					break;
				case 384000:
					value1 = (1-frac)*(*(double*)&Ua_table_a_384000[i][j]) + frac*(*(double*)&Ua_table_a_384000[i+1][j]);
					value2 = (1-frac)*(*(double*)&Ua_table_a_384000[i][j+1]) + frac*(*(double*)&Ua_table_a_384000[i+1][j+1]);
					break;
			}
			break;
		case MODEL_12AU7:
			switch(system_sample_rate) {
				case 48000:
					value1 = (1-frac)*(*(double*)&Ua_table_b_48000[i][j]) + frac*(*(double*)&Ua_table_b_48000[i+1][j]);
					value2 = (1-frac)*(*(double*)&Ua_table_b_48000[i][j+1]) + frac*(*(double*)&Ua_table_b_48000[i+1][j+1]);
					break;
				case 96000:
					value1 = (1-frac)*(*(double*)&Ua_table_b_96000[i][j]) + frac*(*(double*)&Ua_table_b_96000[i+1][j]);
					value2 = (1-frac)*(*(double*)&Ua_table_b_96000[i][j+1]) + frac*(*(double*)&Ua_table_b_96000[i+1][j+1]);
					break;
				case 192000:
					value1 = (1-frac)*(*(double*)&Uc1m_table_b_192000[i][j]) + frac*(*(double*)&Uc1m_table_b_192000[i+1][j]);
					value2 = (1-frac)*(*(double*)&Uc1m_table_b_192000[i][j+1]) + frac*(*(double*)&Uc1m_table_b_192000[i+1][j+1]);
					break;
				case 384000:
					value1 = (1-frac)*(*(double*)&Ua_table_b_384000[i][j]) + frac*(*(double*)&Ua_table_b_384000[i+1][j]);
					value2 = (1-frac)*(*(double*)&Ua_table_b_384000[i][j+1]) + frac*(*(double*)&Ua_table_b_384000[i+1][j+1]);
					break;
			}
			break;
		case MODEL_12AX7:
			switch(system_sample_rate) {
				case 48000:
					value1 = (1-frac)*(*(double*)&Ua_table_c_48000[i][j]) + frac*(*(double*)&Ua_table_c_48000[i+1][j]);
					value2 = (1-frac)*(*(double*)&Ua_table_c_48000[i][j+1]) + frac*(*(double*)&Ua_table_c_48000[i+1][j+1]);
					break;
				case 96000:
					value1 = (1-frac)*(*(double*)&Ua_table_c_96000[i][j]) + frac*(*(double*)&Ua_table_c_96000[i+1][j]);
					value2 = (1-frac)*(*(double*)&Ua_table_c_96000[i][j+1]) + frac*(*(double*)&Ua_table_c_96000[i+1][j+1]);
					break;
				case 192000:
					value1 = (1-frac)*(*(double*)&Ua_table_c_192000[i][j]) + frac*(*(double*)&Ua_table_c_192000[i+1][j]);
					value2 = (1-frac)*(*(double*)&Ua_table_c_192000[i][j+1]) + frac*(*(double*)&Ua_table_c_192000[i+1][j+1]);
					break;
				case 384000:
					value1 = (1-frac)*(*(double*)&Ua_table_c_384000[i][j]) + frac*(*(double*)&Ua_table_c_384000[i+1][j]);
					value2 = (1-frac)*(*(double*)&Ua_table_c_384000[i][j+1]) + frac*(*(double*)&Ua_table_c_384000[i+1][j+1]);
					break;
			}
			break;
		case MODEL_6DJ8:
			switch(system_sample_rate) {
				case 48000:
					value1 = (1-frac)*(*(double*)&Ua_table_d_48000[i][j]) + frac*(*(double*)&Ua_table_d_48000[i+1][j]);
					value2 = (1-frac)*(*(double*)&Ua_table_d_48000[i][j+1]) + frac*(*(double*)&Ua_table_d_48000[i+1][j+1]);
					break;
				case 96000:
					value1 = (1-frac)*(*(double*)&Ua_table_d_96000[i][j]) + frac*(*(double*)&Ua_table_d_96000[i+1][j]);
					value2 = (1-frac)*(*(double*)&Ua_table_d_96000[i][j+1]) + frac*(*(double*)&Ua_table_d_96000[i+1][j+1]);
					break;
				case 192000:
					value1 = (1-frac)*(*(double*)&Ua_table_d_192000[i][j]) + frac*(*(double*)&Ua_table_d_192000[i+1][j]);
					value2 = (1-frac)*(*(double*)&Ua_table_d_192000[i][j+1]) + frac*(*(double*)&Ua_table_d_192000[i+1][j+1]);
					break;
				case 384000:
					value1 = (1-frac)*(*(double*)&Ua_table_d_384000[i][j]) + frac*(*(double*)&Ua_table_d_384000[i+1][j]);
					value2 = (1-frac)*(*(double*)&Ua_table_d_384000[i][j+1]) + frac*(*(double*)&Ua_table_d_384000[i+1][j+1]);
					break;
			}
			break;
	}
	frac = Uin_index - j;
	my_value = (1 - frac)*value1 + frac*value2;
	return my_value;
}
*/

/*
double tube_circuit_t::Ug_lookup(int system_sample_rate, int model, double my_Uc1m, double Uin) {
	double my_Ug;
	double Uc1m_index = (TABLE_SAMPLE_COUNT/7.0)*my_Uc1m;
	if (Uc1m_index < 0) {
		Uc1m_index = 0;
		//WriteDebug("Ug, Uc1m_index < 0: %f %f\n", my_Uc1m, Uin);
	}
	else if (Uc1m_index > TABLE_SAMPLE_COUNT) {
		Uc1m_index = TABLE_SAMPLE_COUNT;
		//WriteDebug("Ug, Uc1m_index > TABLE_SAMPLE_COUNT: %f %f\n", my_Uc1m, Uin);
	}
	int i = (int)Uc1m_index;
	double Uin_index = Uin_index_lookup(model, Uin);
	if (Uin_index < 0) {
		Uin_index = 0;
		//WriteDebug("Ug, Uin_index < 0: %f %f\n", my_Uc1m, Uin);
	}
	else if (Uin_index > TABLE_SAMPLE_COUNT) {
		Uin_index = TABLE_SAMPLE_COUNT;
		//WriteDebug("Ug, Uin_index > TABLE_SAMPLE_COUNT: %f %f\n", my_Uc1m, Uin);
	}
	int j = (int)Uin_index;
	double frac = Uc1m_index - i;
	double Ug1, Ug2;
	switch(model) {
		case MODEL_12AT7:
			switch(system_sample_rate) {
				case 48000:
					Ug1 = (1-frac)*(*(double*)&Ug_table_a_48000[i][j]) + frac*(*(double*)&Ug_table_a_48000[i+1][j]);
					Ug2 = (1-frac)*(*(double*)&Ug_table_a_48000[i][j+1]) + frac*(*(double*)&Ug_table_a_48000[i+1][j+1]);
					break;
				case 96000:
					Ug1 = (1-frac)*(*(double*)&Ug_table_a_96000[i][j]) + frac*(*(double*)&Ug_table_a_96000[i+1][j]);
					Ug2 = (1-frac)*(*(double*)&Ug_table_a_96000[i][j+1]) + frac*(*(double*)&Ug_table_a_96000[i+1][j+1]);
					break;
				case 192000:
					Ug1 = (1-frac)*(*(double*)&Ug_table_a_192000[i][j]) + frac*(*(double*)&Ug_table_a_192000[i+1][j]);
					Ug2 = (1-frac)*(*(double*)&Ug_table_a_192000[i][j+1]) + frac*(*(double*)&Ug_table_a_192000[i+1][j+1]);
					break;
				case 384000:
					Ug1 = (1-frac)*(*(double*)&Ug_table_a_384000[i][j]) + frac*(*(double*)&Ug_table_a_384000[i+1][j]);
					Ug2 = (1-frac)*(*(double*)&Ug_table_a_384000[i][j+1]) + frac*(*(double*)&Ug_table_a_384000[i+1][j+1]);
					break;
			}
			break;
		case MODEL_12AU7:
			switch(system_sample_rate) {
				case 48000:
					Ug1 = (1-frac)*(*(double*)&Ug_table_b_48000[i][j]) + frac*(*(double*)&Ug_table_b_48000[i+1][j]);
					Ug2 = (1-frac)*(*(double*)&Ug_table_b_48000[i][j+1]) + frac*(*(double*)&Ug_table_b_48000[i+1][j+1]);
					break;
				case 96000:
					Ug1 = (1-frac)*(*(double*)&Ug_table_b_96000[i][j]) + frac*(*(double*)&Ug_table_b_96000[i+1][j]);
					Ug2 = (1-frac)*(*(double*)&Ug_table_b_96000[i][j+1]) + frac*(*(double*)&Ug_table_b_96000[i+1][j+1]);
					break;
				case 192000:
					Ug1 = (1-frac)*(*(double*)&Ug_table_b_192000[i][j]) + frac*(*(double*)&Ug_table_b_192000[i+1][j]);
					Ug2 = (1-frac)*(*(double*)&Ug_table_b_192000[i][j+1]) + frac*(*(double*)&Ug_table_b_192000[i+1][j+1]);
					break;
				case 384000:
					Ug1 = (1-frac)*(*(double*)&Ug_table_b_384000[i][j]) + frac*(*(double*)&Ug_table_b_384000[i+1][j]);
					Ug2 = (1-frac)*(*(double*)&Ug_table_b_384000[i][j+1]) + frac*(*(double*)&Ug_table_b_384000[i+1][j+1]);
					break;
			}
			break;
		case MODEL_12AX7:
			switch(system_sample_rate) {
				case 48000:
					Ug1 = (1-frac)*(*(double*)&Ug_table_c_48000[i][j]) + frac*(*(double*)&Ug_table_c_48000[i+1][j]);
					Ug2 = (1-frac)*(*(double*)&Ug_table_c_48000[i][j+1]) + frac*(*(double*)&Ug_table_c_48000[i+1][j+1]);
					break;
				case 96000:
					Ug1 = (1-frac)*(*(double*)&Ug_table_c_96000[i][j]) + frac*(*(double*)&Ug_table_c_96000[i+1][j]);
					Ug2 = (1-frac)*(*(double*)&Ug_table_c_96000[i][j+1]) + frac*(*(double*)&Ug_table_c_96000[i+1][j+1]);
					break;
				case 192000:
					Ug1 = (1-frac)*(*(double*)&Ug_table_c_192000[i][j]) + frac*(*(double*)&Ug_table_c_192000[i+1][j]);
					Ug2 = (1-frac)*(*(double*)&Ug_table_c_192000[i][j+1]) + frac*(*(double*)&Ug_table_c_192000[i+1][j+1]);
					break;
				case 384000:
					Ug1 = (1-frac)*(*(double*)&Ug_table_c_384000[i][j]) + frac*(*(double*)&Ug_table_c_384000[i+1][j]);
					Ug2 = (1-frac)*(*(double*)&Ug_table_c_384000[i][j+1]) + frac*(*(double*)&Ug_table_c_384000[i+1][j+1]);
					break;
			}
			break;
		case MODEL_6DJ8:
			switch(system_sample_rate) {
				case 48000:
					Ug1 = (1-frac)*(*(double*)&Ug_table_d_48000[i][j]) + frac*(*(double*)&Ug_table_d_48000[i+1][j]);
					Ug2 = (1-frac)*(*(double*)&Ug_table_d_48000[i][j+1]) + frac*(*(double*)&Ug_table_d_48000[i+1][j+1]);
					break;
				case 96000:
					Ug1 = (1-frac)*(*(double*)&Ug_table_d_96000[i][j]) + frac*(*(double*)&Ug_table_d_96000[i+1][j]);
					Ug2 = (1-frac)*(*(double*)&Ug_table_d_96000[i][j+1]) + frac*(*(double*)&Ug_table_d_96000[i+1][j+1]);
					break;
				case 192000:
					Ug1 = (1-frac)*(*(double*)&Ug_table_d_192000[i][j]) + frac*(*(double*)&Ug_table_d_192000[i+1][j]);
					Ug2 = (1-frac)*(*(double*)&Ug_table_d_192000[i][j+1]) + frac*(*(double*)&Ug_table_d_192000[i+1][j+1]);
					break;
				case 384000:
					Ug1 = (1-frac)*(*(double*)&Ug_table_d_384000[i][j]) + frac*(*(double*)&Ug_table_d_384000[i+1][j]);
					Ug2 = (1-frac)*(*(double*)&Ug_table_d_384000[i][j+1]) + frac*(*(double*)&Ug_table_d_384000[i+1][j+1]);
					break;
			}
			break;
	}
	frac = Uin_index - j;
	my_Ug = (1 - frac)*Ug1 + frac*Ug2;
	return my_Ug;
}
*/
/*
double tube_circuit_t::Ig_lookup(int system_sample_rate, double my_Uc1m, double Uin) {
	double my_Ig;
	double Uc1m_index = (TABLE_SAMPLE_COUNT/7.0)*my_Uc1m;
	if (Uc1m_index < 0) {
		Uc1m_index = 0;
		//WriteDebug("Ig, Uc1m_index < 0: %f %f\n", my_Uc1m, Uin);
	}
	else if (Uc1m_index > TABLE_SAMPLE_COUNT) {
		Uc1m_index = TABLE_SAMPLE_COUNT;
		//WriteDebug("Ig, Uc1m_index > TABLE_SAMPLE_COUNT: %f %f\n", my_Uc1m, Uin);
	}
	int i = (int)Uc1m_index;
	double Uin_index = Uin_index_lookup(model, Uin);
	if (Uin_index < 0) {
		Uin_index = 0;
		//WriteDebug("Ig, Uin_index < 0: %f %f\n", my_Uc1m, Uin);
	}
	else if (Uin_index > TABLE_SAMPLE_COUNT) {
		Uin_index = TABLE_SAMPLE_COUNT;
		//WriteDebug("Ig, Uin_index > TABLE_SAMPLE_COUNT: %f %f\n", my_Uc1m, Uin);
	}
	int j = (int)Uin_index;
	double frac = Uc1m_index - i;
	double Ig1, Ig2;
	switch(model) {
		case MODEL_12AT7:
			switch(system_sample_rate) {
				case 48000:
					Ig1 = (1-frac)*(*(double*)&Ig_table_a_48000[i][j]) + frac*(*(double*)&Ig_table_a_48000[i+1][j]);
					Ig2 = (1-frac)*(*(double*)&Ig_table_a_48000[i][j+1]) + frac*(*(double*)&Ig_table_a_48000[i+1][j+1]);
					break;
				case 96000:
					Ig1 = (1-frac)*(*(double*)&Ig_table_a_96000[i][j]) + frac*(*(double*)&Ig_table_a_96000[i+1][j]);
					Ig2 = (1-frac)*(*(double*)&Ig_table_a_96000[i][j+1]) + frac*(*(double*)&Ig_table_a_96000[i+1][j+1]);
					break;
				case 192000:
					Ig1 = (1-frac)*(*(double*)&Ig_table_a_192000[i][j]) + frac*(*(double*)&Ig_table_a_192000[i+1][j]);
					Ig2 = (1-frac)*(*(double*)&Ig_table_a_192000[i][j+1]) + frac*(*(double*)&Ig_table_a_192000[i+1][j+1]);
					break;
				case 384000:
					Ig1 = (1-frac)*(*(double*)&Ig_table_a_384000[i][j]) + frac*(*(double*)&Ig_table_a_384000[i+1][j]);
					Ig2 = (1-frac)*(*(double*)&Ig_table_a_384000[i][j+1]) + frac*(*(double*)&Ig_table_a_384000[i+1][j+1]);
					break;
			}
			break;
		case MODEL_12AU7:
			switch(system_sample_rate) {
				case 48000:
					Ig1 = (1-frac)*(*(double*)&Ig_table_b_48000[i][j]) + frac*(*(double*)&Ig_table_b_48000[i+1][j]);
					Ig2 = (1-frac)*(*(double*)&Ig_table_b_48000[i][j+1]) + frac*(*(double*)&Ig_table_b_48000[i+1][j+1]);
					break;
				case 96000:
					Ig1 = (1-frac)*(*(double*)&Ig_table_b_96000[i][j]) + frac*(*(double*)&Ig_table_b_96000[i+1][j]);
					Ig2 = (1-frac)*(*(double*)&Ig_table_b_96000[i][j+1]) + frac*(*(double*)&Ig_table_b_96000[i+1][j+1]);
					break;
				case 192000:
					Ig1 = (1-frac)*(*(double*)&Ig_table_b_192000[i][j]) + frac*(*(double*)&Ig_table_b_192000[i+1][j]);
					Ig2 = (1-frac)*(*(double*)&Ig_table_b_192000[i][j+1]) + frac*(*(double*)&Ig_table_b_192000[i+1][j+1]);
					break;
				case 384000:
					Ig1 = (1-frac)*(*(double*)&Ig_table_b_384000[i][j]) + frac*(*(double*)&Ig_table_b_384000[i+1][j]);
					Ig2 = (1-frac)*(*(double*)&Ig_table_b_384000[i][j+1]) + frac*(*(double*)&Ig_table_b_384000[i+1][j+1]);
					break;
			}
			break;
		case MODEL_12AX7:
			switch(system_sample_rate) {
				case 48000:
					Ig1 = (1-frac)*(*(double*)&Ig_table_c_48000[i][j]) + frac*(*(double*)&Ig_table_c_48000[i+1][j]);
					Ig2 = (1-frac)*(*(double*)&Ig_table_c_48000[i][j+1]) + frac*(*(double*)&Ig_table_c_48000[i+1][j+1]);
					break;
				case 96000:
					Ig1 = (1-frac)*(*(double*)&Ig_table_c_96000[i][j]) + frac*(*(double*)&Ig_table_c_96000[i+1][j]);
					Ig2 = (1-frac)*(*(double*)&Ig_table_c_96000[i][j+1]) + frac*(*(double*)&Ig_table_c_96000[i+1][j+1]);
					break;
				case 192000:
					Ig1 = (1-frac)*(*(double*)&Ig_table_c_192000[i][j]) + frac*(*(double*)&Ig_table_c_192000[i+1][j]);
					Ig2 = (1-frac)*(*(double*)&Ig_table_c_192000[i][j+1]) + frac*(*(double*)&Ig_table_c_192000[i+1][j+1]);
					break;
				case 384000:
					Ig1 = (1-frac)*(*(double*)&Ig_table_c_384000[i][j]) + frac*(*(double*)&Ig_table_c_384000[i+1][j]);
					Ig2 = (1-frac)*(*(double*)&Ig_table_c_384000[i][j+1]) + frac*(*(double*)&Ig_table_c_384000[i+1][j+1]);
					break;
			}
			break;
		case MODEL_6DJ8:
			switch(system_sample_rate) {
				case 48000:
					Ig1 = (1-frac)*(*(double*)&Ig_table_d_48000[i][j]) + frac*(*(double*)&Ig_table_d_48000[i+1][j]);
					Ig2 = (1-frac)*(*(double*)&Ig_table_d_48000[i][j+1]) + frac*(*(double*)&Ig_table_d_48000[i+1][j+1]);
					break;
				case 96000:
					Ig1 = (1-frac)*(*(double*)&Ig_table_d_96000[i][j]) + frac*(*(double*)&Ig_table_d_96000[i+1][j]);
					Ig2 = (1-frac)*(*(double*)&Ig_table_d_96000[i][j+1]) + frac*(*(double*)&Ig_table_d_96000[i+1][j+1]);
					break;
				case 192000:
					Ig1 = (1-frac)*(*(double*)&Ig_table_d_192000[i][j]) + frac*(*(double*)&Ig_table_d_192000[i+1][j]);
					Ig2 = (1-frac)*(*(double*)&Ig_table_d_192000[i][j+1]) + frac*(*(double*)&Ig_table_d_192000[i+1][j+1]);
					break;
				case 384000:
					Ig1 = (1-frac)*(*(double*)&Ig_table_d_384000[i][j]) + frac*(*(double*)&Ig_table_d_384000[i+1][j]);
					Ig2 = (1-frac)*(*(double*)&Ig_table_d_384000[i][j+1]) + frac*(*(double*)&Ig_table_d_384000[i+1][j+1]);
					break;
			}
			break;
	}
	frac = Uin_index - j;
	my_Ig = (1 - frac)*Ig1 + frac*Ig2;
	return my_Ig;
}

double tube_circuit_t::Ia_lookup(int system_sample_rate, double my_Uc1m, double Uin) {
	double my_Ia;
	double Uc1m_index = (TABLE_SAMPLE_COUNT/7.0)*my_Uc1m;
	if (Uc1m_index < 0) {
		Uc1m_index = 0;
		//WriteDebug("Ia, Uc1m_index < 0: %f %f\n", my_Uc1m, Uin);
	}
	else if (Uc1m_index > TABLE_SAMPLE_COUNT) {
		Uc1m_index = TABLE_SAMPLE_COUNT;
		//WriteDebug("Ia, Uc1m_index > TABLE_SAMPLE_COUNT: %f %f\n", my_Uc1m, Uin);
	}
	int i = (int)Uc1m_index;
	double Uin_index = Uin_index_lookup(model, Uin);
	if (Uin_index < 0) {
		Uin_index = 0;
		//WriteDebug("Ia, Uin_index < 0: %f %f\n", my_Uc1m, Uin);
	}
	else if (Uin_index > TABLE_SAMPLE_COUNT) {
		Uin_index = TABLE_SAMPLE_COUNT;
		//WriteDebug("Ia, Uin_index > TABLE_SAMPLE_COUNT: %f %f\n", my_Uc1m, Uin);
	}
	int j = (int)Uin_index;
	double frac = Uc1m_index - i;
	double Ia1, Ia2;
	switch(model) {
		case MODEL_12AT7:
			switch(system_sample_rate) {
				case 48000:
					Ia1 = (1-frac)*(*(double*)&Ia_table_a_48000[i][j]) + frac*(*(double*)&Ia_table_a_48000[i+1][j]);
					Ia2 = (1-frac)*(*(double*)&Ia_table_a_48000[i][j+1]) + frac*(*(double*)&Ia_table_a_48000[i+1][j+1]);
					break;
				case 96000:
					Ia1 = (1-frac)*(*(double*)&Ia_table_a_96000[i][j]) + frac*(*(double*)&Ia_table_a_96000[i+1][j]);
					Ia2 = (1-frac)*(*(double*)&Ia_table_a_96000[i][j+1]) + frac*(*(double*)&Ia_table_a_96000[i+1][j+1]);
					break;
				case 192000:
					Ia1 = (1-frac)*(*(double*)&Ia_table_a_192000[i][j]) + frac*(*(double*)&Ia_table_a_192000[i+1][j]);
					Ia2 = (1-frac)*(*(double*)&Ia_table_a_192000[i][j+1]) + frac*(*(double*)&Ia_table_a_192000[i+1][j+1]);
					break;
				case 384000:
					Ia1 = (1-frac)*(*(double*)&Ia_table_a_384000[i][j]) + frac*(*(double*)&Ia_table_a_384000[i+1][j]);
					Ia2 = (1-frac)*(*(double*)&Ia_table_a_384000[i][j+1]) + frac*(*(double*)&Ia_table_a_384000[i+1][j+1]);
					break;
			}
			break;
		case MODEL_12AU7:
			switch(system_sample_rate) {
				case 48000:
					Ia1 = (1-frac)*(*(double*)&Ia_table_b_48000[i][j]) + frac*(*(double*)&Ia_table_b_48000[i+1][j]);
					Ia2 = (1-frac)*(*(double*)&Ia_table_b_48000[i][j+1]) + frac*(*(double*)&Ia_table_b_48000[i+1][j+1]);
					break;
				case 96000:
					Ia1 = (1-frac)*(*(double*)&Ia_table_b_96000[i][j]) + frac*(*(double*)&Ia_table_b_96000[i+1][j]);
					Ia2 = (1-frac)*(*(double*)&Ia_table_b_96000[i][j+1]) + frac*(*(double*)&Ia_table_b_96000[i+1][j+1]);
					break;
				case 192000:
					Ia1 = (1-frac)*(*(double*)&Ia_table_b_192000[i][j]) + frac*(*(double*)&Ia_table_b_192000[i+1][j]);
					Ia2 = (1-frac)*(*(double*)&Ia_table_b_192000[i][j+1]) + frac*(*(double*)&Ia_table_b_192000[i+1][j+1]);
					break;
				case 384000:
					Ia1 = (1-frac)*(*(double*)&Ia_table_b_384000[i][j]) + frac*(*(double*)&Ia_table_b_384000[i+1][j]);
					Ia2 = (1-frac)*(*(double*)&Ia_table_b_384000[i][j+1]) + frac*(*(double*)&Ia_table_b_384000[i+1][j+1]);
					break;
			}
			break;
		case MODEL_12AX7:
			switch(system_sample_rate) {
				case 48000:
					Ia1 = (1-frac)*(*(double*)&Ia_table_c_48000[i][j]) + frac*(*(double*)&Ia_table_c_48000[i+1][j]);
					Ia2 = (1-frac)*(*(double*)&Ia_table_c_48000[i][j+1]) + frac*(*(double*)&Ia_table_c_48000[i+1][j+1]);
					break;
				case 96000:
					Ia1 = (1-frac)*(*(double*)&Ia_table_c_96000[i][j]) + frac*(*(double*)&Ia_table_c_96000[i+1][j]);
					Ia2 = (1-frac)*(*(double*)&Ia_table_c_96000[i][j+1]) + frac*(*(double*)&Ia_table_c_96000[i+1][j+1]);
					break;
				case 192000:
					Ia1 = (1-frac)*(*(double*)&Ia_table_c_192000[i][j]) + frac*(*(double*)&Ia_table_c_192000[i+1][j]);
					Ia2 = (1-frac)*(*(double*)&Ia_table_c_192000[i][j+1]) + frac*(*(double*)&Ia_table_c_192000[i+1][j+1]);
					break;
				case 384000:
					Ia1 = (1-frac)*(*(double*)&Ia_table_c_384000[i][j]) + frac*(*(double*)&Ia_table_c_384000[i+1][j]);
					Ia2 = (1-frac)*(*(double*)&Ia_table_c_384000[i][j+1]) + frac*(*(double*)&Ia_table_c_384000[i+1][j+1]);
					break;
			}
			break;
		case MODEL_6DJ8:
			switch(system_sample_rate) {
				case 48000:
					Ia1 = (1-frac)*(*(double*)&Ia_table_d_48000[i][j]) + frac*(*(double*)&Ia_table_d_48000[i+1][j]);
					Ia2 = (1-frac)*(*(double*)&Ia_table_d_48000[i][j+1]) + frac*(*(double*)&Ia_table_d_48000[i+1][j+1]);
					break;
				case 96000:
					Ia1 = (1-frac)*(*(double*)&Ia_table_d_96000[i][j]) + frac*(*(double*)&Ia_table_d_96000[i+1][j]);
					Ia2 = (1-frac)*(*(double*)&Ia_table_d_96000[i][j+1]) + frac*(*(double*)&Ia_table_d_96000[i+1][j+1]);
					break;
				case 192000:
					Ia1 = (1-frac)*(*(double*)&Ia_table_d_192000[i][j]) + frac*(*(double*)&Ia_table_d_192000[i+1][j]);
					Ia2 = (1-frac)*(*(double*)&Ia_table_d_192000[i][j+1]) + frac*(*(double*)&Ia_table_d_192000[i+1][j+1]);
					break;
				case 384000:
					Ia1 = (1-frac)*(*(double*)&Ia_table_d_384000[i][j]) + frac*(*(double*)&Ia_table_d_384000[i+1][j]);
					Ia2 = (1-frac)*(*(double*)&Ia_table_d_384000[i][j+1]) + frac*(*(double*)&Ia_table_d_384000[i+1][j+1]);
					break;
			}
			break;
	}
	frac = Uin_index - j;
	my_Ia = (1 - frac)*Ia1 + frac*Ia2;
	return my_Ia;
}
*/

double tube_circuit_t::grid_current(double my_Ug, double my_Uk, double my_Ig) {
	double Vt = 25.8642e-3;
    double Is = 1e-9;
    double delta = 1e-13;
    if (my_Ug < my_Uk) {
        return 0.0;
	}
	int count = 0;
	double error = 1.0;
    while (error > 1e-14 && count < 100) {
        double error1 = my_Uk + Vt*log(my_Ig/Is + 1) - my_Ug + RGI*my_Ig;
        my_Ig = my_Ig + delta;
        double error2 = my_Uk + Vt*log(my_Ig/Is + 1) - my_Ug + RGI*my_Ig;
        double derivative = (error2 - error1)/delta;
        my_Ig = my_Ig - error2/derivative;
        if (my_Ig < 0) {
            my_Ig = 0;
		}
        error = fabs(my_Uk + Vt*log(my_Ig/Is + 1) - my_Ug + RGI*my_Ig);
		count++;
	}
	#if BLAM_DEBUG
	if (count == 100) {
		WriteDebug("Ig count == 100\n");
	}
	#endif
	return my_Ig;
}

double tube_circuit_t::plate_current(int system_sample_rate, double my_Ug, double my_Uk, double my_Ua, double my_Uc1m, double Uin) {
	double my_Ia;
	if (my_Ua == Ua_opt && my_Uk == Uk_opt && my_Ug == Ug_opt) { 
		my_Ia = Ia_opt;
		//WriteDebug("Ia_opt\n");
	}
	else {
		double E1 = ((my_Ua - my_Uk)/KP)*log(1.0 + exp(KP*(1.0/MU + (my_Ug - my_Uk)/sqrt(KVB + (my_Ua-my_Uk)*(my_Ua-my_Uk)))));
		my_Ia = (pow(E1,EX)/KG1)*(1 + sign(E1));
		Ia_opt = my_Ia;
	}
	if (my_Ia != my_Ia || my_Ia < 0.0 || my_Ia > 0.2) {
		//WriteDebug("help Ia: %f, %f, %f, %f, %f, %f\n", my_Ia, my_Ug, my_Uk, my_Uc1m, my_Ua, Uin);
		my_Ia = 0.0; //Ia_lookup(system_sample_rate, my_Uc1m, Uin);
		if (system_sample_rate || my_Uc1m > 0.0 || Uin > 0.0) {
		}
	}
	Ua_opt = my_Ua;
	Uk_opt = my_Uk;
	Ug_opt = my_Ug;
	return my_Ia;
}

// --- Public ---
double tube_circuit_t::tick(int system_sample_rate, double input) {
	double Uin = input;
	/*
	if (Uin > Uin_max) {
		Uin_max = Uin;
		WriteDebug("Uin_max: %f, Uin_min: %f\n", Uin_max, Uin_min);
	}
	if (Uin < Uin_min) {
		Uin_min = Uin;
		WriteDebug("Uin_max: %f, Uin_min: %f\n", Uin_max, Uin_min);
	}
	*/
	/*
	if (Uc1m > Uc1m_max) {
		Uc1m_max = Uc1m;
		WriteDebug("Uc1m_max: %f, Uc1m_min: %f\n", Uc1m_max, Uc1m_min);
	}
	if (Uc1m < Uc1m_min) {
		Uc1m_min = Uc1m;
		WriteDebug("Uc1m_max: %f, Uc1m_min: %f\n", Uc1m_max, Uc1m_min);
	}
	*/
	if (1) {
		Ua = Ua_lookup(Uc1m, Uin);
		Uk = Uk_lookup(Uc1m, Uin);
		//Ug = Ug_lookup(system_sample_rate, model, Uc1m, Uin);
		//Ia = Ia_lookup(system_sample_rate, Uc1m, Uin);
		//Ig = Ig_lookup(system_sample_rate, Uc1m, Uin);
		//Uc1m = Uc1m - (Uk/Rk - Ia - Ig)/(Ck*system_sample_rate);
		Uc1m = Uk;
	}
	else {
		double delta = 1e-12;
		int count = 0;

		double errorg = Uin/R1 - Ug/R1 - Ig*R2/R1 - Ig - Ug/Rg - Ig*R2/Rg;
		double errork = Uk/Rk + Ck*(Uk - Uc1m)*system_sample_rate - Ia - Ig;
		double errora = UN/Ra - Ua/Ra - Ia - Ua/RL;

		while (fabs(errorg) > 1e-10 || fabs(errork) > 1e-10 || fabs(errora) > 1e-10) {
			double error1;
			double error2;
			double derivative;

			// Ua
			Ia = plate_current(system_sample_rate, Ug, Uk, Ua, Uc1m, Uin);
			error1 = UN/Ra - Ua/Ra - Ia - Ua/RL;
			Ua = Ua + delta;
			Ia = plate_current(system_sample_rate, Ug, Uk, Ua, Uc1m, Uin);
			error2 = UN/Ra - Ua/Ra - Ia - Ua/RL;
			derivative = (error2 - error1)/delta;
			Ua = Ua - error2/derivative;

			// Uk
			Ia = plate_current(system_sample_rate, Ug, Uk, Ua, Uc1m, Uin);
			Ig = grid_current(Ug, Uk, Ig);
			error1 = Uk/Rk + Ck*(Uk - Uc1m)*system_sample_rate - Ia - Ig;
			Uk = Uk + delta;
			Ia = plate_current(system_sample_rate, Ug, Uk, Ua, Uc1m, Uin);
			Ig = grid_current(Ug, Uk, Ig);
			error2 = Uk/Rk + Ck*(Uk - Uc1m)*system_sample_rate - Ia - Ig;
			derivative = (error2 - error1)/delta;
			Uk = Uk - error2/derivative;

			// Ug
			Ig = grid_current(Ug, Uk, Ig);
			error1 = Uin/R1 - Ug/R1 - Ig*R2/R1 - Ig - Ug/Rg - Ig*R2/Rg;
			Ug = Ug + delta;
			Ig = grid_current(Ug, Uk, Ig);
			error2 = Uin/R1 - Ug/R1 - Ig*R2/R1 - Ig - Ug/Rg - Ig*R2/Rg;
			derivative = (error2 - error1)/delta;
			Ug = Ug - error2/derivative;
		
			Ia = plate_current(system_sample_rate, Ug, Uk, Ua, Uc1m, Uin);
			Ig = grid_current(Ug, Uk, Ig);
                
			errorg = Uin/R1 - Ug/R1 - Ig*R2/R1 - Ig - Ug/Rg - Ig*R2/Rg;
			errork = Uk/Rk + Ck*(Uk - Uc1m)*system_sample_rate - Ia - Ig;
			errora = UN/Ra - Ua/Ra - Ia - Ua/RL;
		
			count++;
			if (count == 100) {
				break;
			}
		}
		Uc1m = Uc1m - (Uk/Rk - Ia - Ig)/(Ck*system_sample_rate);
	}
	counter++;
	//Uc1m = Uc1m_lookup(system_sample_rate, model, Uc1m, Uin);
	//output = Ua;
	//printf("output: %f\n", output);
	//if (counter == 1000) {
	//	WriteDebug("output: %.16g\n", Ua);
	//	counter = 0;
	//}
	return Ua;
}

tube_circuit_t::tube_circuit_t(void) : 
	MU(0), EX(0), KG1(0), KP(0), KVB(0), RGI(0), output_bias(0), input_gain(0), output_gain(0),
	Ia(0), Ig(0), Ua(100), Ug(0), Uk(0), Uc1m(0), Ua_prev(100), Uin_prev(0), counter(0),
	Ua_opt(0), Uk_opt(0), Ug_opt(0), Ia_opt(0), output_prev(0), Uk_prev(0) {
		ua_table = 0;
		uk_table = 0;
}

void tube_circuit_t::set_tables(float *my_ua_table, float *my_uk_table) {
	ua_table = my_ua_table;
	uk_table = my_uk_table;
}

void tube_circuit_t::set_tube_model(int system_sample_rate, int my_model) {
	model = my_model;
	if (model == MODEL_A) {
		MU = 100;
		EX = 3;
		KG1 = 1060;
		KP = 1200;
		KVB = 300;
		RGI = 2000;
		input_gain = 45;
		output_gain = 0.18;
		Uk = Uc1m = 2.198035461574296;
		Ug = Ig = 0;
		R1 = 68e3;
		R2 = 1.0;
		Rg = 1e6;
		Rk = 440; //2.7e3;
		Ra = 100e3;
		Ck = 680e-9; // 10e-6
		UN = 350.0;
		RL = 4e6;
	}
	else if (model == MODEL_B) {
		MU = 100;
		EX = 3;
		KG1 = 1060;
		KP = 1200;
		KVB = 300;
		RGI = 2000;
		input_gain = 45;
		output_gain = 0.19;
		Uk = Uc1m = 2.198035461574296;
		Ug = Ig = 0;
		R1 = 68e3;
		R2 = 1.0;
		Rg = 1e6;
		Rk = 440*2.55; //2.7e3;
		Ra = 100e3;
		Ck = 680e-9; // 10e-6
		UN = 350.0;
		RL = 4e6;
	}
	else if (model == MODEL_C) {
		MU = 100;
		EX = 3;
		KG1 = 1060;
		KP = 1200;
		KVB = 300;
		RGI = 2000;
		input_gain = 45;
		output_gain = 0.20;
		Uk = Uc1m = 2.198035461574296;
		Ug = Ig = 0;
		R1 = 68e3;
		R2 = 1.0;
		Rg = 1e6;
		Rk = 440*2.55*2.55; //2.7e3;
		Ra = 100e3;
		Ck = 680e-9; // 10e-6
		UN = 350.0;
		RL = 4e6;
	}
	else if (model == MODEL_D) {
		MU = 100;
		EX = 3;
		KG1 = 1060;
		KP = 1200;
		KVB = 300;
		RGI = 2000;
		input_gain = 45;
		output_gain = 0.21;
		Uk = Uc1m = 2.198035461574296;
		Ug = Ig = 0;
		R1 = 68e3;
		R2 = 1.0;
		Rg = 1e6;
		Rk = 440*2.55*2.55*2.55; //2.7e3;
		Ra = 100e3;
		Ck = 680e-9; // 10e-6
		UN = 350.0;
		RL = 4e6;
	}
	/*
	else if (model == MODEL_E) {
		MU = 100;
		EX = 3;
		KG1 = 1060;
		KP = 1200;
		KVB = 300;
		RGI = 2000;
		input_gain = 45;
		output_gain = 0.21;
		Uk = Uc1m = 2.198035461574296;
		Ug = Ig = 0;
		R1 = 68e3;
		R2 = 1.0;
		Rg = 1e6;
		Rk = 440*2.55*2.55*2.55; //2.7e3;
		Ra = 100e3;
		Ck = 680e-9; // 10e-6
		UN = 350.0;
		RL = 4e6;
	}
	if (model == MODEL_12AT7) {
		// 12AT7
		MU = 60;
		EX = 1.35;
		KG1 = 460;
		KP = 300;
		KVB = 300;
		RGI = 2000;
		output_bias = 211.2226195086951;
		input_gain = 95.425;
		output_gain = 0.4;
		Ua = Ua_prev = output_bias;
		Uk = Uc1m = 3.604414005098684;
		Ug = Ig = 0;
	}
	else if (model == MODEL_12AU7) {
		// 12AU7
		MU = 21.5;
		EX = 1.3;
		KG1 = 1180;
		KP = 84;
		KVB = 300;
		RGI = 2000;
		output_bias = 133.7799976363889;
		input_gain = 200;
		output_gain = 0.9;
		Ua = Ua_prev = output_bias;
		Uk = Uc1m = 5.74763856540691;
		Ug = Ig = 0;
	}
	else if (model == MODEL_12AX7) {
		// 12AX7
		MU = 100;
		EX = 1.4;
		KG1 = 1060;
		KP = 600;
		KVB = 300;
		RGI = 2000;
		output_bias = 262.0402723912299;
		input_gain = 50;
		output_gain = 0.25;
		Ua = Ua_prev = output_bias;
		Uk = Uc1m = 2.198035461574296;
		Ug = Ig = 0;
	}
	else if (model == MODEL_6DJ8) {
		// 6DJ8
		MU = 28;
		EX = 1.3;
		KG1 = 330;
		KP = 320;
		KVB = 300;
		RGI = 2000;
		output_bias = 154.0786673385017;
		input_gain = 136.803;
		output_gain = 0.6;
		Ua = Ua_prev = output_bias;
		Uk = Uc1m = 5.185872881417069;
		Ug = Ig = 0;
	}
	*/
	/*
	else if (model == MODEL_2A3) {
		// 2A3 - sounds bad
		MU = 4.2;
		EX = 1.4;
		KG1 = 1500;
		KP = 60;
		KVB = 300;
		RGI = 2000;
		output_bias = 46.76969204551618;
		input_gain = 250;
		output_gain = 3.0;
		Ua = Ua_prev = output_bias;
		Uk = Uc1m = 8.155648772641033;
		Ug = Ig = 0;
	}
	else if (model == MODEL_300B) {
		// 300B - similar to 2A3
		MU = 3.95;
		EX = 1.4;
		KG1 = 1550;
		KP = 65;
		KVB = 300;
		RGI = 1000;
		output_bias = 44.72331163925446;
		input_gain = 200;
		output_gain = 1.0;
		Ua = Ua_prev = output_bias;
		Uk = Uc1m = 8.212282350391424;
		Ug = Ig = 0;
	}
	else if (model == MODEL_6AN8T) {
		// 6AN8T - similar to 12AU7
		MU = 21.2;
		EX = 1.36;
		KG1 = 945;
		KP = 84;
		KVB = 300;
		RGI = 2000;
		output_bias = 129.2585347882968;
		input_gain = 167.213;
		output_gain = 1.0;
		Ua = Ua_prev = output_bias;
		Uk = Uc1m = 5.872770049733925;
		Ug = Ig = 0;
	}
	else if (model == MODEL_6C33C) {
		// 6C33C - sounds bad
		MU = 3.1;
		EX = 1.4;
		KG1 = 163;
		KP = 15;
		KVB = 300;
		RGI = 1000;
		output_bias = 24.42072562658746;
		input_gain = 200;
		output_gain = 1.0;
		Ua = Ua_prev = output_bias;
		Uk = Uc1m = 8.774156418284587;
		Ug = Ig = 0;
	}
	*/
	Uc1m_min = Uc1m;
	Uc1m_max = Uc1m;
	Uin_min = -1.0;
	Uin_max = 1.0;
	double output_bias_prev;
	do {
		output_bias_prev = output_bias;
		output_bias = tick(system_sample_rate, 0.0);
		//WriteDebug("output_bias: %f\n", output_bias);
	} while (output_bias_prev != output_bias);
}

simulation_t::simulation_t() {
	tube_circuit = new tube_circuit_t;
}

simulation_t::~simulation_t() {
	delete tube_circuit;
}

void simulation_t::set_tables(float *my_ua_table, float *my_uk_table) {
	tube_circuit->set_tables(my_ua_table, my_uk_table);
}

void simulation_t::set_tube_model(int system_sample_rate, int model) {
	tube_circuit->set_tube_model(system_sample_rate, model);
}

double simulation_t::tick(int system_sample_rate, double input) {
	double signal = input;
	signal = tube_circuit->tick(system_sample_rate, tube_circuit->input_gain*signal);
	signal = tube_circuit->output_gain*(signal - tube_circuit->output_bias)/tube_circuit->input_gain;
	return 2.5*signal;
}

