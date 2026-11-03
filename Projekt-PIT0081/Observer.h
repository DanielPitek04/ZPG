#pragma once

class Subject;

class Observer
{
public:
    virtual ~Observer();

    virtual void notifySubject(const Subject* subject) = 0;
};