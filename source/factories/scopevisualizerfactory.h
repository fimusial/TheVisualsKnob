#pragma once

#include "vstgui/vstgui_uidescription.h"
#include "vstgui/uidescription/detail/uiviewcreatorattributes.h"

#include "../controllerlookup.h"
#include "../ui/scopevisualizer.h"

using namespace VSTGUI;

namespace TVK
{
    class ScopeVisualizerFactory : public ViewCreatorAdapter
    {
    public:
        ScopeVisualizerFactory()
        {
            UIViewFactory::registerViewCreator(*this);
        }

        ~ScopeVisualizerFactory()
        {
            UIViewFactory::unregisterViewCreator(*this);
        }

        IdStringPtr getViewName() const override
        {
            return "ScopeVisualizer";
        }

        IdStringPtr getBaseViewName() const override
        {
            return UIViewCreator::kCView;
        }

        CView* create(const UIAttributes& attributes, const IUIDescription* description) const override
        {
            TheVisualsKnobController* controller = getController(description);
            return controller ? new ScopeVisualizer(*controller) : nullptr;
        }
    };
}
