#pragma once

#include "visualizerbase.h"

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
    };
}
