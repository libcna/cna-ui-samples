// SPDX-License-Identifier: BSD-3-Clause
// FireworksApp.java, SanFranciscoFireworks.java and Particle.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its
// affiliates; BSD 3-Clause, see ../../../LICENSE), ported to CNAUI. The originals are in
// java/ensemble/samples/graphics2d/canvas/.
#include <algorithm>
#include <array>
#include <list>
#include <cmath>
#include <memory>
#include <numbers>
#include <random>
#include <vector>

#include <CNAUI/animation/AnimationTimer.hpp>
#include <CNAUI/scene/canvas/Canvas.hpp>
#include <CNAUI/scene/canvas/GraphicsContext.hpp>
#include <CNAUI/scene/effect/BlendMode.hpp>
#include <CNAUI/scene/effect/Effects.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/paint/Paint.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::canvas;
using namespace cnaui::scene::effect;
using namespace cnaui::scene::image;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::paint;

namespace
{
    /// Math.random(): a number from 0 up to 1.
    double random()
    {
        static std::mt19937 engine{std::random_device{}()};
        return std::uniform_real_distribution<double>(0, 1)(engine);
    }

    /// A Simple Particle that draws its self as a circle.
    class Particle
    {
    public:
        // properties for animation
        // and colouring
        double alpha;
        const double easing;
        double fade;
        double posX;
        double posY;
        double velX;
        double velY;
        const double targetX;
        const double targetY;
        const Paint color;
        const int size;
        const bool usePhysics;
        const bool shouldExplodeChildren;
        const bool hasTail;
        double lastPosX = 0;
        double lastPosY = 0;

        Particle(double posX_, double posY_, double velX_, double velY_, double targetX_, double targetY_, Paint color_, int size_, bool usePhysics_,
                 bool shouldExplodeChildren_, bool hasTail_)
            : alpha(1), easing(random() * 0.02), fade(random() * 0.1), posX(posX_), posY(posY_), velX(velX_), velY(velY_), targetX(targetX_), targetY(targetY_),
              color(std::move(color_)), size(size_), usePhysics(usePhysics_), shouldExplodeChildren(shouldExplodeChildren_), hasTail(hasTail_)
        {
        }

        bool update()
        {
            lastPosX = posX;
            lastPosY = posY;
            if (this->usePhysics) // on way down
            {
                velY += GRAVITY;
                posY += velY;
                this->alpha -= this->fade; // fade out particle
            }
            else // on way up
            {
                const double distance = (targetY - posY);
                // ease the position
                posY += distance * (0.03 + easing);
                // cap to 1
                alpha = std::min(distance * distance * 0.00005, 1.0);
            }
            posX += velX;
            return alpha < 0.005;
        }

        void draw(GraphicsContext& context) const
        {
            const double x = std::round(posX);
            const double y = std::round(posY);
            const double xVel = (x - lastPosX) * -5;
            const double yVel = (y - lastPosY) * -5;
            // set the opacity for all drawing of this particle
            context.setGlobalAlpha(random() * this->alpha);
            // draw particle
            context.setFill(color);
            context.fillOval(x - size, y - size, size + size, size + size);
            // draw the arrow triangle from where we were to where we are now
            if (hasTail)
            {
                context.setFill(Color::rgb(255, 255, 255, 0.3));
                context.fillPolygon(std::vector<double>{posX + 1.5, posX + xVel, posX - 1.5}, std::vector<double>{posY, posY + yVel, posY});
            }
        }

    private:
        static constexpr double GRAVITY = 0.06;
    };

    /// A sample that demonstrates how to draw and paint shapes, apply visual effects, blend colors in overlapping objects,
    /// and animate objects.
    class SanFranciscoFireworks final : public Pane
    {
    public:
        static constexpr int IMAGE_WIDTH = 1024;
        static constexpr int IMAGE_HEIGHT = 708;

        SanFranciscoFireworks()
        {
            // create a color palette of 180 colors
            colors[0] = RadialGradient(0, 0, 0.5, 0.5, 0.5, true, CycleMethod::NO_CYCLE,
                                       std::vector<Stop>{Stop(0, Color::WHITE), Stop(0.2, Color::hsb(59, 0.38, 1)), Stop(0.6, Color::hsb(59, 0.38, 1, 0.1)),
                                                         Stop(1, Color::hsb(59, 0.38, 1, 0))});
            for (int h = 0; h < 360; h += 2)
                colors[static_cast<std::size_t>(1 + (h / 2))] =
                    RadialGradient(0, 0, 0.5, 0.5, 0.5, true, CycleMethod::NO_CYCLE,
                                   std::vector<Stop>{Stop(0, Color::WHITE), Stop(0.2, Color::hsb(h, 1, 1)), Stop(0.6, Color::hsb(h, 1, 1, 0.1)), Stop(1, Color::hsb(h, 1, 1, 0))});
            // create canvas
            canvas = std::make_shared<Canvas>(IMAGE_WIDTH, IMAGE_HEIGHT);
            canvas->setBlendMode(BlendMode::ADD);
            canvas->setEffect(std::make_shared<Reflection>(0, 0.4, 0.15, 0));
            background = std::make_shared<ImageView>(ensemble::resource("/ensemble/samples/shared-resources/sf.jpg"));
            getChildren().addAll(background, canvas);
            // create animation timer that will be called every frame
            timer = std::make_shared<Timer>(*this);
        }

        void play() { timer->start(); }
        void stop() { timer->stop(); }

    protected:
        /// Make re-sizable and keep background image proportions and center.
        void layoutChildren() override
        {
            const double w = getWidth();
            const double h = getHeight();
            const double scale = std::min(w / IMAGE_WIDTH, h / IMAGE_HEIGHT);
            const int width = static_cast<int>(IMAGE_WIDTH * scale);
            const int height = static_cast<int>(IMAGE_HEIGHT * scale);
            const int x = static_cast<int>((w - width) / 2);
            const int y = static_cast<int>((h - height) / 2);
            background->relocate(x, y);
            background->setFitWidth(width);
            background->setFitHeight(height);
            canvas->relocate(x, y);
            canvas->setWidth(width);
            canvas->setHeight(height * 0.706);
        }

    private:
        /// The AnimationTimer of the original's anonymous class.
        class Timer final : public cnaui::animation::AnimationTimer
        {
        public:
            explicit Timer(SanFranciscoFireworks& owner) : owner_(owner) {}
            void handle(long long) override
            {
                GraphicsContext& gc = owner_.canvas->getGraphicsContext2D();
                // clear area with transparent black
                gc.setFill(Color::rgb(0, 0, 0, 0.2));
                gc.fillRect(0, 0, owner_.canvas->getWidth(), owner_.canvas->getHeight());
                // draw fireworks
                owner_.drawFireworks(gc);
                // countdown to launching the next firework
                if (owner_.countDownTillNextFirework == 0)
                {
                    owner_.countDownTillNextFirework = 10 + static_cast<int>(random() * 30);
                    owner_.fireParticle();
                }
                owner_.countDownTillNextFirework--;
            }

        private:
            SanFranciscoFireworks& owner_;
        };

        std::shared_ptr<Timer> timer;
        std::shared_ptr<Canvas> canvas;
        std::shared_ptr<ImageView> background;
        std::list<Particle> particles; // a list: particles keep their constant members, as in Java
        std::array<Paint, 181> colors;
        int countDownTillNextFirework = 40;

        void drawFireworks(GraphicsContext& gc)
        {
            std::vector<Particle> newParticles;
            for (auto iter = particles.begin(); iter != particles.end();)
            {
                Particle& firework = *iter;
                // if the update returns true then particle has expired
                if (firework.update())
                {
                    // check if it should be exploded
                    if (firework.shouldExplodeChildren)
                    {
                        if (firework.size == 9)
                            explodeCircle(firework, newParticles);
                        else if (firework.size == 8)
                            explodeSmallCircle(firework, newParticles);
                    }
                    firework.draw(gc);
                    // remove particle from those drawn
                    iter = particles.erase(iter);
                    continue;
                }
                firework.draw(gc);
                ++iter;
            }
            particles.insert(particles.end(), newParticles.begin(), newParticles.end());
        }

        void fireParticle()
        {
            particles.emplace_back(canvas->getWidth() * 0.5, canvas->getHeight() + 10, random() * 5 - 2.5, 0, 0, 150 + random() * 100, colors[0], 9, false, true, true);
        }

        void explodeCircle(const Particle& firework, std::vector<Particle>& newParticles)
        {
            const int count = 20 + static_cast<int>(60 * random());
            const bool shouldExplodeChildren = random() > 0.5;
            const double angle = (std::numbers::pi * 2) / count;
            const auto color = static_cast<std::size_t>(random() * static_cast<double>(colors.size()));
            for (int i = count; i > 0; i--)
            {
                const double randomVelocity = 4 + random() * 4;
                const double particleAngle = i * angle;
                newParticles.emplace_back(firework.posX, firework.posY, std::cos(particleAngle) * randomVelocity, std::sin(particleAngle) * randomVelocity, 0, 0, colors[color], 8,
                                          true, shouldExplodeChildren, true);
            }
        }

        static void explodeSmallCircle(const Particle& firework, std::vector<Particle>& newParticles)
        {
            const double angle = (std::numbers::pi * 2) / 12;
            for (int count = 12; count > 0; count--)
            {
                const double randomVelocity = 2 + random() * 2;
                const double particleAngle = count * angle;
                newParticles.emplace_back(firework.posX, firework.posY, std::cos(particleAngle) * randomVelocity, std::sin(particleAngle) * randomVelocity, 0, 0, firework.color, 4,
                                          true, false, false);
            }
        }
    };

    /// A sample that demonstrates how to draw and paint shapes, apply visual effects, blend colors in overlapping objects,
    /// and animate objects.
    class FireworksApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override { return sanFranciscoFireworks; }
        void play() override { sanFranciscoFireworks->play(); }
        void stop() override { sanFranciscoFireworks->stop(); }

    private:
        const std::shared_ptr<SanFranciscoFireworks> sanFranciscoFireworks = std::make_shared<SanFranciscoFireworks>();
    };

    const ensemble::Registration registration("Graphics 2d", "Canvas Fireworks", [] { return std::make_shared<FireworksApp>(); });
}
