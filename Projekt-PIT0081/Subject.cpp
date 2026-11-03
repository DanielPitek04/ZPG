#include "Subject.h"
#include "Observer.h"
#include <algorithm>

Subject::~Subject() {}

void Subject::addObserver(Observer* observer)
{
    if (observer == nullptr)
    {
        return;
    }

    if (std::find(observers.begin(), observers.end(), observer) != observers.end())
    {
        return;
    }

    observers.push_back(observer);
    observer->notifySubject(this);
}

void Subject::removeObserver(Observer* observer)
{
    observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
}

void Subject::notifyObservers() const
{
    for (Observer* observer : observers)
    {
        if (observer != nullptr)
        {
            observer->notifySubject(this);
        }
    }
}