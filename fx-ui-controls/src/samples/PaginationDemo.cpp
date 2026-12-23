// SPDX-License-Identifier: MIT
// PaginationDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <string>

#include <CNAUI/scene/control/Pagination.hpp>
#include <CNAUI/scene/control/Hyperlink.hpp>
#include <CNAUI/scene/layout/VBox.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;
using cnaui::scene::layout::VBox;

namespace samples
{
    namespace
    {
        class PaginationDemo final : public Sample
        {
        public:
            PaginationDemo() : Sample("Pagination") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                auto pagination = std::make_shared<Pagination>(10, 0);
                pagination->setPageFactory([console](int pageIndex) -> cnaui::scene::NodePtr {
                    auto box = std::make_shared<VBox>(5);
                    for (int i = 0; i < 10; i++)
                    {
                        const int linkNumber = pageIndex * 10 + i;
                        auto link = std::make_shared<Hyperlink>("Hyperlink #" + std::to_string(linkNumber));
                        link->setOnAction([console, linkNumber] { console("Hyperlink #" + std::to_string(linkNumber) + " clicked!"); });
                        box->getChildren().add(link);
                    }
                    return box;
                });
                container.getChildren().add(pagination);
            }
        };
    }

    SamplePtr makePaginationDemo() { return std::make_shared<PaginationDemo>(); }
}
