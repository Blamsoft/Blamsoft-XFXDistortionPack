#include "../XFXDistortionPack.hpp"
#include "types.h"
#include "properties.h"
#include "outputs.h"
#include "dsp.h"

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
	outputs_t *dsp_outputs;
	dsp_t *dsp_state;

	DC9Module() : Module(NUM_PARAMS, NUM_INPUTS, NUM_OUTPUTS, NUM_LIGHTS) {
		dsp_properties = new data_t();
		dsp_outputs = new outputs_t();
		dsp_state = new dsp_t(dsp_properties, dsp_outputs);
	}

	~DC9Module() {
		delete dsp_properties;
		delete dsp_outputs;
		delete dsp_state;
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

	if (params[ENABLE_PARAM].value > 0) {
		dsp_properties->onoffbypass = 1;
	}
	else {
		dsp_properties->onoffbypass = 2;
	}

	dsp_properties->tone_with_cv = params[TONE_PARAM].value;
	dsp_properties->tone_with_cv += 0.1*inputs[TONE_INPUT].value;
	dsp_properties->tone_with_cv = clampf(dsp_properties->tone_with_cv, 0.0, 1.0);

	dsp_properties->drive_with_cv = params[DRIVE_PARAM].value;
	dsp_properties->drive_with_cv += 0.1*inputs[DRIVE_INPUT].value;
	dsp_properties->drive_with_cv = clampf(dsp_properties->drive_with_cv, 0.0, 1.0);

	dsp_properties->level_with_cv = params[LEVEL_PARAM].value;
	dsp_properties->level_with_cv += 0.1*inputs[LEVEL_INPUT].value;
	dsp_properties->level_with_cv = clampf(dsp_properties->level_with_cv, 0.0, 1.0);

	dsp_properties->mix_with_cv = params[MIX_PARAM].value;
	dsp_properties->mix_with_cv += 0.1*inputs[MIX_INPUT].value;
	dsp_properties->mix_with_cv = clampf(dsp_properties->mix_with_cv, 0.0, 1.0);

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

	outputs[OUT1_OUTPUT].value = output_1;
	outputs[OUT2_OUTPUT].value = output_2;
}


DC9ModuleWidget::DC9ModuleWidget() {
	DC9Module *module = new DC9Module();
	setModule(module);
	box.size = Vec(6*RACK_GRID_WIDTH, RACK_GRID_HEIGHT);

	{
		SVGPanel *panel = new SVGPanel();
		panel->box.size = box.size;
		panel->setBackground(SVG::load(assetPlugin(plugin, "res/XFXOverdrive.svg")));
		addChild(panel);
	}

	addChild(createScrew<ScrewSilver>(Vec(0, 0)));
	addChild(createScrew<ScrewSilver>(Vec(box.size.x - 1 * RACK_GRID_WIDTH, 0)));
	addChild(createScrew<ScrewSilver>(Vec(0, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));
	addChild(createScrew<ScrewSilver>(Vec(box.size.x - 1 * RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));

	addParam(createParam<CKSS>(Vec(1000+box.size.x/2-8, 38), module, DC9Module::ENABLE_PARAM, 0.0, 1.0, 1.0));

	addParam(createParam<Davies1900hBlackKnob>(Vec(1000+1.5*box.size.x/2.0 - 36/2, 80), module, DC9Module::TONE_PARAM, 0.0, 1.0, 0.5));
	addParam(createParam<Davies1900hBlackKnob>(Vec(1000+1.5*box.size.x/2.0 - 36/2, 133), module, DC9Module::DRIVE_PARAM, 0.0, 1.0, 0.5));
	addParam(createParam<Davies1900hBlackKnob>(Vec(1000+1.5*box.size.x/2.0 - 36/2, 186), module, DC9Module::MIX_PARAM, 0.0, 1.0, 1.0));
	addParam(createParam<Davies1900hBlackKnob>(Vec(1000+1.5*box.size.x/2.0 - 36/2, 248), module, DC9Module::LEVEL_PARAM, 0.0, 1.0, 0.75));

	addInput(createInput<PJ301MPort>(Vec(1000+box.size.x/9.0 - 23/2.0, 86), module, DC9Module::TONE_INPUT));
	addInput(createInput<PJ301MPort>(Vec(1000+box.size.x/9.0 - 23/2.0, 139), module, DC9Module::DRIVE_INPUT));
	addInput(createInput<PJ301MPort>(Vec(1000+box.size.x/9.0 - 23/2.0, 192), module, DC9Module::MIX_INPUT));
	addInput(createInput<PJ301MPort>(Vec(1000+box.size.x/9.0 - 23/2.0, 254), module, DC9Module::LEVEL_INPUT));

	addInput(createInput<PJ301MPort>(Vec(1000+10, 295), module, DC9Module::IN1_INPUT));
	addInput(createInput<PJ301MPort>(Vec(1000+35, 295), module, DC9Module::IN2_INPUT));

	addOutput(createOutput<PJ301MPort>(Vec(1000+10, 325), module, DC9Module::OUT1_OUTPUT));
	addOutput(createOutput<PJ301MPort>(Vec(1000+35, 325), module, DC9Module::OUT2_OUTPUT));
}
