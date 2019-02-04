//------------------------------------------------------------------------
//  XFX Distortion Pack
//  Copyright (C) 2019  Blamsoft, Inc.
//------------------------------------------------------------------------
#include "../XFXDistortionPack.hpp"
#include "../common/types.h"
#include "properties.h"
#include "outputs.h"
#include "dsp.h"

using namespace XFXTube;

struct t00bModule : Module {
	enum ParamIds {
		ENABLE_PARAM,
		BASS_PARAM,
		MID_PARAM,
		TREB_PARAM,
		DIST_PARAM,
		TONE_PARAM,
		MIX_PARAM,
		XBASS_PARAM,
		LEVEL_PARAM,
		MODEL_PARAM,
		NUM_PARAMS
	};
	enum InputIds {
		DIST_INPUT,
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
	int tone_prev;
	int bass_boost_prev;
	int model_prev;
	std::string plugin_path;

	t00bModule() : Module(NUM_PARAMS, NUM_INPUTS, NUM_OUTPUTS, NUM_LIGHTS) {
		dsp_properties = new data_t();
		prev_dsp_properties = new data_t();
		dsp_outputs = new outputs_t();
		dsp_state = new dsp_t(dsp_properties, dsp_outputs);
		prev_dsp_state = new dsp_t(prev_dsp_properties, dsp_outputs);
		cross_fade_counter = 0;
		cross_fade = false;
		onoffbypass_prev = 2;
		tone_prev = 1;
		bass_boost_prev = 0;
		model_prev = 0;
		cross_fade_increment = 20;
	}

	~t00bModule() {
		delete dsp_properties;
		delete prev_dsp_properties;
		delete dsp_outputs;
		delete dsp_state;
		delete prev_dsp_state;
	}
	
	void step() override;
};


void t00bModule::step() {
	dsp_properties->audio_in_l_connected = true;
	dsp_properties->audio_in_r_connected = true;
	dsp_properties->audio_out_l_connected = true;
	dsp_properties->audio_out_r_connected = true;

	dsp_properties->system_sample_rate = engineGetSampleRate();
	dsp_properties->quality = 2;
	dsp_properties->plugin_path = plugin_path;

	int onoffbypass = 0;
	if (params[ENABLE_PARAM].value > 0) {
		onoffbypass = 1;
	}
	else {
		onoffbypass = 2;
	}

	int tone = 0;
	if (params[TONE_PARAM].value > 0) {
		tone = 1;
	}
	else {
		tone = 0;
	}

	int bass_boost = 0;
	if (params[XBASS_PARAM].value > 0) {
		bass_boost = 1;
	}
	else {
		bass_boost = 0;
	}

	int model = (int)params[MODEL_PARAM].value;
	
	if (onoffbypass != onoffbypass_prev || tone != tone_prev || bass_boost != bass_boost_prev || model != model_prev) {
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
		tone_prev = tone;
		bass_boost_prev = bass_boost;
		model_prev = model;
	}
	dsp_properties->onoffbypass = onoffbypass;
	dsp_properties->tone = tone;
	dsp_properties->bass_boost = bass_boost;
	dsp_properties->model = model;

	dsp_properties->bass = params[BASS_PARAM].value;
	dsp_properties->bass = clamp(dsp_properties->bass, 0.0f, 1.0f);

	dsp_properties->mid = params[MID_PARAM].value;
	dsp_properties->mid = clamp(dsp_properties->mid, 0.0f, 1.0f);

	dsp_properties->treble = params[TREB_PARAM].value;
	dsp_properties->treble = clamp(dsp_properties->treble, 0.0f, 1.0f);

	dsp_properties->dist_with_cv = params[DIST_PARAM].value;
	dsp_properties->dist_with_cv += 0.1*inputs[DIST_INPUT].value;
	dsp_properties->dist_with_cv = clamp(dsp_properties->dist_with_cv, 0.0f, 1.0f);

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

struct XFXTubeLargeKnob : SVGKnob {
    XFXTubeLargeKnob() {
        box.size = Vec(54, 54);
        minAngle = -0.3*M_PI;
        maxAngle = 0.3*M_PI;
		snap = true;
        setSVG(SVG::load(assetPlugin(plugin, "res/XFXTubeLargeKnob.svg")));
    }
};

struct XFXTubeMediumKnob : SVGKnob {
    XFXTubeMediumKnob() {
        box.size = Vec(42, 42);
        minAngle = -0.75*M_PI;
        maxAngle = 0.75*M_PI;
        setSVG(SVG::load(assetPlugin(plugin, "res/XFXTubeMediumKnob.svg")));
    }
};

struct XFXTubeSmallKnob : SVGKnob {
    XFXTubeSmallKnob() {
        box.size = Vec(36, 36);
        minAngle = -0.75*M_PI;
        maxAngle = 0.75*M_PI;
        setSVG(SVG::load(assetPlugin(plugin, "res/XFXTubeSmallKnob.svg")));
    }
};

struct XFXTubePort : SVGPort {
	XFXTubePort() {
		background->svg = SVG::load(assetPlugin(plugin, "res/XFXTubePort.svg"));
		background->wrap();
		box.size = background->box.size;
	}
};

struct XFXTubeSwitch : SVGSwitch, ToggleSwitch {
	XFXTubeSwitch() {
		addFrame(SVG::load(assetPlugin(plugin, "res/XFXTubeSwitch0.svg")));
		addFrame(SVG::load(assetPlugin(plugin, "res/XFXTubeSwitch1.svg")));
	}
};

struct t00bModuleWidget : ModuleWidget {
	t00bModuleWidget(t00bModule *module) : ModuleWidget(module) {
		module->plugin_path = plugin->path;
		box.size = Vec(10*RACK_GRID_WIDTH, RACK_GRID_HEIGHT);

		{
			SVGPanel *panel = new SVGPanel();
			panel->box.size = box.size;
			panel->setBackground(SVG::load(assetPlugin(plugin, "res/XFXTubePanel.svg")));
			addChild(panel);
		}

		addChild(Widget::create<ScrewSilver>(Vec(RACK_GRID_WIDTH, 0)));
		addChild(Widget::create<ScrewSilver>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, 0)));
		addChild(Widget::create<ScrewSilver>(Vec(RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));
		addChild(Widget::create<ScrewSilver>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));

		addParam(ParamWidget::create<XFXTubeSwitch>(Vec(box.size.x/2 - 13.34/2, 48), module, t00bModule::ENABLE_PARAM, 0.0, 1.0, 1.0));

		addParam(ParamWidget::create<XFXTubeSmallKnob>(Vec(30.5 - 30.1/2, 96.0 - 30.1/2), module, t00bModule::BASS_PARAM, 0.0, 1.0, 0.5));
		addParam(ParamWidget::create<XFXTubeSmallKnob>(Vec(box.size.x/2 - 30.1/2, 96.0 - 30.1/2), module, t00bModule::MID_PARAM, 0.0, 1.0, 0.5));
		addParam(ParamWidget::create<XFXTubeSmallKnob>(Vec(box.size.x - 32 - 30.1/2, 96.0 - 30.1/2), module, t00bModule::TREB_PARAM, 0.0, 1.0, 0.5));

		addParam(ParamWidget::create<XFXTubeSwitch>(Vec(109.7 - 13.34/2, 148.8 - 26.646/2), module, t00bModule::TONE_PARAM, 0.0, 1.0, 1.0));
		addParam(ParamWidget::create<XFXTubeSwitch>(Vec(109.7 - 13.34/2, 203.3 - 26.646/2), module, t00bModule::XBASS_PARAM, 0.0, 1.0, 0.0));	
			
		addParam(ParamWidget::create<XFXTubeMediumKnob>(Vec(58 - 33.44/2, 148.8 - 33.44/2), module, t00bModule::DIST_PARAM, 0.0, 1.0, 0.5));
		addParam(ParamWidget::create<XFXTubeMediumKnob>(Vec(58 - 33.44/2, 203.3 - 33.44/2), module, t00bModule::MIX_PARAM, 0.0, 1.0, 1.0));
		addParam(ParamWidget::create<XFXTubeMediumKnob>(Vec(58 - 33.44/2, 257.0 - 33.44/2), module, t00bModule::LEVEL_PARAM, 0.0, 1.0, 0.75));

		addParam(ParamWidget::create<XFXTubeLargeKnob>(Vec(105 - 33.44/2, 312 - 33.44/2), module, t00bModule::MODEL_PARAM, 0.0, 3.0, 0.0));

		addInput(Port::create<XFXTubePort>(Vec(22.3 - 11.635, 149.5 - 10.08), Port::INPUT, module, t00bModule::DIST_INPUT));
		addInput(Port::create<XFXTubePort>(Vec(22.3 - 11.635, 203.3 - 10.08), Port::INPUT, module, t00bModule::MIX_INPUT));
		addInput(Port::create<XFXTubePort>(Vec(22.3 - 11.635, 257.0 - 10.08), Port::INPUT, module, t00bModule::LEVEL_INPUT));

		addInput(Port::create<XFXTubePort>(Vec(20.3 - 11.635, 305.4 - 10.08), Port::INPUT, module, t00bModule::IN1_INPUT));
		addInput(Port::create<XFXTubePort>(Vec(48.0 - 11.635, 305.4 - 10.08), Port::INPUT, module, t00bModule::IN2_INPUT));

		addOutput(Port::create<XFXTubePort>(Vec(20.3 - 11.635, 332.7 - 10.08), Port::OUTPUT, module, t00bModule::OUT1_OUTPUT));
		addOutput(Port::create<XFXTubePort>(Vec(48.0 - 11.635, 332.7 - 10.08), Port::OUTPUT, module, t00bModule::OUT2_OUTPUT));
	}
};

Model *modelt00bModule = Model::create<t00bModule, t00bModuleWidget>("Blamsoft", "Blamsoft-XFXTube", "XFX Tube", EFFECT_TAG, DISTORTION_TAG);
