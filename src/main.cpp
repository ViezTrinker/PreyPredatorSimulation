/**
 * @file main.cpp
 * @brief Application entry point that creates and runs the prey/predator simulation.
 */

#include "simulation_app.h"

#include "simulation_config.h"

int main(void)
{
    Sim::SimulationApp app;
    if (app.Construct(Sim::AppWidth, Sim::AppHeight, 1, 1, false, true))
    {
        app.Start();
    }
    return 0;
}
