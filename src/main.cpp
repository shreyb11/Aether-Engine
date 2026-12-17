#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

const char* vertexShaderSource = R"(
    #version 330 core

    layout (location = 0) in vec3 aPos;
    layout (location = 1) in vec3 aColor;

    out vec3 vertexColor;

    uniform mat4 model;
    uniform mat4 view;
    uniform mat4 projection;

    void main()
    {
        gl_Position = projection * view * model * vec4(aPos, 1.0);;
        vertexColor = aColor;
    }
)";

const char* fragmentShaderSource = R"(
    #version 330 core

    in vec3 vertexColor;

    out vec4 FragColor;

    void main()
    {
        FragColor = vec4(vertexColor, 1.0);
    }
)";

unsigned int compileShader(unsigned int type,
                           const char* source)
{
    unsigned int shader = glCreateShader(type);

    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    // Check for compilation errors
    int success;
    char infoLog[1024];

    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
        std::cerr << "Shader compilation failed:\n"
                  << infoLog << "\n";

        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

unsigned int createShaderProgram()
{
    unsigned int vertexShader =
        compileShader(GL_VERTEX_SHADER, vertexShaderSource);

    unsigned int fragmentShader =
        compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);

    // Stop if either shader failed to compile
    if (!vertexShader || !fragmentShader)
    {
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        return 0;
    }

    // Create and link the program
    unsigned int program = glCreateProgram();

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    // Check for linking errors
    int success;
    char infoLog[1024];

    glGetProgramiv(program, GL_LINK_STATUS, &success);

    // Individual shader objects are no longer needed
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    if (!success)
    {
        glGetProgramInfoLog(program, 1024, nullptr, infoLog);
        std::cerr << "Shader linking failed:\n"
                  << infoLog << "\n";

        glDeleteProgram(program);
        return 0;
    }

    return program;
}

// Update viewport whenever the window is resized
void framebufferSizeCallback(GLFWwindow* window,
                             int width, int height)
{
    glViewport(0, 0, width, height);
}

// Camera configuration
glm::vec3 cameraPos   = glm::vec3(0.0f, 0.0f, 3.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp    = glm::vec3(0.0f, 1.0f, 0.0f);

// Frame timing
float deltaTime = 0.0f;
float lastFrame = 0.0f;

void processInput(GLFWwindow* window)
{
    float cameraSpeed = 2.5f * deltaTime;

    // Close application
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // Forward
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cameraPos += cameraSpeed * cameraFront;

    // Backward
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cameraPos -= cameraSpeed * cameraFront;

    // Calculate right direction
    glm::vec3 cameraRight = glm::normalize(
        glm::cross(cameraFront, cameraUp)
    );

    // Left
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPos -= cameraRight * cameraSpeed;

    // Right
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPos += cameraRight * cameraSpeed;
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
            
    unsigned int shaderProgram = createShaderProgram();

    if (!shaderProgram)
    {
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    std::cout << "Shader program created successfully\n";

    // Cube vertex positions and RGB colours
    float vertices[] = {
        // Position             // Colour (R, G, B)

        // Front face vertices
       -0.5f, -0.5f,  0.5f,    1.0f, 0.0f, 0.0f,
        0.5f, -0.5f,  0.5f,    0.0f, 1.0f, 0.0f,
        0.5f,  0.5f,  0.5f,    0.0f, 0.0f, 1.0f,
       -0.5f,  0.5f,  0.5f,    1.0f, 1.0f, 0.0f,

        // Back face vertices
       -0.5f, -0.5f, -0.5f,    1.0f, 0.0f, 1.0f,
        0.5f, -0.5f, -0.5f,    0.0f, 1.0f, 1.0f,
        0.5f,  0.5f, -0.5f,    1.0f, 1.0f, 1.0f,
       -0.5f,  0.5f, -0.5f,    0.3f, 0.3f, 0.3f
    };

    unsigned int indices[] = {
        0, 1, 2,  2, 3, 0,  // Front
        5, 4, 7,  7, 6, 5,  // Back
        4, 0, 3,  3, 7, 4,  // Left
        1, 5, 6,  6, 2, 1,  // Right
        3, 2, 6,  6, 7, 3,  // Top
        4, 5, 1,  1, 0, 4   // Bottom
    };

    unsigned int VAO, VBO, EBO;

    // Generate objects
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    // Bind the VAO and VBO
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    // Upload vertex data
    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(vertices),
        vertices,
        GL_STATIC_DRAW
    );

    // Bind and upload index data
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        sizeof(indices),
        indices,
        GL_STATIC_DRAW
    );

    // Position attribute
    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        6 * sizeof(float),
        (void*)0
    );

    glEnableVertexAttribArray(0);

    // Color attribute
    glVertexAttribPointer(
        1,
        3,
        GL_FLOAT,
        GL_FALSE,
        6 * sizeof(float),
        (void*)(3 * sizeof(float))
    );

    glEnableVertexAttribArray(1);

    // Unbind objects
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    glEnable(GL_DEPTH_TEST);

    int modelLoc = glGetUniformLocation(shaderProgram, "model");
    int viewLoc = glGetUniformLocation(shaderProgram, "view");
    int projectionLoc = glGetUniformLocation(shaderProgram, "projection");

    lastFrame = static_cast<float>(glfwGetTime());

    // 6. Main rendering loop
    while (!glfwWindowShouldClose(window))
    {
        
    // Calculate time between frames
    float currentFrame = static_cast<float>(glfwGetTime());

    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;

    // Process keyboard input
    processInput(window);

        // Clear the screen
        glClearColor(0.05f, 0.08f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Time-based model rotation
        float time = static_cast<float>(glfwGetTime());

        glm::mat4 model = glm::mat4(1.0f);

        model = glm::rotate(
            model,
            time * glm::radians(45.0f),
            glm::vec3(1.0f, 1.0f, 0.0f)
        );

        // Get current framebuffer dimensions
        glfwGetFramebufferSize(window, &width, &height);

        // Avoid division by zero when minimized
        if (width == 0 || height == 0)
        {
            glfwPollEvents();
            continue;
        }

        // Calculate current aspect ratio
        float aspectRatio =
            static_cast<float>(width) /
            static_cast<float>(height);

        // Responsive projection matrix
        glm::mat4 projection = glm::perspective(
            glm::radians(45.0f),
            aspectRatio,
            0.1f,
            100.0f
        );

        // Calculate camera view matrix
        glm::mat4 view = glm::lookAt(
            cameraPos,
            cameraPos + cameraFront,
            cameraUp
        );

        // Activate shader program
        glUseProgram(shaderProgram);

        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

        // Select geometry
        glBindVertexArray(VAO);

        // Draw shape
        glDrawElements(
            GL_TRIANGLES,
            sizeof(indices) / sizeof(indices[0]),
            GL_UNSIGNED_INT,
            nullptr
        );

        // Display the completed frame
        glfwSwapBuffers(window);

        // Process keyboard and mouse events
        glfwPollEvents();
    }

    // 7. Clean up resources
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteProgram(shaderProgram);

    // clean up window
    glfwDestroyWindow(window);
    glfwTerminate();


    return 0;
}