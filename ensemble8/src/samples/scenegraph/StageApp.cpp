// SPDX-License-Identifier: BSD-3-Clause
// StageApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/scenegraph/stage/StageApp.java.
#include <memory>
#include <vector>

#include <CNAUI/scene/Group.hpp>
#include <CNAUI/scene/Scene.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/effect/Effects.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/text/Font.hpp>
#include <CNAUI/scene/text/Text.hpp>
#include <CNAUI/stage/Stage.hpp>

#include "../../Sample.hpp"

using namespace cnaui;
using namespace cnaui::scene;

namespace
{
    /// A sample that demonstrates how to create a new stage with a scene.
    class StageApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            // create a button for initializing our new stage
            auto button = std::make_shared<control::Button>("Create a Stage");
            button->setStyle("-fx-font-size: 24;");
            button->setDefaultButton(true);
            button->setOnAction([this] {
                // Java keeps a stage alive while it is shown; here the sample keeps the stages it made.
                auto stage = std::make_shared<stage::Stage>();
                stages.push_back(stage);
                // create root node of scene, i.e. group
                auto rootGroup = std::make_shared<Group>();
                // create scene with set width, height and color
                auto scene = std::make_shared<Scene>(rootGroup, 200, 200, paint::Color::WHITESMOKE);
                // set scene to stage
                stage->setScene(scene);
                // set title to stage
                stage->setTitle("New stage");
                // center stage on screen
                stage->centerOnScreen();
                // show the stage
                stage->show();
                // add some node to scene
                auto text = std::make_shared<text::Text>(20, 110, "JavaFX");
                text->setFill(paint::Color::DODGERBLUE);
                text->setEffect(std::make_shared<effect::Lighting>());
                text->setFont(text::Font::font(text::Font::getDefault().getFamily(), 50));
                // add text to the main root group
                rootGroup->getChildren().add(text);
            });
            return button;
        }

    private:
        std::vector<std::shared_ptr<stage::Stage>> stages;
    };

    const ensemble::Registration registration("Scenegraph", "Stage", [] { return std::make_shared<StageApp>(); });
}
