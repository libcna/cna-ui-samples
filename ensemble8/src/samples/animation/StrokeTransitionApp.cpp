// SPDX-License-Identifier: BSD-3-Clause
// StrokeTransitionApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/animation/transitions/stroketransition/StrokeTransitionApp.java.
#include <memory>

#include <CNAUI/animation/StrokeTransition.hpp>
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
    /// A sample in which the stroke color of a shape changes over a given time.
    class StrokeTransitionApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Pane>();
            root->setPrefSize(200, 200);
            root->setMinSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);
            root->setMaxSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);

            auto rect = std::make_shared<Rectangle>(0, 0, 150, 150);
            rect->setArcHeight(20);
            rect->setArcWidth(20);
            rect->setFill(nullptr);
            rect->setStroke(Color::DODGERBLUE);
            rect->setStrokeWidth(10);
            root->getChildren().add(rect);

            stroke = std::make_shared<StrokeTransition>(Duration::seconds(3), rect,
                                                        Color::RED, Color::DODGERBLUE);
            stroke->setCycleCount(Timeline::INDEFINITE);
            stroke->setAutoReverse(true);

            return root;
        }

        void play() override { stroke->play(); }
        void stop() override { stroke->stop(); }

    private:
        std::shared_ptr<StrokeTransition> stroke;
    };

    const ensemble::Registration registration("Animation/Transitions", "Stroke Transition", [] { return std::make_shared<StrokeTransitionApp>(); });
}
