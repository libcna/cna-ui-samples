// SPDX-License-Identifier: MIT
// MenuButtonDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <string>

#include <CNAUI/scene/control/MenuButton.hpp>

#include "../Samples.hpp"
#include "../Utils.hpp"

using namespace cnaui::scene::control;

namespace samples
{
    namespace
    {
        class MenuButtonDemo final : public Sample
        {
        public:
            MenuButtonDemo() : Sample("MenuButton") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                auto menuButton = std::make_shared<MenuButton>("Choose a meal...");
                menuButton->getItems().addAll(
                        Utils::makeMenuItem("Burgers", console),
                        Utils::makeMenuItem("Pizza", console),
                        Utils::makeMenuItem("Hot Dog", console));
                // because the MenuButton does not have an 'action' area, onAction does nothing
                menuButton->setOnAction([console] { console("MenuButton onAction event"); });
                container.getChildren().add(menuButton);
            }
        };
    }

    SamplePtr makeMenuButtonDemo() { return std::make_shared<MenuButtonDemo>(); }
}
