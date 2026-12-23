// SPDX-License-Identifier: MIT
// ButtonBarDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <optional>
#include <string>

#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/ButtonBar.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;
using ButtonData = ButtonBar::ButtonData;

namespace samples
{
    namespace
    {
        class ButtonBarDemo final : public Sample
        {
        public:
            ButtonBarDemo() : Sample("ButtonBar") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console) override
            {
                // Create the ButtonBar instance
                auto buttonBar = std::make_shared<ButtonBar>();
                // Create the buttons to go into the ButtonBar
                auto yesButton = std::make_shared<Button>("Yes");
                ButtonBar::setButtonData(yesButton, ButtonData::YES);
                auto noButton = std::make_shared<Button>("No");
                ButtonBar::setButtonData(noButton, ButtonData::NO);
                // Add buttons to the ButtonBar
                buttonBar->getButtons().addAll(yesButton, noButton);
                container.getChildren().addAll(buttonBar);
            }
        };
    }

    SamplePtr makeButtonBarDemo() { return std::make_shared<ButtonBarDemo>(); }
}
