// SPDX-License-Identifier: BSD-3-Clause
// CustomNodeApp.java and MyNode.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause,
// see ../../../LICENSE), ported to CNAUI. The originals are in java/ensemble/samples/scenegraph/customnode/.
#include <memory>
#include <string>

#include <CNAUI/geometry/Insets.hpp>
#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/Group.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/layout/HBox.hpp>
#include <CNAUI/scene/layout/VBox.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Polygon.hpp>

#include "../../Sample.hpp"

using namespace cnaui;
using namespace cnaui::scene;

namespace
{
    /// A node of one's own: a Group that holds a framed label.
    class MyNode final : public Group
    {
    public:
        explicit MyNode(const std::string& name)
        {
            text = std::make_shared<control::Label>(name);
            text->setStyle("-fx-border-color:black; -fx-padding:3px;");
            text->setLayoutX(4);
            text->setLayoutY(2);
            getChildren().addAll(text);
        }

    private:
        std::shared_ptr<control::Label> text;
    };

    /// A sample that demonstrates how to create a custom node by extending the Group class.
    class CustomNodeApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto vbox = std::make_shared<layout::VBox>();
            auto myNode = std::make_shared<MyNode>("MyNode");
            auto parent = std::make_shared<MyNode>("Parent");
            auto arrow = createUMLArrow();
            auto extend = std::make_shared<control::Label>("<<extends>>");
            extend->setStyle("-fx-padding: 0 0 0 -1em;");
            vbox->getChildren().addAll(parent, arrow, myNode);
            vbox->setAlignment(geometry::Pos::CENTER);
            auto hbox = std::make_shared<layout::HBox>();
            hbox->setAlignment(geometry::Pos::CENTER);
            hbox->setPadding(geometry::Insets(10));
            hbox->getChildren().addAll(vbox, extend);
            return hbox;
        }

        static std::shared_ptr<shape::Polygon> createUMLArrow()
        {
            auto polygon = std::make_shared<shape::Polygon>(std::vector<double>{7.5, 0, 15, 15, 7.51, 15, 7.51, 40, 7.49, 40, 7.49, 15, 0, 15});
            polygon->setFill(paint::Color::WHITE);
            polygon->setStroke(paint::Color::BLACK);
            return polygon;
        }
    };

    const ensemble::Registration registration("Scenegraph", "Custom Node", [] { return std::make_shared<CustomNodeApp>(); });
}
