#include "spectrogramvisualizer.h"

namespace TVK
{
    SpectrogramVisualizer::SpectrogramVisualizer(TheVisualsKnobController& controller)
        : CView(CRect()),
        controller(controller)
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

    void SpectrogramVisualizer::startPolling(int delayMs)
    {
        auto poll = [this](auto*)
            {
                IAudioDataProvider* provider = controller.getAudioDataProvider();
                while (provider && provider->tryGetBuffer(0, buffer))
                {
                    invalid();
                }
            };

        timer = makeOwned<CVSTGUITimer>(poll, delayMs, true);
    }
}
