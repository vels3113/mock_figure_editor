#include "app.hpp"
#include "controller.hpp"
#include "eventsource.hpp"
#include <thread>
#include <chrono>

static Event wait_for_event(EventSource &input, int timeout_ms = 0) {
    auto start = std::chrono::steady_clock::now();
    while (true) {
        Event ev = input.poll_event();
        if (ev.type != Event::None) return ev;
        if (timeout_ms > 0) {
            auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start).count();
            if (elapsed >= timeout_ms) return Event{Event::None};
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10)); // избегаем постоянного опроса
    }
}

static void start_mock_input_thread(EventSource &input) {
    std::thread([&input]() {
        (void)input;
        // input.push_event(...) — сюда будут складываться события из отдельного потока.
    }).detach();
}

void Window::render_frame() {
    // Отрисовываем панель инструментов (текстовая заглушка)
    for (const auto &b : controller_.get_buttons()) {
        // Делегируем в рендер-помощник-заглушку в модуле контроллера.
        renderer_.draw_button(b);
    }
    std::cout << '\n';

    // Отрисовываем фигуры
    for (auto f: controller_.get_figures())
        renderer_.draw(f);
}

void Application::run() {
    EventSource& input = create_mock_eventsource();
    Renderer& renderer = create_mock_renderer();
    start_mock_input_thread(input);

    Window main_win(renderer, app_name_);
    for (auto button: s_toolbar) {
        main_win.add_button(button);
        if (button.is_default)
            main_win.set_default_button(button);
    }

    // Работаем, пока не придет событие Close / запрос закрытия окна
    while (!main_win.is_closed()) {
        // Ждем (один поток): блокируемся, пока не придет событие.
        // timeout_ms == 0 означает ждать бесконечно (смените, если нужны тайм-ауты).
        Event ev = wait_for_event(input, 0);

        main_win.receive_event(ev);

        // Рендер один раз на обработанное событие (или одну итерацию ожидания).
        main_win.render_frame();
    }

    std::cout << "MockGUI: application shutting down\n";
}

Renderer& Application::create_mock_renderer() {
    return s_renderer;
}

EventSource& Application::create_mock_eventsource() {
    return s_eventsource;
}
