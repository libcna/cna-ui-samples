// SPDX-License-Identifier: BSD-3-Clause
// Simple3DSphereApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/graphics3d/sphere/Simple3DSphereApp.java.
#include <filesystem>
#include <memory>

#include <CNAUI/animation/Animation.hpp>
#include <CNAUI/animation/Interpolator.hpp>
#include <CNAUI/animation/RotateTransition.hpp>
#include <CNAUI/beans/binding/Bindings.hpp>
#include <CNAUI/beans/property/Properties.hpp>
#include <CNAUI/scene/Group.hpp>
#include <CNAUI/scene/LightBase.hpp>
#include <CNAUI/scene/PerspectiveCamera.hpp>
#include <CNAUI/scene/SubScene.hpp>
#include <CNAUI/scene/image/Image.hpp>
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
using cnaui::beans::binding::Bindings;
using cnaui::beans::property::SimpleBooleanProperty;
using cnaui::beans::property::SimpleDoubleProperty;
using cnaui::scene::image::Image;
using cnaui::scene::paint::Color;
using cnaui::scene::paint::PhongMaterial;
using cnaui::util::Duration;
namespace playground = ensemble::playground;

namespace
{
    /// A sample that demonstrates a sphere with a diffuse map, specular map, bump map and self-illumination map, lit by a
    /// point light, the sun, that can be moved and switched off.
    class Simple3DSphereApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            const std::string base = "/ensemble/samples/graphics3d/sphere/earth-";
            // The checkout of Ensemble8 has the day (d) and night lights (l) of the earth, not its normals (n) and
            // specular map (s), which the original loads too: those maps stay empty.
            const auto load = [&](const char* name) {
                const std::string path = ensemble::resource(base + name);
                return std::filesystem::exists(path) ? std::make_shared<Image>(path) : std::shared_ptr<Image>();
            };
            dImage = load("d.jpg");
            nImage = load("n.jpg");
            sImage = load("s.jpg");
            siImage = load("l.jpg");

            material = std::make_shared<PhongMaterial>();
            material->setDiffuseColor(Color::WHITE);
            material->diffuseMapProperty().bind(
                    Bindings::when(diffuseMap).then(dImage).otherwise(std::shared_ptr<Image>()));
            material->setSpecularColor(Color::TRANSPARENT);
            material->specularMapProperty().bind(
                    Bindings::when(specularMap).then(sImage).otherwise(std::shared_ptr<Image>()));
            material->bumpMapProperty().bind(
                    Bindings::when(bumpMap).then(nImage).otherwise(std::shared_ptr<Image>()));
            material->selfIlluminationMapProperty().bind(
                    Bindings::when(selfIlluminationMap).then(siImage).otherwise(std::shared_ptr<Image>()));

            earth = std::make_shared<Sphere>(5);
            earth->setMaterial(material);
            earth->setRotationAxis(Rotate::Y_AXIS);

            // Create and position camera
            auto camera = std::make_shared<PerspectiveCamera>(true);
            camera->getTransforms().addAll(
                    std::make_shared<Rotate>(-20, Rotate::Y_AXIS),
                    std::make_shared<Rotate>(-20, Rotate::X_AXIS),
                    std::make_shared<Translate>(0, 0, -20));

            sun = std::make_shared<PointLight>(Color::rgb(255, 243, 234));
            sun->translateXProperty().bind(sunDistance.multiply(-0.82));
            sun->translateYProperty().bind(sunDistance.multiply(-0.41));
            sun->translateZProperty().bind(sunDistance.multiply(-0.41));
            sun->lightOnProperty().bind(sunLight);

            auto ambient = std::make_shared<AmbientLight>(Color::rgb(1, 1, 1));

            // Build the Scene Graph
            auto root = std::make_shared<Group>();
            root->getChildren().add(camera);
            root->getChildren().add(earth);
            root->getChildren().add(sun);
            root->getChildren().add(ambient);

            rt = std::make_shared<RotateTransition>(Duration::seconds(24), earth);
            rt->setByAngle(360);
            rt->setInterpolator(Interpolator::LINEAR);
            rt->setCycleCount(Animation::INDEFINITE);
            rt->play();

            // Use a SubScene
            auto subScene = std::make_shared<SubScene>(root, 400, 300,
                                                       true, SceneAntialiasing::BALANCED);
            subScene->setFill(Color::TRANSPARENT);
            subScene->setCamera(camera);

            return std::make_shared<Group>(subScene);
        }

        // The original starts its rotation in createContent() and has no play() or stop(); here the browser stops it
        // when the sample goes away.
        void stop() override
        {
            if (rt)
                rt->stop();
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                // the headings Material, Light and Sphere of the original have no place here
                playground::color("material.diffuseColor", material->diffuseColorProperty()),
                playground::flag("diffuseMap", diffuseMap),
                playground::color("material.specularColor", material->specularColorProperty()),
                playground::flag("specularMap", specularMap),
                playground::number("material.specularPower", material->specularPowerProperty(), 0, 64),
                playground::flag("bumpMap", bumpMap),
                playground::flag("selfIlluminationMap", selfIlluminationMap),
                playground::color("sun.color", sun->colorProperty()),
                playground::flag("sunLight", sunLight),
                playground::number("sunDistance", sunDistance, 5, 150),
                // earth.drawMode and earth.cullFace have no editor here (enumerations)
            };
        }

    private:
        std::shared_ptr<Sphere> earth;
        std::shared_ptr<PhongMaterial> material;
        std::shared_ptr<PointLight> sun;
        std::shared_ptr<RotateTransition> rt;
        std::shared_ptr<Image> dImage, nImage, sImage, siImage;

        SimpleDoubleProperty sunDistance{100};
        SimpleBooleanProperty sunLight{true};
        SimpleBooleanProperty diffuseMap{true};
        SimpleBooleanProperty specularMap{true};
        SimpleBooleanProperty bumpMap{true};
        SimpleBooleanProperty selfIlluminationMap{true};
    };

    const ensemble::Registration registration("Graphics 3d", "3D Sphere", [] { return std::make_shared<Simple3DSphereApp>(); });
}
