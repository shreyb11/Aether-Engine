cmake_minimum_required(VERSION 3.20)

project(Aether VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find external libraries
find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)

# Create executable
add_executable(Aether src/main.cpp)

# Link graphics libraries
target_link_libraries(Aether PRIVATE
    glfw
    glad::glad
    glm::glm
)