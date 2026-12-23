// SPDX-License-Identifier: MIT
// SeparatorDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <string>

#include <CNAUI/scene/control/Separator.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;

namespace samples
{
    namespace
    {
        class SeparatorDemo final : public Sample
        {
        public:
            SeparatorDemo() : Sample("Separator") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console) override
            {
                auto separator = std::make_shared<Separator>();
                container.getChildren().add(separator);
            }
        };
    }

    SamplePtr makeSeparatorDemo() { return std::make_shared<SeparatorDemo>(); }
}
