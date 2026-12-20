#include <SFML/Graphics.hpp>
#include <vector>
#include <cstdlib>
#include "physim/Particle.hpp"

using namespace physim;

int main() {
    const float W = 800.f, H = 600.f;
    sf::RenderWindow window(sf::VideoMode((unsigned)W, (unsigned)H), "physim");

    std::vector<Particle> particles;
    const Vec2 gravity(0.f, 500.f);   // px/s² (y positiva = abajo)
    const float dt = 1.f / 120.f;     // paso fijo de física
    const float restitution = 0.8f;   // 1 = rebote perfecto, 0 = sin rebote
    float accumulator = 0.f;
    sf::Clock clock;

    const sf::Color palette[] = {
        sf::Color(255, 209, 220),
        sf::Color(255, 188, 179),
        sf::Color(255, 215, 186)
    };

    while (window.isOpen()) {
        sf::Event e;
        while (window.pollEvent(e)) {
            if (e.type == sf::Event::Closed) window.close();
            if (e.type == sf::Event::MouseButtonPressed) {
                Particle p;
                p.pos = Vec2((float)e.mouseButton.x, (float)e.mouseButton.y);
                p.vel = Vec2((float)(std::rand() % 400 - 200), 0.f);
                p.color = palette[std::rand() % 3];
                particles.push_back(p);   // al final, ya con todo asignado
            }
        }

        accumulator += clock.restart().asSeconds();
        if (accumulator > 0.25f) accumulator = 0.25f;
        while (accumulator >= dt) {
            for (auto& p : particles) {
                p.applyForce(gravity * p.mass);
                p.update(dt);

                // Rebote contra paredes y piso
                if (p.pos.y + p.radius > H) { p.pos.y = H - p.radius; p.vel.y *= -restitution; }
                if (p.pos.y - p.radius < 0) { p.pos.y = p.radius;     p.vel.y *= -restitution; }
                if (p.pos.x + p.radius > W) { p.pos.x = W - p.radius; p.vel.x *= -restitution; }
                if (p.pos.x - p.radius < 0) { p.pos.x = p.radius;     p.vel.x *= -restitution; }
            }

            // Colisiones entre partículas
for (size_t i = 0; i < particles.size(); ++i) {
    for (size_t k = i + 1; k < particles.size(); ++k) {
        Particle& a = particles[i];
        Particle& b = particles[k];

        Vec2 d = b.pos - a.pos;
        float dist = d.length();
        float minDist = a.radius + b.radius;
        if (dist >= minDist || dist == 0.f) continue;   // no se tocan

        Vec2 n = d * (1.f / dist);                      // normal de la colisión

        // 1) Separar las partículas para que no queden encimadas
        float overlap = minDist - dist;
        float totalMass = a.mass + b.mass;
        a.pos = a.pos - n * (overlap * b.mass / totalMass);
        b.pos += n * (overlap * a.mass / totalMass);

        // 2) Impulso (choque con rebote, conserva momento)
        Vec2 rv = b.vel - a.vel;
        float velAlongNormal = rv.x * n.x + rv.y * n.y;
        if (velAlongNormal > 0.f) continue;             // ya se están separando

        float impulseMag = -(1.f + restitution) * velAlongNormal
                           / (1.f / a.mass + 1.f / b.mass);
        Vec2 impulse = n * impulseMag;
        a.vel = a.vel - impulse * (1.f / a.mass);
        b.vel += impulse * (1.f / b.mass);
    }
}
            accumulator -= dt;
        }

        window.clear(sf::Color(20, 20, 30));
        for (const auto& p : particles) {
            sf::CircleShape c(p.radius);
            c.setOrigin(p.radius, p.radius);
            c.setPosition(p.pos.x, p.pos.y);
            c.setFillColor(p.color);
            c.setOutlineThickness(1.f);
            c.setOutlineColor(sf::Color(255, 255, 255, 120));
            window.draw(c);
        }
        window.display();
    }
}