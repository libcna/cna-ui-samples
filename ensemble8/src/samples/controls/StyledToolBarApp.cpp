// SPDX-License-Identifier: BSD-3-Clause
// StyledToolBarApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/toolbar/styledtoolbar/StyledToolBarApp.java.
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/geometry/Insets.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/Slider.hpp>
#include <CNAUI/scene/control/ToolBar.hpp>
#include <CNAUI/scene/layout/VBox.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;

namespace
{
    /// A sample that shows three ToolBars, two of which are styled specifically with a separate CSS style sheet.
    class StyledToolBarApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto standardToolbar = createToolBar("standard");
            auto darkToolbar = createToolBar("dark");
            const std::string styledToolBarCss = ensemble::resource("/ensemble/samples/controls/toolbar/styledtoolbar/StyledToolBar.css");
            darkToolbar->getStylesheets().add(styledToolBarCss);
            auto blueToolbar = createToolBar("blue");
            blueToolbar->getStylesheets().add(styledToolBarCss);
            auto box = std::make_shared<VBox>(10, standardToolbar, darkToolbar, blueToolbar);
            box->setPadding(cnaui::geometry::Insets(10));
            return box;
        }

    private:
        static std::shared_ptr<ToolBar> createToolBar(const std::string& id)
        {
            auto toolBar = std::make_shared<ToolBar>(std::make_shared<Button>("Button 1"),
                                                     std::make_shared<Button>("Button 2"),
                                                     std::make_shared<Slider>());
            toolBar->setId(id);
            return toolBar;
        }
    };

    const ensemble::Registration registration("Controls/Toolbar", "Styled Tool Bar", [] { return std::make_shared<StyledToolBarApp>(); });
}
