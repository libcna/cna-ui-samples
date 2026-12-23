// SPDX-License-Identifier: MIT
// TabPaneDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <optional>
#include <random>
#include <string>

#include <CNAUI/scene/control/CheckBox.hpp>
#include <CNAUI/scene/control/Tab.hpp>
#include <CNAUI/scene/control/TabPane.hpp>
#include <CNAUI/scene/layout/VBox.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;
using cnaui::scene::layout::VBox;
using cnaui::scene::paint::Color;
using cnaui::scene::shape::Rectangle;

namespace samples
{
    namespace
    {
        class TabPaneDemo final : public Sample
        {
        public:
            TabPaneDemo() : Sample("TabPane") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console) override
            {
                tabPane = std::make_shared<TabPane>();
                tabPane->setTabClosingPolicy(TabPane::TabClosingPolicy::UNAVAILABLE);

                for (int i = 0; i < 5; i++)
                {
                    auto tab = std::make_shared<Tab>("Tab " + std::to_string(i), std::make_shared<Rectangle>(200, 200, randomColor()));
                    tabPane->getTabs().add(tab);
                }

                container.getChildren().add(tabPane);
            }

            std::optional<cnaui::scene::NodePtr> buildControlPanel() override
            {
                // toggle between standard and floating modes
                auto floating = std::make_shared<CheckBox>("Floating");
                floating->selectedProperty().addListener([this, floating = floating.get()](const cnaui::beans::Observable&) {
                    tabPane->getStyleClass().remove(TabPane::STYLE_CLASS_FLOATING);
                    if (floating->isSelected())
                        tabPane->getStyleClass().add(TabPane::STYLE_CLASS_FLOATING);
                });

                auto vbox = std::make_shared<VBox>(floating);
                return vbox;
            }

        private:
            static Color randomColor()
            {
                static std::mt19937 r{std::random_device{}()};
                std::uniform_int_distribution<int> next(0, 255);
                return Color::rgb(next(r), next(r), next(r), 1.0);
            }

            std::shared_ptr<TabPane> tabPane;
        };
    }

    SamplePtr makeTabPaneDemo() { return std::make_shared<TabPaneDemo>(); }
}
