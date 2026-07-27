#ifndef STATS_TRACKER_H
#define STATS_TRACKER_H

/**
 * @file stats_tracker.h
 * @brief Time-series sampling of population counts and genome averages.
 */

#include <deque>
#include <string>
#include <vector>

#include "genome.h"
#include "simulation_config.h"

namespace Sim
{

    /**
     * @brief Population counts recorded at a single sample time.
     */
    struct PopulationSample
    {
        /** @brief Elapsed simulation time in seconds when the sample was taken. */
        float time = 0.0f;

        /** @brief Number of living prey at sample time. */
        int prey = 0;

        /** @brief Number of living predators at sample time. */
        int predators = 0;

        /** @brief Number of fruit in the world at sample time. */
        int fruits = 0;
    }; // PopulationSample

    /**
     * @brief Mean genome values computed over a creature population.
     */
    struct StatAverages
    {
        /** @brief Average sight radius across the sampled creatures. */
        float sight = 0.0f;

        /** @brief Average combat strength across the sampled creatures. */
        float combat = 0.0f;

        /** @brief Average movement speed across the sampled creatures. */
        float speed = 0.0f;

        /** @brief Average offspring count across the sampled creatures. */
        float reproductionRate = 0.0f;

        /** @brief Average energy gain across the sampled creatures. */
        float energyGain = 0.0f;

        /** @brief Number of creatures included in the averages. */
        int count = 0;
    }; // StatAverages

    /**
     * @brief Prey and predator averages recorded at a single sample time.
     */
    struct StatSample
    {
        /** @brief Elapsed simulation time in seconds when the sample was taken. */
        float time = 0.0f;

        /** @brief Average prey genome values at sample time. */
        StatAverages prey;

        /** @brief Average predator genome values at sample time. */
        StatAverages predators;
    }; // StatSample

    /**
     * @brief Collects periodic history used by the statistics UI and plots.
     */
    class StatsTracker
    {
    public:
        /** @brief Clears elapsed time and all stored history samples. */
        void Reset(void);

        /**
         * @brief Advances the tracker and records a sample when the interval elapses.
         * @param deltaTime Elapsed time in seconds since the previous update.
         * @param preyCount Current number of prey in the world.
         * @param predatorCount Current number of predators in the world.
         * @param fruitCount Current number of fruit in the world.
         * @param prey Live prey population used to compute genome averages.
         * @param predators Live predator population used to compute genome averages.
         */
        void Update(float deltaTime, int preyCount, int predatorCount, int fruitCount,
            const std::vector<struct Creature>& prey,
            const std::vector<struct Creature>& predators);

        /** @brief Returns total elapsed simulation time in seconds. */
        float GetElapsedTime(void) const
        {
            return elapsed;
        }

        /** @brief Returns the sampled population history for plotting. */
        const std::deque<PopulationSample>& GetPopulationHistory(void) const
        {
            return population;
        }

        /** @brief Returns the sampled genome average history for plotting. */
        const std::deque<StatSample>& GetStatHistory(void) const
        {
            return stats;
        }

        /**
         * @brief Returns the most recent prey genome averages.
         * @return Latest prey averages, or zeroed values if no samples exist.
         */
        StatAverages GetCurrentPreyAverages(void) const;

        /**
         * @brief Returns the most recent predator genome averages.
         * @return Latest predator averages, or zeroed values if no samples exist.
         */
        StatAverages GetCurrentPredatorAverages(void) const;

    private:
        /**
         * @brief Computes mean genome values for a creature population.
         * @param creatures Population to average.
         * @return Aggregated stat averages and sample count.
         */
        StatAverages ComputeAverages(const std::vector<struct Creature>& creatures) const;

        /** @brief Total elapsed simulation time in seconds. */
        float elapsed = 0.0f;

        /** @brief Time accumulated since the last history sample. */
        float sampleTimer = 0.0f;

        /** @brief Ring buffer of population count samples. */
        std::deque<PopulationSample> population;

        /** @brief Ring buffer of genome average samples. */
        std::deque<StatSample> stats;
    }; // StatsTracker

} // Sim

#endif // STATS_TRACKER_H
