// SPDX-License-Identifier: BSD-3-Clause
// XylophoneApp.java and Xform.java of Ensemble8 (Copyright (c) 2008, 2019, Oracle and/or its affiliates; BSD 3-Clause,
// see ../../../LICENSE), ported to CNAUI. The originals are in java/ensemble/samples/graphics3d/xylophone/.
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/animation/Interpolator.hpp>
#include <CNAUI/animation/KeyFrame.hpp>
#include <CNAUI/animation/KeyValue.hpp>
#include <CNAUI/animation/Timeline.hpp>
#include <CNAUI/scene/Group.hpp>
#include <CNAUI/scene/PerspectiveCamera.hpp>
#include <CNAUI/scene/SubScene.hpp>
#include <CNAUI/scene/input/MouseEvent.hpp>
#include <CNAUI/scene/media/AudioClip.hpp>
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
using cnaui::scene::input::MouseEvent;
using cnaui::scene::media::AudioClip;
using cnaui::scene::paint::Color;
using cnaui::scene::paint::PhongMaterial;
using cnaui::util::Duration;

namespace
{
    /// Xform.java: a group turned by three rotations and scaled.
    class Xform : public Group
    {
    public:
        const std::shared_ptr<Rotate> rx = std::make_shared<Rotate>(0, Rotate::X_AXIS);
        const std::shared_ptr<Rotate> ry = std::make_shared<Rotate>(0, Rotate::Y_AXIS);
        const std::shared_ptr<Rotate> rz = std::make_shared<Rotate>(0, Rotate::Z_AXIS);
        const std::shared_ptr<Scale> s = std::make_shared<Scale>();

        Xform() { getTransforms().addAll(rz, ry, rx, s); }

        void setScale(double scaleFactor)
        {
            s->setX(scaleFactor);
            s->setY(scaleFactor);
            s->setZ(scaleFactor);
        }
    };

    /// A sample that demonstrates a xylophone made of 3D cubes. It is animated and plays a note when a bar is pressed.
    class XylophoneApp final : public ensemble::SampleApp
    {
    public:
        // The original looks for the clips next to its jar file first; the port has only the embedded ones.
        static std::shared_ptr<AudioClip> getNoteClip(const std::string& name)
        {
            return std::make_shared<AudioClip>(ensemble::resource("/ensemble/samples/shared-resources/" + name));
        }

        ensemble::ParentPtr createContent() override
        {
            auto sceneRoot = std::make_shared<Xform>();
            sceneRoot->rx->setAngle(45.0);
            sceneRoot->ry->setAngle(30.0);
            sceneRoot->setScale(2 * 1.5);

            auto rectangleGroup = std::make_shared<Group>();

            const double xStart = -110.0;
            const double xOffset = 30.0;
            const double yPos = 25.0;
            const double barWidth = 22.0;
            const double barDepth = 7.0;

            // Base1
            auto base1Cube = std::make_shared<Box>(barWidth * 11.5, barDepth * 2.0, 10.0);
            base1Cube->setMaterial(std::make_shared<PhongMaterial>(Color(0.2, 0.12, 0.1, 1.0)));
            base1Cube->setTranslateX(xStart + 128);
            base1Cube->setTranslateZ(yPos + 20.0);
            base1Cube->setTranslateY(11.0);

            // Base2
            auto base2Cube = std::make_shared<Box>(barWidth * 11.5, barDepth * 2.0, 10.0);
            base2Cube->setMaterial(std::make_shared<PhongMaterial>(Color(0.2, 0.12, 0.1, 1.0)));
            base2Cube->setTranslateX(xStart + 128);
            base2Cube->setTranslateZ(yPos - 20.0);
            base2Cube->setTranslateY(11.0);

            std::vector<std::shared_ptr<Box>> barCubes(8);
            const Color colors[] = {
                Color::PURPLE, Color::BLUEVIOLET, Color::BLUE, Color::GREEN,
                Color::GREENYELLOW, Color::YELLOW, Color::ORANGE, Color::RED
            };
            for (std::size_t i = 0; i < barCubes.size(); i++)
            {
                const auto barNote = getNoteClip("Note" + std::to_string(i + 1) + ".wav");

                barCubes[i] = std::make_shared<Box>(barWidth, barDepth, 100.0 - (static_cast<double>(i) * 5.0));
                barCubes[i]->setTranslateX(xStart + (static_cast<double>(1 + i) * xOffset));
                barCubes[i]->setTranslateZ(yPos);
                barCubes[i]->setMaterial(std::make_shared<PhongMaterial>(colors[i]));
                barCubes[i]->setOnMousePressed([barNote](MouseEvent&) {
                    barNote->play();
                });
            }

            rectangleGroup->getChildren().addAll(base1Cube, base2Cube);
            for (const auto& bar : barCubes)
                rectangleGroup->getChildren().add(bar);
            sceneRoot->getChildren().add(rectangleGroup);

            animation = std::make_shared<Timeline>();
            animation->getKeyFrames().addAll(KeyFrame(Duration::ZERO,
                    KeyValue(sceneRoot->ry->angleProperty(), 390.0,
                    Interpolator::TANGENT(Duration::seconds(0.5), 390.0,
                    Duration::seconds(0.5), 390.0))),
                    KeyFrame(Duration::seconds(2),
                    KeyValue(sceneRoot->ry->angleProperty(), 30.0,
                    Interpolator::TANGENT(Duration::seconds(0.5), 30.0,
                    Duration::seconds(0.5), 30.0))));

            animation2 = std::make_shared<Timeline>();
            animation2->getKeyFrames().addAll(KeyFrame(Duration::ZERO,
                    KeyValue(sceneRoot->rx->angleProperty(), 60.0,
                    Interpolator::TANGENT(Duration::seconds(1.0), 60.0))),
                    KeyFrame(Duration::seconds(4),
                    KeyValue(sceneRoot->rx->angleProperty(), 80.0,
                    Interpolator::TANGENT(Duration::seconds(1.0), 80.0))),
                    KeyFrame(Duration::seconds(8),
                    KeyValue(sceneRoot->rx->angleProperty(), 60.0,
                    Interpolator::TANGENT(Duration::seconds(1.0), 60.0))));
            animation2->setCycleCount(Timeline::INDEFINITE);

            auto camera = std::make_shared<PerspectiveCamera>();

            auto subScene = std::make_shared<SubScene>(sceneRoot, 780 * 1.5, 380 * 1.5,
                                                       true, SceneAntialiasing::BALANCED);
            subScene->setCamera(camera);

            sceneRoot->translateXProperty().bind(subScene->widthProperty().divide(2.2));
            sceneRoot->translateYProperty().bind(subScene->heightProperty().divide(1.6));

            return std::make_shared<Group>(subScene);
        }

        void play() override
        {
            animation->play();
            animation2->play();
        }

        void stop() override
        {
            animation->pause();
            animation2->pause();
        }

    private:
        std::shared_ptr<Timeline> animation;
        std::shared_ptr<Timeline> animation2;
    };

    const ensemble::Registration registration("Graphics 3d", "Xylophone", [] { return std::make_shared<XylophoneApp>(); });
}
