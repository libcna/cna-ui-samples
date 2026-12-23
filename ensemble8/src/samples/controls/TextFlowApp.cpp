// SPDX-License-Identifier: BSD-3-Clause
// TextFlowApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/text/textflow/TextFlowApp.java.
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/geometry/Insets.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/layout/VBox.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>
#include <CNAUI/scene/text/Font.hpp>
#include <CNAUI/scene/text/Text.hpp>
#include <CNAUI/scene/text/TextFlow.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::text;
using cnaui::geometry::Insets;
namespace playground = ensemble::playground;

namespace
{
    /// Demonstrates some simple uses of rich text and TextFlow.The first example shows use of text with different fonts in a
    /// TextFlow. Use the Playground to experiment with different Text properties. The second example shows TextFlow and
    /// embedded objects.
    class TextFlowApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            const std::string family = "Helvetica";
            const double size = 20;

            // Simple example
            textFlow = std::make_shared<TextFlow>();
            textHello = std::make_shared<Text>("Hello ");
            textHello->setFont(Font::font(family, size));
            textBold = std::make_shared<Text>("Bold");
            textBold->setFont(Font::font(family, FontWeight::BOLD, size));
            textWorld = std::make_shared<Text>(" World");
            textWorld->setFont(Font::font(family, FontPosture::ITALIC, size));

            textFlow->getChildren().addAll(textHello, textBold, textWorld);

            // Example with embedded objects
            auto embeddedFlow = std::make_shared<TextFlow>();
            auto textEO1 = std::make_shared<Text>("Lets have ");
            textEO1->setFont(Font::font(family, size));
            auto textEO2 = std::make_shared<Text>("embedded objects: a Rectangle ");
            textEO2->setFont(Font::font(family, FontWeight::BOLD, size));
            auto rect = std::make_shared<cnaui::scene::shape::Rectangle>(80, 60);
            rect->setFill(nullptr);
            rect->setStroke(cnaui::scene::paint::Color::GREEN);
            rect->setStrokeWidth(5);
            auto textEO3 = std::make_shared<Text>(", then a button ");
            auto button = std::make_shared<Button>("click me");
            auto textEO4 = std::make_shared<Text>(", and finally an image ");
            const std::string URL = "/ensemble/samples/shared-resources/oracle.png";
            auto image = std::make_shared<cnaui::scene::image::Image>(ensemble::resource(URL));
            auto imageView = std::make_shared<cnaui::scene::image::ImageView>(image);
            auto textEO5 = std::make_shared<Text>(".");
            textEO5->setFont(Font::font(family, size));

            embeddedFlow->getChildren().addAll(textEO1, textEO2, rect, textEO3,
                                               button, textEO4, imageView, textEO5);

            auto vbox = std::make_shared<VBox>(18);
            VBox::setMargin(textFlow, Insets(5, 5, 0, 5));
            VBox::setMargin(embeddedFlow, Insets(0, 5, 5, 5));
            vbox->getChildren().addAll(textFlow, embeddedFlow);
            return vbox;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            // translateX and translateY have no range in the original; 0 to 100 is chosen here
            return {
                playground::flag("Hello strikethrough", textHello->strikethroughProperty()),
                playground::flag("Hello underline", textHello->underlineProperty()),
                playground::paint("Hello fill", textHello->fillProperty()),
                playground::number("Hello rotate", textHello->rotateProperty(), -180, 180),
                playground::number("Hello translateX", textHello->translateXProperty(), 0, 100),
                playground::number("Hello translateY", textHello->translateYProperty(), 0, 100),
                playground::flag("Bold strikethrough", textBold->strikethroughProperty()),
                playground::flag("Bold underline", textBold->underlineProperty()),
                playground::paint("Bold fill", textBold->fillProperty()),
                playground::number("Bold rotate", textBold->rotateProperty(), -180, 180),
                playground::number("Bold translateX", textBold->translateXProperty(), 0, 100),
                playground::number("Bold translateY", textBold->translateYProperty(), 0, 100),
                playground::flag("World strikethrough", textWorld->strikethroughProperty()),
                playground::flag("World underline", textWorld->underlineProperty()),
                playground::paint("World fill", textWorld->fillProperty()),
                playground::number("World rotate", textWorld->rotateProperty(), -180, 180),
                playground::number("World translateX", textWorld->translateXProperty(), 0, 100),
                playground::number("World translateY", textWorld->translateYProperty(), 0, 100),
            };
        }

    private:
        std::shared_ptr<TextFlow> textFlow;
        std::shared_ptr<Text> textHello;
        std::shared_ptr<Text> textBold;
        std::shared_ptr<Text> textWorld;
    };

    const ensemble::Registration registration("Controls/Text", "TextFlow", [] { return std::make_shared<TextFlowApp>(); });
}
