// SPDX-License-Identifier: BSD-3-Clause
// SepiaToneApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/graphics2d/effects/sepiatone/SepiaToneApp.java.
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
    /// A sample that demonstrates varying degrees of a sepia tone effect.
    class SepiaToneApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            const std::string URL = "/ensemble/samples/shared-resources/boat.jpg";
            auto BOAT = std::make_shared<Image>(ensemble::resource(URL));
            auto sample = std::make_shared<ImageView>(BOAT);
            sepiaTone->setLevel(0.5);
            sample->setEffect(sepiaTone);
            return std::make_shared<Group>(sample);
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                playground::number("SepiaTone Level", sepiaTone->levelProperty(), 0, 1),
            };
        }

    private:
        const std::shared_ptr<SepiaTone> sepiaTone = std::make_shared<SepiaTone>();
    };

    const ensemble::Registration registration("Graphics 2d/Effects", "Sepia Tone", [] { return std::make_shared<SepiaToneApp>(); });
}
