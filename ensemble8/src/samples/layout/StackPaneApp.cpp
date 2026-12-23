// SPDX-License-Identifier: BSD-3-Clause
// StackPaneApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE), ported to
// CNAUI. The original is java/ensemble/samples/layout/stackpane/StackPaneApp.java.
#include <memory>

#include <CNAUI/scene/layout/StackPane.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Ellipse.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>
#include <CNAUI/scene/text/Font.hpp>
#include <CNAUI/scene/text/Text.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::shape;
using namespace cnaui::scene::text;
using cnaui::scene::paint::Color;

namespace
{
    /// A simple example of a StackPane layout.
    class StackPaneApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto stackPane = std::make_shared<StackPane>();

            auto rectangle = std::make_shared<Rectangle>(80, 100, Color::MIDNIGHTBLUE);
            rectangle->setStroke(Color::BLACK);

            auto ellipse = std::make_shared<Ellipse>(88, 45, 30, 45);
            ellipse->setFill(Color::MEDIUMBLUE);
            ellipse->setStroke(Color::LIGHTGREY);

            auto text = std::make_shared<Text>("3");
            text->setFont(Font::font(38)); // Font.font(null, 38): the default family
            text->setFill(Color::WHITE);

            stackPane->getChildren().addAll(rectangle, ellipse, text);
            return stackPane;
        }
    };

    const ensemble::Registration registration("Layout", "StackPane", [] { return std::make_shared<StackPaneApp>(); });
}
