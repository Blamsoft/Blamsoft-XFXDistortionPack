//------------------------------------------------------------------------
//  XFX Distortion Pack
//  Copyright (C) 2019  Blamsoft, Inc.
//------------------------------------------------------------------------
#include "XFXDistortionPack.hpp"

// The plugin-wide instance of the Plugin class
Plugin *plugin;

void init(rack::Plugin *p) {
	plugin = p;
	// The "slug" is the unique identifier for your plugin and must never change after release, so choose wisely.
	// It must only contain letters, numbers, and characters "-" and "_". No spaces.
	// To guarantee uniqueness, it is a good idea to prefix the slug by your name, alias, or company name if available, e.g. "MyCompany-MyPlugin".
	// The ZIP package must only contain one folder, with the name equal to the plugin's slug.
	p->slug = "Blamsoft-XFXDistortionPack";
#ifdef VERSION
	p->version = TOSTRING(VERSION);
#endif
	p->website = "http://www.blamsoft.com/vcv-rack/xfx-distortion-pack/";
	p->manual = "http://blamsoft.com/wp-content/uploads/2018/01/XFXDistortionPackUserManual.pdf";

	// Add all Models defined throughout the plugin
	p->addModel(modelDC1Module);
	p->addModel(modelDC9Module);
	p->addModel(modelt00bModule);

	// Any other plugin initialization may go here.
	// As an alternative, consider lazy-loading assets and lookup tables when your module is created to reduce startup times of Rack.
}
