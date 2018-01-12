#include <math.h>
#include "../common/types.h"
#include "properties.h"
#include "../common/circular.h"
#include "../common/resample.h"
#include "simulation.h"
#include "dsp.h"
#include "pow.h"

namespace XFXTube {

// --- Private ---
/*
const double tone_stack_circuit_t::C1 = 250e-12;
const double tone_stack_circuit_t::C2 = 20e-9;
const double tone_stack_circuit_t::C3 = 20e-9;
const double tone_stack_circuit_t::R1 = 250e3;
const double tone_stack_circuit_t::R2 = 1e6;
const double tone_stack_circuit_t::R3 = 25e3;
const double tone_stack_circuit_t::R4 = 56e3;
*/
const double tone_stack_circuit_t::C1 = 470e-12;
const double tone_stack_circuit_t::C2 = 22e-9;
const double tone_stack_circuit_t::C3 = 22e-9;
const double tone_stack_circuit_t::R1 = 220e3;
const double tone_stack_circuit_t::R2 = 1e6;
const double tone_stack_circuit_t::R3 = 22e3;
const double tone_stack_circuit_t::R4 = 33e3;

// --- Public ---
void tone_stack_circuit_t::set_pot_values(int system_sample_rate, double bass, double mid, double treble) {
	if (bass == bass_prev && mid == mid_prev && treble == treble_prev && system_sample_rate == system_sample_rate_prev_pots) {
		return;
	}
	double l = pow(bass, 5);
	double m = mid;
	double t = treble;
	double b1 = t*C1*R1 + m*C3*R3 + l*(C1*R2 + C2*R2) + (C1*R3 + C2*R3);
	double b2 = t*(C1*C2*R1*R4 + C1*C3*R1*R4) - pow(m,2)*(C1*C3*pow(R3,2) + C2*C3*pow(R3,2))
			  + m*(C1*C3*R1*R3 + C1*C3*pow(R3,2) + C2*C3*pow(R3,2))
			  + l*(C1*C2*R1*R2 + C1*C2*R2*R4 + C1*C3*R2*R4)
			  + l*m*(C1*C3*R2*R3 + C2*C3*R2*R3)
			  + (C1*C2*R1*R3 + C1*C2*R3*R4 + C1*C3*R3*R4);
	double b3 = l*m*(C1*C2*C3*R1*R2*R3 + C1*C2*C3*R2*R3*R4)
			  - pow(m,2)*(C1*C2*C3*R1*pow(R3,2) + C1*C2*C3*pow(R3,2)*R4)
			  + m*(C1*C2*C3*R1*pow(R3,2) + C1*C2*C3*pow(R3,2)*R4)
			  + t*C1*C2*C3*R1*R3*R4 - t*m*C1*C2*C3*R1*R3*R4
			  + t*l*C1*C2*C3*R1*R2*R4;
	double a0 = 1;
	double a1 = (C1*R1 + C1*R3 + C2*R3 + C2*R4 + C3*R4)
			  + m*C3*R3 + l*(C1*R2 + C2*R2);
	double a2 = m*(C1*C3*R1*R3 - C2*C3*R3*R4 + C1*C3*pow(R3,2)
			  + C2*C3*pow(R3,2)) + l*m*(C1*C3*R2*R3 + C2*C3*R2*R3)
			  - pow(m,2)*(C1*C3*pow(R3,2) + C2*C3*pow(R3,2)) + l*(C1*C2*R2*R4
			  + C1*C2*R1*R2 + C1*C3*R2*R4 + C2*C3*R2*R4)
			  + (C1*C2*R1*R4 + C1*C3*R1*R4 + C1*C2*R3*R4
			  + C1*C2*R1*R3 + C1*C3*R3*R4 + C2*C3*R3*R4);
	double a3 = l*m*(C1*C2*C3*R1*R2*R3 + C1*C2*C3*R2*R3*R4)
			  - pow(m,2)*(C1*C2*C3*R1*pow(R3,2) + C1*C2*C3*pow(R3,2)*R4)
			  + m*(C1*C2*C3*pow(R3,2)*R4 + C1*C2*C3*R1*pow(R3,2)
			  - C1*C2*C3*R1*R3*R4) + l*C1*C2*C3*R1*R2*R4
			  + C1*C2*C3*R1*R3*R4;

	double c = 2*system_sample_rate;
	double pow_c_2 = pow(c,2);
	double pow_c_3 = pow(c,3);
	B0 = -b1*c - b2*pow_c_2 - b3*pow_c_3;
	B1 = -b1*c + b2*pow_c_2 + 3*b3*pow_c_3;
	B2 = b1*c + b2*pow_c_2 - 3*b3*pow_c_3;
	B3 = b1*c - b2*pow_c_2 + b3*pow_c_3;
	A0 = -a0 - a1*c - a2*pow_c_2 - a3*pow_c_3;
	A1 = -3*a0 - a1*c + a2*pow_c_2 + 3*a3*pow_c_3;
	A2 = -3*a0 + a1*c + a2*pow_c_2 - 3*a3*pow_c_3;
	A3 = -a0 + a1*c - a2*pow_c_2 + a3*pow_c_3;
	B0 /= A0;
	B1 /= A0;
	B2 /= A0;
	B3 /= A0;
	A1 /= A0;
	A2 /= A0;
	A3 /= A0;
	bass_prev = bass;
	mid_prev = mid;
	treble_prev = treble;
	system_sample_rate_prev_pots = system_sample_rate;
	//WriteDebug("tone: %f, %f, %f, %f, %f, %f, %f, %f\n", B0, B1, B2, B3, A0, A1, A2, A3);
}

double tone_stack_circuit_t::tick(int system_sample_rate, double input) {
	if (system_sample_rate != system_sample_rate_prev_tick) {
		y_n_3 = y_n_2 = y_n_1 = 0.0;
		x_n_3 = x_n_2 = x_n_1 = 0.0;
		system_sample_rate_prev_tick = system_sample_rate;
	}
	double sum = input*B0 + x_n_1*B1 + x_n_2*B2 + x_n_3*B3;
	double y_n = sum - y_n_1*A1 - y_n_2*A2 - y_n_3*A3;
	y_n_3 = y_n_2;
	y_n_2 = y_n_1;
	y_n_1 = y_n;
	x_n_3 = x_n_2;
	x_n_2 = x_n_1;
	x_n_1 = input;
	return 2*y_n;
}

tone_stack_circuit_t::tone_stack_circuit_t(void) : 
	B0(0), B1(0), B2(0), B3(0), A0(0), A1(0), A2(0), A3(0), x_n_1(0), x_n_2(0), x_n_3(0), y_n_1(0), y_n_2(0), y_n_3(0),
	bass_prev(0), mid_prev(0), treble_prev(0), system_sample_rate_prev_pots(0), system_sample_rate_prev_tick(0) {
}

// --- Private ---

// --- Public ---
bass_boost_t::bass_boost_t(void) : x_n_1(0), y_n_1(0), fc(100), fc_prev(100), glo(1), glo_prev(1),
	glo_1_2(0), inv_glo_1_2(0), cot_opt(0) {
}

double bass_boost_t::tick(int system_sample_rate, double input, int model) {
	if (model == MODEL_A) {
		fc = 118;
		glo = 1.9;
	}
	else if (model == MODEL_B) {
		fc = 125;
		glo = 2.0; //1.4211; 
	}
	if (model == MODEL_C) {
		fc = 137;
		glo = 2.1; //2.5309; 
	}
	else if (model == MODEL_D) {
		fc = 142;
		glo = 2.2; //1.6834; 
	}
	/*
	else if (model == MODEL_E) {
		fc = 137;
		glo = 2.2; //1.6834; 
	}
	*/
	int fs = system_sample_rate;
	double pi = PI;
	if (glo != glo_prev || fc != fc_prev) {
		glo_1_2 = pow(glo, 0.5);
		inv_glo_1_2 = pow(1/glo, 0.5);
		cot_opt = tan(pi/2 - (pi*fc)/fs);
		glo_prev = glo;
		fc_prev = fc;
	}
	double b1 = cot_opt*glo_1_2 - glo_1_2/inv_glo_1_2;
	double b0 = -glo_1_2/inv_glo_1_2 - cot_opt*glo_1_2;
	double a1 = cot_opt/inv_glo_1_2 - 1;
	double a0 = -cot_opt/inv_glo_1_2 - 1;
	double middle = b0*input/a0 + b1*x_n_1/a0;
	double output = middle - a1*y_n_1/a0;
	x_n_1 = input;
	y_n_1 = output;
	return output;
}

/*
void byte_to_ascii(char *buff, unsigned char byte) {
    unsigned char h_nibble = (byte & 0xF0) >> 4;
    unsigned char l_nibble = byte & 0x0F;
    if (h_nibble > 9) {
        buff[0] = h_nibble + 0x57;  
    }
    else {
        buff[0] = h_nibble + 0x30;     
    }
    if (l_nibble > 9) {
        buff[1] = l_nibble + 0x57;  
    }
    else {
        buff[1] = l_nibble + 0x30;     
    }
}
*/

bool dsp_t::load_tables(int internal_sample_rate) {
	/*
	TJBox_ObjectRef custom_properties = JBox_GetMotherboardObjectRef("/custom_properties");
	TJBox_PropertyRef ua_table_property = JBox_MakePropertyRef(custom_properties, "ua_table_a_192000");
	TJBox_PropertyRef uk_table_property = JBox_MakePropertyRef(custom_properties, "uk_table_a_192000");
	switch (internal_sample_rate) {
		case 48000:
			switch(properties->model) {
				case MODEL_A:
					ua_table_property = JBox_MakePropertyRef(custom_properties, "ua_table_a_48000");
					uk_table_property = JBox_MakePropertyRef(custom_properties, "uk_table_a_48000");
					break;
				case MODEL_B:
					ua_table_property = JBox_MakePropertyRef(custom_properties, "ua_table_b_48000");
					uk_table_property = JBox_MakePropertyRef(custom_properties, "uk_table_b_48000");
					break;
				case MODEL_C:
					ua_table_property = JBox_MakePropertyRef(custom_properties, "ua_table_c_48000");
					uk_table_property = JBox_MakePropertyRef(custom_properties, "uk_table_c_48000");
					break;
				case MODEL_D:
					ua_table_property = JBox_MakePropertyRef(custom_properties, "ua_table_d_48000");
					uk_table_property = JBox_MakePropertyRef(custom_properties, "uk_table_d_48000");
					break;
			}
			break;
		case 96000:
			switch(properties->model) {
				case MODEL_A:
					ua_table_property = JBox_MakePropertyRef(custom_properties, "ua_table_a_96000");
					uk_table_property = JBox_MakePropertyRef(custom_properties, "uk_table_a_96000");
					break;
				case MODEL_B:
					ua_table_property = JBox_MakePropertyRef(custom_properties, "ua_table_b_96000");
					uk_table_property = JBox_MakePropertyRef(custom_properties, "uk_table_b_96000");
					break;
				case MODEL_C:
					ua_table_property = JBox_MakePropertyRef(custom_properties, "ua_table_c_96000");
					uk_table_property = JBox_MakePropertyRef(custom_properties, "uk_table_c_96000");
					break;
				case MODEL_D:
					ua_table_property = JBox_MakePropertyRef(custom_properties, "ua_table_d_96000");
					uk_table_property = JBox_MakePropertyRef(custom_properties, "uk_table_d_96000");
					break;
			}
			break;
		case 192000:
			switch(properties->model) {
				case MODEL_A:
					ua_table_property = JBox_MakePropertyRef(custom_properties, "ua_table_a_192000");
					uk_table_property = JBox_MakePropertyRef(custom_properties, "uk_table_a_192000");
					break;
				case MODEL_B:
					ua_table_property = JBox_MakePropertyRef(custom_properties, "ua_table_b_192000");
					uk_table_property = JBox_MakePropertyRef(custom_properties, "uk_table_b_192000");
					break;
				case MODEL_C:
					ua_table_property = JBox_MakePropertyRef(custom_properties, "ua_table_c_192000");
					uk_table_property = JBox_MakePropertyRef(custom_properties, "uk_table_c_192000");
					break;
				case MODEL_D:
					ua_table_property = JBox_MakePropertyRef(custom_properties, "ua_table_d_192000");
					uk_table_property = JBox_MakePropertyRef(custom_properties, "uk_table_d_192000");
					break;
			}
			break;
		case 384000:
			switch(properties->model) {
				case MODEL_A:
					ua_table_property = JBox_MakePropertyRef(custom_properties, "ua_table_a_384000");
					uk_table_property = JBox_MakePropertyRef(custom_properties, "uk_table_a_384000");
					break;
				case MODEL_B:
					ua_table_property = JBox_MakePropertyRef(custom_properties, "ua_table_b_384000");
					uk_table_property = JBox_MakePropertyRef(custom_properties, "uk_table_b_384000");
					break;
				case MODEL_C:
					ua_table_property = JBox_MakePropertyRef(custom_properties, "ua_table_c_384000");
					uk_table_property = JBox_MakePropertyRef(custom_properties, "uk_table_c_384000");
					break;
				case MODEL_D:
					ua_table_property = JBox_MakePropertyRef(custom_properties, "ua_table_d_384000");
					uk_table_property = JBox_MakePropertyRef(custom_properties, "uk_table_d_384000");
					break;
			}
			break;
	}
	TJBox_Value ua_table_value = JBox_LoadMOMProperty(ua_table_property);
	TJBox_BLOBInfo ua_blob_info = JBox_GetBLOBInfo(ua_table_value);
	TJBox_Value uk_table_value = JBox_LoadMOMProperty(uk_table_property);
	TJBox_BLOBInfo uk_blob_info = JBox_GetBLOBInfo(uk_table_value);
	*/

	/*
	char message[100];
	int size = ua_blob_info.fSize;
	byte_to_ascii(message+0, *(((unsigned char *)&size)+3));
	byte_to_ascii(message+2, *(((unsigned char *)&size)+2));
	byte_to_ascii(message+4, *(((unsigned char *)&size)+1));
	byte_to_ascii(message+6, *(((unsigned char *)&size)+0));
	message[8] = 0x20;
	message[9] = 0x20;
	size = ua_blob_info.fResidentSize;
	byte_to_ascii(message+10, *(((unsigned char *)&size)+3));
	byte_to_ascii(message+12, *(((unsigned char *)&size)+2));
	byte_to_ascii(message+14, *(((unsigned char *)&size)+1));
	byte_to_ascii(message+16, *(((unsigned char *)&size)+0));
	message[18] = 0x20;
	message[19] = 0x20;
	size = uk_blob_info.fSize;
	byte_to_ascii(message+20, *(((unsigned char *)&size)+3));
	byte_to_ascii(message+22, *(((unsigned char *)&size)+2));
	byte_to_ascii(message+24, *(((unsigned char *)&size)+1));
	byte_to_ascii(message+26, *(((unsigned char *)&size)+0));
	message[28] = 0x20;
	message[29] = 0x20;
	size = uk_blob_info.fResidentSize;
	byte_to_ascii(message+30, *(((unsigned char *)&size)+3));
	byte_to_ascii(message+32, *(((unsigned char *)&size)+2));
	byte_to_ascii(message+34, *(((unsigned char *)&size)+1));
	byte_to_ascii(message+36, *(((unsigned char *)&size)+0));
	message[38] = 0;
	JBox_Trace("blam_values.txt", trace_line, message);
	trace_line++;
	*/

	/*
	if (ua_blob_info.fSize != ua_blob_info.fResidentSize) {
		//WriteDebug("Size: %d, Resident Size: %d\n", ua_blob_info.fSize, ua_blob_info.fResidentSize);
		//return false;
	}
	if (uk_blob_info.fSize != uk_blob_info.fResidentSize) {
		//WriteDebug("Size: %d, Resident Size: %d\n", ua_blob_info.fSize, ua_blob_info.fResidentSize);
		//return false;
	}
	JBox_GetBLOBData(ua_table_value, 0, sizeof(float)*TABLE_SAMPLE_COUNT*TABLE_SAMPLE_COUNT, (TJBox_UInt8*)ua_table);
	JBox_GetBLOBData(uk_table_value, 0, sizeof(float)*TABLE_SAMPLE_COUNT*TABLE_SAMPLE_COUNT, (TJBox_UInt8*)uk_table);
	simulation_l->set_tables(ua_table, uk_table);
	simulation_r->set_tables(ua_table, uk_table);
	//WriteDebug("hi %f\n", ua_table[700*TABLE_SAMPLE_COUNT+600]);
	*/
	return true;
}

// --- Private ---

// --- Public ---
dsp_t::dsp_t(data_t const *const properties_init, outputs_t *const outputs_init) : 
	properties(properties_init), outputs(outputs_init),
	model_prev(-1), quality_prev(-1), onoffbypass_prev(-1), my_dist(0), my_level(0), 
	dist_with_cv_value_prev(-1), level_with_cv_value_prev(-1), tables_loaded(false), 
	d_up_l(0), d_dn_l(0), d_up_r(0), d_dn_r(0), trace_line(1) {
	in_samples_l = new circular_buffer_t;
	in_samples_r = new circular_buffer_t;
	up_samples_l = new circular_buffer_t;
	up_samples_r = new circular_buffer_t;
	dist_samples_l = new circular_buffer_t;
	dist_samples_r = new circular_buffer_t;
	out_samples_l = new circular_buffer_t;
	out_samples_r = new circular_buffer_t;
	dry_delay_l = new circular_buffer_t;
	dry_delay_r = new circular_buffer_t;
	resampler = new resample_t;
	tone_stack_l = new tone_stack_circuit_t;
	tone_stack_r = new tone_stack_circuit_t;
	simulation_l = new simulation_t();
	simulation_r = new simulation_t();
	bass_boost_l = new bass_boost_t();
	bass_boost_r = new bass_boost_t();
	silent[AUDIO_OUT_L] = true;
	silent[AUDIO_OUT_R] = true;
	ua_table = new float[TABLE_SAMPLE_COUNT*TABLE_SAMPLE_COUNT];
	uk_table = new float[TABLE_SAMPLE_COUNT*TABLE_SAMPLE_COUNT];
}

dsp_t::~dsp_t() {
	delete in_samples_l;
	delete in_samples_r;
	delete up_samples_l;
	delete up_samples_r;
	delete dist_samples_l;
	delete dist_samples_r;
	delete out_samples_l;
	delete out_samples_r;
	delete dry_delay_l;
	delete dry_delay_r;
	delete resampler;
	delete tone_stack_l;
	delete tone_stack_r;
	delete simulation_l;
	delete simulation_r;
	delete bass_boost_l;
	delete bass_boost_r;
	delete[] ua_table;
	delete[] uk_table;
}

void dsp_t::reset(void) {

}

void dsp_t::init(dsp_t const *const prev) {
	quality_prev = prev->quality_prev;
	model_prev = prev->model_prev;
	onoffbypass_prev = prev->onoffbypass_prev;
}

void dsp_t::transport(double play_position) {
	if (play_position > 0.0) {
	}
}	

void dsp_t::process(TJBox_AudioSample **input_buffers, TJBox_AudioSample **output_buffers, int batch_size) {
	int internal_sample_rate = 48000;
	if (properties->quality == QUALITY_SUPERSAVER) {
		internal_sample_rate = 48000;
	}
	else if (properties->quality == QUALITY_CONSERVATIVE) {
		internal_sample_rate = 96000;
	}
	else if (properties->quality == QUALITY_NORMAL) {
		internal_sample_rate = 192000;
	}
	else if (properties->quality == QUALITY_SPLURGE) {
		internal_sample_rate = 384000;
	}
	bool l_connected = properties->audio_in_l_connected && properties->audio_out_l_connected;
	bool r_connected = properties->audio_in_r_connected && properties->audio_out_r_connected;
	for (int i = 0; i < batch_size; i++) {
		if (l_connected && (input_buffers[AUDIO_IN_L][i] > kJBox_SilentThreshold || input_buffers[AUDIO_IN_L][i] < -kJBox_SilentThreshold)) {
			silent[AUDIO_OUT_L] = false;
		}
		if (r_connected && (input_buffers[AUDIO_IN_R][i] > kJBox_SilentThreshold || input_buffers[AUDIO_IN_R][i] < -kJBox_SilentThreshold)) {
			silent[AUDIO_OUT_R] = false;
		}
	}
	if (properties->quality != quality_prev) {
		tables_loaded = load_tables(internal_sample_rate);
		if (tables_loaded) {
			simulation_l->set_tube_model(internal_sample_rate, properties->model);
			simulation_r->set_tube_model(internal_sample_rate, properties->model);
			quality_prev = properties->quality;
		}
	}
	if (properties->model != model_prev) {
		tables_loaded = load_tables(internal_sample_rate);
		if (tables_loaded) {
			simulation_l->set_tube_model(internal_sample_rate, properties->model);
			simulation_r->set_tube_model(internal_sample_rate, properties->model);
			model_prev = properties->model;
		}
	}
	if (properties->onoffbypass != onoffbypass_prev) {
		tables_loaded = load_tables(internal_sample_rate);
		if (tables_loaded) {
			simulation_l->set_tube_model(internal_sample_rate, properties->model);
			simulation_r->set_tube_model(internal_sample_rate, properties->model);
			onoffbypass_prev = properties->onoffbypass;
		}
	}
	if (!tables_loaded) {
		tables_loaded = load_tables(internal_sample_rate);
		for (int i = 0; i < batch_size; i++) {
			output_buffers[AUDIO_OUT_L][i] = 0.0;
			output_buffers[AUDIO_OUT_R][i] = 0.0;
		}
		return;
	}
	for (int i = 0; i < batch_size; i++) {
		((data_t*)properties)->tick(4);
		if (properties->dist_with_cv_value != dist_with_cv_value_prev) {
			my_dist = pow(10, 4*(properties->dist_with_cv_value - 6)/20);
			dist_with_cv_value_prev = properties->dist_with_cv_value;
		}
		if (properties->level_with_cv_value != level_with_cv_value_prev) {
			my_level = 6.0*pow(properties->level_with_cv_filtered, 3);
			level_with_cv_value_prev = properties->level_with_cv_value;
		}
		double mix = properties->mix_with_cv_filtered*properties->mix_with_cv_filtered;
		// left
		if (l_connected && properties->onoffbypass == ONOFFBYPASS_ON && !silent[AUDIO_OUT_L]) {
			if (properties->system_sample_rate == internal_sample_rate) {
				double wet;
				if (properties->tone == TONE_ON) {
					tone_stack_l->set_pot_values(properties->system_sample_rate, properties->bass_filtered, properties->mid_filtered, properties->treble_filtered);
					wet = tone_stack_l->tick(properties->system_sample_rate, simulation_l->tick(properties->system_sample_rate, my_dist*input_buffers[AUDIO_IN_L][i]));
				}
				else {
					wet = simulation_l->tick(properties->system_sample_rate, my_dist*input_buffers[AUDIO_IN_L][i]);
				}
				if (properties->bass_boost == BASS_BOOST_ON) {
					wet = bass_boost_l->tick(properties->system_sample_rate, wet, properties->model);
				}
				double mixed = -0.25*mix*wet + 1.5*(1 - mix)*input_buffers[AUDIO_IN_L][i];
                // Use dry_delay to add latency to mixed
                dry_delay_l->pushSample(my_level*mixed);
                dry_delay_l->sync();
                output_buffers[AUDIO_OUT_L][i] = (TJBox_AudioSample)dry_delay_l->readSample(-2*NUMBER_OF_ZERO_CROSSINGS-1);
			}
			else {
				do {
					in_samples_l->pushSample(input_buffers[AUDIO_IN_L][i]);
					int up_size = resampler->ccrma(in_samples_l, up_samples_l, 1, (double)internal_sample_rate/properties->system_sample_rate, &d_up_l);
					//int up_size = resampler->pirp(in_samples_l, up_samples_l, 1, 42, 2, (double)internal_sample_rate/properties->system_sample_rate, false, &d_up_l);
					while (up_size > 0) {
						if (properties->tone == TONE_ON) { // ??? don't oversample tone
							tone_stack_l->set_pot_values(internal_sample_rate, properties->bass_filtered, properties->mid_filtered, properties->treble_filtered);
							dist_samples_l->pushSample(tone_stack_l->tick(internal_sample_rate, simulation_l->tick(internal_sample_rate, my_dist*up_samples_l->popSample())));
						}
						else {
							dist_samples_l->pushSample(simulation_l->tick(internal_sample_rate, my_dist*up_samples_l->popSample()));
						}
						up_size--;
					}
					resampler->ccrma(dist_samples_l, out_samples_l, dist_samples_l->offset(), (double)properties->system_sample_rate/internal_sample_rate, &d_dn_l);
				} while (out_samples_l->offset() < 1);
				double wet = out_samples_l->popSample();
				if (properties->bass_boost == BASS_BOOST_ON) {
					wet = bass_boost_l->tick(properties->system_sample_rate, wet, properties->model);
				}
				dry_delay_l->pushSample(input_buffers[AUDIO_IN_L][i]);
				dry_delay_l->sync();
				double mixed = -0.25*mix*wet + 1.5*(1 - mix)*dry_delay_l->readSample(-2*NUMBER_OF_ZERO_CROSSINGS-1);
				output_buffers[AUDIO_OUT_L][i] = (TJBox_AudioSample)(my_level*mixed);
			}
		}
		else if (l_connected && properties->onoffbypass == ONOFFBYPASS_BYPASS && !silent[AUDIO_OUT_L]) {
            dry_delay_l->pushSample(input_buffers[AUDIO_IN_L][i]);
            dry_delay_l->sync();
			output_buffers[AUDIO_OUT_L][i] = (TJBox_AudioSample)dry_delay_l->readSample(-2*NUMBER_OF_ZERO_CROSSINGS-1);
		}
		else {
			output_buffers[AUDIO_OUT_L][i] = 0.0;
		}
		// right
		if (r_connected && properties->onoffbypass == ONOFFBYPASS_ON && !silent[AUDIO_OUT_R]) {
			if (properties->system_sample_rate == internal_sample_rate) {
				double wet;
				if (properties->tone == TONE_ON) {
					tone_stack_r->set_pot_values(properties->system_sample_rate, properties->bass_filtered, properties->mid_filtered, properties->treble_filtered);
					wet = tone_stack_r->tick(properties->system_sample_rate, simulation_r->tick(properties->system_sample_rate, my_dist*input_buffers[AUDIO_IN_R][i]));
				}
				else {
					wet = simulation_r->tick(properties->system_sample_rate, my_dist*input_buffers[AUDIO_IN_R][i]);
				}
				if (properties->bass_boost == BASS_BOOST_ON) {
					wet = bass_boost_r->tick(properties->system_sample_rate, wet, properties->model);
				}
				double mixed = -0.25*mix*wet + 1.5*(1 - mix)*input_buffers[AUDIO_IN_R][i];
                // Use dry_delay to add latency to mixed
                dry_delay_r->pushSample(my_level*mixed);
                dry_delay_r->sync();
				output_buffers[AUDIO_OUT_R][i] = (TJBox_AudioSample)dry_delay_r->readSample(-2*NUMBER_OF_ZERO_CROSSINGS-1);
			}
			else {
				do {
					in_samples_r->pushSample(input_buffers[AUDIO_IN_R][i]);
					int up_size = resampler->ccrma(in_samples_r, up_samples_r, 1, (double)internal_sample_rate/properties->system_sample_rate, &d_up_r);
					//int up_size = resampler->pirp(in_samples_r, up_samples_r, 1, 42, 2, (double)internal_sample_rate/properties->system_sample_rate, false, &d_up_r);
					while (up_size > 0) {
						if (properties->tone == TONE_ON) {
							tone_stack_r->set_pot_values(internal_sample_rate, properties->bass_filtered, properties->mid_filtered, properties->treble_filtered);
							dist_samples_r->pushSample(tone_stack_r->tick(internal_sample_rate, simulation_r->tick(internal_sample_rate, my_dist*up_samples_r->popSample())));
						}
						else {
							dist_samples_r->pushSample(simulation_r->tick(internal_sample_rate, my_dist*up_samples_r->popSample()));
						}
						up_size--;
					}
					resampler->ccrma(dist_samples_r, out_samples_r, dist_samples_r->offset(), (double)properties->system_sample_rate/internal_sample_rate, &d_dn_r);
				} while (out_samples_r->offset() < 1);
				double wet = out_samples_r->popSample();
				if (properties->bass_boost == BASS_BOOST_ON) {
					wet = bass_boost_r->tick(properties->system_sample_rate, wet, properties->model);
				}
				dry_delay_r->pushSample(input_buffers[AUDIO_IN_R][i]);
				dry_delay_r->sync();
				double mixed = -0.25*mix*wet + 1.5*(1 - mix)*dry_delay_r->readSample(-2*NUMBER_OF_ZERO_CROSSINGS-1);
				output_buffers[AUDIO_OUT_R][i] = (TJBox_AudioSample)(my_level*mixed);
			}
		}
		else if (r_connected && properties->onoffbypass == ONOFFBYPASS_BYPASS && !silent[AUDIO_OUT_R]) {
            dry_delay_r->pushSample(input_buffers[AUDIO_IN_R][i]);
            dry_delay_r->sync();
			output_buffers[AUDIO_OUT_R][i] = (TJBox_AudioSample)dry_delay_r->readSample(-2*NUMBER_OF_ZERO_CROSSINGS-1);
		}
		else {
			output_buffers[AUDIO_OUT_R][i] = 0.0;
		}
		// mono to stereo splitter
		if (l_connected && !properties->audio_in_r_connected && properties->audio_out_r_connected) {
			output_buffers[AUDIO_OUT_R][i] = output_buffers[AUDIO_OUT_L][i];
		}
		if (r_connected && !properties->audio_in_l_connected && properties->audio_out_l_connected) {
			output_buffers[AUDIO_OUT_L][i] = output_buffers[AUDIO_OUT_R][i];
		}
	}
	silent[AUDIO_OUT_L] = true;
	silent[AUDIO_OUT_R] = true;
	for (int i = 0; i < batch_size; i++) {
		if (l_connected && (output_buffers[AUDIO_OUT_L][i] > kJBox_SilentThreshold || output_buffers[AUDIO_OUT_L][i] < -kJBox_SilentThreshold)) {
			silent[AUDIO_OUT_L] = false;
		}
		if (r_connected && (output_buffers[AUDIO_OUT_R][i] > kJBox_SilentThreshold || output_buffers[AUDIO_OUT_R][i] < -kJBox_SilentThreshold)) {
			silent[AUDIO_OUT_R] = false;
		}
	}
}

}
