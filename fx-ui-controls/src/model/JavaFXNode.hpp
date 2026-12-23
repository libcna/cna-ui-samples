// SPDX-License-Identifier: MIT
// model/JavaFXNode.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#pragma once

#include <memory>
#include <string>
#include <utility>

#include <CNAUI/beans/property/Properties.hpp>

namespace samples::model
{
    class JavaFXNode
    {
    public:
        JavaFXNode(std::string name, std::string parent)
        {
            name_.set(std::move(name));
            parent_.set(std::move(parent));
        }

        std::string getName() const { return name_.get(); }
        cnaui::beans::property::StringProperty& nameProperty() { return name_; }
        void setName(std::string value) { name_.set(std::move(value)); }

        std::string getParent() const { return parent_.get(); }
        cnaui::beans::property::StringProperty& parentProperty() { return parent_; }
        void setParent(std::string value) { parent_.set(std::move(value)); }

    private:
        cnaui::beans::property::StringProperty name_{this, "name", ""};
        cnaui::beans::property::StringProperty parent_{this, "parent", ""};
    };
    using JavaFXNodePtr = std::shared_ptr<JavaFXNode>;
}
