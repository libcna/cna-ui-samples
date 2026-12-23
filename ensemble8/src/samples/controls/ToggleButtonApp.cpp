// SPDX-License-Identifier: BSD-3-Clause
// ToggleButtonApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/togglebutton/ToggleButtonApp.java.
#include <memory>
#include <string>

#include <CNAUI/geometry/HPos.hpp>
#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/geometry/VPos.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/control/ToggleButton.hpp>
#include <CNAUI/scene/control/ToggleGroup.hpp>
#include <CNAUI/scene/layout/GridPane.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using cnaui::geometry::Pos;

namespace
{
    /// Toggle buttons in a toggle group.
    class ToggleButtonApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            // create label to show result of selected toggle button
            auto label = std::make_shared<Label>();
            label->setStyle("-fx-font-size: 2em;");
            label->setAlignment(Pos::CENTER);

            auto group = std::make_shared<ToggleGroup>();
            // create 3 toggle buttons and a toogle group for them
            auto cat = std::make_shared<ToggleButton>("Cat");
            auto dog = std::make_shared<ToggleButton>("Dog");
            auto horse = std::make_shared<ToggleButton>("Horse");
            cat->setMinSize(72, 40);
            dog->setMinSize(72, 40);
            horse->setMinSize(72, 40);
            cat->setToggleGroup(group);
            dog->setToggleGroup(group);
            horse->setToggleGroup(group);

            group->selectedToggleProperty().addListener([label = label.get()](const auto&, Toggle*, Toggle* selectedToggle) {
                if (selectedToggle != nullptr)
                    label->setText(dynamic_cast<ToggleButton*>(selectedToggle)->getText());
                else
                    label->setText("...");
            });
            // select the first button to start with
            group->selectToggle(cat.get());

            // add buttons and label to grid and set their positions
            GridPane::setConstraints(cat, 0, 0);
            GridPane::setConstraints(dog, 1, 0);
            GridPane::setConstraints(horse, 2, 0);
            GridPane::setConstraints(label, 0, 1, 3, 1, cnaui::geometry::HPos::CENTER, cnaui::geometry::VPos::BASELINE);

            auto grid = std::make_shared<GridPane>();
            grid->setVgap(20);
            grid->setHgap(12);
            grid->getChildren().addAll(cat, dog, horse, label);
            grid->setAlignment(Pos::CENTER);
            return grid;
        }
    };

    const ensemble::Registration registration("Controls", "Toggle Button", [] { return std::make_shared<ToggleButtonApp>(); });
}
