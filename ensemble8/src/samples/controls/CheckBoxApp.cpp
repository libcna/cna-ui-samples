// SPDX-License-Identifier: BSD-3-Clause
// CheckBoxApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/checkbox/CheckBoxApp.java.
#include <memory>
#include <string>

#include <CNAUI/scene/control/CheckBox.hpp>
#include <CNAUI/scene/layout/Region.hpp>
#include <CNAUI/scene/layout/VBox.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;

namespace
{
    /// An example of CheckBoxes in various states.
    class CheckBoxApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto vbox = std::make_shared<VBox>();
            vbox->setSpacing(10);
            auto cb1 = std::make_shared<CheckBox>("Simple checkbox");
            auto cb2 = std::make_shared<CheckBox>("Three-state checkbox");
            cb2->setAllowIndeterminate(true);
            cb2->setIndeterminate(false);
            auto cb3 = std::make_shared<CheckBox>("Disabled");
            cb3->setSelected(true);
            cb3->setDisable(true);
            vbox->getChildren().addAll(cb1, cb2, cb3);
            vbox->setMaxSize(Region::USE_PREF_SIZE, Region::USE_PREF_SIZE);
            return vbox;
        }
    };

    const ensemble::Registration registration("Controls", "Check Box", [] { return std::make_shared<CheckBoxApp>(); });
}
