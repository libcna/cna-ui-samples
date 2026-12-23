// SPDX-License-Identifier: MIT
// MenuBarDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <optional>
#include <string>

#include <CNAUI/scene/control/Menu.hpp>
#include <CNAUI/scene/control/MenuBar.hpp>
#include <CNAUI/scene/control/SeparatorMenuItem.hpp>

#include "../Samples.hpp"
#include "../Utils.hpp"

using namespace cnaui::scene::control;


namespace samples
{
    namespace
    {
        class MenuBarDemo final : public Sample
        {
        public:
            MenuBarDemo() : Sample("MenuBar") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                // Firstly we create our menu instances (and populate with menu items)
                auto fileMenu = std::make_shared<Menu>("File");
                auto helpMenu = std::make_shared<Menu>("Help");

                // we are creating a Menu here to add as a submenu to the File menu
                auto newMenu = std::make_shared<Menu>("Create New...");
                newMenu->getItems().addAll(
                        Utils::makeMenuItem("Project", console),
                        Utils::makeMenuItem("JavaFX class", console),
                        Utils::makeMenuItem("FXML file", console)
                );

                // add menu items to each menu
                fileMenu->getItems().addAll(
                        newMenu,
                        std::make_shared<SeparatorMenuItem>(),
                        Utils::makeMenuItem("Exit", console)
                );
                helpMenu->getItems().addAll(Utils::makeMenuItem("Help", console));

                // then we create the MenuBar instance and add in the menus
                auto menuBar = std::make_shared<MenuBar>();
                menuBar->getMenus().addAll(fileMenu, helpMenu);
                container.getChildren().add(menuBar);
            }
        };
    }

    SamplePtr makeMenuBarDemo() { return std::make_shared<MenuBarDemo>(); }
}
