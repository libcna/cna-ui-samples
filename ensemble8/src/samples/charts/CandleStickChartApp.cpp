// SPDX-License-Identifier: BSD-3-Clause
// CandleStickChartApp.java, CandleStickChart.java, Candle.java, CandleStickExtraValues.java and TooltipContent.java of
// Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE), ported to CNAUI.
// The originals are in java/ensemble/samples/charts/candlestick/.
#include <any>
#include <format>
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/animation/FadeTransition.hpp>
#include <CNAUI/scene/Group.hpp>
#include <CNAUI/scene/chart/NumberAxis.hpp>
#include <CNAUI/scene/chart/XYChart.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/control/Tooltip.hpp>
#include <CNAUI/scene/layout/GridPane.hpp>
#include <CNAUI/scene/layout/Region.hpp>
#include <CNAUI/scene/shape/Line.hpp>
#include <CNAUI/scene/shape/Path.hpp>
#include <CNAUI/util/Duration.hpp>

#include "../../ChartPlayground.hpp"
#include "../../Sample.hpp"

using namespace cnaui;
using namespace cnaui::scene;
using namespace cnaui::scene::chart;

namespace
{
    /// Data extra values for storing close, high and low.
    class CandleStickExtraValues
    {
    public:
        CandleStickExtraValues(double close, double high, double low, double average) : close_(close), high_(high), low_(low), average_(average) {}
        [[nodiscard]] double getClose() const { return close_; }
        [[nodiscard]] double getHigh() const { return high_; }
        [[nodiscard]] double getLow() const { return low_; }
        [[nodiscard]] double getAverage() const { return average_; }
        [[nodiscard]] std::string toString() const
        {
            return std::format("CandleStickExtraValues{{close={:f}, high={:f}, low={:f}, average={:f}}}", close_, high_, low_, average_);
        }

    private:
        double close_, high_, low_, average_;
    };

    /// The content for candle tool tips.
    class TooltipContent final : public layout::GridPane
    {
    public:
        TooltipContent()
        {
            auto open = std::make_shared<control::Label>("OPEN:");
            auto close = std::make_shared<control::Label>("CLOSE:");
            auto high = std::make_shared<control::Label>("HIGH:");
            auto low = std::make_shared<control::Label>("LOW:");
            for (const auto& label : {open, close, high, low})
                label->getStyleClass().add("candlestick-tooltip-label");
            setConstraints(*open, 0, 0);
            setConstraints(*openValue, 1, 0);
            setConstraints(*close, 0, 1);
            setConstraints(*closeValue, 1, 1);
            setConstraints(*high, 0, 2);
            setConstraints(*highValue, 1, 2);
            setConstraints(*low, 0, 3);
            setConstraints(*lowValue, 1, 3);
            getChildren().addAll(open, openValue, close, closeValue, high, highValue, low, lowValue);
        }

        void update(double open, double close, double high, double low)
        {
            openValue->setText(toString(open));
            closeValue->setText(toString(close));
            highValue->setText(toString(high));
            lowValue->setText(toString(low));
        }

    private:
        std::shared_ptr<control::Label> openValue = std::make_shared<control::Label>();
        std::shared_ptr<control::Label> closeValue = std::make_shared<control::Label>();
        std::shared_ptr<control::Label> highValue = std::make_shared<control::Label>();
        std::shared_ptr<control::Label> lowValue = std::make_shared<control::Label>();

        static std::string toString(double value) // Double.toString() for the values of the sample
        {
            auto text = std::format("{}", value);
            return text.find_first_of(".e") == std::string::npos ? text + ".0" : text;
        }
    };

    /// Candle node used for drawing a candle.
    class Candle final : public Group
    {
    public:
        Candle(std::string seriesStyleClass, std::string dataStyleClass) : seriesStyleClass(std::move(seriesStyleClass)), dataStyleClass(std::move(dataStyleClass))
        {
            setAutoSizeChildren(false);
            getChildren().addAll(highLowLine, bar);
            updateStyleClasses();
            tooltip->setGraphic(std::make_shared<TooltipContent>());
            control::Tooltip::install(*bar, tooltip);
        }

        void setSeriesAndDataStyleClasses(std::string series, std::string data)
        {
            seriesStyleClass = std::move(series);
            dataStyleClass = std::move(data);
            updateStyleClasses();
        }

        void update(double closeOffset, double highOffset, double lowOffset, double candleWidth)
        {
            openAboveClose = closeOffset > 0;
            updateStyleClasses();
            highLowLine->setStartY(highOffset);
            highLowLine->setEndY(lowOffset);
            if (candleWidth == -1)
                candleWidth = bar->prefWidth(-1);
            if (openAboveClose)
                bar->resizeRelocate(-candleWidth / 2, 0, candleWidth, closeOffset);
            else
                bar->resizeRelocate(-candleWidth / 2, closeOffset, candleWidth, -closeOffset);
        }

        void updateTooltip(double open, double close, double high, double low)
        {
            static_cast<TooltipContent&>(*tooltip->getGraphic()).update(open, close, high, low);
        }

    private:
        std::shared_ptr<shape::Line> highLowLine = std::make_shared<shape::Line>();
        std::shared_ptr<layout::Region> bar = std::make_shared<layout::Region>();
        std::string seriesStyleClass;
        std::string dataStyleClass;
        bool openAboveClose = true;
        std::shared_ptr<control::Tooltip> tooltip = std::make_shared<control::Tooltip>();

        void updateStyleClasses()
        {
            const std::string aboveClose = openAboveClose ? "open-above-close" : "close-above-open";
            getStyleClass().setAll("candlestick-candle", seriesStyleClass, dataStyleClass);
            highLowLine->getStyleClass().setAll("candlestick-line", seriesStyleClass, dataStyleClass, aboveClose);
            bar->getStyleClass().setAll("candlestick-bar", seriesStyleClass, dataStyleClass, aboveClose);
        }
    };

    /// A candlestick chart is a style of bar-chart used primarily to describe price movements of a security, derivative,
    /// or currency over time. The data series used to create a candle stick chart is a sequence of data items; each item
    /// stores its open value as its y value and the close, high, low and average values as its extra value.
    class CandleStickChart final : public XYChart<double, double>
    {
    public:
        CandleStickChart(std::shared_ptr<NumberAxis> xAxis, std::shared_ptr<NumberAxis> yAxis) : XYChart(xAxis, yAxis)
        {
            getStylesheets().add(ensemble::resource("/ensemble/samples/charts/candlestick/CandleStickChart.css"));
            setAnimated(false);
            xAxis->setAnimated(false);
            yAxis->setAnimated(false);
        }

    protected:
        /// Called to update and layout the content for the plot.
        void layoutPlotChildren() override
        {
            // update candle positions
            for (const auto& series : getData())
            {
                const auto items = getDisplayedDataIterator(*series);
                auto* seriesPath = dynamic_cast<shape::Path*>(series->getNode().get());
                if (seriesPath != nullptr)
                    seriesPath->getElements().clear();
                for (const auto& item : items)
                {
                    auto& yAxis = *getYAxis();
                    const double x = getXAxis()->getDisplayPosition(getCurrentDisplayedXValue(*item));
                    const double y = getYAxis()->getDisplayPosition(getCurrentDisplayedYValue(*item));
                    const auto* extra = std::any_cast<CandleStickExtraValues>(&item->getExtraValue());
                    if (auto* candle = dynamic_cast<Candle*>(item->getNode().get()); candle != nullptr && extra != nullptr)
                    {
                        const double close = yAxis.getDisplayPosition(extra->getClose());
                        const double high = yAxis.getDisplayPosition(extra->getHigh());
                        const double low = yAxis.getDisplayPosition(extra->getLow());
                        // calculate candle width: 90% of the width between ticks
                        double candleWidth = -1;
                        if (auto* xa = dynamic_cast<NumberAxis*>(getXAxis().get()))
                            candleWidth = xa->getDisplayPosition(xa->getTickUnit()) * 0.90;
                        // update candle
                        candle->update(close - y, high - y, low - y, candleWidth);
                        candle->updateTooltip(item->getYValue(), extra->getClose(), extra->getHigh(), extra->getLow());
                        // position the candle
                        candle->setLayoutX(x);
                        candle->setLayoutY(y);
                    }
                    if (seriesPath != nullptr && extra != nullptr)
                    {
                        const double ave = yAxis.getDisplayPosition(extra->getAverage());
                        if (seriesPath->getElements().isEmpty())
                            seriesPath->getElements().add(std::make_shared<shape::MoveTo>(x, ave));
                        else
                            seriesPath->getElements().add(std::make_shared<shape::LineTo>(x, ave));
                    }
                }
            }
        }

        void dataItemChanged(Data&) override {}

        void dataItemAdded(Series& series, int itemIndex, Data& item) override
        {
            auto candle = createCandle(indexOf(series), item, itemIndex);
            if (shouldAnimate())
            {
                candle->setOpacity(0);
                getPlotChildren().add(candle);
                // fade in new candle
                auto ft = std::make_shared<animation::FadeTransition>(util::Duration::millis(500), candle);
                ft->setToValue(1);
                ft->play();
            }
            else
                getPlotChildren().add(candle);
            // always draw average line on top
            if (series.getNode())
                series.getNode()->toFront();
        }

        void dataItemRemoved(Data& item, Series&) override
        {
            // CNAUI takes the node out of the plot when this returns: a fading would need a copy of its own.
            getPlotChildren().remove(item.getNode());
        }

        void seriesAdded(Series& series, int seriesIndex) override
        {
            // handle any data already in series
            for (int j = 0; j < series.getData().size(); j++)
            {
                auto candle = createCandle(seriesIndex, *series.getData().get(j), j);
                if (shouldAnimate())
                {
                    candle->setOpacity(0);
                    getPlotChildren().add(candle);
                    // fade in new candle
                    auto ft = std::make_shared<animation::FadeTransition>(util::Duration::millis(500), candle);
                    ft->setToValue(1);
                    ft->play();
                }
                else
                    getPlotChildren().add(candle);
            }
            // create series path
            auto seriesPath = std::make_shared<shape::Path>();
            seriesPath->getStyleClass().setAll("candlestick-average-line", "series" + std::to_string(seriesIndex));
            series.setNode(seriesPath);
            getPlotChildren().add(seriesPath);
        }

        void seriesRemoved(Series& series) override
        {
            // remove all candle nodes
            for (const auto& d : series.getData())
                getPlotChildren().remove(d->getNode());
        }

        /// This is called when the range has been invalidated and we need to update it. If the axis are auto ranging
        /// then we compile a list of all data that the given axis has to plot and call invalidateRange() on the axis
        /// passing it that data: the area from high to low belongs into it, not only the open value.
        void updateAxisRange() override
        {
            auto& xa = static_cast<NumberAxis&>(*getXAxis());
            auto& ya = static_cast<NumberAxis&>(*getYAxis());
            std::vector<double> xData, yData;
            for (const auto& series : getData())
                for (const auto& data : series->getData())
                {
                    xData.push_back(data->getXValue());
                    if (const auto* extras = std::any_cast<CandleStickExtraValues>(&data->getExtraValue()))
                    {
                        yData.push_back(extras->getHigh());
                        yData.push_back(extras->getLow());
                    }
                    else
                        yData.push_back(data->getYValue());
                }
            if (xa.isAutoRanging())
                xa.invalidateRange(xData);
            if (ya.isAutoRanging())
                ya.invalidateRange(yData);
        }

    private:
        /// getData().indexOf(series) of the original; the hooks of CNAUI's charts give the series as a reference.
        [[nodiscard]] int indexOf(const Series& series) const
        {
            const auto all = getData().asVector();
            for (std::size_t i = 0; i < all.size(); ++i)
                if (all[i].get() == &series)
                    return static_cast<int>(i);
            return -1;
        }

        /// Create a new Candle node to represent a single data item.
        std::shared_ptr<Node> createCandle(int seriesIndex, Data& item, int itemIndex)
        {
            // check if candle has already been created
            if (auto* candle = dynamic_cast<Candle*>(item.getNode().get()))
            {
                candle->setSeriesAndDataStyleClasses("series" + std::to_string(seriesIndex), "data" + std::to_string(itemIndex));
                return item.getNode();
            }
            auto candle = std::make_shared<Candle>("series" + std::to_string(seriesIndex), "data" + std::to_string(itemIndex));
            item.setNode(candle);
            return candle;
        }
    };

    /// A custom candlestick chart. This sample shows how to extend XYChart base class to create your own two axis chart
    /// type.
    class CandleStickChartApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            xAxis = std::make_shared<NumberAxis>(0, 32, 1);
            xAxis->setMinorTickCount(0);
            yAxis = std::make_shared<NumberAxis>();
            chart = std::make_shared<CandleStickChart>(xAxis, yAxis);
            // setup chart
            xAxis->setLabel("Day");
            yAxis->setLabel("Price");
            // add starting data
            auto series = std::make_shared<CandleStickChart::Series>();
            for (const auto& day : data)
                series->getData().add(std::make_shared<CandleStickChart::Data>(day[0], day[1], std::any(CandleStickExtraValues(day[2], day[3], day[4], day[5]))));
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
                xAxis.lowerBound (min=-100,max=100,step=1)
                xAxis.upperBound (step=1)
                xAxis.tickUnit (step=0.5)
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
                yAxis.lowerBound (min=-100,max=30,step=1)
                yAxis.upperBound (step=1)
                yAxis.tickUnit (step=0.5)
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
        // DAY, OPEN, CLOSE, HIGH, LOW, AVERAGE
        static constexpr double data[][6] = {
            {1, 25, 20, 32, 16, 20},      {2, 26, 30, 33, 22, 25},      {3, 30, 38, 40, 20, 32},      {4, 24, 30, 34, 22, 30},
            {5, 26, 36, 40, 24, 32},      {6, 28, 38, 45, 25, 34},      {7, 36, 30, 44, 28, 39},      {8, 30, 18, 36, 16, 31},
            {9, 40, 50, 52, 36, 41},      {10, 30, 34, 38, 28, 36},     {11, 24, 12, 30, 8, 32.4},    {12, 28, 40, 46, 25, 31.6},
            {13, 28, 18, 36, 14, 32.6},   {14, 38, 30, 40, 26, 30.6},   {15, 28, 33, 40, 28, 30.6},   {16, 25, 10, 32, 6, 30.1},
            {17, 26, 30, 42, 18, 27.3},   {18, 20, 18, 30, 10, 21.9},   {19, 20, 10, 30, 5, 21.9},    {20, 26, 16, 32, 10, 17.9},
            {21, 38, 40, 44, 32, 18.9},   {22, 26, 40, 41, 12, 18.9},   {23, 30, 18, 34, 10, 18.9},   {24, 12, 23, 26, 12, 18.2},
            {25, 30, 40, 45, 16, 18.9},   {26, 25, 35, 38, 20, 21.4},   {27, 24, 12, 30, 8, 19.6},    {28, 23, 44, 46, 15, 22.2},
            {29, 30, 18, 38, 14, 23},     {30, 28, 16, 36, 12, 21.2},   {31, 26, 14, 30, 10, 20}};
        std::shared_ptr<CandleStickChart> chart;
        std::shared_ptr<NumberAxis> xAxis;
        std::shared_ptr<NumberAxis> yAxis;
    };

    const ensemble::Registration registration("Charts", "Candle Stick Chart", [] { return std::make_shared<CandleStickChartApp>(); });
}
