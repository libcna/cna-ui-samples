// SPDX-License-Identifier: BSD-3-Clause
// PathApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/graphics2d/shapes/path/PathApp.java.
#include <memory>
#include <random>
#include <vector>

#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/layout/Region.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Path.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::shape;
using cnaui::scene::paint::Color;
namespace playground = ensemble::playground;

namespace
{
    /// A sample that demonstrates two path shapes.
    class PathApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Pane>();
            root->setPrefSize(245, 100);
            root->setMinSize(Region::USE_PREF_SIZE, Region::USE_PREF_SIZE);
            root->setMaxSize(Region::USE_PREF_SIZE, Region::USE_PREF_SIZE);

            // Create path shape - square
            path1->getElements().addAll(
                    std::make_shared<MoveTo>(25, 25),
                    std::make_shared<HLineTo>(65),
                    std::make_shared<VLineTo>(65),
                    std::make_shared<LineTo>(25, 65),
                    std::make_shared<ClosePath>());
            path1->setFill(nullptr);
            path1->setStroke(Color::RED);
            path1->setStrokeWidth(2);

            // Create path shape - curves
            path2->getElements().addAll(
                    std::make_shared<MoveTo>(100, 45),
                    std::make_shared<CubicCurveTo>(120, 20, 130, 80, 140, 45),
                    std::make_shared<QuadCurveTo>(150, 0, 160, 45),
                    std::make_shared<ArcTo>(20, 40, 0, 180, 45, true, true));
            path2->setFill(nullptr);
            path2->setStroke(Color::DODGERBLUE);
            path2->setStrokeWidth(2);
            path2->setTranslateY(36);

            root->getChildren().addAll(path1, path2);
            return root;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                playground::paint("Path 1 Stroke", path1->strokeProperty()),
                playground::paint("Path 2 Stroke", path2->strokeProperty()),
            };
        }

    private:
        const std::shared_ptr<Path> path1 = std::make_shared<Path>();
        const std::shared_ptr<Path> path2 = std::make_shared<Path>();
    };

    const ensemble::Registration registration("Graphics 2d/Shapes", "Path", [] { return std::make_shared<PathApp>(); });
}
