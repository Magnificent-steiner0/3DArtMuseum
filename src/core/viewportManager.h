#ifndef VIEWPORTMANAGER_H
#define VIEWPORTMANAGER_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "camera.h"
#include "../scene/scene.h"
#include "../core/shader.h"

enum ViewportMode
{
    SINGLE_VIEW,
    QUAD_VIEW
};

enum ViewportType
{
    ISOMETRIC,
    TOP,
    FRONT,
    INSIDE
};

struct ViewportCamera
{
    glm::vec3 position;
    glm::vec3 target;
    glm::vec3 up;
    glm::vec3 basePosition;
    glm::vec3 baseTarget;
    float zoom;
    float distance;
    float yaw;
    float pitch;
    ViewportType type;

    ViewportCamera(ViewportType t = INSIDE)
        : type(t), zoom(45.0f), distance(120.0f), yaw(0.0f), pitch(0.0f)
    {
        updateCamera();
        basePosition = position;
        baseTarget = target;
    }

    void updateCamera()
    {
        switch (type)
        {
        case ISOMETRIC:
            yaw = 45.0f;
            pitch = 30.0f;
            distance = 120.0f;
            up = glm::vec3(0.0f, 1.0f, 0.0f);
            zoom = 45.0f;
            break;

        case TOP:
            yaw = 0.0f;
            pitch = 89.0f;
            distance = 120.0f;
            up = glm::vec3(0.0f, 0.0f, -1.0f);
            zoom = 45.0f;
            break;

        case FRONT:
            yaw = 0.0f;
            pitch = 0.0f;
            distance = 120.0f;
            up = glm::vec3(0.0f, 1.0f, 0.0f);
            zoom = 45.0f;
            break;

        case INSIDE:
            position = glm::vec3(0.0f, 2.0f, 20.0f);
            target = glm::vec3(0.0f, 2.0f, 19.0f);
            up = glm::vec3(0.0f, 1.0f, 0.0f);
            zoom = 45.0f;
            break;
        }
    }

    void updatePositionFromAngles()
    {
        float yawRad = glm::radians(yaw);
        float pitchRad = glm::radians(pitch);
        
        position.x = target.x + distance * cos(pitchRad) * sin(yawRad);
        position.y = target.y + distance * sin(pitchRad);
        position.z = target.z + distance * cos(pitchRad) * cos(yawRad);
    }

    void updateTarget(const glm::vec3& cameraPosition)
    {
        if (type != INSIDE)
        {
            target = cameraPosition;
            updatePositionFromAngles();
        }
    }

    void pan(float deltaX, float deltaY)
    {
        glm::vec3 forward = glm::normalize(target - position);
        glm::vec3 right = glm::normalize(glm::cross(forward, up));
        glm::vec3 actualUp = glm::cross(right, forward);
        
        float panSpeed = distance * 0.001f;
        glm::vec3 offset = right * deltaX * panSpeed + actualUp * deltaY * panSpeed;
        
        position += offset;
        target += offset;
    }

    void rotate(float deltaYaw, float deltaPitch)
    {
        yaw += deltaYaw * 0.1f;
        pitch += deltaPitch * 0.1f;
        
        pitch = glm::clamp(pitch, -89.0f, 89.0f);
        
        updatePositionFromAngles();
    }

    void zoom_camera(float delta)
    {
        if (type == INSIDE)
        {
            distance -= delta * 2.0f;
            distance = glm::clamp(distance, 1.0f, 200.0f);
        }
        else
        {
            zoom += delta * 2.0f;
            zoom = glm::clamp(zoom, 10.0f, 200.0f);
        }
        updatePositionFromAngles();
    }

    glm::mat4 getViewMatrix() const
    {
        return glm::lookAt(position, target, up);
    }

    glm::mat4 getProjectionMatrix(float aspectRatio) const
    {
        if (type == INSIDE)
        {
            return glm::perspective(glm::radians(zoom), aspectRatio, 0.1f, 3000.0f);
        }

        float halfHeight = zoom;
        float halfWidth = halfHeight * aspectRatio;
        return glm::ortho(-halfWidth, halfWidth, -halfHeight, halfHeight, -3000.0f, 3000.0f);
    }
};

class ViewportManager
{
public:
    ViewportMode currentMode;
    Camera* mainCamera;
    ViewportCamera viewportCameras[4];
    int screenWidth;
    int screenHeight;
    int activeViewport;
    bool mousePressed;
    double lastMouseX;
    double lastMouseY;

    ViewportManager(Camera* camera, int width, int height)
        : mainCamera(camera), screenWidth(width), screenHeight(height), 
          currentMode(SINGLE_VIEW), activeViewport(-1), mousePressed(false),
          lastMouseX(0.0), lastMouseY(0.0)
    {
        viewportCameras[0] = ViewportCamera(ISOMETRIC);
        viewportCameras[1] = ViewportCamera(TOP);
        viewportCameras[2] = ViewportCamera(FRONT);
        viewportCameras[3] = ViewportCamera(INSIDE);
    }

    void toggleMode()
    {
        currentMode = (currentMode == SINGLE_VIEW) ? QUAD_VIEW : SINGLE_VIEW;
    }

    void updateScreenSize(int width, int height)
    {
        screenWidth = width;
        screenHeight = height;
    }

    void handleMouseButton(int button, int action, double xpos, double ypos)
    {
        if (currentMode != QUAD_VIEW) return;

        if (button == 0)
        {
            if (action == 1)
            {
                mousePressed = true;
                lastMouseX = xpos;
                lastMouseY = ypos;
                activeViewport = getViewportAtPosition(xpos, ypos);
            }
            else if (action == 0)
            {
                mousePressed = false;
                activeViewport = -1;
            }
        }
    }

    void handleMouseMove(double xpos, double ypos)
    {
        if (currentMode != QUAD_VIEW || !mousePressed || activeViewport < 0)
            return;

        double deltaX = xpos - lastMouseX;
        double deltaY = ypos - lastMouseY;

        if (activeViewport < 3)
        {
            viewportCameras[activeViewport].pan(static_cast<float>(-deltaX), static_cast<float>(deltaY));
        }

        lastMouseX = xpos;
        lastMouseY = ypos;
    }

    void handleMouseScroll(double yoffset)
    {
        if (currentMode != QUAD_VIEW) return;

        for (int i = 0; i < 3; i++)
        {
            viewportCameras[i].zoom_camera(static_cast<float>(-yoffset));
        }
    }

    void handleKeyPress(int key)
    {
        if (currentMode != QUAD_VIEW) return;

        float panSpeed = 5.0f;

        for (int i = 0; i < 3; i++)
        {
            if (key == 265)
                viewportCameras[i].pan(0, panSpeed);
            else if (key == 264)
                viewportCameras[i].pan(0, -panSpeed);
            else if (key == 263)
                viewportCameras[i].pan(-panSpeed, 0);
            else if (key == 262)
                viewportCameras[i].pan(panSpeed, 0);
        }
    }

    int getViewportAtPosition(double xpos, double ypos) const
    {
        int halfWidth = screenWidth / 2;
        int halfHeight = screenHeight / 2;

        int adjustedY = screenHeight - static_cast<int>(ypos);

        if (adjustedY >= halfHeight)
        {
            if (xpos < halfWidth)
                return 0;
            else
                return 1;
        }
        else
        {
            if (xpos < halfWidth)
                return 2;
            else
                return 3;
        }
    }

    void renderScene(Scene& scene, Shader& shader)
    {
        if (currentMode == SINGLE_VIEW)
        {
            renderSingleView(scene, shader);
        }
        else
        {
            renderQuadView(scene, shader);
        }
    }

private:
    void renderSingleView(Scene& scene, Shader& shader)
    {
        glViewport(0, 0, screenWidth, screenHeight);
        float aspectRatio = static_cast<float>(screenWidth) / static_cast<float>(screenHeight);
        scene.render(shader, aspectRatio);
    }

    void renderQuadView(Scene& scene, Shader& shader)
    {
        int halfWidth = screenWidth / 2;
        int halfHeight = screenHeight / 2;

        struct ViewportInfo
        {
            int x, y, width, height;
            int index;
            const char* label;
        };

        ViewportInfo viewports[4] = {
            {0, halfHeight, halfWidth, halfHeight, 0, "Isometric"},
            {halfWidth, halfHeight, halfWidth, halfHeight, 1, "Top"},
            {0, 0, halfWidth, halfHeight, 2, "Front"},
            {halfWidth, 0, halfWidth, halfHeight, 3, "Inside"}
        };

        for (int i = 0; i < 4; i++)
        {
            glViewport(viewports[i].x, viewports[i].y, viewports[i].width, viewports[i].height);
            
            glEnable(GL_SCISSOR_TEST);
            glScissor(viewports[i].x, viewports[i].y, viewports[i].width, viewports[i].height);
            glClear(GL_DEPTH_BUFFER_BIT);
            
            renderViewport(scene, shader, viewports[i].index, 
                          static_cast<float>(viewports[i].width) / static_cast<float>(viewports[i].height));
            
            glDisable(GL_SCISSOR_TEST);
        }

        glViewport(0, 0, screenWidth, screenHeight);
    }

    void renderViewport(Scene& scene, Shader& shader, int cameraIndex, float aspectRatio)
    {
        shader.use();

        ViewportCamera& vpCam = viewportCameras[cameraIndex];
        
        if (cameraIndex == 3)
        {
            glm::mat4 view = mainCamera->GetViewMatrix();
            glm::mat4 projection = glm::perspective(glm::radians(mainCamera->Zoom), 
                                                    aspectRatio, 0.1f, 3000.0f);
            shader.setMat4("view", view);
            shader.setMat4("projection", projection);
            shader.setVec3("viewPos", mainCamera->Position);
        }
        else
        {
            vpCam.updateTarget(mainCamera->Position);
            
            glm::mat4 view = vpCam.getViewMatrix();
            glm::mat4 projection = vpCam.getProjectionMatrix(aspectRatio);
            
            shader.setMat4("view", view);
            shader.setMat4("projection", projection);
            shader.setVec3("viewPos", vpCam.position);
        }

        if (scene.lightingSystem != nullptr)
        {
            scene.lightingSystem->sendToShader(shader);
        }

        for (auto& entity : scene.entities)
        {
            entity->render(shader);
        }
    }
};

#endif
