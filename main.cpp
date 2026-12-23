#include <iomanip>
#include <iostream>
#include "ShapeCollection.h"
#include "Shapes.h"

int main() {
    std::cout << std::fixed << std::setprecision(2);
    ShapeCollection shapes;

    shapes.add(std::make_unique<Circle>(3));
    shapes.add(std::make_unique<Rectangle>(4, 6));
    shapes.add(std::make_unique<Square>(5));
    shapes.add(std::make_unique<Triangle>(3, 4, 5));

    std::cout << "--- Բոլոր պատկերները ---\n";
    shapes.printAll(std::cout);
    std::cout << "Ընդհանուր մակերես: " << shapes.totalArea() << "\n\n";

    shapes.sortByArea();
    std::cout << "--- Դասավորված ըստ մակերեսի ---\n";
    shapes.printAll(std::cout);

    auto big = shapes.countIf([](const Shape& s) { return s.area() > 20; });
    std::cout << "20-ից մեծ մակերեսով: " << big << "\n\n";

    auto copy = shapes.at(0).clone();
    copy->scale(2);
    std::cout << "Բնօրինակ: " << shapes.at(0) << '\n';
    std::cout << "Պատճեն x2: " << *copy << "\n\n";

    std::cout << "--- Բացառությունների մշակում ---\n";
    try {
        shapes.add(std::make_unique<Circle>(-1));
    } catch (const ShapeError& e) {
        std::cout << "Սխալ: " << e.what() << '\n';
    }
    try {
        shapes.add(std::make_unique<Triangle>(1, 2, 10));
    } catch (const ShapeError& e) {
        std::cout << "Սխալ: " << e.what() << '\n';
    }
    try {
        shapes.remove(10);
    } catch (const std::out_of_range& e) {
        std::cout << "Սխալ: " << e.what() << '\n';
    }
}
