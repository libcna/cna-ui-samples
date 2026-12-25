// SPDX-License-Identifier: BSD-3-Clause
// CategoryLineChartApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/charts/line/category/CategoryLineChartApp.java.
#include <memory>
#include <string>

#include <CNAUI/scene/chart/CategoryAxis.hpp>
#include <CNAUI/scene/chart/LineChart.hpp>
#include <CNAUI/scene/chart/NumberAxis.hpp>
#include <CNAUI/scene/chart/XYChart.hpp>

#include "../../ChartPlayground.hpp"
#include "../../Sample.hpp"

using namespace cnaui::scene::chart;

namespace
{
    /// A line chart demonstrating a CategoryAxis implementation.
    class CategoryLineChartApp final : public ensemble::SampleApp
    {
    public:
        using Chart = LineChart<std::string, double>;

        ensemble::ParentPtr createContent() override
        {
            xAxis = std::make_shared<CategoryAxis>();
            yAxis = std::make_shared<NumberAxis>();
            chart = std::make_shared<Chart>(xAxis, yAxis);
            // setup chart
            chart->setTitle("LineChart with Category Axis");
            xAxis->setLabel("X Axis");
            yAxis->setLabel("Y Axis");
            // add starting data
            auto series = std::make_shared<Chart::Series>();
            series->setName("Data Series 1");
            series->getData().add(std::make_shared<Chart::Data>(CATEGORIES[0], 50.0));
            series->getData().add(std::make_shared<Chart::Data>(CATEGORIES[1], 80.0));
            series->getData().add(std::make_shared<Chart::Data>(CATEGORIES[2], 90.0));
            series->getData().add(std::make_shared<Chart::Data>(CATEGORIES[3], 30.0));
            series->getData().add(std::make_shared<Chart::Data>(CATEGORIES[4], 122.0));
            series->getData().add(std::make_shared<Chart::Data>(CATEGORIES[5], 10.0));
            chart->getData().add(series);
            return chart;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return ensemble::playground::annotated({{"chart", chart.get()}, {"xAxis", xAxis.get()}, {"yAxis", yAxis.get()}}, R"(
                chart.data
                - (name="xAxis")
                xAxis.autoRanging
                xAxis.gapStartAndEnd
                xAxis.startMargin
                xAxis.endMargin
                xAxis.animated
                xAxis.label
                xAxis.side
                xAxis.tickLabelFill
                xAxis.tickLabelGap
                xAxis.tickLabelRotation (min=-180,max=180,step=1)
                xAxis.tickLabelsVisible
                xAxis.tickLength
                xAxis.tickMarkVisible
                - (name="yAxis")
                yAxis.autoRanging
                yAxis.forceZeroInRange
                yAxis.lowerBound (min=-100,step=1)
                yAxis.upperBound (max=200,step=1)
                yAxis.tickUnit (step=1)
                yAxis.minorTickCount (max=16)
                yAxis.minorTickLength (max=15)
                yAxis.minorTickVisible
                yAxis.animated
                yAxis.label
                yAxis.side
                yAxis.tickLabelFill
                yAxis.tickLabelGap
                yAxis.tickLabelRotation (min=-180,max=180,step=1)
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
        static constexpr const char* CATEGORIES[] = {"Alpha", "Beta", "RC1", "RC2", "1.0", "1.1"};
        std::shared_ptr<Chart> chart;
        std::shared_ptr<CategoryAxis> xAxis;
        std::shared_ptr<NumberAxis> yAxis;
    };

    const ensemble::Registration registration("Charts/Line", "Category Line Chart", [] { return std::make_shared<CategoryLineChartApp>(); });
}
