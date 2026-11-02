#pragma once

class Camera;
class Light;

class Observer
{
public:
    virtual ~Observer();

    virtual void updateCamera(const Camera* camera) = 0;
    virtual void updateLight(const Light* light) = 0;
};