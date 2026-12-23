// SPDX-License-Identifier: BSD-3-Clause
// TableCellFactoryApp.java and Person.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD
// 3-Clause, see ../../../LICENSE), ported to CNAUI. The originals are in java/ensemble/samples/controls/tablecellfactory/.
#include <memory>
#include <string>
#include <utility>

#include <CNAUI/beans/property/Properties.hpp>
#include <CNAUI/collections/FXCollections.hpp>
#include <CNAUI/reflect/TypeRegistry.hpp>
#include <CNAUI/scene/control/TableColumn.hpp>
#include <CNAUI/scene/control/TableView.hpp>
#include <CNAUI/scene/control/cell/CheckBoxTableCell.hpp>
#include <CNAUI/scene/control/cell/PropertyValueFactory.hpp>
#include <CNAUI/scene/control/cell/TextFieldTableCell.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::control::cell;
using cnaui::beans::property::BooleanProperty;
using cnaui::beans::property::StringProperty;
using cnaui::collections::FXCollections;

namespace
{
    class Person
    {
    public:
        Person(bool invited, std::string first, std::string last, std::string email)
        {
            invited_.set(invited);
            firstName_.set(std::move(first));
            lastName_.set(std::move(last));
            email_.set(std::move(email));
        }
        BooleanProperty& invitedProperty() { return invited_; }
        StringProperty& firstNameProperty() { return firstName_; }
        StringProperty& lastNameProperty() { return lastName_; }
        StringProperty& emailProperty() { return email_; }

    private:
        BooleanProperty invited_{this, "invited", false};
        StringProperty firstName_{this, "firstName", ""};
        StringProperty lastName_{this, "lastName", ""};
        StringProperty email_{this, "email", ""};
    };
    using PersonPtr = std::shared_ptr<Person>;

    /// A simple table that uses cell factories to enable editing of boolean and String values in the table.
    class TableCellFactoryApp final : public ensemble::SampleApp
    {
    public:
        TableCellFactoryApp()
        {
            // C++ has no reflection: what PropertyValueFactory finds by name is described once.
            cnaui::reflect::TypeRegistry::add<Person>("ensemble.samples.controls.tablecellfactory.Person")
                .property("invited", &Person::invitedProperty)
                .property("firstName", &Person::firstNameProperty)
                .property("lastName", &Person::lastNameProperty)
                .property("email", &Person::emailProperty);
        }

        ensemble::ParentPtr createContent() override
        {
            auto data = FXCollections::observableArrayList<PersonPtr>(
                    std::make_shared<Person>(true, "Jacob", "Smith", "jacob.smith@example.com"),
                    std::make_shared<Person>(false, "Sue", "Jones", "sue@example.com"),
                    std::make_shared<Person>(true, "Ethan", "Fox", "ethan.fox@example.com"),
                    std::make_shared<Person>(true, "Emma", "Jones", "emma.jones@example.com"),
                    std::make_shared<Person>(false, "Mike", "Brown", "mike.brown@example.com"));

            // Java gives the raw columns of texts a StringConverter<Object> that keeps the text; the columns here are
            // of texts, whose converter keeps them as they are.
            auto invitedCol = std::make_shared<TableColumn<PersonPtr, bool>>();
            invitedCol->setText("Invited");
            invitedCol->setMinWidth(70);
            invitedCol->setCellValueFactory(PropertyValueFactory<PersonPtr, bool>("invited"));
            invitedCol->setCellFactory(CheckBoxTableCell<PersonPtr, bool>::forTableColumn());

            auto firstNameCol = std::make_shared<TableColumn<PersonPtr, std::string>>();
            firstNameCol->setText("First");
            firstNameCol->setCellValueFactory(PropertyValueFactory<PersonPtr, std::string>("firstName"));
            firstNameCol->setCellFactory(TextFieldTableCell<PersonPtr, std::string>::forTableColumn());

            auto lastNameCol = std::make_shared<TableColumn<PersonPtr, std::string>>();
            lastNameCol->setText("Last");
            lastNameCol->setCellValueFactory(PropertyValueFactory<PersonPtr, std::string>("lastName"));
            lastNameCol->setCellFactory(TextFieldTableCell<PersonPtr, std::string>::forTableColumn());

            auto emailCol = std::make_shared<TableColumn<PersonPtr, std::string>>();
            emailCol->setText("Email");
            emailCol->setMinWidth(200);
            emailCol->setCellValueFactory(PropertyValueFactory<PersonPtr, std::string>("email"));
            emailCol->setCellFactory(TextFieldTableCell<PersonPtr, std::string>::forTableColumn());

            auto tableView = std::make_shared<TableView<PersonPtr>>();
            tableView->setItems(data);
            tableView->setEditable(true);
            tableView->getColumns().addAll(invitedCol, firstNameCol, lastNameCol, emailCol);
            return tableView;
        }
    };

    const ensemble::Registration registration("Controls", "TableCellFactory", [] { return std::make_shared<TableCellFactoryApp>(); });
}
