#pragma once

#include "vstgui/vstgui.h"

#include "../cids.h"

using namespace VSTGUI;

namespace TVK
{
    class Switcher : public CControl
    {
    public:
        Switcher(int stepCount, ParameterId parameterId);
        ~Switcher();

        void draw(CDrawContext* context) override;
        void onMouseDownEvent(MouseDownEvent& event) override;

        CBaseObject* newCopy() const override { return new Switcher(*this); }

    private:
        int stepCount;
    };
}
