#pragma once

#include "visualizerbase.h"

using namespace VSTGUI;

namespace TVK
{
    class ScopeVisualizer : public VisualizerBase
    {
    public:
        ScopeVisualizer(TheVisualsKnobController& controller);
        ~ScopeVisualizer();

        void draw(CDrawContext* context) override;
        CBaseObject* newCopy() const override { return new ScopeVisualizer(*this); }

    private:
        static const int PollDelayMs = 8;
        static const int DrawStep = 4;
        static const int BufferSize = 2048;

        const CColor backgroundColor = CColor(17, 17, 17);
        const CColor ScopeColor = CColor(17, 255, 17);
        static const int ScopeThickness = 2.0;

        std::vector<double> aligned;

        void copyAlignedBuffer();
        void drawScope(CDrawContext* context);
    };
}
