/**
 * @file main.cpp
 *
 * @brief Main function
 *
 * @author PIT0081
  **/
#include "Application.h"

int main(void) 
{
    Application* app = new Application();
    app->initialization();
    app->createScenes();
    app->run();

    delete app;
    return 0;
}