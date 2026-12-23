// SPDX-License-Identifier: BSD-3-Clause
// AnchorPaneApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE), ported to
// CNAUI. The original is java/ensemble/samples/layout/anchorpane/AnchorPaneApp.java.
#include <memory>
#include <string>

#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/layout/AnchorPane.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::image;
using namespace cnaui::scene::layout;

namespace
{
    /// A simple example of an AnchorPane layout.
    class AnchorPaneApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto anchorPane = std::make_shared<AnchorPane>();

            auto label1 = std::make_shared<Label>("We are all in an AnchorPane.");
            const std::string IMAGE = "/ensemble/samples/shared-resources/icon-48x48.png";
            auto ICON_48 = std::make_shared<Image>(ensemble::resource(IMAGE));
            auto imageView = std::make_shared<ImageView>(ICON_48);
            auto button1 = std::make_shared<Button>("Submit");
            anchorPane->getChildren().addAll(label1, imageView, button1);

            AnchorPane::setTopAnchor(label1, 2.0);
            AnchorPane::setLeftAnchor(label1, 20.0);
            AnchorPane::setTopAnchor(button1, 40.0);
            AnchorPane::setLeftAnchor(button1, 20.0);
            AnchorPane::setTopAnchor(imageView, 75.0);
            AnchorPane::setLeftAnchor(imageView, 20.0);
            return anchorPane;
        }
    };

    const ensemble::Registration registration("Layout", "AnchorPane", [] { return std::make_shared<AnchorPaneApp>(); });
}
