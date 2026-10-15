#ifndef OBSERVER_H
#define OBSERVER_H

class Camera;

class Observer
{
public:
    virtual ~Observer();
    virtual void updateCamera(const Camera* camera) = 0;
};

#endif