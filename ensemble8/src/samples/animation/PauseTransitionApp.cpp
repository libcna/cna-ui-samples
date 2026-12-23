// SPDX-License-Identifier: BSD-3-Clause
// PauseTransitionApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/animation/transitions/pausetransition/PauseTransitionApp.java.
#include <memory>

#include <CNAUI/animation/PauseTransition.hpp>
#include <CNAUI/animation/SequentialTransition.hpp>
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
    /// A sample in which a node pauses over a given time.
    class PauseTransitionApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Pane>();
            root->setPrefSize(245, 100);
            root->setMinSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);
            root->setMaxSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);

            // create rectangle
            auto rect = std::make_shared<Rectangle>(-25, -25, 50, 50);
            rect->setArcHeight(15);
            rect->setArcWidth(15);
            rect->setFill(Color::CRIMSON);
            rect->setTranslateX(50);
            rect->setTranslateY(75);
            root->getChildren().add(rect);

            const Duration time = Duration::seconds(2);

            auto translate1 = std::make_shared<TranslateTransition>(time);
            translate1->setFromX(50);
            translate1->setToX(150);

            auto pause = std::make_shared<PauseTransition>(time);

            auto translate2 = std::make_shared<TranslateTransition>(time);
            translate2->setFromX(150);
            translate2->setToX(200);

            animation = std::make_shared<SequentialTransition>(rect,
                                                               translate1, pause, translate2);
            animation->setCycleCount(Timeline::INDEFINITE);
            animation->setAutoReverse(true);

            return root;
        }

        void play() override { animation->play(); }
        void stop() override { animation->stop(); }

    private:
        std::shared_ptr<Animation> animation;
    };

    const ensemble::Registration registration("Animation/Transitions", "Pause Transition", [] { return std::make_shared<PauseTransitionApp>(); });
}
