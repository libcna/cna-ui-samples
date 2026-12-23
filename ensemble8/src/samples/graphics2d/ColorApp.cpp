// SPDX-License-Identifier: BSD-3-Clause
// ColorApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/graphics2d/paints/color/ColorApp.java.
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/layout/HBox.hpp>
#include <CNAUI/scene/layout/VBox.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::effect;
using namespace cnaui::scene::image;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::paint;
using namespace cnaui::scene::shape;
using namespace cnaui::scene::text;
using cnaui::geometry::Pos;
namespace playground = ensemble::playground;

namespace
{
    /// Rectangles filled with colors.
    class ColorApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto vBox = std::make_shared<VBox>();
            vBox->setSpacing(10);
            vBox->setAlignment(Pos::CENTER);

            auto hBox = std::make_shared<HBox>();
            hBox->setSpacing(6);
            hBox->setAlignment(Pos::CENTER);
            hBox->getChildren().addAll(
                    createRectangle(Color::hsb(  0.0, 1.0, 1.0)), // hue, saturation, brightness
                    createRectangle(Color::hsb( 30.0, 1.0, 1.0)), // hue, saturation, brightness
                    createRectangle(Color::hsb( 60.0, 1.0, 1.0)), // hue, saturation, brightness
                    createRectangle(Color::hsb(120.0, 1.0, 1.0)), // hue, saturation, brightness
                    createRectangle(Color::hsb(160.0, 1.0, 1.0)), // hue, saturation, brightness
                    createRectangle(Color::hsb(200.0, 1.0, 1.0)), // hue, saturation, brightness
                    createRectangle(Color::hsb(240.0, 1.0, 1.0)), // hue, saturation, brightness
                    createRectangle(Color::hsb(280.0, 1.0, 1.0)), // hue, saturation, brightness
                    createRectangle(Color::hsb(320.0, 1.0, 1.0)) // hue, saturation, brightness
                    );

            auto hBox2 = std::make_shared<HBox>();
            hBox2->setSpacing(6);
            hBox2->setAlignment(Pos::CENTER);
            hBox2->getChildren().addAll(
                    createRectangle(Color::hsb(  0.0, 0.5, 1.0)), // hue, saturation, brightness
                    createRectangle(Color::hsb( 30.0, 0.5, 1.0)), // hue, saturation, brightness
                    createRectangle(Color::hsb( 60.0, 0.5, 1.0)), // hue, saturation, brightness
                    createRectangle(Color::hsb(120.0, 0.5, 1.0)), // hue, saturation, brightness
                    createRectangle(Color::hsb(160.0, 0.5, 1.0)), // hue, saturation, brightness
                    createRectangle(Color::hsb(200.0, 0.5, 1.0)), // hue, saturation, brightness
                    createRectangle(Color::hsb(240.0, 0.5, 1.0)), // hue, saturation, brightness
                    createRectangle(Color::hsb(280.0, 0.5, 1.0)), // hue, saturation, brightness
                    createRectangle(Color::hsb(320.0, 0.5, 1.0)) // hue, saturation, brightness
                    );

            auto hBox3 = std::make_shared<HBox>();
            hBox3->setSpacing(6);
            hBox3->setAlignment(Pos::CENTER);
            hBox3->getChildren().addAll(
                    createRectangle(Color::hsb(  0.0, 1.0, 0.5)), // hue, saturation, brightness
                    createRectangle(Color::hsb( 30.0, 1.0, 0.5)), // hue, saturation, brightness
                    createRectangle(Color::hsb( 60.0, 1.0, 0.5)), // hue, saturation, brightness
                    createRectangle(Color::hsb(120.0, 1.0, 0.5)), // hue, saturation, brightness
                    createRectangle(Color::hsb(160.0, 1.0, 0.5)), // hue, saturation, brightness
                    createRectangle(Color::hsb(200.0, 1.0, 0.5)), // hue, saturation, brightness
                    createRectangle(Color::hsb(240.0, 1.0, 0.5)), // hue, saturation, brightness
                    createRectangle(Color::hsb(280.0, 1.0, 0.5)), // hue, saturation, brightness
                    createRectangle(Color::hsb(320.0, 1.0, 0.5)) // hue, saturation, brightness
                    );

            auto hBox4 = std::make_shared<HBox>();
            hBox4->setSpacing(6);
            hBox4->setAlignment(Pos::CENTER);
            hBox4->getChildren().addAll(
                    createRectangle(Color::BLACK), //predefined color
                    createRectangle(Color::hsb(0, 0, 0.1)), //defined by hue - saturation - brightness
                    createRectangle(Color(0.2, 0.2, 0.2, 1)), //define color as new instance of color
                    createRectangle(Color::color(0.3, 0.3, 0.3)), //standard constructor
                    createRectangle(Color::rgb(102, 102, 102)), //define color by rgb
                    createRectangle(Color::web("#777777")), //define color by hex web value
                    createRectangle(Color::gray(0.6)), //define gray color
                    createRectangle(Color::grayRgb(179)), //define gray color
                    createRectangle(Color::grayRgb(179, 0.5)) //opacity can be adjusted in all constructors
                    );

            vBox->getChildren().addAll(hBox, hBox2, hBox3, hBox4);
            return vBox;
        }

    private:
        static std::shared_ptr<Rectangle> createRectangle(const Color& color)
        {
            auto rect1 = std::make_shared<Rectangle>(0, 45, 20, 20);
            //Fill rectangle with color
            rect1->setFill(color);
            return rect1;
        }
    };

    const ensemble::Registration registration("Graphics 2d/Paints", "Color", [] { return std::make_shared<ColorApp>(); });
}
