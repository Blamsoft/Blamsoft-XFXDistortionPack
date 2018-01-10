#include "../XFXDistortionPack.hpp"

struct t00bModule : Module {
	enum ParamIds {
		ENABLE_PARAM,
		LOW_TIME_PARAM,
		MID_TIME_PARAM,
		CROSSOVER_PARAM,
		DAMPING_PARAM,
		DELAY_PARAM,
		MOD_AMOUNT_PARAM,
		MOD_RATE_PARAM,
		MIX_PARAM,
		NUM_PARAMS
	};
	enum InputIds {
		LOW_TIME_INPUT,
		MID_TIME_INPUT,
		CROSSOVER_INPUT,
		DAMPING_INPUT,
		DELAY_INPUT,
		MOD_AMOUNT_INPUT,
		MOD_RATE_INPUT,
		MIX_INPUT,
		IN1_INPUT,
		IN2_INPUT,
		NUM_INPUTS
	};
	enum OutputIds {
		OUT1_OUTPUT,
		OUT2_OUTPUT,
		NUM_OUTPUTS
	};
	enum LightIds {
		NUM_LIGHTS
	};

	/*
	data_t *properties;
	reverb_t *reverb;
	circular_buffer_t *in_samples;
	circular_buffer_t *internal_samples;
	circular_buffer_t *effect_samples;
	circular_buffer_t *out_samples;
	resample_t *resampler;
	*/
	
	t00bModule() : Module(NUM_PARAMS, NUM_INPUTS, NUM_OUTPUTS, NUM_LIGHTS) {
		/*
		properties = new data_t();
		reverb = new reverb_t(properties);
		in_samples = new circular_buffer_t();
		internal_samples = new circular_buffer_t();
		effect_samples = new circular_buffer_t();
		out_samples = new circular_buffer_t();
		resampler = new resample_t();
		*/
	}

	~t00bModule() {
		/*
		delete properties;
		delete reverb;
		delete in_samples;
		delete internal_samples;
		delete effect_samples;
		delete out_samples;
		delete resampler;
		*/
	}
	
	void step() override;
};


void t00bModule::step() {
	/*
	int system_sample_rate = engineGetSampleRate();

	properties->fx_reverb_enable = params[ENABLE_PARAM].value > 0;

	properties->fx_reverb_low_time_with_mod = params[LOW_TIME_PARAM].value;
	properties->fx_reverb_low_time_with_mod += 0.1*inputs[LOW_TIME_INPUT].value;
	properties->fx_reverb_low_time_with_mod = clampf(properties->fx_reverb_low_time_with_mod, 0.0, 1.0);

	properties->fx_reverb_mid_time_with_mod = params[MID_TIME_PARAM].value;
	properties->fx_reverb_mid_time_with_mod += 0.1*inputs[MID_TIME_INPUT].value;
	properties->fx_reverb_mid_time_with_mod = clampf(properties->fx_reverb_mid_time_with_mod, 0.0, 1.0);

	properties->fx_reverb_crossover_with_mod = params[CROSSOVER_PARAM].value;
	properties->fx_reverb_crossover_with_mod += 0.1*inputs[CROSSOVER_INPUT].value;
	properties->fx_reverb_crossover_with_mod = clampf(properties->fx_reverb_crossover_with_mod, 0.0, 1.0);

	properties->fx_reverb_damping_with_mod = params[DAMPING_PARAM].value;
	properties->fx_reverb_damping_with_mod += 0.1*inputs[DAMPING_INPUT].value;
	properties->fx_reverb_damping_with_mod = clampf(properties->fx_reverb_damping_with_mod, 0.0, 1.0);

	properties->fx_reverb_delay_with_mod = params[DELAY_PARAM].value;
	properties->fx_reverb_delay_with_mod += 0.1*inputs[DELAY_INPUT].value;
	properties->fx_reverb_delay_with_mod = clampf(properties->fx_reverb_delay_with_mod, 0.0, 1.0);

	properties->fx_reverb_mod_amt_with_mod = params[MOD_AMOUNT_PARAM].value;
	properties->fx_reverb_mod_amt_with_mod += 0.1*inputs[MOD_AMOUNT_INPUT].value;
	properties->fx_reverb_mod_amt_with_mod = clampf(properties->fx_reverb_mod_amt_with_mod, 0.0, 1.0);

	properties->fx_reverb_mod_rate_with_mod = params[MOD_RATE_PARAM].value;
	properties->fx_reverb_mod_rate_with_mod += 0.1*inputs[MOD_RATE_INPUT].value;
	properties->fx_reverb_mod_rate_with_mod = clampf(properties->fx_reverb_mod_rate_with_mod, 0.0, 1.0);

	properties->fx_reverb_mix_with_mod = params[MIX_PARAM].value;
	properties->fx_reverb_mix_with_mod += 0.1*inputs[MIX_INPUT].value;
	properties->fx_reverb_mix_with_mod = clampf(properties->fx_reverb_mix_with_mod, 0.0, 1.0);

	double rho = (double)system_sample_rate/INTERNAL_SAMPLE_RATE;
	float4x32 input_vec = zeros;
	input_vec[0] = inputs[IN1_INPUT].value;
	input_vec[1] = inputs[IN2_INPUT].value;
	in_samples->pushSample(input_vec);
	resampler->ccrma(in_samples, internal_samples, 1.0/rho, true);
	while (out_samples->offset() < 1) {
		properties->tick(1);
		float4x32 effect_vec = reverb->tick(properties->fx_reverb_enable, internal_samples->popSample());
		if (system_sample_rate != INTERNAL_SAMPLE_RATE) {
            effect_samples->pushSample(effect_vec);
            resampler->ccrma(effect_samples, out_samples, rho, true);
        }
        else {
            out_samples->pushSample(effect_vec);
        }
	}
	float4x32 sample = out_samples->popSample();
	outputs[OUT1_OUTPUT].value = sample[0];
	outputs[OUT2_OUTPUT].value = sample[1];
	*/
}


t00bModuleWidget::t00bModuleWidget() {
	t00bModule *module = new t00bModule();
	setModule(module);
	int width = 18*RACK_GRID_WIDTH;
	box.size = Vec(width, RACK_GRID_HEIGHT);

	{
		SVGPanel *panel = new SVGPanel();
		panel->box.size = box.size;
		panel->setBackground(SVG::load(assetPlugin(plugin, "res/t00b.svg")));
		addChild(panel);
	}

	addChild(createScrew<ScrewSilver>(Vec(RACK_GRID_WIDTH, 0)));
	addChild(createScrew<ScrewSilver>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, 0)));
	addChild(createScrew<ScrewSilver>(Vec(RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));
	addChild(createScrew<ScrewSilver>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));

	addParam(createParam<CKSS>(Vec(220, 26), module, t00bModule::ENABLE_PARAM, 0.0, 1.0, 1.0));

	addParam(createParam<Davies1900hBlackKnob>(Vec(width/4.0 - 36/2, 60), module, t00bModule::MID_TIME_PARAM, 0.0, 1.0, 0.5));
	addParam(createParam<Davies1900hBlackKnob>(Vec(width/4.0 - 36/2, 113), module, t00bModule::LOW_TIME_PARAM, 0.0, 1.0, 0.5));
	addParam(createParam<Davies1900hBlackKnob>(Vec(width/4.0 - 36/2, 166), module, t00bModule::DAMPING_PARAM, 0.0, 1.0, 0.5));
	addParam(createParam<Davies1900hBlackKnob>(Vec(width/4.0 - 36/2, 228), module, t00bModule::DELAY_PARAM, 0.0, 1.0, 0.25));

	addParam(createParam<Davies1900hBlackKnob>(Vec(3*width/4.0 - 36/2, 87), module, t00bModule::CROSSOVER_PARAM, 0.0, 1.0, 0.5));
	addParam(createParam<Davies1900hBlackKnob>(Vec(3*width/4.0 - 36/2, 166), module, t00bModule::MOD_RATE_PARAM, 0.0, 1.0, 0.5));
	addParam(createParam<Davies1900hBlackKnob>(Vec(3*width/4.0 - 36/2, 228), module, t00bModule::MOD_AMOUNT_PARAM, 0.0, 1.0, 0.25));

	addParam(createParam<Davies1900hLargeBlackKnob>(Vec(width/2-54/2, 205), module, t00bModule::MIX_PARAM, 0.0, 1.0, 0.5));

	addInput(createInput<PJ301MPort>(Vec(width/9.0 - 23/2.0, 66), module, t00bModule::MID_TIME_INPUT));
	addInput(createInput<PJ301MPort>(Vec(width/9.0 - 23/2.0, 119), module, t00bModule::LOW_TIME_INPUT));
	addInput(createInput<PJ301MPort>(Vec(width/9.0 - 23/2.0, 172), module, t00bModule::DAMPING_INPUT));
	addInput(createInput<PJ301MPort>(Vec(width/9.0 - 23/2.0, 234), module, t00bModule::DELAY_INPUT));

	addInput(createInput<PJ301MPort>(Vec(8*width/9.0 - 23/2.0, 90), module, t00bModule::CROSSOVER_INPUT));
	addInput(createInput<PJ301MPort>(Vec(8*width/9.0 - 23/2.0, 172), module, t00bModule::MOD_RATE_INPUT));
	addInput(createInput<PJ301MPort>(Vec(8*width/9.0 - 23/2.0, 234), module, t00bModule::MOD_AMOUNT_INPUT));

	addInput(createInput<PJ301MPort>(Vec(width/2 - 23/2.0, 270), module, t00bModule::MIX_INPUT));

	addInput(createInput<PJ301MPort>(Vec(width/9.0 - 23/2.0, 302), module, t00bModule::IN1_INPUT));
	addInput(createInput<PJ301MPort>(Vec(width/4.0 - 23/2.0, 302), module, t00bModule::IN2_INPUT));

	addOutput(createOutput<PJ301MPort>(Vec(3*width/4.0 - 23/2.0, 302), module, t00bModule::OUT1_OUTPUT));
	addOutput(createOutput<PJ301MPort>(Vec(8*width/9.0 - 23/2.0, 302), module, t00bModule::OUT2_OUTPUT));
}
