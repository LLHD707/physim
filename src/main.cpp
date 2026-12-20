#include <SFML/Graphics.hpp>
#include <vector>
#include "physim/Particle.hpp"

using namespace physim;

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "physim");

    std::vector<Particle> particles;
    const Vec2 gravity(0.f, 500.f);   // px/s² (y positiva = abajo)
    const float dt = 1.f / 120.f;     // paso fijo de física
    float accumulator = 0.f;
    sf::Clock clock;

    while (window.isOpen()) {
        sf::Event e;
        while (window.pollEvent(e)) {
            if (e.type == sf::Event::Closed) window.close();
            if (e.type == sf::Event::MouseButtonPressed) {
                Particle p;
                p.pos = Vec2((float)e.mouseButton.x, (float)e.mouseButton.y);
                particles.push_back(p);
            }
        }

        accumulator += clock.restart().asSeconds();
        if (accumulator > 0.25f) accumulator = 0.25f;
        while (accumulator >= dt) {
            for (auto& p : particles) {
                p.applyForce(gravity * p.mass);
                p.update(dt);
            }
            accumulator -= dt;
        }

        window.clear(sf::Color(20, 20, 30));
        for (const auto& p : particles) {
            sf::CircleShape c(p.radius);
            c.setOrigin(p.radius, p.radius);
            c.setPosition(p.pos.x, p.pos.y);
            c.setFillColor(sf::Color(100, 200, 255));
            window.draw(c);
        }
        window.display();
    }
}