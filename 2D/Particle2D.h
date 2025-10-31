//
// Created by jabi on 10/31/25.
//
#pragma once

#include <vector>

#ifndef UNTITLED_PARTICLE_H
#define UNTITLED_PARTICLE_H

class Particle2D {
public:
    float x, y;
    float vx, vy;
    float mass;
    float radius;
    float color[3];

    Particle2D(float x, float y, float vx, float vy, float mass, float radius, float r, float g, float b);

    void Update(const std::vector<Particle2D>&, float dt);
};

#endif //UNTITLED_PARTICLE_H