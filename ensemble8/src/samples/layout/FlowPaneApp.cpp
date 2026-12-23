// SPDX-License-Identifier: BSD-3-Clause
// FlowPaneApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE), ported to
// CNAUI. The original is java/ensemble/samples/layout/flowpane/FlowPaneApp.java.
#include <memory>
#include <string>

#include <CNAUI/geometry/Orientation.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/layout/FlowPane.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::image;
using namespace cnaui::scene::layout;
using cnaui::geometry::Orientation;

namespace
{
    /// A simple example of a FlowPane layout.
    class FlowPaneApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            const int ITEMS = 3;
            const std::string IMAGE_48 = "/ensemble/samples/shared-resources/icon-48x48.png";
            const std::string IMAGE_68 = "/ensemble/samples/shared-resources/icon-68x68.png";
            const std::string IMAGE_88 = "/ensemble/samples/shared-resources/icon-88x88.png";
            auto ICON_48 = std::make_shared<Image>(ensemble::resource(IMAGE_48));
            auto ICON_68 = std::make_shared<Image>(ensemble::resource(IMAGE_68));
            auto ICON_88 = std::make_shared<Image>(ensemble::resource(IMAGE_88));

            auto flowPane = std::make_shared<FlowPane>(Orientation::HORIZONTAL, 4, 2);
            flowPane->setPrefWrapLength(240); //preferred wraplength
            std::shared_ptr<ImageView> imageViews48[ITEMS];
            std::shared_ptr<ImageView> imageViews68[ITEMS];
            std::shared_ptr<ImageView> imageViews88[ITEMS];

            for (int i = 0; i < ITEMS; i++)
            {
                imageViews48[i] = std::make_shared<ImageView>(ICON_48);
                imageViews68[i] = std::make_shared<ImageView>(ICON_68);
                imageViews88[i] = std::make_shared<ImageView>(ICON_88);
                flowPane->getChildren().addAll(imageViews48[i],
                                               imageViews68[i],
                                               imageViews88[i]);
            }
            return flowPane;
        }
    };

    const ensemble::Registration registration("Layout", "FlowPane", [] { return std::make_shared<FlowPaneApp>(); });
}
