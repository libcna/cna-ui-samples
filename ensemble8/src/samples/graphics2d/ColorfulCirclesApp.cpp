// SPDX-License-Identifier: BSD-3-Clause
// ColorfulCirclesApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/graphics2d/colorfulcircles/ColorfulCirclesApp.java.
#include <memory>
#include <random>
#include <vector>

#include <CNAUI/animation/Animation.hpp>
#include <CNAUI/animation/KeyFrame.hpp>
#include <CNAUI/animation/KeyValue.hpp>
#include <CNAUI/animation/Timeline.hpp>
#include <CNAUI/scene/control/ScrollPane.hpp>
#include <CNAUI/scene/effect/BlendMode.hpp>
#include <CNAUI/scene/effect/BoxBlur.hpp>
#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/paint/Paint.hpp>
#include <CNAUI/scene/shape/Circle.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>
#include <CNAUI/util/Duration.hpp>

#include "../../Sample.hpp"

using namespace cnaui::animation;
using namespace cnaui::scene;
using namespace cnaui::scene::effect;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::paint;
using namespace cnaui::scene::shape;
using cnaui::util::Duration;

namespace
{
    /// A sample that demonstrates how to draw and paint shapes, apply visual effects, blend colors in overlapping
    /// objects, and animate objects.
    class ColorfulCirclesApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto layer1 = std::make_shared<Pane>();
            for (int i = 0; i < 15; i++)
            {
                auto circle = std::make_shared<Circle>(200, Color::web("white", 0.05f));
                circle->setStrokeType(StrokeType::OUTSIDE);
                circle->setStroke(Color::web("white", 0.2f));
                circle->setStrokeWidth(4.0f);
                layer1->getChildren().add(circle);
            }
            // create second list of circles
            auto layer2 = std::make_shared<Pane>();
            for (int i = 0; i < 20; i++)
            {
                auto circle = std::make_shared<Circle>(70, Color::web("white", 0.05f));
                circle->setStrokeType(StrokeType::OUTSIDE);
                circle->setStroke(Color::web("white", 0.1f));
                circle->setStrokeWidth(2.0f);
                layer2->getChildren().add(circle);
            }
            // create third list of circles
            auto layer3 = std::make_shared<Pane>();
            for (int i = 0; i < 10; i++)
            {
                auto circle = std::make_shared<Circle>(150, Color::web("white", 0.05f));
                circle->setStrokeType(StrokeType::OUTSIDE);
                circle->setStroke(Color::web("white", 0.16f));
                circle->setStrokeWidth(4.0f);
                layer3->getChildren().add(circle);
            }
            // Set a blur effect on each layer
            layer1->setEffect(std::make_shared<BoxBlur>(30, 30, 3));
            layer2->setEffect(std::make_shared<BoxBlur>(2, 2, 2));
            layer3->setEffect(std::make_shared<BoxBlur>(10, 10, 3));
            // create a rectangle size of window with colored gradient
            auto colors = std::make_shared<Rectangle>(WIDTH, HEIGHT,
                                                      LinearGradient(0.0f, 1.0f, 1.0f, 0.0f, true, CycleMethod::NO_CYCLE, std::vector<Stop>{
                                                          Stop(0, Color::web("#f8bd55")),
                                                          Stop(0.14f, Color::web("#c0fe56")),
                                                          Stop(0.28f, Color::web("#5dfbc1")),
                                                          Stop(0.43f, Color::web("#64c2f8")),
                                                          Stop(0.57f, Color::web("#be4af7")),
                                                          Stop(0.71f, Color::web("#ed5fc2")),
                                                          Stop(0.85f, Color::web("#ef504c")),
                                                          Stop(1, Color::web("#f2660f"))}));
            colors->setBlendMode(BlendMode::OVERLAY);
            // create main content
            auto sp = std::make_shared<cnaui::scene::control::ScrollPane>();
            sp->setFitToWidth(true);
            sp->setFitToHeight(true);
            sp->setPrefSize(WIDTH, HEIGHT);
            auto pane = std::make_shared<Pane>();
            sp->setContent(pane);
            pane->getChildren().addAll(std::make_shared<Rectangle>(WIDTH, HEIGHT, Color::BLACK), layer1, layer2, layer3, colors);
            auto clip = std::make_shared<Rectangle>(WIDTH, HEIGHT);
            clip->setSmooth(false);
            pane->setClip(clip);
            // create list of all circles
            std::vector<NodePtr> allCircles;
            for (const auto& layer : {layer1, layer2, layer3})
                for (const auto& circle : layer->getChildren())
                    allCircles.push_back(circle);
            // Create a animation to randomly move every circle in allCircles
            animation = std::make_shared<Timeline>();
            for (const auto& circle : allCircles)
            {
                animation->getKeyFrames().addAll(KeyFrame(Duration::ZERO, // set start position at 0s
                                                          KeyValue(circle->translateXProperty(), random() * WIDTH),
                                                          KeyValue(circle->translateYProperty(), random() * HEIGHT)),
                                                 KeyFrame(Duration(40000), // set end position at 40s
                                                          KeyValue(circle->translateXProperty(), random() * WIDTH),
                                                          KeyValue(circle->translateYProperty(), random() * HEIGHT)));
            }
            animation->setAutoReverse(true);
            animation->setCycleCount(Animation::INDEFINITE);
            return sp;
        }

        void play() override { animation->play(); }
        void stop() override { animation->stop(); }

    private:
        static constexpr double WIDTH = 500, HEIGHT = 480;
        std::shared_ptr<Timeline> animation;
        std::mt19937 engine{std::random_device{}()};

        /// Math.random(): a number from 0 up to 1.
        double random() { return std::uniform_real_distribution<double>(0, 1)(engine); }
    };

    const ensemble::Registration registration("Graphics 2d", "Colorful Circles", [] { return std::make_shared<ColorfulCirclesApp>(); });
}
