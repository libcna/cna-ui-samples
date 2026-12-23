// SPDX-License-Identifier: BSD-3-Clause
// ParallelTransitionApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/animation/transitions/paralleltransition/ParallelTransitionApp.java.
#include <memory>

#include <CNAUI/animation/FadeTransition.hpp>
#include <CNAUI/animation/ParallelTransition.hpp>
#include <CNAUI/animation/RotateTransition.hpp>
#include <CNAUI/animation/ScaleTransition.hpp>
#include <CNAUI/animation/Timeline.hpp>
#include <CNAUI/animation/TranslateTransition.hpp>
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
    /// A sample in which various transitions are executed in parallel.
    class ParallelTransitionApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Pane>();
            root->setPrefSize(400, 200);
            root->setMinSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);
            root->setMaxSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);

            auto rect = std::make_shared<Rectangle>(-25, -25, 50, 50);
            rect->setArcHeight(15);
            rect->setArcWidth(15);
            rect->setFill(Color::CRIMSON);
            rect->setTranslateX(50);
            rect->setTranslateY(75);
            root->getChildren().add(rect);

            // create parallel transition to do all 4 transitions at the same time
            auto fade = std::make_shared<FadeTransition>(Duration::seconds(3), rect);
            fade->setFromValue(1);
            fade->setToValue(0.3);
            fade->setAutoReverse(true);

            auto translate = std::make_shared<TranslateTransition>(Duration::seconds(2));
            translate->setFromX(50);
            translate->setToX(320);
            translate->setCycleCount(2);
            translate->setAutoReverse(true);

            auto rotate = std::make_shared<RotateTransition>(Duration::seconds(3));
            rotate->setByAngle(180);
            rotate->setCycleCount(4);
            rotate->setAutoReverse(true);

            auto scale = std::make_shared<ScaleTransition>(Duration::seconds(2));
            scale->setToX(2);
            scale->setToY(2);
            scale->setCycleCount(2);
            scale->setAutoReverse(true);

            parallel = std::make_shared<ParallelTransition>(rect,
                                                            fade, translate, rotate, scale);
            parallel->setCycleCount(Timeline::INDEFINITE);
            parallel->setAutoReverse(true);

            return root;
        }

        void play() override { parallel->play(); }
        void stop() override { parallel->stop(); }

    private:
        std::shared_ptr<ParallelTransition> parallel;
    };

    const ensemble::Registration registration("Animation/Transitions", "Parallel Transition", [] { return std::make_shared<ParallelTransitionApp>(); });
}
