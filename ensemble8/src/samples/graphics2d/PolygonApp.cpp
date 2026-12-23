// SPDX-License-Identifier: BSD-3-Clause
// PolygonApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/graphics2d/shapes/polygon/PolygonApp.java.
#include <memory>
#include <random>
#include <vector>

#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/layout/Region.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Polygon.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::shape;
using cnaui::scene::paint::Color;
namespace playground = ensemble::playground;

namespace
{
    /// A sample that demonstrates polygon construction.
    class PolygonApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Pane>();
            root->setPrefSize(180, 100);
            root->setMinSize(Region::USE_PREF_SIZE, Region::USE_PREF_SIZE);
            root->setMaxSize(Region::USE_PREF_SIZE, Region::USE_PREF_SIZE);

            polygon1->setFill(Color::RED);

            // Blue stroked polygon
            polygon2->setStroke(Color::DODGERBLUE);
            polygon2->setStrokeWidth(2);
            polygon2->setFill(nullptr);

            root->getChildren().addAll(polygon1, polygon2);
            return root;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                playground::paint("Polygon 1 Fill", polygon1->fillProperty()),
                playground::paint("Polygon 2 Stroke", polygon2->strokeProperty()),
            };
        }

    private:
        // Will be a simple red-filled triangle
        const std::shared_ptr<Polygon> polygon1 = std::make_shared<Polygon>(std::vector<double>{
                45 , 10 ,
                10 , 80 ,
                80 , 80 ,
            });

        // Will be a blue stroked polygon
        const std::shared_ptr<Polygon> polygon2 = std::make_shared<Polygon>(std::vector<double>{
                135, 15,
                160, 30,
                160, 60,
                135, 75,
                110, 60,
                110, 30
            });
    };

    const ensemble::Registration registration("Graphics 2d/Shapes", "Polygon", [] { return std::make_shared<PolygonApp>(); });
}
