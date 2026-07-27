/**
 * @file stats_tracker.cpp
 * @brief Implementation of periodic population and genome average history sampling.
 */

#include "stats_tracker.h"

#include "world.h"

namespace Sim
{

    void StatsTracker::Reset(void)
    {
        elapsed = 0.0f;
        sampleTimer = StatsSampleInterval;
        population.clear();
        stats.clear();
    }

    StatAverages StatsTracker::ComputeAverages(const std::vector<Creature>& creatures) const
    {
        StatAverages averages;
        averages.count = static_cast<int>(creatures.size());
        if (creatures.empty())
        {
            return averages;
        }

        for (const auto& creature : creatures)
        {
            averages.sight += creature.genome.sight;
            averages.combat += creature.genome.combat;
            averages.speed += creature.genome.speed;
            averages.reproductionRate += static_cast<float>(creature.genome.reproductionRate);
            averages.energyGain += creature.genome.energyGain;
        }

        float count = static_cast<float>(averages.count);
        averages.sight /= count;
        averages.combat /= count;
        averages.speed /= count;
        averages.reproductionRate /= count;
        averages.energyGain /= count;
        return averages;
    }

    StatAverages StatsTracker::GetCurrentPreyAverages(void) const
    {
        if (stats.empty())
        {
            return {};
        }
        return stats.back().prey;
    }

    StatAverages StatsTracker::GetCurrentPredatorAverages(void) const
    {
        if (stats.empty())
        {
            return {};
        }
        return stats.back().predators;
    }

    void StatsTracker::Update(float deltaTime, int preyCount, int predatorCount, int fruitCount,
        const std::vector<Creature>& prey, const std::vector<Creature>& predators)
    {
        elapsed += deltaTime;
        sampleTimer += deltaTime;

        if (sampleTimer < StatsSampleInterval)
        {
            return;
        }

        sampleTimer = 0.0f;

        population.push_back(PopulationSample{ elapsed, preyCount, predatorCount, fruitCount });
        stats.push_back(StatSample{
            elapsed,
            ComputeAverages(prey),
            ComputeAverages(predators)
        });

        while (static_cast<int>(population.size()) > HistoryCapacity)
        {
            population.pop_front();
        }
        while (static_cast<int>(stats.size()) > HistoryCapacity)
        {
            stats.pop_front();
        }
    }

} // Sim

