// SPDX-License-Identifier: BSD-3-Clause
// CubicCurveApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/graphics2d/shapes/cubiccurve/CubicCurveApp.java.
#include <memory>
#include <random>
#include <vector>

#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/layout/Region.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/CubicCurve.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::shape;
using cnaui::scene::paint::Color;
namespace playground = ensemble::playground;

namespace
{
    /// A sample showing how various settings change a cubic Bézier parametric curve.
    class CubicCurveApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Pane>();
            root->setPrefSize(245, 100);
            root->setMinSize(Region::USE_PREF_SIZE, Region::USE_PREF_SIZE);
            root->setMaxSize(Region::USE_PREF_SIZE, Region::USE_PREF_SIZE);

            cubicCurve->setStartX(0);
            cubicCurve->setStartY(45);
            cubicCurve->setControlX1(30);
            cubicCurve->setControlY1(10);
            cubicCurve->setControlX2(150);
            cubicCurve->setControlY2(80);
            cubicCurve->setEndX(180);
            cubicCurve->setEndY(45);
            cubicCurve->setStroke(Color::RED);
            cubicCurve->setFill(Color::ROSYBROWN);
            cubicCurve->setStrokeWidth(2);
            root->getChildren().add(cubicCurve);
            return root;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                playground::paint("Cubic Curve Fill", cubicCurve->fillProperty()),
                playground::paint("Cubic Curve Stroke", cubicCurve->strokeProperty()),
                playground::number("Cubic Curve Start X", cubicCurve->startXProperty(), 0, 170),
                playground::number("Cubic Curve Start Y", cubicCurve->startYProperty(), 10, 80),
                playground::number("Cubic Curve Control X1", cubicCurve->controlX1Property(), 0, 180),
                playground::number("Cubic Curve Control Y1", cubicCurve->controlY1Property(), 0, 90),
                playground::number("Cubic Curve Control X2", cubicCurve->controlX2Property(), 0, 180),
                playground::number("Cubic Curve Control Y2", cubicCurve->controlY2Property(), 0, 90),
                playground::number("Cubic Curve End X", cubicCurve->endXProperty(), 10, 180),
                playground::number("Cubic Curve End Y", cubicCurve->endYProperty(), 0, 80),
            };
        }

    private:
        const std::shared_ptr<CubicCurve> cubicCurve = std::make_shared<CubicCurve>();
    };

    const ensemble::Registration registration("Graphics 2d/Shapes", "Cubic Curve", [] { return std::make_shared<CubicCurveApp>(); });
}
