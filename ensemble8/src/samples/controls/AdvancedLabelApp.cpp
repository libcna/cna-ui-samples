// SPDX-License-Identifier: BSD-3-Clause
// AdvancedLabelApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/text/advancedlabel/AdvancedLabelApp.java.
#include <memory>
#include <string>

#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/control/ContentDisplay.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/layout/VBox.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using cnaui::geometry::Pos;

namespace
{
    /// Several Label controls, displayed in various alignments with respect to an image.
    class AdvancedLabelApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            using cnaui::scene::image::ImageView;
            const std::string URL = "/ensemble/samples/shared-resources/icon-48x48.png";
            auto ICON_48 = std::make_shared<cnaui::scene::image::Image>(ensemble::resource(URL));

            auto imageView = std::make_shared<ImageView>(ICON_48);
            auto above = std::make_shared<Label>("Image above", imageView);
            above->setContentDisplay(ContentDisplay::TOP);

            imageView = std::make_shared<ImageView>(ICON_48);
            auto right = std::make_shared<Label>("Image on the right", imageView);
            right->setContentDisplay(ContentDisplay::RIGHT);

            imageView = std::make_shared<ImageView>(ICON_48);
            auto below = std::make_shared<Label>("Image below", imageView);
            below->setContentDisplay(ContentDisplay::BOTTOM);

            imageView = std::make_shared<ImageView>(ICON_48);
            auto left = std::make_shared<Label>("Image on the left", imageView);
            left->setContentDisplay(ContentDisplay::LEFT);

            imageView = std::make_shared<ImageView>(ICON_48);
            auto centered = std::make_shared<Label>("Image centered", imageView);
            centered->setContentDisplay(ContentDisplay::CENTER);

            auto box = std::make_shared<VBox>(2);
            box->setAlignment(Pos::CENTER);
            box->getChildren().addAll(above, right, below, left, centered);
            return box;
        }
    };

    const ensemble::Registration registration("Controls/Text", "Advanced Label", [] { return std::make_shared<AdvancedLabelApp>(); });
}
