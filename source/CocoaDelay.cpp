#include "CocoaDelay.h"
#include "IPlug_include_in_plug_src.h"
#ifndef NO_IGRAPHICS
#include "IControls.h"
#endif

// 40 dBFS. A sample that is no number would stay in the delay for good
static double limit(double x)
{
	auto constexpr max = 99.99999;
	return x != x ? 0.0 : x > max ? max : x < -max ? -max : x;
}

void CocoaDelay::InitParameters()
{
	GetParam(Parameters::delayTime)->InitDouble("Delay time", .2, 0.001, 2.0, .01, "", 0, "", IParam::ShapePowCurve(2.0));
	GetParam(Parameters::lfoAmount)->InitDouble("LFO amount", 0.0, 0.0, .5, .01, "", 0, "", IParam::ShapePowCurve(2.0));
	GetParam(Parameters::lfoFrequency)->InitDouble("LFO frequency", 2.0, .1, 10.0, .01, "hz");
	GetParam(Parameters::driftAmount)->InitDouble("Drift amount", .001, 0.0, .05, .01, "", 0, "", IParam::ShapePowCurve(2.0));
	GetParam(Parameters::driftSpeed)->InitDouble("Drift speed", 1.0, .1, 10.0, .01, "", 0, "", IParam::ShapePowCurve(2.0));
	GetParam(Parameters::tempoSyncTime)->InitEnum("Tempo sync delay time", (int)TempoSyncTimes::tempoSyncOff, (int)TempoSyncTimes::numTempoSyncTimes);
	GetParam(Parameters::feedback)->InitDouble("Feedback amount", 0.5, -1.0, 1.0, .01);
	GetParam(Parameters::stereoOffset)->InitDouble("Stereo offset", 0.0, -.5, .5, .01);
	GetParam(Parameters::panMode)->InitEnum("Pan mode", (int)PanModes::stationary, (int)PanModes::numPanModes);
	GetParam(Parameters::pan)->InitDouble("Panning", 0.0, -pi * .5, pi * .5, .01);
	GetParam(Parameters::duckAmount)->InitDouble("Ducking amount", 0.0, 0.0, 10.0, .01, "", 0, "", IParam::ShapePowCurve(1.0));
	GetParam(Parameters::duckAttackSpeed)->InitDouble("Ducking attack", 10.0, .1, 100.0, .01, "", 0, "", IParam::ShapePowCurve(2.0));
	GetParam(Parameters::duckReleaseSpeed)->InitDouble("Ducking release", 10.0, .1, 100.0, .01, "", 0, "", IParam::ShapePowCurve(2.0));
	GetParam(Parameters::filterMode)->InitEnum("Filter mode", (int)FilterModes::onePole, (int)FilterModes::numFilterModes);
	GetParam(Parameters::lowPassCutoff)->InitDouble("Low pass cutoff", .75, .01, 1.0, .01);
	GetParam(Parameters::highPassCutoff)->InitDouble("High pass cutoff", 0.001, 0.001, .99, .01, "", 0, "", IParam::ShapePowCurve(2.0));
	GetParam(Parameters::driveGain)->InitDouble("Drive amount", 0.1, 0.0, 10.0, .01, "", 0, "", IParam::ShapePowCurve(2.0));
	GetParam(Parameters::driveMix)->InitDouble("Drive mix", 1.0, 0.0, 1.0, .01);
	GetParam(Parameters::driveCutoff)->InitDouble("Drive filter cutoff", 1.0, .01, 1.0, .01);
	GetParam(Parameters::driveIterations)->InitInt("Drive iterations", 1, 1, 16);
	GetParam(Parameters::dryVolume)->InitDouble("Dry volume", 1.0, 0.0, 2.0, .01);
	GetParam(Parameters::wetVolume)->InitDouble("Wet volume", .5, 0.0, 2.0, .01);

	// tempo sync time display text
	GetParam(Parameters::tempoSyncTime)->SetDisplayText((int)TempoSyncTimes::tempoSyncOff, "Off");
	GetParam(Parameters::tempoSyncTime)->SetDisplayText((int)TempoSyncTimes::dottedEighth, "1/8D");
	GetParam(Parameters::tempoSyncTime)->SetDisplayText((int)TempoSyncTimes::dottedHalf, "1/2D");
	GetParam(Parameters::tempoSyncTime)->SetDisplayText((int)TempoSyncTimes::dottedQuarter, "1/4D");
	GetParam(Parameters::tempoSyncTime)->SetDisplayText((int)TempoSyncTimes::dottedSixteenth, "1/16D");
	GetParam(Parameters::tempoSyncTime)->SetDisplayText((int)TempoSyncTimes::dottedSixtyforth, "1/64D");
	GetParam(Parameters::tempoSyncTime)->SetDisplayText((int)TempoSyncTimes::dottedThirtysecond, "1/32D");
	GetParam(Parameters::tempoSyncTime)->SetDisplayText((int)TempoSyncTimes::eighth, "1/8");
	GetParam(Parameters::tempoSyncTime)->SetDisplayText((int)TempoSyncTimes::half, "1/2");
	GetParam(Parameters::tempoSyncTime)->SetDisplayText((int)TempoSyncTimes::quarter, "1/4");
	GetParam(Parameters::tempoSyncTime)->SetDisplayText((int)TempoSyncTimes::sixteenth, "1/16");
	GetParam(Parameters::tempoSyncTime)->SetDisplayText((int)TempoSyncTimes::sixtyforth, "1/64");
	GetParam(Parameters::tempoSyncTime)->SetDisplayText((int)TempoSyncTimes::thirtysecond, "1/32");
	GetParam(Parameters::tempoSyncTime)->SetDisplayText((int)TempoSyncTimes::tripletEighth, "1/8T");
	GetParam(Parameters::tempoSyncTime)->SetDisplayText((int)TempoSyncTimes::tripletHalf, "1/2T");
	GetParam(Parameters::tempoSyncTime)->SetDisplayText((int)TempoSyncTimes::tripletQuarter, "1/4T");
	GetParam(Parameters::tempoSyncTime)->SetDisplayText((int)TempoSyncTimes::tripletSixteenth, "1/16T");
	GetParam(Parameters::tempoSyncTime)->SetDisplayText((int)TempoSyncTimes::tripletSixtyforth, "1/64T");
	GetParam(Parameters::tempoSyncTime)->SetDisplayText((int)TempoSyncTimes::tripletThirtysecond, "1/32T");
	GetParam(Parameters::tempoSyncTime)->SetDisplayText((int)TempoSyncTimes::whole, "1");

	// pan mode display text
	GetParam(Parameters::panMode)->SetDisplayText((int)PanModes::stationary, "Static");
	GetParam(Parameters::panMode)->SetDisplayText((int)PanModes::circular, "Circular");
	GetParam(Parameters::panMode)->SetDisplayText((int)PanModes::pingPong, "Ping pong");

	// filter mode display text
	GetParam(Parameters::filterMode)->SetDisplayText((int)FilterModes::onePole, "1 pole");
	GetParam(Parameters::filterMode)->SetDisplayText((int)FilterModes::twoPole, "2 pole");
	GetParam(Parameters::filterMode)->SetDisplayText((int)FilterModes::fourPole, "4 pole");
	GetParam(Parameters::filterMode)->SetDisplayText((int)FilterModes::stateVariable, "State variable");
}

#ifndef NO_IGRAPHICS
void CocoaDelay::InitGraphics(IGraphics* pGraphics)
{
	pGraphics->LoadFont("Roboto-Regular", "Roboto-Regular.ttf");
	pGraphics->AttachBackground(BG_FN);

	// scale 1: twice as large, the knobs' pictures don't fit into a texture everywhere
	auto knobLeft = pGraphics->LoadBitmap(KNOBLEFT_FN, 53, false, 1);
	auto knobMiddle = pGraphics->LoadBitmap(KNOBMIDDLE_FN, 53, false, 1);
	auto knobRight = pGraphics->LoadBitmap(KNOBRIGHT_FN, 53, false, 1);
	auto tempoSyncTimesMenu = pGraphics->LoadBitmap(TEMPOSYNCTIMESMENU_FN, (int)TempoSyncTimes::numTempoSyncTimes, false, 1);
	auto panModesMenu = pGraphics->LoadBitmap(PANMODESMENU_FN, (int)PanModes::numPanModes, false, 1);
	auto filterModesMenu = pGraphics->LoadBitmap(FILTERMODESMENU_FN, (int)FilterModes::numFilterModes, false, 1);

	pGraphics->AttachControl(new Knob(34.5 * 4, 18 * 4, (int)Parameters::delayTime, knobLeft));
	pGraphics->AttachControl(new SwitchPopUp(58 * 4, 26 * 4, (int)Parameters::tempoSyncTime, tempoSyncTimesMenu));
	pGraphics->AttachControl(new Knob(82.5 * 4, 18 * 4, (int)Parameters::lfoAmount, knobLeft));
	pGraphics->AttachControl(new Knob(102.5 * 4, 18 * 4, (int)Parameters::lfoFrequency, knobLeft));
	pGraphics->AttachControl(new Knob(130.5 * 4, 18 * 4, (int)Parameters::driftAmount, knobLeft));
	pGraphics->AttachControl(new Knob(150.5 * 4, 18 * 4, (int)Parameters::driftSpeed, knobLeft));

	pGraphics->AttachControl(new Knob(28 * 4, 62 * 4, (int)Parameters::feedback, knobMiddle));
	pGraphics->AttachControl(new Knob(48 * 4, 62 * 4, (int)Parameters::stereoOffset, knobMiddle));
	pGraphics->AttachControl(new Knob(68 * 4, 62 * 4, (int)Parameters::pan, knobMiddle));
	pGraphics->AttachControl(new SwitchPopUp(92 * 4, 70 * 4, (int)Parameters::panMode, panModesMenu));
	pGraphics->AttachControl(new Knob(116 * 4, 62 * 4, (int)Parameters::duckAmount, knobLeft));
	pGraphics->AttachControl(new Knob(136 * 4, 62 * 4, (int)Parameters::duckAttackSpeed, knobLeft));
	pGraphics->AttachControl(new Knob(156 * 4, 62 * 4, (int)Parameters::duckReleaseSpeed, knobLeft));

	pGraphics->AttachControl(new SwitchPopUp(33 * 4, 108 * 4, (int)Parameters::filterMode, filterModesMenu));
	pGraphics->AttachControl(new Knob(48 * 4, 100 * 4, (int)Parameters::lowPassCutoff, knobRight));
	pGraphics->AttachControl(new Knob(68 * 4, 100 * 4, (int)Parameters::highPassCutoff, knobLeft));
	pGraphics->AttachControl(new Knob(96 * 4, 100 * 4, (int)Parameters::driveGain, knobLeft));
	pGraphics->AttachControl(new Knob(116 * 4, 100 * 4, (int)Parameters::driveMix, knobLeft));
	pGraphics->AttachControl(new Knob(136 * 4, 100 * 4, (int)Parameters::driveCutoff, knobRight));
	pGraphics->AttachControl(new Knob(156 * 4, 100 * 4, (int)Parameters::driveIterations, knobLeft));

	pGraphics->AttachControl(new Knob(0 * 4, 76 * 4, (int)Parameters::dryVolume, knobLeft));
	pGraphics->AttachControl(new Knob(0 * 4, 100 * 4, (int)Parameters::wetVolume, knobLeft));

	pGraphics->AttachControl(new PresetMenu(IRECT(0, 0, 96, 25)));
}
#endif

CocoaDelay::CocoaDelay(const InstanceInfo& info)
	: Plugin(info, MakeConfig((int)Parameters::numParameters, numPrograms))
{
	InitParameters();
	InitPresets();

#ifndef NO_IGRAPHICS
	mMakeGraphicsFunc = [this]() { return MakeGraphics(*this, PLUG_WIDTH, PLUG_HEIGHT, PLUG_FPS); };
	mLayoutFunc = [this](IGraphics* pGraphics) { InitGraphics(pGraphics); };
#endif
}

CocoaDelay::~CocoaDelay() {}

double CocoaDelay::GetDelayTime()
{
	double delayTime = 0.0;
	auto beatLength = 60 / (GetTempo() > 0.0 ? GetTempo() : DEFAULT_TEMPO);
	switch ((TempoSyncTimes)(int)GetParam(Parameters::tempoSyncTime)->Value())
	{
	case TempoSyncTimes::tempoSyncOff:
		delayTime = GetParam(Parameters::delayTime)->Value();
		break;
	case TempoSyncTimes::whole:               delayTime = beatLength * 4;    break;
	case TempoSyncTimes::dottedHalf:          delayTime = beatLength * 3;    break;
	case TempoSyncTimes::half:                delayTime = beatLength * 2;    break;
	case TempoSyncTimes::tripletHalf:         delayTime = beatLength * 4/3;  break;
	case TempoSyncTimes::dottedQuarter:       delayTime = beatLength * 3/2;  break;
	case TempoSyncTimes::quarter:             delayTime = beatLength * 1;    break;
	case TempoSyncTimes::tripletQuarter:      delayTime = beatLength * 2/3;  break;
	case TempoSyncTimes::dottedEighth:        delayTime = beatLength * 3/4;  break;
	case TempoSyncTimes::eighth:              delayTime = beatLength * 1/2;  break;
	case TempoSyncTimes::tripletEighth:       delayTime = beatLength * 1/3;  break;
	case TempoSyncTimes::dottedSixteenth:     delayTime = beatLength * 3/8;  break;
	case TempoSyncTimes::sixteenth:           delayTime = beatLength * 1/4;  break;
	case TempoSyncTimes::tripletSixteenth:    delayTime = beatLength * 1/6;  break;
	case TempoSyncTimes::dottedThirtysecond:  delayTime = beatLength * 3/16; break;
	case TempoSyncTimes::thirtysecond:        delayTime = beatLength * 1/8;  break;
	case TempoSyncTimes::tripletThirtysecond: delayTime = beatLength * 1/12; break;
	case TempoSyncTimes::dottedSixtyforth:    delayTime = beatLength * 3/32; break;
	case TempoSyncTimes::sixtyforth:          delayTime = beatLength * 1/16; break;
	case TempoSyncTimes::tripletSixtyforth:   delayTime = beatLength * 1/24; break;
	}

	// modulation
	auto lfoAmount = GetParam(Parameters::lfoAmount)->Value();
	if (lfoAmount != 0.0) delayTime = pow(delayTime, 1.0 + lfoAmount * sin(lfoPhase * 2 * pi));
	auto driftAmount = GetParam(Parameters::driftAmount)->Value();
	if (driftAmount != 0.0) delayTime = pow(delayTime, 1.0 + driftAmount * sin(driftPhase));

	return delayTime;
}

void CocoaDelay::GetReadPositions(double &l, double &r)
{
	auto offset = GetParam(Parameters::stereoOffset)->Value() * .5;
	auto baseTime = GetDelayTime();
	auto timeL = pow(baseTime, 1.0 + offset);
	auto timeR = pow(baseTime, 1.0 - offset);
	l = timeL * GetSampleRate();
	r = timeR * GetSampleRate();
}

void CocoaDelay::InitBuffer()
{
	bufferL.clear();
	bufferR.clear();
	for (int i = 0; i < GetSampleRate() * tapeLength; i++)
	{
		bufferL.push_back(0.0);
		bufferR.push_back(0.0);
	}
	writePosition = 0.0;
	GetReadPositions(readPositionL, readPositionR);
}

void CocoaDelay::UpdateReadPositions()
{
	double targetReadPositionL, targetReadPositionR;
	GetReadPositions(targetReadPositionL, targetReadPositionR);
	readPositionL += (targetReadPositionL - readPositionL) * 10.0 * dt;
	readPositionR += (targetReadPositionR - readPositionR) * 10.0 * dt;
}

void CocoaDelay::UpdateWritePosition()
{
	writePosition += 1;
	writePosition %= std::size(bufferL);
}

void CocoaDelay::UpdateParameters()
{
	// pan mode fadeout
	if (currentPanMode != (PanModes)(int)GetParam(Parameters::panMode)->Value())
	{
		parameterChangeVolume -= 100.0 * dt;
		if (parameterChangeVolume <= 0.0)
		{
			parameterChangeVolume = 0.0;
			currentPanMode = (PanModes)(int)GetParam(Parameters::panMode)->Value();
		}
	}
	else if (parameterChangeVolume < 1.0)
	{
		parameterChangeVolume += 100.0 * dt;
		if (parameterChangeVolume > 1.0) parameterChangeVolume = 1.0;
	}

	// pan amount smoothing
	auto panAmount = GetParam(Parameters::pan)->Value();
	auto stationaryPanAmountTarget = (currentPanMode == PanModes::stationary || currentPanMode == PanModes::pingPong) ? panAmount : 0.0;
	stationaryPanAmount += (stationaryPanAmountTarget - stationaryPanAmount) * 100.0 * dt;
	auto circularPanAmountTarget = (currentPanMode == PanModes::circular ? panAmount : 0.0);
	circularPanAmount += (circularPanAmountTarget - circularPanAmount) * 100.0 * dt;
}

void CocoaDelay::UpdateDucking(double input)
{
	auto attackSpeed = GetParam(Parameters::duckAttackSpeed)->Value();
	auto releaseSpeed = GetParam(Parameters::duckReleaseSpeed)->Value();
	auto speed = duckFollower < abs(input) ? attackSpeed : releaseSpeed;
	duckFollower += (abs(input) - duckFollower) * speed * dt;
}

void CocoaDelay::UpdateLfo()
{
	lfoPhase += GetParam(Parameters::lfoFrequency)->Value() * dt;
	while (lfoPhase > 1.0) lfoPhase -= 1.0;
}

void CocoaDelay::UpdateDrift()
{
	auto driftSpeed = GetParam(Parameters::driftSpeed)->Value();
	driftVelocity += randomBipolar() * 10000.0 * driftSpeed * dt;
	driftVelocity -= driftVelocity * 2.0 * sqrt(driftSpeed) * dt;
	driftPhase += driftVelocity * dt;
}

double CocoaDelay::GetSample(std::vector<double> &buffer, double position)
{
	position = std::max(position, -1.0e9); // very slow tempos: it has to fit into an int
	int p0 = wrap(floor(position) - 1, std::size(buffer));
	int p1 = wrap(floor(position), std::size(buffer));
	int p2 = wrap(ceil(position), std::size(buffer));
	int p3 = wrap(ceil(position) + 1, std::size(buffer));

	auto x = position - floor(position);
	auto y0 = buffer[p0];
	auto y1 = buffer[p1];
	auto y2 = buffer[p2];
	auto y3 = buffer[p3];

	return interpolate(x, y0, y1, y2, y3);
}

void CocoaDelay::WriteToBuffer(sample** inputs, int s, double outL, double outR)
{
	auto writeL = 0.0, writeR = 0.0;
	writeL += inputs[0][s];
	writeR += inputs[1][s];
	adjustPanning(writeL, writeR, stationaryPanAmount * .5, writeL, writeR);
	writeL += outL * GetParam(Parameters::feedback)->Value();
	writeR += outR * GetParam(Parameters::feedback)->Value();
	writeL = limit(writeL);
	writeR = limit(writeR);
	switch (currentPanMode)
	{
	case PanModes::pingPong:
		bufferL[writePosition] = writeR * parameterChangeVolume;
		bufferR[writePosition] = writeL * parameterChangeVolume;
		break;
	default:
		bufferL[writePosition] = writeL * parameterChangeVolume;
		bufferR[writePosition] = writeR * parameterChangeVolume;
		break;
	}
}

void CocoaDelay::ProcessBlock(sample** inputs, sample** outputs, int nFrames)
{
	lp.SetMode((FilterModes)(int)GetParam(Parameters::filterMode)->Value());
	hp.SetMode((FilterModes)(int)GetParam(Parameters::filterMode)->Value());

	for (int s = 0; s < nFrames; s++)
	{
		// workaround for daws like renoise that don't start processing until the effect receives an input.
		// if it's the first sample to be processed, the read positions will be immediately set to their targets.
		// this way, when you first start a project, each delay plugin doesn't have to "slide up" to the correct delay time.
		switch (warmedUp)
		{
		case false:
			GetReadPositions(readPositionL, readPositionR);
			warmedUp = true;
			break;
		}

		inputs[0][s] = limit(inputs[0][s]);
		inputs[1][s] = limit(inputs[1][s]);

		UpdateParameters();
		UpdateReadPositions();
		UpdateDucking(inputs[0][s] + inputs[1][s]);
		UpdateLfo();
		UpdateDrift();

		// read from buffer
		auto outL = GetSample(bufferL, writePosition - readPositionL);
		auto outR = GetSample(bufferR, writePosition - readPositionR);

		// circular panning
		adjustPanning(outL, outR, circularPanAmount, outL, outR);

		// filters
		lp.Process(dt, outL, outR, GetParam(Parameters::lowPassCutoff)->Value());
		hp.Process(dt, outL, outR, GetParam(Parameters::highPassCutoff)->Value(), true);

		// drive
		auto driveAmount = GetParam(Parameters::driveGain)->Value();
		auto driveMix = GetParam(Parameters::driveMix)->Value();
		if (driveAmount > 0)
		{
			auto iterations = (int)GetParam(Parameters::driveIterations)->Value();
			for (int i = 0; i < iterations; i++)
			{
				outL = statefulDrive.Process(outL * driveAmount, driveMix) / driveAmount;
				outR = statefulDrive.Process(outR * driveAmount, driveMix) / driveAmount;
				driveFilter.Process(dt, outL, outR, GetParam(Parameters::driveCutoff)->Value(), outL, outR);
			}
		}

		// write to buffer
		WriteToBuffer(inputs, s, outL, outR);
		UpdateWritePosition();

		// output
		auto dry = GetParam(Parameters::dryVolume)->Value();
		auto wet = GetParam(Parameters::wetVolume)->Value();
		auto duckValue = GetParam(Parameters::duckAmount)->Value() * duckFollower;
		duckValue = duckValue > 1.0 ? 1.0 : duckValue;
		wet *= 1.0 - duckValue;
		outputs[0][s] = limit(inputs[0][s] * dry + outL * wet);
		outputs[1][s] = limit(inputs[1][s] * dry + outR * wet);
	}
}

void CocoaDelay::OnReset()
{
	dt = 1.0 / GetSampleRate();
	InitBuffer();
	lp.Reset();
	hp.Reset();
	driveFilter.Reset();
	statefulDrive = StatefulDrive();
	duckFollower = 0.0;
}

#ifndef NO_IGRAPHICS
void CocoaDelay::OnParamChangeUI(int paramIdx, EParamSource source)
{
	auto pGraphics = GetUI();
	if (!pGraphics) return;

	switch ((Parameters)paramIdx)
	{
	case Parameters::tempoSyncTime:
	{
		auto tempoSyncTime = (TempoSyncTimes)(int)GetParam(Parameters::tempoSyncTime)->Value();
		pGraphics->GetControl(1)->SetDisabled(tempoSyncTime != TempoSyncTimes::tempoSyncOff);
		break;
	}
	case Parameters::lfoAmount:
		pGraphics->GetControl(4)->SetDisabled(GetParam(Parameters::lfoAmount)->Value() == 0.0);
		break;
	case Parameters::driftAmount:
		pGraphics->GetControl(6)->SetDisabled(GetParam(Parameters::driftAmount)->Value() == 0.0);
		break;
	case Parameters::duckAmount:
	{
		auto duckingEnabled = GetParam(Parameters::duckAmount)->Value() > 0.0;
		pGraphics->GetControl(12)->SetDisabled(!duckingEnabled);
		pGraphics->GetControl(13)->SetDisabled(!duckingEnabled);
		break;
	}
	case Parameters::driveGain:
	{
		auto driveEnabled = GetParam(Parameters::driveGain)->Value() > 0.0;
		pGraphics->GetControl(18)->SetDisabled(!driveEnabled);
		pGraphics->GetControl(19)->SetDisabled(!driveEnabled);
		pGraphics->GetControl(20)->SetDisabled(!driveEnabled);
		break;
	}
	}
}
#endif
