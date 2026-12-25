// SPDX-License-Identifier: BSD-3-Clause
// StockLineChartApp.java of Ensemble8 (Copyright (c) 2008, 2024, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/charts/line/stock/StockLineChartApp.java.
#include <cmath>
#include <memory>
#include <random>
#include <string>

#include <CNAUI/animation/Animation.hpp>
#include <CNAUI/animation/KeyFrame.hpp>
#include <CNAUI/animation/Timeline.hpp>
#include <CNAUI/event/ActionEvent.hpp>
#include <CNAUI/scene/chart/LineChart.hpp>
#include <CNAUI/scene/chart/NumberAxis.hpp>
#include <CNAUI/scene/chart/XYChart.hpp>
#include <CNAUI/util/Duration.hpp>

#include "../../Sample.hpp"

using namespace cnaui::animation;
using namespace cnaui::scene::chart;
using cnaui::util::Duration;

namespace
{
    /// A simulated stock line chart.
    class StockLineChartApp final : public ensemble::SampleApp
    {
    public:
        using Chart = LineChart<double, double>;

        StockLineChartApp()
        {
            // 6 minutes data per frame
            const KeyFrame frame(Duration::millis(1000 / 60), [this](cnaui::event::ActionEvent&) {
                for (int count = 0; count < 6; count++)
                {
                    nextTime();
                    plotTime();
                }
            });

            // create timeline to add new data every 60th of second
            animation = std::make_shared<Timeline>();
            animation->getKeyFrames().add(frame);
            animation->setCycleCount(Animation::INDEFINITE);
        }

        ensemble::ParentPtr createContent() override
        {
            xAxis = std::make_shared<NumberAxis>(0, 24, 3);
            const auto yAxis = std::make_shared<NumberAxis>(0, 100, 10);
            chart = std::make_shared<Chart>(xAxis, yAxis);
            // setup chart
            const std::string stockLineChartCss = ensemble::resource("/ensemble/samples/charts/line/stock/StockLineChart.css");
            chart->getStylesheets().add(stockLineChartCss);
            chart->setCreateSymbols(false);
            chart->setAnimated(false);
            chart->setLegendVisible(false);
            chart->setTitle("ACME Company Stock");
            xAxis->setLabel("Time");
            xAxis->setForceZeroInRange(false);
            yAxis->setLabel("Share Price");
            yAxis->setTickLabelFormatter(std::make_shared<NumberAxis::DefaultFormatter>(*yAxis, "$"));
            // add starting data
            hourDataSeries = std::make_shared<Chart::Series>();
            hourDataSeries->setName("Hourly Data");
            minuteDataSeries = std::make_shared<Chart::Series>();
            minuteDataSeries->setName("Minute Data");
            // create some starting data
            hourDataSeries->getData().add(std::make_shared<Chart::Data>(timeInHours, prevY));
            minuteDataSeries->getData().add(std::make_shared<Chart::Data>(timeInHours, prevY));
            for (double m = 0; m < (60); m++)
            {
                nextTime();
                plotTime();
            }
            chart->getData().add(minuteDataSeries);
            chart->getData().add(hourDataSeries);
            return chart;
        }

        void play() override { animation->play(); }
        void stop() override { animation->pause(); }

    private:
        std::shared_ptr<Chart> chart;
        std::shared_ptr<Chart::Series> hourDataSeries;
        std::shared_ptr<Chart::Series> minuteDataSeries;
        std::shared_ptr<NumberAxis> xAxis;
        std::shared_ptr<Timeline> animation;
        double hours = 0;
        double minutes = 0;
        double timeInHours = 0;
        double prevY = 10;
        double y = 10;
        std::mt19937 engine{std::random_device{}()};

        double random() { return std::uniform_real_distribution<double>(0, 1)(engine); } // Math.random()

        void nextTime()
        {
            if (minutes == 59)
            {
                hours++;
                minutes = 0;
            }
            else
                minutes++;
            timeInHours = hours + ((1.0 / 60.0) * minutes);
        }

        void plotTime()
        {
            if (std::fmod(timeInHours, 1) == 0)
            {
                // change of hour
                const double oldY = y;
                y = prevY - 10 + (random() * 20);
                prevY = oldY;
                while (y < 10 || y > 90)
                    y = y - 10 + (random() * 20);
                hourDataSeries->getData().add(std::make_shared<Chart::Data>(timeInHours, prevY));
                // after 25hours delete old data
                if (timeInHours > 25)
                    hourDataSeries->getData().remove(0);
                // every hour after 24 move range 1 hour
                if (timeInHours > 24)
                {
                    xAxis->setLowerBound(xAxis->getLowerBound() + 1);
                    xAxis->setUpperBound(xAxis->getUpperBound() + 1);
                }
            }
            const double min = std::fmod(timeInHours, 1);
            const double randomPickVariance = random();
            auto& minuteList = minuteDataSeries->getData();
            if (randomPickVariance < 0.3)
            {
                const double minY = prevY + ((y - prevY) * min) - 4 + (random() * 8);
                minuteList.add(std::make_shared<Chart::Data>(timeInHours, minY));
            }
            else if (randomPickVariance < 0.7)
            {
                const double minY = prevY + ((y - prevY) * min) - 6 + (random() * 12);
                minuteList.add(std::make_shared<Chart::Data>(timeInHours, minY));
            }
            else if (randomPickVariance < 0.95)
            {
                const double minY = prevY + ((y - prevY) * min) - 10 + (random() * 20);
                minuteList.add(std::make_shared<Chart::Data>(timeInHours, minY));
            }
            else
            {
                const double minY = prevY + ((y - prevY) * min) - 15 + (random() * 30);
                minuteList.add(std::make_shared<Chart::Data>(timeInHours, minY));
            }
            // after 25hours delete old data
            if (timeInHours > 25)
                minuteList.remove(0);
        }
    };

    const ensemble::Registration registration("Charts/Line", "Stock Line Chart", [] { return std::make_shared<StockLineChartApp>(); });
}
