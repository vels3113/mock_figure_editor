
#include <iostream>
#include <string>

#include "button.hpp"
#include "controller.hpp"
#include "event.hpp"
#include "eventsource.hpp"
#include "renderer.hpp"

class Window {
public:
    explicit Window(const Renderer& renderer,
                    std::string title) : renderer_(renderer), 
                                         title_(std::move(title)) {
        std::cout << "MockGUI: created window \"" << title_ << "\"\n";
    }

    void add_button(const Button& button) { controller_.add_button(button); };
    void set_default_button(const Button& button) { controller_.set_default_button(button); }

    void render_frame();

    void receive_event(const Event& ev) { controller_.handle_event(ev); }

    bool is_closed() const { return controller_.is_closed(); }

private:
    const Renderer& renderer_;
    Controller controller_;
    std::string title_;
};

class Application {
public:
    explicit Application(std::string app_name) : app_name_(std::move(app_name)) {}

    void run();

private:
    Renderer& create_mock_renderer();
    EventSource& create_mock_eventsource();
    std::string app_name_;
};