// SPDX-License-Identifier: BSD-3-Clause
// RectangleApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/graphics2d/shapes/rectangle/RectangleApp.java.
#include <memory>
#include <random>
#include <vector>

#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/layout/Region.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::shape;
using cnaui::scene::paint::Color;
namespace playground = ensemble::playground;

namespace
{
    /// A sample showing how various settings effect two rectangles.
    class RectangleApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Pane>();
            root->setPrefSize(200, 100);
            root->setMinSize(Region::USE_PREF_SIZE, Region::USE_PREF_SIZE);
            root->setMaxSize(Region::USE_PREF_SIZE, Region::USE_PREF_SIZE);

            // Make the simple rectangle red
            rect1->setFill(Color::RED);

            // Make the stroked rectangle blue
            rect2->setStroke(Color::DODGERBLUE);
            rect2->setFill(nullptr);

            root->getChildren().addAll(rect1, rect2);
            return root;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                playground::paint("Rectangle 1 Fill", rect1->fillProperty()),
                playground::number("Rectangle 1 Width", rect1->widthProperty(), 10, 50),
                playground::number("Rectangle 1 Height", rect1->heightProperty(), 10, 50),
                playground::number("Rectangle 1 Arc Width", rect1->arcWidthProperty(), 0, 50),
                playground::number("Rectangle 1 Arc Height", rect1->arcHeightProperty(), 0, 50),
                playground::paint("Rectangle 2 Stroke", rect2->strokeProperty()),
                playground::number("Rectangle 2 Stroke Width", rect2->strokeWidthProperty(), 1, 5),
                playground::number("Rectangle 2 Width", rect2->widthProperty(), 10, 50),
                playground::number("Rectangle 2 Height", rect2->heightProperty(), 10, 50),
                playground::number("Rectangle 2 Arc Width", rect2->arcWidthProperty(), 0, 50),
                playground::number("Rectangle 2 Arc Height", rect2->arcHeightProperty(), 0, 50),
            };
        }

    private:
        // Simple filled rectangle
        const std::shared_ptr<Rectangle> rect1 = std::make_shared<Rectangle>(25, 25, 40, 40);
        // Stroked rectangle
        const std::shared_ptr<Rectangle> rect2 = std::make_shared<Rectangle>(135, 25, 40, 40);
    };

    const ensemble::Registration registration("Graphics 2d/Shapes", "Rectangle", [] { return std::make_shared<RectangleApp>(); });
}
