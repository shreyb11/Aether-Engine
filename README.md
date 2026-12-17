# Aether Engine

A lightweight real-time rendering engine written in C++.

An ongoing exploration of graphics programming,
3D rendering, GPU optimization and engine architecture.

## Controls

| Input | Action |
|-------|--------|
| W | Move forward |
| S | Move backward |
| A | Move left |
| D | Move right |
| Esc | Close application |

## Demo

<p align="center">
  <img src="docs/Cube_Reg.png" width="48%" alt="Default camera view">
  <img src="docs/Cube_Zoomed.png" width="48%" alt="Close-up camera view">
</p>

<p align="center">
  <em>Real-time 3D rendering demonstrating perspective projection, vertex colour interpolation, depth testing and interactive camera movement.</em>
</p>

## Technology Stack

| Technology | Purpose |
|------------|---------|
| C++17 | Core engine development |
| OpenGL 3.3 | Graphics rendering API |
| GLSL | Programmable GPU shaders |
| GLFW | Window management and input |
| GLAD | OpenGL function loading |
| GLM | Vector and matrix mathematics |
| CMake | Build configuration |
| vcpkg | Dependency management |

## Development Status

**Actively under development | December 2026 - Present**

- [x] C++ and CMake project setup
- [x] OpenGL initialization
- [x] Programmable vertex and fragment shaders
- [x] Shader compilation, linking and error handling
- [x] Vertex buffers and geometry rendering
- [x] Per-vertex attributes and colour interpolation
- [x] Indexed geometry and vertex reuse
- [x] 3D geometry and depth testing
- [x] Model, view and projection transformations
- [x] Perspective projection and shader uniforms
- [x] Frame-rate-independent animation
- [x] Responsive viewport and projection
- [x] Interactive camera system
- [ ] Dynamic lighting and shadows
- [ ] GPU optimization and benchmarking


## References

- https://dev.to/trish-xd/a-step-by-step-guide-to-creating-a-3d-rendering-engine-using-c-and-opengl-1e7n
- https://www.scratchapixel.com/
- https://learnopengl.com/Getting-started/Hello-Triangle