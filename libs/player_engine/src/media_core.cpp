#include "media_core.hpp"

namespace engine {

MediaCore::MediaCore() : stream_(nullptr) {}

void MediaCore::play(){
    if (stream_) stream_->play();
}

void MediaCore::pause() {
    if (stream_) stream_->pause();
}

void MediaCore::stop() {
    if (stream_) {
        stream_->pause();
        stream_->seek(0);
    }
}

void MediaCore::setVolume(double value) {
    if (stream_) stream_->set_volume(value);
}

void MediaCore::seekTo(int64_t microseconds) {
    if (stream_) stream_->seek(microseconds);
}

bool MediaCore::isPlaying() const {
    return stream_ && stream_->get_playing();
}

int64_t MediaCore::getDuration() const {
    return stream_ ? stream_->get_duration(): 0;
}

int64_t MediaCore::getPosition() const {
    return stream_ ? stream_->get_timestamp() : 0;
}
}
