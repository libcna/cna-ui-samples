// SPDX-License-Identifier: BSD-3-Clause
// GestureEventApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/scenegraph/events/gestureevent/GestureEventApp.java.
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/collections/FXCollections.hpp>
#include <CNAUI/scene/Cursor.hpp>
#include <CNAUI/scene/control/ListView.hpp>
#include <CNAUI/scene/input/InputEvents.hpp>
#include <CNAUI/scene/input/RotateEvent.hpp>
#include <CNAUI/scene/input/SwipeEvent.hpp>
#include <CNAUI/scene/input/TouchEvent.hpp>
#include <CNAUI/scene/input/ZoomEvent.hpp>
#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/layout/VBox.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/paint/Paint.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>

#include "../../Sample.hpp"

using namespace cnaui;
using namespace cnaui::scene;
using cnaui::scene::paint::Color;

namespace
{
    /// A sample that demonstrates gesture events: scroll, zoom, rotate and swipe on the rectangle or the background, with
    /// a console that logs them.
    class GestureEventApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            // set up the console
            console->setItems(consoleObservableList);
            console->setPrefSize(CONSOLE_WIDTH, CONSOLE_HEIGHT);
            console->setMinSize(control::ListView<std::string>::USE_PREF_SIZE, control::ListView<std::string>::USE_PREF_SIZE);
            console->setMaxSize(control::ListView<std::string>::USE_PREF_SIZE, control::ListView<std::string>::USE_PREF_SIZE);
            auto root = std::make_shared<layout::VBox>();
            root->setSpacing(2);
            root->setPrefSize(SCREEN_WIDTH, SCREEN_HEIGHT);
            root->setMinSize(SCREEN_WIDTH, SCREEN_HEIGHT);
            root->setMaxSize(SCREEN_WIDTH, SCREEN_HEIGHT);
            auto border = std::make_shared<shape::Rectangle>(400, BORDER_HEIGHT);
            border->setStroke(Color::GRAY);
            border->setFill(paint::LinearGradient(0, 0, 0, 1, true, paint::CycleMethod::NO_CYCLE,
                                                  std::vector<paint::Stop>{{1, Color::rgb(156, 216, 255)}, {0, Color::rgb(156, 216, 255, 0.5)}}));
            auto smallRec = createRectangle();
            smallRec->setTranslateX(SMALL_REC_X);
            smallRec->setTranslateY(SMALL_REC_Y);
            auto box = std::make_shared<layout::Pane>();
            box->getChildren().addAll(border, smallRec);
            setEventListeners(*root, smallRec, "From background--");
            root->getChildren().addAll(console, border, smallRec);
            return root;
        }

    private:
        static constexpr int SCREEN_WIDTH = 400;
        static constexpr int SCREEN_HEIGHT = 380;
        static constexpr int CONSOLE_WIDTH = 400;
        static constexpr int CONSOLE_HEIGHT = 80;
        static constexpr int BORDER_HEIGHT = SCREEN_HEIGHT - CONSOLE_HEIGHT;
        // some offset minus BORDER_HEIGHT so it's not off in the corner
        static constexpr int SMALL_REC_Y = 20 - BORDER_HEIGHT;
        // some offset so it's not off in the corner
        static constexpr int SMALL_REC_X = 30;
        // create a console for logging mouse events
        const std::shared_ptr<control::ListView<std::string>> console = std::make_shared<control::ListView<std::string>>();
        // create a observableArrayList of logged events that will be listed in console
        const std::shared_ptr<collections::ObservableList<std::string>> consoleObservableList = collections::FXCollections::observableArrayList<std::string>();
        std::string lastEvent;
        int lastEventCount = 0;

        std::shared_ptr<shape::Rectangle> createRectangle()
        {
            auto smallRec = std::make_shared<shape::Rectangle>(100, 100, 100, 100);
            smallRec->setFill(paint::LinearGradient(0, 0, 0, 1, true, paint::CycleMethod::NO_CYCLE,
                                                    std::vector<paint::Stop>{{0, Color::ANTIQUEWHITE}, {1, Color::CORAL}}));
            smallRec->setStroke(Color::BLACK);
            smallRec->setCursor(Cursor::HAND);
            setEventListeners(*smallRec, smallRec, "From rectangle--");
            return smallRec;
        }

        void showOnConsole(const std::string& text)
        {
            if (lastEvent == text)
            {
                lastEventCount++;
                consoleObservableList->set(consoleObservableList->size() - 1, text + " (" + std::to_string(lastEventCount) + " times)");
            }
            else
            {
                if (consoleObservableList->size() == 500)
                    consoleObservableList->removeAt(0);
                consoleObservableList->add(text);
                console->scrollTo(consoleObservableList->size());
                lastEvent = text;
                lastEventCount = 1;
            }
        }

        void setEventListeners(Node& listeningNode, const std::shared_ptr<shape::Rectangle>& rectangle, const std::string& msgPrefix)
        {
            shape::Rectangle* rec = rectangle.get(); // the handlers hold it without owning it
            listeningNode.setOnSwipeDown([this, msgPrefix](input::SwipeEvent& se) {
                showOnConsole(msgPrefix + "SwipeDown event");
                se.consume();
            });
            listeningNode.setOnSwipeUp([this, msgPrefix](input::SwipeEvent& se) {
                showOnConsole(msgPrefix + "SwipeUp event");
                se.consume();
            });
            listeningNode.setOnSwipeLeft([this, msgPrefix](input::SwipeEvent& se) {
                showOnConsole(msgPrefix + "SwipeLeft event");
                se.consume();
            });
            listeningNode.setOnSwipeRight([this, msgPrefix](input::SwipeEvent& se) {
                showOnConsole(msgPrefix + "SwipeRight event");
                se.consume();
            });
            listeningNode.setOnTouchStationary([this, msgPrefix](input::TouchEvent& se) {
                showOnConsole(msgPrefix + "TouchStationary event");
                se.consume();
            });
            listeningNode.setOnScroll([this, msgPrefix, rec](input::ScrollEvent& event) {
                // scroll amount
                const double translateX = event.getDeltaX();
                const double translateY = event.getDeltaY();
                if (rec->getTranslateX() + translateX > 0 && rec->getTranslateX() + translateX < 300)
                    rec->setTranslateX(rec->getTranslateX() + translateX);
                if (rec->getTranslateY() + translateY > SMALL_REC_Y - 20 && rec->getTranslateY() + translateY < 180 + SMALL_REC_Y)
                    rec->setTranslateY(rec->getTranslateY() + translateY);
                showOnConsole(msgPrefix + "Scroll event");
                event.consume();
            });
            listeningNode.setOnZoom([this, msgPrefix, rec](input::ZoomEvent& event) {
                rec->setScaleX(rec->getScaleX() * event.getZoomFactor());
                rec->setScaleY(rec->getScaleY() * event.getZoomFactor());
                showOnConsole(msgPrefix + "Zoom event");
                event.consume();
            });
            listeningNode.setOnRotate([this, msgPrefix, rec](input::RotateEvent& event) {
                rec->setRotate(rec->getRotate() + event.getAngle());
                showOnConsole(msgPrefix + "Rotate event");
                event.consume();
            });
            listeningNode.setOnScrollStarted([this, msgPrefix](input::ScrollEvent& event) {
                showOnConsole(msgPrefix + "Scroll started");
                event.consume();
            });
            listeningNode.setOnScrollFinished([this, msgPrefix](input::ScrollEvent& event) {
                showOnConsole(msgPrefix + "Scroll finished");
                event.consume();
            });
            listeningNode.setOnZoomStarted([this, msgPrefix](input::ZoomEvent& event) {
                showOnConsole(msgPrefix + "Zoom started");
                event.consume();
            });
            listeningNode.setOnZoomFinished([this, msgPrefix](input::ZoomEvent& event) {
                showOnConsole(msgPrefix + "Zoom finished");
                event.consume();
            });
            listeningNode.setOnRotationStarted([this, msgPrefix](input::RotateEvent& event) {
                showOnConsole(msgPrefix + "Rotation started");
                event.consume();
            });
            listeningNode.setOnRotationFinished([this, msgPrefix](input::RotateEvent& event) {
                showOnConsole(msgPrefix + "Rotation finished");
                event.consume();
            });
        }
    };

    const ensemble::Registration registration("Scenegraph/Events", "Gesture Event", [] { return std::make_shared<GestureEventApp>(); });
}
