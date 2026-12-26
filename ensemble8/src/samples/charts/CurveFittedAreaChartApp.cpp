// SPDX-License-Identifier: BSD-3-Clause
// CurveFittedAreaChartApp.java and CurveFittedAreaChart.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its
// affiliates; BSD 3-Clause, see ../../../LICENSE), ported to CNAUI. The originals are in
// java/ensemble/samples/charts/area/curvefitted/.
#include <memory>
#include <utility>
#include <vector>

#include <CNAUI/geometry/Point2D.hpp>
#include <CNAUI/scene/Group.hpp>
#include <CNAUI/scene/chart/AreaChart.hpp>
#include <CNAUI/scene/chart/NumberAxis.hpp>
#include <CNAUI/scene/shape/Path.hpp>

#include "../../ChartPlayground.hpp"
#include "../../Sample.hpp"

using namespace cnaui;
using namespace cnaui::scene;
using namespace cnaui::scene::chart;
using geometry::Point2D;

namespace
{
    /// AreaChart - Plots the area between the line that connects the data points and the 0 line on the Y axis. This
    /// version uses curve fitting to draw a smooth curve through the points.
    class CurveFittedAreaChart final : public AreaChart<double, double>
    {
    public:
        CurveFittedAreaChart(std::shared_ptr<NumberAxis> xAxis, std::shared_ptr<NumberAxis> yAxis) : AreaChart(std::move(xAxis), std::move(yAxis)) {}

        /// Solves the tridiagonal system for the first control points; returns the first and the second control points.
        static std::pair<std::vector<Point2D>, std::vector<Point2D>> curveControlPoints(const std::vector<Point2D>& data)
        {
            std::vector<Point2D> firstControlPoints;
            std::vector<Point2D> secondControlPoints;
            const int n = static_cast<int>(data.size()) - 1;
            if (n == 1)
            { // Special case: Bezier curve should be a straight line.
                // 3P1 = 2P0 + P3
                firstControlPoints.emplace_back((2 * data[0].getX() + data[1].getX()) / 3, (2 * data[0].getY() + data[1].getY()) / 3);
                // P2 = 2P1 – P0
                secondControlPoints.emplace_back(2 * firstControlPoints[0].getX() - data[0].getX(), 2 * firstControlPoints[0].getY() - data[0].getY());
                return {firstControlPoints, secondControlPoints};
            }

            // Calculate first Bezier control points
            // Right hand side vector
            std::vector<double> rhs(static_cast<std::size_t>(n));

            // Set right hand side X values
            for (int i = 1; i < n - 1; ++i)
                rhs[i] = 4 * data[i].getX() + 2 * data[i + 1].getX();
            rhs[0] = data[0].getX() + 2 * data[1].getX();
            rhs[n - 1] = (8 * data[n - 1].getX() + data[n].getX()) / 2.0;
            // Get first control points X-values
            const auto x = GetFirstControlPoints(rhs);

            // Set right hand side Y values
            for (int i = 1; i < n - 1; ++i)
                rhs[i] = 4 * data[i].getY() + 2 * data[i + 1].getY();
            rhs[0] = data[0].getY() + 2 * data[1].getY();
            rhs[n - 1] = (8 * data[n - 1].getY() + data[n].getY()) / 2.0;
            // Get first control points Y-values
            const auto y = GetFirstControlPoints(rhs);

            // Fill output arrays.
            for (int i = 0; i < n; ++i)
            {
                // First control point
                firstControlPoints.emplace_back(x[i], y[i]);
                // Second control point
                if (i < n - 1)
                    secondControlPoints.emplace_back(2 * data[i + 1].getX() - x[i + 1], 2 * data[i + 1].getY() - y[i + 1]);
                else
                    secondControlPoints.emplace_back((data[n].getX() + x[n - 1]) / 2, (data[n].getY() + y[n - 1]) / 2);
            }
            return {firstControlPoints, secondControlPoints};
        }

    protected:
        void layoutPlotChildren() override
        {
            AreaChart::layoutPlotChildren();
            for (int index = 0; index < getDataSize(); index++)
            {
                const auto& series = getData().get(index);
                auto& seriesGroup = static_cast<Group&>(*series->getNode());
                auto& seriesLine = static_cast<shape::Path&>(*seriesGroup.getChildren().get(1));
                auto& fillPath = static_cast<shape::Path&>(*seriesGroup.getChildren().get(0));
                smooth(seriesLine.getElements(), fillPath.getElements());
            }
        }

    private:
        using Elements = collections::ObservableList<std::shared_ptr<shape::PathElement>>;

        [[nodiscard]] int getDataSize() const { return getData().size(); }

        static void smooth(Elements& strokeElements, Elements& fillElements)
        {
            // as we do not have direct access to the data, first recreate the list of all the data points we have
            std::vector<Point2D> points(static_cast<std::size_t>(strokeElements.size()));
            for (int i = 0; i < strokeElements.size(); i++)
            {
                const auto& element = strokeElements.get(i);
                if (const auto* move = dynamic_cast<const shape::MoveTo*>(element.get()))
                    points[i] = Point2D(move->getX(), move->getY());
                else if (const auto* line = dynamic_cast<const shape::LineTo*>(element.get()))
                    points[i] = Point2D(line->getX(), line->getY());
            }
            // next we need to know the zero Y value
            const double zeroY = static_cast<const shape::MoveTo&>(*fillElements.get(0)).getY();
            // now clear and rebuild elements
            strokeElements.clear();
            fillElements.clear();
            const auto [firstControls, secondControls] = curveControlPoints(points);
            // start both paths
            strokeElements.add(std::make_shared<shape::MoveTo>(points[0].getX(), points[0].getY()));
            fillElements.add(std::make_shared<shape::MoveTo>(points[0].getX(), zeroY));
            fillElements.add(std::make_shared<shape::LineTo>(points[0].getX(), points[0].getY()));
            // add curves
            for (std::size_t i = 1; i < points.size(); i++)
            {
                const std::size_t ci = i - 1;
                strokeElements.add(std::make_shared<shape::CubicCurveTo>(firstControls[ci].getX(), firstControls[ci].getY(), secondControls[ci].getX(),
                                                                         secondControls[ci].getY(), points[i].getX(), points[i].getY()));
                fillElements.add(std::make_shared<shape::CubicCurveTo>(firstControls[ci].getX(), firstControls[ci].getY(), secondControls[ci].getX(),
                                                                       secondControls[ci].getY(), points[i].getX(), points[i].getY()));
            }
            // end the paths
            fillElements.add(std::make_shared<shape::LineTo>(points.back().getX(), zeroY));
            fillElements.add(std::make_shared<shape::ClosePath>());
        }

        static std::vector<double> GetFirstControlPoints(const std::vector<double>& rhs)
        {
            const std::size_t n = rhs.size();
            std::vector<double> x(n);   // Solution vector.
            std::vector<double> tmp(n); // Temp workspace.
            double b = 2.0;
            x[0] = rhs[0] / b;
            for (std::size_t i = 1; i < n; i++)
            { // Decomposition and forward substitution.
                tmp[i] = 1 / b;
                b = (i < n - 1 ? 4.0 : 3.5) - tmp[i];
                x[i] = (rhs[i] - x[i - 1]) / b;
            }
            for (std::size_t i = 1; i < n; i++)
                x[n - i - 1] -= tmp[n - i] * x[n - i]; // Backsubstitution.
            return x;
        }
    };

    /// An area chart that demonstrates curve fitting. Styling is done through CSS.
    class CurveFittedAreaChartApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            const std::string curveFittedChartCss = ensemble::resource("/ensemble/samples/charts/area/curvefitted/CurveFittedAreaChart.css");
            auto series = std::make_shared<CurveFittedAreaChart::Series>();
            series->getData().addAll(std::make_shared<CurveFittedAreaChart::Data>(0, 950), std::make_shared<CurveFittedAreaChart::Data>(2000, 100),
                                     std::make_shared<CurveFittedAreaChart::Data>(5000, 200), std::make_shared<CurveFittedAreaChart::Data>(7500, 180),
                                     std::make_shared<CurveFittedAreaChart::Data>(10000, 100));
            xAxis = std::make_shared<NumberAxis>(0, 10000, 2500);
            yAxis = std::make_shared<NumberAxis>(0, 1000, 200);
            chart = std::make_shared<CurveFittedAreaChart>(xAxis, yAxis);
            chart->setLegendVisible(false);
            chart->setHorizontalGridLinesVisible(false);
            chart->setVerticalGridLinesVisible(false);
            chart->setAlternativeColumnFillVisible(false);
            chart->setAlternativeRowFillVisible(false);
            chart->getStylesheets().add(curveFittedChartCss);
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
                xAxis.lowerBound (min=-10000,max=10000,step=1)
                xAxis.upperBound (min=-10000,max=10000,step=1)
                xAxis.tickUnit (max=10000,step=1)
                xAxis.minorTickCount (max=16)
                xAxis.minorTickLength (max=15)
                xAxis.minorTickVisible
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
                yAxis.lowerBound (min=-1000, max=1000,step=1)
                yAxis.upperBound (min=-1000, max=2000,step=1)
                yAxis.tickUnit (max=1000,step=1)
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
        std::shared_ptr<CurveFittedAreaChart> chart;
        std::shared_ptr<NumberAxis> xAxis;
        std::shared_ptr<NumberAxis> yAxis;
    };

    const ensemble::Registration registration("Charts/Area", "Curve-Fitted Area Chart", [] { return std::make_shared<CurveFittedAreaChartApp>(); });
}
