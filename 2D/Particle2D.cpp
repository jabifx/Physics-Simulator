//
// Created by jabi on 10/31/25.
//
#include <cmath>
#include <vector>

#include "./Particle2D.h"

Particle2D::Particle2D(float _x, float _y, float _vx, float _vy, float _mass, float _radius, float _r, float _g, float _b) {
    x = _x;
    y = _y;
    vx = _vx;
    vy = _vy;
    mass = _mass;
    radius = _radius;
    color[0] = _r;
    color[1] = _g;
    color[2] = _b;
}


void Particle2D::Update(const std::vector<Particle2D>& others, const float dt) {
    const float G = 6.67430e-11f;

    float ax = 0.f, ay = 0.f;

    for (const auto& p : others) {
        if (&p == this) continue;

        float dx = p.x - x;
        float dy = p.y - y;
        float r2 = dx * dx + dy * dy + 1e-6f;
        float r = std::sqrt(r2);

        float f = G * p.mass / r2;
        ax += f * dx / r;
        ay += f * dy / r;
    }

    vx += ax * dt;
    vy += ay * dt;

    x += vx * dt;
    y += vy * dt;
}
