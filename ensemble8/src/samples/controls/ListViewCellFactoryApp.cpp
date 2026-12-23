// SPDX-License-Identifier: BSD-3-Clause
// ListViewCellFactoryApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/listview/listviewcellfactory/ListViewCellFactoryApp.java.
#include <cmath>
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/collections/FXCollections.hpp>
#include <CNAUI/scene/control/ListCell.hpp>
#include <CNAUI/scene/control/ListView.hpp>
#include <CNAUI/scene/control/SelectionMode.hpp>
#include <CNAUI/scene/paint/Color.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using cnaui::collections::FXCollections;

namespace
{
    /// MoneyFormatCell.java of the same sample. The cell is empty for no item, where Java tests for null.
    class MoneyFormatCell final : public ListCell<double>
    {
    public:
        void updateItem(const double& item, bool empty) override
        {
            ListCell<double>::updateItem(item, empty);

            if (empty)
            {
                setText("");
                return;
            }

            // format the number as if it were a monetary value using the
            // formatting relevant to the current locale. This would format
            // 43.68 as "$43.68", and -23.67 as "($23.67)"
            const double value = item;
            setText(format(value));
            setTextFill(value == 0 ? cnaui::scene::paint::Color::BLACK : value < 0 ? cnaui::scene::paint::Color::RED : cnaui::scene::paint::Color::GREEN);
        }

    private:
        /// DecimalFormat("\u00A4#,##0.00;(\u00A4#,##0.00)") of the locale en-US: C++ has no currency of a locale.
        static std::string format(double value)
        {
            const long long cents = std::llround(std::abs(value) * 100);
            std::string whole = std::to_string(cents / 100);
            for (int at = static_cast<int>(whole.size()) - 3; at > 0; at -= 3)
                whole.insert(static_cast<std::size_t>(at), ",");
            const std::string fraction = std::to_string(cents % 100);
            const std::string text = "$" + whole + "." + (fraction.size() < 2 ? "0" : "") + fraction;
            return value < 0 ? "(" + text + ")" : text;
        }
    };

    /// A simple implementation of the ListView control that uses a CellFactory to customize the ListView cell contents.
    /// Positive values in the list are green, and negative values are red and enclosed in parentheses. Zero values are black.
    class ListViewCellFactoryApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            const std::vector<double> data = {
                100.00, -12.34, 33.01, 71.00, 23000.00, -6.00, 0, 42223.00, -12.05,
                500.00, 430000.00, 1.00, -4.00, 1922.01, -90.00, 11111.00,
                3901349.00, 12.00, -1.00, -2.00, 15.00, 47.50, 12.11
            };
            auto numbers = FXCollections::observableArrayList<double>(data);
            auto listView = std::make_shared<ListView<double>>(numbers);
            listView->getSelectionModel()->setSelectionMode(SelectionMode::MULTIPLE);
            listView->setCellFactory([](ListView<double>&) -> std::shared_ptr<ListCell<double>> { return std::make_shared<MoneyFormatCell>(); });
            return listView;
        }
    };

    const ensemble::Registration registration("Controls/Listview", "ListViewCellFactory", [] { return std::make_shared<ListViewCellFactoryApp>(); });
}
