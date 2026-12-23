// SPDX-License-Identifier: MIT
// TableViewDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <string>

#include <CNAUI/collections/FXCollections.hpp>
#include <CNAUI/reflect/TypeRegistry.hpp>
#include <CNAUI/scene/control/TableColumn.hpp>
#include <CNAUI/scene/control/TableView.hpp>
#include <CNAUI/scene/control/cell/PropertyValueFactory.hpp>

#include "../Samples.hpp"
#include "../model/Person.hpp"

using namespace cnaui::scene::control;
using namespace cnaui::scene::control::cell;
using cnaui::collections::FXCollections;
using samples::model::Person;
using samples::model::PersonPtr;

namespace samples
{
    namespace
    {
        class TableViewDemo final : public Sample
        {
        public:
            TableViewDemo() : Sample("TableView")
            {
                // C++ has no reflection: what PropertyValueFactory finds by name is described once.
                cnaui::reflect::TypeRegistry::add<Person>("Person")
                    .property("firstName", &Person::firstNameProperty)
                    .property("lastName", &Person::lastNameProperty)
                    .property("gender", &Person::genderProperty);
            }

            void buildDemo(cnaui::scene::layout::Pane& container, Console) override
            {
                // Create the TableColumn instances
                auto firstNameColumn = std::make_shared<TableColumn<PersonPtr, std::string>>("First Name");
                auto lastNameColumn = std::make_shared<TableColumn<PersonPtr, std::string>>("Last Name");
                auto genderColumn = std::make_shared<TableColumn<PersonPtr, Person::Gender>>("Gender");

                // Set data properties to columns
                firstNameColumn->setCellValueFactory(PropertyValueFactory<PersonPtr, std::string>("firstName"));
                lastNameColumn->setCellValueFactory(PropertyValueFactory<PersonPtr, std::string>("lastName"));
                genderColumn->setCellValueFactory(PropertyValueFactory<PersonPtr, Person::Gender>("gender"));

                // Create the ListView instance
                auto tableView = std::make_shared<TableView<PersonPtr>>();

                // Add TableColumns to TableView
                tableView->getColumns().addAll(firstNameColumn, lastNameColumn, genderColumn);

                // Add list of persons to TableView
                tableView->getItems().addAll(createPersons()->asVector());

                container.getChildren().add(tableView);
            }

        private:
            static std::shared_ptr<cnaui::collections::ObservableList<PersonPtr>> createPersons()
            {
                using enum Person::Gender;
                return FXCollections::observableArrayList<PersonPtr>(
                    std::make_shared<Person>("Jonathan", "Giles", Male),
                    std::make_shared<Person>("Julia", "Giles", Female),
                    std::make_shared<Person>("Henry", "Giles", Male),
                    std::make_shared<Person>("Pippa", "Giles", Female)
                );
            }
        };
    }

    SamplePtr makeTableViewDemo() { return std::make_shared<TableViewDemo>(); }
}
