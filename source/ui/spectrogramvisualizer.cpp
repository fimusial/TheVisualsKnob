#include "spectrogramvisualizer.h"

#include "vstgui/lib/platform/iplatformgraphicsdevice.h"
#include "vstgui/lib/platform/iplatformgraphicspath.h"

#include "../vendor/dj_fft.h"

namespace TVK
{
    SpectrogramVisualizer::SpectrogramVisualizer(TheVisualsKnobController& controller)
        : VisualizerBase(controller)
    {
        startPolling(PollDelayMs, BufferSize);
        complex.resize(BufferSize, 0.0);
        hann.resize(BufferSize, 0.0);
        computeHann();
    }

    SpectrogramVisualizer::~SpectrogramVisualizer()
    {
    }

    void SpectrogramVisualizer::draw(CDrawContext* context)
    {
        CRect viewSize = getViewSize();
        context->setFillColor(backgroundColor);
        context->drawRect(viewSize, kDrawFilled);

        copyComplexBuffer();
        drawSpectrogram(context);

        setDirty(false);
    }

    void SpectrogramVisualizer::computeHann()
    {
        int size = hann.size();
        for (int i = 0; i < size; i++)
        {
            double x = 2.0 * M_PI * (double)i / ((double)size - 1.0);
            hann[i] = 0.5 * (1.0 - std::cos(x));
        }
    }

    void SpectrogramVisualizer::copyComplexBuffer()
    {
        int size = buffer.size();
        if (size != BufferSize)
        {
            return;
        }

        for (int i = 0; i < size; i++)
        {
            complex[i] = buffer[i] * hann[i];
        }
    }

    void SpectrogramVisualizer::drawSpectrogram(CDrawContext* context)
    {
        int size = complex.size();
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

        std::vector<std::complex<double>> fft = dj::fft1d(complex, dj::fft_dir::DIR_FWD);

        CRect viewSize = getViewSize();
        context->setFrameColor(CColor(17, 255, 17));
        context->setLineWidth(2.0);

        double height = viewSize.getHeight();
        double width = viewSize.getWidth();
        double maxIndex = (double)size / 2.0;

        for (int i = 0; i < maxIndex; i += DrawStep)
        {
            double amp = std::abs(fft[i]);
            double db = 20.0 * std::log10(amp + 1e-12);
            double norm = normalize(db);

            CPoint linePoint(
                (double)i * width / maxIndex,
                height - norm * height + 1.0);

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

    double SpectrogramVisualizer::normalize(double x, double min, double max)
    {
        double v = (x - min) / (max - min);
        return std::clamp(v, 0.0, 1.0);
    }
}
