// SPDX-License-Identifier: BSD-3-Clause
// TreeViewApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/treeview/TreeViewApp.java.
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/scene/control/TreeItem.hpp>
#include <CNAUI/scene/control/TreeView.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;

namespace
{
    /// An implementation of the TreeView control displaying an expandable tree root node.
    class TreeViewApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto treeRoot = std::make_shared<TreeItem<std::string>>("Root node");
            treeRoot->getChildren().addAll(
                    std::make_shared<TreeItem<std::string>>("Child Node 1"),
                    std::make_shared<TreeItem<std::string>>("Child Node 2"),
                    std::make_shared<TreeItem<std::string>>("Child Node 3"));

            treeRoot->getChildren().get(2)->getChildren().addAll(
                    std::make_shared<TreeItem<std::string>>("Child Node 4"),
                    std::make_shared<TreeItem<std::string>>("Child Node 5"),
                    std::make_shared<TreeItem<std::string>>("Child Node 6"),
                    std::make_shared<TreeItem<std::string>>("Child Node 7"),
                    std::make_shared<TreeItem<std::string>>("Child Node 8"));

            auto treeView = std::make_shared<TreeView<std::string>>(); // a raw TreeView in Java
            treeView->setShowRoot(true);
            treeView->setRoot(treeRoot);
            treeRoot->setExpanded(true);
            return treeView;
        }
    };

    const ensemble::Registration registration("Controls", "TreeView", [] { return std::make_shared<TreeViewApp>(); });
}
