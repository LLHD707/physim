#include <SFML/Graphics.hpp>
#include <vector>
#include <cstdlib>
#include "physim/Particle.hpp"
#include <cmath>
#include <algorithm>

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
    float catX = W / 2.f;
    float catY = H - 22.f;          // centro del gato
    const float catHalfW = 60.f;
    const sf::Color fur(170, 170, 185);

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

        // Altura de la pila bajo el gato (solo bolitas casi quietas)
    float top = H;
    for (const auto& p : particles) {
    bool resting = std::abs(p.vel.y) < 40.f;
    if (resting && std::abs(p.pos.x - catX) < catHalfW)
        top = std::min(top, p.pos.y - p.radius);
    }
    float targetY = top - 22.f;
    catY += (targetY - catY) * 0.1f;   // sube suave

        window.clear(sf::Color(20, 20, 30));
        for (const auto& p : particles) {
            sf::CircleShape c(p.radius);
            c.setOrigin(p.radius, p.radius);
            c.setPosition(p.pos.x, p.pos.y);
            c.setFillColor(p.color);
            c.setOutlineThickness(1.f);
            c.setOutlineColor(sf::Color(255, 255, 255, 120));
            window.draw(c);
        // Paleta inspirada en la foto (bicolor tabby + blanco)
    const sf::Color furWhite(242, 240, 236);   // pecho, hocico y base clara
    const sf::Color tabbyBrown(118, 92, 72);   // manchas atigradas marrones
    const sf::Color tabbyDark(68, 56, 48);     // rayas / sombras oscuras
    const sf::Color noseCoral(214, 128, 108);  // detalle sutil tipo nariz

    // Cuerpo (elipse blanca con mancha atigrada encima)
    sf::CircleShape body(1.f);
    body.setOrigin(1.f, 1.f);
    body.setScale(60.f, 22.f);
    body.setPosition(catX, catY);
    body.setFillColor(furWhite);
    window.draw(body);

    sf::CircleShape bodyPatch(1.f);
    bodyPatch.setOrigin(1.f, 1.f);
    bodyPatch.setScale(34.f, 16.f);
    bodyPatch.setPosition(catX + 14.f, catY - 4.f);
    bodyPatch.setFillColor(tabbyBrown);
    window.draw(bodyPatch);

    // Cola (manchada / atigrada)
    sf::CircleShape tail(1.f);
    tail.setOrigin(1.f, 1.f);
    tail.setScale(28.f, 6.f);
    tail.setRotation(-25.f);
    tail.setPosition(catX + 62.f, catY + 6.f);
    tail.setFillColor(tabbyBrown);
    window.draw(tail);

    // Cabeza (base blanca + gorro tabby en la parte superior)
    sf::CircleShape head(17.f);
    head.setOrigin(17.f, 17.f);
    head.setPosition(catX - 48.f, catY - 6.f);
    head.setFillColor(furWhite);
    window.draw(head);

    sf::CircleShape headCap(1.f);
    headCap.setOrigin(1.f, 1.f);
    headCap.setScale(16.f, 9.f);
    headCap.setPosition(catX - 48.f, catY - 14.f);
    headCap.setFillColor(tabbyBrown);
    window.draw(headCap);

    // Orejas (triángulos tabby con interior rosado suave)
    for (int s = -1; s <= 1; s += 2) {
    sf::CircleShape ear(8.f, 3);
    ear.setOrigin(8.f, 8.f);
    ear.setPosition(catX - 48.f + s * 11.f, catY - 22.f);
    ear.setFillColor(tabbyDark);
    window.draw(ear);

    sf::CircleShape innerEar(4.f, 3);
    innerEar.setOrigin(4.f, 4.f);
    innerEar.setPosition(catX - 48.f + s * 11.f, catY - 20.f);
    innerEar.setFillColor(noseCoral);
    window.draw(innerEar);
}

    // Ojitos cerrados
    sf::RectangleShape eye(sf::Vector2f(7.f, 2.f));
    eye.setFillColor(sf::Color(40, 40, 50));
    eye.setPosition(catX - 58.f, catY - 8.f); window.draw(eye);
    eye.setPosition(catX - 45.f, catY - 8.f); window.draw(eye);
        }
        window.display();
    }
}