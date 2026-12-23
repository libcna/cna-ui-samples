// SPDX-License-Identifier: BSD-3-Clause
// StopWatchApp.java, Watch.java, Dial.java, DigitalClock.java and StopWatchButton.java of Ensemble8 (Copyright (c) 2008,
// 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE), ported to CNAUI. The originals are in
// java/ensemble/samples/graphics2d/stopwatch/.
#include <array>
#include <chrono>
#include <cmath>
#include <format>
#include <memory>
#include <numbers>
#include <string>
#include <vector>

#include <CNAUI/animation/Animation.hpp>
#include <CNAUI/animation/KeyFrame.hpp>
#include <CNAUI/animation/Timeline.hpp>
#include <CNAUI/geometry/VPos.hpp>
#include <CNAUI/scene/Cursor.hpp>
#include <CNAUI/scene/Group.hpp>
#include <CNAUI/scene/Parent.hpp>
#include <CNAUI/scene/effect/Effects.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/input/MouseEvent.hpp>
#include <CNAUI/scene/layout/HBox.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/paint/Paint.hpp>
#include <CNAUI/scene/shape/Circle.hpp>
#include <CNAUI/scene/shape/Ellipse.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>
#include <CNAUI/scene/text/Font.hpp>
#include <CNAUI/scene/text/Text.hpp>
#include <CNAUI/scene/transform/Transform.hpp>
#include <CNAUI/util/Duration.hpp>

#include "../../Sample.hpp"

using namespace cnaui::animation;
using namespace cnaui::scene;
using namespace cnaui::scene::effect;
using namespace cnaui::scene::image;
using namespace cnaui::scene::input;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::paint;
using namespace cnaui::scene::shape;
using namespace cnaui::scene::text;
using namespace cnaui::scene::transform;
using cnaui::geometry::VPos;
using cnaui::util::Duration;

namespace
{
    double toRadians(double degrees) { return degrees * std::numbers::pi / 180; }

    class Dial final : public Parent
    {
    public:
        Dial(double radius, bool hasNumbers, int numOfMarks, int numOfMinorMarks, const Color& color, bool hasEffect)
            : radius_(radius), color_(color), numOfMarks_(numOfMarks), numOfMinorMarks_(numOfMinorMarks)
        {
            configureHand();
            if (hasEffect)
                configureEffect();
            if (hasNumbers)
                getChildren().add(createNumbers());
            getChildren().addAll(createTickMarks(), handEffectGroup);
        }

        Dial(double radius, bool hasNumbers, int numOfMarks, int numOfMinorMarks, const std::string& name, const Color& color, bool hasEffect)
            : Dial(radius, hasNumbers, numOfMarks, numOfMinorMarks, color, hasEffect)
        {
            configureName(name);
            getChildren().add(this->name_);
        }

        void setAngle(double angle)
        {
            auto rotate = std::make_shared<Rotate>(angle);
            hand->getTransforms().clear();
            hand->getTransforms().add(rotate);
        }

    private:
        //visual nodes
        const double radius_;
        const Color color_;
        const Color FILL_COLOR = Color::web("#0A0A0A");
        const Font NUMBER_FONT = Font(16);
        const std::shared_ptr<Text> name_ = std::make_shared<Text>();
        const std::shared_ptr<Group> hand = std::make_shared<Group>();
        const std::shared_ptr<Group> handEffectGroup = std::make_shared<Group>(hand);
        const std::shared_ptr<DropShadow> handEffect = std::make_shared<DropShadow>();
        int numOfMarks_;
        int numOfMinorMarks_;

        std::shared_ptr<Group> createTickMarks()
        {
            auto group = std::make_shared<Group>();
            for (int i = 0; i < numOfMarks_; i++)
            {
                const double angle = (360 / numOfMarks_) * (i);
                group->getChildren().add(createTic(angle, radius_ / 10, 1.5));
            }
            for (int i = 0; i < numOfMinorMarks_; i++)
            {
                const double angle = (360 / numOfMinorMarks_) * i;
                group->getChildren().add(createTic(angle, radius_ / 20, 1));
            }
            return group;
        }

        std::shared_ptr<Rectangle> createTic(double angle, double width, double height)
        {
            auto rectangle = std::make_shared<Rectangle>(-width / 2, -height / 2, width, height);
            rectangle->setFill(Color::rgb(10, 10, 10));
            rectangle->setRotate(angle);
            rectangle->setLayoutX(radius_ * std::cos(toRadians(angle)));
            rectangle->setLayoutY(radius_ * std::sin(toRadians(angle)));
            return rectangle;
        }

        void configureName(const std::string& string)
        {
            const Font font(9);
            name_->setText(string);
            name_->setBoundsType(TextBoundsType::VISUAL);
            name_->setLayoutX(-name_->getBoundsInLocal().getWidth() / 2 + 4.8);
            name_->setLayoutY(radius_ * 1 / 2 + 4);
            name_->setFill(FILL_COLOR);
            name_->setFont(font);
        }

        std::shared_ptr<Group> createNumbers()
        {
            return std::make_shared<Group>(createNumber("30", -9.5, radius_ - 16 + 4.5), createNumber("0", -4.7, -radius_ + 22), createNumber("45", -radius_ + 10, 5),
                                           createNumber("15", radius_ - 30, 5));
        }

        std::shared_ptr<Text> createNumber(const std::string& number, double layoutX, double layoutY)
        {
            auto text = std::make_shared<Text>(number);
            text->setLayoutX(layoutX);
            text->setLayoutY(layoutY);
            text->setTextAlignment(TextAlignment::CENTER);
            text->setFill(FILL_COLOR);
            text->setFont(NUMBER_FONT);
            return text;
        }

        void configureHand()
        {
            auto circle = std::make_shared<Circle>(0, 0, radius_ / 18);
            circle->setFill(color_);
            auto rectangle1 = std::make_shared<Rectangle>(-0.5 - radius_ / 140, radius_ / 7 - radius_ / 1.08, radius_ / 70 + 1, radius_ / 1.08);
            auto rectangle2 = std::make_shared<Rectangle>(-0.5 - radius_ / 140, radius_ / 3.5 - radius_ / 7, radius_ / 70 + 1, radius_ / 7);
            rectangle1->setFill(color_);
            rectangle2->setFill(Color::BLACK);
            hand->getChildren().addAll(circle, rectangle1, rectangle2);
        }

        void configureEffect()
        {
            handEffect->setOffsetX(radius_ / 40);
            handEffect->setOffsetY(radius_ / 40);
            handEffect->setRadius(6);
            handEffect->setColor(Color::web("#000000"));

            auto lighting = std::make_shared<Lighting>();
            auto light = std::make_shared<Light::Distant>();
            light->setAzimuth(225);
            lighting->setLight(light);
            handEffect->setInput(lighting);

            handEffectGroup->setEffect(handEffect);
        }
    };

    class DigitalClock final : public Parent
    {
    public:
        const Font FONT = Font(16);

        DigitalClock()
        {
            configureDigits();
            configureDots();
            configureHbox();
            getChildren().addAll(hBox);
        }

        void refreshDigits(const std::string& time) //expecting time in format "xx:xx:xx"
        {
            for (std::size_t i = 0; i < digits.size(); i++)
                digits[i]->setText(time.substr(i, 1));
        }

    private:
        const std::shared_ptr<HBox> hBox = std::make_shared<HBox>();
        std::array<std::shared_ptr<Text>, 8> digits;
        std::array<std::shared_ptr<Group>, 8> digitsGroup;
        static constexpr std::array<std::size_t, 6> numbers = {0, 1, 3, 4, 6, 7};

        void configureDigits()
        {
            for (const std::size_t i : numbers)
            {
                digits[i] = std::make_shared<Text>("0");
                digits[i]->setFont(FONT);
                digits[i]->setTextOrigin(VPos::TOP);
                digits[i]->setLayoutX(2.3);
                digits[i]->setLayoutY(-1);
                std::shared_ptr<Rectangle> background;
                if (i < 6)
                {
                    background = createBackground(Color::web("#a39f91"), Color::web("#FFFFFF"));
                    digits[i]->setFill(Color::web("#000000"));
                }
                else
                {
                    background = createBackground(Color::web("#bdbeb3"), Color::web("#FF0000"));
                    digits[i]->setFill(Color::web("#FFFFFF"));
                }
                digitsGroup[i] = std::make_shared<Group>(background, digits[i]);
            }
        }

        void configureDots()
        {
            digits[2] = createDot(":");
            digitsGroup[2] = std::make_shared<Group>(createDotBackground(), digits[2]);
            digits[5] = createDot(".");
            digitsGroup[5] = std::make_shared<Group>(createDotBackground(), digits[5]);
        }

        static std::shared_ptr<Rectangle> createDotBackground()
        {
            auto background = std::make_shared<Rectangle>(8, 17, Color::TRANSPARENT);
            background->setStroke(Color::TRANSPARENT);
            background->setStrokeWidth(2);
            return background;
        }

        std::shared_ptr<Text> createDot(const std::string& string)
        {
            auto text = std::make_shared<Text>(string);
            text->setFill(Color::web("#000000"));
            text->setFont(FONT);
            text->setTextOrigin(VPos::TOP);
            text->setLayoutX(1);
            text->setLayoutY(-4);
            return text;
        }

        static std::shared_ptr<Rectangle> createBackground(const Color& stroke, const Color& fill)
        {
            auto background = std::make_shared<Rectangle>(14, 17, fill);
            background->setStroke(stroke);
            background->setStrokeWidth(2);
            background->setEffect(std::make_shared<Lighting>());
            background->setCache(true);
            return background;
        }

        void configureHbox()
        {
            for (const auto& group : digitsGroup)
                hBox->getChildren().add(group);
            hBox->setSpacing(1);
        }
    };

    class StopWatchButton final : public Parent
    {
    public:
        StopWatchButton(const Color& colorWeak, const Color& colorStrong) : colorWeak_(colorWeak), colorStrong_(colorStrong)
        {
            configureDesign();
            setCursor(Cursor::HAND);
            getChildren().addAll(rectangleVisual, rectangleSmall, rectangleBig, rectangleWatch);
        }

        void moveDown() { move(0); }
        void moveUp() { move(7); }

    private:
        const Color colorWeak_;
        const Color colorStrong_;
        const std::shared_ptr<Rectangle> rectangleSmall = std::make_shared<Rectangle>(14, 7);
        const std::shared_ptr<Rectangle> rectangleBig = std::make_shared<Rectangle>(28, 5);
        const std::shared_ptr<Rectangle> rectangleWatch = std::make_shared<Rectangle>(24, 14);
        const std::shared_ptr<Rectangle> rectangleVisual = std::make_shared<Rectangle>(28, 7 + 5 + 14);

        void configureDesign()
        {
            rectangleVisual->setLayoutY(0.0f);
            rectangleVisual->setLayoutX(-14);
            rectangleVisual->setFill(Color::TRANSPARENT);

            Paint fill = LinearGradient(0, 0, 1, 0, true, CycleMethod::NO_CYCLE, std::vector<Stop>{Stop(0, colorWeak_), Stop(0.5, colorStrong_), Stop(1, colorWeak_)});
            rectangleSmall->setLayoutX(-7);
            rectangleSmall->setLayoutY(5);
            rectangleSmall->setFill(fill);

            fill = LinearGradient(0, 0, 1, 0, true, CycleMethod::NO_CYCLE, std::vector<Stop>{Stop(0, colorStrong_), Stop(0.5, colorWeak_), Stop(1, colorStrong_)});
            rectangleBig->setLayoutX(-14);
            rectangleBig->setLayoutY(0);
            rectangleBig->setFill(fill);

            fill = LinearGradient(0, 0, 1, 0, true, CycleMethod::NO_CYCLE,
                                  std::vector<Stop>{Stop(0, Color::web("#4e605f")), Stop(0.2, Color::web("#c3d6d5")), Stop(0.5, Color::web("#f9ffff")), Stop(0.8, Color::web("#c3d6d5")),
                                                    Stop(1, Color::web("#4e605f"))});
            rectangleWatch->setFill(fill);
            rectangleWatch->setLayoutX(-12);
            rectangleWatch->setLayoutY(12);
        }

        void move(double smallRectHeight)
        {
            rectangleSmall->setHeight(smallRectHeight);
            rectangleSmall->setTranslateY(7 - smallRectHeight);
            rectangleBig->setTranslateY(7 - smallRectHeight);
        }
    };

    class Watch final : public Parent
    {
    public:
        Watch()
        {
            configureBackground();
            myLayout();
            configureListeners();
            configureTimeline();
            getChildren().addAll(background, minutesDial, tenthsDial, digitalClock, mainDial, startButton, stopButton);
        }

        void startStop()
        {
            if (time->getStatus() != Animation::Status::STOPPED)
            {
                // if started, stop it
                time->stop();
                lastClockTime = 0;
            }
            else
            {
                // if stopped, restart
                time->play();
            }
        }

        void stopReset()
        {
            if (time->getStatus() != Animation::Status::STOPPED)
            {
                // if started, stop it
                time->stop();
                lastClockTime = 0;
            }
            else
            {
                // if stopped, reset it
                lastClockTime = 0;
                elapsedMillis = 0;
                refreshTimeDisplay(0, 0, 0);
            }
        }

        static std::shared_ptr<Image> loadImage() { return std::make_shared<Image>(ensemble::resource("/ensemble/samples/shared-resources/stopwatch.png")); }

    private:
        //visual nodes
        const std::shared_ptr<Dial> mainDial = std::make_shared<Dial>(117, true, 12, 60, Color::RED, true);
        const std::shared_ptr<Dial> minutesDial = std::make_shared<Dial>(30, false, 12, 60, "minutes", Color::BLACK, false);
        const std::shared_ptr<Dial> tenthsDial = std::make_shared<Dial>(30, false, 12, 60, "10ths", Color::BLACK, false);
        const std::shared_ptr<Group> background = std::make_shared<Group>();
        const std::shared_ptr<DigitalClock> digitalClock = std::make_shared<DigitalClock>();
        const std::shared_ptr<StopWatchButton> startButton = std::make_shared<StopWatchButton>(Color::web("#8cc700"), Color::web("#71a000"));
        const std::shared_ptr<StopWatchButton> stopButton = std::make_shared<StopWatchButton>(Color::web("#AA0000"), Color::web("#660000"));
        /// The number of milliseconds which have elapsed while the stopwatch has been running. That is, it is the total
        /// time kept on the stopwatch.
        long long elapsedMillis = 0;
        /// Keeps track of the amount of the clock time (CPU clock) when the stopwatch run plunger was pressed, or when the
        /// last tick even occurred. This is used to calculate the elapsed time delta.
        long long lastClockTime = 0;
        const std::shared_ptr<Timeline> time = std::make_shared<Timeline>();

        static long long currentTimeMillis()
        {
            return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
        }

        void configureTimeline()
        {
            time->setCycleCount(Timeline::INDEFINITE);
            const KeyFrame keyFrame(Duration::millis(47), [this] { calculate(); });
            time->getKeyFrames().add(keyFrame);
        }

        void configureBackground()
        {
            auto imageView = std::make_shared<ImageView>();
            imageView->setImage(loadImage());

            auto circle1 = std::make_shared<Circle>();
            circle1->setCenterX(140);
            circle1->setCenterY(140);
            circle1->setRadius(120);
            circle1->setFill(Color::TRANSPARENT);
            circle1->setStroke(Color::web("#0A0A0A"));
            circle1->setStrokeWidth(0.3);

            auto circle2 = std::make_shared<Circle>();
            circle2->setCenterX(140);
            circle2->setCenterY(140);
            circle2->setRadius(118);
            circle2->setFill(Color::TRANSPARENT);
            circle2->setStroke(Color::web("#0A0A0A"));
            circle2->setStrokeWidth(0.3);

            auto circle3 = std::make_shared<Circle>();
            circle3->setCenterX(140);
            circle3->setCenterY(140);
            circle3->setRadius(140);
            circle3->setFill(Color::TRANSPARENT);
            circle3->setStroke(Color::web("#818a89"));
            circle3->setStrokeWidth(1);

            auto ellipse = std::make_shared<Ellipse>(140, 95, 180, 95);
            auto ellipseClip = std::make_shared<Circle>(140, 140, 140);
            ellipse->setFill(Color::web("#535450"));
            ellipse->setStrokeWidth(0);
            auto ellipseEffect = std::make_shared<GaussianBlur>();
            ellipseEffect->setRadius(10);
            ellipse->setEffect(ellipseEffect);
            ellipse->setOpacity(0.1);
            ellipse->setClip(ellipseClip);
            background->getChildren().addAll(imageView, circle1, circle2, circle3, ellipse);
        }

        void myLayout()
        {
            mainDial->setLayoutX(140);
            mainDial->setLayoutY(140);

            minutesDial->setLayoutX(100);
            minutesDial->setLayoutY(100);

            tenthsDial->setLayoutX(180);
            tenthsDial->setLayoutY(100);

            digitalClock->setLayoutX(79);
            digitalClock->setLayoutY(195);

            startButton->setLayoutX(223);
            startButton->setLayoutY(1);
            startButton->getTransforms().add(std::make_shared<Rotate>(360 / 12));

            stopButton->setLayoutX(59.5);
            stopButton->setLayoutY(0);
            stopButton->getTransforms().add(std::make_shared<Rotate>(-360 / 12));
        }

        void configureListeners()
        {
            startButton->setOnMousePressed([this](MouseEvent& me) {
                startButton->moveDown();
                me.consume();
            });
            stopButton->setOnMousePressed([this](MouseEvent& me) {
                stopButton->moveDown();
                me.consume();
            });
            startButton->setOnMouseReleased([this](MouseEvent& me) {
                startButton->moveUp();
                startStop();
                me.consume();
            });
            stopButton->setOnMouseReleased([this](MouseEvent& me) {
                stopButton->moveUp();
                stopReset();
                me.consume();
            });
            startButton->setOnMouseDragged([](MouseEvent& me) { me.consume(); });
            stopButton->setOnMouseDragged([](MouseEvent& me) { me.consume(); });
        }

        //MODEL
        void calculate()
        {
            if (lastClockTime == 0)
                lastClockTime = currentTimeMillis();

            const long long now = currentTimeMillis();
            const long long delta = now - lastClockTime;

            elapsedMillis += delta;

            const int tenths = static_cast<int>((elapsedMillis / 10) % 100);
            const int seconds = static_cast<int>((elapsedMillis / 1000) % 60);
            const int mins = static_cast<int>((elapsedMillis / 60000) % 60);

            refreshTimeDisplay(mins, seconds, tenths);

            lastClockTime = now;
        }

        void refreshTimeDisplay(int mins, int seconds, int tenths)
        {
            const double handAngle = ((360 / 60) * seconds);
            mainDial->setAngle(handAngle);

            const double tenthsHandAngle = ((360 / 100.0) * tenths);
            tenthsDial->setAngle(tenthsHandAngle);

            const double minutesHandAngle = ((360 / 60.0) * mins);
            minutesDial->setAngle(minutesHandAngle);

            const std::string timeString = std::format("{:02}:{:02}.{:02}", mins, seconds, tenths);
            digitalClock->refreshDigits(timeString);
        }
    };

    /// An animated stopwatch. Click the green button to start the stopwatch and click the red button to stop it.
    class StopWatchApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            watch = std::make_shared<Watch>();
            watch->setLayoutX(15);
            watch->setLayoutY(20);
            return watch;
        }

    private:
        std::shared_ptr<Watch> watch;
    };

    const ensemble::Registration registration("Graphics 2d", "Stopwatch", [] { return std::make_shared<StopWatchApp>(); });
}
