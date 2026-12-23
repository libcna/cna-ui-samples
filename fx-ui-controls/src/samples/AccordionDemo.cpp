// SPDX-License-Identifier: MIT
// AccordionDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <optional>

#include <CNAUI/scene/control/Accordion.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/CheckBox.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/control/RadioButton.hpp>
#include <CNAUI/scene/control/Separator.hpp>
#include <CNAUI/scene/control/TitledPane.hpp>
#include <CNAUI/scene/control/ToggleGroup.hpp>
#include <CNAUI/scene/layout/Background.hpp>
#include <CNAUI/scene/layout/HBox.hpp>
#include <CNAUI/scene/layout/VBox.hpp>
#include <CNAUI/scene/paint/Color.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using cnaui::scene::paint::Color;

namespace samples
{
    namespace
    {
        class AccordionDemo final : public Sample
        {
        public:
            AccordionDemo() : Sample("Accordion") {}

            // Construct the demo screen
            void buildDemo(Pane& container, Console) override
            {
                t1 = std::make_shared<TitledPane>("TitledPane 1", std::make_shared<Button>("Button 1"));
                t2 = std::make_shared<TitledPane>("TitledPane 2", std::make_shared<Button>("Button 2"));
                t3 = std::make_shared<TitledPane>("TitledPane 3", std::make_shared<Button>("Button 3"));

                accordion = std::make_shared<Accordion>();
                accordion->getPanes().addAll(t1, t2, t3);

                container.getChildren().addAll(accordion);
            }

            // Add the control panel
            std::optional<cnaui::scene::NodePtr> buildControlPanel() override
            {
                // Create animation checkbox
                auto animatedCheckBox = std::make_shared<CheckBox>();
                animatedCheckBox->setSelected(true);

                t1->animatedProperty().bind(animatedCheckBox->selectedProperty());
                t2->animatedProperty().bind(animatedCheckBox->selectedProperty());
                t3->animatedProperty().bind(animatedCheckBox->selectedProperty());

                // Create radiobuttons
                auto rbNone = std::make_shared<RadioButton>();
                rbNone->setSelected(true);

                auto rb1 = std::make_shared<RadioButton>();
                auto rb2 = std::make_shared<RadioButton>();
                auto rb3 = std::make_shared<RadioButton>();

                // Create a toggle group and add all the radio buttons to it
                group = std::make_shared<ToggleGroup>();
                group->getToggles().addAll(rbNone.get(), rb1.get(), rb2.get(), rb3.get());

                group->selectedToggleProperty().addListener([this, rb1 = rb1.get(), rb2 = rb2.get(), rb3 = rb3.get()](const cnaui::beans::Observable&) {
                    t1->setBorder(Border::EMPTY);
                    t2->setBorder(Border::EMPTY);
                    t3->setBorder(Border::EMPTY);

                    if (rb1->isSelected())
                    {
                        t1->setBorder(Border(BorderStroke(Color::GREEN, BorderStrokeStyle::SOLID, CornerRadii(10), BorderWidths(3))));
                        accordion->setExpandedPane(t1);
                    }
                    else if (rb2->isSelected())
                    {
                        t2->setBorder(Border(BorderStroke(Color::RED, BorderStrokeStyle::DASHED, CornerRadii(0), BorderWidths(1))));
                        accordion->setExpandedPane(t2);
                    }
                    else if (rb3->isSelected())
                    {
                        t3->setBorder(Border(BorderStroke(Color::BLUE, BorderStrokeStyle::DOTTED, CornerRadii(0), BorderWidths(5))));
                        accordion->setExpandedPane(t3);
                    }
                });

                auto vBox = std::make_shared<VBox>(10,
                        std::make_shared<HBox>(10, animatedCheckBox, std::make_shared<Label>("Animated")),
                        std::make_shared<Separator>(),
                        std::make_shared<Label>("Highlight"),
                        std::make_shared<HBox>(10, rbNone, std::make_shared<Label>("None")),
                        std::make_shared<HBox>(10, rb1, std::make_shared<Label>("Accordion 1")),
                        std::make_shared<HBox>(10, rb2, std::make_shared<Label>("Accordion 2")),
                        std::make_shared<HBox>(10, rb3, std::make_shared<Label>("Accordion 3"))
                );
                return vBox;
            }

        private:
            // Define the panes so we can use them later to change
            std::shared_ptr<TitledPane> t1, t2, t3;
            std::shared_ptr<Accordion> accordion;
            // In Java the group is kept alive by its toggles; here the sample keeps it.
            std::shared_ptr<ToggleGroup> group;
        };
    }

    SamplePtr makeAccordionDemo() { return std::make_shared<AccordionDemo>(); }
}
