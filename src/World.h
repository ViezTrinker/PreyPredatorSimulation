#ifndef WORLD_H
#define WORLD_H

/**
 * @file world.h
 * @brief Simulation world state, entity types, and update logic.
 */

#include <cstdint>
#include <vector>

#include "genome.h"
#include "olcPixelGameEngine.h"
#include "simulation_config.h"

namespace Sim
{

    /**
     * @brief A food source that prey can consume for energy.
     */
    struct Fruit
    {
        /** @brief World position of the fruit. */
        olc::vf2d pos;
    }; // Fruit

    /**
     * @brief A living prey or predator agent in the simulation.
     */
    struct Creature
    {
        /** @brief Current world position; wraps at simulation boundaries. */
        olc::vf2d pos;

        /** @brief Remaining life energy; the creature dies at zero or below. */
        float energy = 0.0f;

        /** @brief Heritable traits that drive movement, combat, and reproduction. */
        Genome genome;

        /** @brief True if this creature is a predator rather than prey. */
        bool isPredator = false;

        /** @brief Unique identifier assigned when the creature is spawned. */
        uint32_t id = 0;

        /** @brief Current normalized direction used for wandering or patrolling. */
        olc::vf2d wanderDir{ 1.0f, 0.0f };

        /** @brief Seconds remaining before a new wander direction is chosen. */
        float wanderTimer = 0.0f;
    }; // Creature

    /**
     * @brief Owns all simulation entities and advances the prey/predator ecosystem.
     */
    class World
    {
    public:
        /** @brief Clears the world and respawns the initial population and fruit. */
        void Reset(void);

        /**
         * @brief Advances the simulation by one frame.
         * @param deltaTime Elapsed time in seconds since the previous update.
         */
        void Update(float deltaTime);

        /**
         * @brief Spawns prey at the given position with the supplied genome.
         * @param position Spawn location in world coordinates.
         * @param genome Heritable stats for the new prey.
         */
        void SpawnPrey(olc::vf2d position, const Genome& genome);

        /**
         * @brief Spawns a predator at the given position with the supplied genome.
         * @param position Spawn location in world coordinates.
         * @param genome Heritable stats for the new predator.
         */
        void SpawnPredator(olc::vf2d position, const Genome& genome);

        /**
         * @brief Spawns a fruit at the given position.
         * @param position Spawn location in world coordinates.
         */
        void SpawnFruit(olc::vf2d position);

        /**
         * @brief Spawns prey with a randomly generated genome.
         * @param position Spawn location in world coordinates.
         */
        void SpawnRandomPrey(olc::vf2d position);

        /**
         * @brief Spawns a predator with a randomly generated genome.
         * @param position Spawn location in world coordinates.
         */
        void SpawnRandomPredator(olc::vf2d position);

        /**
         * @brief Removes a randomly selected prey individual.
         * @return True if prey existed and one was removed.
         */
        bool KillRandomPrey(void);

        /**
         * @brief Removes a randomly selected predator individual.
         * @return True if predators existed and one was removed.
         */
        bool KillRandomPredator(void);

        /**
         * @brief Removes a randomly selected fruit.
         * @return True if fruit existed and one was removed.
         */
        bool KillRandomFruit(void);

        /** @brief Returns the live prey population. */
        const std::vector<Creature>& GetPrey(void) const
        {
            return prey;
        }

        /** @brief Returns the live predator population. */
        const std::vector<Creature>& GetPredators(void) const
        {
            return predators;
        }

        /** @brief Returns all fruit currently in the world. */
        const std::vector<Fruit>& GetFruits(void) const
        {
            return fruits;
        }

        /** @brief Returns the number of living prey. */
        int GetPreyCount(void) const
        {
            return static_cast<int>(prey.size());
        }

        /** @brief Returns the number of living predators. */
        int GetPredatorCount(void) const
        {
            return static_cast<int>(predators.size());
        }

        /** @brief Returns the number of fruit in the world. */
        int GetFruitCount(void) const
        {
            return static_cast<int>(fruits.size());
        }

        /** @brief Returns the toroidal simulation width in world units. */
        float GetSimWidth(void) const
        {
            return static_cast<float>(SimAreaWidth);
        }

        /** @brief Returns the toroidal simulation height in world units. */
        float GetSimHeight(void) const
        {
            return static_cast<float>(AppHeight);
        }

    private:
        /** @brief Populates prey, predators, and fruit using default config values. */
        void SpawnInitialPopulation(void);

        /**
         * @brief Spawns periodic batches of fruit based on configured intervals.
         * @param deltaTime Elapsed time in seconds since the previous update.
         */
        void UpdateFruitSpawner(float deltaTime);

        /**
         * @brief Updates movement, feeding, combat, and reproduction for one creature pool.
         * @param creatures Population to update (prey or predators).
         * @param arePredators True when updating predators instead of prey.
         * @param deltaTime Elapsed time in seconds since the previous update.
         */
        void UpdateCreatures(std::vector<Creature>& creatures, bool arePredators, float deltaTime);

        /**
         * @brief Attempts reproduction for a parent whose energy exceeds the threshold.
         * @param parent Creature that may produce offspring.
         * @param pool Population pool the offspring are appended to.
         * @param isPredator True when reproducing predators instead of prey.
         */
        void TryReproduce(Creature& parent, std::vector<Creature>& pool, bool isPredator);

        /**
         * @brief Removes creatures whose energy has fallen to zero or below.
         * @param creatures Population to prune.
         */
        void RemoveDead(std::vector<Creature>& creatures);

        /** @brief Returns a uniformly random position inside the simulation bounds. */
        olc::vf2d RandomPosition(void) const;

        /**
         * @brief Wraps a position back into the toroidal world.
         * @param position Position to wrap.
         * @return Position constrained to the simulation area.
         */
        olc::vf2d WrapToWorld(olc::vf2d position) const;

        /**
         * @brief Returns the shortest wrapped displacement from one point to another.
         * @param from Source position.
         * @param to Target position.
         * @return Wrapped delta vector.
         */
        olc::vf2d WrapDelta(olc::vf2d from, olc::vf2d to) const;

        /**
         * @brief Returns the squared toroidal distance between two points.
         * @param a First position.
         * @param b Second position.
         * @return Squared distance using wrap-aware delta calculation.
         */
        float WrapDistanceSq(olc::vf2d a, olc::vf2d b) const;

        /** @brief Returns a random unit-length direction vector. */
        olc::vf2d RandomUnitDir(void) const;

        /**
         * @brief Assigns a new wander direction and timer to a creature.
         * @param creature Creature whose wander state is initialized.
         * @param durationMin Minimum wander duration in seconds.
         * @param durationMax Maximum wander duration in seconds.
         */
        void InitWander(Creature& creature, float durationMin, float durationMax) const;

        /**
         * @brief Returns the normalized wrapped direction from one point toward another.
         * @param from Source position.
         * @param to Target position.
         * @return Unit direction vector, or zero if the points coincide.
         */
        olc::vf2d NormalizedWrapDelta(olc::vf2d from, olc::vf2d to) const;

        /** @brief Current prey population. */
        std::vector<Creature> prey;

        /** @brief Current predator population. */
        std::vector<Creature> predators;

        /** @brief Food sources available to prey. */
        std::vector<Fruit> fruits;

        /** @brief Next creature identifier to assign on spawn. */
        uint32_t nextId = 1;

        /** @brief Time accumulated since the last automatic fruit spawn. */
        float fruitSpawnTimer = 0.0f;
    }; // World

} // Sim

#endif // WORLD_H
