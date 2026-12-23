// SPDX-License-Identifier: BSD-3-Clause
// TimelineApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/animation/timeline/TimelineApp.java.
#include <cstdio>
#include <memory>
#include <string>

#include <CNAUI/animation/KeyFrame.hpp>
#include <CNAUI/animation/KeyValue.hpp>
#include <CNAUI/animation/Timeline.hpp>
#include <CNAUI/geometry/Insets.hpp>
#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/CheckBox.hpp>
#include <CNAUI/scene/effect/Effects.hpp>
#include <CNAUI/scene/layout/HBox.hpp>
#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/layout/VBox.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Circle.hpp>
#include <CNAUI/scene/text/Font.hpp>
#include <CNAUI/scene/text/Text.hpp>
#include <CNAUI/scene/text/TextFlow.hpp>
#include <CNAUI/util/Duration.hpp>

#include "../../Sample.hpp"

using namespace cnaui::animation;
using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::shape;
using namespace cnaui::scene::text;
using cnaui::geometry::Insets;
using cnaui::geometry::Pos;
using cnaui::scene::paint::Color;
using cnaui::util::Duration;

namespace
{
    /// String.format("%4d", value) and String.format("%4.0f", value) of Java.
    std::string fourWide(double value)
    {
        char text[32];
        std::snprintf(text, sizeof text, "%4.0f", value);
        return text;
    }

    /// A sample that demonstrates the basics of timeline creation.
    class TimelineApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Pane>();
            root->setPrefSize(253, 100);
            root->setMinSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);
            root->setMaxSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);

            // create a circle
            auto circle = std::make_shared<Circle>(25, 25, 20, Color::web("1c89f4"));
            circle->setEffect(std::make_shared<cnaui::scene::effect::Lighting>());

            // create a timeline for moving the circle
            timeline = std::make_shared<Timeline>();
            timeline->setCycleCount(Timeline::INDEFINITE);
            timeline->setAutoReverse(true);

            // add the following keyframes to the timeline
            timeline->getKeyFrames().addAll(KeyFrame(Duration::ZERO,
                                                     KeyValue(circle->translateXProperty(), 0)),
                                            KeyFrame(Duration(4000),
                                                     KeyValue(circle->translateXProperty(), 205)));

            root->getChildren().addAll(createNavigation(), circle);
            return root;
        }

    private:
        std::shared_ptr<Timeline> timeline;

        /*
         * one can start/pause/stop/play animation by
         * timeline.play();
         * timeline.pause();
         * timeline.stop();
         * timeline.playFromStart();
         */
        std::shared_ptr<VBox> createNavigation()
        {
            // method for creating navigation panel
            // start/stop/pause/play from start buttons
            auto buttonStart = std::make_shared<Button>("Start");
            buttonStart->setOnAction([this] {
                // start timeline
                timeline->play();
            });
            auto buttonStop = std::make_shared<Button>("Stop");
            buttonStop->setOnAction([this] {
                // stop timeline
                timeline->stop();
            });
            auto buttonPlayFromStart = std::make_shared<Button>("Restart");
            buttonPlayFromStart->setOnAction([this] {
                // play from start
                timeline->playFromStart();
            });
            auto buttonPause = std::make_shared<Button>("Pause");
            buttonPause->setOnAction([this] {
                // pause from start
                timeline->pause();
            });

            // text showing current time
            auto flow = std::make_shared<TextFlow>();
            auto current = std::make_shared<Text>("Current time: ");
            auto rate = std::make_shared<Text>();
            auto ms = std::make_shared<Text>(" ms");
            current->setBoundsType(TextBoundsType::VISUAL);
            ms->setBoundsType(TextBoundsType::VISUAL);
            rate->setFont(Font::font("Courier", FontWeight::BOLD, 14));
            rate->setText(fourWide(0));
            timeline->currentTimeProperty().addListener([this, rate = rate.get(), flow = flow.get()](const cnaui::beans::Observable&) {
                rate->setText(fourWide(timeline->getCurrentTime().toMillis()));
                flow->requestLayout();
            });
            flow->getChildren().addAll(current, rate, ms);

            // Autoreverse checkbox
            auto checkBoxAutoReverse = std::make_shared<CheckBox>("Auto Reverse");
            checkBoxAutoReverse->setSelected(true);
            checkBoxAutoReverse->selectedProperty().addListener([this, box = checkBoxAutoReverse.get()](const cnaui::beans::Observable&) {
                timeline->setAutoReverse(box->isSelected());
            });

            // add all navigation to layout
            auto hBox1 = std::make_shared<HBox>(10);
            hBox1->setPadding(Insets(5, 10, 0, 5));
            hBox1->getChildren().addAll(buttonStart, buttonPause,
                                        buttonStop, buttonPlayFromStart);
            hBox1->setAlignment(Pos::CENTER_LEFT);

            auto controls = std::make_shared<VBox>(10);
            controls->setPadding(Insets(0, 0, 0, 5));
            controls->getChildren().addAll(checkBoxAutoReverse, flow);
            controls->setAlignment(Pos::CENTER_LEFT);

            auto vBox = std::make_shared<VBox>(20);
            vBox->setLayoutY(60);
            vBox->getChildren().addAll(hBox1, controls);
            return vBox;
        }
    };

    const ensemble::Registration registration("Animation", "Timeline", [] { return std::make_shared<TimelineApp>(); });
}
