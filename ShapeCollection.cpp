#include "ShapeCollection.h"
#include <numeric>
#include <ostream>

void ShapeCollection::add(std::unique_ptr<Shape> s) {
    if (!s) throw ShapeError("Դատարկ ցուցիչ");
    items_.push_back(std::move(s));
}

const Shape& ShapeCollection::at(std::size_t i) const {
    return *items_.at(i);   // սխալ ինդեքսի դեպքում՝ std::out_of_range
}

void ShapeCollection::remove(std::size_t i) {
    if (i >= items_.size()) throw std::out_of_range("Սխալ ինդեքս");
    items_.erase(items_.begin() + i);
}

double ShapeCollection::totalArea() const {
    return std::accumulate(items_.begin(), items_.end(), 0.0,
        [](double sum, const auto& p) { return sum + p->area(); });
}

void ShapeCollection::scaleAll(double k) {
    for (auto& p : items_) p->scale(k);
}

void ShapeCollection::sortByArea() {
    std::sort(items_.begin(), items_.end(),
        [](const auto& a, const auto& b) { return a->area() < b->area(); });
}

void ShapeCollection::printAll(std::ostream& os) const {
    for (std::size_t i = 0; i < items_.size(); ++i)
        os << i + 1 << ". " << *items_[i] << '\n';
}
