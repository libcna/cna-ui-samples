// SPDX-License-Identifier: MIT
// SplitMenuButtonDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <optional>
#include <string>

#include <CNAUI/scene/control/SplitMenuButton.hpp>

#include "../Samples.hpp"
#include "../Utils.hpp"

using namespace cnaui::scene::control;


namespace samples
{
    namespace
    {
        class SplitMenuButtonDemo final : public Sample
        {
        public:
            SplitMenuButtonDemo() : Sample("SplitMenuButton") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                auto splitMenuButton = std::make_shared<SplitMenuButton>();
                // this is the text in the 'action' area
                splitMenuButton->setText("Perform action!");
                // these are the menu items to display in the popup menu
                splitMenuButton->getItems().addAll(
                        Utils::makeMenuItem("Burgers", console),
                        Utils::makeMenuItem("Pizza", console),
                        Utils::makeMenuItem("Hot Dog", console));
                // splitMenuButton does fire an onAction event, when the 'action' area is pressed
                splitMenuButton->setOnAction([console] { console("SplitMenuButton onAction event"); });
                container.getChildren().add(splitMenuButton);
            }
        };
    }

    SamplePtr makeSplitMenuButtonDemo() { return std::make_shared<SplitMenuButtonDemo>(); }
}
