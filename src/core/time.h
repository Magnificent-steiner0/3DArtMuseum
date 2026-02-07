#ifndef TIME_H
#define TIME_H

class Time
{
public:
    static float deltaTime;
    static float lastFrame;

    static void update(float currentFrame)
    {
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
    }

    static float getDeltaTime()
    {
        return deltaTime;
    }
};

float Time::deltaTime = 0.0f;
float Time::lastFrame = 0.0f;

#endif
