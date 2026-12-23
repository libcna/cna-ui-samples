// SPDX-License-Identifier: BSD-3-Clause
// VBoxApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE), ported to
// CNAUI. The original is java/ensemble/samples/layout/vbox/VBoxApp.java.
#include <memory>

#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/control/CheckBox.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/layout/VBox.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using cnaui::geometry::Pos;

namespace
{
    /// A simple example of a VBox layout.
    class VBoxApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto cb1 = std::make_shared<CheckBox>("Breakfast");
            auto cb2 = std::make_shared<CheckBox>("Lunch");
            auto cb3 = std::make_shared<CheckBox>("Dinner");
            auto vboxMeals = std::make_shared<VBox>(5);
            vboxMeals->getChildren().addAll(cb1, cb2, cb3);

            auto label = std::make_shared<Label>("Select one or more meals:");
            auto vboxOuter = std::make_shared<VBox>(10);
            vboxOuter->getChildren().addAll(label, vboxMeals);
            vboxOuter->setAlignment(Pos::CENTER_LEFT);
            return vboxOuter;
        }
    };

    const ensemble::Registration registration("Layout", "VBox", [] { return std::make_shared<VBoxApp>(); });
}
