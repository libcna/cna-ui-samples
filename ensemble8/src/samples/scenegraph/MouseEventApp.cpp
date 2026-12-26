// SPDX-License-Identifier: BSD-3-Clause
// MouseEventApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/scenegraph/events/mouseevent/MouseEventApp.java.
#include <format>
#include <memory>
#include <string>

#include <CNAUI/collections/FXCollections.hpp>
#include <CNAUI/detail/JavaFormat.hpp>
#include <CNAUI/geometry/Dimension2D.hpp>
#include <CNAUI/geometry/Point2D.hpp>
#include <CNAUI/scene/Cursor.hpp>
#include <CNAUI/scene/Group.hpp>
#include <CNAUI/scene/control/ListView.hpp>
#include <CNAUI/scene/effect/Effects.hpp>
#include <CNAUI/scene/input/InputEvents.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/paint/Paint.hpp>
#include <CNAUI/scene/shape/Circle.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>

#include "../../Sample.hpp"

using namespace cnaui;
using namespace cnaui::scene;
using cnaui::detail::javaText;
using cnaui::geometry::Dimension2D;
using cnaui::geometry::Point2D;
using cnaui::scene::paint::Color;

namespace
{
    /// A sample that demonstrates mouse and scroll events and their use. You can drag the circles, and click on them to
    /// see their status in the console. The circles move when the wheel is turned over the rectangle.
    class MouseEventApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            // create a rectangle in which our circles can move
            auto rect = std::make_shared<shape::Rectangle>(rectSize.getWidth(), rectSize.getHeight(),
                                                           paint::LinearGradient(0, 0, 0, 1, true, paint::CycleMethod::NO_CYCLE,
                                                                                 std::vector<paint::Stop>{{1, Color::rgb(156, 216, 255)}, {0, Color::rgb(156, 216, 255, 0.5)}}));
            rect->setStroke(Color::BLACK);
            // create circle with method listed below: parameters: name of the circle, color of the circle, radius
            auto circleSmall = createCircle("Blue", Color::DODGERBLUE, 25);
            circleSmall->setTranslateX(smallStart.getX());
            circleSmall->setTranslateY(smallStart.getY());
            // and a second, bigger circle
            auto circleBig = createCircle("Orange", Color::CORAL, 40);
            circleBig->setTranslateX(bigStart.getX());
            circleBig->setTranslateY(bigStart.getY());
            // we can set mouse event to any node, also on the rectangle
            rect->setOnMouseMoved([this](input::MouseEvent& me) {
                // log mouse move to console, method listed below
                showOnConsole("Mouse moved, x: " + javaText(me.getX()) + ", y: " + javaText(me.getY()));
            });
            rect->setOnScroll([this, circleSmall, circleBig](input::ScrollEvent& event) {
                double translateX = event.getDeltaX();
                double translateY = event.getDeltaY();
                // reduce the deltas for the circles to stay in the screen
                for (const auto& c : {circleSmall, circleBig})
                {
                    if (c->getTranslateX() + translateX + c->getRadius() > rectSize.getWidth())
                        translateX = rectSize.getWidth() - c->getTranslateX() - c->getRadius();
                    if (c->getTranslateX() + translateX - c->getRadius() < 0)
                        translateX = -c->getTranslateX() + c->getRadius();
                    if (c->getTranslateY() + translateY + c->getRadius() > rectSize.getHeight())
                        translateY = rectSize.getHeight() - c->getTranslateY() - c->getRadius();
                    if (c->getTranslateY() + translateY - c->getRadius() < 0)
                        translateY = -c->getTranslateY() + c->getRadius();
                }
                // move the circles
                for (const auto& c : {circleSmall, circleBig})
                {
                    c->setTranslateX(c->getTranslateX() + translateX);
                    c->setTranslateY(c->getTranslateY() + translateY);
                }
                // log event
                showOnConsole("Scrolled, deltaX: " + javaText(event.getDeltaX()) + ", deltaY: " + javaText(event.getDeltaY()));
            });
            // create a console for logging mouse events
            auto console = std::make_shared<control::ListView<std::string>>();
            // set up the console
            console->setItems(consoleObservableList);
            console->setLayoutY(rectSize.getHeight() + 5);
            console->setPrefSize(consoleSize.getWidth(), consoleSize.getHeight());
            return std::make_shared<Group>(rect, circleBig, circleSmall, console);
        }

    private:
        const Dimension2D rectSize{310.0, 150.0};
        const Dimension2D consoleSize{310.0, 150.0};
        const Point2D smallStart{50.0, 50.0};
        const Point2D bigStart{180.0, 50.0};
        // variables for storing initial position before drag of circle
        double initX = 0;
        double initY = 0;
        Point2D dragAnchor;
        // create a observableArrayList of logged events listed in the console
        const std::shared_ptr<collections::ObservableList<std::string>> consoleObservableList = collections::FXCollections::observableArrayList<std::string>();

        std::shared_ptr<shape::Circle> createCircle(const std::string& name, const Color& color, int radius)
        {
            // create a circle with desired name, color and radius
            auto circle = std::make_shared<shape::Circle>(radius, paint::RadialGradient(0, 0, 0.2, 0.3, 1, true, paint::CycleMethod::NO_CYCLE,
                                                                                         std::vector<paint::Stop>{{0, Color::rgb(250, 250, 255)}, {1, color}}));
            // add a shadow effect
            circle->setEffect(std::make_shared<effect::InnerShadow>(7, color.darker().darker()));
            // change a cursor when it is over circle
            circle->setCursor(Cursor::HAND);
            // add a mouse listeners; the handlers hold the circle without owning it
            shape::Circle* self = circle.get();
            circle->setOnMouseClicked([this, name](input::MouseEvent& me) {
                const int count = me.getClickCount();
                showOnConsole(std::format("Clicked on {} {} {}", name, count, count > 1 ? "times" : "time"));
                // the event will be passed only to the circle which is on front
                me.consume();
            });
            circle->setOnMouseDragged([this, name, self](input::MouseEvent& me) {
                const double dragX = me.getSceneX() - dragAnchor.getX();
                const double dragY = me.getSceneY() - dragAnchor.getY();
                // calculate new position of the circle
                const double newXPosition = initX + dragX;
                const double newYPosition = initY + dragY;
                // if new position do not exceeds borders of the rectangle, translate to this position
                if (newXPosition >= self->getRadius() && newXPosition <= rectSize.getWidth() - self->getRadius())
                    self->setTranslateX(newXPosition);
                if (newYPosition >= self->getRadius() && newYPosition <= rectSize.getHeight() - self->getRadius())
                    self->setTranslateY(newYPosition);
                showOnConsole(name + " dragged (x:" + javaText(dragX) + ", y:" + javaText(dragY) + ")");
            });
            circle->setOnMouseEntered([this, name, self](input::MouseEvent&) {
                // change the z-coordinate of the circle
                self->toFront();
                showOnConsole("Mouse entered " + name);
            });
            circle->setOnMouseExited([this, name](input::MouseEvent&) { showOnConsole("Mouse exited " + name); });
            circle->setOnMousePressed([this, name, self](input::MouseEvent& me) {
                // when mouse is pressed, store initial position
                initX = self->getTranslateX();
                initY = self->getTranslateY();
                dragAnchor = Point2D(me.getSceneX(), me.getSceneY());
                showOnConsole("Mouse pressed above " + name);
            });
            circle->setOnMouseReleased([this, name](input::MouseEvent&) { showOnConsole("Mouse released above " + name); });
            return circle;
        }

        void showOnConsole(const std::string& text)
        {
            // if there is 8 items in list, delete first log message, shift other logs and add a new one to end position
            if (consoleObservableList->size() == 8)
                consoleObservableList->removeAt(0);
            consoleObservableList->add(text);
        }
    };

    const ensemble::Registration registration("Scenegraph/Events", "MouseEvent", [] { return std::make_shared<MouseEventApp>(); });
}
