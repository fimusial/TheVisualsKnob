#pragma once

#include "vstgui/plugin-bindings/vst3editor.h"
#include "vstgui/uidescription/iuidescription.h"

#include "controller.h"

namespace TVK
{
    TheVisualsKnobController* getController(const VSTGUI::IUIDescription* description)
    {
        if (!description)
        {
            return nullptr;
        }

        VSTGUI::VST3Editor* editor = (VSTGUI::VST3Editor*)description->getController();
        if (!editor)
        {
            return nullptr;
        }

        return (TheVisualsKnobController*)editor->getController();
    }
}
