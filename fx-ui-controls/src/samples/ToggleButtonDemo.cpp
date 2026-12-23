// SPDX-License-Identifier: MIT
// ToggleButtonDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <optional>
#include <string>

#include <CNAUI/scene/control/ToggleButton.hpp>
#include <CNAUI/scene/control/ToggleGroup.hpp>
#include <CNAUI/scene/layout/HBox.hpp>

#include "../Samples.hpp"
#include "../Utils.hpp"

using namespace cnaui::scene::control;
using cnaui::scene::layout::HBox;

namespace samples
{
    namespace
    {
        class ToggleButtonDemo final : public Sample
        {
        public:
            ToggleButtonDemo() : Sample("ToggleButton") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                // create a few toggle buttons
                auto tb1 = std::make_shared<ToggleButton>("Toggle button 1");
                auto tb2 = std::make_shared<ToggleButton>("Toggle button 2");
                auto tb3 = std::make_shared<ToggleButton>("Toggle button 3");
                // create a toggle group and add all the toggle buttons to it
                auto group = std::make_shared<ToggleGroup>();
                group->getToggles().addAll(tb1.get(), tb2.get(), tb3.get());
                // it is possible to add an onAction listener for each button
                tb1->setOnAction([console] { console("ToggleButton 1 was clicked on!"); });
                // but generally it is better to just add a listener to the toggle group selectedToggle property
                group->selectedToggleProperty().addListener([console, group = group.get()](const cnaui::beans::Observable&) {
                    console("Selected toggle is " + Utils::text(group->getSelectedToggle()));
                });
                auto hbox = std::make_shared<HBox>(tb1, tb2, tb3);
                container.getChildren().add(hbox);
            }
        };
    }

    SamplePtr makeToggleButtonDemo() { return std::make_shared<ToggleButtonDemo>(); }
}
