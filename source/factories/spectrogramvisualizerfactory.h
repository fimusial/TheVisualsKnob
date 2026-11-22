#pragma once

#include "vstgui/vstgui_uidescription.h"
#include "vstgui/uidescription/detail/uiviewcreatorattributes.h"

#include "../controllerlookup.h"
#include "../ui/spectrogramvisualizer.h"

using namespace VSTGUI;

namespace TVK
{
    class SpectrogramVisualizerFactory : public ViewCreatorAdapter
    {
    public:
        SpectrogramVisualizerFactory()
        {
            UIViewFactory::registerViewCreator(*this);
        }

        ~SpectrogramVisualizerFactory()
        {
            UIViewFactory::unregisterViewCreator(*this);
        }

        IdStringPtr getViewName() const override
        {
            return "SpectrogramVisualizer";
        }

        IdStringPtr getBaseViewName() const override
        {
            return UIViewCreator::kCView;
        }

        CView* create(const UIAttributes& attributes, const IUIDescription* description) const override
        {
            TheVisualsKnobController* controller = getController(description);
            return controller ? new SpectrogramVisualizer(*controller) : nullptr;
        }
    };
}
