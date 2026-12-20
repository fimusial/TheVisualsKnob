#pragma once

#include "visualizerbase.h"

#include <complex>

using namespace VSTGUI;

namespace TVK
{
    class SpectrogramVisualizer : public VisualizerBase
    {
    public:
        SpectrogramVisualizer(TheVisualsKnobController& controller);
        ~SpectrogramVisualizer();

        void draw(CDrawContext* context) override;
        CBaseObject* newCopy() const override { return new SpectrogramVisualizer(*this); }

    private:
        static const int PollDelayMs = 8;
        static const int DrawStep = 4;
        static const int BufferSize = 1024;

        const CColor backgroundColor = CColor(17, 17, 17);

        std::vector<std::complex<double>> complex;
        std::vector<double> hann;
        std::vector<double> spectrogram;

        void computeHann();
        void copyComplexBuffer();
        void drawSpectrogram(CDrawContext* context);
        double normalize(double x, double min = -90.0, double max = 0.0);
    };
}
