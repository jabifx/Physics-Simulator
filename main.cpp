#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <chrono>
#include <cmath>

#include "2D/Particle2D.h"

int main() {
    if (!glfwInit()) return -1;

    GLFWwindow* window = glfwCreateWindow(800, 600, "PhysicsSimulator", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    glewInit();

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    std::vector<Particle2D> particles;

    const float SPACE_SCALE = 1.0f / 1.0e9f;   // 1 unidad en pantalla = 1e9 metros
    const float TIME_SCALE  = 100000.0f;       // Acelera el tiempo 100,000x

    Particle2D sol(0.0f, 0.0f, 0.0f, 0.0f, 1.989e30f, 6.9634e8f, 1.0f, 1.0f, 0.0f);
    Particle2D mercurio(5.791e10f, 0.0f, 0.0f, 47870.0f, 3.301e23f, 2.4397e6f, 0.5f, 0.5f, 0.5f);
    Particle2D venus(1.082e11f, 0.0f, 0.0f, 35020.0f, 4.867e24f, 6.0518e6f, 1.0f, 0.7f, 0.0f);
    Particle2D tierra(1.496e11f, 0.0f, 0.0f, 29780.0f, 5.972e24f, 6.371e6f, 0.0f, 0.0f, 1.0f);
    Particle2D marte(2.279e11f, 0.0f, 0.0f, 24130.0f, 6.417e23f, 3.3895e6f, 1.0f, 0.0f, 0.0f);
    Particle2D jupiter(7.785e11f, 0.0f, 0.0f, 13070.0f, 1.898e27f, 6.9911e7f, 1.0f, 0.5f, 0.0f);
    Particle2D saturno(1.433e12f, 0.0f, 0.0f, 9690.0f, 5.683e26f, 5.8232e7f, 1.0f, 1.0f, 0.5f);
    Particle2D urano(2.872e12f, 0.0f, 0.0f, 6810.0f, 8.681e25f, 2.5362e7f, 0.5f, 1.0f, 1.0f);
    Particle2D neptuno(4.495e12f, 0.0f, 0.0f, 5430.0f, 1.024e26f, 2.4622e7f, 0.0f, 0.0f, 0.5f);

    particles.push_back(sol);
    particles.push_back(mercurio);
    particles.push_back(venus);
    particles.push_back(tierra);
    particles.push_back(marte);

    auto lastTime = std::chrono::high_resolution_clock::now();

    while (!glfwWindowShouldClose(window)) {
        auto currentTime = std::chrono::high_resolution_clock::now();
        std::chrono::duration<float> elapsed = currentTime - lastTime;
        const float dt = elapsed.count() * TIME_SCALE;
        lastTime = currentTime;

        float world_min_x = -200.f, world_max_x = 200.f;
        float world_min_y = -200.f, world_max_y = 200.f;

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        for (auto &p : particles) {
            p.Update(particles, dt);

            // Escalar coordenadas físicas → visuales
            const float scaled_x = p.x * SPACE_SCALE;
            const float scaled_y = p.y * SPACE_SCALE;

            // Convertir al rango de OpenGL (-1 a 1)
            const float screen_x = 2.f * (scaled_x - world_min_x) / (world_max_x - world_min_x) - 1.f;
            const float screen_y = 2.f * (scaled_y - world_min_y) / (world_max_y - world_min_y) - 1.f;

            glColor3f(p.color[0], p.color[1], p.color[2]);

            float radius_visual = std::max(2.0f, std::log10(p.radius) * 3.0f);
            glPointSize(radius_visual);

            glBegin(GL_POINTS);
            glVertex2f(screen_x, screen_y);
            glEnd();
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
