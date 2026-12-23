// SPDX-License-Identifier: BSD-3-Clause
// PolylineApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/graphics2d/shapes/polyline/PolylineApp.java.
#include <memory>
#include <random>
#include <vector>

#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/layout/Region.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Polyline.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::shape;
using cnaui::scene::paint::Color;
namespace playground = ensemble::playground;

namespace
{
    /// A sample that demonstrates polyline construction with stroke and fill.
    class PolylineApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Pane>();
            root->setPrefSize(184, 100);
            root->setMinSize(Region::USE_PREF_SIZE, Region::USE_PREF_SIZE);
            root->setMaxSize(Region::USE_PREF_SIZE, Region::USE_PREF_SIZE);

            polyline1->setFill(Color::TRANSPARENT);
            polyline1->setStroke(Color::RED);

            polyline2->setStroke(Color::DODGERBLUE);
            polyline2->setStrokeWidth(2);
            polyline2->setFill(nullptr);

            root->getChildren().addAll(polyline1, polyline2);
            return root;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                playground::paint("Polyline 1 Fill", polyline1->fillProperty()),
                playground::paint("Polyline 1 Stroke", polyline1->strokeProperty()),
                playground::paint("Polyline 2 Stroke", polyline2->strokeProperty()),
            };
        }

    private:
        // Unclosed triangle
        const std::shared_ptr<Polyline> polyline1 = std::make_shared<Polyline>(std::vector<double>{
                    45, 10,
                    10, 80,
                    80, 80,});

        // Closed triangle
        const std::shared_ptr<Polyline> polyline2 = std::make_shared<Polyline>(std::vector<double>{
                    135, 10,
                    100, 80,
                    170, 80,
                    135, 10,});
    };

    const ensemble::Registration registration("Graphics 2d/Shapes", "Polyline", [] { return std::make_shared<PolylineApp>(); });
}
