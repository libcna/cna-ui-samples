// SPDX-License-Identifier: BSD-3-Clause
// PathTransitionApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/animation/transitions/pathtransition/PathTransitionApp.java.
#include <memory>

#include <CNAUI/animation/PathTransition.hpp>
#include <CNAUI/animation/Timeline.hpp>
#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Path.hpp>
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
    /// A sample in which a node moves along a path from end to end over a given time.
    class PathTransitionApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Pane>();
            root->setPrefSize(280, 190);
            root->setMinSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);
            root->setMaxSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);

            auto rect = std::make_shared<Rectangle>(0, 0, 40, 40);
            rect->setArcHeight(10);
            rect->setArcWidth(10);
            rect->setFill(Color::ORANGE);
            root->getChildren().add(rect);

            auto path = std::make_shared<Path>(std::make_shared<MoveTo>(20, 20),
                                               std::make_shared<CubicCurveTo>(380, 0, 220, 120, 120, 80),
                                               std::make_shared<CubicCurveTo>(0, 40, 0, 240, 220, 120));
            path->setStroke(Color::DODGERBLUE);
            path->getStrokeDashArray().setAll(5.0, 5.0);
            root->getChildren().add(path);

            transition = std::make_shared<PathTransition>(Duration::seconds(4), path, rect);
            transition->setOrientation(PathTransition::OrientationType::ORTHOGONAL_TO_TANGENT);
            transition->setCycleCount(Timeline::INDEFINITE);
            transition->setAutoReverse(true);

            return root;
        }

        void play() override { transition->play(); }
        void stop() override { transition->stop(); }

    private:
        std::shared_ptr<PathTransition> transition;
    };

    const ensemble::Registration registration("Animation/Transitions", "Path Transition", [] { return std::make_shared<PathTransitionApp>(); });
}
