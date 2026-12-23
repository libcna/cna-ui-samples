// SPDX-License-Identifier: BSD-3-Clause
// ToolBarApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/toolbar/toolbar/ToolBarApp.java.
#include <memory>
#include <string>

#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/ToolBar.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;

namespace
{
    /// A toolbar with three buttons.
    class ToolBarApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto toolbar = std::make_shared<ToolBar>();
            toolbar->getItems().add(std::make_shared<Button>("Home"));
            toolbar->getItems().add(std::make_shared<Button>("Options"));
            toolbar->getItems().add(std::make_shared<Button>("Help"));
            return toolbar;
        }
    };

    const ensemble::Registration registration("Controls/Toolbar", "Tool Bar", [] { return std::make_shared<ToolBarApp>(); });
}
