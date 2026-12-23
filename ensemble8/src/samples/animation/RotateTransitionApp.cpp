// SPDX-License-Identifier: BSD-3-Clause
// RotateTransitionApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/animation/transitions/rotatetransition/RotateTransitionApp.java.
#include <memory>

#include <CNAUI/animation/RotateTransition.hpp>
#include <CNAUI/animation/Timeline.hpp>
#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>
#include <CNAUI/util/Duration.hpp>

#include "../../Sample.hpp"

using namespace cnaui::animation;
using namespace cnaui::scene;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::shape;
using cnaui::scene::paint::Color;
using cnaui::util::Duration;

namespace
{
    /// A sample in which a node rotates around its center over a given time.
    class RotateTransitionApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Pane>();
            root->setPrefSize(140, 140);
            root->setMinSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);
            root->setMaxSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);

            // create rectangle
            auto rect = std::make_shared<Rectangle>(20, 20, 100, 100);
            rect->setArcHeight(20);
            rect->setArcWidth(20);
            rect->setFill(Color::ORANGE);
            root->getChildren().add(rect);

            rotate = std::make_shared<RotateTransition>(Duration::seconds(4), rect);
            rotate->setFromAngle(0);
            rotate->setToAngle(720);
            rotate->setCycleCount(Timeline::INDEFINITE);
            rotate->setAutoReverse(true);

            return root;
        }

        void play() override { rotate->play(); }
        void stop() override { rotate->stop(); }

    private:
        std::shared_ptr<RotateTransition> rotate;
    };

    const ensemble::Registration registration("Animation/Transitions", "Rotate Transition", [] { return std::make_shared<RotateTransitionApp>(); });
}
