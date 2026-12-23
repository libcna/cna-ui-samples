// SPDX-License-Identifier: BSD-3-Clause
// BouncingBallsApp.java, BallsScreen.java, BallsPane.java, Ball.java and Constants.java of Ensemble8 (Copyright (c) 2008,
// 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE), ported to CNAUI. The originals are in
// java/ensemble/samples/graphics2d/bouncingballs/.
#include <memory>
#include <vector>

#include <CNAUI/animation/Animation.hpp>
#include <CNAUI/animation/Interpolator.hpp>
#include <CNAUI/animation/KeyFrame.hpp>
#include <CNAUI/animation/KeyValue.hpp>
#include <CNAUI/animation/Timeline.hpp>
#include <CNAUI/geometry/Insets.hpp>
#include <CNAUI/scene/Parent.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/effect/Effects.hpp>
#include <CNAUI/scene/input/MouseEvent.hpp>
#include <CNAUI/scene/layout/VBox.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/paint/Paint.hpp>
#include <CNAUI/scene/shape/Circle.hpp>
#include <CNAUI/scene/shape/Line.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>
#include <CNAUI/util/Duration.hpp>

#include "../../Sample.hpp"

using namespace cnaui::animation;
using namespace cnaui::scene;
using namespace cnaui::scene::effect;
using namespace cnaui::scene::input;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::paint;
using namespace cnaui::scene::shape;
using cnaui::geometry::Insets;
using cnaui::util::Duration;

namespace
{
    namespace Constants
    {
        constexpr int NR_OF_BALLS = 5;
        constexpr float WIDTH = 700.0f;
        constexpr float HEIGHT = 400.0f;
        constexpr int INFOPANEL_HEIGHT = 50;
        // due to native OS stripe in stage
        constexpr float HEIGHT_CORRECTION = 30.0f;
        constexpr float BALL_RADIUS = 40.0f;
        constexpr int SPACE_X = static_cast<int>((WIDTH - NR_OF_BALLS * BALL_RADIUS * 2) / (NR_OF_BALLS + 1));
        const RadialGradient BALL_GRADIENT(45, 0.35f, 0, 0, 1, true, CycleMethod::NO_CYCLE, std::vector<Stop>{Stop(0, Color::WHITE), Stop(1, Color::BLACK)});
    }
    using namespace Constants;

    class Ball final : public Circle
    {
    public:
        explicit Ball(int index) { initBall(index); }

        void reset()
        {
            timeline->stop();
            setTranslateY(0);
        }

    private:
        const Duration DURATION = Duration::millis(850);
        static constexpr double FLOOR = HEIGHT / 2 - HEIGHT_CORRECTION - 10;
        std::shared_ptr<Timeline> timeline;

        void initBall(int index)
        {
            setRadius(BALL_RADIUS);
            setCenterX((index + 1) * 2 * BALL_RADIUS + index * SPACE_X);
            setCenterY(INFOPANEL_HEIGHT + BALL_RADIUS);
            setCache(true);
            setFill(BALL_GRADIENT);
            createTimeline();
            setOnMousePressed([this](MouseEvent&) {
                if (timeline->getStatus() != Animation::Status::RUNNING)
                    timeline->play();
                else
                    timeline->pause();
            });
        }

        void createTimeline()
        {
            timeline = std::make_shared<Timeline>();
            timeline->setCycleCount(Timeline::INDEFINITE);
            timeline->setAutoReverse(true);
            const KeyValue kv(translateYProperty(), FLOOR, Interpolator::SPLINE(0.05f, 0, 0.5f, 0));
            const KeyFrame kf(DURATION, kv);
            timeline->getKeyFrames().setAll(kf);
        }
    };

    class BallsPane final : public Parent
    {
    public:
        BallsPane() { init(); }

        void resetBalls()
        {
            for (const auto& b : balls)
                b->reset();
        }

    private:
        std::vector<std::shared_ptr<Ball>> balls;

        void init()
        {
            for (int i = 0; i < NR_OF_BALLS; i++)
                balls.push_back(std::make_shared<Ball>(i));
            getChildren().add(createBackground());
            for (const auto& ball : balls)
                getChildren().add(ball);
            createReflectionEffect();
        }

        void createReflectionEffect()
        {
            auto reflection = std::make_shared<Reflection>();
            setEffect(reflection);
        }

        static std::shared_ptr<Rectangle> createBackground()
        {
            auto rectangle = std::make_shared<Rectangle>();
            rectangle->setWidth(WIDTH);
            rectangle->setHeight(HEIGHT / 2 + BALL_RADIUS);
            rectangle->setTranslateY(INFOPANEL_HEIGHT);
            rectangle->setFill(Color::TRANSPARENT);
            return rectangle;
        }
    };

    class BallsScreen final : public Parent
    {
    public:
        [[nodiscard]] const std::shared_ptr<BallsPane>& getPane() const { return ballsPane; }

        BallsScreen() { getChildren().addAll(line, ballsPane); }

    private:
        const std::shared_ptr<Line> line = createLine();
        const std::shared_ptr<BallsPane> ballsPane = createBallsPane();

        static std::shared_ptr<Line> createLine()
        {
            auto line = std::make_shared<Line>();
            line->setEndX(WIDTH);
            line->setTranslateY(HEIGHT / 2 + INFOPANEL_HEIGHT + BALL_RADIUS);
            line->setStrokeWidth(5.0f);
            line->setStroke(Color::BLACK);
            return line;
        }

        static std::shared_ptr<BallsPane> createBallsPane() { return std::make_shared<BallsPane>(); }
    };

    /// A sample that shows animated bouncing balls. Select a ball to start or stop the animation. Select the reset button
    /// to stop all the balls.
    class BouncingBallsApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            ballsscreen = std::make_shared<BallsScreen>();
            ballsscreen->setLayoutX(15);
            ballsscreen->setLayoutY(20);
            const auto pane = ballsscreen->getPane();

            auto resetButton = std::make_shared<cnaui::scene::control::Button>("Reset");
            resetButton->setOnAction([pane] { pane->resetBalls(); });

            auto vb = std::make_shared<VBox>(10);
            vb->getChildren().addAll(resetButton, ballsscreen);
            vb->setPadding(Insets(15, 24, 15, 24));
            vb->setMaxSize(VBox::USE_PREF_SIZE, VBox::USE_PREF_SIZE);
            vb->setMinSize(VBox::USE_PREF_SIZE, VBox::USE_PREF_SIZE);
            return vb;
        }

    private:
        std::shared_ptr<BallsScreen> ballsscreen;
    };

    const ensemble::Registration registration("Graphics 2d", "Bouncing Balls", [] { return std::make_shared<BouncingBallsApp>(); });
}
