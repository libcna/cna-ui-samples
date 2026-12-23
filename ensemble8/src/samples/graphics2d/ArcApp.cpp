// SPDX-License-Identifier: BSD-3-Clause
// ArcApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/graphics2d/shapes/arc/ArcApp.java.
#include <memory>
#include <random>
#include <vector>

#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/layout/Region.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Arc.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::shape;
using cnaui::scene::paint::Color;
namespace playground = ensemble::playground;

namespace
{
    /// A sample that demonstrates how various settings affect a line shape.
    class ArcApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Pane>();
            root->setPrefSize(245, 100);
            root->setMinSize(Region::USE_PREF_SIZE, Region::USE_PREF_SIZE);
            root->setMaxSize(Region::USE_PREF_SIZE, Region::USE_PREF_SIZE);

            // Red arc
            arc1->setFill(Color::RED);

            // Blue stroked arc
            arc2->setStroke(Color::DODGERBLUE);
            arc2->setFill(nullptr);

            root->getChildren().addAll(arc1, arc2);
            return root;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                playground::paint("Arc1 Fill", arc1->fillProperty()),
                playground::number("Arc 1 Start Angle", arc1->startAngleProperty(), 0, 360),
                playground::number("Arc 1 Length", arc1->lengthProperty(), 0, 360),
                playground::paint("Arc 2 Stroke", arc2->strokeProperty()),
                playground::number("Arc 2 Stroke Width", arc2->strokeWidthProperty(), 0, 5),
                playground::number("Arc 2 Radius X", arc2->radiusXProperty(), 0, 50),
                playground::number("Arc 2 Radius Y", arc2->radiusYProperty(), 0, 50),
            };
        }

    private:
        const std::shared_ptr<Arc> arc1 = std::make_shared<Arc>(45, 60, 45, 45, 40, 100);
        const std::shared_ptr<Arc> arc2 = std::make_shared<Arc>(155, 60, 45, 45, 40, 100);
    };

    const ensemble::Registration registration("Graphics 2d/Shapes", "Arc", [] { return std::make_shared<ArcApp>(); });
}
