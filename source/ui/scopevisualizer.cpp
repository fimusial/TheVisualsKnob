#include "scopevisualizer.h"

#include "vstgui/lib/platform/iplatformgraphicsdevice.h"
#include "vstgui/lib/platform/iplatformgraphicspath.h"

namespace TVK
{
    ScopeVisualizer::ScopeVisualizer(TheVisualsKnobController& controller)
        : VisualizerBase(controller)
    {
        startPolling(PollDelayMs);
    }

    ScopeVisualizer::~ScopeVisualizer()
    {
    }

    void ScopeVisualizer::draw(CDrawContext* context)
    {
        CRect viewSize = getViewSize();
        context->setFillColor(backgroundColor);
        context->drawRect(viewSize, kDrawFilled);

        alignScope();
        drawScope(context);

        setDirty(false);
    }

    void ScopeVisualizer::alignScope()
    {
        if (buffer.size() < 2)
        {
            return;
        }

        int size = buffer.size();
        int shift = 0;
        double bestError = 4.0 * size;

        aligned.resize(size, 0.0);

        for (int i = 0; i < size; i++)
        {
            double totalError = 0.0;
            for (int j = 0; j < size && totalError < bestError; j += SampleStep)
            {
                double error = buffer[(i + j) % size] - aligned[j];
                totalError += error * error;
            }

            if (totalError < bestError)
            {
                bestError = totalError;
                shift = i;
            }
        }

        for (int i = 0; i < size; i++)
        {
            aligned[i] = buffer[(shift + i) % size];
        }
    }

    void ScopeVisualizer::drawScope(CDrawContext* context)
    {
        if (buffer.size() < 2)
        {
            return;
        }

        PlatformGraphicsDeviceContextPtr deviceContext = context->getPlatformDeviceContext();
        if (!deviceContext)
        {
            return;
        }

        PlatformGraphicsPathFactoryPtr pathFactory = deviceContext->getGraphicsPathFactory();
        if (!pathFactory)
        {
            return;
        }

        PlatformGraphicsPathPtr path = pathFactory->createPath();
        if (!path)
        {
            return;
        }

        CRect viewSize = getViewSize();
        context->setFrameColor(ScopeColor);
        context->setLineWidth(ScopeThickness);

        int size = aligned.size();
        double halfHeight = viewSize.getHeight() / 2.0;
        double width = viewSize.getWidth();

        for (int i = 0; i < size; i += SampleStep)
        {
            CPoint linePoint(
                (double)i * width / (double)size,
                halfHeight - aligned[i] * halfHeight);

            if (i == 0)
            {
                path->beginSubpath(linePoint);
            }
            else
            {
                path->addLine(linePoint);
            }
        }

        path->finishBuilding();
        deviceContext->drawGraphicsPath(*path, PlatformGraphicsPathDrawMode::Stroked, nullptr);
    }
}
