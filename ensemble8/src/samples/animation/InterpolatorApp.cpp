// SPDX-License-Identifier: BSD-3-Clause
// InterpolatorApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/animation/interpolator/InterpolatorApp.java.
#include <memory>

#include <CNAUI/animation/Interpolator.hpp>
#include <CNAUI/animation/KeyFrame.hpp>
#include <CNAUI/animation/KeyValue.hpp>
#include <CNAUI/animation/Timeline.hpp>
#include <CNAUI/scene/effect/Effects.hpp>
#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Circle.hpp>
#include <CNAUI/util/Duration.hpp>

#include "../../Sample.hpp"

using namespace cnaui::animation;
using namespace cnaui::scene;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::shape;
using cnaui::scene::paint::Color;
using cnaui::util::Duration;
namespace playground = ensemble::playground;

namespace
{
    /// A sample that shows various types of interpolation between key frames in a timeline. There are five circles, each
    /// animated with a different interpolation method. The Linear interpolator is the default. Use the controls to reduce
    /// opacity to zero for some circles to compare with others, or change circle color to distinguish between individual
    /// interpolators.
    class InterpolatorApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Pane>();
            root->setPrefSize(245, 230);
            root->setMinSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);
            root->setMaxSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);

            // create circles by method createMovingCircle listed below
            // default interpolator
            circle1 = createMovingCircle(Interpolator::LINEAR,
                                         1, 0.7, Color::RED);
            // circle slows down when reached both ends of trajectory
            circle2 = createMovingCircle(Interpolator::EASE_BOTH,
                                         2, 0.45, Color::VIOLET);
            // circle slows down in the beginning of animation
            circle3 = createMovingCircle(Interpolator::EASE_IN,
                                         3, 0.2, Color::BLUE);
            // circle slows down in the end of animation
            circle4 = createMovingCircle(Interpolator::EASE_OUT,
                                         4, 0.35, Color::YELLOW);
            // one can define own behaviour of interpolator by spline method
            circle5 = createMovingCircle(Interpolator::SPLINE(0.5, 0.1, 0.1, 0.5),
                                         5, 0.7, Color::GREEN);

            root->getChildren().addAll(circle1, circle2, circle3, circle4, circle5);
            return root;
        }

        void play() override { timeline->play(); }
        void stop() override { timeline->stop(); }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                // the headings LINEAR, EASE_BOTH, ... of the original are the names here
                playground::number("LINEAR: circle1.opacity", circle1->opacityProperty(), 0, 1),
                playground::paint("LINEAR: circle1.fill", circle1->fillProperty()),
                playground::number("EASE_BOTH: circle2.opacity", circle2->opacityProperty(), 0, 1),
                playground::paint("EASE_BOTH: circle2.fill", circle2->fillProperty()),
                playground::number("EASE_IN: circle3.opacity", circle3->opacityProperty(), 0, 1),
                playground::paint("EASE_IN: circle3.fill", circle3->fillProperty()),
                playground::number("EASE_OUT: circle4.opacity", circle4->opacityProperty(), 0, 1),
                playground::paint("EASE_OUT: circle4.fill", circle4->fillProperty()),
                playground::number("SPLINE: circle5.opacity", circle5->opacityProperty(), 0, 1),
                playground::paint("SPLINE: circle5.fill", circle5->fillProperty()),
            };
        }

    private:
        const std::shared_ptr<Timeline> timeline = std::make_shared<Timeline>();
        std::shared_ptr<Circle> circle1;
        std::shared_ptr<Circle> circle2;
        std::shared_ptr<Circle> circle3;
        std::shared_ptr<Circle> circle4;
        std::shared_ptr<Circle> circle5;

        std::shared_ptr<Circle> createMovingCircle(const InterpolatorPtr& interpolator, int which, double opacity, const Color& color)
        {
            // create a transparent circle
            auto circle = std::make_shared<Circle>(45, 45, 40, color);
            // set initial opacity
            circle->setOpacity(opacity);
            circle->setCenterY((which * 35) + 5);
            // add effect
            circle->setEffect(std::make_shared<cnaui::scene::effect::Lighting>());

            // create a timeline for moving the circle
            timeline->setCycleCount(Timeline::INDEFINITE);
            timeline->setAutoReverse(true);

            // create a keyValue for horizontal translation of circle to
            // the position 155px with given interpolator
            const KeyValue keyValue(circle->translateXProperty(), 155, interpolator);

            // create a keyFrame with duration 4s
            const KeyFrame keyFrame(Duration::seconds(4), keyValue);

            // add the keyframe to the timeline
            timeline->getKeyFrames().add(keyFrame);

            return circle;
        }
    };

    const ensemble::Registration registration("Animation", "Interpolator", [] { return std::make_shared<InterpolatorApp>(); });
}
