// SPDX-License-Identifier: BSD-3-Clause
// LineApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/graphics2d/shapes/line/LineApp.java.
#include <memory>
#include <random>
#include <vector>

#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Line.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::shape;
using cnaui::scene::paint::Color;
namespace playground = ensemble::playground;

namespace
{
    /// A sample that demonstrates how various settings affect a line shape.
    class LineApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Pane>();
            root->setMinSize(WIDTH, HEIGHT);
            root->setMaxSize(WIDTH, HEIGHT);

            // add many lines
            for (int i = 0; i < LINES_NUMBER; i++)
                root->getChildren().add(createRandomLine());

            // add line for the playground
            exampleLine = std::make_shared<Line>(50, 50, 550, 350);
            exampleLine->setStroke(Color::RED);
            exampleLine->setStrokeWidth(3);
            root->getChildren().add(exampleLine);
            return root;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                playground::number("startX", exampleLine->startXProperty(), 50, 550),
                playground::number("startY", exampleLine->startYProperty(), 50, 350),
                playground::number("endX", exampleLine->endXProperty(), 50, 550),
                playground::number("endY", exampleLine->endYProperty(), 50, 350),
                playground::paint("stroke", exampleLine->strokeProperty()),
                playground::number("strokeWidth", exampleLine->strokeWidthProperty(), 0.1, 50),
                // strokeLineCap and the dash array have no editor here (an enumeration and a list)
                playground::number("strokeDashOffset", exampleLine->strokeDashOffsetProperty(), 0, 500),
            };
        }

    private:
        static constexpr int LINES_NUMBER = 100;
        static constexpr double WIDTH = 600;
        static constexpr double HEIGHT = 400;
        std::shared_ptr<Line> exampleLine;
        std::mt19937 random{std::random_device{}()};

        double nextRandom() { return std::uniform_real_distribution<double>(0, 1)(random); } // Math.random()

        std::shared_ptr<Line> createRandomLine()
        {
            const double startX = nextRandom() * WIDTH;
            const double startY = nextRandom() * HEIGHT;
            const double endX = nextRandom() * WIDTH;
            const double endY = nextRandom() * HEIGHT;
            const double width = nextRandom() * 3 + 0.5;

            // Create line shape
            auto line = std::make_shared<Line>(startX, startY, endX, endY);
            line->setStroke(Color::RED);
            line->setStrokeWidth(width);
            return line;
        }
    };

    const ensemble::Registration registration("Graphics 2d/Shapes", "Line", [] { return std::make_shared<LineApp>(); });
}
