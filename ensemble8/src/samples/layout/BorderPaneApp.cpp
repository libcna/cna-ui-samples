// SPDX-License-Identifier: BSD-3-Clause
// BorderPaneApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE), ported to
// CNAUI. The original is java/ensemble/samples/layout/borderpane/BorderPaneApp.java.
#include <memory>
#include <string>

#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/control/ToolBar.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/layout/AnchorPane.hpp>
#include <CNAUI/scene/layout/BorderPane.hpp>
#include <CNAUI/scene/layout/VBox.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::image;
using namespace cnaui::scene::layout;

namespace
{
    /// An example of  a BorderPane layout, with placement of children in the top, left, center, right, and bottom
    /// positions.
    class BorderPaneApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto borderPane = std::make_shared<BorderPane>();

            //Top content
            auto toolbar = std::make_shared<ToolBar>();
            toolbar->getItems().add(std::make_shared<Button>("Home"));
            toolbar->getItems().add(std::make_shared<Button>("Options"));
            toolbar->getItems().add(std::make_shared<Button>("Help"));
            borderPane->setTop(toolbar);

            //Left content
            auto label1 = std::make_shared<Label>("Left hand");
            auto leftButton = std::make_shared<Button>("left");
            auto leftVbox = std::make_shared<VBox>();
            leftVbox->getChildren().addAll(label1, leftButton);
            borderPane->setLeft(leftVbox);

            //Right content
            auto rightlabel1 = std::make_shared<Label>("Right hand");
            auto rightButton = std::make_shared<Button>("right");
            auto rightVbox = std::make_shared<VBox>();
            rightVbox->getChildren().addAll(rightlabel1, rightButton);
            borderPane->setRight(rightVbox);

            //Center content
            auto centerLabel = std::make_shared<Label>("Center area.");
            centerLabel->setWrapText(true);
            const std::string IMAGE = "/ensemble/samples/shared-resources/icon-48x48.png";
            auto ICON_48 = std::make_shared<Image>(ensemble::resource(IMAGE));
            auto imageView = std::make_shared<ImageView>(ICON_48);

            //Using AnchorPane only to position items in the center
            auto centerAP = std::make_shared<AnchorPane>();
            AnchorPane::setTopAnchor(centerLabel, 5.0);
            AnchorPane::setLeftAnchor(centerLabel, 20.0);
            AnchorPane::setTopAnchor(imageView, 40.0);
            AnchorPane::setLeftAnchor(imageView, 30.0);
            centerAP->getChildren().addAll(centerLabel, imageView);
            borderPane->setCenter(centerAP);

            //Bottom content
            auto bottomLabel = std::make_shared<Label>("At the bottom.");
            borderPane->setBottom(bottomLabel);

            return borderPane;
        }
    };

    const ensemble::Registration registration("Layout", "BorderPane", [] { return std::make_shared<BorderPaneApp>(); });
}
