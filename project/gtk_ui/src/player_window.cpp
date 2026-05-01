#include "player_window.hpp"

namespace ui {

PlayerWindow::PlayerWindow() {
    player_engine_ = std::make_unique<engine::MediaCore>();

    set_title("GTK GStream Player");
    set_default_size(900, 600);

    main_vbox_.set_margin(10);
    main_vbox_.append(video_area_);
    video_area_.set_vexpand(true);
    video_area_.set_hexpand(true);
    video_area_.set_can_target(true);

    seek_bar_.set_range(0, 1);
    seek_bar_.set_draw_value(false);
    main_vbox_.append(seek_bar_);

    volume_bar_.set_range(0.0, 1.0);
    volume_bar_.set_value(1.0);
    volume_bar_.set_size_request(100, -1);
    controls_box_.append(volume_bar_);
    controls_box_.append(time_label_);
    controls_box_.append(play_pause_button_);

    main_vbox_.append(controls_box_);
    set_child(main_vbox_);
    

    double_click_ = Gtk::GestureClick::create();
    double_click_->set_button(1);
    double_click_->signal_pressed().connect( sigc::mem_fun(*this, &PlayerWindow::onDoubleClick));
    video_area_.add_controller(double_click_);

    key_controller_ = Gtk::EventControllerKey::create();
    key_controller_->signal_key_pressed().connect(sigc::mem_fun(*this, &PlayerWindow::onKeyPressed), false);
    add_controller(key_controller_);

    motion_controller_ = Gtk::EventControllerMotion::create();
    motion_controller_->signal_motion().connect(sigc::mem_fun(*this, &PlayerWindow::onMouseMotion));
    video_area_.add_controller(motion_controller_);

    play_pause_button_.signal_clicked().connect(sigc::mem_fun(*this, &PlayerWindow::onPlayClicked));

    volume_bar_.signal_value_changed().connect(sigc::mem_fun(*this, &PlayerWindow::onVolumeChanged));

    seek_bar_.signal_value_changed().connect(sigc::mem_fun(*this, &PlayerWindow::onSeekChanged));

    Glib::signal_timeout().connect(sigc::mem_fun(*this, &PlayerWindow::onTimerTick), 500);
}

void PlayerWindow::load_file(const std::string& filepath) {
    try {
        auto file = Gio::File::create_for_path(filepath);
        auto media_file = Gtk::MediaFile::create(file);

        video_area_.set_paintable(media_file);
        player_engine_->setStream(media_file);

        auto connection = std::make_shared<sigc::connection>();
        
        *connection = media_file->property_prepared().signal_changed().connect(
            [this, media_file, connection]() {
                if (media_file->is_prepared()) {
                    if (!player_engine_->isPlaying()) {
                        player_engine_->play();
                        play_pause_button_.set_label("Pause");
                    }
                    connection->disconnect();
                }
            }
        );

    } catch (const Glib::Error& ex) {
        std::cerr << "Error loading: " << ex.what() << std::endl;
    }
}

void PlayerWindow::onPlayClicked() {
    if (player_engine_->isPlaying()) {
        player_engine_->pause();
        play_pause_button_.set_label("Play");
    } else {
        player_engine_->play();
        play_pause_button_.set_label("Pause");
    }   
}

void PlayerWindow::onVolumeChanged() {
    player_engine_->setVolume(volume_bar_.get_value());
}

void PlayerWindow::onSeekChanged() {
    if (updating_seek_bar_) return;

    int64_t target_us = static_cast<int64_t>(seek_bar_.get_value() * 1000000.0);
    player_engine_->seekTo(target_us);   
}

bool PlayerWindow::onTimerTick() {
    if (!player_engine_) return true;

    int64_t pos = player_engine_->getPosition();
    int64_t dur = player_engine_->getDuration();

    if (dur > 0) {
        updating_seek_bar_ = true;

        double pos_sec = pos / 1000000.0;
        double dur_sec = dur / 1000000.0;

        seek_bar_.set_range(0, dur_sec);
        seek_bar_.set_value(pos_sec);

        auto format_time = [](int64_t us) {
            int total_sec = static_cast<int>(us / 1000000.0);
            int h = total_sec / 3600;
            int m = (total_sec % 3600) / 60;
            int s = total_sec % 60;

            std::stringstream ss;
            if (h > 0) {
                ss << h << ":";
            }

            ss << std::setw(2) << std::setfill('0') << m << ":" << std::setw(2) << std::setfill('0') << s; 
            return ss.str();
        };

        time_label_.set_text(format_time(pos) + "/" + format_time(dur));

        updating_seek_bar_ = false;
    }
    return true;
}

void PlayerWindow::updateFullscreenState(bool fullscree_mode) {
    is_fullscreen_ = fullscree_mode;

    if (is_fullscreen_) {
        fullscreen();
        seek_bar_.set_visible(false);
        controls_box_.set_visible(false);
        main_vbox_.set_margin(0);
        main_vbox_.set_spacing(0);
        video_area_.set_vexpand(true);
        video_area_.set_hexpand(true);
        main_vbox_.queue_resize();
    } else {
        unfullscreen();
        seek_bar_.set_visible(true);
        controls_box_.set_visible(true);
        main_vbox_.set_margin(10);
        main_vbox_.set_spacing(6);
        timer_connection_.disconnect();
        main_vbox_.queue_resize();
    }
}

bool PlayerWindow::onKeyPressed(guint keyval, guint keycode, Gdk::ModifierType state) {
    if (keyval == GDK_KEY_Escape && is_fullscreen_) {
        updateFullscreenState(false);
        return true;
    }
    return false;
}

void PlayerWindow::onDoubleClick(int n_press, double x, double y) {
    if (n_press == 2) {
        updateFullscreenState(!is_fullscreen_);
    }
}

void PlayerWindow::onMouseMotion(double x, double y) {
    if (x == mouse_x_ && y == mouse_y_) return;

    mouse_x_ = x;
    mouse_y_ = y;

    if (is_fullscreen_) {
        seek_bar_.set_visible(true);
        controls_box_.set_visible(true);

        timer_connection_.disconnect();
        timer_connection_ = Glib::signal_timeout().connect( sigc::mem_fun(*this, &PlayerWindow::hideControls), 3000);
    }
}

bool PlayerWindow::hideControls() {
    if (is_fullscreen_) {
        seek_bar_.set_visible(false);
        controls_box_.set_visible(false);
        main_vbox_.queue_resize();
    }
    return false;
}

}