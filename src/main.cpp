#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

// Update viewport whenever the window is resized
void framebufferSizeCallback(GLFWwindow* window,
                             int width, int height)
{
    glViewport(0, 0, width, height);
}

int main()
{
    // 1. Initialize GLFW
    if (!glfwInit())
    {
        std::cerr << "GLFW initialization failed\n";
        return -1;
    }

    // 2. Request OpenGL 3.3 Core Profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,
                   GLFW_OPENGL_CORE_PROFILE);

    // 3. Create a window
    GLFWwindow* window = glfwCreateWindow(
        1280, 720, "Aether Engine v0.1",
        nullptr, nullptr
    );

    if (!window)
    {
        std::cerr << "Window creation failed\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // 4. Load OpenGL functions
    if (!gladLoadGLLoader(
        (GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "GLAD initialization failed\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    // 5. Configure viewport
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);

    glfwSetFramebufferSizeCallback(
        window, framebufferSizeCallback
    );

    std::cout << "OpenGL initialized successfully\n";
    std::cout << "GPU: " << glGetString(GL_RENDERER)
              << "\n";
    std::cout << "OpenGL version: "
              << glGetString(GL_VERSION) << "\n";

    // 6. Main rendering loop
    while (!glfwWindowShouldClose(window))
    {
        // Close window when Escape is pressed
        if (glfwGetKey(window, GLFW_KEY_ESCAPE)
            == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(window, true);
        }

        // Clear the screen
        glClearColor(0.05f, 0.08f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Display the completed frame
        glfwSwapBuffers(window);

        // Process keyboard and mouse events
        glfwPollEvents();
    }

    // 7. Clean up resources
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}