// SPDX-License-Identifier: MIT
// PasswordFieldDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <string>

#include <CNAUI/scene/control/PasswordField.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;

namespace samples
{
    namespace
    {
        class PasswordFieldDemo final : public Sample
        {
        public:
            PasswordFieldDemo() : Sample("PasswordField") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                auto passwordField = std::make_shared<PasswordField>();
                passwordField->setPromptText("Enter password here");
                // this is fired when the user hits the Enter key
                passwordField->setOnAction([console, passwordField = passwordField.get()] { console("Entered password is: " + passwordField->getText()); });
                // we can also observe input in real time
                passwordField->textProperty().addListener([console](const auto&, const std::string&, const std::string& newValue) { console("current password input is " + newValue); });
                container.getChildren().add(passwordField);
            }
        };
    }

    SamplePtr makePasswordFieldDemo() { return std::make_shared<PasswordFieldDemo>(); }
}
