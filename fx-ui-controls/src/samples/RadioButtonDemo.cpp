// SPDX-License-Identifier: MIT
// RadioButtonDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <optional>
#include <string>

#include <CNAUI/scene/control/RadioButton.hpp>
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
        class RadioButtonDemo final : public Sample
        {
        public:
            RadioButtonDemo() : Sample("RadioButton") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                // create a few radio buttons
                auto rb1 = std::make_shared<RadioButton>("Radio button 1");
                auto rb2 = std::make_shared<RadioButton>("Radio button 2");
                auto rb3 = std::make_shared<RadioButton>("Radio button 3");
                // create a toggle group and add all the radio buttons to it
                auto group = std::make_shared<ToggleGroup>();
                group->getToggles().addAll(rb1.get(), rb2.get(), rb3.get());
                // it is possible to add an onAction listener for each button
                rb1->setOnAction([console] { console("RadioButton 1 was clicked on!"); });
                // but generally it is better to just add a listener to the toggle group selectedToggle property
                group->selectedToggleProperty().addListener([console, group = group.get()](const cnaui::beans::Observable&) {
                    console("Selected toggle is " + Utils::text(group->getSelectedToggle()));
                });
                auto hbox = std::make_shared<HBox>(rb1, rb2, rb3);
                container.getChildren().add(hbox);
            }
        };
    }

    SamplePtr makeRadioButtonDemo() { return std::make_shared<RadioButtonDemo>(); }
}
