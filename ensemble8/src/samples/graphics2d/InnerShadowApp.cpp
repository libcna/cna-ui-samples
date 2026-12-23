// SPDX-License-Identifier: BSD-3-Clause
// InnerShadowApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/graphics2d/effects/innershadow/InnerShadowApp.java.
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/effect/Effects.hpp>
#include <CNAUI/scene/layout/StackPane.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/text/Font.hpp>
#include <CNAUI/scene/text/Text.hpp>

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
    /// A sample that demonstrates how an inner shadow effect is affected by various settings.
    class InnerShadowApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<StackPane>();
            sample->setFont(Font::font("Arial Black", 80));
            sample->setFill(Color::web("#BBBBBB"));
            innerShadow->setRadius(5);
            innerShadow->setOffsetX(2);
            innerShadow->setOffsetY(2);
            sample->setEffect(innerShadow);
            root->setAlignment(Pos::CENTER);
            root->getChildren().add(sample);
            return root;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                playground::paint("Text Fill", sample->fillProperty()),
                playground::number("Inner Shadow Radius", innerShadow->radiusProperty(), 0, 20),
                playground::number("Inner Shadow Offset X", innerShadow->offsetXProperty(), -10, 10),
                playground::number("Inner Shadow Offset Y", innerShadow->offsetYProperty(), -10, 10),
                playground::color("Inner Shadow Color", innerShadow->colorProperty()),
            };
        }

    private:
        const std::shared_ptr<InnerShadow> innerShadow = std::make_shared<InnerShadow>();
        const std::shared_ptr<Text> sample = std::make_shared<Text>(0, 100, "Shadow");
    };

    const ensemble::Registration registration("Graphics 2d/Effects", "Inner Shadow", [] { return std::make_shared<InnerShadowApp>(); });
}
