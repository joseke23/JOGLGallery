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
#include <dog.h>
#include <cloud.h>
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
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    std::cout << "OpenGL initialized successfully." << std::endl;
    /*-------------RESOURCE LOADING-------------*/
    ResourceManager resourceManager("assets/");
    const Material *material = resourceManager.getMaterial("standard");
    const Mesh *cube(resourceManager.getMesh("cube"));
    const Mesh *sphere(resourceManager.getMesh("sphere"));
    const Mesh *plane(resourceManager.getMesh("plane"));
    Renderer renderer;

    InputHandler input_handler(window);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(window, mouse_callback);

    //  Light and renderer setup
    // Will change
    std::vector<Light> lights = {Light(glm::vec3(0.0f, 5.0f, 5.0f), glm::vec3(1.0f, 1.0f, 1.0f), LightType::POINT, glm::vec3(1.0f, -0.045f, -0.0075f)),
                                 Light(glm::vec3(-5.0f, 5.0f, 0.0f), glm::vec3(0.2f), LightType::DIRECTIONAL, glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(-1.0f, -1.0f, -0.2f))};

    /*-------------SCENE GRAPH SETUP-------------*/
    SGRoot root(new SGNode("Root Node"));

    // Skybox setup

    const Shader *skyboxShader = resourceManager.getShader("skybox");
    const Texture *dayTexture = resourceManager.getTexture("Day");
    const Texture *nightTexture = resourceManager.getTexture("Night");
    const Texture *dawnTexture = resourceManager.getTexture("Dawn");

    Skybox skybox(resourceManager.getMesh("plane"), skyboxShader, dayTexture, "Skybox", 200.0f);
    SGTransformNode *skyboxTransform = new SGTransformNode(glm::mat4(1.0f), "Skybox Transform");
    SGTransformNode *skyboxPosTrans = new SGTransformNode(glm::mat4(1.0f), "Skybox Position Transform");
    root.rootNode->addChild(skyboxPosTrans);
    skyboxPosTrans->addChild(skyboxTransform);
    skyboxTransform->addChild(&skybox);
    SGLightNode *sun = new SGLightNode(Light(glm::vec3(5.0f, 5.0f, 0.0f), glm::vec3(0.8f), LightType::DIRECTIONAL, glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.1f, -1.0f, -1.0f)));
    skyboxTransform->addChild(sun);
    // Outside World Setup
    SGModelNode *ground = new SGModelNode(Model(resourceManager.getMesh("plane"), resourceManager.getMaterial("grassOutdoor"),
                                                glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -6.0f, -50.0f)), glm::vec3(100.0f, 1.0f, 50.0f))),
                                          "Ground");

    SGModelNode *hill = new SGModelNode(Model(resourceManager.getMesh("plane"), resourceManager.getMaterial("hill"),
                                              glm::scale(glm::translate(glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f)), glm::vec3(0.0f, 70.0f, 10.0f)), glm::vec3(100.0f, 50.0f, 50.0f)), true),
                                        "Hill");
    root.rootNode->addChild(ground);
    root.rootNode->addChild(hill);
    Dog *dog = new Dog(resourceManager, "Dog");
    root.rootNode->addChild(dog);
    for (int i = 0; i < 10; i++)
    {
        root.rootNode->addChild(new Cloud(resourceManager, "Cloud " + std::to_string(i)));
    }
    // Gallery Setup
    SGTransformNode *galleryTransform = new SGTransformNode(glm::mat4(1.0f), "Gallery Transform");
    galleryTransform->translate(glm::vec3(0.0f, 0.0f, -20.0f));
    Gallery gallery(resourceManager, "Gallery");
    root.rootNode->addChild(galleryTransform);
    galleryTransform->addChild(&gallery);

    for (Light &light : lights)
    {
        gallery.addChild(new SGLightNode(light));
    }
    // Finding phone
    Phone *phone = static_cast<Phone *>(root.findNodeByName("Phone"));
    SGTransformNode *phoneTrans = static_cast<SGTransformNode *>(root.findNodeByName("Phone Transform"));
    // Finding sculpture
    Sculpture *sculpture = static_cast<Sculpture *>(root.findNodeByName("Sculpture"));
    // Robot
    Robot *robot = static_cast<Robot *>(root.findNodeByName("Robot"));
    float robotAnimationTime = 0.0f;
    bool robotOn = true;
    root.traverse();
    // robot->goTo(glm::vec2(0.0f, -5.0f));
    int robotState = 0;

    // Render loop
    glfwSwapInterval(0); // Just for fun
    std::cout << "Starting render loop" << std::endl;
    while (!glfwWindowShouldClose(window))
    {
        /* -------------PROCESSING and animation--------------*/
        deltaTime = glfwGetTime() - lastFrame;
        // std::cout << "\rFPS: " << 1.0 / deltaTime << "    " << std::flush;
        lastFrame = glfwGetTime();

        float distanceFromCamera = glm::length(robot->getPosition() - phoneTrans->getPosition());
        // std::cout << distanceFromCamera << std::endl;
        // std::cout << "Camera Position: " << camera.position.x << ", " << camera.position.y << ", " << camera.position.z << std::endl;
        // std::cout << "Phone Position: " << phoneTrans->getPosition().x << ", " << phoneTrans->getPosition().y << ", " << phoneTrans->getPosition().z << std::endl;
        phone->isOn = distanceFromCamera < 10.0f;
        phone->animate(deltaTime);
        std::cout << "camera position: " << camera.position.x << ", " << camera.position.y << ", " << camera.position.z << std::endl;
        // sculpture
        sculpture->animate(deltaTime, glfwGetTime());
        if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS)
        {
            sculpture->discoMode = true;
        }
        else if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS)
        {
            sculpture->discoMode = false;
        }
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        {
            sculpture->intensity += deltaTime;
            if (sculpture->intensity > 1.0f)
            {
                sculpture->intensity = 1.0f;
            }
        }
        else if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        {
            sculpture->intensity -= deltaTime;
            if (sculpture->intensity < 0.0f)
            {
                sculpture->intensity = 0.0f;
            }
        }
        if (glm::length(sculpture->getPosition() - robot->getPosition()) < 10.0f)
        {
            sculpture->setTexture(1);
        }
        else
        {
            sculpture->setTexture(0);
        }
        // Camera
        input_handler.processInput();
        float targetFov = glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS ? glm::radians(15.0f) : glm::radians(45.0f);
        if (camera.getFov() != targetFov)
        {
            camera.setFov(targetFov);
        }
        camera.update(input_handler.getChange());
        skyboxPosTrans->transform = glm::translate(glm::mat4(1.0f), camera.position);

        // Robot
        if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS)
        {
            robotOn = false;
        }
        else if (glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS)
        {
            robotOn = true;
        }
        if (robotOn)
        {
            robotAnimationTime += deltaTime;
            robot->animate(deltaTime, robotAnimationTime);
            // Timecoding
            switch (robotState)
            {
            case 0: // start to phone
                robot->goTo(glm::vec2(-8.0f, -25.0f));
                robot->lookAt(phoneTrans->getPosition());
                std::cout << "Robot going to phone" << std::endl;
                robotState = 1;
                break;

            case 1:
                if (robot->isStatic())
                {
                    robotState = 2;
                    robotAnimationTime = 0.0f;
                    robot->lookAt(phoneTrans->getPosition());
                    robot->setState(RobotState::reactPhone);
                    std::cout << "Robot looking at phone" << std::endl;
                }
                break;
            case 2:

                if (robot->getState() == RobotState::neutral)
                {
                    bool test = robot->goTo(glm::vec2(0.0f, -30.0f));
                    if (test)
                    {
                        std::cout << "Robot Failed to go to window" << std::endl;
                    }
                    std::cout << "Robot going to window" << std::endl;
                    robotState = 3;
                }
                break;
            case 3: // window to statue
                if (robot->isStatic())
                {
                    robot->lookAt(glm::vec3(0.0f, 0.0f, -50.0f));
                    robotState = 4;
                    robotAnimationTime = 0.0f;
                    robot->setState(RobotState::reactWindow);
                    std::cout << "Robot looking at window" << std::endl;
                }
                break;
            case 4: // window to statue
                if (robot->getState() == RobotState::neutral)
                {
                    bool test = robot->goTo(glm::vec2(10.0f, -25.0f));
                    if (test)
                    {
                        std::cout << "Robot Failed to go to statue" << std::endl;
                    }
                    robotAnimationTime = 0.0f;
                    std::cout << "Robot going to statue" << std::endl;
                    robotState = 5;
                }
                break;
            case 5:
                if (robot->isStatic())
                {
                    robot->lookAt(sculpture->getPosition());
                    robotState = 6;
                    robotAnimationTime = 0.0f;
                    robot->setState(RobotState::reactSculpture);
                    std::cout << "Robot looking at statue" << std::endl;
                }
                break;
            case 6: // statue to random

                if (robot->getState() == RobotState::neutral)
                {
                    bool test = robot->goTo(glm::vec2(10.0f, -15.0f)); // CHANGE WITH STATUS
                    if (test)
                    {
                        std::cout << "Robot Failed to go to random" << std::endl;
                    }
                    std::cout << "Robot going to random" << std::endl;
                    robotState = 7;
                }
                break;
            case 7:
                if (robot->isStatic())
                {

                    robotAnimationTime = 0.0f;
                    std::cout << "Robot at random" << std::endl;
                    bool test = robot->goTo(glm::vec2(0.0f, -10.0f));
                    if (test)
                    {
                        std::cout << "Robot Failed to go to center" << std::endl;
                    }

                    robotState = 8;
                }
                break;
            case 8: // random to center
                if (robot->isStatic())
                {
                    robot->setState(RobotState::pause);
                    std::cout << "Robot pausing" << std::endl;
                    robotState = 9;
                }
                break;
            case 9:
                if (robot->getState() == RobotState::neutral)
                {
                    robotState = 0;
                    robot->setPosition(glm::vec3(-10.0f, -4.5f, 10.0f)); // CHANGE WITH START
                    std::cout << "Robot reset" << std::endl;
                }
                break;
            }
        }

        // std::cout << "Robot Position: " << robot->getPosition().x << ", " << robot->getPosition().y << ", " << robot->getPosition().z << " ";

        // Outside
        dog->animate(deltaTime, glfwGetTime());
        for (int i = 0; i < 10; i++)
        {
            Cloud *cloud = static_cast<Cloud *>(root.findNodeByName("Cloud " + std::to_string(i)));
            cloud->animate(deltaTime, glfwGetTime());
        }
        if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
        {
            skybox.changeTex(dayTexture);
            sun->light.color = glm::vec3(0.8f);
            skyboxTransform->transform = glm::mat4(1.0f);
        }
        else if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
        {
            skybox.changeTex(nightTexture);
            sun->light.color = glm::vec3(0.2f);
            skyboxTransform->transform = glm::mat4(1.0f);
        }
        else if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS)
        {
            skybox.changeTex(dawnTexture);
            sun->light.color = glm::vec3(1.0f, 0.5f, 0.2f);

            skyboxTransform->transform = glm::rotate(glm::mat4(1.0f), glm::radians(180.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        }
        /*-------------RENDERING--------------*/
        // Clear
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glClear(GL_DEPTH_BUFFER_BIT);

        root.traverse();
        renderer.renderModels(root.models, root.lights, camera); // Change lights to root lights when checked

        // FInalize
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwTerminate();
    return 0;
}
