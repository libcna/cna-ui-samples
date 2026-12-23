// SPDX-License-Identifier: BSD-3-Clause
// CircleApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/graphics2d/shapes/circle/CircleApp.java.
#include <memory>
#include <random>
#include <vector>

#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/layout/Region.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Circle.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::shape;
using cnaui::scene::paint::Color;
namespace playground = ensemble::playground;

namespace
{
    /// A sample showing two circles with controls to change fill, stroke, and radius.
    class CircleApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Pane>();
            root->setPrefSize(245, 100);
            root->setMinSize(Region::USE_PREF_SIZE, Region::USE_PREF_SIZE);
            root->setMaxSize(Region::USE_PREF_SIZE, Region::USE_PREF_SIZE);

            circle2->setStroke(Color::DODGERBLUE);
            circle2->setFill(nullptr);

            root->getChildren().addAll(circle1, circle2);
            return root;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                playground::paint("Circle 1 Fill", circle1->fillProperty()),
                playground::number("Circle 1 Radius", circle1->radiusProperty(), 10, 40),
                playground::paint("Circle 1 Stroke", circle2->strokeProperty()), // the name is that of the original
                playground::number("Circle 2 Stroke Width", circle2->strokeWidthProperty(), 1, 5),
                playground::number("Circle 2 Radius", circle2->radiusProperty(), 10, 40),
            };
        }

    private:
        const std::shared_ptr<Circle> circle1 = std::make_shared<Circle>(45, 45, 40, Color::RED);
        const std::shared_ptr<Circle> circle2 = std::make_shared<Circle>(135, 45, 40);
    };

    const ensemble::Registration registration("Graphics 2d/Shapes", "Circle", [] { return std::make_shared<CircleApp>(); });
}
