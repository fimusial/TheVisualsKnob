#include "spectrogramvisualizer.h"

namespace TVK
{
    SpectrogramVisualizer::SpectrogramVisualizer(TheVisualsKnobController& controller)
        : VisualizerBase(controller)
    {
        startPolling(PollDelayMs);
    }

    SpectrogramVisualizer::~SpectrogramVisualizer()
    {
    }

    void SpectrogramVisualizer::draw(CDrawContext* context)
    {
        CRect viewSize = getViewSize();
        context->setFillColor(CColor(255, 0, 255));
        context->drawRect(viewSize, kDrawFilled);

        setDirty(false);
    }
}
