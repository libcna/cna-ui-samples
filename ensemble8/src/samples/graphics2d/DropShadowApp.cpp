// SPDX-License-Identifier: BSD-3-Clause
// DropShadowApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/graphics2d/effects/dropshadow/DropShadowApp.java.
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
    /// A sample that demonstrates how a drop shadow effect is affected by various settings.
    class DropShadowApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<StackPane>();
            auto sample = std::make_shared<Text>(0, 40, "DropShadow Effect");
            sample->setFont(Font::font(Font::getDefault().getFamily(), FontWeight::BOLD, 36));
            sample->setEffect(dropShadow);
            root->setAlignment(Pos::CENTER);
            root->getChildren().add(sample);
            return root;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                playground::number("Drop Shadow Radius", dropShadow->radiusProperty(), 0, 20),
                playground::number("Drop Shadow Offset X", dropShadow->offsetXProperty(), -10, 10),
                playground::number("Drop Shadow Offset Y", dropShadow->offsetYProperty(), -10, 10),
                playground::number("Drop Shadow Spread", dropShadow->spreadProperty(), 0, 1),
                playground::color("Drop Shadow Color", dropShadow->colorProperty()),
            };
        }

    private:
        const std::shared_ptr<DropShadow> dropShadow = std::make_shared<DropShadow>();
    };

    const ensemble::Registration registration("Graphics 2d/Effects", "Drop Shadow", [] { return std::make_shared<DropShadowApp>(); });
}
