// SPDX-License-Identifier: MIT
// ButtonDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <string>

#include <CNAUI/scene/control/Button.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;

namespace samples
{
    namespace
    {
        class ButtonDemo final : public Sample
        {
        public:
            ButtonDemo() : Sample("Button") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                auto button = std::make_shared<Button>("Click Me!");
                button->setOnAction([console] { console("Button was clicked"); });
                container.getChildren().addAll(button);
            }
        };
    }

    SamplePtr makeButtonDemo() { return std::make_shared<ButtonDemo>(); }
}
