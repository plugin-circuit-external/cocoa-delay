#ifndef __COCOADELAY__
#define __COCOADELAY__

#include <cmath>
#include "IPlug_include_in_plug_hdr.h"
#include "Filter.h"
#include "Knob.h"
#include "PresetMenu.h"
#include "StatefulDrive.h"
#include "Util.h"
#include <vector>

using namespace iplug;
#ifndef NO_IGRAPHICS
using namespace igraphics;
#endif

const int numPrograms = 128;
const int tapeLength = 10;

enum class Parameters
{
	delayTime,
	lfoAmount,
	lfoFrequency,
	driftAmount,
	driftSpeed,
	tempoSyncTime,
	feedback,
	stereoOffset,
	panMode,
	pan,
	duckAmount,
	duckAttackSpeed,
	duckReleaseSpeed,
	filterMode,
	lowPassCutoff,
	highPassCutoff,
	driveGain,
	driveMix,
	driveCutoff,
	driveIterations,
	dryVolume,
	wetVolume,
	numParameters
};

enum class TempoSyncTimes
{
	tempoSyncOff,
	whole,
	dottedHalf,
	half,
	tripletHalf,
	dottedQuarter,
	quarter,
	tripletQuarter,
	dottedEighth,
	eighth,
	tripletEighth,
	dottedSixteenth,
	sixteenth,
	tripletSixteenth,
	dottedThirtysecond,
	thirtysecond,
	tripletThirtysecond,
	dottedSixtyforth,
	sixtyforth,
	tripletSixtyforth,
	numTempoSyncTimes
};

enum class PanModes
{
	stationary,
	pingPong,
	circular,
	numPanModes
};

class CocoaDelay : public Plugin
{
public:
	CocoaDelay(const InstanceInfo& info);
	~CocoaDelay();

	IParam* GetParam(Parameters p) { return Plugin::GetParam((int)p); }
	void OnReset() override;
	void ProcessBlock(sample** inputs, sample** outputs, int nFrames) override;
#ifndef NO_IGRAPHICS
	void OnParamChangeUI(int paramIdx, EParamSource source) override;
#endif

private:
	void InitParameters();
#ifndef NO_IGRAPHICS
	void InitGraphics(IGraphics* pGraphics);
#endif
	void InitPresets();
	double GetDelayTime();
	void GetReadPositions(double & l, double & r);
	void InitBuffer();
	void UpdateReadPositions();
	void UpdateWritePosition();
	void UpdateParameters();
	void UpdateDucking(double input);
	void UpdateLfo();
	void UpdateDrift();
	double GetSample(std::vector<double> &buffer, double position);
	void WriteToBuffer(sample** inputs, int s, double outL, double outR);

	double dt = 0.0;

	// delay
	std::vector<double> bufferL;
	std::vector<double> bufferR;
	int writePosition;
	double readPositionL;
	double readPositionR;
	bool warmedUp = false;

	// fading parameters
	PanModes currentPanMode = PanModes::stationary;
	double parameterChangeVolume = 1.0;
	double stationaryPanAmount = 0.0;
	double circularPanAmount = 0.0;

	// filters
	MultiFilter lp;
	MultiFilter hp;

	// drive
	StatefulDrive statefulDrive;
	DualFilter<TwoPoleFilter> driveFilter;

	// modulation
	double duckFollower = 0.0;
	double lfoPhase = 0.0;
	double driftVelocity = 0.0;
	double driftPhase = 0.0;
};

#endif
