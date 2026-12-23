// SPDX-License-Identifier: MIT
// CheckBoxDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <string>

#include <CNAUI/scene/control/CheckBox.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;

namespace samples
{
    namespace
    {
        class CheckBoxDemo final : public Sample
        {
        public:
            CheckBoxDemo() : Sample("CheckBox") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                auto cb = std::make_shared<CheckBox>("Enable Power Plant");
                cb->setIndeterminate(false);
                cb->setOnAction([console] { console("Action event fired"); });
                cb->selectedProperty().addListener([console, cb = cb.get()](const cnaui::beans::Observable&) { console(std::string("Selected state change to ") + (cb->isSelected() ? "true" : "false")); });
                container.getChildren().add(cb);
            }
        };
    }

    SamplePtr makeCheckBoxDemo() { return std::make_shared<CheckBoxDemo>(); }
}
