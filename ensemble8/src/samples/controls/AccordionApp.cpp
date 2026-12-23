// SPDX-License-Identifier: BSD-3-Clause
// AccordionApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/accordion/AccordionApp.java.
#include <memory>
#include <string>

#include <CNAUI/scene/control/Accordion.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/TitledPane.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>
#include <CNAUI/scene/text/Text.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;

namespace
{
    /// An example of an accordion control. You can use accordion controls to define individual panes and  display them one at
    /// a time.
    class AccordionApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto accordion = std::make_shared<Accordion>();
            accordion->getPanes().addAll(std::make_shared<TitledPane>("Control",
                                                                      std::make_shared<Button>("Press")),
                                         std::make_shared<TitledPane>("String",
                                                                      std::make_shared<cnaui::scene::text::Text>("Hello World.")),
                                         std::make_shared<TitledPane>("Shape",
                                                                      std::make_shared<cnaui::scene::shape::Rectangle>(120, 50,
                                                                                                                      cnaui::scene::paint::Color::RED)));
            accordion->setMinSize(100, 100);
            accordion->setPrefSize(100, 200);
            return accordion;
        }
    };

    const ensemble::Registration registration("Controls", "Accordion", [] { return std::make_shared<AccordionApp>(); });
}
