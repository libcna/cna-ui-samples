// SPDX-License-Identifier: BSD-3-Clause
// FillTransitionApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/animation/transitions/filltransition/FillTransitionApp.java.
#include <memory>

#include <CNAUI/animation/FillTransition.hpp>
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
    /// A sample in which the filling of a shape changes over a given time.
    class FillTransitionApp final : public ensemble::SampleApp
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

            fill = std::make_shared<FillTransition>(Duration::seconds(3), rect,
                                                    Color::RED, Color::DODGERBLUE);
            fill->setCycleCount(Timeline::INDEFINITE);
            fill->setAutoReverse(true);

            return root;
        }

        void play() override { fill->play(); }
        void stop() override { fill->stop(); }

    private:
        std::shared_ptr<FillTransition> fill;
    };

    const ensemble::Registration registration("Animation/Transitions", "Fill Transition", [] { return std::make_shared<FillTransitionApp>(); });
}
