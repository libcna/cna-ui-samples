// SPDX-License-Identifier: BSD-3-Clause
// BarChartApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/charts/bar/chart/BarChartApp.java.
#include <memory>
#include <string>

#include <CNAUI/scene/chart/BarChart.hpp>
#include <CNAUI/scene/chart/CategoryAxis.hpp>
#include <CNAUI/scene/chart/NumberAxis.hpp>

#include "../../ChartPlayground.hpp"
#include "../../Sample.hpp"

using namespace cnaui::scene::chart;

namespace
{
    /// A sample that displays data in a bar chart.
    class BarChartApp final : public ensemble::SampleApp
    {
    public:
        using Chart = BarChart<std::string, double>;

        ensemble::ParentPtr createContent() override
        {
            const std::string years[] = {"2007", "2008", "2009"};
            xAxis = std::make_shared<CategoryAxis>();
            xAxis->getCategories().setAll(years[0], years[1], years[2]);
            yAxis = std::make_shared<NumberAxis>("Units Sold", 0.0, 3000.0, 1000.0);
            const auto series = [&](const char* name, double a, double b, double c) {
                auto data = std::make_shared<Chart::DataList>();
                data->addAll(std::make_shared<Chart::Data>(years[0], a), std::make_shared<Chart::Data>(years[1], b), std::make_shared<Chart::Data>(years[2], c));
                return std::make_shared<Chart::Series>(name, data);
            };
            auto barChartData = std::make_shared<Chart::SeriesList>();
            barChartData->addAll(
                    series("Apples", 567, 1292, 1292),
                    series("Lemons", 956, 1665, 2559),
                    series("Oranges", 1154, 1927, 2774));
            chart = std::make_shared<Chart>(xAxis, yAxis, barChartData, 25.0);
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
                yAxis.lowerBound (min=-1000,max=3000,step=1)
                yAxis.upperBound (max=4000,step=1)
                yAxis.tickUnit (max=3000,step=1)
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
        std::shared_ptr<CategoryAxis> xAxis;
        std::shared_ptr<NumberAxis> yAxis;
    };

    const ensemble::Registration registration("Charts/Bar", "Bar Chart", [] { return std::make_shared<BarChartApp>(); });
}
