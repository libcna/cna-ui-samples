// SPDX-License-Identifier: BSD-3-Clause
// HorizontalListViewApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/listview/horizontallistview/HorizontalListViewApp.java.
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/collections/FXCollections.hpp>
#include <CNAUI/geometry/Orientation.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/control/ListView.hpp>
#include <CNAUI/scene/layout/Region.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using cnaui::collections::FXCollections;

namespace
{
    /// A sample showing an implementation of the ListView control, in which a list of items is displayed in a horizontal row.
    /// ListView is a powerful multi-row control, in which each of a virtually unlimited number of horizontal or vertical rows
    /// is defined as a cell. The control also supports dynamically variable non-homogenous row heights.
    class HorizontalListViewApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            std::shared_ptr<Label> rows[10];
            for (int i = 0; i < 10; i++)
            {
                if (i == 2)
                    // A different row
                    rows[i] = std::make_shared<Label>("Long Row " + std::to_string(i + 1));
                else
                    rows[i] = std::make_shared<Label>("Row " + std::to_string(i + 1));
                rows[i]->setMinSize(Region::USE_PREF_SIZE, Region::USE_PREF_SIZE);
            }

            auto horizontalListView = std::make_shared<ListView<NodePtr>>(); // a raw ListView in Java, of nodes
            horizontalListView->setOrientation(cnaui::geometry::Orientation::HORIZONTAL);
            horizontalListView->setItems(FXCollections::observableArrayList<NodePtr>(
                    rows[0], rows[1], rows[2], rows[3], rows[4], rows[5],
                    rows[6], rows[7], rows[8], rows[9]));
            return horizontalListView;
        }
    };

    const ensemble::Registration registration("Controls/Listview", "HorizontalListView", [] { return std::make_shared<HorizontalListViewApp>(); });
}
