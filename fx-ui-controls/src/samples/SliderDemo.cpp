// SPDX-License-Identifier: MIT
// SliderDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <string>

#include <CNAUI/scene/control/Slider.hpp>

#include "../Samples.hpp"
#include "../Utils.hpp"

using namespace cnaui::scene::control;

namespace samples
{
    namespace
    {
        class SliderDemo final : public Sample
        {
        public:
            SliderDemo() : Sample("Slider") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                auto slider = std::make_shared<Slider>(0.0f, 1.0f, 0.5f);
                slider->valueProperty().addListener([console](const auto&, double, double newValue) { console("Slider value is " + Utils::text(newValue)); });
                container.getChildren().add(slider);
            }
        };
    }

    SamplePtr makeSliderDemo() { return std::make_shared<SliderDemo>(); }
}
