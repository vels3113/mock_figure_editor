#pragma once

#include "button.hpp"
#include "figure.hpp"

class Renderer {
public:
    Renderer() = default;
    // Мок-помощник отрисовки кнопок
    void draw_button(const Button& button) const;
    void draw(const FigurePtr& figure) const;
private:
    void draw(const RectangleGeometry& rectangle) const;
    void draw(const CircleGeometry& circle) const;
    void draw(const TriangleGeometry& triangle) const;
};

static Renderer s_renderer;
