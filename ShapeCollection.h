#pragma once
#include <algorithm>
#include <cstddef>
#include <vector>
#include "Shape.h"

// Պատկերների հավաքածու (կոմպոզիցիա + խելացի ցուցիչներ)
class ShapeCollection {
public:
    void add(std::unique_ptr<Shape> s);
    void remove(std::size_t index);
    const Shape& at(std::size_t index) const;
    std::size_t size() const { return items_.size(); }
    double totalArea() const;
    void scaleAll(double k);
    void sortByArea();
    void printAll(std::ostream& os) const;

    // Ձևանմուշային մեթոդ. ցանկացած պայմանով հաշվում
    template <typename Predicate>
    std::size_t countIf(Predicate pred) const {
        return std::count_if(items_.begin(), items_.end(),
            [&](const std::unique_ptr<Shape>& p) { return pred(*p); });
    }
private:
    std::vector<std::unique_ptr<Shape>> items_;
};
