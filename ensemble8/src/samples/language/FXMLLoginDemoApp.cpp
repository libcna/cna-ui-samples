// SPDX-License-Identifier: BSD-3-Clause
// FXMLLoginDemoApp.java, LoginController.java, ProfileController.java, User.java and Authenticator.java of Ensemble8
// (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE), ported to CNAUI. The
// originals are in java/ensemble/samples/language/fxml/, the documents in resources/ensemble/samples/language/fxml/.
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <string>

#include <CNAUI/animation/FadeTransition.hpp>
#include <CNAUI/event/ActionEvent.hpp>
#include <CNAUI/fxml/ControlTypes.hpp>
#include <CNAUI/fxml/FXMLLoader.hpp>
#include <CNAUI/reflect/TypeRegistry.hpp>
#include <CNAUI/scene/Group.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/CheckBox.hpp>
#include <CNAUI/scene/control/Hyperlink.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/control/PasswordField.hpp>
#include <CNAUI/scene/control/TextArea.hpp>
#include <CNAUI/scene/control/TextField.hpp>
#include <CNAUI/scene/layout/AnchorPane.hpp>
#include <CNAUI/util/Duration.hpp>

#include "../../Sample.hpp"

using namespace cnaui;
using namespace cnaui::scene;
using namespace cnaui::scene::control;

namespace
{
    /// A user of the demo, kept by its name.
    class User
    {
    public:
        static User& of(const std::string& id)
        {
            static std::map<std::string, User> users;
            return users.try_emplace(id, User(id)).first->second;
        }
        [[nodiscard]] const std::string& getId() const { return id; }
        [[nodiscard]] const std::string& getEmail() const { return email; }
        void setEmail(std::string value) { email = std::move(value); }
        [[nodiscard]] const std::string& getPhone() const { return phone; }
        void setPhone(std::string value) { phone = std::move(value); }
        [[nodiscard]] bool isSubscribed() const { return subscribed; }
        void setSubscribed(bool value) { subscribed = value; }
        [[nodiscard]] const std::string& getAddress() const { return address; }
        void setAddress(std::string value) { address = std::move(value); }

    private:
        explicit User(std::string id) : id(std::move(id)) {}
        std::string id;
        std::string email;
        std::string phone;
        bool subscribed = false;
        std::string address;
    };

    /// Checks the password of a user: "demo" and "demo".
    struct Authenticator
    {
        static bool validate(const std::string& user, const std::string& password)
        {
            static const std::map<std::string, std::string> passwords{{"demo", "demo"}};
            const auto found = passwords.find(user);
            return found != passwords.end() && found->second == password;
        }
    };

    class FXMLLoginDemoApp;

    /// The controller of Login.fxml.
    class LoginController
    {
    public:
        std::shared_ptr<TextField> userId;
        std::shared_ptr<PasswordField> password;
        std::shared_ptr<Button> login;
        std::shared_ptr<Label> errorMessage;

        void setApp(FXMLLoginDemoApp* app) { application = app; }
        void initialize()
        {
            errorMessage->setText("");
            userId->setPromptText("demo");
            password->setPromptText("demo");
        }
        void processLogin(event::ActionEvent&);

    private:
        FXMLLoginDemoApp* application = nullptr;
    };

    /// The controller of Profile.fxml.
    class ProfileController
    {
    public:
        std::shared_ptr<TextField> user;
        std::shared_ptr<TextField> phone;
        std::shared_ptr<TextField> email;
        std::shared_ptr<TextArea> address;
        std::shared_ptr<CheckBox> subscribed;
        std::shared_ptr<Hyperlink> logout;
        std::shared_ptr<Button> save;
        std::shared_ptr<Label> success;

        void setApp(FXMLLoginDemoApp* app);
        void initialize() {}
        void processLogout(event::ActionEvent&);
        void saveProfile(event::ActionEvent&);
        void resetProfile(event::ActionEvent&)
        {
            if (application == nullptr)
                return;
            email->setText("");
            phone->setText("");
            subscribed->setSelected(false);
            address->setText("");
            success->setOpacity(0.0);
        }

    private:
        FXMLLoginDemoApp* application = nullptr;

        void animateMessage()
        {
            auto ft = std::make_shared<animation::FadeTransition>(util::Duration::millis(1000), success);
            ft->setFromValue(0.0);
            ft->setToValue(1);
            ft->play();
        }
    };

    /// A sample that demonstrates the use of FXML to build a login screen and a profile, with controllers that the
    /// documents name. Log in as "demo" with the password "demo".
    class FXMLLoginDemoApp final : public ensemble::SampleApp
    {
    public:
        FXMLLoginDemoApp()
        {
            // C++ has no reflection: what Java marks with @FXML is listed here.
            reflect::TypeRegistry::add<LoginController>("ensemble.samples.language.fxml.LoginController")
                .field("userId", &LoginController::userId)
                .field("password", &LoginController::password)
                .field("login", &LoginController::login)
                .field("errorMessage", &LoginController::errorMessage)
                .method("initialize", &LoginController::initialize)
                .method("processLogin", &LoginController::processLogin);
            reflect::TypeRegistry::add<ProfileController>("ensemble.samples.language.fxml.ProfileController")
                .field("user", &ProfileController::user)
                .field("phone", &ProfileController::phone)
                .field("email", &ProfileController::email)
                .field("address", &ProfileController::address)
                .field("subscribed", &ProfileController::subscribed)
                .field("logout", &ProfileController::logout)
                .field("save", &ProfileController::save)
                .field("success", &ProfileController::success)
                .method("initialize", &ProfileController::initialize)
                .method("processLogout", &ProfileController::processLogout)
                .method("saveProfile", &ProfileController::saveProfile)
                .method("resetProfile", &ProfileController::resetProfile);
        }

        ensemble::ParentPtr createContent() override
        {
            gotoLogin();
            return root;
        }

        [[nodiscard]] User* getLoggedUser() const { return loggedUser; }

        bool userLogging(const std::string& userId, const std::string& password)
        {
            if (!Authenticator::validate(userId, password))
                return false;
            loggedUser = &User::of(userId);
            gotoProfile();
            return true;
        }

        void userLogout()
        {
            loggedUser = nullptr;
            gotoLogin();
        }

    private:
        std::shared_ptr<Group> root = std::make_shared<Group>();
        User* loggedUser = nullptr;
        std::shared_ptr<void> controller; ///< the controller of the document shown, which Java keeps through the handlers

        void gotoProfile()
        {
            try
            {
                auto profile = replaceSceneContent<ProfileController>("Profile.fxml");
                profile->setApp(this);
            }
            catch (const std::exception& ex)
            {
                std::cerr << "FXMLLoginDemoApp: " << ex.what() << '\n'; // Logger.log(Level.SEVERE, null, ex)
            }
        }

        void gotoLogin()
        {
            try
            {
                auto login = replaceSceneContent<LoginController>("Login.fxml");
                login->setApp(this);
            }
            catch (const std::exception& ex)
            {
                std::cerr << "FXMLLoginDemoApp: " << ex.what() << '\n';
            }
        }

        template <typename Controller>
        std::shared_ptr<Controller> replaceSceneContent(const std::string& fxml)
        {
            const std::string location = ensemble::resource("/ensemble/samples/language/fxml/" + fxml);
            // getResourceAsStream() gives Java the document from the class path, where "@/" means its root; here the
            // resources lie in a directory, which stands for that root.
            std::ifstream file(location);
            std::stringstream text;
            text << file.rdbuf();
            std::string document = text.str();
            for (std::size_t at = 0; (at = document.find("\"@/", at)) != std::string::npos; at += 2)
                document.replace(at, 3, "\"@" + ensemble::resource("/"));
            std::istringstream in(document);
            fxml::FXMLLoader loader;
            loader.setLocation(location);
            auto page = loader.load<layout::AnchorPane>(in);
            root->getChildren().removeAll(std::vector<NodePtr>{}); // removeAll() of no elements in Java: the new page lies over the old ones
            root->getChildren().addAll(page);
            auto made = loader.getController<Controller>();
            controller = made;
            return made;
        }
    };

    void LoginController::processLogin(event::ActionEvent&)
    {
        if (application == nullptr)
            errorMessage->setText("Hello " + userId->getText());
        else if (!application->userLogging(userId->getText(), password->getText()))
            errorMessage->setText("Username/Password is incorrect");
    }

    void ProfileController::setApp(FXMLLoginDemoApp* app)
    {
        application = app;
        User& loggedUser = *application->getLoggedUser();
        user->setText(loggedUser.getId());
        email->setText(loggedUser.getEmail());
        phone->setText(loggedUser.getPhone());
        address->setText(loggedUser.getAddress());
        subscribed->setSelected(loggedUser.isSubscribed());
        success->setOpacity(0);
    }

    void ProfileController::processLogout(event::ActionEvent&)
    {
        if (application == nullptr)
            return;
        application->userLogout();
    }

    void ProfileController::saveProfile(event::ActionEvent&)
    {
        if (application == nullptr)
        {
            animateMessage();
            return;
        }
        User& loggedUser = *application->getLoggedUser();
        loggedUser.setEmail(email->getText());
        loggedUser.setPhone(phone->getText());
        loggedUser.setSubscribed(subscribed->isSelected());
        loggedUser.setAddress(address->getText());
        animateMessage();
    }

    const ensemble::Registration registration("Language", "FXML Login Demo", [] { return std::make_shared<FXMLLoginDemoApp>(); });
}
