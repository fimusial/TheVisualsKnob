#pragma once

#include "vstgui/vstgui.h"

#include "../controller.h"

using namespace VSTGUI;

namespace TVK
{
    class WaveformVisualizer : public CView
    {
    public:
        WaveformVisualizer(TheVisualsKnobController& controller);
        ~WaveformVisualizer();

        void draw(CDrawContext* context) override;
        CBaseObject* newCopy() const override { return new WaveformVisualizer(*this); }

    protected: // TODO: base class
        TheVisualsKnobController& controller;
        SharedPointer<CVSTGUITimer> timer;

        std::vector<double> buffer;
        std::vector<double> aligned;

        void startPolling(int pollDelayMs);

    private:
        static const int PollDelayMs = 8;
        static const int SampleStep = 4;

        CColor backgroundColor = CColor(17, 17, 17);
        CColor waveformColor = CColor(17, 255, 17);
        int waveformThickness = 2.0;

        void alignWaveform();
        void drawWaveform(CDrawContext* context);
    };
}
