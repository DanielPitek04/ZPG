#ifndef LIGHT_OBSERVER_H
#define LIGHT_OBSERVER_H

class Light;

class LightObserver
{
public:
    virtual ~LightObserver();
    virtual void updateLight(const Light* light) = 0;
};

#endif