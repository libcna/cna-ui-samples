// SPDX-License-Identifier: MIT
// ContextMenuDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>

#include <CNAUI/geometry/Side.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/ContextMenu.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/control/SeparatorMenuItem.hpp>
#include <CNAUI/scene/layout/BorderPane.hpp>
#include <CNAUI/scene/layout/HBox.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>

#include "../Samples.hpp"
#include "../Utils.hpp"

using namespace cnaui::scene::control;
using cnaui::geometry::Side;
using cnaui::scene::layout::BorderPane;
using cnaui::scene::layout::HBox;
using cnaui::scene::paint::Color;
using cnaui::scene::shape::Rectangle;

namespace samples
{
    namespace
    {
        class ContextMenuDemo final : public Sample
        {
        public:
            ContextMenuDemo() : Sample("ContextMenu") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                // create a standard JavaFX Button
                auto button = std::make_shared<Button>("Right-click Me!");
                button->setOnAction([console] { console("Button was clicked"); });
                button->setContextMenu(makeContextMenu(console));

                auto rectangleContextMenu = makeContextMenu(console);
                auto rectangle = std::make_shared<Rectangle>(50, 50, Color::RED);
                rectangle->setOnContextMenuRequested([rectangleContextMenu, rectangle = rectangle.get()](auto&) {
                    // show the contextMenu to the right of the rectangle with zero
                    // offset in x and y directions
                    rectangleContextMenu->show(*rectangle, Side::RIGHT, 0, 0);
                });

                auto borderPane = std::make_shared<BorderPane>();
                borderPane->setTop(std::make_shared<Label>("Right-click the following nodes for a context menu:"));
                borderPane->setCenter(std::make_shared<HBox>(10, button, rectangle));
                container.getChildren().addAll(borderPane);
            }

        private:
            static std::shared_ptr<ContextMenu> makeContextMenu(const Console& console)
            {
                // create a ContextMenu
                auto contextMenu = std::make_shared<ContextMenu>();
                contextMenu->getItems().addAll(
                        Utils::makeMenuItem("Hello", console),
                        Utils::makeMenuItem("World!", console),
                        std::make_shared<SeparatorMenuItem>(),
                        Utils::makeMenuItem("Goodbye Again!", console)
                );
                return contextMenu;
            }
        };
    }

    SamplePtr makeContextMenuDemo() { return std::make_shared<ContextMenuDemo>(); }
}
