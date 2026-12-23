// SPDX-License-Identifier: BSD-3-Clause
// FadeTransitionApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/animation/transitions/fadetransition/FadeTransitionApp.java.
#include <memory>

#include <CNAUI/animation/FadeTransition.hpp>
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
    /// A sample in which the opacity of a node changes over a given time.
    class FadeTransitionApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Pane>();
            root->setPrefSize(105, 105);
            root->setMinSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);
            root->setMaxSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);

            auto rect = std::make_shared<Rectangle>(0, 0, 100, 100);
            rect->setArcHeight(20);
            rect->setArcWidth(20);
            rect->setFill(Color::DODGERBLUE);
            root->getChildren().add(rect);

            fade = std::make_shared<FadeTransition>(Duration::seconds(4), rect);
            fade->setFromValue(1);
            fade->setToValue(0.2);
            fade->setCycleCount(Timeline::INDEFINITE);
            fade->setAutoReverse(true);

            return root;
        }

        void play() override { fade->play(); }
        void stop() override { fade->stop(); }

    private:
        std::shared_ptr<FadeTransition> fade;
    };

    const ensemble::Registration registration("Animation/Transitions", "Fade Transition", [] { return std::make_shared<FadeTransitionApp>(); });
}
