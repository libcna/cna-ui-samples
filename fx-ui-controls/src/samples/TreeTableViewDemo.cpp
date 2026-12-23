// SPDX-License-Identifier: MIT
// TreeTableViewDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/scene/control/TreeItem.hpp>
#include <CNAUI/scene/control/TreeTableColumn.hpp>
#include <CNAUI/scene/control/TreeTableView.hpp>

#include "../Samples.hpp"
#include "../model/JavaFXNode.hpp"

using namespace cnaui::scene::control;
using samples::model::JavaFXNode;
using samples::model::JavaFXNodePtr;

namespace samples
{
    namespace
    {
        class TreeTableViewDemo final : public Sample
        {
        public:
            TreeTableViewDemo() : Sample("TreeTableView") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                const std::vector<JavaFXNodePtr> layoutList{
                        std::make_shared<JavaFXNode>("Pane", "Region"),
                        std::make_shared<JavaFXNode>("AnchorPane", "Pane"),
                        std::make_shared<JavaFXNode>("BorderPane", "Pane")
                };

                const std::vector<JavaFXNodePtr> controlList{
                        std::make_shared<JavaFXNode>("Button", "ButtonBase"),
                        std::make_shared<JavaFXNode>("Label", "Labeled"),
                        std::make_shared<JavaFXNode>("ListView", "Control")
                };

                auto rootItem = std::make_shared<TreeItem<JavaFXNodePtr>>(std::make_shared<JavaFXNode>("JavaFX", ""));
                rootItem->setExpanded(true);

                auto layouts = std::make_shared<TreeItem<JavaFXNodePtr>>(std::make_shared<JavaFXNode>("Layouts", ""));
                for (const auto& item : layoutList)
                    layouts->getChildren().addAll(std::make_shared<TreeItem<JavaFXNodePtr>>(item));

                auto controls = std::make_shared<TreeItem<JavaFXNodePtr>>(std::make_shared<JavaFXNode>("Controls", ""));
                for (const auto& item : controlList)
                    controls->getChildren().addAll(std::make_shared<TreeItem<JavaFXNodePtr>>(item));

                rootItem->getChildren().addAll(layouts, controls);

                auto nameColumn = std::make_shared<TreeTableColumn<JavaFXNodePtr, std::string>>("Name");
                nameColumn->setCellValueFactory([](auto& param) { return param.getValue()->getValue()->getName(); });
                nameColumn->setPrefWidth(150);

                auto parentColumn = std::make_shared<TreeTableColumn<JavaFXNodePtr, std::string>>("Parent");
                parentColumn->setCellValueFactory([](auto& param) { return param.getValue()->getValue()->getParent(); });
                parentColumn->setPrefWidth(150);

                auto tree = std::make_shared<TreeTableView<JavaFXNodePtr>>(rootItem);
                tree->setOnMouseClicked([console, tree = tree.get()](auto&) {
                    const auto& selectedItems = tree->getSelectionModel()->getSelectedItems();
                    if (selectedItems.size() > 0)
                        console("Selected item -> " + selectedItems.get(0)->getValue()->getName());
                });

                tree->getColumns().addAll(nameColumn, parentColumn);
                container.getChildren().add(tree);
            }
        };
    }

    SamplePtr makeTreeTableViewDemo() { return std::make_shared<TreeTableViewDemo>(); }
}
