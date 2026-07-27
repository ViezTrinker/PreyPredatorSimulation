/**
 * @file simulation_app.cpp
 * @brief Implementation of rendering, user input, and the statistics UI panel.
 */

#include "simulation_app.h"

#include <algorithm>
#include <iomanip>
#include <sstream>

#include "simulation_config.h"

namespace Sim
{

    SimulationApp::SimulationApp(void)
    {
        sAppName = "Prey / Predator Simulation";
    }

    bool SimulationApp::OnUserCreate(void)
    {
        world.Reset();
        stats.Reset();
        return true;
    }

    bool SimulationApp::OnUserUpdate(float elapsed)
    {
        HandleInput();

        world.Update(elapsed);
        stats.Update(elapsed,
            world.GetPreyCount(), world.GetPredatorCount(), world.GetFruitCount(),
            world.GetPrey(), world.GetPredators());

        Clear(olc::Pixel(18, 20, 28));
        DrawSimulation();
        DrawUiPanel();

        return true;
    }

    void SimulationApp::HandleInput(void)
    {
        olc::vf2d spawnPos{
            static_cast<float>(std::min(GetMouseX(), SimAreaWidth - 1)),
            static_cast<float>(GetMouseY())
        };

        if (GetMouse(olc::Mouse::LEFT).bPressed && IsMouseOverResetButton())
        {
            world.Reset();
            stats.Reset();
            return;
        }

        if (GetKey(olc::Key::R).bPressed)
        {
            world.Reset();
            stats.Reset();
        }

        if (GetKey(olc::Key::P).bPressed)
        {
            if (GetKey(olc::Key::SHIFT).bHeld)
            {
                world.KillRandomPrey();
            }
            else
            {
                world.SpawnRandomPrey(spawnPos);
            }
        }

        if (GetKey(olc::Key::O).bPressed)
        {
            if (GetKey(olc::Key::SHIFT).bHeld)
            {
                world.KillRandomPredator();
            }
            else
            {
                world.SpawnRandomPredator(spawnPos);
            }
        }

        if (GetKey(olc::Key::F).bPressed)
        {
            if (GetKey(olc::Key::SHIFT).bHeld)
            {
                world.KillRandomFruit();
            }
            else
            {
                world.SpawnFruit(spawnPos);
            }
        }
    }

    void SimulationApp::DrawSimulation(void)
    {
        FillRect({ 0, 0 }, { SimAreaWidth, AppHeight }, olc::Pixel(24, 28, 36));
        DrawRect({ 0, 0 }, { SimAreaWidth, AppHeight }, olc::Pixel(60, 70, 90));

        for (const auto& fruit : world.GetFruits())
        {
            FillCircle(fruit.pos, 2, olc::Pixel(80, 200, 70));
        }

        for (const auto& prey : world.GetPrey())
        {
            float energyRatio = std::clamp(prey.energy / PreyDefaults.reproductionThreshold, 0.2f, 1.0f);
            olc::Pixel color(
                static_cast<uint8_t>(60 + 120 * energyRatio),
                static_cast<uint8_t>(140 + 80 * energyRatio),
                static_cast<uint8_t>(220));
            FillCircle(prey.pos, 3, color);
            DrawCircle(prey.pos, static_cast<int>(prey.genome.sight), olc::Pixel(70, 110, 180, 40), 0xAA);
        }

        for (const auto& predator : world.GetPredators())
        {
            float energyRatio = std::clamp(predator.energy / PredatorDefaults.reproductionThreshold, 0.2f, 1.0f);
            olc::Pixel color(
                static_cast<uint8_t>(200 + 40 * energyRatio),
                static_cast<uint8_t>(60 + 40 * energyRatio),
                static_cast<uint8_t>(50));
            FillCircle(predator.pos, 4, color);
            DrawCircle(predator.pos, static_cast<int>(predator.genome.sight), olc::Pixel(200, 90, 70, 40), 0xAA);
        }

        DrawString({ 8, 8 }, "Simulation area", olc::Pixel(180, 190, 210), 1);
        DrawString({ 8, AppHeight - 24 },
            "P spawn prey | Shift+P kill | O spawn predator | Shift+O kill | F fruit | Shift+F kill | R reset",
            olc::Pixel(140, 150, 170), 1);
    }

    void SimulationApp::DrawCounts(int x, int y)
    {
        std::ostringstream stream;
        stream << "Time: " << std::fixed << std::setprecision(1) << stats.GetElapsedTime() << "s\n";
        stream << "Prey:      " << world.GetPreyCount() << "\n";
        stream << "Predators: " << world.GetPredatorCount() << "\n";
        stream << "Fruits:    " << world.GetFruitCount();
        DrawString({ x, y }, stream.str(), olc::WHITE, 1);
    }

    void SimulationApp::DrawStatsTable(int x, int& y)
    {
        auto drawRow = [&](const char* label, const StatAverages& averages, olc::Pixel color) {
            std::ostringstream stream;
            stream << std::fixed << std::setprecision(1);
            stream << label << " (n=" << averages.count << ")\n";
            stream << "  Sight:  " << averages.sight << "\n";
            stream << "  Combat: " << averages.combat << "\n";
            stream << "  Speed:  " << averages.speed << "\n";
            stream << "  Repro:  " << averages.reproductionRate << "\n";
            stream << "  Eat+:   " << averages.energyGain;
            DrawString({ x, y }, stream.str(), color, 1);
            y += 56;
        };

        DrawString({ x, y }, "Average stats", olc::Pixel(220, 220, 230), 1);
        y += 12;

        StatAverages preyAverages = stats.GetCurrentPreyAverages();
        StatAverages predatorAverages = stats.GetCurrentPredatorAverages();

        if (preyAverages.count == 0)
        {
            preyAverages = StatAverages{};
        }
        if (predatorAverages.count == 0)
        {
            predatorAverages = StatAverages{};
        }

        drawRow("Prey", preyAverages, olc::Pixel(120, 180, 255));
        drawRow("Predator", predatorAverages, olc::Pixel(255, 130, 90));
    }

    void SimulationApp::DrawPlot(const olc::vi2d& position, const olc::vi2d& size, const std::string& title,
        const std::vector<std::pair<float, float>>& seriesA,
        const std::vector<std::pair<float, float>>& seriesB,
        olc::Pixel colorA, olc::Pixel colorB,
        const char* labelA, const char* labelB)
    {
        FillRect(position, size, olc::Pixel(30, 34, 44));
        DrawRect(position, size, olc::Pixel(70, 80, 100));
        DrawString(position + olc::vi2d{ 4, 2 }, title, olc::Pixel(200, 205, 220), 1);

        if (seriesA.empty() && seriesB.empty())
        {
            return;
        }

        float minValue = 0.0f;
        float maxValue = 1.0f;
        auto scanSeries = [&](const std::vector<std::pair<float, float>>& series) {
            for (const auto& point : series)
            {
                minValue = std::min(minValue, point.second);
                maxValue = std::max(maxValue, point.second);
            }
        };
        scanSeries(seriesA);
        scanSeries(seriesB);
        if (maxValue - minValue < 0.001f)
        {
            maxValue = minValue + 1.0f;
        }

        olc::vi2d plotOrigin = position + olc::vi2d{ 4, 14 };
        olc::vi2d plotSize = size - olc::vi2d{ 8, 18 };

        auto drawSeries = [&](const std::vector<std::pair<float, float>>& series, olc::Pixel color) {
            if (series.size() < 2)
            {
                return;
            }
            float timeMin = series.front().first;
            float timeMax = series.back().first;
            if (timeMax - timeMin < 0.001f)
            {
                timeMax = timeMin + 1.0f;
            }

            for (size_t i = 1; i < series.size(); ++i)
            {
                float x0 = (series[i - 1].first - timeMin) / (timeMax - timeMin);
                float y0 = (series[i - 1].second - minValue) / (maxValue - minValue);
                float x1 = (series[i].first - timeMin) / (timeMax - timeMin);
                float y1 = (series[i].second - minValue) / (maxValue - minValue);

                olc::vi2d point0{
                    plotOrigin.x + static_cast<int>(x0 * plotSize.x),
                    plotOrigin.y + plotSize.y - static_cast<int>(y0 * plotSize.y)
                };
                olc::vi2d point1{
                    plotOrigin.x + static_cast<int>(x1 * plotSize.x),
                    plotOrigin.y + plotSize.y - static_cast<int>(y1 * plotSize.y)
                };
                DrawLine(point0, point1, color);
            }
        };

        drawSeries(seriesA, colorA);
        drawSeries(seriesB, colorB);

        DrawString(plotOrigin + olc::vi2d{ 2, plotSize.y - 10 }, labelA, colorA, 1);
        if (labelB && !seriesB.empty())
        {
            DrawString(plotOrigin + olc::vi2d{ 60, plotSize.y - 10 }, labelB, colorB, 1);
        }
    }

    void SimulationApp::DrawPopulationPlots(int x, int y, int width, int height)
    {
        const auto& history = stats.GetPopulationHistory();
        std::vector<std::pair<float, float>> preySeries;
        std::vector<std::pair<float, float>> predatorSeries;
        std::vector<std::pair<float, float>> fruitSeries;
        preySeries.reserve(history.size());
        predatorSeries.reserve(history.size());
        fruitSeries.reserve(history.size());

        for (const auto& sample : history)
        {
            preySeries.emplace_back(sample.time, static_cast<float>(sample.prey));
            predatorSeries.emplace_back(sample.time, static_cast<float>(sample.predators));
            fruitSeries.emplace_back(sample.time, static_cast<float>(sample.fruits));
        }

        DrawPlot({ x, y }, { width, height / 2 - 4 }, "Population over time", preySeries, predatorSeries,
            olc::Pixel(100, 170, 255), olc::Pixel(255, 120, 80), "Prey", "Predators");

        DrawPlot({ x, y + height / 2 + 4 }, { width, height / 2 - 4 }, "Fruit count over time", fruitSeries, {},
            olc::Pixel(90, 220, 90), olc::Pixel(0, 0, 0, 0), "Fruits", nullptr);
    }

    void SimulationApp::DrawStatPlots(int x, int y, int width, int height)
    {
        const auto& history = stats.GetStatHistory();
        std::vector<std::pair<float, float>> preySight;
        std::vector<std::pair<float, float>> predatorSight;
        std::vector<std::pair<float, float>> preySpeed;
        std::vector<std::pair<float, float>> predatorSpeed;
        std::vector<std::pair<float, float>> preyCombat;
        std::vector<std::pair<float, float>> predatorCombat;

        for (const auto& sample : history)
        {
            preySight.emplace_back(sample.time, sample.prey.sight);
            predatorSight.emplace_back(sample.time, sample.predators.sight);
            preySpeed.emplace_back(sample.time, sample.prey.speed);
            predatorSpeed.emplace_back(sample.time, sample.predators.speed);
            preyCombat.emplace_back(sample.time, sample.prey.combat);
            predatorCombat.emplace_back(sample.time, sample.predators.combat);
        }

        int plotHeight = (height - 8) / 3;
        DrawPlot({ x, y }, { width, plotHeight }, "Avg sight", preySight, predatorSight,
            olc::Pixel(100, 170, 255), olc::Pixel(255, 120, 80), "Prey", "Pred");
        DrawPlot({ x, y + plotHeight + 4 }, { width, plotHeight }, "Avg speed", preySpeed, predatorSpeed,
            olc::Pixel(100, 170, 255), olc::Pixel(255, 120, 80), "Prey", "Pred");
        DrawPlot({ x, y + 2 * (plotHeight + 4) }, { width, plotHeight }, "Avg combat", preyCombat, predatorCombat,
            olc::Pixel(100, 170, 255), olc::Pixel(255, 120, 80), "Prey", "Pred");
    }

    bool SimulationApp::IsMouseOverResetButton(void) const
    {
        olc::vi2d mousePos{ GetMouseX(), GetMouseY() };
        return mousePos.x >= resetButtonPos.x && mousePos.x <= resetButtonPos.x + resetButtonSize.x &&
            mousePos.y >= resetButtonPos.y && mousePos.y <= resetButtonPos.y + resetButtonSize.y;
    }

    void SimulationApp::DrawResetButton(void)
    {
        olc::Pixel background = IsMouseOverResetButton() ? olc::Pixel(90, 110, 160) : olc::Pixel(60, 75, 110);
        FillRect(resetButtonPos, resetButtonSize, background);
        DrawRect(resetButtonPos, resetButtonSize, olc::Pixel(140, 160, 200));
        DrawString(resetButtonPos + olc::vi2d{ 28, 8 }, "Reset", olc::WHITE, 1);
    }

    void SimulationApp::DrawUiPanel(void)
    {
        FillRect({ UiX, 0 }, { AppWidth - UiX, AppHeight }, olc::Pixel(22, 24, 32));
        DrawLine({ UiX, 0 }, { UiX, AppHeight }, olc::Pixel(70, 80, 100));

        int x = UiX + 12;
        int y = 10;
        DrawString({ x, y }, "Statistics", olc::Pixel(230, 230, 240), 2);
        y += 24;

        DrawCounts(x, y);
        y += 52;

        DrawStatsTable(x, y);
        y += 8;

        int plotWidth = AppWidth - UiX - 24;
        DrawPopulationPlots(x, y, plotWidth, 150);
        y += 158;

        DrawStatPlots(x, y, plotWidth, AppHeight - y - 52);

        DrawResetButton();
    }

} // Sim

