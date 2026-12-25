//
// Created by Lauren on 07/10/24.
//

#include <utility>
#include <rtc_base/time_utils.h>
#include <rtc_base/logging.h>
#include <wrtc/interfaces/media/raw_audio_sink.hpp>

namespace wrtc::interfaces::media {
    RawAudioSink::~RawAudioSink() {
        callback_ = nullptr;
    }

    void RawAudioSink::OnData(const Data& audio) {
        if (callback_) {
            auto frame = std::make_unique<models::AudioFrame>(ssrc_);
            frame->size = audio.samples_per_channel * audio.channels * sizeof(int16_t);
            // MEDIA_PROBE: observe decoded PCM delivered to this sink.
              probe_samples_ += audio.samples_per_channel;
              probe_bytes_ += frame->size;

              const int64_t now = webrtc::TimeMillis();
              if (now - probe_last_log_ms_ >= 1000) {
                  probe_last_log_ms_ = now;
                  RTC_LOG(LS_INFO)
                      << "[MEDIA_PROBE][PCM] ssrc=" << ssrc_
                      << " samples_per_channel=" << probe_samples_
                      << " bytes=" << probe_bytes_
                      << " sample_rate=" << audio.sample_rate
                      << " channels=" << audio.channels;
                  probe_samples_ = 0;
                  probe_bytes_ = 0;
              }
              frame->data = audio.data;
            frame->sample_rate = audio.sample_rate;
            frame->channels = audio.channels;
            callback_(std::move(frame));
        }
    }

    void RawAudioSink::set_remote_audio_sink(const uint32_t ssrc, std::function<void(std::unique_ptr<models::AudioFrame>)> callback) {
        ssrc_ = ssrc;
        callback_ = std::move(callback);
    }
} // wrtc::interfaces::media
