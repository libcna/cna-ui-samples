// SPDX-License-Identifier: BSD-3-Clause
// SimpleListViewApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/listview/simplelistview/SimpleListViewApp.java.
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/collections/FXCollections.hpp>
#include <CNAUI/scene/control/ListView.hpp>
#include <CNAUI/scene/control/SelectionMode.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using cnaui::collections::FXCollections;

namespace
{
    /// A simple implementation of the ListView control, in which a list of items is displayed vertically.  ListView is a
    /// powerful multirow control, in which each of a virtually unlimited number of horizontal or vertical rows is defined as
    /// a cell. The control also supports dynamically variable nonhomogenous row heights.
    class SimpleListViewApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            const std::vector<std::string> strings = {
                "Row 1", "Row 2", "Long Row 3", "Row 4", "Row 5", "Row 6", "Row 7",
                "Row 8", "Row 9", "Row 10", "Row 11", "Row 12", "Row 13", "Row 14",
                "Row 15", "Row 16", "Row 17", "Row 18", "Row 19", "Row 20"
            };
            auto stringList = FXCollections::observableArrayList<std::string>(strings);
            auto listView = std::make_shared<ListView<std::string>>(stringList);
            listView->getSelectionModel()->setSelectionMode(SelectionMode::MULTIPLE);
            return listView;
        }
    };

    const ensemble::Registration registration("Controls/Listview", "Simple ListView", [] { return std::make_shared<SimpleListViewApp>(); });
}
