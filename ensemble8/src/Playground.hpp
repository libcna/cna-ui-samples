// SPDX-License-Identifier: MIT
// The properties that a sample of Ensemble8 offers for playing with, named in its source by @playground. The shell of
// Ensemble8 finds them by reflection and makes editors for them; here each port lists them, and the browser shows an
// editor for each: a slider for a number, a colour picker for a paint, a check box for a flag.
#pragma once

#include <cmath>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <utility>

#include <CNAUI/beans/property/Property.hpp>
#include <CNAUI/scene/Node.hpp>
#include <CNAUI/scene/control/CheckBox.hpp>
#include <CNAUI/scene/control/ColorPicker.hpp>
#include <CNAUI/scene/control/Slider.hpp>
#include <CNAUI/scene/control/TextField.hpp>
#include <CNAUI/scene/paint/Paint.hpp>

namespace ensemble
{
    struct PlaygroundItem
    {
        std::string name;
        std::function<cnaui::scene::NodePtr()> editor;
    };

    namespace playground
    {
        /// `@playground shape.width (name="Width", min=10, max=50)`
        inline PlaygroundItem number(std::string name, cnaui::beans::property::Property<double>& property, double min, double max)
        {
            return {std::move(name), [&property, min, max] {
                        auto slider = std::make_shared<cnaui::scene::control::Slider>(min, max, property.get());
                        slider->valueProperty().bindBidirectional(property);
                        return slider;
                    }};
        }

        /// `@playground shape.fill (name="Fill")`: a colour; a paint that is no colour starts the picker with black.
        inline PlaygroundItem paint(std::string name, cnaui::beans::property::Property<cnaui::scene::paint::Paint>& property)
        {
            return {std::move(name), [&property] {
                        const auto* color = property.get().asColor();
                        auto picker = std::make_shared<cnaui::scene::control::ColorPicker>(color != nullptr ? *color : cnaui::scene::paint::Color::BLACK);
                        picker->valueProperty().addListener([&property](const auto&, const auto&, const cnaui::scene::paint::Color& now) { property.set(now); });
                        return picker;
                    }};
        }

        /// `@playground effect.color (name="Color")`: a property of a colour, as the colour of a shadow.
        inline PlaygroundItem color(std::string name, cnaui::beans::property::Property<cnaui::scene::paint::Color>& property)
        {
            return {std::move(name), [&property] {
                        auto picker = std::make_shared<cnaui::scene::control::ColorPicker>(property.get());
                        picker->valueProperty().bindBidirectional(property);
                        return picker;
                    }};
        }

        /// `@playground material.diffuseColor`: a colour that may be null, as those of a PhongMaterial; null starts the picker
        /// with black.
        inline PlaygroundItem color(std::string name, cnaui::beans::property::Property<std::optional<cnaui::scene::paint::Color>>& property)
        {
            return {std::move(name), [&property] {
                        auto picker = std::make_shared<cnaui::scene::control::ColorPicker>(property.get().value_or(cnaui::scene::paint::Color::BLACK));
                        picker->valueProperty().addListener([&property](const auto&, const auto&, const cnaui::scene::paint::Color& now) { property.set(now); });
                        return picker;
                    }};
        }

        /// `@playground axis.minorTickCount (max=16)`: a whole number.
        inline PlaygroundItem integer(std::string name, cnaui::beans::property::Property<int>& property, int min, int max)
        {
            return {std::move(name), [&property, min, max] {
                        auto slider = std::make_shared<cnaui::scene::control::Slider>(min, max, property.get());
                        slider->setMajorTickUnit(1);
                        slider->setSnapToTicks(true);
                        slider->valueProperty().addListener([&property](const auto&, const auto&, double now) { property.set(static_cast<int>(std::lround(now))); });
                        return slider;
                    }};
        }

        /// `@playground chart.title`: a text.
        inline PlaygroundItem text(std::string name, cnaui::beans::property::Property<std::string>& property)
        {
            return {std::move(name), [&property] {
                        auto field = std::make_shared<cnaui::scene::control::TextField>(property.get());
                        field->textProperty().bindBidirectional(property);
                        return field;
                    }};
        }

        /// `@playground node.visible`
        inline PlaygroundItem flag(std::string name, cnaui::beans::property::Property<bool>& property)
        {
            return {std::move(name), [&property] {
                        auto box = std::make_shared<cnaui::scene::control::CheckBox>();
                        box->selectedProperty().bindBidirectional(property);
                        return box;
                    }};
        }
    }
}
