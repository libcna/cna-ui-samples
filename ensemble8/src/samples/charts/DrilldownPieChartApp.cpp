// SPDX-License-Identifier: BSD-3-Clause
// DrilldownPieChartApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/charts/pie/drilldown/DrilldownPieChartApp.java.
#include <memory>
#include <string>

#include <CNAUI/scene/chart/PieChart.hpp>
#include <CNAUI/scene/input/MouseEvent.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene::chart;
using Data = PieChart::Data;

namespace
{
    /// A pie chart that provides the ability to drill down through data. Selecting a segment in the initial pie chart
    /// causes the pie chart to display detailed data for the selected segment.
    class DrilldownPieChartApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            std::shared_ptr<Data> A, B, C, D;
            data = std::make_shared<PieChart::DataList>();
            data->addAll(A = std::make_shared<Data>("A", 20),
                         B = std::make_shared<Data>("B", 30),
                         C = std::make_shared<Data>("C", 10),
                         D = std::make_shared<Data>("D", 40));
            const auto pie = std::make_shared<PieChart>(data);
            const std::string drillDownChartCss = ensemble::resource("/ensemble/samples/charts/pie/drilldown/DrilldownChart.css");
            pie->getStylesheets().add(drillDownChartCss);
            setDrilldownData(pie, *A, "a");
            setDrilldownData(pie, *B, "b");
            setDrilldownData(pie, *C, "c");
            setDrilldownData(pie, *D, "d");
            return pie;
        }

    private:
        std::shared_ptr<PieChart::DataList> data;

        static void setDrilldownData(const std::shared_ptr<PieChart>& pie, const Data& data, const std::string& labelPrefix)
        {
            // the handler holds the chart by a plain pointer: the chart holds the slice whose node holds the handler
            data.getNode()->setOnMouseClicked([pie = pie.get(), labelPrefix](cnaui::scene::input::MouseEvent&) {
                auto drilled = std::make_shared<PieChart::DataList>();
                drilled->addAll(
                        std::make_shared<Data>(labelPrefix + "-1", 7),
                        std::make_shared<Data>(labelPrefix + "-2", 2),
                        std::make_shared<Data>(labelPrefix + "-3", 5),
                        std::make_shared<Data>(labelPrefix + "-4", 3),
                        std::make_shared<Data>(labelPrefix + "-5", 2));
                pie->setData(drilled);
            });
        }
    };

    const ensemble::Registration registration("Charts/Pie", "Drilldown Pie Chart", [] { return std::make_shared<DrilldownPieChartApp>(); });
}
