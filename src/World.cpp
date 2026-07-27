/**
 * @file World.cpp
 * @brief Implementation of simulation world updates, entity spawning, and toroidal movement logic.
 */

#include "World.h"

#include <algorithm>
#include <cmath>

#include "Random.h"

namespace Sim
{

    void World::Reset(void)
    {
        prey.clear();
        predators.clear();
        fruits.clear();
        nextId = 1;
        fruitSpawnTimer = 0.0f;
        SpawnInitialPopulation();
    }

    void World::SpawnInitialPopulation(void)
    {
        for (int i = 0; i < PreyDefaults.initialCount; ++i)
        {
            SpawnPrey(RandomPosition(), Genome::RandomPrey());
        }

        for (int i = 0; i < PredatorDefaults.initialCount; ++i)
        {
            SpawnPredator(RandomPosition(), Genome::RandomPredator());
        }

        for (int i = 0; i < InitialFruits; ++i)
        {
            SpawnFruit(RandomPosition());
        }
    }

    olc::vf2d World::RandomPosition(void) const
    {
        return {
            RandomFloat(0.0f, GetSimWidth()),
            RandomFloat(0.0f, GetSimHeight())
        };
    }

    olc::vf2d World::WrapToWorld(olc::vf2d position) const
    {
        const float width = GetSimWidth();
        const float height = GetSimHeight();
        position.x = std::fmod(position.x, width);
        if (position.x < 0.0f)
        {
            position.x += width;
        }
        position.y = std::fmod(position.y, height);
        if (position.y < 0.0f)
        {
            position.y += height;
        }
        return position;
    }

    olc::vf2d World::WrapDelta(olc::vf2d from, olc::vf2d to) const
    {
        const float width = GetSimWidth();
        const float height = GetSimHeight();
        olc::vf2d delta = to - from;
        if (delta.x > width * 0.5f)
        {
            delta.x -= width;
        }
        if (delta.x < -width * 0.5f)
        {
            delta.x += width;
        }
        if (delta.y > height * 0.5f)
        {
            delta.y -= height;
        }
        if (delta.y < -height * 0.5f)
        {
            delta.y += height;
        }
        return delta;
    }

    float World::WrapDistanceSq(olc::vf2d a, olc::vf2d b) const
    {
        olc::vf2d delta = WrapDelta(a, b);
        return delta.x * delta.x + delta.y * delta.y;
    }

    olc::vf2d World::RandomUnitDir(void) const
    {
        const float angle = RandomFloat(0.0f, 6.2831853f);
        return { std::cos(angle), std::sin(angle) };
    }

    void World::InitWander(Creature& creature, float durationMin, float durationMax) const
    {
        creature.wanderDir = RandomUnitDir();
        creature.wanderTimer = RandomFloat(durationMin, durationMax);
    }

    olc::vf2d World::NormalizedWrapDelta(olc::vf2d from, olc::vf2d to) const
    {
        olc::vf2d delta = WrapDelta(from, to);
        const float length = delta.mag();
        if (length > 0.001f)
        {
            return delta / length;
        }
        return {};
    }

    void World::SpawnPrey(olc::vf2d position, const Genome& genome)
    {
        Creature creature{ WrapToWorld(position), PreyDefaults.startingEnergy, genome, false, nextId++ };
        InitWander(creature, PreyDefaults.wanderDurationMin, PreyDefaults.wanderDurationMax);
        prey.push_back(creature);
    }

    void World::SpawnPredator(olc::vf2d position, const Genome& genome)
    {
        Creature creature{ WrapToWorld(position), PredatorDefaults.startingEnergy, genome, true, nextId++ };
        InitWander(creature, PredatorDefaults.wanderDurationMin, PredatorDefaults.wanderDurationMax);
        predators.push_back(creature);
    }

    void World::SpawnFruit(olc::vf2d position)
    {
        fruits.push_back(Fruit{ WrapToWorld(position) });
    }

    void World::SpawnRandomPrey(olc::vf2d position)
    {
        SpawnPrey(position, Genome::RandomPrey());
    }

    void World::SpawnRandomPredator(olc::vf2d position)
    {
        SpawnPredator(position, Genome::RandomPredator());
    }

    bool World::KillRandomPrey(void)
    {
        if (prey.empty())
        {
            return false;
        }
        prey.erase(prey.begin() + RandomInt(0, static_cast<int>(prey.size()) - 1));
        return true;
    }

    bool World::KillRandomPredator(void)
    {
        if (predators.empty())
        {
            return false;
        }
        predators.erase(predators.begin() + RandomInt(0, static_cast<int>(predators.size()) - 1));
        return true;
    }

    bool World::KillRandomFruit(void)
    {
        if (fruits.empty())
        {
            return false;
        }
        fruits.erase(fruits.begin() + RandomInt(0, static_cast<int>(fruits.size()) - 1));
        return true;
    }

    void World::UpdateFruitSpawner(float deltaTime)
    {
        fruitSpawnTimer += deltaTime;
        while (fruitSpawnTimer >= FruitSpawnInterval)
        {
            fruitSpawnTimer -= FruitSpawnInterval;
            int count = RandomInt(FruitPerSpawnMin, FruitPerSpawnMax);
            for (int i = 0; i < count; ++i)
            {
                SpawnFruit(RandomPosition());
            }
        }
    }

    void World::TryReproduce(Creature& parent, std::vector<Creature>& pool, bool isPredator)
    {
        const float threshold = isPredator ? PredatorDefaults.reproductionThreshold : PreyDefaults.reproductionThreshold;
        const float cost = isPredator ? PredatorDefaults.reproductionCost : PreyDefaults.reproductionCost;
        const float mutationRate = isPredator ? PredatorDefaults.mutationRate : PreyDefaults.mutationRate;

        if (parent.energy < threshold)
        {
            return;
        }

        int offspring = std::max(1, parent.genome.reproductionRate);
        for (int i = 0; i < offspring; ++i)
        {
            olc::vf2d offset{ RandomFloat(-12.0f, 12.0f), RandomFloat(-12.0f, 12.0f) };
            Creature child;
            child.pos = WrapToWorld(parent.pos + offset);
            child.energy = cost * 0.5f;
            child.genome = parent.genome.Mutated(mutationRate);
            child.isPredator = isPredator;
            child.id = nextId++;
            if (isPredator)
            {
                InitWander(child, PredatorDefaults.wanderDurationMin, PredatorDefaults.wanderDurationMax);
            }
            else
            {
                InitWander(child, PreyDefaults.wanderDurationMin, PreyDefaults.wanderDurationMax);
            }
            pool.push_back(child);
        }

        parent.energy -= cost * static_cast<float>(offspring);
    }

    void World::RemoveDead(std::vector<Creature>& creatures)
    {
        creatures.erase(
            std::remove_if(creatures.begin(), creatures.end(),
                [](const Creature& creature) { return creature.energy <= 0.0f; }),
            creatures.end());
    }

    void World::UpdateCreatures(std::vector<Creature>& creatures, bool arePredators, float deltaTime)
    {
        const float moveCostFactor = arePredators ? PredatorDefaults.moveCostFactor : PreyDefaults.moveCostFactor;
        const float eatRadius = arePredators ? PredatorDefaults.eatRadius : PreyDefaults.eatRadius;
        const float eatRadiusSq = eatRadius * eatRadius;
        const float predatorCombatCost = PredatorDefaults.combatCost;
        const float preyCombatCost = PreyDefaults.combatCost;

        for (auto& creature : creatures)
        {
            const float sightSq = creature.genome.sight * creature.genome.sight;
            olc::vf2d target{};
            bool hasTarget = false;
            float bestDistSq = sightSq;

            creature.wanderTimer -= deltaTime;
            if (creature.wanderTimer <= 0.0f)
            {
                if (arePredators)
                {
                    InitWander(creature, PredatorDefaults.wanderDurationMin, PredatorDefaults.wanderDurationMax);
                }
                else
                {
                    InitWander(creature, PreyDefaults.wanderDurationMin, PreyDefaults.wanderDurationMax);
                }
            }

            const float seekThreshold = arePredators ? PredatorDefaults.seekPreyThreshold : PreyDefaults.seekFoodThreshold;
            const bool isHungry = creature.energy < seekThreshold;

            if (isHungry)
            {
                if (arePredators)
                {
                    for (const auto& preyCreature : prey)
                    {
                        float distSq = WrapDistanceSq(creature.pos, preyCreature.pos);
                        if (distSq < bestDistSq)
                        {
                            bestDistSq = distSq;
                            target = preyCreature.pos;
                            hasTarget = true;
                        }
                    }
                }
                else
                {
                    for (const auto& fruit : fruits)
                    {
                        float distSq = WrapDistanceSq(creature.pos, fruit.pos);
                        if (distSq < bestDistSq)
                        {
                            bestDistSq = distSq;
                            target = fruit.pos;
                            hasTarget = true;
                        }
                    }
                }
            }

            olc::vf2d direction{};
            float speedMultiplier = 1.0f;

            if (!arePredators)
            {
                bool shouldFlee = false;
                olc::vf2d threatPos{};
                const float fleeRadiusSq = PreyFleeRadius * PreyFleeRadius;
                float nearestThreatSq = fleeRadiusSq;

                for (const auto& predator : predators)
                {
                    float distSq = WrapDistanceSq(creature.pos, predator.pos);
                    if (distSq < nearestThreatSq)
                    {
                        nearestThreatSq = distSq;
                        threatPos = predator.pos;
                        shouldFlee = true;
                    }
                }

                if (shouldFlee)
                {
                    direction = NormalizedWrapDelta(threatPos, creature.pos);
                    speedMultiplier = PreyDefaults.fleeSpeedMultiplier;
                }
                else if (hasTarget)
                {
                    direction = NormalizedWrapDelta(creature.pos, target);
                }
                else
                {
                    direction = creature.wanderDir;
                }
            }
            else if (hasTarget)
            {
                direction = NormalizedWrapDelta(creature.pos, target);
            }
            else
            {
                direction = creature.wanderDir;
                speedMultiplier = PredatorDefaults.patrolSpeedMultiplier;
            }

            const float step = creature.genome.speed * speedMultiplier * deltaTime;
            if (direction.x != 0.0f || direction.y != 0.0f)
            {
                creature.pos = WrapToWorld(creature.pos + direction * step);
            }
            creature.energy -= step * moveCostFactor;

            if (arePredators)
            {
                for (auto preyIt = prey.begin(); preyIt != prey.end(); )
                {
                    float distSq = WrapDistanceSq(creature.pos, preyIt->pos);
                    if (distSq <= eatRadiusSq)
                    {
                        float winChance = creature.genome.combat / (creature.genome.combat + preyIt->genome.combat);
                        creature.energy -= predatorCombatCost;
                        preyIt->energy -= preyCombatCost;

                        if (RandomChance(winChance))
                        {
                            creature.energy += preyIt->genome.energyGain;
                            preyIt = prey.erase(preyIt);
                        }
                        else
                        {
                            olc::vf2d push = WrapDelta(creature.pos, preyIt->pos);
                            float pushLength = push.mag();
                            if (pushLength > 0.001f)
                            {
                                push = push / pushLength;
                            }
                            creature.pos = WrapToWorld(creature.pos - push * 10.0f);
                            ++preyIt;
                        }
                    }
                    else
                    {
                        ++preyIt;
                    }
                }
            }
            else
            {
                for (auto fruitIt = fruits.begin(); fruitIt != fruits.end(); )
                {
                    float distSq = WrapDistanceSq(creature.pos, fruitIt->pos);
                    if (distSq <= eatRadiusSq)
                    {
                        creature.energy += creature.genome.energyGain;
                        fruitIt = fruits.erase(fruitIt);
                    }
                    else
                    {
                        ++fruitIt;
                    }
                }
            }

            TryReproduce(creature, creatures, arePredators);
        }
    }

    void World::Update(float deltaTime)
    {
        UpdateFruitSpawner(deltaTime);
        UpdateCreatures(prey, false, deltaTime);
        UpdateCreatures(predators, true, deltaTime);
        RemoveDead(prey);
        RemoveDead(predators);
    }

} // Sim

