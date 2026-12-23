// SPDX-License-Identifier: MIT
// ListViewDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <string>

#include <CNAUI/scene/control/ListView.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;

namespace samples
{
    namespace
    {
        class ListViewDemo final : public Sample
        {
        public:
            ListViewDemo() : Sample("ListView") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                // Create the ListView instance
                auto listView = std::make_shared<ListView<std::string>>();

                // Add items to ListView
                for (int i = 1; i < 100; ++i)
                    listView->getItems().add("Item " + std::to_string(i));

                // Display selected item in console
                listView->getSelectionModel()->selectedItemProperty().addListener([console](const auto&, const std::string&, const std::string& newValue) {
                    console(newValue);
                });
                container.getChildren().add(listView);
            }
        };
    }

    SamplePtr makeListViewDemo() { return std::make_shared<ListViewDemo>(); }
}
