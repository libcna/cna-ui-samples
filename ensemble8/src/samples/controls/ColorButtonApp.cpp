// SPDX-License-Identifier: BSD-3-Clause
// ColorButtonApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/button/colorbutton/ColorButtonApp.java.
#include <algorithm>
#include <cctype>
#include <format>
#include <memory>
#include <string>

#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/layout/HBox.hpp>
#include <CNAUI/scene/layout/VBox.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using cnaui::geometry::Pos;

namespace
{
    /// An example of Buttons with different background colors.
    class ColorButtonApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto hBox = std::make_shared<HBox>();
            hBox->setSpacing(5);
            for (int i = 0; i < 7; i++)
            {
                auto b = std::make_shared<Button>("Color");
                b->setStyle(std::format("-fx-base: rgb({},{},{});",
                                        (10 * i), (20 * i), (10 * i)));
                hBox->getChildren().add(b);
            }

            auto hBox2 = std::make_shared<HBox>();
            hBox2->setSpacing(5);
            hBox2->setTranslateY(30);
            hBox2->getChildren().addAll(getButton("Red"), getButton("Orange"),
                                        getButton("Yellow"), getButton("Green"),
                                        getButton("Blue"), getButton("Indigo"),
                                        getButton("Violet"));

            auto vBox = std::make_shared<VBox>(20);
            vBox->getChildren().addAll(hBox, hBox2);
            vBox->setPrefHeight(140);
            vBox->setMaxSize(VBox::USE_PREF_SIZE, VBox::USE_PREF_SIZE);
            vBox->setMinSize(VBox::USE_PREF_SIZE, VBox::USE_PREF_SIZE);
            return vBox;
        }

    private:
        static std::shared_ptr<Button> getButton(const std::string& name)
        {
            auto button = std::make_shared<Button>(name);
            std::string lower = name;
            std::ranges::transform(lower, lower.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            button->setStyle(std::format("-fx-base: {};", lower));
            return button;
        }
    };

    const ensemble::Registration registration("Controls/Button", "Colored Buttons", [] { return std::make_shared<ColorButtonApp>(); });
}
