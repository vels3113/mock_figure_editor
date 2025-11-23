#pragma once

#include <atomic>
#include <memory>
#include <utility>

#include "common.hpp"

class Color {
public:
    Color() = default;
    Color(unsigned short r, unsigned short g, unsigned short b)
        : r_(r), g_(g), b_(b) {}

    unsigned short r() const { return r_; }
    unsigned short g() const { return g_; }
    unsigned short b() const { return b_; }

private:
    unsigned short r_ = 0;
    unsigned short g_ = 0;
    unsigned short b_ = 0;
};

class RectangleGeometry {
public:
    RectangleGeometry(int w, int h) : w_(w), h_(h) {}
    bool hit_test(const Point& p) const {
        return p.x >= -w_ / 2  && p.x <= w_ / 2
            && p.y >= -h_ / 2 && p.y <= h_ / 2;
    }
    int width() const { return w_; }
    int height() const { return h_; }
private:
    int w_;
    int h_;
};

class CircleGeometry {
public:
    explicit CircleGeometry(int radius) : radius_(radius) {}
    bool hit_test(const Point& p) const {
        return p.x*p.x + p.y*p.y <= radius_*radius_;
    }
    int radius() const { return radius_; }
private:
    int radius_;
};

class TriangleGeometry {
public:
    TriangleGeometry(int w, int h) : w_(w), h_(h) {}
    bool hit_test(const Point& p) const {
        if (p.x >= -w_ / 2  && p.x <= w_ / 2
            && p.y >= -h_ / 2 && p.y <= h_ / 2) {
            double coef = static_cast<double>(p.y) / h_;
            return p.x >= -coef * w_ / 2 && p.x <= coef * w_ / 2;
        }
        return false;
    }
    int width() const { return w_; }
    int height() const { return h_; }
private:
    int w_;
    int h_;
};

template <typename Geometry>
class Figure;

class FigureBase {
public:
    virtual ~FigureBase() = default;
    virtual bool hit_test(const Point &p) const = 0;
    virtual void move(int dx, int dy) = 0;
    virtual unsigned int get_id() const = 0;
    virtual const Color& color() const = 0;
    virtual Point center() const = 0;

    template <typename Geometry>
    const Geometry* geometry_as() const {
        auto derived = dynamic_cast<const Figure<Geometry>*>(this);
        return derived ? &derived->geometry() : nullptr;
    }
};

template <typename Geometry>
class Figure : public FigureBase {
public:
    Figure(Point center, Color color, Geometry geometry)
        : id_(next_id_++), center_(center), color_(color), geometry_(std::move(geometry)) {}

    bool hit_test(const Point &p) const override {
        return geometry_.hit_test(p - center_);
    }

    void move(int dx, int dy) override { center_.x += dx; center_.y += dy; }
    unsigned int get_id() const override { return id_; }
    const Color& color() const override { return color_; }
    Point center() const override { return center_; }

    const Geometry& geometry() const { return geometry_; }

private:
    static std::atomic_uint next_id_;
    unsigned int id_;
    Point center_;
    Color color_;
    Geometry geometry_;
};

template <typename Geometry>
std::atomic_uint Figure<Geometry>::next_id_{1};

using FigurePtr = std::shared_ptr<FigureBase>;
using RectFigure = Figure<RectangleGeometry>;
using CircleFigure = Figure<CircleGeometry>;
using TriangleFigure = Figure<TriangleGeometry>;
