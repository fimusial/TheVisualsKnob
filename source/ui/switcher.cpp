#include "switcher.h"

namespace TVK
{
    Switcher::Switcher(int stepCount, ParameterId parameterId)
        : CControl(CRect(), nullptr, parameterId),
        stepCount(stepCount)
    {
    }

    Switcher::~Switcher()
    {
    }

    void Switcher::draw(CDrawContext*)
    {
        setDirty(false);
    }

    void Switcher::onMouseDownEvent(MouseDownEvent& event)
    {
        if (!event.buttonState.isLeft())
        {
            return;
        }

        float oldValue = getValueNormalized();
        float scale = stepCount - 1;
        int incremented = ((int)std::floor(oldValue * scale) + 1) % stepCount;
        float newValue = (float)incremented / scale;

        beginEdit();
        setValueNormalized(newValue);
        valueChanged();
        endEdit();
    }
}