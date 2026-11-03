#pragma once

#include <vector>

class Observer;

class Subject
{
private:
    std::vector<Observer*> observers;

public:
    virtual ~Subject();

    void addObserver(Observer* observer);
    void removeObserver(Observer* observer);
    void notifyObservers() const;
};