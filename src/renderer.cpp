#include "renderer.hpp"

void Renderer::draw_button(const Button& button) const {

}

void Renderer::draw(const FigurePtr& figure) const {
    if (!figure) return;
    if (const auto* rectangle = figure->geometry_as<RectangleGeometry>()) {
        draw(*rectangle);
        return;
    }
    if (const auto* circle = figure->geometry_as<CircleGeometry>()) {
        draw(*circle);
        return;
    }
    if (const auto* triangle = figure->geometry_as<TriangleGeometry>()) {
        draw(*triangle);
        return;
    }
}


void Renderer::draw(const RectangleGeometry& f) const {

}

void Renderer::draw(const CircleGeometry& f) const {
    
}

void Renderer::draw(const TriangleGeometry& f) const {
    
}
