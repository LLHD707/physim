#pragma once  //este evita que el archivo de cabecera (.hpp/.h) se incluya más de una vez
#include <cmath> //Trae funciones matematicas estandar, usandose std::sqrt

namespace physim{

    struct Vec2
    {
        float x = 0.f, y = 0.f;  //.f sig que es float. Double es 0.0
        Vec2() = default;
        Vec2(float x, float y) : x(x), y(y) {}

        Vec2 operator+(const Vec2& o) const {return {x + o.x, y + o.y}; }
        Vec2 operator-(const Vec2& o) const {return {x - o.x, y - o.y}; }
        Vec2 operator*(float s) const { return {x * s, y * s}; }
        Vec2& operator+=(const Vec2 o) { x += o.x; y+= o.y; return *this; }

        float length() const { return std::sqrt(x * x + y * y); }
    };

}