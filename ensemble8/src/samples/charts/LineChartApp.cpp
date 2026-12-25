// SPDX-License-Identifier: BSD-3-Clause
// LineChartApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/charts/line/chart/LineChartApp.java.
#include <memory>

#include <CNAUI/scene/chart/LineChart.hpp>
#include <CNAUI/scene/chart/NumberAxis.hpp>
#include <CNAUI/scene/chart/XYChart.hpp>

#include "../../ChartPlayground.hpp"
#include "../../Sample.hpp"

using namespace cnaui::scene::chart;

namespace
{
    /// A chart in which lines connect a series of data points. Useful for viewing data trends over time.
    class LineChartApp final : public ensemble::SampleApp
    {
    public:
        using Chart = LineChart<double, double>;

        ensemble::ParentPtr createContent() override
        {
            xAxis = std::make_shared<NumberAxis>("Values for X-Axis", 0, 3, 1);
            yAxis = std::make_shared<NumberAxis>("Values for Y-Axis", 0, 3, 1);
            const auto series = [](const char* name, std::initializer_list<std::pair<double, double>> points) {
                auto data = std::make_shared<Chart::DataList>();
                for (const auto& [x, y] : points)
                    data->add(std::make_shared<Chart::Data>(x, y));
                return std::make_shared<Chart::Series>(name, data);
            };
            auto lineChartData = std::make_shared<Chart::SeriesList>();
            lineChartData->addAll(
                    series("Series 1", {{0.0, 1.0}, {1.2, 1.4}, {2.2, 1.9}, {2.7, 2.3}, {2.9, 0.5}}),
                    series("Series 2", {{0.0, 1.6}, {0.8, 0.4}, {1.4, 2.9}, {2.1, 1.3}, {2.6, 0.9}}));
            chart = std::make_shared<Chart>(xAxis, yAxis, lineChartData);
            return chart;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return ensemble::playground::annotated({{"chart", chart.get()}, {"xAxis", xAxis.get()}, {"yAxis", yAxis.get()}}, R"(
                chart.data
                - (name="xAxis")
                xAxis.autoRanging
                xAxis.forceZeroInRange
                xAxis.lowerBound (min=-10,max=10,step=0.2)
                xAxis.upperBound (max=10,step=0.2)
                xAxis.tickUnit (max=3,step=0.2)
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
                yAxis.lowerBound (min=-5,max=5,step=0.2)
                yAxis.upperBound (max=10,step=0.2)
                yAxis.tickUnit (max=3,step=0.2)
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

    const ensemble::Registration registration("Charts/Line", "Line Chart", [] { return std::make_shared<LineChartApp>(); });
}
