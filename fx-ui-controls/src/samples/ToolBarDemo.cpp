// SPDX-License-Identifier: MIT
// ToolBarDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <optional>
#include <string>

#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/Separator.hpp>
#include <CNAUI/scene/control/ToolBar.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;


namespace samples
{
    namespace
    {
        class ToolBarDemo final : public Sample
        {
        public:
            ToolBarDemo() : Sample("ToolBar") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console) override
            {
                auto toolBar = std::make_shared<ToolBar>();
                toolBar->getItems().addAll(
                    std::make_shared<Button>("New"),
                    std::make_shared<Button>("Open"),
                    std::make_shared<Button>("Save"),
                    std::make_shared<Separator>(),
                    std::make_shared<Button>("Clean"),
                    std::make_shared<Button>("Compile"),
                    std::make_shared<Button>("Run"),
                    std::make_shared<Separator>(),
                    std::make_shared<Button>("Debug"),
                    std::make_shared<Button>("Profile")
                );
                container.getChildren().add(toolBar);
            }
        };
    }

    SamplePtr makeToolBarDemo() { return std::make_shared<ToolBarDemo>(); }
}
