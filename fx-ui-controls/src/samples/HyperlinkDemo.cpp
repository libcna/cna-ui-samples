// SPDX-License-Identifier: MIT
// HyperlinkDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <string>

#include <CNAUI/scene/control/Hyperlink.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;

namespace samples
{
    namespace
    {
        class HyperlinkDemo final : public Sample
        {
        public:
            HyperlinkDemo() : Sample("Hyperlink") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                auto hyperlink = std::make_shared<Hyperlink>("Click Me!");
                hyperlink->setOnAction([console] { console("Hyperlink was clicked"); });
                container.getChildren().add(hyperlink);
            }
        };
    }

    SamplePtr makeHyperlinkDemo() { return std::make_shared<HyperlinkDemo>(); }
}
