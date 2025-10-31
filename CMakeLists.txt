cmake_minimum_required(VERSION 4.0)
project(PhysicsSimulator)

set(CMAKE_CXX_STANDARD 20)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(GLEW REQUIRED)

add_executable(PhysicsSimulator main.cpp 2D/Particle2D.cpp 2D/Particle2D.h)

target_link_libraries(PhysicsSimulator PRIVATE OpenGL::GL glfw GLEW::GLEW)