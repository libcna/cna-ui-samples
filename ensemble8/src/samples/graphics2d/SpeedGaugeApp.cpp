// SPDX-License-Identifier: BSD-3-Clause
// SpeedGaugeApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/graphics2d/gauge/SpeedGaugeApp.java.
#include <functional>
#include <memory>

#include <CNAUI/animation/AnimationTimer.hpp>
#include <CNAUI/beans/property/Properties.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/transform/Rotate.hpp>
#include <CNAUI/scene/transform/Translate.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::image;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::transform;

namespace
{
    /// The AnimationTimer of the original's anonymous class.
    class Timer final : public cnaui::animation::AnimationTimer
    {
    public:
        explicit Timer(cnaui::beans::property::SimpleDoubleProperty& speed) : speed_(speed) {}

        void handle(long long) override
        {
            if (ascending)
                speed_.setValue(speed_.getValue() + 1);
            else
                speed_.setValue(speed_.getValue() - 1);
            if (speed_.getValue() >= 360) // Ends up making max speed ~80MPH
                ascending = false;
            if (speed_.getValue() <= 0)
                ascending = true;
        }

    private:
        cnaui::beans::property::SimpleDoubleProperty& speed_;
        bool ascending = true;
    };

    /// A sample that demonstrates a simple gauge.
    class SpeedGaugeApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto speedNeedle = std::make_shared<ImageView>(needleImg);
            auto speedRotate = std::make_shared<Rotate>(0, SPEED_CENTER_X, SPEED_CENTER_Y);
            speedNeedle->getTransforms().addAll(speedRotate, std::make_shared<Translate>(SPEED_CENTER_X - NEEDLE_CENTER_X, SPEED_CENTER_Y - NEEDLE_CENTER_Y));
            speedRotate->angleProperty().bind(speed.divide(3)->subtract(120));

            auto dial = std::make_shared<ImageView>(backgroundImg);

            auto root = std::make_shared<Pane>();
            root->setPrefSize(680, 450);
            root->setMinSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);
            root->setMaxSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);
            root->getChildren().addAll(std::make_shared<ImageView>(backgroundImg), speedNeedle);

            dial->setFitWidth(640);
            dial->setPreserveRatio(true);

            timer = std::make_shared<Timer>(speed);
            timer->start();
            return root;
        }

        void stop() override { timer->stop(); }
        void play() override { timer->start(); }

    private:
        const std::shared_ptr<Image> backgroundImg = std::make_shared<Image>(ensemble::resource("/ensemble/samples/shared-resources/gaugeBackground.png"));
        const std::shared_ptr<Image> needleImg = std::make_shared<Image>(ensemble::resource("/ensemble/samples/shared-resources/needle.png"));
        cnaui::beans::property::SimpleDoubleProperty speed{0};
        static constexpr double NEEDLE_CENTER_X = 35;
        static constexpr double NEEDLE_CENTER_Y = 218;
        static constexpr double SPEED_CENTER_X = 313;
        static constexpr double SPEED_CENTER_Y = 226;
        std::shared_ptr<cnaui::animation::AnimationTimer> timer;
    };

    const ensemble::Registration registration("Graphics 2d", "Speed Gauge", [] { return std::make_shared<SpeedGaugeApp>(); });
}
