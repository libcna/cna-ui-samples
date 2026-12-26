// SPDX-License-Identifier: BSD-3-Clause
// AdvancedStageApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/scenegraph/advancedstage/AdvancedStageApp.java.
#include <memory>
#include <vector>

#include <CNAUI/geometry/Insets.hpp>
#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/Group.hpp>
#include <CNAUI/scene/Scene.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/effect/Effects.hpp>
#include <CNAUI/scene/input/InputEvents.hpp>
#include <CNAUI/scene/layout/VBox.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/paint/Paint.hpp>
#include <CNAUI/scene/shape/Circle.hpp>
#include <CNAUI/scene/text/Font.hpp>
#include <CNAUI/scene/text/Text.hpp>
#include <CNAUI/stage/Stage.hpp>

#include "../../Sample.hpp"

using namespace cnaui;
using namespace cnaui::scene;
using cnaui::scene::paint::Color;

namespace
{
    /// A sample with a control that creates a transparent stage that is centered on your desktop. You can drag the stage
    /// with your mouse or use the scene controls to minimize or close it. With a transparent stage, you must add your own
    /// event handlers to perform these actions.
    class AdvancedStageApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            // create a button for initializing our new stage
            auto button = std::make_shared<control::Button>("Create a Stage");
            button->setStyle("-fx-font-size: 24;");
            button->setDefaultButton(true);
            button->setOnAction([this] {
                // INITIALISATION OF THE STAGE/SCENE
                // create stage which has set stage style transparent; Java keeps a shown stage alive, here the sample does
                auto stage = std::make_shared<stage::Stage>(stage::StageStyle::TRANSPARENT);
                stages.push_back(stage);
                stage::Stage* window = stage.get();
                // create root node of scene, i.e. group
                auto rootGroup = std::make_shared<Group>();
                // create scene with set width, height and color
                auto scene = std::make_shared<Scene>(rootGroup, 200, 200, Color::TRANSPARENT);
                // set scene to stage
                stage->setScene(scene);
                // center stage on screen
                stage->centerOnScreen();
                // show the stage
                stage->show();
                // CREATION OF THE DRAGGER (CIRCLE)
                // create dragger with desired size
                auto dragger = std::make_shared<shape::Circle>(100, 100, 100);
                // fill the dragger with some nice radial background
                dragger->setFill(paint::RadialGradient(-0.3, 135, 0.5, 0.5, 1, true, paint::CycleMethod::NO_CYCLE,
                                                       std::vector<paint::Stop>{{0, Color::DARKGRAY}, {1, Color::BLACK}}));
                // when mouse button is pressed, save the initial position of screen
                rootGroup->setOnMousePressed([this, window](input::MouseEvent& me) {
                    initX = me.getScreenX() - window->getX();
                    initY = me.getScreenY() - window->getY();
                });
                // when screen is dragged, translate it accordingly
                rootGroup->setOnMouseDragged([this, window](input::MouseEvent& me) {
                    window->setX(me.getScreenX() - initX);
                    window->setY(me.getScreenY() - initY);
                });
                // CREATE MIN AND CLOSE BUTTONS
                // create button for closing application
                auto close = std::make_shared<control::Button>("Close me");
                close->setOnAction([window] { window->close(); });
                // create button for minimalising application
                auto min = std::make_shared<control::Button>("Minimize me");
                min->setOnAction([window] { window->setIconified(true); });
                // CREATE SIMPLE TEXT NODE
                auto text = std::make_shared<text::Text>("JavaFX");
                text->setFill(Color::WHITESMOKE);
                text->setEffect(std::make_shared<effect::Lighting>());
                text->setBoundsType(text::TextBoundsType::VISUAL);
                text->setFont(text::Font::font(text::Font::getDefault().getFamily(), 50));
                // USE A LAYOUT VBOX FOR EASIER POSITIONING OF VISUAL NODES ON SCENE
                auto vBox = std::make_shared<layout::VBox>();
                vBox->setSpacing(10);
                vBox->setPadding(geometry::Insets(60, 0, 0, 20));
                vBox->setAlignment(geometry::Pos::TOP_CENTER);
                vBox->getChildren().addAll(text, min, close);
                // add all nodes to main root group
                rootGroup->getChildren().addAll(dragger, vBox);
            });
            return button;
        }

    private:
        // variables for initial position of the stage at the beginning of drag
        double initX = 0;
        double initY = 0;
        std::vector<std::shared_ptr<stage::Stage>> stages;
    };

    const ensemble::Registration registration("Scenegraph", "Advanced Stage", [] { return std::make_shared<AdvancedStageApp>(); });
}
