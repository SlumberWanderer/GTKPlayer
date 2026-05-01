#pragma once 

#include <gtkmm.h>
#include <memory>
#include "media_core.hpp"
#include <sigc++/sigc++.h>
#include <iomanip>
#include <glibmm.h>
#include <iostream>
#include <sstream>
#include <gtkmm/application.h>

namespace ui {

class PlayerWindow : public Gtk::Window {
private:
    Gtk::Box main_vbox_{Gtk::Orientation::VERTICAL, 5};
    Gtk::Box controls_box_{Gtk::Orientation::HORIZONTAL, 10};

    Gtk::Picture video_area_;
    Gtk::Button play_pause_button_{"Play"};
    Gtk::Scale seek_bar_{Gtk::Orientation::HORIZONTAL};
    Gtk::Scale volume_bar_{Gtk::Orientation::HORIZONTAL};
    Gtk::Label time_label_{"00:00 / 00:00"};

    std::unique_ptr<engine::MediaCore> player_engine_;

    sigc::connection timer_connection_;
    Glib::RefPtr<Gtk::EventControllerKey> key_controller_;
    Glib::RefPtr<Gtk::GestureClick> double_click_;
    Glib::RefPtr<Gtk::EventControllerMotion> motion_controller_;

    bool is_fullscreen_ = false;
    bool onKeyPressed(guint keyval, guint keycode, Gdk::ModifierType state);
    void onMouseMotion(double x, double y);
    bool hideControls();
    void onDoubleClick(int n_press, double x, double y);
    void updateFullscreenState(bool fullscreen);
    double mouse_x_ = 0, mouse_y_ = 0;

    void onPlayClicked();
    void onVolumeChanged();
    void onSeekChanged();

    bool onTimerTick();

    bool updating_seek_bar_ = false;

public:
    PlayerWindow();
    ~PlayerWindow() override = default;

    void load_file(const std::string& filepath);
};
}