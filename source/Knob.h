#pragma once

#include "IPlug_include_in_plug_hdr.h"

#ifndef NO_IGRAPHICS
#include "IControls.h"

class Knob : public iplug::igraphics::IBKnobControl
{
public:
	Knob(float x, float y, int paramIdx, const iplug::igraphics::IBitmap& bitmap) :
		IBKnobControl(x, y, bitmap, paramIdx)
	{
		// a grayed out knob can be moved
		SetMouseEventsWhenDisabled(true);
		SetMouseOverWhenDisabled(true);
	}
	void Draw(iplug::igraphics::IGraphics& g) override;
	void OnRescale() override {}
};

class SwitchPopUp : public iplug::igraphics::IBitmapControl
{
public:
	SwitchPopUp(float x, float y, int paramIdx, const iplug::igraphics::IBitmap& bitmap) :
		IBitmapControl(x, y, bitmap, paramIdx)
	{
		mDblAsSingleClick = true;
		DisablePrompt(false); // no menu otherwise
	}
	void OnMouseDown(float x, float y, const iplug::igraphics::IMouseMod& mod) override { PromptUserInput(); }
	void OnRescale() override {}
};
#endif
