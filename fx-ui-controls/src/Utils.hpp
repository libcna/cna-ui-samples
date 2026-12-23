// SPDX-License-Identifier: MIT
// Utils.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../LICENSE), ported to CNAUI.
#pragma once

#include <format>
#include <memory>
#include <string>

#include <CNAUI/scene/Node.hpp>
#include <CNAUI/scene/control/MenuItem.hpp>
#include <CNAUI/scene/control/ToggleGroup.hpp>

#include "Sample.hpp"

namespace samples::Utils
{
    /// A number as Java writes it into a string: 0.5, 1.0, 1.0E10.
    inline std::string text(double value)
    {
        std::string result = std::format("{}", value);
        if (result.find_first_of(".en") == std::string::npos)
            result += ".0";
        if (const auto e = result.find('e'); e != std::string::npos)
        {
            std::string mantissa = result.substr(0, e), exponent = result.substr(e + 1);
            if (mantissa.find('.') == std::string::npos)
                mantissa += ".0";
            if (!exponent.empty() && exponent[0] == '+')
                exponent.erase(0, 1);
            result = mantissa + "E" + exponent;
        }
        return result;
    }

    /// A toggle as Java writes it into a string, with toString() of its node.
    inline std::string text(const cnaui::scene::control::Toggle* toggle)
    {
        if (toggle == nullptr)
            return "null";
        const auto* node = dynamic_cast<const cnaui::scene::Node*>(toggle);
        return node != nullptr ? node->toString() : "Toggle";
    }

    inline std::shared_ptr<cnaui::scene::control::MenuItem> makeMenuItem(const std::string& text, Console console)
    {
        auto menuItem = std::make_shared<cnaui::scene::control::MenuItem>(text);
        menuItem->setOnAction([text, console](auto&) { console("MenuItem '" + text + "' has been clicked on"); });
        return menuItem;
    }
}
