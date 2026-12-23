// SPDX-License-Identifier: MIT
// ColorPickerDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <string>

#include <CNAUI/scene/control/ColorPicker.hpp>
#include <CNAUI/scene/paint/Color.hpp>

#include "../Samples.hpp"
#include "../Utils.hpp"

using namespace cnaui::scene::control;
using cnaui::scene::paint::Color;

namespace samples
{
    namespace
    {
        class ColorPickerDemo final : public Sample
        {
        public:
            ColorPickerDemo() : Sample("ColorPicker") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                auto colorPicker = std::make_shared<ColorPicker>();
                colorPicker->setOnAction([console, colorPicker = colorPicker.get()] {
                    const Color c = colorPicker->getValue();
                    console("New Color's RGB = " + Utils::text(c.getRed()) + ", " + Utils::text(c.getGreen()) + ", " + Utils::text(c.getBlue()));
                });
                container.getChildren().add(colorPicker);
            }
        };
    }

    SamplePtr makeColorPickerDemo() { return std::make_shared<ColorPickerDemo>(); }
}
