// SPDX-License-Identifier: MIT
// TextAreaDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <string>

#include <CNAUI/scene/control/TextArea.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;

namespace samples
{
    namespace
    {
        class TextAreaDemo final : public Sample
        {
        public:
            TextAreaDemo() : Sample("TextArea") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                auto textArea = std::make_shared<TextArea>();
                textArea->setPromptText("Enter description here");
                // we can also observe input in real time
                textArea->textProperty().addListener([console](const auto&, const std::string&, const std::string& newValue) { console("current text input is " + newValue); });
                container.getChildren().add(textArea);
            }
        };
    }

    SamplePtr makeTextAreaDemo() { return std::make_shared<TextAreaDemo>(); }
}
