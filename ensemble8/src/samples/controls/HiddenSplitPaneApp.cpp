// SPDX-License-Identifier: BSD-3-Clause
// HiddenSplitPaneApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/splitpane/HiddenSplitPaneApp.java.
#include <memory>
#include <string>

#include <CNAUI/scene/control/SplitPane.hpp>
#include <CNAUI/scene/layout/Region.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;

namespace
{
    /// A sample that demonstrates styling a hidden split pane with CSS.
    class HiddenSplitPaneApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto region1 = std::make_shared<Region>();
            auto region2 = std::make_shared<Region>();
            auto region3 = std::make_shared<Region>();
            region1->getStyleClass().add("rounded");
            region2->getStyleClass().add("rounded");
            region3->getStyleClass().add("rounded");
            auto splitPane = std::make_shared<SplitPane>();
            const std::string hidingSplitPaneCss = ensemble::resource("/ensemble/samples/controls/splitpane/HiddenSplitPane.css");
            splitPane->setId("hiddenSplitter");
            splitPane->getItems().addAll(region1, region2, region3);
            splitPane->setDividerPositions(0.33, 0.66);
            splitPane->getStylesheets().add(hidingSplitPaneCss);
            return splitPane;
        }
    };

    const ensemble::Registration registration("Controls", "Hidden SplitPane", [] { return std::make_shared<HiddenSplitPaneApp>(); });
}
