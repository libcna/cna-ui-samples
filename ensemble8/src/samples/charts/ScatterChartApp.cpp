// SPDX-License-Identifier: BSD-3-Clause
// ScatterChartApp.java of Ensemble8 (Copyright (c) 2008, 2024, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/charts/scatter/chart/ScatterChartApp.java.
#include <memory>

#include <CNAUI/scene/chart/NumberAxis.hpp>
#include <CNAUI/scene/chart/ScatterChart.hpp>
#include <CNAUI/scene/chart/XYChart.hpp>

#include "../../ChartPlayground.hpp"
#include "../../Sample.hpp"

using namespace cnaui::scene::chart;

namespace
{
    /// A chart that displays plotted symbols for a series of data points. Useful for viewing the distribution of data to
    /// see if there is any pattern, indicating a correlation.
    class ScatterChartApp final : public ensemble::SampleApp
    {
    public:
        using Chart = ScatterChart<double, double>;

        ensemble::ParentPtr createContent() override
        {
            xAxis = std::make_shared<NumberAxis>("X-Axis", 0.0, 8.0, 1.0);
            yAxis = std::make_shared<NumberAxis>("Y-Axis", 0.0, 5.0, 1.0);
            auto series = std::make_shared<Chart::Series>();
            series->setName("Series 1");
            for (const auto& [x, y] : {std::pair{0.2, 3.5}, {0.7, 4.6}, {1.8, 1.7}, {2.1, 2.8}, {4.0, 2.2}, {4.1, 2.6}, {4.5, 2.0}, {6.0, 3.0}, {7.0, 2.0}, {7.8, 4.0}})
                series->getData().add(std::make_shared<Chart::Data>(x, y));
            chart = std::make_shared<Chart>(xAxis, yAxis);
            chart->getData().add(series);
            return chart;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return ensemble::playground::annotated({{"chart", chart.get()}, {"xAxis", xAxis.get()}, {"yAxis", yAxis.get()}}, R"(
                chart.data
                - (name="xAxis")
                xAxis.autoRanging
                xAxis.forceZeroInRange
                xAxis.lowerBound (min=-10, max=10, step=0.25)
                xAxis.upperBound (max=20, step=0.25)
                xAxis.tickUnit (max=10, step=0.25)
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
                yAxis.lowerBound (min=-5,max=5,step=0.25)
                yAxis.upperBound (max=10,step=0.25)
                yAxis.tickUnit (max=10,step=0.25)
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

    const ensemble::Registration registration("Charts/Scatter", "Scatter Chart", [] { return std::make_shared<ScatterChartApp>(); });
}
