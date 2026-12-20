#include "scopevisualizer.h"

#include "vstgui/lib/platform/iplatformgraphicsdevice.h"
#include "vstgui/lib/platform/iplatformgraphicspath.h"

namespace TVK
{
    ScopeVisualizer::ScopeVisualizer(TheVisualsKnobController& controller)
        : VisualizerBase(controller)
    {
        startPolling(PollDelayMs, BufferSize);
        aligned.resize(BufferSize, 0.0);
    }

    ScopeVisualizer::~ScopeVisualizer()
    {
    }

    void ScopeVisualizer::draw(CDrawContext* context)
    {
        CRect viewSize = getViewSize();
        context->setFillColor(backgroundColor);
        context->drawRect(viewSize, kDrawFilled);

        copyAlignedBuffer();
        drawScope(context);

        setDirty(false);
    }

    void ScopeVisualizer::copyAlignedBuffer()
    {
        int size = buffer.size();
        if (size != BufferSize)
        {
            return;
        }

        int shift = 0;
        double bestError = 4.0 * size;

        for (int i = 0; i < size; i++)
        {
            double totalError = 0.0;
            for (int j = 0; j < size && totalError < bestError; j += 4)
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
        int size = aligned.size();
        if (size != BufferSize)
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

        double halfHeight = viewSize.getHeight() / 2.0;
        double width = viewSize.getWidth();

        for (int i = 0; i < size; i += DrawStep)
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
