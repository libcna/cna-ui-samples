// SPDX-License-Identifier: BSD-3-Clause
// ProgressBarApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/progressbar/ProgressBarApp.java.
#include <algorithm>
#include <cctype>
#include <format>
#include <memory>
#include <string>

#include <CNAUI/scene/Group.hpp>
#include <CNAUI/scene/control/ProgressBar.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using cnaui::geometry::Pos;

namespace
{
    /// A sample that demonstrates the ProgressBar control.
    class ProgressBarApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            double y = 15;
            const double SPACING = 15;

            auto p1 = std::make_shared<ProgressBar>();
            p1->setLayoutY(y);

            y += SPACING;
            auto p2 = std::make_shared<ProgressBar>();
            p2->setPrefWidth(150);
            p2->setLayoutY(y);

            y += SPACING;
            auto p3 = std::make_shared<ProgressBar>();
            p3->setPrefWidth(200);
            p3->setLayoutY(y);

            y = 15;
            auto p4 = std::make_shared<ProgressBar>(0.25);
            p4->setLayoutX(215);
            p4->setLayoutY(y);

            y += SPACING;
            auto p5 = std::make_shared<ProgressBar>(0.50);
            p5->setPrefWidth(150);
            p5->setLayoutX(215);
            p5->setLayoutY(y);

            y += SPACING;
            auto p6 = std::make_shared<ProgressBar>(1);
            p6->setPrefWidth(200);
            p6->setLayoutX(215);
            p6->setLayoutY(y);

            auto group = std::make_shared<Group>();
            group->getChildren().addAll(p1, p2, p3, p4, p5, p6);
            return group;
        }
    };

    const ensemble::Registration registration("Controls", "Progress Bar", [] { return std::make_shared<ProgressBarApp>(); });
}
