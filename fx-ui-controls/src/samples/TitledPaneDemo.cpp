// SPDX-License-Identifier: MIT
// TitledPaneDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <string>

#include <CNAUI/scene/control/TitledPane.hpp>
#include <CNAUI/scene/control/Button.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;

namespace samples
{
    namespace
    {
        class TitledPaneDemo final : public Sample
        {
        public:
            TitledPaneDemo() : Sample("TitledPane") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console) override
            {
                auto t1 = std::make_shared<TitledPane>("TitledPane 1", std::make_shared<Button>("Button 1"));
                container.getChildren().add(t1);
            }
        };
    }

    SamplePtr makeTitledPaneDemo() { return std::make_shared<TitledPaneDemo>(); }
}
