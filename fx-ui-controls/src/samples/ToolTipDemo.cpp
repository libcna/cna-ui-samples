// SPDX-License-Identifier: MIT
// ToolTipDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
#include <memory>
#include <optional>

#include <CNAUI/geometry/HPos.hpp>
#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/control/Spinner.hpp>
#include <CNAUI/scene/control/ToggleButton.hpp>
#include <CNAUI/scene/control/Tooltip.hpp>
#include <CNAUI/scene/layout/GridPane.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Circle.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>
#include <CNAUI/scene/text/Text.hpp>
#include <CNAUI/util/Duration.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;
using cnaui::geometry::HPos;
using cnaui::geometry::Pos;
using cnaui::scene::layout::GridPane;
using cnaui::scene::paint::Color;
using cnaui::scene::shape::Circle;
using cnaui::scene::shape::Rectangle;
using cnaui::scene::text::Text;
using cnaui::util::Duration;

namespace samples
{
    namespace
    {
        class ToolTipDemo final : public Sample
        {
        public:
            ToolTipDemo() : Sample("ToolTip") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console) override
            {
                installToolTips();
                layoutDemo(rectangle, hoverButton, circle, container);
            }

            std::optional<cnaui::scene::NodePtr> buildControlPanel() override
            {
                auto installToggle = std::make_shared<ToggleButton>("Install/Uninstall");
                installToggle->setSelected(true);
                installToggle->setOnAction([this, installToggle = installToggle.get()] {
                    if (installToggle->isSelected())
                        installToolTips();
                    else
                        uninstallTooltips();
                });

                auto showDelaySpinner = std::make_shared<Spinner<int>>(0, 10'000, 1000, 500);
                showDelaySpinner->valueProperty().addListener([this](const auto&, int, int showDelay) { setShowDelay(showDelay); });
                auto showDelayLabel = std::make_shared<Label>("Showing Delay :");

                auto hideDelaySpinner = std::make_shared<Spinner<int>>(0, 10'000, 200, 500);
                hideDelaySpinner->valueProperty().addListener([this](const auto&, int, int hideDelay) { setHideDelay(hideDelay); });
                auto hideDelayLabel = std::make_shared<Label>("Hiding Delay :");

                auto showDurationSpinner = std::make_shared<Spinner<int>>(0, 10'000, 5000, 500);
                showDurationSpinner->valueProperty().addListener([this](const auto&, int, int showDuration) { setshowDuration(showDuration); });
                auto showDurationLabel = std::make_shared<Label>("Duration :");

                return layoutControlPanel(installToggle, showDelaySpinner, showDelayLabel, hideDelaySpinner, hideDelayLabel, showDurationSpinner, showDurationLabel);
            }

        private:
            const std::shared_ptr<Rectangle> rectangle = std::make_shared<Rectangle>(120, 120, Color::RED);
            const std::shared_ptr<Tooltip> rectangleTooltip = std::make_shared<Tooltip>("A Red Square (size : 120px)");
            const std::shared_ptr<Button> hoverButton = std::make_shared<Button>("Hover over me");
            const std::shared_ptr<Tooltip> buttonTootlip = std::make_shared<Tooltip>("A button \n" "Tooltip on control can be added with a convenient method");
            const std::shared_ptr<Circle> circle = std::make_shared<Circle>(50, Color::BLUE);
            const std::shared_ptr<Tooltip> circleTooltip = std::make_shared<Tooltip>("A Blue Circle (radius : 50px)");

            static void layoutDemo(const std::shared_ptr<Rectangle>& rectangle, const std::shared_ptr<Button>& hoverButton, const std::shared_ptr<Circle>& circle,
                                   cnaui::scene::layout::Pane& container)
            {
                auto instructionText = std::make_shared<Text>("Hover over nodes");
                instructionText->setStyle("-fx-font-size: 18;");
                GridPane::setHalignment(instructionText, HPos::CENTER);

                auto gridPane = std::make_shared<GridPane>();
                gridPane->setAlignment(Pos::CENTER);
                gridPane->setStyle("-fx-hgap: 3em; -fx-vgap: 3em");
                gridPane->add(instructionText, 0, 0, 3, 1);
                gridPane->add(rectangle, 0, 1);
                gridPane->add(hoverButton, 1, 1);
                gridPane->add(circle, 2, 1);

                container.getChildren().add(gridPane);
            }

            static std::shared_ptr<GridPane> layoutControlPanel(const std::shared_ptr<ToggleButton>& installToggle, const std::shared_ptr<Spinner<int>>& showDelaySpinner,
                                                                const std::shared_ptr<Label>& showDelayLabel, const std::shared_ptr<Spinner<int>>& hideDelaySpinner,
                                                                const std::shared_ptr<Label>& hideDelayLabel, const std::shared_ptr<Spinner<int>>& showDurationSpinner,
                                                                const std::shared_ptr<Label>& showDurationLabel)
            {
                auto gridPane = std::make_shared<GridPane>();
                gridPane->add(installToggle, 0, 0);
                gridPane->add(showDelayLabel, 0, 1);
                gridPane->add(showDelaySpinner, 1, 1);
                gridPane->add(hideDelayLabel, 0, 2);
                gridPane->add(hideDelaySpinner, 1, 2);
                gridPane->add(showDurationLabel, 0, 3);
                gridPane->add(showDurationSpinner, 1, 3);
                gridPane->setAlignment(Pos::TOP_CENTER);
                gridPane->setStyle("-fx-hgap: 1em; -fx-vgap: 1em");
                return gridPane;
            }

            void setShowDelay(int showDelay)
            {
                const Duration duration(showDelay);
                rectangleTooltip->setShowDelay(duration);
                buttonTootlip->setShowDelay(duration);
                circleTooltip->setShowDelay(duration);
            }

            void setHideDelay(int hideDelay)
            {
                const Duration duration(hideDelay);
                rectangleTooltip->setHideDelay(duration);
                buttonTootlip->setHideDelay(duration);
                circleTooltip->setHideDelay(duration);
            }

            void setshowDuration(int showDuration)
            {
                const Duration duration(showDuration);
                rectangleTooltip->setShowDuration(duration);
                buttonTootlip->setShowDuration(duration);
                circleTooltip->setShowDuration(duration);
            }

            void installToolTips()
            {
                Tooltip::install(*rectangle, rectangleTooltip);
                hoverButton->setTooltip(buttonTootlip);
                Tooltip::install(*circle, circleTooltip);
            }

            void uninstallTooltips()
            {
                Tooltip::uninstall(*rectangle, rectangleTooltip);
                hoverButton->setTooltip(nullptr);
                Tooltip::uninstall(*circle, circleTooltip);
            }
        };
    }

    SamplePtr makeToolTipDemo() { return std::make_shared<ToolTipDemo>(); }
}
