// SPDX-License-Identifier: BSD-3-Clause
// MenuApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/menu/MenuApp.java.
#include <memory>
#include <string>

#include <CNAUI/scene/control/CheckMenuItem.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/control/Menu.hpp>
#include <CNAUI/scene/control/MenuBar.hpp>
#include <CNAUI/scene/control/MenuItem.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/input/KeyCombination.hpp>
#include <CNAUI/scene/layout/VBox.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;

namespace
{
    /// An example of a menu bar. The example includes use of the system bar, if the current platform supports a system
    /// bar. CNAUI has no system menu bar (useSystemMenuBar), so the part of the original that runs on a Mac only is not
    /// here.
    class MenuApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto vbox = std::make_shared<VBox>(20);
            vbox->setPrefSize(300, 100);
            auto menuBar = std::make_shared<MenuBar>();

            // Sub menus for Options->Submenu 1
            auto menu111 = std::make_shared<MenuItem>("blah");
            auto menu112 = std::make_shared<MenuItem>("foo");
            auto menu113 = std::make_shared<CheckMenuItem>("Show \"foo\" item");
            menu113->setSelected(true);
            menu113->selectedProperty().addListener([menu112 = menu112.get(), menu113 = menu113.get()](const cnaui::beans::Observable&) {
                menu112->setVisible(menu113->isSelected());
            });

            // Options->Submenu 1 submenu
            const std::string INFO = "/ensemble/samples/shared-resources/menuInfo.png";
            auto INFO_MENU_IMAGE = std::make_shared<cnaui::scene::image::Image>(ensemble::resource(INFO));
            auto menu11 = std::make_shared<Menu>("Submenu 1", std::make_shared<cnaui::scene::image::ImageView>(INFO_MENU_IMAGE));
            menu11->getItems().addAll(menu111, menu112, menu113);

            // Options->Submenu 2 submenu
            auto menu121 = std::make_shared<MenuItem>("Item 1");
            auto menu122 = std::make_shared<MenuItem>("Item 2");
            auto menu12 = std::make_shared<Menu>("Submenu 2");
            menu12->getItems().addAll(menu121, menu122);

            // Options->Change Text
            static const std::string change[] = {"Change Text", "Change Back"};
            auto menu13 = std::make_shared<MenuItem>(change[0]);
            menu13->setAccelerator(cnaui::scene::input::KeyCombination::keyCombination("Shortcut+C"));
            menu13->setOnAction([menu13 = menu13.get()] {
                const std::string menuText = menu13->getText() == change[0] ? change[1] : change[0];
                menu13->setText(menuText);
            });

            // Options menu
            auto menu1 = std::make_shared<Menu>("Options");
            menu1->getItems().addAll(menu11, menu12, menu13);

            menuBar->getMenus().addAll(menu1);

            vbox->getChildren().addAll(menuBar);
            return vbox;
        }
    };

    const ensemble::Registration registration("Controls", "Menu", [] { return std::make_shared<MenuApp>(); });
}
