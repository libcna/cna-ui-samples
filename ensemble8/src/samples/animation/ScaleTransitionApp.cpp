// SPDX-License-Identifier: BSD-3-Clause
// ScaleTransitionApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/animation/transitions/scaletransition/ScaleTransitionApp.java.
#include <memory>

#include <CNAUI/animation/ScaleTransition.hpp>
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
    /// A sample in which a node scales larger and smaller over a given time.
    class ScaleTransitionApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Pane>();
            root->setPrefSize(180, 180);
            root->setMinSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);
            root->setMaxSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);

            auto rect = std::make_shared<Rectangle>(50, 50, 50, 50);
            rect->setArcHeight(15);
            rect->setArcWidth(15);
            rect->setFill(Color::ORANGE);
            root->getChildren().add(rect);

            scale = std::make_shared<ScaleTransition>(Duration::seconds(4), rect);
            scale->setToX(3);
            scale->setToY(3);
            scale->setCycleCount(Timeline::INDEFINITE);
            scale->setAutoReverse(true);

            return root;
        }

        void play() override { scale->play(); }
        void stop() override { scale->stop(); }

    private:
        std::shared_ptr<ScaleTransition> scale;
    };

    const ensemble::Registration registration("Animation/Transitions", "Scale Transition", [] { return std::make_shared<ScaleTransitionApp>(); });
}
