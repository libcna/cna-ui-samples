// SPDX-License-Identifier: BSD-3-Clause
// TimelineEventsApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/animation/timelineevents/TimelineEventsApp.java.
#include <functional>
#include <memory>
#include <random>
#include <string>

#include <CNAUI/animation/AnimationTimer.hpp>
#include <CNAUI/animation/KeyFrame.hpp>
#include <CNAUI/animation/KeyValue.hpp>
#include <CNAUI/animation/Timeline.hpp>
#include <CNAUI/scene/effect/Effects.hpp>
#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/layout/StackPane.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Circle.hpp>
#include <CNAUI/scene/text/Text.hpp>
#include <CNAUI/util/Duration.hpp>

#include "../../Sample.hpp"

using namespace cnaui::animation;
using namespace cnaui::scene;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::shape;
using namespace cnaui::scene::text;
using cnaui::scene::paint::Color;
using cnaui::util::Duration;

namespace
{
    /// An AnimationTimer whose handle() is a function, as the anonymous class of Java.
    class Timer final : public AnimationTimer
    {
    public:
        explicit Timer(std::function<void(long long)> handler) : handler_(std::move(handler)) {}
        void handle(long long now) override { handler_(now); }

    private:
        std::function<void(long long)> handler_;
    };

    /// A sample that demonstrates events triggered during time line play. The circle changes its radius in a linear
    /// fashion during each key frame and randomly jumps to a new location along the x coordinate at the end of the key
    /// frame.
    class TimelineEventsApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            // create a circle with effect
            auto circle = std::make_shared<Circle>(20, Color::rgb(156, 216, 255));
            circle->setEffect(std::make_shared<cnaui::scene::effect::Lighting>());
            // create a text inside a circle
            auto text = std::make_shared<Text>(std::to_string(frameCount));
            text->setStroke(Color::BLACK);
            // create a layout for circle with text inside
            auto stack = std::make_shared<StackPane>();
            stack->getChildren().addAll(circle, text);
            stack->setLayoutX(30);
            stack->setLayoutY(30);

            // parent content
            auto pane = std::make_shared<Pane>(stack);
            pane->setPrefSize(300, 100);
            pane->setMaxSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);

            // create a timeline for moving the circle
            timeline = std::make_shared<Timeline>();
            timeline->setCycleCount(Timeline::INDEFINITE);
            timeline->setAutoReverse(true);

            // Add a specific action when each frame is started.
            // There are one or more frames during executing one
            // KeyFrame depending on the set Interpolator.
            timer = std::make_shared<Timer>([this, text = text.get()](long long) { text->setText(std::to_string(frameCount++)); });

            // create a keyValue with factory: scaling the circle 2times
            const KeyValue keyValueX(stack->scaleXProperty(), 2);
            const KeyValue keyValueY(stack->scaleYProperty(), 2);

            // create a keyFrame, the keyValue is reached at time 2s
            const Duration duration = Duration::seconds(2);
            // add a specific action when the keyframe is reached
            auto onFinished = [this, stack = stack.get()](auto&...) {
                stack->setTranslateX(std::uniform_real_distribution<double>(0, 1)(random) * 200); // Math.random()
                // reset counter
                frameCount = 0;
            };

            const KeyFrame keyFrame(duration, onFinished,
                                    keyValueX, keyValueY);

            // add the keyframe to the timeline
            timeline->getKeyFrames().add(keyFrame);

            return pane;
        }

        void play() override
        {
            timeline->play();
            timer->start();
        }

        void stop() override
        {
            timeline->stop();
            timer->stop();
        }

    private:
        // main timeline
        std::shared_ptr<Timeline> timeline;
        std::shared_ptr<AnimationTimer> timer;
        // variable for storing animation relative frame count
        int frameCount = 0;
        std::mt19937 random{std::random_device{}()};
    };

    const ensemble::Registration registration("Animation", "Timeline Events", [] { return std::make_shared<TimelineEventsApp>(); });
}
