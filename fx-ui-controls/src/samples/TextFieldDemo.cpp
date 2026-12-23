// SPDX-License-Identifier: MIT
// TextFieldDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <string>

#include <CNAUI/scene/control/TextField.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;

namespace samples
{
    namespace
    {
        class TextFieldDemo final : public Sample
        {
        public:
            TextFieldDemo() : Sample("TextField") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                auto textField = std::make_shared<TextField>();
                textField->setPromptText("Enter name here");
                // this is fired when the user hits the Enter key
                textField->setOnAction([console, textField = textField.get()] { console("Entered text is: " + textField->getText()); });
                // we can also observe input in real time
                textField->textProperty().addListener([console](const auto&, const std::string&, const std::string& newValue) { console("current text input is " + newValue); });
                container.getChildren().add(textField);
            }
        };
    }

    SamplePtr makeTextFieldDemo() { return std::make_shared<TextFieldDemo>(); }
}
