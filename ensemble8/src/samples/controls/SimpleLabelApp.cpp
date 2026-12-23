// SPDX-License-Identifier: BSD-3-Clause
// SimpleLabelApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/text/simplelabel/SimpleLabelApp.java.
#include <memory>
#include <string>

#include <CNAUI/scene/control/ContentDisplay.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;

namespace
{
    /// A simple implementation of the Label control, with an image to the left of the label.
    class SimpleLabelApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            const std::string URL = "/ensemble/samples/shared-resources/icon-48x48.png";
            auto ICON_48 = std::make_shared<cnaui::scene::image::Image>(ensemble::resource(URL));
            auto imageView = std::make_shared<cnaui::scene::image::ImageView>(ICON_48);
            auto label = std::make_shared<Label>("Label with a graphic on the left.", imageView);
            label->setContentDisplay(ContentDisplay::LEFT);
            return label;
        }
    };

    const ensemble::Registration registration("Controls/Text", "Simple Label", [] { return std::make_shared<SimpleLabelApp>(); });
}
