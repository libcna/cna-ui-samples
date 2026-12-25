// SPDX-License-Identifier: BSD-3-Clause
// LiveScatterChartApp.java of Ensemble8 (Copyright (c) 2008, 2024, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/charts/scatter/animated/LiveScatterChartApp.java.
#include <cmath>
#include <memory>
#include <numbers>
#include <string>

#include <CNAUI/animation/Animation.hpp>
#include <CNAUI/animation/KeyFrame.hpp>
#include <CNAUI/animation/SequentialTransition.hpp>
#include <CNAUI/animation/Timeline.hpp>
#include <CNAUI/event/ActionEvent.hpp>
#include <CNAUI/scene/chart/NumberAxis.hpp>
#include <CNAUI/scene/chart/ScatterChart.hpp>
#include <CNAUI/scene/chart/XYChart.hpp>
#include <CNAUI/util/Duration.hpp>

#include "../../Sample.hpp"

using namespace cnaui::animation;
using namespace cnaui::scene::chart;
using cnaui::util::Duration;

namespace
{
    /// A live scatter chart.
    class LiveScatterChartApp final : public ensemble::SampleApp
    {
    public:
        using Chart = ScatterChart<double, double>;

        LiveScatterChartApp()
        {
            // create initial frames
            const KeyFrame initialFrames(Duration::millis(60), [this](cnaui::event::ActionEvent&) {
                const double nextY = std::sin(nextX * std::numbers::pi / 180) * 100;
                const auto data = std::make_shared<Chart::Data>(nextX, nextY);
                series->getData().add(data);
                nextX += 10;
            });
            auto initial = std::make_shared<Timeline>(initialFrames);
            initial->setCycleCount(200);
            // create follow-on frames
            const KeyFrame followingFrames(Duration::millis(60), [this](cnaui::event::ActionEvent&) {
                const double nextY = std::sin(nextX * std::numbers::pi / 180) * 100;
                const auto data = std::make_shared<Chart::Data>(nextX, nextY);
                series->getData().add(data);
                if (series->getData().size() > 54)
                    series->getData().remove(0);
                nextX += 10;
            });
            auto following = std::make_shared<Timeline>(followingFrames);
            following->setCycleCount(Animation::INDEFINITE);
            // create animation
            animation = std::make_shared<SequentialTransition>(initial, following);
        }

        ensemble::ParentPtr createContent() override
        {
            const auto xAxis = std::make_shared<NumberAxis>();
            const auto yAxis = std::make_shared<NumberAxis>(-100, 100, 10);
            xAxis->setForceZeroInRange(false);
            xAxis->setLabel("X Axis");
            xAxis->setAnimated(false);
            yAxis->setLabel("Y Axis");
            yAxis->setAutoRanging(false);
            // add starting data
            series = std::make_shared<Chart::Series>();
            series->setName("Sine Wave");
            series->getData().add(std::make_shared<Chart::Data>(5.0, 5.0));
            // setup chart
            const std::string liveScatterChartCss = ensemble::resource("/ensemble/samples/charts/scatter/animated/LiveScatterChart.css");
            auto sc = std::make_shared<Chart>(xAxis, yAxis);
            sc->getData().add(series);
            sc->getStylesheets().add(liveScatterChartCss);
            sc->setTitle("Animated Sine Wave ScatterChart");
            return sc;
        }

        void play() override { animation->play(); }
        void stop() override { animation->pause(); }

    private:
        std::shared_ptr<Chart::Series> series;
        double nextX = 0;
        std::shared_ptr<SequentialTransition> animation;
    };

    const ensemble::Registration registration("Charts/Scatter", "Live Scatter Chart", [] { return std::make_shared<LiveScatterChartApp>(); });
}
