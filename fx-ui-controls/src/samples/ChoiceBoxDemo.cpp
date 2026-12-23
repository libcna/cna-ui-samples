// SPDX-License-Identifier: MIT
// ChoiceBoxDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <string>

#include <CNAUI/scene/control/ChoiceBox.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;

namespace samples
{
    namespace
    {
        class ChoiceBoxDemo final : public Sample
        {
        public:
            ChoiceBoxDemo() : Sample("ChoiceBox") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                auto choiceBox = std::make_shared<ChoiceBox<std::string>>();
                choiceBox->getItems().addAll(
                    "Choice 1",
                    "Choice 2",
                    "Choice 3",
                    "Choice 4"
                );
                choiceBox->getSelectionModel()
                        ->selectedItemProperty()
                        .addListener([console](const auto&, const std::string&, const std::string& newValue) { console(newValue); });
                container.getChildren().add(choiceBox);
            }
        };
    }

    SamplePtr makeChoiceBoxDemo() { return std::make_shared<ChoiceBoxDemo>(); }
}
