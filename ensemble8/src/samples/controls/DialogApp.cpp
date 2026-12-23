// SPDX-License-Identifier: BSD-3-Clause
// DialogApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/dialog/DialogApp.java.
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>

#include <CNAUI/scene/Group.hpp>
#include <CNAUI/scene/Scene.hpp>
#include <CNAUI/scene/control/Alert.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/ButtonType.hpp>
#include <CNAUI/scene/control/ComboBox.hpp>
#include <CNAUI/scene/control/Dialog.hpp>
#include <CNAUI/scene/control/DialogPane.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/control/TextArea.hpp>
#include <CNAUI/scene/control/TextInputDialog.hpp>
#include <CNAUI/scene/control/Tooltip.hpp>
#include <CNAUI/scene/layout/GridPane.hpp>
#include <CNAUI/scene/layout/HBox.hpp>
#include <CNAUI/scene/layout/Priority.hpp>
#include <CNAUI/scene/layout/VBox.hpp>
#include <CNAUI/stage/Modality.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using AlertType = Alert::AlertType;

namespace
{
    /// The name of the constant, as toString() of a Java enum gives it.
    std::string text(AlertType type)
    {
        switch (type)
        {
        case AlertType::NONE: return "NONE";
        case AlertType::INFORMATION: return "INFORMATION";
        case AlertType::WARNING: return "WARNING";
        case AlertType::CONFIRMATION: return "CONFIRMATION";
        case AlertType::ERROR: return "ERROR";
        }
        return "";
    }

    /// A sample that demonstrates the Dialog control. The owner of the alert is the window of the sample, which Java takes
    /// from start(); C++ has no stack trace of an exception, so the exception dialog shows its message there.
    class DialogApp final : public ensemble::SampleApp
    {
    public:
        void setAlertType(AlertType at) { type = at; }

        ensemble::ParentPtr createContent() override
        {
            auto group = std::make_shared<Group>();
            auto alertBox = std::make_shared<HBox>(10);
            auto dialogCreators = std::make_shared<VBox>(20);

            auto alert_types = std::make_shared<ComboBox<std::string>>();
            alert_types->getItems().addAll("Information", "Warning",
                                           "Confirmation", "Error");
            alert_types->setValue("Information");

            auto create = std::make_shared<Button>("Create Alert");
            create->setTooltip(std::make_shared<Tooltip>("Create an Alert Dialog"));
            create->setOnAction([this, alert_types = alert_types.get(), create = create.get()] {
                const std::string value = alert_types->getValue();
                if (value == "Information")
                    setAlertType(AlertType::INFORMATION);
                else if (value == "Warning")
                    setAlertType(AlertType::WARNING);
                else if (value == "Confirmation")
                    setAlertType(AlertType::CONFIRMATION);
                else if (value == "Error")
                    setAlertType(AlertType::ERROR);
                stage = create->getScene() != nullptr ? create->getScene()->getWindow() : nullptr;
                (void)createAlert();
            });

            alertBox->getChildren().addAll(alert_types, create);

            auto exception = std::make_shared<Button>("Create Exception Dialog");
            exception->setTooltip(std::make_shared<Tooltip>("Create an Exception Dialog"));
            exception->setOnAction([] { (void)createExceptionDialog(std::runtime_error("oops")); });

            auto input = std::make_shared<Button>("Create Text Input Dialog");
            input->setTooltip(std::make_shared<Tooltip>("Create an Text Input Dialog"));
            input->setOnAction([] { (void)createTextInputDialog(); });

            dialogCreators->getChildren().addAll(alertBox, exception, input);
            group->getChildren().add(dialogCreators);
            return group;
        }

    private:
        AlertType type = AlertType::INFORMATION;
        cnaui::stage::Window* stage = nullptr;

        std::shared_ptr<Alert> createAlert()
        {
            auto alert = std::make_shared<Alert>(type, "");
            alert->initModality(cnaui::stage::Modality::APPLICATION_MODAL);
            alert->initOwner(stage);
            alert->getDialogPane()->setContentText(text(type) + " text.");
            alert->getDialogPane()->setHeaderText("");
            if (const auto response = alert->showAndWait(); response && *response == ButtonType::OK)
                std::cout << "The alert was approved" << std::endl;
            return alert;
        }

        static std::shared_ptr<Dialog<ButtonType>> createExceptionDialog(const std::exception& th)
        {
            auto dialog = std::make_shared<Dialog<ButtonType>>();
            dialog->setTitle("Program exception");
            const auto& dialogPane = dialog->getDialogPane();
            dialogPane->setContentText("Details of the problem:");
            dialogPane->getButtonTypes().addAll(ButtonType::OK);
            dialogPane->setContentText(th.what());
            dialog->initModality(cnaui::stage::Modality::APPLICATION_MODAL);

            auto label = std::make_shared<Label>("Exception stacktrace:");
            // printStackTrace() in Java; C++ knows the type and the message only
            auto textArea = std::make_shared<TextArea>(std::string("std::runtime_error: ") + th.what());
            textArea->setEditable(false);
            textArea->setWrapText(true);

            textArea->setMaxWidth(std::numeric_limits<double>::max());
            textArea->setMaxHeight(std::numeric_limits<double>::max());
            GridPane::setVgrow(textArea, Priority::ALWAYS);
            GridPane::setHgrow(textArea, Priority::ALWAYS);

            auto root = std::make_shared<GridPane>();
            root->setVisible(false);
            root->setMaxWidth(std::numeric_limits<double>::max());
            root->add(label, 0, 0);
            root->add(textArea, 0, 1);
            dialogPane->setExpandableContent(root);
            if (const auto response = dialog->showAndWait(); response && *response == ButtonType::OK)
                std::cout << "The exception was approved" << std::endl;
            return dialog;
        }

        static std::shared_ptr<TextInputDialog> createTextInputDialog()
        {
            auto textInput = std::make_shared<TextInputDialog>("");
            textInput->setTitle("Text Input Dialog");
            textInput->getDialogPane()->setContentText("First Name:");
            if (const auto response = textInput->showAndWait())
            {
                if (response->empty())
                    std::cout << "No name was inserted" << std::endl;
                else
                    std::cout << "The first name is: " << *response << std::endl;
            }
            return textInput;
        }
    };

    const ensemble::Registration registration("Controls", "DialogApp", [] { return std::make_shared<DialogApp>(); });
}
