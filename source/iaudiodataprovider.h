#pragma once

#include <vector>

namespace TVK
{
    static constexpr const char* ProviderMessageId = "TVKAudioDataProvider";
    static constexpr const char* ProviderMessageKey = "provider";

    class IAudioDataProvider
    {
    public:
        virtual int getChannelCount() = 0;
        virtual int getBufferSize() = 0;
        virtual int getAvailableBufferCount(int channel) = 0;
        virtual bool tryGetBuffer(int channel, std::vector<double>& buffer) = 0;
        virtual void setFreezeOnSilence(bool newValue) = 0;
        virtual void setBufferSize(int newValue) = 0;
    };
}
