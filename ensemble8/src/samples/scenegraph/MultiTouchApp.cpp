// SPDX-License-Identifier: BSD-3-Clause
// MultiTouchApp.java, MultiTouchPane.java and MultiTouchImageView.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle
// and/or its affiliates; BSD 3-Clause, see ../../../LICENSE), ported to CNAUI. The originals are in
// java/ensemble/samples/scenegraph/events/multitouch/.
#include <array>
#include <memory>
#include <random>

#include <CNAUI/scene/effect/Effects.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/input/InputEvents.hpp>
#include <CNAUI/scene/input/RotateEvent.hpp>
#include <CNAUI/scene/input/ZoomEvent.hpp>
#include <CNAUI/scene/layout/Region.hpp>
#include <CNAUI/scene/layout/StackPane.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>

#include "../../Sample.hpp"

using namespace cnaui;
using namespace cnaui::scene;
using cnaui::scene::image::Image;
using cnaui::scene::image::ImageView;

namespace
{
    /// A picture that can be dragged, zoomed and turned.
    class MultiTouchImageView final : public layout::StackPane
    {
    public:
        explicit MultiTouchImageView(const std::shared_ptr<Image>& img)
        {
            setEffect(std::make_shared<effect::DropShadow>(effect::BlurType::GAUSSIAN, paint::Color::rgb(0, 0, 0, 0.5), 8, 0, 0, 2));
            imageView = std::make_shared<ImageView>(img);
            imageView->setSmooth(true);
            getChildren().add(imageView);
            setOnMousePressed([this](input::MouseEvent& event) {
                lastX = event.getX();
                lastY = event.getY();
                toFront();
            });
            setOnMouseDragged([this](input::MouseEvent& event) {
                const double layoutX = getLayoutX() + (event.getX() - lastX);
                const double layoutY = getLayoutY() + (event.getY() - lastY);
                if (layoutX >= 0 && layoutX <= getParent()->getLayoutBounds().getWidth())
                    setLayoutX(layoutX);
                if (layoutY >= 0 && layoutY <= getParent()->getLayoutBounds().getHeight())
                    setLayoutY(layoutY);
                if (getLayoutX() + (event.getX() - lastX) <= 0)
                    setLayoutX(0);
            });
            addEventHandler(input::ZoomEvent::ZOOM_STARTED, [this](input::ZoomEvent&) { startScale = getScaleX(); });
            addEventHandler(input::ZoomEvent::ZOOM, [this](input::ZoomEvent& event) {
                setScaleX(startScale * event.getTotalZoomFactor());
                setScaleY(startScale * event.getTotalZoomFactor());
            });
            addEventHandler(input::RotateEvent::ROTATION_STARTED, [this](input::RotateEvent&) { startRotate = getRotate(); });
            addEventHandler(input::RotateEvent::ROTATE, [this](input::RotateEvent& event) { setRotate(startRotate + event.getTotalAngle()); });
        }

    private:
        std::shared_ptr<ImageView> imageView;
        double lastX = 0, lastY = 0, startScale = 0, startRotate = 0;
    };

    /// A region with three pictures at random places and a notice in its corner.
    class MultiTouchPane final : public layout::Region
    {
    public:
        MultiTouchPane()
        {
            clipRect = std::make_shared<shape::Rectangle>();
            clipRect->setSmooth(false);
            setClip(clipRect);
            const std::string WARNING = "/ensemble/samples/shared-resources/warning.png";
            const std::string ANIMAL1 = "/ensemble/samples/shared-resources/Animal1.jpg";
            const std::string ANIMAL2 = "/ensemble/samples/shared-resources/Animal2.jpg";
            const std::string ANIMAL3 = "/ensemble/samples/shared-resources/Animal3.jpg";
            auto post = std::make_shared<Image>(ensemble::resource(WARNING));
            postView = std::make_shared<ImageView>(post);
            const std::array<std::shared_ptr<Image>, 3> img{std::make_shared<Image>(ensemble::resource(ANIMAL1)), std::make_shared<Image>(ensemble::resource(ANIMAL2)),
                                                            std::make_shared<Image>(ensemble::resource(ANIMAL3))};
            getChildren().add(postView);
            for (const auto& each : img)
                getChildren().add(std::make_shared<MultiTouchImageView>(each));
        }

    protected:
        void layoutChildren() override
        {
            const double w = getWidth();
            const double h = getHeight();
            clipRect->setWidth(w);
            clipRect->setHeight(h);
            for (const auto& child : getChildren())
            {
                if (child == postView)
                    postView->relocate(w - 15 - postView->getLayoutBounds().getWidth(), 0);
                else if (child->getLayoutX() == 0 && child->getLayoutY() == 0)
                {
                    const double iw = child->getBoundsInParent().getWidth();
                    const double ih = child->getBoundsInParent().getHeight();
                    child->setLayoutX((w - iw) * random() + 100);
                    child->setLayoutY((h - ih) * random() + 100);
                }
            }
        }

    private:
        std::shared_ptr<ImageView> postView;
        std::shared_ptr<shape::Rectangle> clipRect;

        static double random() // Math.random()
        {
            static std::mt19937 engine{std::random_device{}()};
            return std::uniform_real_distribution<double>(0, 1)(engine);
        }
    };

    /// A sample that demonstrates multi-touch support. You can zoom in and out of the images and also rotate the images
    /// with multi-touch.
    class MultiTouchApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            multiTouchPane = std::make_shared<MultiTouchPane>();
            multiTouchPane->setPrefSize(800, 400);
            return multiTouchPane;
        }

    private:
        std::shared_ptr<MultiTouchPane> multiTouchPane;
    };

    const ensemble::Registration registration("Scenegraph/Events", "Multi-Touch", [] { return std::make_shared<MultiTouchApp>(); });
}
