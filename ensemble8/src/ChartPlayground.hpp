// SPDX-License-Identifier: MIT
// The playground of the chart samples. Their sources name some fifty properties of axes and charts with @playground,
// which the shell of Ensemble8 finds by reflection; here a port hands over its lines of @playground as they stand and
// the objects they name, and the properties are found by their names. Not part of Ensemble8.
#pragma once

#include <map>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <CNAUI/scene/chart/CategoryAxis.hpp>
#include <CNAUI/scene/chart/Chart.hpp>
#include <CNAUI/scene/chart/NumberAxis.hpp>
#include <CNAUI/scene/chart/PieChart.hpp>
#include <CNAUI/scene/chart/XYChart.hpp>

#include "Playground.hpp"

namespace ensemble::playground
{
    /// The objects that the lines name: "xAxis", "yAxis", "chart", ...
    struct Named
    {
        std::string name;
        cnaui::scene::Node* object;
    };

    namespace detail
    {
        inline std::string_view trimmed(std::string_view text)
        {
            while (!text.empty() && (text.front() == ' ' || text.front() == '*'))
                text.remove_prefix(1);
            while (!text.empty() && (text.back() == ' ' || text.back() == '\r'))
                text.remove_suffix(1);
            return text;
        }

        /// The options of a line, as "min=-10, max=10, step=1".
        inline std::map<std::string, std::string> options(std::string_view text)
        {
            std::map<std::string, std::string> result;
            while (!text.empty())
            {
                const auto comma = text.find(',');
                const auto part = trimmed(text.substr(0, comma));
                if (const auto equals = part.find('='); equals != std::string_view::npos)
                    result[std::string(trimmed(part.substr(0, equals)))] = std::string(trimmed(part.substr(equals + 1)));
                text = comma == std::string_view::npos ? std::string_view() : text.substr(comma + 1);
            }
            return result;
        }
    }

    /// The editors for lines of @playground such as "xAxis.lowerBound (min=-10, max=10, step=1)", one line each, with or
    /// without the " * @playground " in front. Headings ("- (name=...)"), the data of a chart (a list) and the sides
    /// (enumerations) get none, as in the rest of the browser. A number without min and max goes from 0 to 100 and a
    /// whole number to 20: the original names no range for them.
    inline std::vector<PlaygroundItem> annotated(const std::vector<Named>& objects, std::string_view lines)
    {
        using namespace cnaui::scene::chart;
        std::vector<PlaygroundItem> items;
        while (!lines.empty())
        {
            const auto end = lines.find('\n');
            std::string_view line = detail::trimmed(lines.substr(0, end));
            lines = end == std::string_view::npos ? std::string_view() : lines.substr(end + 1);
            if (line.starts_with("@playground"))
                line = detail::trimmed(line.substr(11));
            if (line.empty() || line.front() == '-')
                continue;
            std::map<std::string, std::string> options;
            if (const auto open = line.find('('); open != std::string_view::npos)
            {
                options = detail::options(line.substr(open + 1, line.rfind(')') - open - 1));
                line = detail::trimmed(line.substr(0, open));
            }
            const auto dot = line.find('.');
            if (dot == std::string_view::npos)
                continue;
            const std::string target(line.substr(0, dot)), property(line.substr(dot + 1));
            cnaui::scene::Node* object = nullptr;
            for (const auto& named : objects)
                if (named.name == target)
                    object = named.object;
            if (object == nullptr)
                continue;
            const std::string name = options.contains("name") ? options["name"] : std::string(line);
            const double min = options.contains("min") ? std::stod(options["min"]) : 0;
            const auto max = [&](double otherwise) { return options.contains("max") ? std::stod(options["max"]) : otherwise; };
            const auto number = [&](cnaui::beans::property::Property<double>& p) { items.push_back(playground::number(name, p, min, max(100))); };
            const auto flag = [&](cnaui::beans::property::Property<bool>& p) { items.push_back(playground::flag(name, p)); };

            if (auto* axis = dynamic_cast<AxisBase*>(object))
            {
                if (property == "autoRanging") flag(axis->autoRangingProperty());
                else if (property == "animated") flag(axis->animatedProperty());
                else if (property == "label") items.push_back(playground::text(name, axis->labelProperty()));
                else if (property == "tickLabelFill") items.push_back(playground::paint(name, axis->tickLabelFillProperty()));
                else if (property == "tickLabelGap") number(axis->tickLabelGapProperty());
                else if (property == "tickLabelRotation") number(axis->tickLabelRotationProperty());
                else if (property == "tickLabelsVisible") flag(axis->tickLabelsVisibleProperty());
                else if (property == "tickLength") number(axis->tickLengthProperty());
                else if (property == "tickMarkVisible") flag(axis->tickMarkVisibleProperty());
                else if (auto* values = dynamic_cast<ValueAxis<double>*>(axis))
                {
                    if (property == "lowerBound") number(values->lowerBoundProperty());
                    else if (property == "upperBound") number(values->upperBoundProperty());
                    else if (property == "minorTickCount") items.push_back(playground::integer(name, values->minorTickCountProperty(), static_cast<int>(min), static_cast<int>(max(20))));
                    else if (property == "minorTickLength") number(values->minorTickLengthProperty());
                    else if (property == "minorTickVisible") flag(values->minorTickVisibleProperty());
                    else if (auto* numbers = dynamic_cast<NumberAxis*>(axis))
                    {
                        if (property == "forceZeroInRange") flag(numbers->forceZeroInRangeProperty());
                        else if (property == "tickUnit") number(numbers->tickUnitProperty());
                    }
                }
                else if (auto* categories = dynamic_cast<CategoryAxis*>(axis))
                {
                    if (property == "startMargin") number(categories->startMarginProperty());
                    else if (property == "endMargin") number(categories->endMarginProperty());
                    else if (property == "gapStartAndEnd") flag(categories->gapStartAndEndProperty());
                }
            }
            else if (auto* chart = dynamic_cast<Chart*>(object))
            {
                if (property == "animated") flag(chart->animatedProperty());
                else if (property == "legendVisible") flag(chart->legendVisibleProperty());
                else if (property == "title") items.push_back(playground::text(name, chart->titleProperty()));
                else if (auto* xy = dynamic_cast<XYChartCore*>(chart))
                {
                    if (property == "horizontalGridLinesVisible") flag(xy->horizontalGridLinesVisibleProperty());
                    else if (property == "horizontalZeroLineVisible") flag(xy->horizontalZeroLineVisibleProperty());
                    else if (property == "verticalGridLinesVisible") flag(xy->verticalGridLinesVisibleProperty());
                    else if (property == "verticalZeroLineVisible") flag(xy->verticalZeroLineVisibleProperty());
                }
                else if (auto* pie = dynamic_cast<PieChart*>(chart))
                {
                    if (property == "clockwise") flag(pie->clockwiseProperty());
                    else if (property == "labelLineLength") number(pie->labelLineLengthProperty());
                    else if (property == "labelsVisible") flag(pie->labelsVisibleProperty());
                    else if (property == "startAngle") number(pie->startAngleProperty());
                }
            }
        }
        return items;
    }
}
