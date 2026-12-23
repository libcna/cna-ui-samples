// SPDX-License-Identifier: MIT
// ScrollBarDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <string>

#include <CNAUI/scene/control/ScrollBar.hpp>

#include "../Samples.hpp"
#include "../Utils.hpp"

using namespace cnaui::scene::control;

namespace samples
{
    namespace
    {
        class ScrollBarDemo final : public Sample
        {
        public:
            ScrollBarDemo() : Sample("ScrollBar") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                auto scrollBar = std::make_shared<ScrollBar>();
                scrollBar->setMin(0.0f);
                scrollBar->setMax(0.0f);
                scrollBar->valueProperty().addListener([console](const auto&, double, double newValue) { console("ScrollBar value is " + Utils::text(newValue)); });
                container.getChildren().add(scrollBar);
            }
        };
    }

    SamplePtr makeScrollBarDemo() { return std::make_shared<ScrollBarDemo>(); }
}
