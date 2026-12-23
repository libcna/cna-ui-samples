// SPDX-License-Identifier: MIT
// TreeViewDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <algorithm>
#include <cctype>
#include <memory>
#include <string>

#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/CheckBox.hpp>
#include <CNAUI/scene/control/TreeCell.hpp>
#include <CNAUI/scene/control/TreeItem.hpp>
#include <CNAUI/scene/control/TreeView.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;

namespace samples
{
    namespace
    {
        using Item = std::shared_ptr<TreeItem<std::string>>;

        /// List.toString() of Java for tree items, with toString() of TreeItem: "[TreeItem [ value: Pane ]]".
        std::string listText(const std::vector<Item>& items)
        {
            std::string text = "[";
            for (std::size_t i = 0; i < items.size(); ++i)
                text += (i > 0 ? ", " : "") + std::string("TreeItem [ value: ") + items[i]->getValue() + " ]";
            return text + "]";
        }

        bool equalsIgnoreCase(const std::string& a, const std::string& b)
        {
            return std::ranges::equal(a, b, [](char x, char y) { return std::tolower(static_cast<unsigned char>(x)) == std::tolower(static_cast<unsigned char>(y)); });
        }

        class TreeViewDemo final : public Sample
        {
        public:
            TreeViewDemo() : Sample("TreeView") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                this->console_ = console;

                auto rootItem = std::make_shared<TreeItem<std::string>>("JavaFX");
                rootItem->setExpanded(true);

                auto treeItem1 = std::make_shared<TreeItem<std::string>>("Layouts");
                auto treeItem11 = std::make_shared<TreeItem<std::string>>("Pane");
                auto treeItem12 = std::make_shared<TreeItem<std::string>>("AnchorPane");
                treeItem1->getChildren().addAll(treeItem11, treeItem12);

                auto treeItem2 = std::make_shared<TreeItem<std::string>>("Controls");
                auto treeItem21 = std::make_shared<TreeItem<std::string>>("Button");
                auto treeItem22 = std::make_shared<TreeItem<std::string>>("CheckBox");
                treeItem2->getChildren().addAll(treeItem21, treeItem22);

                rootItem->getChildren().addAll(treeItem1, treeItem2);

                auto tree = std::make_shared<TreeView<std::string>>(rootItem);
                tree->getSelectionModel()->getSelectedItems().addListener([console](cnaui::collections::ObservableList<Item>::Change& c) {
                    if (c.next())
                    {
                        console("Tree View {\n"
                                "    Removed Items from selection: " + listText(c.getRemoved()) +
                                "\n    Added Items from selection: " + listText(c.getAddedSubList()) +
                                "\n}");
                    }
                });

                // We set show root to false. This will hide the root and only show it's children in the treeview.
                tree->setShowRoot(false);
                tree->setCellFactory([this](TreeView<std::string>&) -> std::shared_ptr<TreeCell<std::string>> { return std::make_shared<CellControlRenderer>(this->console_); });

                container.getChildren().add(tree);
            }

        private:
            Console console_;

            /// Render a control depending on the content of the cell
            /// Based on https://stackoverflow.com/questions/33360921/javafxhow-to-use-checkbox-and-button-in-treeview#33367482
            class CellControlRenderer final : public TreeCell<std::string>
            {
            public:
                explicit CellControlRenderer(Console console) : console_(std::move(console)) {}

            protected:
                void updateItem(const std::string& item, bool empty) override
                {
                    TreeCell<std::string>::updateItem(item, empty);

                    // If the cell is empty we don't show anything.
                    if (isEmpty())
                    {
                        setGraphic(nullptr);
                        setText("");
                    }
                    else
                    {
                        // We only show the custom cell if it is a leaf, meaning it has no children.
                        if (getTreeItem()->isLeaf() && equalsIgnoreCase(item, "button"))
                        {
                            auto button = std::make_shared<Button>(item);
                            setGraphic(button);
                            setText("");

                            button->setOnAction([console = console_] { console("Button in the treeview was clicked"); });
                        }
                        else if (getTreeItem()->isLeaf() && equalsIgnoreCase(item, "checkbox"))
                        {
                            auto checkBox = std::make_shared<CheckBox>(item);
                            setGraphic(checkBox);
                            setText("");

                            checkBox->setOnAction([console = console_, checkBox = checkBox.get()] {
                                console(std::string("The checkbox in the treeview changed to ") + (checkBox->isSelected() ? "true" : "false"));
                            });
                        }
                        else
                        {
                            // If this is the root we just display the text.
                            setGraphic(nullptr);
                            setText(item);
                        }
                    }
                }

            private:
                Console console_;
            };
        };
    }

    SamplePtr makeTreeViewDemo() { return std::make_shared<TreeViewDemo>(); }
}
