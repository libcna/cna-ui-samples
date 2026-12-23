// SPDX-License-Identifier: BSD-3-Clause
// RadialGradientApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/graphics2d/paints/radialgradient/RadialGradientApp.java.
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/layout/HBox.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/paint/Paint.hpp>
#include <CNAUI/scene/shape/Circle.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::effect;
using namespace cnaui::scene::image;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::paint;
using namespace cnaui::scene::shape;
using namespace cnaui::scene::text;
using cnaui::geometry::Pos;
namespace playground = ensemble::playground;

namespace
{
    /// A sample that demonstrates two circles, one filled with a simple radial gradient and one filled with a more complex
    /// radial gradient.
    class RadialGradientApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            //create simple radial gradient
            const RadialGradient gradient1(0, 0, 0.5, 0.5, 1, true, CycleMethod::NO_CYCLE, std::vector<Stop>{
                        Stop(0, Color::DODGERBLUE),
                        Stop(1, Color::BLACK)
                    });
            auto circle1 = std::make_shared<Circle>(45, 45, 40, gradient1);

            //create complex radial gradient
            const RadialGradient gradient2(20, 1, 0.5, 0.5, 0.6, true, CycleMethod::NO_CYCLE, std::vector<Stop>{
                        Stop(0, Color::TRANSPARENT),
                        Stop(0.5, Color::DARKGRAY),
                        Stop(0.64, Color::WHITESMOKE),
                        Stop(0.65, Color::YELLOW),
                        Stop(1, Color::GOLD)
                    });
            auto circle2 = std::make_shared<Circle>(145, 45, 40, gradient2);

            auto hb = std::make_shared<HBox>(10);
            hb->setAlignment(Pos::CENTER);
            hb->getChildren().addAll(circle1, circle2);
            return hb;
        }
    };

    const ensemble::Registration registration("Graphics 2d/Paints", "Radial Gradient", [] { return std::make_shared<RadialGradientApp>(); });
}
