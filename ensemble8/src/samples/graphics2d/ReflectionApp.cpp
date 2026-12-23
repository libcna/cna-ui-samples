// SPDX-License-Identifier: BSD-3-Clause
// ReflectionApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/graphics2d/effects/reflection/ReflectionApp.java.
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/Group.hpp>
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
    /// A sample that demonstrates how a reflection effect is affected by various settings.
    class ReflectionApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            const std::string BOAT = "/ensemble/samples/shared-resources/boat.jpg";
            auto image = std::make_shared<Image>(ensemble::resource(BOAT));
            auto sample = std::make_shared<ImageView>(image);
            sample->setPreserveRatio(true);
            sample->setEffect(reflection);
            return std::make_shared<Group>(sample);
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                playground::number("Reflection Bottom Opacity", reflection->bottomOpacityProperty(), 0, 1),
                playground::number("Reflection Top Opacity", reflection->topOpacityProperty(), 0, 1),
                playground::number("Reflection Fraction", reflection->fractionProperty(), 0, 1),
                playground::number("Reflection Top Offset", reflection->topOffsetProperty(), -10, 10),
            };
        }

    private:
        const std::shared_ptr<Reflection> reflection = std::make_shared<Reflection>();
    };

    const ensemble::Registration registration("Graphics 2d/Effects", "Reflection", [] { return std::make_shared<ReflectionApp>(); });
}
