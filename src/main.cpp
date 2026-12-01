#define STB_IMAGE_IMPLEMENTATION
#define GLM_ENABLE_EXPERIMENTAL
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <iostream>
#include <renderer.h>
#include <resource_manager.h>
#include <model.h>
#include <camera.h>
#include <light.h>
#include <input_handler.h>
#include <skybox.h>
#include <sg_root.h>
#include <gallery.h>
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// camera
Camera camera{};
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

// Copied from Joey De Vraies tutorial
void mouse_callback(GLFWwindow *window, double xposIn, double yposIn)
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // reversed since y-coordinates go from bottom to top

    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}

int main()
{
    // Window init Stolen from Joey De Vraies tutorial
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    // glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    std::cout
        << "GLFW initialized successfully." << std::endl;

    GLFWwindow *window = glfwCreateWindow(800, 600, "LearnOpenGL", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
    glDisable(GL_CULL_FACE);
    glEnable(GL_DEPTH_TEST);

    /*-------------RESOURCE LOADING-------------*/
    ResourceManager resourceManager("assets/");
    const Material *material = resourceManager.getMaterial("lightingTest");
    const Mesh *cube(resourceManager.getMesh("cube"));
    const Mesh *sphere(resourceManager.getMesh("sphere"));
    const Mesh *plane(resourceManager.getMesh("plane"));
    Renderer renderer;

    InputHandler input_handler(window);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(window, mouse_callback);

    // Test Models and light
    const Model model(sphere, material, glm::mat4(2.0f));
    const Model floor(plane, material, glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -4.0f, 0.0f)), glm::vec3(30.0f, 1.0f, 30.0f)));

    //  Light and renderer setup
    std::vector<Light> lights = {Light(glm::vec3(0.0f, 5.0f, 5.0f), glm::vec3(1.0f, 0.0f, 1.0f), LightType::POINT, glm::vec3(1.0f, -0.007f, -0.0017f)),
                                 Light(glm::vec3(0.0f, 5.0f, -5.0f), glm::vec3(0.0f, 1.0f, 1.0f), LightType::SPOT, glm::vec3(1.0f, -0.007f, -0.0017f), glm::vec3(-1.0f), glm::cos(glm::radians(12.5f)), glm::cos(glm::radians(17.5f))),
                                 Light(glm::vec3(5.0f, 5.0f, 0.0f), glm::vec3(0.5f), LightType::DIRECTIONAL, glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(1.0f, -1.0f, 0.0f))};

    /*-------------SCENE GRAPH SETUP-------------*/
    SGRoot root(new SGNode("Root Node"));
    for (Light &light : lights)
    {
        root.rootNode->addChild(new SGLightNode(light));
    }
    // Skybox setup
    const Shader *skyboxShader = resourceManager.getShader("skybox");
    const Texture *dayTexture = resourceManager.getTexture("Day");
    Skybox skybox(resourceManager.getMesh("plane"), skyboxShader, dayTexture, "Skybox", 100.0f);
    root.rootNode->addChild(&skybox);
    // Gallery Setup
    Gallery gallery(resourceManager, "Gallery");
    root.rootNode->addChild(&gallery);
    // Finding phone
    Phone *phone = static_cast<Phone *>(gallery.findNodeByName("Phone"));
    SGTransformNode *phoneTrans = static_cast<SGTransformNode *>(gallery.findNodeByName("Phone Transform"));

    // Render loop
    while (!glfwWindowShouldClose(window))
    {
        /* -------------PROCESSING and animation--------------*/
        deltaTime = glfwGetTime() - lastFrame;
        lastFrame = glfwGetTime();

        float distanceFromCamera = glm::length(camera.position - phoneTrans->getPosition());
        phone->isOn = distanceFromCamera < 10.0f;
        phone->animate(deltaTime);

        // Camera
        input_handler.processInput();
        float targetFov = glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS ? glm::radians(15.0f) : glm::radians(45.0f);
        if (camera.getFov() != targetFov)
        {
            camera.setFov(targetFov);
        }
        camera.update(input_handler.getChange());
        skybox.position = camera.position;

        // Robot

        /*-------------RENDERING--------------*/
        // Clear
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glClear(GL_DEPTH_BUFFER_BIT);

        // renderer.renderModel(model, lights, camera);
        renderer.renderModel(floor, lights, camera); // Test
        root.traverse();
        renderer.renderModels(root.models, root.lights, camera); // Change lights to root lights when checked

        // FInalize
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwTerminate();
    std::cout << "GLFW window created successfully." << std::endl;
    return 0;
}