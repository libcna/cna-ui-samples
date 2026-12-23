// SPDX-License-Identifier: BSD-3-Clause
// EllipseApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/graphics2d/shapes/ellipse/EllipseApp.java.
#include <memory>
#include <random>
#include <vector>

#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/layout/Region.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Ellipse.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::shape;
using cnaui::scene::paint::Color;
namespace playground = ensemble::playground;

namespace
{
    /// A sample that demonstrates how various settings affect two elliptical shapes.
    class EllipseApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Pane>();
            root->setPrefSize(200, 100);
            root->setMinSize(Region::USE_PREF_SIZE, Region::USE_PREF_SIZE);
            root->setMaxSize(Region::USE_PREF_SIZE, Region::USE_PREF_SIZE);

            // Red ellipse
            ellipse1->setFill(Color::RED);

            // Blue stroked ellipse
            ellipse2->setStroke(Color::DODGERBLUE);
            ellipse2->setFill(nullptr);

            root->getChildren().addAll(ellipse1, ellipse2);
            return root;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                playground::paint("Ellipse 1 Fill", ellipse1->fillProperty()),
                playground::number("Ellipse 1 Width", ellipse1->radiusXProperty(), 10, 40),
                playground::number("Ellipse 1 Height", ellipse1->radiusYProperty(), 10, 45),
                playground::paint("Ellipse 2 Stroke", ellipse2->strokeProperty()),
                playground::number("Ellipse 2 Stroke Width", ellipse2->strokeWidthProperty(), 1, 5),
                playground::number("Ellipse 2 Width", ellipse2->radiusXProperty(), 10, 40),
                playground::number("Ellipse 2 Height", ellipse2->radiusYProperty(), 10, 45),
            };
        }

    private:
        const std::shared_ptr<Ellipse> ellipse1 = std::make_shared<Ellipse>(45, 45, 30, 45);
        const std::shared_ptr<Ellipse> ellipse2 = std::make_shared<Ellipse>(135, 45, 30, 45);
    };

    const ensemble::Registration registration("Graphics 2d/Shapes", "Ellipse", [] { return std::make_shared<EllipseApp>(); });
}
