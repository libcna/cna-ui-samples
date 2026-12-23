// SPDX-License-Identifier: MIT
// SplitPaneDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <optional>
#include <string>

#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/SplitPane.hpp>
#include <CNAUI/scene/layout/StackPane.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;
using cnaui::scene::layout::StackPane;

namespace samples
{
    namespace
    {
        class SplitPaneDemo final : public Sample
        {
        public:
            SplitPaneDemo() : Sample("SplitPane") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console) override
            {
                auto sp1 = std::make_shared<StackPane>();
                sp1->getChildren().add(std::make_shared<Button>("Button One"));
                auto sp2 = std::make_shared<StackPane>();
                sp2->getChildren().add(std::make_shared<Button>("Button Two"));
                auto sp3 = std::make_shared<StackPane>();
                sp3->getChildren().add(std::make_shared<Button>("Button Three"));
                auto splitPane = std::make_shared<SplitPane>();
                splitPane->getItems().addAll(sp1, sp2, sp3);
                splitPane->setDividerPositions(0.3f, 0.6f, 0.9f);
                container.getChildren().add(splitPane);
            }
        };
    }

    SamplePtr makeSplitPaneDemo() { return std::make_shared<SplitPaneDemo>(); }
}
