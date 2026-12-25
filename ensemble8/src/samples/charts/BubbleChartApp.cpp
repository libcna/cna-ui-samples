// SPDX-License-Identifier: BSD-3-Clause
// BubbleChartApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/charts/bubble/BubbleChartApp.java.
#include <any>
#include <memory>
#include <random>
#include <string>

#include <CNAUI/scene/chart/BubbleChart.hpp>
#include <CNAUI/scene/chart/NumberAxis.hpp>
#include <CNAUI/scene/chart/XYChart.hpp>

#include "../../ChartPlayground.hpp"
#include "../../Sample.hpp"

using namespace cnaui::scene::chart;

namespace
{
    /// An advanced bubble chart with a variety of actions and settable properties.
    class BubbleChartApp final : public ensemble::SampleApp
    {
    public:
        using Chart = BubbleChart<double, double>;

        ensemble::ParentPtr createContent() override
        {
            chart = createChart();
            return chart;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return ensemble::playground::annotated({{"chart", chart.get()}, {"xAxis", xAxis.get()}, {"yAxis", yAxis.get()}}, R"(
                chart.data
                - (name="xAxis")
                xAxis.autoRanging
                xAxis.forceZeroInRange
                xAxis.lowerBound (min=-100,max=100,step=1)
                xAxis.upperBound (min=0,max=200,step=1)
                xAxis.tickUnit (step=1)
                xAxis.minorTickCount (max=16)
                xAxis.minorTickLength (max=15)
                xAxis.minorTickVisible
                xAxis.animated
                xAxis.label
                xAxis.side
                xAxis.tickLabelFill
                xAxis.tickLabelGap
                xAxis.tickLabelRotation (min=-180,max=180)
                xAxis.tickLabelsVisible
                xAxis.tickLength
                xAxis.tickMarkVisible
                - (name="yAxis")
                yAxis.autoRanging
                yAxis.forceZeroInRange
                yAxis.lowerBound (min=-100,max=100,step=1)
                yAxis.upperBound (min=0,max=200,step=1)
                yAxis.tickUnit (step=1)
                yAxis.minorTickCount (max=16)
                yAxis.minorTickLength (max=15)
                yAxis.minorTickVisible
                yAxis.animated
                yAxis.label
                yAxis.side
                yAxis.tickLabelFill
                yAxis.tickLabelGap
                yAxis.tickLabelRotation (min=-180,max=180)
                yAxis.tickLabelsVisible
                yAxis.tickLength
                yAxis.tickMarkVisible
                - (name="chart")
                chart.horizontalGridLinesVisible
                chart.horizontalZeroLineVisible
                chart.verticalGridLinesVisible
                chart.verticalZeroLineVisible
                chart.animated
                chart.legendSide
                chart.legendVisible
                chart.title
                chart.titleSide
            )");
        }

    private:
        std::shared_ptr<Chart> chart;
        std::shared_ptr<NumberAxis> xAxis;
        std::shared_ptr<NumberAxis> yAxis;
        std::mt19937 engine{std::random_device{}()};

        double random() { return std::uniform_real_distribution<double>(0, 1)(engine); } // Math.random()

        std::shared_ptr<Chart> createChart()
        {
            xAxis = std::make_shared<NumberAxis>();
            yAxis = std::make_shared<NumberAxis>();
            auto bc = std::make_shared<Chart>(xAxis, yAxis);
            // setup chart
            const std::string bubbleChartCss = ensemble::resource("/ensemble/samples/charts/bubble/BubbleChart.css");
            bc->getStylesheets().add(bubbleChartCss);
            bc->setTitle("Advanced BubbleChart");
            xAxis->setLabel("X Axis");
            yAxis->setLabel("Y Axis");
            // add starting data
            auto series1 = std::make_shared<Chart::Series>();
            series1->setName("Data Series 1");
            for (int i = 0; i < 20; i++)
                series1->getData().add(std::make_shared<Chart::Data>(random() * 100, random() * 100, std::any(random() * 10)));
            auto series2 = std::make_shared<Chart::Series>();
            series2->setName("Data Series 2");
            for (int i = 0; i < 20; i++)
                series2->getData().add(std::make_shared<Chart::Data>(random() * 100, random() * 100, std::any(random() * 10)));
            bc->getData().addAll(series1, series2);
            return bc;
        }
    };

    const ensemble::Registration registration("Charts", "Bubble Chart", [] { return std::make_shared<BubbleChartApp>(); });
}
