// SPDX-License-Identifier: BSD-3-Clause
// ImageBarChartApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/charts/bar/image/ImageBarChartApp.java.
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
    /// A bar chart that uses CSS to display stacks of car images to indicate data values for categories.
    class ImageBarChartApp final : public ensemble::SampleApp
    {
    public:
        using Chart = BarChart<std::string, double>;

        ensemble::ParentPtr createContent() override
        {
            const std::string imageBarChartCss = ensemble::resource("/ensemble/samples/charts/bar/image/ImageBarChart.css");
            xAxis = std::make_shared<CategoryAxis>();
            yAxis = std::make_shared<NumberAxis>();
            chart = std::make_shared<Chart>(xAxis, yAxis);
            chart->setLegendVisible(false);
            chart->getStylesheets().add(imageBarChartCss);
            auto data = std::make_shared<Chart::DataList>();
            data->addAll(
                    std::make_shared<Chart::Data>("SUV", 120.0),
                    std::make_shared<Chart::Data>("Sedan", 50.0),
                    std::make_shared<Chart::Data>("Truck", 180.0),
                    std::make_shared<Chart::Data>("Van", 20.0));
            chart->getData().add(std::make_shared<Chart::Series>("Sales Per Product", data));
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
                yAxis.lowerBound (min=-100,max=0,step=1)
                yAxis.upperBound (max=200,step=1)
                yAxis.tickUnit (step=1)
                yAxis.minorTickCount (max=16)
                yAxis.minorTickLength (max=15)
                yAxis.minorTickVisible
                yAxis.animated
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

    const ensemble::Registration registration("Charts/Bar", "Image Bar Chart", [] { return std::make_shared<ImageBarChartApp>(); });
}
