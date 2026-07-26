#ifndef GENOME_H
#define GENOME_H

/**
 * @file Genome.h
 * @brief Heritable creature traits and mutation helpers.
 */

#include <algorithm>
#include <cmath>

#include "Random.h"

namespace Sim
{

    /**
     * @brief Heritable stats that define how a creature senses, moves, fights, and reproduces.
     */
    struct Genome
    {
        /** @brief Detection radius for food, prey, or threats. */
        float sight = 50.0f;

        /** @brief Combat strength used when resolving predator-prey encounters. */
        float combat = 10.0f;

        /** @brief Base movement speed in world units per second. */
        float speed = 40.0f;

        /** @brief Number of offspring produced when reproduction succeeds. */
        int reproductionRate = 1;

        /** @brief Energy gained when eating fruit or winning a hunt. */
        float energyGain = 35.0f;

        /**
         * @brief Clamps a stat to an allowed range.
         * @param value Value to clamp.
         * @param low Minimum allowed value.
         * @param high Maximum allowed value.
         * @return Clamped value.
         */
        static float ClampStat(float value, float low, float high)
        {
            return std::clamp(value, low, high);
        }

        /**
         * @brief Creates a mutated copy of this genome for offspring.
         * @param mutationRate Relative variation applied to floating-point stats.
         * @return New genome with randomized adjustments within safe bounds.
         */
        Genome Mutated(float mutationRate) const
        {
            Genome genome = *this;
            auto mutate = [mutationRate](float base, float low, float high) {
                float delta = base * RandomFloat(-mutationRate, mutationRate);
                return ClampStat(base + delta, low, high);
            };

            genome.sight = mutate(sight, 15.0f, 160.0f);
            genome.combat = mutate(combat, 1.0f, 40.0f);
            genome.speed = mutate(speed, 10.0f, 120.0f);
            genome.energyGain = mutate(energyGain, 10.0f, 80.0f);

            int delta = RandomInt(-1, 1);
            genome.reproductionRate = std::clamp(reproductionRate + delta, 1, 4);
            return genome;
        }

        /**
         * @brief Generates a random genome suitable for a new prey individual.
         * @return Randomly initialized prey genome.
         */
        static Genome RandomPrey(void)
        {
            Genome genome;
            genome.sight = RandomFloat(25.0f, 100.0f);
            genome.combat = RandomFloat(2.0f, 25.0f);
            genome.speed = RandomFloat(20.0f, 90.0f);
            genome.reproductionRate = RandomInt(1, 3);
            genome.energyGain = RandomFloat(15.0f, 55.0f);
            return genome;
        }

        /**
         * @brief Generates a random genome suitable for a new predator individual.
         * @return Randomly initialized predator genome.
         */
        static Genome RandomPredator(void)
        {
            Genome genome;
            genome.sight = RandomFloat(40.0f, 130.0f);
            genome.combat = RandomFloat(5.0f, 35.0f);
            genome.speed = RandomFloat(25.0f, 100.0f);
            genome.reproductionRate = RandomInt(1, 3);
            genome.energyGain = RandomFloat(25.0f, 70.0f);
            return genome;
        }
    }; // Genome

} // Sim

#endif // GENOME_H
