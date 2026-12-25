// SPDX-License-Identifier: BSD-3-Clause
// SphereSystemApp.java, Xform.java and Xsphere.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its
// affiliates; BSD 3-Clause, see ../../../LICENSE), ported to CNAUI. The originals are in
// java/ensemble/samples/graphics3d/cubesystem/; its Cube.java is not used by the sample.
#include <memory>

#include <CNAUI/animation/KeyFrame.hpp>
#include <CNAUI/animation/KeyValue.hpp>
#include <CNAUI/animation/Timeline.hpp>
#include <CNAUI/scene/Group.hpp>
#include <CNAUI/scene/PerspectiveCamera.hpp>
#include <CNAUI/scene/SubScene.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/paint/PhongMaterial.hpp>
#include <CNAUI/scene/shape/Sphere.hpp>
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
    /// Xform.java: a group turned by three rotations.
    class Xform : public Group
    {
    public:
        const std::shared_ptr<Rotate> rx = std::make_shared<Rotate>(0, Rotate::X_AXIS);
        const std::shared_ptr<Rotate> ry = std::make_shared<Rotate>(0, Rotate::Y_AXIS);
        const std::shared_ptr<Rotate> rz = std::make_shared<Rotate>(0, Rotate::Z_AXIS);

        Xform() { getTransforms().addAll(rz, ry, rx); }
    };

    /// Xsphere.java: a sphere turned by three rotations.
    class Xsphere : public Sphere
    {
    public:
        const std::shared_ptr<Rotate> rx = std::make_shared<Rotate>(0, Rotate::X_AXIS);
        const std::shared_ptr<Rotate> ry = std::make_shared<Rotate>(0, Rotate::Y_AXIS);
        const std::shared_ptr<Rotate> rz = std::make_shared<Rotate>(0, Rotate::Z_AXIS);

        Xsphere(double size, const Color& color) : Sphere(size)
        {
            setMaterial(std::make_shared<PhongMaterial>(color));
            getTransforms().addAll(rz, ry, rx);
        }
    };

    /// A sample that demonstrates an animated rotation of 3D spheres. When the application runs in standalone mode, the
    /// scene must be constructed with the depthBuffer argument set to true, and the root node must have depthTest set to
    /// true.
    class SphereSystemApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto sceneRoot = std::make_shared<Xform>();

            auto cube1X = std::make_shared<Xform>();
            auto cube1 = std::make_shared<Xsphere>(40, Color(1.0, 0.9, 0.0, 1.0));

            std::shared_ptr<Xform> cubeX[9];
            for (auto& x : cubeX)
                x = std::make_shared<Xform>();

            const std::shared_ptr<Xsphere> cubes[9] = {
                std::make_shared<Xsphere>(4, Color::RED),
                std::make_shared<Xsphere>(5, Color::ORANGE),
                std::make_shared<Xsphere>(6, Color::CORNFLOWERBLUE),
                std::make_shared<Xsphere>(7, Color::DARKGREEN),
                std::make_shared<Xsphere>(8, Color::BLUE),
                std::make_shared<Xsphere>(9, Color::PURPLE),
                std::make_shared<Xsphere>(10, Color::BLUEVIOLET),
                std::make_shared<Xsphere>(11, Color::DARKGOLDENROD),
                std::make_shared<Xsphere>(12, Color::KHAKI),
            };

            sceneRoot->getChildren().add(cube1X);

            cube1X->getChildren().add(cube1);
            for (const auto& x : cubeX)
                cube1X->getChildren().add(x);

            for (int i = 0; i < 9; ++i)
                cubeX[i]->getChildren().add(cubes[i]);

            // cube1_1 ... cube1_9 at 40, 60, ... 200
            for (int i = 0; i < 9; ++i)
                cubes[i]->setTranslateX(40.0 + 20.0 * i);

            cubeX[0]->rx->setAngle(30.0);
            cubeX[1]->rz->setAngle(10.0);
            cubeX[2]->rz->setAngle(50.0);
            cubeX[3]->rz->setAngle(170.0);
            cubeX[4]->rz->setAngle(60.0);
            cubeX[5]->rz->setAngle(30.0);
            cubeX[6]->rz->setAngle(120.0);
            cubeX[7]->rz->setAngle(40.0);
            cubeX[8]->rz->setAngle(-60.0);

            const double endTime = 4000.0;

            // Animate
            const double turns[9] = {-2880.0, -1440.0, -1080.0, -720.0, 1440.0, 1080.0, -360.0, -720.0, -1080.0};
            std::vector<KeyValue> start{KeyValue(cube1X->ry->angleProperty(), 0.0), KeyValue(cube1X->rx->angleProperty(), 0.0)};
            std::vector<KeyValue> end{KeyValue(cube1X->ry->angleProperty(), 360.0), KeyValue(cube1X->rx->angleProperty(), 360.0)};
            for (int i = 0; i < 9; ++i)
            {
                start.emplace_back(cubeX[i]->ry->angleProperty(), 0.0);
                end.emplace_back(cubeX[i]->ry->angleProperty(), turns[i]);
            }
            for (int i = 0; i < 9; ++i)
            {
                start.emplace_back(cubes[i]->rx->angleProperty(), 0.0);
                end.emplace_back(cubes[i]->rx->angleProperty(), i % 2 == 0 ? 7200.0 : -7200.0);
            }
            animation = std::make_shared<Timeline>();
            animation->getKeyFrames().addAll(KeyFrame(Duration::ZERO, std::string(), KeyFrame::Handler(), std::move(start)),
                                             KeyFrame(Duration(endTime), std::string(), KeyFrame::Handler(), std::move(end)));
            animation->setCycleCount(Timeline::INDEFINITE);

            auto camera = std::make_shared<PerspectiveCamera>(true);
            camera->setFarClip(1500);
            camera->getTransforms().add(std::make_shared<Translate>(0, 0, -900));

            auto subScene = std::make_shared<SubScene>(sceneRoot, 640, 480,
                                                       true, SceneAntialiasing::BALANCED);
            subScene->setCamera(camera);

            return std::make_shared<Group>(subScene);
        }

        void play() override { animation->play(); }
        void stop() override { animation->pause(); }

    private:
        std::shared_ptr<Timeline> animation;
    };

    const ensemble::Registration registration("Graphics 3d", "3D Sphere System", [] { return std::make_shared<SphereSystemApp>(); });
}
