#ifndef SIMULATION_CONFIG_H
#define SIMULATION_CONFIG_H

/**
 * @file simulation_config.h
 * @brief Global layout constants and default prey/predator simulation parameters.
 */

namespace Sim
{

    /** @brief Total application window width in pixels. */
    inline constexpr int AppWidth = 1280;

    /** @brief Total application window height in pixels. */
    inline constexpr int AppHeight = 720;

    /** @brief Width of the left-hand simulation viewport in pixels. */
    inline constexpr int SimAreaWidth = 880;

    /** @brief X coordinate where the statistics UI panel begins. */
    inline constexpr int UiX = SimAreaWidth;

    /** @brief Seconds between automatic fruit spawn batches. */
    inline constexpr float FruitSpawnInterval = 2.0f;

    /** @brief Minimum number of fruits spawned per interval. */
    inline constexpr int FruitPerSpawnMin = 1;

    /** @brief Maximum number of fruits spawned per interval. */
    inline constexpr int FruitPerSpawnMax = 5;

    /** @brief Number of fruits placed when the simulation starts or resets. */
    inline constexpr int InitialFruits = 20;

    /** @brief Maximum number of history samples retained for plots. */
    inline constexpr int HistoryCapacity = 2000;

    /** @brief Seconds between population and stat history samples. */
    inline constexpr float StatsSampleInterval = 0.5f;

    /** @brief Fixed world radius within which prey flee from predators. */
    inline constexpr float PreyFleeRadius = 45.0f;

    /**
     * @brief Tunable parameters that control prey behavior and spawning.
     */
    struct PreyConfig
    {
        /** @brief Energy required before prey can reproduce. */
        float reproductionThreshold = 120.0f;

        /** @brief Energy deducted from the parent per offspring produced. */
        float reproductionCost = 60.0f;

        /** @brief Energy assigned to newly spawned prey. */
        float startingEnergy = 100.0f;

        /** @brief Movement cost multiplier applied per unit distance traveled. */
        float moveCostFactor = 0.0015f;

        /** @brief Energy lost by prey when attacked by a predator. */
        float combatCost = 1.0f;

        /** @brief Distance within which prey can consume fruit. */
        float eatRadius = 2.0f;

        /** @brief Relative amount of random variation applied during reproduction. */
        float mutationRate = 1.0f;

        /** @brief Speed multiplier applied while fleeing from predators. */
        float fleeSpeedMultiplier = 1.0f;

        /** @brief Prey only seek fruit when energy falls below this value. */
        float seekFoodThreshold = 65.0f;

        /** @brief Minimum duration of a random wander direction in seconds. */
        float wanderDurationMin = 1.0f;

        /** @brief Maximum duration of a random wander direction in seconds. */
        float wanderDurationMax = 2.5f;

        /** @brief Number of prey spawned at simulation start. */
        int initialCount = 40;
    }; // PreyConfig

    /**
     * @brief Tunable parameters that control predator behavior and spawning.
     */
    struct PredatorConfig
    {
        /** @brief Energy required before predators can reproduce. */
        float reproductionThreshold = 120.0f;

        /** @brief Energy deducted from the parent per offspring produced. */
        float reproductionCost = 50.0f;

        /** @brief Energy assigned to newly spawned predators. */
        float startingEnergy = 90.0f;

        /** @brief Movement cost multiplier applied per unit distance traveled. */
        float moveCostFactor = 0.015f;

        /** @brief Energy lost by predators when attacking prey. */
        float combatCost = 5.0f;

        /** @brief Distance within which predators can attack prey. */
        float eatRadius = 2.0f;

        /** @brief Relative amount of random variation applied during reproduction. */
        float mutationRate = 0.12f;

        /** @brief Speed multiplier applied while patrolling without visible prey. */
        float patrolSpeedMultiplier = 1.0f;

        /** @brief Predators only hunt when energy falls below this value. */
        float seekPreyThreshold = 100.0f;

        /** @brief Minimum duration of a patrol wander direction in seconds. */
        float wanderDurationMin = 2.0f;

        /** @brief Maximum duration of a patrol wander direction in seconds. */
        float wanderDurationMax = 4.5f;

        /** @brief Number of predators spawned at simulation start. */
        int initialCount = 12;
    }; // PredatorConfig

    /** @brief Default prey configuration used at startup and reset. */
    inline constexpr PreyConfig PreyDefaults{};

    /** @brief Default predator configuration used at startup and reset. */
    inline constexpr PredatorConfig PredatorDefaults{};

} // Sim

#endif // SIMULATION_CONFIG_H
