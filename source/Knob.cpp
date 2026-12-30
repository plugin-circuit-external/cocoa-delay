#include "Knob.h"

#ifndef NO_IGRAPHICS
void Knob::Draw(iplug::igraphics::IGraphics& g)
{
	int i = GetValue() * mBitmap.N();
	i = iplug::Clip(i, 1, mBitmap.N());
	g.DrawBitmap(mBitmap, mRECT, i, &mBlend);
}
#endif
