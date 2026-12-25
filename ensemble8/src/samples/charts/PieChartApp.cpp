// SPDX-License-Identifier: BSD-3-Clause
// PieChartApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/charts/pie/chart/PieChartApp.java.
#include <memory>

#include <CNAUI/scene/chart/PieChart.hpp>

#include "../../ChartPlayground.hpp"
#include "../../Sample.hpp"

using namespace cnaui::scene::chart;

namespace
{
    /// A circular chart divided into segments. The value of each segment represents a proportion of the total.
    class PieChartApp final : public ensemble::SampleApp
    {
    public:
        static std::shared_ptr<PieChart::DataList> generateData()
        {
            auto data = std::make_shared<PieChart::DataList>();
            data->addAll(
                    std::make_shared<PieChart::Data>("Sun", 20),
                    std::make_shared<PieChart::Data>("IBM", 12),
                    std::make_shared<PieChart::Data>("HP", 25),
                    std::make_shared<PieChart::Data>("Dell", 22),
                    std::make_shared<PieChart::Data>("Apple", 30));
            return data;
        }

        ensemble::ParentPtr createContent() override
        {
            chart = std::make_shared<PieChart>(generateData());
            chart->setClockwise(false);
            return chart;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return ensemble::playground::annotated({{"chart", chart.get()}}, R"(
                chart.data
                chart.clockwise
                chart.labelLineLength
                chart.labelsVisible
                chart.startAngle (max=360)
                chart.animated
                chart.legendSide
                chart.legendVisible
                chart.title
                chart.titleSide
            )");
        }

    private:
        std::shared_ptr<PieChart> chart;
    };

    const ensemble::Registration registration("Charts/Pie", "Pie Chart", [] { return std::make_shared<PieChartApp>(); });
}
