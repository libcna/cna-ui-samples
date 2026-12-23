// SPDX-License-Identifier: BSD-3-Clause
// RadioButtonApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/radiobutton/RadioButtonApp.java.
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/control/RadioButton.hpp>
#include <CNAUI/scene/control/ToggleGroup.hpp>
#include <CNAUI/scene/layout/HBox.hpp>
#include <CNAUI/scene/layout/VBox.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;

namespace
{
    /// An example of radio buttons in various states.
    class RadioButtonApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto hbox = std::make_shared<HBox>(18);
            hbox->setAlignment(cnaui::geometry::Pos::CENTER);
            auto vbox = std::make_shared<VBox>();
            vbox->setSpacing(5);
            vbox->setAlignment(cnaui::geometry::Pos::CENTER_LEFT);
            auto tg = std::make_shared<ToggleGroup>();
            auto rb1 = std::make_shared<RadioButton>("Hello");
            rb1->setToggleGroup(tg);
            auto rb2 = std::make_shared<RadioButton>("Bye");
            rb2->setToggleGroup(tg);
            rb2->setSelected(true);
            auto rb3 = std::make_shared<RadioButton>("Disabled");
            rb3->setToggleGroup(tg);
            rb3->setSelected(false);
            rb3->setDisable(true);

            vbox->getChildren().addAll(rb1, rb2, rb3);
            hbox->getChildren().add(vbox);
            return hbox;
        }
    };

    const ensemble::Registration registration("Controls", "Radio Button", [] { return std::make_shared<RadioButtonApp>(); });
}
