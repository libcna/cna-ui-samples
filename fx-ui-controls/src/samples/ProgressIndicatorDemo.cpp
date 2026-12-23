// SPDX-License-Identifier: MIT
// ProgressIndicatorDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <limits>
#include <memory>
#include <optional>

#include <CNAUI/scene/control/CheckBox.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/control/ProgressIndicator.hpp>
#include <CNAUI/scene/control/Slider.hpp>
#include <CNAUI/scene/layout/VBox.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;
using cnaui::scene::layout::VBox;

namespace samples
{
    namespace
    {
        class ProgressIndicatorDemo final : public Sample
        {
        public:
            ProgressIndicatorDemo() : Sample("ProgressIndicator") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console) override
            {
                progressIndicator->setMaxSize(std::numeric_limits<double>::max(), std::numeric_limits<double>::max());
                container.getChildren().addAll(progressIndicator);
            }

            std::optional<cnaui::scene::NodePtr> buildControlPanel() override
            {
                auto indeterminateCheckBox = std::make_shared<CheckBox>();
                indeterminateCheckBox->setSelected(true);

                auto progressSlider = std::make_shared<Slider>(0.0f, 1.0f, 0.5f);
                progressSlider->disableProperty().bind(indeterminateCheckBox->selectedProperty());

                indeterminateCheckBox->selectedProperty().addListener(
                    [this, indeterminateCheckBox = indeterminateCheckBox.get(), progressSlider = progressSlider.get()](const cnaui::beans::Observable&) {
                        if (indeterminateCheckBox->isSelected())
                        {
                            progressIndicator->progressProperty().unbind();
                            progressIndicator->setProgress(-1);
                        }
                        else
                        {
                            progressIndicator->progressProperty().bind(progressSlider->valueProperty());
                        }
                    });

                auto vBox = std::make_shared<VBox>(10,
                        std::make_shared<Label>("Indeterminate:"),
                        indeterminateCheckBox,
                        std::make_shared<Label>("Progress:"),
                        progressSlider);
                return vBox;
            }

        private:
            // No initial value of the ProgressIndicator is set, so will have an indeterminate indicator
            const std::shared_ptr<ProgressIndicator> progressIndicator = std::make_shared<ProgressIndicator>();
        };
    }

    SamplePtr makeProgressIndicatorDemo() { return std::make_shared<ProgressIndicatorDemo>(); }
}
