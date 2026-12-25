#include "shape.hpp"
Shape::~Shape() = default;
bool Shape::operator!=(const Shape& another) const { 
    return !(*this == another);
}
