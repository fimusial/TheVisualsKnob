#pragma once

#include "vstgui/vstgui.h"

#include "../controller.h"

using namespace VSTGUI;

namespace TVK
{
    class SpectrogramVisualizer : public CView
    {
    public:
        SpectrogramVisualizer(TheVisualsKnobController& controller);
        ~SpectrogramVisualizer();

        void draw(CDrawContext* context) override;
        CBaseObject* newCopy() const override { return new SpectrogramVisualizer(*this); }

    protected: // TODO: base class
        TheVisualsKnobController& controller;
        SharedPointer<CVSTGUITimer> timer;

        std::vector<double> buffer;
        std::vector<double> aligned;

        void startPolling(int pollDelayMs);

    private:
        static const int PollDelayMs = 8;
    };
}
