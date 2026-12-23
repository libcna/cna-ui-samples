// SPDX-License-Identifier: BSD-3-Clause
// QuadCurveApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/graphics2d/shapes/quadcurve/QuadCurveApp.java.
#include <memory>
#include <random>
#include <vector>

#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/layout/Region.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/QuadCurve.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::shape;
using cnaui::scene::paint::Color;
namespace playground = ensemble::playground;

namespace
{
    /// An example of how various settings affect a quadratic Bézier parametric curve.
    class QuadCurveApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Pane>();
            root->setPrefSize(184, 100);
            root->setMinSize(Region::USE_PREF_SIZE, Region::USE_PREF_SIZE);
            root->setMaxSize(Region::USE_PREF_SIZE, Region::USE_PREF_SIZE);

            quadCurve->setStartX(0);
            quadCurve->setStartY(45);
            quadCurve->setControlX(50);
            quadCurve->setControlY(10);
            quadCurve->setEndX(180);
            quadCurve->setEndY(45);
            quadCurve->setStroke(Color::RED);
            quadCurve->setFill(Color::ROSYBROWN);
            quadCurve->setStrokeWidth(2);
            root->getChildren().add(quadCurve);
            return root;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                playground::paint("Quad Curve Fill", quadCurve->fillProperty()),
                playground::paint("Quad Curve Stroke", quadCurve->strokeProperty()),
                playground::number("Quad Curve Start X", quadCurve->startXProperty(), 0, 170),
                playground::number("Quad Curve Start Y", quadCurve->startYProperty(), 10, 80),
                playground::number("Quad Curve Control X", quadCurve->controlXProperty(), 0, 180),
                playground::number("Quad Curve Control Y", quadCurve->controlYProperty(), 0, 90),
                playground::number("Quad Curve End X", quadCurve->endXProperty(), 10, 180),
                playground::number("Quad Curve End Y", quadCurve->endYProperty(), 10, 80),
            };
        }

    private:
        // Create quadCurve shape
        const std::shared_ptr<QuadCurve> quadCurve = std::make_shared<QuadCurve>();
    };

    const ensemble::Registration registration("Graphics 2d/Shapes", "Quad Curve", [] { return std::make_shared<QuadCurveApp>(); });
}
