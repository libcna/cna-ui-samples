// SPDX-License-Identifier: BSD-3-Clause
// ImageCreationApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/graphics2d/images/imagecreation/ImageCreationApp.java.
#include <memory>

#include <CNAUI/scene/Group.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/layout/VBox.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::image;
using namespace cnaui::scene::layout;

namespace
{
    /// A sample that demonstrates the use of two different constructors in the Image class.
    class ImageCreationApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            // load and display a image resource from classpath
            auto ICON_48 = std::make_shared<Image>(ensemble::resource("/ensemble/samples/shared-resources/icon-48x48.png"));
            auto sample1 = std::make_shared<ImageView>(ICON_48);
            // load and display a image resource from url
            auto JV0H = std::make_shared<Image>("https://java.com/images/jv0h.jpg", 400, 100, true, true);
            auto sample2 = std::make_shared<ImageView>(JV0H);
            // show both images
            return std::make_shared<Group>(std::make_shared<VBox>(10, sample1, sample2));
        }
    };

    const ensemble::Registration registration("Graphics 2d/Images", "Image Creation", [] { return std::make_shared<ImageCreationApp>(); });
}
