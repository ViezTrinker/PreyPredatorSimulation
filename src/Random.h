#ifndef RANDOM_H
#define RANDOM_H

/**
 * @file Random.h
 * @brief Thread-local pseudo-random number utilities for the simulation.
 */

#include <random>

namespace Sim
{

    /**
     * @brief Returns the thread-local Mersenne Twister generator used by the simulation.
     * @return Reference to the shared random engine for the current thread.
     */
    inline std::mt19937& GetRng(void)
    {
        static thread_local std::mt19937 generator{ std::random_device{}() };
        return generator;
    }

    /**
     * @brief Generates a uniformly distributed floating-point value.
     * @param low Lower bound of the range (inclusive).
     * @param high Upper bound of the range (inclusive).
     * @return Random value in the interval [low, high].
     */
    inline float RandomFloat(float low, float high)
    {
        std::uniform_real_distribution<float> distribution(low, high);
        return distribution(GetRng());
    }

    /**
     * @brief Generates a uniformly distributed integer value.
     * @param low Lower bound of the range (inclusive).
     * @param high Upper bound of the range (inclusive).
     * @return Random integer in the interval [low, high].
     */
    inline int RandomInt(int low, int high)
    {
        std::uniform_int_distribution<int> distribution(low, high);
        return distribution(GetRng());
    }

    /**
     * @brief Returns true with the given probability.
     * @param probability Chance of returning true, in the range [0, 1].
     * @return True if the random draw succeeds.
     */
    inline bool RandomChance(float probability)
    {
        return RandomFloat(0.0f, 1.0f) < probability;
    }

} // Sim

#endif // RANDOM_H
