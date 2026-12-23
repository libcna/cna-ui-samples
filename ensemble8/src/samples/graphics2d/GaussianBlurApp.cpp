// SPDX-License-Identifier: BSD-3-Clause
// GaussianBlurApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/graphics2d/effects/gaussianblur/GaussianBlurApp.java.
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/effect/Effects.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/layout/StackPane.hpp>
#include <CNAUI/scene/paint/Color.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::effect;
using namespace cnaui::scene::image;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::paint;
using namespace cnaui::scene::shape;
using namespace cnaui::scene::text;
using cnaui::geometry::Pos;
namespace playground = ensemble::playground;

namespace
{
    /// A sample that demonstrates a Gaussian blur effect on an image, with varying degrees of blurriness.
    class GaussianBlurApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<StackPane>();
            auto sample = std::make_shared<ImageView>(ICON_48);
            gaussianBlur->setRadius(8);
            sample->setEffect(gaussianBlur);
            root->setAlignment(Pos::CENTER);
            root->getChildren().add(sample);
            return root;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                playground::number("Gaussian Blur Level", gaussianBlur->radiusProperty(), 0, 15),
            };
        }

    private:
        const std::shared_ptr<Image> ICON_48 = std::make_shared<Image>(ensemble::resource("/ensemble/samples/shared-resources/icon-48x48.png"));
        const std::shared_ptr<GaussianBlur> gaussianBlur = std::make_shared<GaussianBlur>();
    };

    const ensemble::Registration registration("Graphics 2d/Effects", "Gaussian Blur", [] { return std::make_shared<GaussianBlurApp>(); });
}
