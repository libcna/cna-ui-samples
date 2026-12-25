// SPDX-License-Identifier: BSD-3-Clause
// CubeApp.java and Cube.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The originals are in java/ensemble/samples/graphics3d/cube/.
#include <memory>

#include <CNAUI/animation/KeyFrame.hpp>
#include <CNAUI/animation/KeyValue.hpp>
#include <CNAUI/animation/Timeline.hpp>
#include <CNAUI/scene/Group.hpp>
#include <CNAUI/scene/PerspectiveCamera.hpp>
#include <CNAUI/scene/SubScene.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/paint/PhongMaterial.hpp>
#include <CNAUI/scene/shape/Box.hpp>
#include <CNAUI/scene/transform/Transform.hpp>
#include <CNAUI/util/Duration.hpp>

#include "../../Sample.hpp"

using namespace cnaui::animation;
using namespace cnaui::scene;
using namespace cnaui::scene::shape;
using namespace cnaui::scene::transform;
using cnaui::scene::paint::Color;
using cnaui::scene::paint::PhongMaterial;
using cnaui::util::Duration;

namespace
{
    /// Cube.java: a box turned by three rotations.
    class Cube : public Box
    {
    public:
        const std::shared_ptr<Rotate> rx = std::make_shared<Rotate>(0, Rotate::X_AXIS);
        const std::shared_ptr<Rotate> ry = std::make_shared<Rotate>(0, Rotate::Y_AXIS);
        const std::shared_ptr<Rotate> rz = std::make_shared<Rotate>(0, Rotate::Z_AXIS);

        Cube(double size, const Color& color) : Box(size, size, size)
        {
            setMaterial(std::make_shared<PhongMaterial>(color));
            getTransforms().addAll(rz, ry, rx);
        }
    };

    /// A sample that demonstrates an animated rotation of 3D cubes. When the application runs in standalone mode, the
    /// scene must be constructed with the depthBuffer argument set to true, and the root node must have depthTest set to
    /// true.
    class CubeApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto c = std::make_shared<Cube>(1, Color::RED);
            c->rx->setAngle(45);
            c->ry->setAngle(45);
            auto c2 = std::make_shared<Cube>(1, Color::GREEN);
            c2->setTranslateX(2);
            c2->rx->setAngle(45);
            c2->ry->setAngle(45);

            auto c3 = std::make_shared<Cube>(1, Color::ORANGE);
            c3->setTranslateX(-2);
            c3->rx->setAngle(45);
            c3->ry->setAngle(45);

            animation = std::make_shared<Timeline>();
            animation->getKeyFrames().addAll(
                    KeyFrame(Duration::ZERO,
                    KeyValue(c->ry->angleProperty(), 0.0),
                    KeyValue(c2->rx->angleProperty(), 0.0),
                    KeyValue(c3->rz->angleProperty(), 0.0)),
                    KeyFrame(Duration::seconds(1),
                    KeyValue(c->ry->angleProperty(), 360.0),
                    KeyValue(c2->rx->angleProperty(), 360.0),
                    KeyValue(c3->rz->angleProperty(), 360.0)));
            animation->setCycleCount(Timeline::INDEFINITE);

            auto camera = std::make_shared<PerspectiveCamera>(true);
            camera->getTransforms().add(std::make_shared<Translate>(0, 0, -10));

            auto root = std::make_shared<Group>();
            root->getChildren().addAll(c, c2, c3);

            auto subScene = std::make_shared<SubScene>(root, 640, 480,
                                                       true, SceneAntialiasing::BALANCED);
            subScene->setCamera(camera);

            return std::make_shared<Group>(subScene);
        }

        void play() override { animation->play(); }
        void stop() override { animation->pause(); }

    private:
        std::shared_ptr<Timeline> animation;
    };

    const ensemble::Registration registration("Graphics 3d", "3D Cubes", [] { return std::make_shared<CubeApp>(); });
}
