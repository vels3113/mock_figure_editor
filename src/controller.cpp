#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>

#include "controller.hpp"
#include "button.hpp"
#include "event.hpp"
#include "figure.hpp"

// Определяем глобальную панель инструментов, которую приложение использует для заполнения окон.
std::vector<Button> s_toolbar = {
    {"Select", Tool::Select, true},
    {"Rectangle", Tool::Rectangle, false},
    {"Circle", Tool::Circle, false},
    {"Triangle", Tool::Triangle, false},
    {"Color", Tool::SelectColor, false}
};

static const Subwindow color_window("Select color");

void Controller::add_button(const Button& button) {
    toolbar_.push_back(button);
}

void Controller::set_default_button(const Button& button) {
    current_tool_ = button.tool;
}

std::unique_ptr<Subwindow> Controller::create_subwindow(const FigurePtr &f) {
    return std::unique_ptr<Subwindow>(new Subwindow("Figure #" + std::to_string(f->get_id())));
}

Color Controller::change_color() {
    return current_color_;
}

void Controller::handle_event(const Event &ev) {
    if (ev.type == Event::None) return;

    if (ev.type == Event::Close) {
        std::cout << "MockGUI: received Close event\n";
        closed_ = true;
        return;
    }

    // События выбора инструментов
    if (ev.type == Event::Select) { 
        select_handler(ev.pos, false);
        return;
    }
    if (ev.type == Event::Rectangle) {
        rectangle_handler(ev.pos, false);
        return;
    }
    if (ev.type == Event::Circle) { 
        circle_handler(ev.pos, false);
        return;
    }
    if (ev.type == Event::Triangle) {
        triangle_handler(ev.pos, false);
        return;
    }
    if (ev.type == Event::Color) {
        // Инструмент выбора цвета переключает палитру и показывает имитацию окна выбора цвета.
        if (current_tool_ == Tool::SelectColor) {
            current_color_ = change_color();
            current_tool_ = Tool::Select;
        } else {
            owned_subwindow_.reset();
            subwindow_ = &color_window;
        }
        return;
    }

    if (ev.type == Event::LeftClickCanvas) {
        // Передаем клик по холсту обработчику активного инструмента.
        std::cout << "MockGUI: left click at (" << ev.pos.x << ',' << ev.pos.y << ") with tool " << current_tool_ << '\n';

        if (current_tool_ == Tool::Select) {
            select_handler(ev.pos, false);
            return;
        }
        if (current_tool_ == Tool::Rectangle) {
            rectangle_handler(ev.pos, false);
            return;
        } else if (current_tool_ == Tool::Circle) {
            circle_handler(ev.pos, false);
            return;
        } else if (current_tool_ == Tool::Triangle) {
            triangle_handler(ev.pos, false);
            return;
        }
        return;
    }

    if (ev.type == Event::RightClickCanvas) {
        std::cout << "MockGUI: right click at (" << ev.pos.x << ',' << ev.pos.y << ")\n";
        // Правый клик: если под курсором есть объект, показываем заглушку окна параметров
        FigurePtr picked = canvas_.select(ev.pos);
        if (picked) {
            owned_subwindow_ = create_subwindow(picked);
            subwindow_ = owned_subwindow_.get();
        }
        return;
    }

    if (ev.type == Event::Drag) {
        // Перетаскивание либо двигает выбранную фигуру, либо создает новую с размерами по дельте.
        if (current_tool_ == Tool::Select) {
            select_handler(ev.pos, true);
            return;
        }

        if (current_tool_ == Tool::Rectangle) {
            rectangle_handler(ev.pos, true);
            return;
        } else if (current_tool_ == Tool::Circle) {
            circle_handler(ev.pos, true);
            return;
        } else if (current_tool_ == Tool::Triangle) {
            triangle_handler(ev.pos, true);
            return;
        }
    }
}

void Controller::select_handler(const Point &p, bool drag) {
    if (current_tool_ != Tool::Select && !drag) {
        current_tool_ = Tool::Select;
        return;
    }
    if (drag) {
        FigurePtr picked = canvas_.get_selected();
        if (picked) {
            picked->move(p.x, p.y);
        }
        return;
    }
    canvas_.select(p);
}

void Controller::rectangle_handler(const Point &p, bool drag) {
    if (current_tool_ != Tool::Rectangle && !drag) {
        current_tool_ = Tool::Rectangle;
        return;
    }
    if (drag) {
        Point center{p.x / 2, p.y / 2};
        int w = std::abs(p.x);
        int h = std::abs(p.y);
        FigurePtr f = std::make_shared<RectFigure>(center, current_color_, RectangleGeometry(w, h));
        canvas_.add_figure(std::move(f));
    } else {
        FigurePtr f = std::make_shared<RectFigure>(p, current_color_, RectangleGeometry(20, 12));
        canvas_.add_figure(std::move(f));
    }
}

void Controller::circle_handler(const Point &p, bool drag) {
    if (current_tool_ != Tool::Circle && !drag) {
        current_tool_ = Tool::Circle;
        return;
    }
    if (drag) {
        Point center{p.x / 2, p.y / 2};
        int radius = std::max(std::abs(p.x), std::abs(p.y)) / 2;
        FigurePtr f = std::make_shared<CircleFigure>(center, current_color_, CircleGeometry(radius));
        canvas_.add_figure(std::move(f));
    } else {
        FigurePtr f = std::make_shared<CircleFigure>(p, current_color_, CircleGeometry(10));
        canvas_.add_figure(std::move(f));
    }
}

void Controller::triangle_handler(const Point &p, bool drag) {
    if (current_tool_ != Tool::Triangle && !drag) {
        current_tool_ = Tool::Triangle;
        return;
    }
    if (drag) {
        Point center{p.x / 2, p.y / 2};
        int w = std::abs(p.x);
        int h = std::abs(p.y);
        FigurePtr f = std::make_shared<TriangleFigure>(center, current_color_, TriangleGeometry(w, h));
        canvas_.add_figure(std::move(f));
    } else {
        FigurePtr f = std::make_shared<TriangleFigure>(p, current_color_, TriangleGeometry(20, 20));
        canvas_.add_figure(std::move(f));
    }
}
