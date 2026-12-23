// SPDX-License-Identifier: MIT
// ScrollPaneDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <optional>
#include <string>

#include <CNAUI/scene/control/ScrollPane.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/paint/Paint.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>

#include "../Samples.hpp"
#include "../Utils.hpp"

using namespace cnaui::scene::control;
using namespace cnaui::scene::paint;
using cnaui::scene::shape::Rectangle;

namespace samples
{
    namespace
    {
        class ScrollPaneDemo final : public Sample
        {
        public:
            ScrollPaneDemo() : Sample("ScrollPane") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                const std::vector<Stop> stops{Stop(0, Color::BLACK), Stop(1, Color::RED)};
                const LinearGradient gradient(0, 0, 1500, 1000, false, CycleMethod::NO_CYCLE, stops);
                auto rect = std::make_shared<Rectangle>(2000, 2000, gradient);
                auto scrollPane = std::make_shared<ScrollPane>();
                scrollPane->setPrefSize(120, 120);
                scrollPane->setContent(rect);
                const auto o = [console, scrollPane = scrollPane.get()](const auto&, double, double) {
                    console("x / y values are: (" + Utils::text(scrollPane->getHvalue()) + ", " + Utils::text(scrollPane->getVvalue()) + ")");
                };
                scrollPane->hvalueProperty().addListener(o);
                scrollPane->vvalueProperty().addListener(o);
                container.getChildren().add(scrollPane);
            }
        };
    }

    SamplePtr makeScrollPaneDemo() { return std::make_shared<ScrollPaneDemo>(); }
}
