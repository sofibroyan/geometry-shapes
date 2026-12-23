#pragma once
#include <iosfwd>
#include <memory>
#include <stdexcept>
#include <string>

// Սխալ երկրաչափական տվյալների բացառություն
class ShapeError : public std::invalid_argument {
public:
    explicit ShapeError(const std::string& msg)
        : std::invalid_argument(msg) {}
};

// Աբստրակտ բազային դաս
class Shape {
public:
    explicit Shape(std::string name);
    virtual ~Shape() = default;

    virtual double area() const = 0;
    virtual double perimeter() const = 0;
    virtual void scale(double k) = 0;
    virtual std::unique_ptr<Shape> clone() const = 0;
    virtual void print(std::ostream& os) const;

    const std::string& name() const { return name_; }

protected:
    // Պատճենումը թույլատրված է միայն ժառանգներին (slicing-ից պաշտպանություն)
    Shape(const Shape&) = default;
    Shape& operator=(const Shape&) = delete;
    static double checkPositive(double value, const char* what);

private:
    std::string name_;
};

std::ostream& operator<<(std::ostream& os, const Shape& s);
