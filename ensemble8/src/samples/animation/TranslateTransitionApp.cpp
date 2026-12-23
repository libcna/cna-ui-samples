// SPDX-License-Identifier: BSD-3-Clause
// TranslateTransitionApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/animation/transitions/translatetransition/TranslateTransitionApp.java.
#include <memory>

#include <CNAUI/animation/Timeline.hpp>
#include <CNAUI/animation/TranslateTransition.hpp>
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

namespace
{
    /// A sample in which a node moves from one location to another over a given time.
    class TranslateTransitionApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Pane>();
            root->setPrefSize(245, 80);
            root->setMinSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);
            root->setMaxSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);

            auto circle = std::make_shared<Circle>(20, Color::CRIMSON);
            circle->setTranslateX(20);
            circle->setTranslateY(20);
            root->getChildren().add(circle);

            translate = std::make_shared<TranslateTransition>(Duration::seconds(4), circle);
            translate->setFromX(20);
            translate->setToX(220);
            translate->setCycleCount(Timeline::INDEFINITE);
            translate->setAutoReverse(true);

            return root;
        }

        void play() override { translate->play(); }
        void stop() override { translate->stop(); }

    private:
        std::shared_ptr<TranslateTransition> translate;
    };

    const ensemble::Registration registration("Animation/Transitions", "Translate Transition", [] { return std::make_shared<TranslateTransitionApp>(); });
}
