// SPDX-License-Identifier: MIT
// model/Person.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#pragma once

#include <memory>
#include <ostream>
#include <string>
#include <utility>

#include <CNAUI/beans/property/Properties.hpp>

namespace samples::model
{
    class Person
    {
    public:
        enum class Gender
        {
            Male,
            Female
        };

        Person(std::string firstName, std::string lastName, Gender gender)
        {
            firstName_.set(std::move(firstName));
            lastName_.set(std::move(lastName));
            gender_.set(gender);
        }

        std::string getFirstName() const { return firstName_.get(); }
        cnaui::beans::property::StringProperty& firstNameProperty() { return firstName_; }
        void setFirstName(std::string value) { firstName_.set(std::move(value)); }

        std::string getLastName() const { return lastName_.get(); }
        cnaui::beans::property::StringProperty& lastNameProperty() { return lastName_; }
        void setLastName(std::string value) { lastName_.set(std::move(value)); }

        Gender getGender() const { return gender_.get(); }
        cnaui::beans::property::ObjectProperty<Gender>& genderProperty() { return gender_; }
        void setGender(Gender value) { gender_.set(value); }

    private:
        cnaui::beans::property::StringProperty firstName_{this, "firstName", ""};
        cnaui::beans::property::StringProperty lastName_{this, "lastName", ""};
        cnaui::beans::property::ObjectProperty<Gender> gender_{this, "gender", Gender::Male};
    };
    using PersonPtr = std::shared_ptr<Person>;

    /// The name of the constant, as toString() of a Java enum gives it.
    inline std::ostream& operator<<(std::ostream& out, Person::Gender gender) { return out << (gender == Person::Gender::Male ? "Male" : "Female"); }
}
