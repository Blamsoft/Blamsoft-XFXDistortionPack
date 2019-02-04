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

	DC9Module() : Module(NUM_PARAMS, NUM_INPUTS, NUM_OUTPUTS, NUM_LIGHTS) {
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
	
	void step() override;
};


void DC9Module::step() {
	dsp_properties->audio_in_l_connected = true;
	dsp_properties->audio_in_r_connected = true;
	dsp_properties->audio_out_l_connected = true;
	dsp_properties->audio_out_r_connected = true;

	dsp_properties->system_sample_rate = engineGetSampleRate();
	dsp_properties->quality = 2;

	int onoffbypass = 0;
	if (params[ENABLE_PARAM].value > 0) {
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

	dsp_properties->tone_with_cv = params[TONE_PARAM].value;
	dsp_properties->tone_with_cv += 0.1*inputs[TONE_INPUT].value;
	dsp_properties->tone_with_cv = clamp(dsp_properties->tone_with_cv, 0.0f, 1.0f);

	dsp_properties->drive_with_cv = params[DRIVE_PARAM].value;
	dsp_properties->drive_with_cv += 0.1*inputs[DRIVE_INPUT].value;
	dsp_properties->drive_with_cv = clamp(dsp_properties->drive_with_cv, 0.0f, 1.0f);

	dsp_properties->level_with_cv = params[LEVEL_PARAM].value;
	dsp_properties->level_with_cv += 0.1*inputs[LEVEL_INPUT].value;
	dsp_properties->level_with_cv = clamp(dsp_properties->level_with_cv, 0.0f, 1.0f);

	dsp_properties->mix_with_cv = params[MIX_PARAM].value;
	dsp_properties->mix_with_cv += 0.1*inputs[MIX_INPUT].value;
	dsp_properties->mix_with_cv = clamp(dsp_properties->mix_with_cv, 0.0f, 1.0f);

	inputs[IN1_INPUT].value *= 0.2;
	inputs[IN2_INPUT].value *= 0.2;

	TJBox_AudioSample input_1 = inputs[IN1_INPUT].value; 
	TJBox_AudioSample input_2 = inputs[IN2_INPUT].value;
	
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
		outputs[OUT1_OUTPUT].value = cross_fader*output_1 + (1.0-cross_fader)*output_1_prev;
		outputs[OUT2_OUTPUT].value = cross_fader*output_2 + (1.0-cross_fader)*output_2_prev;

		if (cross_fade_counter < dsp_properties->system_sample_rate) {
        	cross_fade_counter += cross_fade_increment;
        }
		if (cross_fade_counter >= dsp_properties->system_sample_rate) {
            cross_fade = false;
        }
	}
	else {
		outputs[OUT1_OUTPUT].value = output_1;
		outputs[OUT2_OUTPUT].value = output_2;
	}

	outputs[OUT1_OUTPUT].value *= 5;
	outputs[OUT2_OUTPUT].value *= 5;
}

struct XFXOverdriveKnob : SVGKnob {
    XFXOverdriveKnob() {
        box.size = Vec(36, 36);
        minAngle = -0.75*M_PI;
        maxAngle = 0.75*M_PI;
        setSVG(SVG::load(assetPlugin(plugin, "res/XFXOverdriveKnob.svg")));
    }
};

struct XFXOverdrivePort : SVGPort {
	XFXOverdrivePort() {
		background->svg = SVG::load(assetPlugin(plugin, "res/XFXOverdrivePort.svg"));
		background->wrap();
		box.size = background->box.size;
	}
};

struct XFXOverdriveSwitch : SVGSwitch, ToggleSwitch {
	XFXOverdriveSwitch() {
		addFrame(SVG::load(assetPlugin(plugin, "res/XFXOverdriveSwitch0.svg")));
		addFrame(SVG::load(assetPlugin(plugin, "res/XFXOverdriveSwitch1.svg")));
	}
};

struct DC9ModuleWidget : ModuleWidget {
	DC9ModuleWidget(DC9Module *module) : ModuleWidget(module) {
		box.size = Vec(6*RACK_GRID_WIDTH, RACK_GRID_HEIGHT);

		{
			SVGPanel *panel = new SVGPanel();
			panel->box.size = box.size;
			panel->setBackground(SVG::load(assetPlugin(plugin, "res/XFXOverdrivePanel.svg")));
			addChild(panel);
		}

		addChild(Widget::create<ScrewSilver>(Vec(0, 0)));
		addChild(Widget::create<ScrewSilver>(Vec(box.size.x - 1 * RACK_GRID_WIDTH, 0)));
		addChild(Widget::create<ScrewSilver>(Vec(0, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));
		addChild(Widget::create<ScrewSilver>(Vec(box.size.x - 1 * RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));

		addParam(ParamWidget::create<XFXOverdriveSwitch>(Vec(box.size.x/2 - 13.34/2, 48), module, DC9Module::ENABLE_PARAM, 0.0, 1.0, 1.0));

		addParam(ParamWidget::create<XFXOverdriveKnob>(Vec(56.5 - 33.44/2, 95.0 - 33.44/2), module, DC9Module::TONE_PARAM, 0.0, 1.0, 0.5));
		addParam(ParamWidget::create<XFXOverdriveKnob>(Vec(56.5 - 33.44/2, 149.5 - 33.44/2), module, DC9Module::DRIVE_PARAM, 0.0, 1.0, 0.5));
		addParam(ParamWidget::create<XFXOverdriveKnob>(Vec(56.5 - 33.44/2, 203.3 - 33.44/2), module, DC9Module::MIX_PARAM, 0.0, 1.0, 1.0));
		addParam(ParamWidget::create<XFXOverdriveKnob>(Vec(56.5 - 33.44/2, 257.0 - 33.44/2), module, DC9Module::LEVEL_PARAM, 0.0, 1.0, 0.75));

		addInput(Port::create<XFXOverdrivePort>(Vec(21.3 - 11.635, 95.0 - 10.08), Port::INPUT, module, DC9Module::TONE_INPUT));
		addInput(Port::create<XFXOverdrivePort>(Vec(21.3 - 11.635, 149.5 - 10.08), Port::INPUT, module, DC9Module::DRIVE_INPUT));
		addInput(Port::create<XFXOverdrivePort>(Vec(21.3 - 11.635, 203.3 - 10.08), Port::INPUT, module, DC9Module::MIX_INPUT));
		addInput(Port::create<XFXOverdrivePort>(Vec(21.3 - 11.635, 257.0 - 10.08), Port::INPUT, module, DC9Module::LEVEL_INPUT));

		addInput(Port::create<XFXOverdrivePort>(Vec(19.3 - 11.635, 305.4 - 10.08), Port::INPUT, module, DC9Module::IN1_INPUT));
		addInput(Port::create<XFXOverdrivePort>(Vec(47.0 - 11.635, 305.4 - 10.08), Port::INPUT, module, DC9Module::IN2_INPUT));

		addOutput(Port::create<XFXOverdrivePort>(Vec(19.3 - 11.635, 332.7 - 10.08), Port::OUTPUT, module, DC9Module::OUT1_OUTPUT));
		addOutput(Port::create<XFXOverdrivePort>(Vec(47.0 - 11.635, 332.7 - 10.08), Port::OUTPUT, module, DC9Module::OUT2_OUTPUT));
	}
};

Model *modelDC9Module = Model::create<DC9Module, DC9ModuleWidget>("Blamsoft", "Blamsoft-XFXOverdrive", "XFX Overdrive", EFFECT_TAG, DISTORTION_TAG);
