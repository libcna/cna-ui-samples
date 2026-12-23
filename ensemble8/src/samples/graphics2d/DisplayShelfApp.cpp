// SPDX-License-Identifier: BSD-3-Clause
// DisplayShelfApp.java, DisplayShelf.java and PerspectiveImage.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or
// its affiliates; BSD 3-Clause, see ../../../LICENSE), ported to CNAUI. The originals are in
// java/ensemble/samples/graphics2d/displayshelf/.
#include <cmath>
#include <memory>
#include <numbers>
#include <string>
#include <vector>

#include <CNAUI/animation/Interpolator.hpp>
#include <CNAUI/animation/KeyFrame.hpp>
#include <CNAUI/animation/KeyValue.hpp>
#include <CNAUI/animation/Timeline.hpp>
#include <CNAUI/beans/property/Properties.hpp>
#include <CNAUI/scene/Group.hpp>
#include <CNAUI/scene/Parent.hpp>
#include <CNAUI/scene/control/ScrollBar.hpp>
#include <CNAUI/scene/effect/Effects.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/input/KeyEvent.hpp>
#include <CNAUI/scene/input/MouseEvent.hpp>
#include <CNAUI/scene/layout/Region.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>
#include <CNAUI/util/Duration.hpp>

#include "../../Sample.hpp"

using namespace cnaui::animation;
using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::effect;
using namespace cnaui::scene::image;
using namespace cnaui::scene::input;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::shape;
using cnaui::util::Duration;

namespace
{
    double toRadians(double degrees) { return degrees * std::numbers::pi / 180; }

    /// A Node that displays a image with some 2.5D perspective rotation around the Y axis.
    class PerspectiveImage final : public Parent
    {
        static constexpr double REFLECTION_SIZE = 0.25;

    public:
        static constexpr double WIDTH = 200;
        static constexpr double HEIGHT = WIDTH + (WIDTH * REFLECTION_SIZE);

    private:
        static constexpr double RADIUS_H = WIDTH / 2;
        static constexpr double BACK = WIDTH / 10;
        const std::shared_ptr<PerspectiveTransform> transform = std::make_shared<PerspectiveTransform>();

        /// The property of the original's anonymous class: its invalidated() computes the new transform.
        class AngleProperty final : public cnaui::beans::property::DoubleProperty
        {
        public:
            explicit AngleProperty(PerspectiveImage& owner) : Property(45.0), owner_(owner) {}

        protected:
            void invalidated() override
            {
                // when angle changes calculate new transform
                const double lx = (RADIUS_H - std::sin(toRadians(get())) * RADIUS_H - 1);
                const double rx = (RADIUS_H + std::sin(toRadians(get())) * RADIUS_H + 1);
                const double uly = (-std::cos(toRadians(get())) * BACK);
                const double ury = -uly;
                const auto& transform = owner_.transform;
                transform->setUlx(lx);
                transform->setUly(uly);
                transform->setUrx(rx);
                transform->setUry(ury);
                transform->setLrx(rx);
                transform->setLry(HEIGHT + uly);
                transform->setLlx(lx);
                transform->setLly(HEIGHT + ury);
            }

        private:
            PerspectiveImage& owner_;
        };

    public:
        /// Angle Property
        AngleProperty angle{*this};

        [[nodiscard]] double getAngle() const { return angle.getValue(); }
        void setAngle(double value) { angle.setValue(value); }
        cnaui::beans::property::DoubleProperty& angleModel() { return angle; }

        explicit PerspectiveImage(const std::shared_ptr<Image>& image)
        {
            auto imageView = std::make_shared<ImageView>(image);
            auto reflection = std::make_shared<Reflection>();
            reflection->setFraction(REFLECTION_SIZE);
            imageView->setEffect(reflection);
            setEffect(transform);
            getChildren().addAll(imageView);
        }
    };

    /// A ui control which displays a browse-able display shelf of images
    class DisplayShelf final : public Region
    {
    public:
        explicit DisplayShelf(const std::vector<std::shared_ptr<Image>>& images)
        {
            // set clip
            setClip(clip);
            // set ids for styling via CSS
            setId("displayshelf");
            scrollBar->setId("display-scrollbar");
            // create items
            for (std::size_t i = 0; i < images.size(); i++)
            {
                auto item = std::make_shared<PerspectiveImage>(images[i]);
                items.push_back(item);
                const double index = static_cast<double>(i);
                item->setOnMouseClicked([this, index, item = item.get()](MouseEvent&) {
                    localChange = true;
                    scrollBar->setValue(index);
                    localChange = false;
                    shiftToCenter(item);
                });
            }
            // setup scroll bar
            scrollBar->setMax(static_cast<double>(items.size()) - 1);
            scrollBar->setVisibleAmount(1);
            scrollBar->setUnitIncrement(1);
            scrollBar->setBlockIncrement(1);
            scrollBar->valueProperty().addListener(cnaui::beans::InvalidationListener([this](const cnaui::beans::Observable&) {
                if (!localChange)
                    shiftToCenter(items[static_cast<std::size_t>(std::lround(scrollBar->getValue()))].get());
            }));
            // create content
            centered->getChildren().addAll(left, right, center);
            getChildren().addAll(centered, scrollBar);
            // listen for keyboard events
            setFocusTraversable(true);
            setOnKeyPressed([this](KeyEvent& ke) {
                if (ke.getCode() == KeyCode::LEFT)
                {
                    shift(1);
                    localChange = true;
                    scrollBar->setValue(centerIndex);
                    localChange = false;
                }
                else if (ke.getCode() == KeyCode::RIGHT)
                {
                    shift(-1);
                    localChange = true;
                    scrollBar->setValue(centerIndex);
                    localChange = false;
                }
            });
            // update
            update();
        }

        void shift(int shiftAmount)
        {
            if (centerIndex <= 0 && shiftAmount > 0)
                return;
            if (centerIndex >= static_cast<int>(items.size()) - 1 && shiftAmount < 0)
                return;
            centerIndex -= shiftAmount;
            update();
        }

    protected:
        void layoutChildren() override
        {
            // update clip to our size
            clip->setWidth(getWidth());
            clip->setHeight(getHeight());
            // keep centered centered
            centered->setLayoutY((getHeight() - PerspectiveImage::HEIGHT) / 2);
            centered->setLayoutX((getWidth() - PerspectiveImage::WIDTH) / 2);
            // position scroll bar at bottom
            scrollBar->setLayoutX(10);
            scrollBar->setLayoutY(getHeight() - 25);
            scrollBar->resize(getWidth() - 20, 15);
        }

    private:
        const Duration DURATION = Duration::millis(500);
        const InterpolatorPtr INTERPOLATOR = Interpolator::EASE_BOTH;
        static constexpr double SPACING = 50;
        static constexpr double LEFT_OFFSET = -110;
        static constexpr double RIGHT_OFFSET = 110;
        static constexpr double SCALE_SMALL = 0.7;
        std::vector<std::shared_ptr<PerspectiveImage>> items;
        const std::shared_ptr<Group> centered = std::make_shared<Group>();
        const std::shared_ptr<Group> left = std::make_shared<Group>();
        const std::shared_ptr<Group> center = std::make_shared<Group>();
        const std::shared_ptr<Group> right = std::make_shared<Group>();
        int centerIndex = 0;
        std::shared_ptr<Timeline> timeline;
        const std::shared_ptr<ScrollBar> scrollBar = std::make_shared<ScrollBar>();
        bool localChange = false;
        const std::shared_ptr<Rectangle> clip = std::make_shared<Rectangle>();

        void update()
        {
            // move items to new homes in groups
            left->getChildren().clear();
            center->getChildren().clear();
            right->getChildren().clear();
            for (int i = 0; i < centerIndex; i++)
                left->getChildren().add(items[static_cast<std::size_t>(i)]);
            center->getChildren().add(items[static_cast<std::size_t>(centerIndex)]);
            for (int i = static_cast<int>(items.size()) - 1; i > centerIndex; i--)
                right->getChildren().add(items[static_cast<std::size_t>(i)]);
            // stop old timeline if there is one running
            if (timeline)
                timeline->stop();
            // create timeline to animate to new positions
            timeline = std::make_shared<Timeline>();
            // add keyframes for left items
            auto& keyFrames = timeline->getKeyFrames();
            const int leftSize = static_cast<int>(left->getChildren().size());
            for (int i = 0; i < leftSize; i++)
            {
                const auto& it = items[static_cast<std::size_t>(i)];
                const double newX = -leftSize * SPACING + SPACING * i + LEFT_OFFSET;
                keyFrames.add(KeyFrame(DURATION, KeyValue(it->translateXProperty(), newX, INTERPOLATOR), KeyValue(it->scaleXProperty(), SCALE_SMALL, INTERPOLATOR),
                                       KeyValue(it->scaleYProperty(), SCALE_SMALL, INTERPOLATOR), KeyValue(it->angle, 45.0, INTERPOLATOR)));
            }
            // add keyframe for center item
            const auto& centerItem = items[static_cast<std::size_t>(centerIndex)];
            keyFrames.add(KeyFrame(DURATION, KeyValue(centerItem->translateXProperty(), 0, INTERPOLATOR), KeyValue(centerItem->scaleXProperty(), 1.0, INTERPOLATOR),
                                   KeyValue(centerItem->scaleYProperty(), 1.0, INTERPOLATOR), KeyValue(centerItem->angle, 90.0, INTERPOLATOR)));
            // add keyframes for right items
            const int rightSize = static_cast<int>(right->getChildren().size());
            for (int i = 0; i < rightSize; i++)
            {
                const auto& it = items[items.size() - static_cast<std::size_t>(i) - 1];
                const double newX = rightSize * SPACING - SPACING * i + RIGHT_OFFSET;
                keyFrames.add(KeyFrame(DURATION, KeyValue(it->translateXProperty(), newX, INTERPOLATOR), KeyValue(it->scaleXProperty(), SCALE_SMALL, INTERPOLATOR),
                                       KeyValue(it->scaleYProperty(), SCALE_SMALL, INTERPOLATOR), KeyValue(it->angle, 135.0, INTERPOLATOR)));
            }
            // play animation
            timeline->play();
        }

        void shiftToCenter(const PerspectiveImage* item)
        {
            const auto& leftItems = left->getChildren();
            for (int i = 0; i < static_cast<int>(leftItems.size()); i++)
                if (leftItems.get(i).get() == item)
                {
                    const int shiftAmount = static_cast<int>(leftItems.size()) - i;
                    shift(shiftAmount);
                    return;
                }
            if (center->getChildren().get(0).get() == item)
                return;
            const auto& rightItems = right->getChildren();
            for (int i = 0; i < static_cast<int>(rightItems.size()); i++)
                if (rightItems.get(i).get() == item)
                {
                    const int shiftAmount = -(static_cast<int>(rightItems.size()) - i);
                    shift(shiftAmount);
                    return;
                }
        }
    };

    /// A display shelf of images using the PerspectiveTransform effect.
    class DisplayShelfApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            // load images
            std::vector<std::shared_ptr<Image>> images;
            for (int i = 0; i < 14; i++)
                images.push_back(std::make_shared<Image>(ensemble::resource("/ensemble/samples/shared-resources/Animal" + std::to_string(i + 1) + ".jpg")));
            // create display shelf
            auto displayShelf = std::make_shared<DisplayShelf>(images);
            displayShelf->setPrefSize(WIDTH, HEIGHT);
            displayShelf->getStylesheets().add(ensemble::resource("/ensemble/samples/graphics2d/displayshelf/DisplayShelf.css"));
            return displayShelf;
        }

    private:
        static constexpr double WIDTH = 450, HEIGHT = 480;
    };

    const ensemble::Registration registration("Graphics 2d", "Display Shelf", [] { return std::make_shared<DisplayShelfApp>(); });
}
