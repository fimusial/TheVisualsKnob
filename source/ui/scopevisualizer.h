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
        static const int SampleStep = 4;

        CColor backgroundColor = CColor(17, 17, 17);
        CColor ScopeColor = CColor(17, 255, 17);
        int ScopeThickness = 2.0;

        std::vector<double> aligned;

        void alignScope();
        void drawScope(CDrawContext* context);
    };
}
