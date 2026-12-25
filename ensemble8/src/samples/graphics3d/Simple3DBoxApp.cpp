// SPDX-License-Identifier: BSD-3-Clause
// Simple3DBoxApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/graphics3d/simple3dbox/Simple3DBoxApp.java.
#include <memory>

#include <CNAUI/scene/Group.hpp>
#include <CNAUI/scene/PerspectiveCamera.hpp>
#include <CNAUI/scene/SubScene.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/paint/PhongMaterial.hpp>
#include <CNAUI/scene/shape/Box.hpp>
#include <CNAUI/scene/transform/Transform.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::shape;
using namespace cnaui::scene::transform;
using cnaui::scene::paint::Color;
using cnaui::scene::paint::PhongMaterial;
namespace playground = ensemble::playground;

namespace
{
    /// A sample that shows a 3D box and uses a perspective camera for rendering the scene.
    class Simple3DBoxApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            // Box
            testBox = std::make_shared<Box>(5, 5, 5);

            material = std::make_shared<PhongMaterial>(Color::RED);
            testBox->setMaterial(material);

            // Create and position camera
            auto camera = std::make_shared<PerspectiveCamera>(true);
            camera->getTransforms().addAll(
                    std::make_shared<Rotate>(-20, Rotate::Y_AXIS),
                    std::make_shared<Rotate>(-20, Rotate::X_AXIS),
                    std::make_shared<Translate>(0, 0, -15));

            // Build the Scene Graph
            auto root = std::make_shared<Group>();
            root->getChildren().add(camera);
            root->getChildren().add(testBox);

            // Use a SubScene
            auto subScene = std::make_shared<SubScene>(root, 300, 300,
                                                       true, SceneAntialiasing::BALANCED);
            subScene->setFill(Color::TRANSPARENT);
            subScene->setCamera(camera);

            return std::make_shared<Group>(subScene);
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                // testBox.drawMode and testBox.cullFace have no editor here (enumerations)
                playground::color("material.diffuseColor", material->diffuseColorProperty()),
            };
        }

    private:
        std::shared_ptr<Box> testBox;
        std::shared_ptr<PhongMaterial> material;
    };

    const ensemble::Registration registration("Graphics 3d", "3D Box", [] { return std::make_shared<Simple3DBoxApp>(); });
}
