#pragma once
#include <SFML/Graphics/Color.hpp>
#include "physim/Vec2.hpp"

namespace physim {

struct Particle
{
    Vec2 pos, vel, acc;
    float radius = 10.f;
    float mass = 1.f;
    sf::Color color = sf::Color::White;

    void applyForce(const Vec2& f) { acc += f * (1.f / mass); }

    // Euler semi-implícito: primero la velocidad y después su posición
    void update(float dt) {
        vel += acc * dt;
        pos += vel * dt;
        acc = {0.f, 0.f};
    }
};

}