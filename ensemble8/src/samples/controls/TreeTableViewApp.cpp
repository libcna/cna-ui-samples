// SPDX-License-Identifier: BSD-3-Clause
// TreeTableViewApp.java, Inventory.java and Data.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates;
// BSD 3-Clause, see ../../../LICENSE), ported to CNAUI. The originals are in java/ensemble/samples/controls/treetableview/.
#include <memory>
#include <string>
#include <utility>

#include <CNAUI/beans/property/Properties.hpp>
#include <CNAUI/reflect/TypeRegistry.hpp>
#include <CNAUI/scene/control/TreeItem.hpp>
#include <CNAUI/scene/control/TreeTableColumn.hpp>
#include <CNAUI/scene/control/TreeTableView.hpp>
#include <CNAUI/scene/control/cell/PropertyValueFactory.hpp>
#include <CNAUI/scene/control/cell/TextFieldTreeTableCell.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::control::cell;
using cnaui::beans::property::ObjectProperty;
using cnaui::beans::property::StringProperty;

namespace
{
    class Data
    {
    public:
        explicit Data(std::string data) { data_.set(std::move(data)); }
        StringProperty& dataProperty() { return data_; }
        [[nodiscard]] std::string toString() const { return data_.get(); }

    private:
        StringProperty data_{this, "data", ""};
    };
    using DataPtr = std::shared_ptr<Data>;

    class Inventory
    {
    public:
        Inventory(std::string name, DataPtr data, std::string notes)
        {
            name_.set(std::move(name));
            data_.set(std::move(data));
            notes_.set(std::move(notes));
        }
        StringProperty& nameProperty() { return name_; }
        StringProperty& notesProperty() { return notes_; }
        ObjectProperty<DataPtr>& dataProperty() { return data_; }

    private:
        StringProperty name_{this, "name", ""};
        ObjectProperty<DataPtr> data_{this, "data", nullptr};
        StringProperty notes_{this, "notes", ""};
    };
    using InventoryPtr = std::shared_ptr<Inventory>;

    /// A simple implementation of TreeTableView. The Notes column is editable.
    class TreeTableViewApp final : public ensemble::SampleApp
    {
    public:
        TreeTableViewApp()
        {
            // C++ has no reflection: what TreeItemPropertyValueFactory finds by name is described once.
            cnaui::reflect::TypeRegistry::add<Inventory>("ensemble.samples.controls.treetableview.Inventory")
                .property("name", &Inventory::nameProperty)
                .property("data", &Inventory::dataProperty)
                .property("notes", &Inventory::notesProperty);
        }

        ensemble::ParentPtr createContent() override
        {
            auto nameColumn = std::make_shared<TreeTableColumn<InventoryPtr, std::string>>("Name");
            nameColumn->setEditable(false);
            nameColumn->setMinWidth(130);
            nameColumn->setCellValueFactory(TreeItemPropertyValueFactory<InventoryPtr, std::string>("name"));

            auto dataColumn = std::make_shared<TreeTableColumn<InventoryPtr, std::string>>("Data");
            dataColumn->setEditable(false);
            dataColumn->setMinWidth(150);
            dataColumn->setCellValueFactory(TreeItemPropertyValueFactory<InventoryPtr, std::string>("data"));

            auto notesColumn = std::make_shared<TreeTableColumn<InventoryPtr, std::string>>("Notes (editable)");
            const auto notes = TextFieldTreeTableCell<InventoryPtr, std::string>::forTreeTableColumn();
            notesColumn->setEditable(true);
            notesColumn->setMinWidth(150);
            notesColumn->setCellValueFactory(TreeItemPropertyValueFactory<InventoryPtr, std::string>("notes"));
            notesColumn->setCellFactory(notes);

            auto treeTableView = std::make_shared<TreeTableView<InventoryPtr>>(getData());
            treeTableView->setEditable(true);
            treeTableView->setPrefSize(430, 200);
            treeTableView->getColumns().setAll(nameColumn, dataColumn, notesColumn);
            return treeTableView;
        }

    private:
        static std::shared_ptr<TreeItem<InventoryPtr>> getData()
        {
            auto rootItem = std::make_shared<TreeItem<InventoryPtr>>(
                    std::make_shared<Inventory>("Root", std::make_shared<Data>("Root data"), ""));
            auto child1Item = std::make_shared<TreeItem<InventoryPtr>>(
                    std::make_shared<Inventory>("Child 1",
                                                std::make_shared<Data>("Child 1 data"), "My notes"));
            auto child2Item = std::make_shared<TreeItem<InventoryPtr>>(
                    std::make_shared<Inventory>("Child 2",
                                                std::make_shared<Data>("Child 2 data"), "Notes"));
            auto child3Item = std::make_shared<TreeItem<InventoryPtr>>(
                    std::make_shared<Inventory>("Child 3",
                                                std::make_shared<Data>("Child 3 data"), "Observations"));
            rootItem->setExpanded(true);
            rootItem->getChildren().addAll(child1Item, child2Item);
            child1Item->getChildren().add(child3Item);
            return rootItem;
        }
    };

    const ensemble::Registration registration("Controls", "TreeTableView", [] { return std::make_shared<TreeTableViewApp>(); });
}
