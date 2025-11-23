#pragma once

#include "figure.hpp"
#include <vector>

class Canvas {
public:
    void add_figure(FigurePtr f) { figures.push_back(std::move(f)); }
    FigurePtr select(const Point& p) { 
        auto it = figures.rbegin();
        for (; it != figures.rend(); ++it)
            if ((*it)->hit_test(p))
                selected_ = *it;
        if (it == figures.rend())
            selected_ = nullptr;
        return selected_;
    }
    const std::vector<FigurePtr> &get_figures() const { return figures; }
    const FigurePtr get_selected() const { return selected_; }

private:
    std::vector<FigurePtr> figures;
    FigurePtr selected_ = nullptr;
};
