// iPlug2's names for what source/resource.h says about the plugin
#pragma once

#include "../source/resource.h"

#undef BUNDLE_MFR
#undef BUNDLE_NAME
#define BUNDLE_DOMAIN "com"
#define BUNDLE_MFR "AndrewMinnich"
#define BUNDLE_NAME "CocoaDelay"

#define PLUG_VERSION_HEX PLUG_VER
#define PLUG_VERSION_STR VST3_VER_STR
#define PLUG_URL_STR "https://github.com/tesselode/cocoa-delay"
#define PLUG_TYPE 0
#define PLUG_HAS_UI 1
#define PLUG_WIDTH (GUI_WIDTH)
#define PLUG_HEIGHT (GUI_HEIGHT)
