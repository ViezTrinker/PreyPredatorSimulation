#ifndef SIMULATION_APP_H
#define SIMULATION_APP_H

/**
 * @file simulation_app.h
 * @brief PixelGameEngine application that renders the simulation and statistics UI.
 */

#include <string>
#include <utility>
#include <vector>

#include "olcPixelGameEngine.h"
#include "simulation_config.h"
#include "stats_tracker.h"
#include "world.h"

namespace Sim
{

    /**
     * @brief Main application window combining the simulation viewport and stats panel.
     */
    class SimulationApp : public olc::PixelGameEngine
    {
    public:
        /** @brief Configures the application title. */
        SimulationApp(void);

        /** @brief Initializes the world and statistics tracker. */
        bool OnUserCreate(void) override;

        /**
         * @brief Handles input, updates simulation state, and renders one frame.
         * @param elapsed Elapsed time in seconds since the previous frame.
         * @return True to keep the application running.
         */
        bool OnUserUpdate(float elapsed) override;

    private:
        /** @brief Processes keyboard and mouse input for spawning, killing, and reset. */
        void HandleInput(void);

        /** @brief Draws the simulation viewport, entities, and control hints. */
        void DrawSimulation(void);

        /** @brief Draws the right-hand statistics panel, plots, and reset button. */
        void DrawUiPanel(void);

        /**
         * @brief Draws current elapsed time and entity counts.
         * @param x Left edge of the text block in pixels.
         * @param y Top edge of the text block in pixels.
         */
        void DrawCounts(int x, int y);

        /**
         * @brief Draws the average genome statistics table.
         * @param x Left edge of the table in pixels.
         * @param y Top edge of the table in pixels; updated to the next free row on exit.
         */
        void DrawStatsTable(int x, int& y);

        /**
         * @brief Draws population and fruit count time-series plots.
         * @param x Left edge of the plot area in pixels.
         * @param y Top edge of the plot area in pixels.
         * @param width Plot area width in pixels.
         * @param height Plot area height in pixels.
         */
        void DrawPopulationPlots(int x, int y, int width, int height);

        /**
         * @brief Draws sight, speed, and combat average time-series plots.
         * @param x Left edge of the plot area in pixels.
         * @param y Top edge of the plot area in pixels.
         * @param width Plot area width in pixels.
         * @param height Plot area height in pixels.
         */
        void DrawStatPlots(int x, int y, int width, int height);

        /**
         * @brief Draws a generic two-series line plot inside a bordered panel.
         * @param position Top-left corner of the plot panel.
         * @param size Width and height of the plot panel.
         * @param title Plot heading text.
         * @param seriesA Primary time/value series.
         * @param seriesB Secondary time/value series; may be empty.
         * @param colorA Line color for the primary series.
         * @param colorB Line color for the secondary series.
         * @param labelA Legend label for the primary series.
         * @param labelB Legend label for the secondary series.
         */
        void DrawPlot(const olc::vi2d& position, const olc::vi2d& size, const std::string& title,
            const std::vector<std::pair<float, float>>& seriesA,
            const std::vector<std::pair<float, float>>& seriesB,
            olc::Pixel colorA, olc::Pixel colorB,
            const char* labelA, const char* labelB);

        /** @brief Draws the clickable reset button in the UI panel. */
        void DrawResetButton(void);

        /** @brief Returns true if the mouse cursor is over the reset button. */
        bool IsMouseOverResetButton(void) const;

        /** @brief Simulation state updated each frame. */
        World world;

        /** @brief History sampler used by the statistics panel and plots. */
        StatsTracker stats;

        /** @brief Top-left corner of the reset button in screen coordinates. */
        olc::vi2d resetButtonPos{ UiX + 20, AppHeight - 44 };

        /** @brief Width and height of the reset button in pixels. */
        olc::vi2d resetButtonSize{ 120, 28 };
    }; // SimulationApp

} // Sim

#endif // SIMULATION_APP_H
