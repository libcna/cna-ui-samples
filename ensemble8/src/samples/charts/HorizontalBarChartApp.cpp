// SPDX-License-Identifier: BSD-3-Clause
// HorizontalBarChartApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/charts/bar/horizontal/HorizontalBarChartApp.java.
#include <memory>
#include <string>

#include <CNAUI/scene/chart/BarChart.hpp>
#include <CNAUI/scene/chart/CategoryAxis.hpp>
#include <CNAUI/scene/chart/NumberAxis.hpp>
#include <CNAUI/scene/chart/XYChart.hpp>

#include "../../ChartPlayground.hpp"
#include "../../Sample.hpp"

using namespace cnaui::scene::chart;

namespace
{
    /// Horizontal bar chart with a variety of actions and settable properties for experimenting with the charts features.
    class HorizontalBarChartApp final : public ensemble::SampleApp
    {
    public:
        using Chart = BarChart<double, std::string>;

        ensemble::ParentPtr createContent() override
        {
            const std::string years[] = {"2007", "2008", "2009"};
            xAxis = std::make_shared<NumberAxis>();
            yAxis = std::make_shared<CategoryAxis>();
            chart = std::make_shared<Chart>(xAxis, yAxis);
            chart->setTitle("Horizontal Bar Chart Example");
            yAxis->setLabel("Year");
            yAxis->getCategories().setAll(years[0], years[1], years[2]);
            xAxis->setLabel("Price");

            // add starting data
            const auto series = [&](const char* name, double a, double b, double c) {
                auto result = std::make_shared<Chart::Series>();
                result->setName(name);
                result->getData().addAll(
                        std::make_shared<Chart::Data>(a, years[0]),
                        std::make_shared<Chart::Data>(b, years[1]),
                        std::make_shared<Chart::Data>(c, years[2]));
                return result;
            };
            auto series1 = series("Data Series 1", 567, 1292, 2180);
            auto series2 = series("Data Series 2", 956, 1665, 2450);
            auto series3 = series("Data Series 3", 800, 1000, 2800);
            chart->getData().add(series1);
            chart->getData().add(series2);
            chart->getData().add(series3);
            return chart;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return ensemble::playground::annotated({{"chart", chart.get()}, {"xAxis", xAxis.get()}, {"yAxis", yAxis.get()}}, R"(
                chart.data
                - (name="xAxis")
                xAxis.autoRanging
                xAxis.forceZeroInRange
                xAxis.lowerBound (min=-1000,max=3000,step=1)
                xAxis.upperBound (max=4000,step=1)
                xAxis.tickUnit (max=3000,step=1)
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
                yAxis.gapStartAndEnd
                yAxis.startMargin
                yAxis.endMargin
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
        std::shared_ptr<CategoryAxis> yAxis;
    };

    const ensemble::Registration registration("Charts/Bar", "Horizontal Bar Chart", [] { return std::make_shared<HorizontalBarChartApp>(); });
}
