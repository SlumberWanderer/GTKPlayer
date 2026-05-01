#pragma once

#include <gtkmm/mediastream.h>
#include <glibmm/refptr.h>
#include <string>
#include <cstdint>
#include <iostream>

namespace engine {

class MediaCore {
private:
    Glib::RefPtr<Gtk::MediaStream> stream_;

public:
    MediaCore();
    ~MediaCore() = default;
    
    MediaCore(const MediaCore&) = delete;
    MediaCore& operator=(const MediaCore&) = delete;
    MediaCore(MediaCore&&) = delete;
    MediaCore& operator=(MediaCore&&) = delete;

    void setStream(const Glib::RefPtr<Gtk::MediaStream>& stream) { stream_ = stream; }

    void play();
    void pause();
    void stop();

    void setVolume(double value);
    void seekTo(int64_t microseconds);

    bool isPlaying() const;
    int64_t getDuration() const;
    int64_t getPosition() const;
};
}