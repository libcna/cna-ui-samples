// SPDX-License-Identifier: BSD-3-Clause
// HBoxApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE), ported to
// CNAUI. The original is java/ensemble/samples/layout/hbox/HBoxApp.java.
#include <memory>

#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/control/TextField.hpp>
#include <CNAUI/scene/layout/HBox.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using cnaui::geometry::Pos;

namespace
{
    /// A simple example of an HBox layout.
    class HBoxApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            //Controls to be added to the HBox
            auto label = std::make_shared<Label>("Test:");
            auto tb = std::make_shared<TextField>();
            auto button = std::make_shared<Button>("Button");

            //HBox with spacing = 5
            auto hbox = std::make_shared<HBox>(5);
            hbox->getChildren().addAll(label, tb, button);
            hbox->setAlignment(Pos::CENTER);
            return hbox;
        }
    };

    const ensemble::Registration registration("Layout", "HBox", [] { return std::make_shared<HBoxApp>(); });
}
