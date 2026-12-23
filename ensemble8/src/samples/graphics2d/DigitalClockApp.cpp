// SPDX-License-Identifier: BSD-3-Clause
// DigitalClockApp.java, Clock.java and Digit.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates;
// BSD 3-Clause, see ../../../LICENSE), ported to CNAUI. The originals are in java/ensemble/samples/graphics2d/digitalclock/.
#include <array>
#include <chrono>
#include <memory>

#include <CNAUI/animation/KeyFrame.hpp>
#include <CNAUI/animation/Timeline.hpp>
#include <CNAUI/scene/Group.hpp>
#include <CNAUI/scene/Parent.hpp>
#include <CNAUI/scene/effect/Effects.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Circle.hpp>
#include <CNAUI/scene/shape/Polygon.hpp>
#include <CNAUI/scene/transform/Transform.hpp>
#include <CNAUI/util/Duration.hpp>

#include "../../Sample.hpp"

using namespace cnaui::animation;
using namespace cnaui::scene;
using namespace cnaui::scene::effect;
using namespace cnaui::scene::image;
using namespace cnaui::scene::paint;
using namespace cnaui::scene::shape;
using namespace cnaui::scene::transform;
using cnaui::util::Duration;

namespace
{
    long long currentTimeMillis()
    {
        return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
    }

    /// Simple 7 segment LED style digit. It supports the numbers 0 through 9.
    class Digit final : public Parent
    {
    public:
        Digit(const Color& onColor, const Color& offColor, std::shared_ptr<Effect> onEffect, std::shared_ptr<Effect> offEffect)
            : onColor_(onColor), offColor_(offColor), onEffect_(std::move(onEffect)), offEffect_(std::move(offEffect))
        {
            for (const auto& polygon : polygons)
                getChildren().add(polygon);
            getTransforms().add(std::make_shared<Shear>(-0.1, 0));
            showNumber(0);
        }

        void showNumber(int num)
        {
            if (num < 0 || num > 9)
                num = 0; // default to 0 for non-valid numbers
            for (std::size_t i = 0; i < 7; i++)
            {
                polygons[i]->setFill(DIGIT_COMBINATIONS[static_cast<std::size_t>(num)][i] ? onColor_ : offColor_);
                polygons[i]->setEffect(DIGIT_COMBINATIONS[static_cast<std::size_t>(num)][i] ? onEffect_ : offEffect_);
            }
        }

    private:
        static constexpr bool DIGIT_COMBINATIONS[10][7] = {
            {true, false, true, true, true, true, true},
            {false, false, false, false, true, false, true},
            {true, true, true, false, true, true, false},
            {true, true, true, false, true, false, true},
            {false, true, false, true, true, false, true},
            {true, true, true, true, false, false, true},
            {true, true, true, true, false, true, true},
            {true, false, false, false, true, false, true},
            {true, true, true, true, true, true, true},
            {true, true, true, true, true, false, true}};
        const std::array<std::shared_ptr<Polygon>, 7> polygons = {
            std::make_shared<Polygon>(2, 0, 52, 0, 42, 10, 12, 10),
            std::make_shared<Polygon>(12, 49, 42, 49, 52, 54, 42, 59, 12.0f, 59.0f, 2.0f, 54.0f),
            std::make_shared<Polygon>(12, 98, 42, 98, 52, 108, 2, 108),
            std::make_shared<Polygon>(0, 2, 10, 12, 10, 47, 0, 52),
            std::make_shared<Polygon>(44, 12, 54, 2, 54, 52, 44, 47),
            std::make_shared<Polygon>(0, 56, 10, 61, 10, 96, 0, 106),
            std::make_shared<Polygon>(44, 61, 54, 56, 54, 106, 44, 96)};
        Color onColor_;
        Color offColor_;
        std::shared_ptr<Effect> onEffect_;
        std::shared_ptr<Effect> offEffect_;
    };

    /// Clock made of 6 of the Digit classes for hours, minutes and seconds.
    class Clock final : public Parent
    {
    public:
        Clock(const Color& onColor, const Color& offColor)
        {
            // create effect for on LEDs
            auto onEffect = std::make_shared<Glow>(1.7f);
            onEffect->setInput(std::make_shared<InnerShadow>());
            // create effect for on dot LEDs
            auto onDotEffect = std::make_shared<Glow>(1.7f);
            onDotEffect->setInput(std::make_shared<InnerShadow>(5, Color::BLACK));
            // create effect for off LEDs
            auto offEffect = std::make_shared<InnerShadow>();
            // create digits
            for (int i = 0; i < 6; i++)
            {
                auto digit = std::make_shared<Digit>(onColor, offColor, onEffect, offEffect);
                digit->setLayoutX(i * 80 + ((i + 1) % 2) * 20);
                digits[static_cast<std::size_t>(i)] = digit;
                getChildren().add(digit);
            }
            // create dots
            auto dots = std::make_shared<Group>(std::make_shared<Circle>(80 + 54 + 20, 44, 6, onColor), std::make_shared<Circle>(80 + 54 + 17, 64, 6, onColor),
                                                std::make_shared<Circle>((80 * 3) + 54 + 20, 44, 6, onColor), std::make_shared<Circle>((80 * 3) + 54 + 17, 64, 6, onColor));
            dots->setEffect(onDotEffect);
            getChildren().add(dots);
            // update digits to current time and start timer to update every second
            refreshClocks();
        }

        void play()
        {
            // wait till start of next second then start a timeline to call refreshClocks() every second
            delayTimeline = std::make_shared<Timeline>();
            delayTimeline->getKeyFrames().add(KeyFrame(Duration(static_cast<double>(1000 - (currentTimeMillis() % 1000))), [this] {
                if (secondTimeline)
                    secondTimeline->stop();
                secondTimeline = std::make_shared<Timeline>();
                secondTimeline->setCycleCount(Timeline::INDEFINITE);
                secondTimeline->getKeyFrames().add(KeyFrame(Duration::seconds(1), [this] { refreshClocks(); }));
                secondTimeline->play();
            }));
            delayTimeline->play();
        }

        void stop()
        {
            delayTimeline->stop();
            if (secondTimeline)
                secondTimeline->stop();
        }

    private:
        std::array<std::shared_ptr<Digit>, 7> digits;
        std::shared_ptr<Timeline> delayTimeline, secondTimeline;

        void refreshClocks()
        {
            const auto now = std::chrono::current_zone()->to_local(std::chrono::system_clock::now());
            const std::chrono::hh_mm_ss time(std::chrono::floor<std::chrono::seconds>(now - std::chrono::floor<std::chrono::days>(now)));
            const int hours = static_cast<int>(time.hours().count());
            const int minutes = static_cast<int>(time.minutes().count());
            const int seconds = static_cast<int>(time.seconds().count());
            digits[0]->showNumber(hours / 10);
            digits[1]->showNumber(hours % 10);
            digits[2]->showNumber(minutes / 10);
            digits[3]->showNumber(minutes % 10);
            digits[4]->showNumber(seconds / 10);
            digits[5]->showNumber(seconds % 10);
        }
    };

    /// A digital clock application that demonstrates JavaFX animation, images, and effects.
    class DigitalClockApp final : public ensemble::SampleApp
    {
    public:
        static constexpr const char* IMAGE = "/ensemble/samples/shared-resources/DigitalClock-background.png";

        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Group>();
            // background image
            auto background = std::make_shared<ImageView>(std::make_shared<Image>(ensemble::resource(IMAGE)));
            // digital clock
            clock = std::make_shared<Clock>(Color::ORANGERED, Color::rgb(50, 50, 50));
            clock->setLayoutX(45);
            clock->setLayoutY(186);
            clock->getTransforms().add(std::make_shared<Scale>(0.83f, 0.83f, 0, 0));
            // add background and clock to sample
            root->getChildren().addAll(background, clock);
            return root;
        }

        void play() override { clock->play(); }
        void stop() override { clock->stop(); }

    private:
        std::shared_ptr<Clock> clock;
    };

    const ensemble::Registration registration("Graphics 2d", "Digital Clock", [] { return std::make_shared<DigitalClockApp>(); });
}
