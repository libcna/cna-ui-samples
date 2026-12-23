// SPDX-License-Identifier: MIT
// DialogsDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <optional>
#include <string>
#include <utility>

#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/control/Alert.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/ButtonType.hpp>
#include <CNAUI/scene/control/ChoiceDialog.hpp>
#include <CNAUI/scene/control/Dialog.hpp>
#include <CNAUI/scene/control/DialogPane.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/control/PasswordField.hpp>
#include <CNAUI/scene/control/TextField.hpp>
#include <CNAUI/scene/control/TextInputDialog.hpp>
#include <CNAUI/scene/layout/VBox.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;
using cnaui::geometry::Pos;
using cnaui::scene::layout::VBox;
using AlertType = Alert::AlertType;

namespace samples
{
    namespace
    {
        class DialogsDemo final : public Sample
        {
        public:
            DialogsDemo() : Sample("Dialogs") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                auto box = std::make_shared<VBox>(10,
                        createButton(std::make_shared<Alert>(AlertType::INFORMATION),
                                "Information Alert", "Provides the user with information"),
                        createButton(std::make_shared<Alert>(AlertType::CONFIRMATION),
                                "Confirmation Alert", "Seeks confirmation from the user"),
                        createButton(std::make_shared<Alert>(AlertType::WARNING),
                                "Warning Alert", "Warns the user about some fact or action"),
                        createButton(std::make_shared<Alert>(AlertType::ERROR),
                                "Error Alert", "Suggests that something has gone wrong"),
                        createButton(std::make_shared<ChoiceDialog<std::string>>("Cat",
                                "Dog", "Cat", "Mouse"),
                                "Choice Dialog", "Shows a list of choices to the user"),
                        createButtonForBlockingDialog(std::make_shared<TextInputDialog>("Hello World"),
                                "Blocking Dialog", "Shows a text input control to the user", console),
                        createButtonForCustomDialog(console)
                );
                box->setAlignment(Pos::CENTER);
                container.getChildren().addAll(box);
            }

        private:
            // Dialog<?> in Java: the result of this one is a text.
            static std::shared_ptr<Button> createButtonForBlockingDialog(const std::shared_ptr<Dialog<std::string>>& dialog, const std::string& dialogName,
                                                                         const std::string& dialogText, Console console)
            {
                auto btn = createButton(dialog, dialogName, dialogText);
                btn->setOnAction([dialog, console] {
                    if (const auto result = dialog->showAndWait())
                        console("Result is " + *result);
                });
                return btn;
            }

            struct Credential
            {
                std::string username;
                std::string password;
            };

            static std::shared_ptr<Button> createButtonForCustomDialog(Console console)
            {
                auto dialog = std::make_shared<Dialog<std::shared_ptr<Credential>>>();

                auto fieldUserName = std::make_shared<TextField>();
                auto fieldPassword = std::make_shared<PasswordField>();
                auto content = std::make_shared<VBox>(5,
                        std::make_shared<Label>("Username:"),
                        fieldUserName,
                        std::make_shared<Label>("Password:"),
                        fieldPassword);

                const auto& dialogPane = dialog->getDialogPane();
                dialogPane->setHeaderText("Enter username and password...");
                dialogPane->setContent(content);
                dialogPane->getButtonTypes().addAll(ButtonType::OK, ButtonType::CANCEL);

                dialog->setResultConverter([fieldUserName = fieldUserName.get(), fieldPassword = fieldPassword.get()](const std::optional<ButtonType>& buttonType)
                                               -> std::optional<std::shared_ptr<Credential>> {
                    // if the user pressed the OK button, return the credentials, otherwise
                    // we return null
                    if (buttonType == ButtonType::OK)
                        return std::make_shared<Credential>(Credential{fieldUserName->getText(), fieldPassword->getText()});
                    return std::nullopt;
                });

                auto btn = createButton(dialog, "Custom Dialog", "Asks the user for credentials");
                btn->setOnAction([dialog, console] {
                    if (const auto result = dialog->showAndWait(); result && *result)
                        console("Username is " + (*result)->username + ". Password is " + (*result)->password);
                });
                return btn;
            }

            static std::shared_ptr<Button> createButton(const std::shared_ptr<DialogBase>& dialog, const std::string& dialogName, const std::string& dialogText)
            {
                dialog->setContentText(dialogText);
                auto btn = std::make_shared<Button>("Show " + dialogName);
                btn->setOnAction([dialog] { dialog->show(); });
                return btn;
            }
        };
    }

    SamplePtr makeDialogsDemo() { return std::make_shared<DialogsDemo>(); }
}
