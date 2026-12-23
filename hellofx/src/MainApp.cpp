// SPDX-License-Identifier: BSD-3-Clause
// MainApp.java and FXMLController.java of openjfx/samples, CommandLine/Modular/Maven/hellofx (BSD 3-Clause License,
// Copyright (c) 2019, Gluon, see ../LICENSE), ported to CNAUI. scene.fxml and styles.css are used as they are.
#include <iostream>
#include <memory>
#include <string>

#include <CNAUI/application/Application.hpp>
#include <CNAUI/event/ActionEvent.hpp>
#include <CNAUI/fxml/ControlTypes.hpp>
#include <CNAUI/fxml/FXMLLoader.hpp>
#include <CNAUI/scene/Scene.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/stage/Stage.hpp>

using namespace cnaui;

class FXMLController
{
public:
    // C++ has no reflection: what Java marks with @FXML is listed here, under the name of the Java class that scene.fxml
    // names as its controller.
    static void describe()
    {
        reflect::TypeRegistry::add<FXMLController>("org.openjfx.FXMLController")
            .field("label", &FXMLController::label)
            .method("handleButtonAction", &FXMLController::handleButtonAction)
            .method("initialize", &FXMLController::initialize);
    }

    void initialize()
    {
        // TODO
    }

private:
    std::shared_ptr<scene::control::Label> label;

    void handleButtonAction(event::ActionEvent&)
    {
        std::cout << "You clicked me!" << std::endl;
        label->setText("Hello World!");
    }
};

class MainApp : public application::Application
{
public:
    void start(stage::Stage& stage) override
    {
        FXMLController::describe();
        // getClass().getResource() in Java: the resources lie next to the sources.
        const std::string resources = HELLOFX_RESOURCES "/org/openjfx/";
        auto root = fxml::FXMLLoader::load<scene::Parent>(resources + "scene.fxml");

        auto scene = std::make_shared<scene::Scene>(root);
        scene->getStylesheets().add(resources + "styles.css");

        stage.setTitle("JavaFX and Maven");
        stage.setScene(scene);
        stage.show();
    }
};

int main(int argc, char** argv) { return application::Application::launch<MainApp>(argc, argv); }
