#pragma once

#include <memory>
#include <string>
#include <vector>

#include "button.hpp"
#include "canvas.hpp"
#include "event.hpp"
#include "figure.hpp"


enum Tool {Select, Rectangle, Circle, Triangle, SelectColor};

class Subwindow {
public:
    explicit Subwindow(std::string title): title_(std::move(title)) {};
private:
    std::string title_;
};

// Панель инструментов определена в controller.cpp
extern std::vector<Button> s_toolbar;

// Controller: применяет входные события к холсту (мутирует модель).
class Controller {
public:
    Controller() = default;

    void add_button(const Button& button);
    void set_default_button(const Button& button);

    // Обработка одного события. Реализация в .cpp, чтобы не зависеть
    // от полного определения Event в заголовке.
    void handle_event(const Event &ev);
    void set_subwindow(const Subwindow* subwindow) { owned_subwindow_.reset(); subwindow_ = subwindow;}

    const std::vector<FigurePtr> &get_figures() const { return canvas_.get_figures(); }
    const std::vector<Button> &get_buttons() const { return toolbar_; }
    const Subwindow* get_subwindow() const { return subwindow_; }
    bool is_closed() const { return closed_; };

private:
    std::unique_ptr<Subwindow> create_subwindow(const FigurePtr &f);
    Color change_color();
    void select_handler(const Point&, bool);
    void rectangle_handler(const Point&, bool);
    void circle_handler(const Point&, bool);
    void triangle_handler(const Point&, bool);

    Canvas canvas_;
    std::unique_ptr<Subwindow> owned_subwindow_;
    const Subwindow* subwindow_ = nullptr;
    Color current_color_{0, 0, 0};
    Tool_t current_tool_;
    bool closed_ = false;
    std::vector<Button> toolbar_; // локальная копия кнопок, добавленных в этот контроллер
};
