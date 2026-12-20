#pragma once

#include "vstgui/vstgui.h"

#include "../controller.h"

using namespace VSTGUI;

namespace TVK
{
    class VisualizerBase : public CView
    {
    protected:
        VisualizerBase(TheVisualsKnobController& controller)
            : CView(CRect()),
            controller(controller)
        {
        }

        std::vector<double> buffer;

        void startPolling(int delayMs, int bufferSize)
        {
            IAudioDataProvider* provider = controller.getAudioDataProvider();
            if (!provider)
            {
                return;
            }

            provider->setBufferSize(bufferSize);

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

    private:
        TheVisualsKnobController& controller;
        SharedPointer<CVSTGUITimer> timer;
    };
}
