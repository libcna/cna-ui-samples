// SPDX-License-Identifier: BSD-3-Clause
// NodePropertiesApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/scenegraph/nodeproperties/NodePropertiesApp.java.
#include <memory>

#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
namespace playground = ensemble::playground;

namespace
{
    /// A sample that demonstrates some properties of nodes. Use the controls to change opacity or horizontal position.
    class NodePropertiesApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            // X position of node = X + LayoutX + TranslateX
            rectA = std::make_shared<shape::Rectangle>(50, 50, paint::Color::LIGHTSALMON);
            // set position of node temporary (can be changed after)
            rectA->setTranslateX(10);
            rectB = std::make_shared<shape::Rectangle>(50, 50, paint::Color::LIGHTGREEN);
            // set position of node when adding to some layout
            rectB->setLayoutX(20);
            rectB->setLayoutY(10);
            rectC = std::make_shared<shape::Rectangle>(50, 50, paint::Color::DODGERBLUE);
            // last possibility of setting X position of node
            rectC->setX(30);
            rectC->setY(20);
            // opacity of node can be set
            rectC->setOpacity(0.8);
            auto root = std::make_shared<layout::Pane>(rectA, rectB, rectC);
            root->setPrefSize(130, 100);
            root->setMinSize(130, 100);
            root->setMaxSize(130, 100);
            return root;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                playground::number("Rectangle A translate X", rectA->translateXProperty(), 0, 50),
                playground::number("Rectangle B translate X", rectB->translateXProperty(), 0, 50),
                playground::number("Rectangle C translate X", rectC->translateXProperty(), 0, 50),
                playground::number("Rectangle A Opacity", rectA->opacityProperty(), 0, 1),
                playground::number("Rectangle B Opacity", rectB->opacityProperty(), 0, 1),
                playground::number("Rectangle C Opacity", rectC->opacityProperty(), 0, 1),
            };
        }

    private:
        std::shared_ptr<shape::Rectangle> rectA;
        std::shared_ptr<shape::Rectangle> rectB;
        std::shared_ptr<shape::Rectangle> rectC;
    };

    const ensemble::Registration registration("Scenegraph", "Node Properties", [] { return std::make_shared<NodePropertiesApp>(); });
}
