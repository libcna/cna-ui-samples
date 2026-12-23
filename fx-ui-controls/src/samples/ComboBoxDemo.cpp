// SPDX-License-Identifier: MIT
// ComboBoxDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <string>

#include <CNAUI/scene/control/ComboBox.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;

namespace samples
{
    namespace
    {
        class ComboBoxDemo final : public Sample
        {
        public:
            ComboBoxDemo() : Sample("ComboBox") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                // Create the ComboBox instance
                auto comboBox = std::make_shared<ComboBox<std::string>>();
                // Add items to ComboBox
                for (int i = 1; i < 100; ++i)
                    comboBox->getItems().add("Item " + std::to_string(i));

                // Display selected item in console
                comboBox->setOnAction([console, comboBox = comboBox.get()] { console(comboBox->getSelectionModel()->getSelectedItem()); });

                container.getChildren().add(comboBox);
            }
        };
    }

    SamplePtr makeComboBoxDemo() { return std::make_shared<ComboBoxDemo>(); }
}
