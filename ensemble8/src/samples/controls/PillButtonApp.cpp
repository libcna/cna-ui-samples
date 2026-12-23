// SPDX-License-Identifier: BSD-3-Clause
// PillButtonApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/button/pillbutton/PillButtonApp.java.
#include <memory>
#include <string>

#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/control/ToggleButton.hpp>
#include <CNAUI/scene/control/ToggleGroup.hpp>
#include <CNAUI/scene/layout/HBox.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using cnaui::geometry::Pos;

namespace
{
    /// This sample demonstrates styling toggle buttons with CSS.
    class PillButtonApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            // create 3 toggle buttons and a toogle group for them
            auto tb1 = std::make_shared<ToggleButton>("Left");
            tb1->setPrefSize(76, 45);
            tb1->getStyleClass().add("left-pill");
            auto tb2 = std::make_shared<ToggleButton>("Center");
            tb2->setPrefSize(76, 45);
            tb2->getStyleClass().add("center-pill");
            auto tb3 = std::make_shared<ToggleButton>("Right");
            tb3->setPrefSize(76, 45);
            tb3->getStyleClass().add("right-pill");

            auto group = std::make_shared<ToggleGroup>();
            tb1->setToggleGroup(group);
            tb2->setToggleGroup(group);
            tb3->setToggleGroup(group);
            // select the first button to start with
            group->selectToggle(tb1.get());
            // enforce rule that one of the ToggleButtons must be selected at any
            // time (that is, it is not valid to have zero ToggleButtons selected).
            // (Fix for JDK-8097504 that considered this to be a bug)
            group->selectedToggleProperty().addListener([group = group.get()](const auto&, Toggle* old, Toggle* now) {
                if (now == nullptr)
                    group->selectToggle(old);
            });

            const std::string pillButtonCss = ensemble::resource("/ensemble/samples/controls/button/pillbutton/PillButton.css");
            auto hBox = std::make_shared<HBox>();
            hBox->setAlignment(Pos::CENTER);
            hBox->getChildren().addAll(tb1, tb2, tb3);
            hBox->getStylesheets().add(pillButtonCss);
            return hBox;
        }
    };

    const ensemble::Registration registration("Controls/Button", "Pill Button", [] { return std::make_shared<PillButtonApp>(); });
}
