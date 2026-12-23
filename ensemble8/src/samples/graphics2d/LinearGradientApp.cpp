// SPDX-License-Identifier: BSD-3-Clause
// LinearGradientApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/graphics2d/paints/lineargradient/LinearGradientApp.java.
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/layout/HBox.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/paint/Paint.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>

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
    /// A sample with two rectangles, one filled with a simple linear gradient and one filled with a more complex gradient
    /// using the reflection cycle method.
    class LinearGradientApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            //First rectangle
            auto rect1 = std::make_shared<Rectangle>(0, 0, 80, 80);

            //create simple linear gradient
            const LinearGradient gradient1(0, 0, 1, 0, true, CycleMethod::NO_CYCLE, std::vector<Stop>{
                Stop(0, Color::DODGERBLUE),
                Stop(1, Color::BLACK)
            });

            //set rectangle fill
            rect1->setFill(gradient1);

            // Second rectangle
            auto rect2 = std::make_shared<Rectangle>(0, 0, 80, 80);

            //create complex linear gradient
            const LinearGradient gradient2(0, 0, 0, 0.5, true, CycleMethod::REFLECT, std::vector<Stop>{
                Stop(0, Color::DODGERBLUE),
                Stop(0.1, Color::BLACK),
                Stop(1, Color::DODGERBLUE)
            });

            //set rectangle fill
            rect2->setFill(gradient2);

            // show the rectangles
            auto hb = std::make_shared<HBox>(10);
            hb->setAlignment(Pos::CENTER);
            hb->getChildren().addAll(rect1, rect2);
            return hb;
        }
    };

    const ensemble::Registration registration("Graphics 2d/Paints", "Linear Gradient", [] { return std::make_shared<LinearGradientApp>(); });
}
