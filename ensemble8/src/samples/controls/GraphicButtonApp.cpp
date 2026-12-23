// SPDX-License-Identifier: BSD-3-Clause
// GraphicButtonApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/button/graphicbutton/GraphicButtonApp.java.
#include <memory>
#include <string>

#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;

namespace
{
    /// A button with an embedded image.
    class GraphicButtonApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            const std::string URL = "/ensemble/samples/shared-resources/icon-48x48.png";
            auto ICON_48 = std::make_shared<cnaui::scene::image::Image>(ensemble::resource(URL));
            auto imageView = std::make_shared<cnaui::scene::image::ImageView>(ICON_48);
            auto button = std::make_shared<Button>("Press", imageView);
            return button;
        }
    };

    const ensemble::Registration registration("Controls/Button", "Graphic Button", [] { return std::make_shared<GraphicButtonApp>(); });
}
