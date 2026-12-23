// SPDX-License-Identifier: BSD-3-Clause
// HyperLinkApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/hyperlink/HyperLinkApp.java.
#include <algorithm>
#include <cctype>
#include <format>
#include <memory>
#include <string>

#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/control/Hyperlink.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/layout/HBox.hpp>
#include <CNAUI/scene/layout/VBox.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using cnaui::geometry::Pos;

namespace
{
    /// A sample that shows a simple hyperlink and a hyperlink with an image.
    class HyperLinkApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto hbox = std::make_shared<HBox>(18);
            hbox->setAlignment(Pos::CENTER);
            auto vbox = std::make_shared<VBox>();
            vbox->setSpacing(5);
            vbox->setAlignment(Pos::CENTER_LEFT);

            const std::string IMAGE_48 = "/ensemble/samples/shared-resources/icon-48x48.png";
            auto ICON_48 = std::make_shared<cnaui::scene::image::Image>(ensemble::resource(IMAGE_48));
            auto iv = std::make_shared<cnaui::scene::image::ImageView>(ICON_48);

            auto h1 = std::make_shared<Hyperlink>("Hyperlink");
            h1->setPrefWidth(80);
            h1->setMinWidth(Hyperlink::USE_PREF_SIZE);

            auto h2 = std::make_shared<Hyperlink>("Hyperlink with Image");
            h2->setPrefWidth(200);
            h2->setMinWidth(Hyperlink::USE_PREF_SIZE);
            h2->setGraphic(iv);

            vbox->getChildren().addAll(h1, h2);
            hbox->getChildren().add(vbox);
            return hbox;
        }
    };

    const ensemble::Registration registration("Controls", "HyperLink", [] { return std::make_shared<HyperLinkApp>(); });
}
