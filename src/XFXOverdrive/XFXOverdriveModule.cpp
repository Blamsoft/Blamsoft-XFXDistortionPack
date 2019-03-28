//------------------------------------------------------------------------
//  XFX Distortion Pack
//  Copyright (C) 2019  Blamsoft, Inc.
//------------------------------------------------------------------------
#include "../XFXDistortionPack.hpp"
#include "../common/types.h"
#include "properties.h"
#include "outputs.h"
#include "dsp.h"

using namespace XFXOverdrive;

struct EnableParamQuantity : ParamQuantity {
	std::string getDisplayValueString() override {
		if (!module) return ui::Quantity::getDisplayValueString();
		float v = getDisplayValue();
		if (v == 0.f) return string::f("Off");
		if (v == 1.f) return string::f("On");
		return string::f("getDisplayValueString() error");
	}
};

struct DC9Module : Module {
	enum ParamIds {
		ENABLE_PARAM,
		TONE_PARAM,
		DRIVE_PARAM,
		MIX_PARAM,
		LEVEL_PARAM,
		NUM_PARAMS
	};
	enum InputIds {
		TONE_INPUT,
		DRIVE_INPUT,
		MIX_INPUT,
		LEVEL_INPUT,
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

	data_t *dsp_properties;
	data_t *prev_dsp_properties;
	outputs_t *dsp_outputs;
	dsp_t *dsp_state;
	dsp_t *prev_dsp_state;

	double cross_fade_counter;
	double cross_fade_increment;
	bool cross_fade;
	int onoffbypass_prev;

	DC9Module() {
		config(NUM_PARAMS, NUM_INPUTS, NUM_OUTPUTS, NUM_LIGHTS);

		// min, max, default, name, units, base, mult, offset
		params[ENABLE_PARAM].config<EnableParamQuantity>(0.f, 1.f, 1.f, "Enable");
		params[TONE_PARAM].config(0.f, 1.f, 0.5f, "Tone", "", 0.f, 11.f, 0.f);
		params[DRIVE_PARAM].config(0.f, 1.f, 0.5f, "Drive", "", 0.f, 11.f, 0.f);
		params[MIX_PARAM].config(0.f, 1.f, 1.f, "Mix", "%", 0.f, 100.f, 0.f);
		params[LEVEL_PARAM].config(0.f, 1.f, 0.75f, "Level", "", 0.f, 11.f, 0.f);

		dsp_properties = new data_t();
		prev_dsp_properties = new data_t();
		dsp_outputs = new outputs_t();
		dsp_state = new dsp_t(dsp_properties, dsp_outputs);
		prev_dsp_state = new dsp_t(prev_dsp_properties, dsp_outputs);
		cross_fade_counter = 0;
		cross_fade = false;
		onoffbypass_prev = 2;
		cross_fade_increment = 20;
	}

	~DC9Module() {
		delete dsp_properties;
		delete prev_dsp_properties;
		delete dsp_outputs;
		delete dsp_state;
		delete prev_dsp_state;
	}
	
	void process(const ProcessArgs &args) override;
};


void DC9Module::process(const ProcessArgs &args) {
	dsp_properties->audio_in_l_connected = true;
	dsp_properties->audio_in_r_connected = true;
	dsp_properties->audio_out_l_connected = true;
	dsp_properties->audio_out_r_connected = true;

	dsp_properties->system_sample_rate = args.sampleRate;
	dsp_properties->quality = 2;

	int onoffbypass = 0;
	if (params[ENABLE_PARAM].getValue() > 0) {
		onoffbypass = 1;
	}
	else {
		onoffbypass = 2;
	}
	if (onoffbypass != onoffbypass_prev) {
		data_t *swap_properties = prev_dsp_properties;
		prev_dsp_properties = dsp_properties;
		dsp_properties = swap_properties;
		// Swap DSP
		dsp_t *swap_dsp_state = prev_dsp_state;
		prev_dsp_state = dsp_state;
		dsp_state = swap_dsp_state;
		// Initialize
		dsp_properties->copy(prev_dsp_properties);
		dsp_state->init(prev_dsp_state);
		// Start cross fade
		cross_fade = true;
		cross_fade_counter = 0.0;
		onoffbypass_prev = onoffbypass;
	}
	dsp_properties->onoffbypass = onoffbypass;

	dsp_properties->tone_with_cv = params[TONE_PARAM].getValue();
	dsp_properties->tone_with_cv += 0.1*inputs[TONE_INPUT].getVoltage();
	dsp_properties->tone_with_cv = clamp(dsp_properties->tone_with_cv, 0.0f, 1.0f);

	dsp_properties->drive_with_cv = params[DRIVE_PARAM].getValue();
	dsp_properties->drive_with_cv += 0.1*inputs[DRIVE_INPUT].getVoltage();
	dsp_properties->drive_with_cv = clamp(dsp_properties->drive_with_cv, 0.0f, 1.0f);

	dsp_properties->level_with_cv = params[LEVEL_PARAM].getValue();
	dsp_properties->level_with_cv += 0.1*inputs[LEVEL_INPUT].getVoltage();
	dsp_properties->level_with_cv = clamp(dsp_properties->level_with_cv, 0.0f, 1.0f);

	dsp_properties->mix_with_cv = params[MIX_PARAM].getValue();
	dsp_properties->mix_with_cv += 0.1*inputs[MIX_INPUT].getVoltage();
	dsp_properties->mix_with_cv = clamp(dsp_properties->mix_with_cv, 0.0f, 1.0f);

	TJBox_AudioSample input_1 = 0.2f*inputs[IN1_INPUT].getVoltage(); 
	TJBox_AudioSample input_2 = 0.2f*inputs[IN2_INPUT].getVoltage();
	
	TJBox_AudioSample *input_buffers[2];
	input_buffers[0] = &input_1;
	input_buffers[1] = &input_2;

	TJBox_AudioSample output_1 = 0.0; 
	TJBox_AudioSample output_2 = 0.0; 
	
	TJBox_AudioSample *output_buffers[2];
	output_buffers[0] = &output_1;
	output_buffers[1] = &output_2;
	
	dsp_state->process(input_buffers, output_buffers, 1);

	if (cross_fade) {
		TJBox_AudioSample *input_buffers_prev[2];
		input_buffers_prev[0] = &input_1;
		input_buffers_prev[1] = &input_2;

		TJBox_AudioSample output_1_prev = 0.0; 
		TJBox_AudioSample output_2_prev = 0.0; 
		
		TJBox_AudioSample *output_buffers_prev[2];
		output_buffers_prev[0] = &output_1_prev;
		output_buffers_prev[1] = &output_2_prev;
		
		prev_dsp_state->process(input_buffers_prev, output_buffers_prev, 1);

		double cross_fader = (double)cross_fade_counter/dsp_properties->system_sample_rate;
		outputs[OUT1_OUTPUT].setVoltage(cross_fader*output_1 + (1.0-cross_fader)*output_1_prev);
		outputs[OUT2_OUTPUT].setVoltage(cross_fader*output_2 + (1.0-cross_fader)*output_2_prev);

		if (cross_fade_counter < dsp_properties->system_sample_rate) {
        	cross_fade_counter += cross_fade_increment;
        }
		if (cross_fade_counter >= dsp_properties->system_sample_rate) {
            cross_fade = false;
        }
	}
	else {
		outputs[OUT1_OUTPUT].setVoltage(output_1);
		outputs[OUT2_OUTPUT].setVoltage(output_2);
	}

	outputs[OUT1_OUTPUT].value *= 5;
	outputs[OUT2_OUTPUT].value *= 5;
}

struct XFXOverdriveKnob : SVGKnob {
    XFXOverdriveKnob() {
        box.size = Vec(36, 36);
        minAngle = -0.75*M_PI;
        maxAngle = 0.75*M_PI;
        setSvg(APP->window->loadSvg(asset::plugin(pluginInstance, "res/XFXOverdriveKnob.svg")));
    }
};

struct XFXOverdrivePort : SVGPort {
	XFXOverdrivePort() {
		setSvg(APP->window->loadSvg(asset::plugin(pluginInstance, "res/XFXOverdrivePort.svg")));
	}
};

struct XFXOverdriveSwitch : SVGSwitch {
	XFXOverdriveSwitch() {
		addFrame(APP->window->loadSvg(asset::plugin(pluginInstance, "res/XFXOverdriveSwitch0.svg")));
		addFrame(APP->window->loadSvg(asset::plugin(pluginInstance, "res/XFXOverdriveSwitch1.svg")));
	}
};

struct DC9ModuleWidget : ModuleWidget {
	DC9ModuleWidget(DC9Module *module) {
		setModule(module);
		setPanel(APP->window->loadSvg(asset::plugin(pluginInstance, "res/XFXOverdrivePanel.svg")));

		addChild(createWidget<ScrewSilver>(Vec(0, 0)));
		addChild(createWidget<ScrewSilver>(Vec(box.size.x - 1 * RACK_GRID_WIDTH, 0)));
		addChild(createWidget<ScrewSilver>(Vec(0, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));
		addChild(createWidget<ScrewSilver>(Vec(box.size.x - 1 * RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));

		addParam(createParam<XFXOverdriveSwitch>(Vec(box.size.x/2 - 13.34/2, 48), module, DC9Module::ENABLE_PARAM));

		addParam(createParam<XFXOverdriveKnob>(Vec(56.5 - 33.44/2, 95.0 - 33.44/2), module, DC9Module::TONE_PARAM));
		addParam(createParam<XFXOverdriveKnob>(Vec(56.5 - 33.44/2, 149.5 - 33.44/2), module, DC9Module::DRIVE_PARAM));
		addParam(createParam<XFXOverdriveKnob>(Vec(56.5 - 33.44/2, 203.3 - 33.44/2), module, DC9Module::MIX_PARAM));
		addParam(createParam<XFXOverdriveKnob>(Vec(56.5 - 33.44/2, 257.0 - 33.44/2), module, DC9Module::LEVEL_PARAM));

		addInput(createInput<XFXOverdrivePort>(Vec(21.3 - 11.635, 95.0 - 10.08), module, DC9Module::TONE_INPUT));
		addInput(createInput<XFXOverdrivePort>(Vec(21.3 - 11.635, 149.5 - 10.08), module, DC9Module::DRIVE_INPUT));
		addInput(createInput<XFXOverdrivePort>(Vec(21.3 - 11.635, 203.3 - 10.08), module, DC9Module::MIX_INPUT));
		addInput(createInput<XFXOverdrivePort>(Vec(21.3 - 11.635, 257.0 - 10.08), module, DC9Module::LEVEL_INPUT));

		addInput(createInput<XFXOverdrivePort>(Vec(19.3 - 11.635, 305.4 - 10.08), module, DC9Module::IN1_INPUT));
		addInput(createInput<XFXOverdrivePort>(Vec(47.0 - 11.635, 305.4 - 10.08), module, DC9Module::IN2_INPUT));

		addOutput(createOutput<XFXOverdrivePort>(Vec(19.3 - 11.635, 332.7 - 10.08), module, DC9Module::OUT1_OUTPUT));
		addOutput(createOutput<XFXOverdrivePort>(Vec(47.0 - 11.635, 332.7 - 10.08), module, DC9Module::OUT2_OUTPUT));
	}
};

Model *modelDC9Module = createModel<DC9Module, DC9ModuleWidget>("Blamsoft-XFXOverdrive");
