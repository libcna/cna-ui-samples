// SPDX-License-Identifier: BSD-3-Clause
// StackedAreaChartApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/charts/area/stacked/StackedAreaChartApp.java.
#include <memory>

#include <CNAUI/scene/chart/StackedAreaChart.hpp>
#include <CNAUI/scene/chart/NumberAxis.hpp>

#include "../../ChartPlayground.hpp"
#include "../../Sample.hpp"

using namespace cnaui::scene::chart;

namespace
{
    /// A sample that displays data in a stacked area chart.
    class StackedAreaChartApp final : public ensemble::SampleApp
    {
    public:
        using Chart = StackedAreaChart<double, double>;

        ensemble::ParentPtr createContent() override
        {
            xAxis = std::make_shared<NumberAxis>("X Values", 1.0, 9.0, 2.0);
            yAxis = std::make_shared<NumberAxis>("Y Values", 0.0, 30.0, 2.0);
            const auto series = [](const char* name, std::initializer_list<std::pair<double, double>> points) {
                auto data = std::make_shared<Chart::DataList>();
                for (const auto& [x, y] : points)
                    data->add(std::make_shared<Chart::Data>(x, y));
                return std::make_shared<Chart::Series>(name, data);
            };
            auto areaChartData = std::make_shared<Chart::SeriesList>();
            areaChartData->addAll(
                    series("Series 1", {{0, 4}, {2, 5}, {4, 4}, {6, 2}, {8, 6}, {10, 8}}),
                    series("Series 2", {{0, 8}, {2, 2}, {4, 9}, {6, 7}, {8, 5}, {10, 7}}),
                    series("Series 3", {{0, 2}, {2, 5}, {4, 8}, {6, 6}, {8, 9}, {10, 7}}));
            chart = std::make_shared<Chart>(xAxis, yAxis, areaChartData);
            return chart;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return ensemble::playground::annotated({{"chart", chart.get()}, {"xAxis", xAxis.get()}, {"yAxis", yAxis.get()}}, R"(
                chart.data
                - (name="xAxis")
                xAxis.autoRanging
                xAxis.forceZeroInRange
                xAxis.lowerBound (min=-10, max=10,step=1)
                xAxis.upperBound (min=-10, max=10,step=1)
                xAxis.tickUnit (max=10)
                xAxis.minorTickCount (max=16)
                xAxis.minorTickLength (max=15)
                xAxis.minorTickVisible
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
                yAxis.lowerBound (min=-10, max=20,step=1)
                yAxis.upperBound (min=-10, max=40,step=1)
                yAxis.tickUnit (max=10)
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
        std::shared_ptr<Chart> chart;
        std::shared_ptr<NumberAxis> xAxis;
        std::shared_ptr<NumberAxis> yAxis;
    };

    const ensemble::Registration registration("Charts/Area", "Stacked Area Chart", [] { return std::make_shared<StackedAreaChartApp>(); });
}
