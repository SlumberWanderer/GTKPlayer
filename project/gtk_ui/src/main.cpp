#include "player_window.hpp"
#include <gtkmm/application.h>
#include <iostream>

int main(int argc, char* argv[]) {
    auto app = Gtk::Application::create(
        "org.gtk.gtkplayer",
        Gio::Application::Flags::HANDLES_OPEN
    );

    auto create_and_present = [&](const std::string& path = "") {
        auto* win = new ui::PlayerWindow();

        app->add_window(*win); 

        win->signal_hide().connect([win]() {
            delete win;
        });
        if (!path.empty()) {
            win->load_file(path);
        }
        win->present();
    };

    app->signal_activate().connect([&]() {
        create_and_present();
    });

    app->signal_open().connect([&](
        const Gio::Application::type_vec_files& files,
        const Glib::ustring&) 
    {
        if (!files.empty()) {
            create_and_present(files[0]->get_path());
        }
    });

    return app->run(argc, argv);
}