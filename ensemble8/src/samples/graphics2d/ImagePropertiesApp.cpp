// SPDX-License-Identifier: BSD-3-Clause
// ImagePropertiesApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/graphics2d/images/imageproperties/ImagePropertiesApp.java.
#include <memory>
#include <string>

#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/geometry/Rectangle2D.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/layout/HBox.hpp>
#include <CNAUI/scene/layout/VBox.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene::image;
using namespace cnaui::scene::layout;
using cnaui::geometry::Pos;
using cnaui::geometry::Rectangle2D;

namespace
{
    /// A sample that demonstrates how to resize images and use the Viewport property.
    class ImagePropertiesApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            // we can set image properties directly during creation
            const std::string url = ensemble::resource("/ensemble/samples/shared-resources/sanfran.jpg");
            auto sample1 = std::make_shared<ImageView>(std::make_shared<Image>(url, 30, 70, false, true));
            sample1->setAccessibleText("Sample 1");

            auto sample2 = std::make_shared<ImageView>(std::make_shared<Image>(url));
            // image can be resized to preferred width
            sample2->setFitWidth(200);
            sample2->setPreserveRatio(true);
            sample2->setAccessibleText("Sample 2");

            auto sample3 = std::make_shared<ImageView>(std::make_shared<Image>(url));
            // image can be resized to preferred height
            sample3->setFitHeight(20);
            sample3->setPreserveRatio(true);
            sample3->setAccessibleText("Sample 3");

            auto sample4 = std::make_shared<ImageView>(std::make_shared<Image>(url));
            // one can resize image without preserving ratio between height and width
            sample4->setFitWidth(40);
            sample4->setFitHeight(80);
            sample4->setPreserveRatio(false);
            sample4->setSmooth(true); //the usage of the better filter
            sample4->setAccessibleText("Sample 4");

            auto sample5 = std::make_shared<ImageView>(std::make_shared<Image>(url));
            sample5->setFitHeight(60);
            sample5->setPreserveRatio(true);
            // viewport is used for displaying the part of image
            const Rectangle2D rectangle2D(50, 200, 120, 60);
            sample5->setViewport(rectangle2D);
            sample5->setAccessibleText("Sample 5");

            // add the imageviews to layout
            auto hBox = std::make_shared<HBox>();
            hBox->setSpacing(10);
            hBox->getChildren().addAll(sample1, sample3, sample4, sample5);

            // show the layout
            auto vb = std::make_shared<VBox>(10);
            vb->setAlignment(Pos::CENTER);
            vb->getChildren().addAll(hBox, sample2);
            vb->setMinSize(VBox::USE_PREF_SIZE, VBox::USE_PREF_SIZE);
            vb->setMaxSize(VBox::USE_PREF_SIZE, VBox::USE_PREF_SIZE);
            return vb;
        }
    };

    const ensemble::Registration registration("Graphics 2d/Images", "Image Properties", [] { return std::make_shared<ImagePropertiesApp>(); });
}
