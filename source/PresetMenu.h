#pragma once

#include "IPlug_include_in_plug_hdr.h"

#ifndef NO_IGRAPHICS
#include "IControls.h"
#include <cstring>

// The plugin's own presets, for hosts that don't show them.
class PresetMenu : public iplug::igraphics::IControl
{
private:
	iplug::igraphics::IPopupMenu menu;

public:
	PresetMenu(const iplug::igraphics::IRECT& pR) : IControl(pR) { mDblAsSingleClick = true; }

	void Draw(iplug::igraphics::IGraphics& g) override
	{
		using namespace iplug::igraphics;
		const IColor color(255, 225, 229, 241);
		g.DrawText(IText(13, color, nullptr, EAlign::Near), "Presets", mRECT.GetReducedFromLeft(20), &mBlend);
		const float x = mRECT.R - 20, y = mRECT.MH();
		g.FillTriangle(color, x - 4, y - 2, x + 4, y - 2, x, y + 3, &mBlend);
	}

	void OnMouseDown(float x, float y, const iplug::igraphics::IMouseMod& mod) override
	{
		auto pPlugin = static_cast<iplug::Plugin*>(GetDelegate());
		menu.Clear();
		// those named "-" are empty
		for (int i = 0; i < pPlugin->NPresets() && strcmp(pPlugin->GetPresetName(i), "-") != 0; i++)
			menu.AddItem(pPlugin->GetPresetName(i));
		GetUI()->CreatePopupMenu(*this, menu, mRECT);
	}

	void OnPopupMenuSelection(iplug::igraphics::IPopupMenu* pSelectedMenu, int valIdx) override
	{
		if (!pSelectedMenu || pSelectedMenu->GetChosenItemIdx() < 0) return;
		auto pPlugin = static_cast<iplug::Plugin*>(GetDelegate());
		pPlugin->RestorePreset(pSelectedMenu->GetChosenItemIdx());
		for (int i = 0; i < pPlugin->NParams(); i++)
		{
			pPlugin->BeginInformHostOfParamChangeFromUI(i);
			pPlugin->SendParameterValueFromUI(i, pPlugin->GetParam(i)->GetNormalized());
			pPlugin->EndInformHostOfParamChangeFromUI(i);
		}
	}
};
#endif
