#include "Shapes.h"
#include <cmath>
#include <ostream>

namespace { const double PI = std::acos(-1.0); }

Shape::Shape(std::string name) : name_(std::move(name)) {}

double Shape::checkPositive(double v, const char* what) {
    if (!std::isfinite(v) || v <= 0)
        throw ShapeError(std::string(what) + " պետք է լինի դրական թիվ");
    return v;
}

void Shape::print(std::ostream& os) const {
    os << name_ << " | S = " << area() << " | P = " << perimeter();
}

std::ostream& operator<<(std::ostream& os, const Shape& s) {
    s.print(os);
    return os;
}

// ---------- Շրջան ----------
Circle::Circle(double r)
    : Shape("Շրջան"), r_(checkPositive(r, "Շառավիղը")) {}
void Circle::setRadius(double r) { r_ = checkPositive(r, "Շառավիղը"); }
double Circle::area() const { return PI * r_ * r_; }
double Circle::perimeter() const { return 2 * PI * r_; }
void Circle::scale(double k) { r_ *= checkPositive(k, "Գործակիցը"); }
std::unique_ptr<Shape> Circle::clone() const {
    return std::make_unique<Circle>(*this);
}
void Circle::print(std::ostream& os) const {
    Shape::print(os);
    os << " | r = " << r_;
}

// ---------- Ուղղանկյուն ----------
Rectangle::Rectangle(double w, double h)
    : Rectangle("Ուղղանկյուն", w, h) {}
Rectangle::Rectangle(std::string name, double w, double h)
    : Shape(std::move(name)),
      w_(checkPositive(w, "Լայնությունը")),
      h_(checkPositive(h, "Բարձրությունը")) {}
double Rectangle::area() const { return w_ * h_; }
double Rectangle::perimeter() const { return 2 * (w_ + h_); }
void Rectangle::scale(double k) {
    checkPositive(k, "Գործակիցը");
    w_ *= k;
    h_ *= k;
}
std::unique_ptr<Shape> Rectangle::clone() const {
    return std::make_unique<Rectangle>(*this);
}
void Rectangle::print(std::ostream& os) const {
    Shape::print(os);
    os << " | " << w_ << " x " << h_;
}

// ---------- Քառակուսի ----------
Square::Square(double side) : Rectangle("Քառակուսի", side, side) {}
std::unique_ptr<Shape> Square::clone() const {
    return std::make_unique<Square>(*this);
}

// ---------- Եռանկյուն ----------
Triangle::Triangle(double a, double b, double c)
    : Shape("Եռանկյուն"),
      a_(checkPositive(a, "a կողմը")),
      b_(checkPositive(b, "b կողմը")),
      c_(checkPositive(c, "c կողմը")) {
    if (a_ + b_ <= c_ || a_ + c_ <= b_ || b_ + c_ <= a_)
        throw ShapeError("Այդպիսի կողմերով եռանկյուն գոյություն չունի");
}
double Triangle::perimeter() const { return a_ + b_ + c_; }
double Triangle::area() const {          // Հերոնի բանաձև
    const double p = perimeter() / 2;
    return std::sqrt(p * (p - a_) * (p - b_) * (p - c_));
}
void Triangle::scale(double k) {
    checkPositive(k, "Գործակիցը");
    a_ *= k;
    b_ *= k;
    c_ *= k;
}
std::unique_ptr<Shape> Triangle::clone() const {
    return std::make_unique<Triangle>(*this);
}
void Triangle::print(std::ostream& os) const {
    Shape::print(os);
    os << " | " << a_ << ", " << b_ << ", " << c_;
}
