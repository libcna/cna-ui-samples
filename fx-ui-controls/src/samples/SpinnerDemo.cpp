// SPDX-License-Identifier: MIT
// SpinnerDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
// Java uses one raw Spinner and gives it value factories of Integer, Double and String in turn. A Spinner of C++ has the
// type of its values, so there are three spinners here, and the one whose factory is chosen is shown.
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <CNAUI/collections/FXCollections.hpp>
#include <CNAUI/geometry/Insets.hpp>
#include <CNAUI/geometry/NodeOrientation.hpp>
#include <CNAUI/scene/control/CheckBox.hpp>
#include <CNAUI/scene/control/ComboBox.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/control/Spinner.hpp>
#include <CNAUI/scene/control/SpinnerValueFactory.hpp>
#include <CNAUI/scene/control/TextField.hpp>
#include <CNAUI/scene/layout/GridPane.hpp>
#include <CNAUI/scene/layout/StackPane.hpp>

#include "../Samples.hpp"
#include "../Utils.hpp"

using namespace cnaui::scene::control;
using cnaui::collections::FXCollections;
using cnaui::geometry::Insets;
using cnaui::geometry::NodeOrientation;
using cnaui::scene::layout::GridPane;
using cnaui::scene::layout::StackPane;

namespace samples
{
    namespace
    {
        std::string valueText(int value) { return std::to_string(value); }
        std::string valueText(double value) { return Utils::text(value); }
        std::string valueText(const std::string& value) { return value; }

        class SpinnerDemo final : public Sample
        {
        public:
            SpinnerDemo() : Sample("Spinner") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console) override
            {
                spinner = std::make_shared<StackPane>();

                // debug output to console
                watch(*integers);
                watch(*doubles);
                watch(*texts);

                // add spinner to table
                container.getChildren().add(spinner);
            }

            std::optional<cnaui::scene::NodePtr> buildControlPanel() override
            {
                // this lets us switch between the spinner value factories
                auto spinnerValueFactoryOptions =
                        std::make_shared<ComboBox<std::string>>(FXCollections::observableArrayList<std::string>("Integer", "Double", "List<String>"));
                spinnerValueFactoryOptions->getSelectionModel()->selectedItemProperty().addListener([this](const auto&, const std::string&, const std::string& newValue) {
                    if (newValue.empty())
                        return;
                    if (newValue == "List<String>")
                    {
                        auto items = FXCollections::observableArrayList<std::string>("Jonathan", "Julia", "Henry", "Pippa");
                        texts->setValueFactory(std::make_shared<ListSpinnerValueFactory<std::string>>(items));
                        show(texts);
                    }
                    else if (newValue == "Double")
                    {
                        doubles->setValueFactory(std::make_shared<DoubleSpinnerValueFactory>(0.0, 1.0, 0.5, 0.05));
                        show(doubles);
                    }
                    else // default and "Integer"
                    {
                        integers->setValueFactory(std::make_shared<IntegerSpinnerValueFactory>(5, 10));
                        show(integers);
                    }
                });
                spinnerValueFactoryOptions->getSelectionModel()->select(0);

                auto spinnerStyleClassOptions =
                        std::make_shared<ComboBox<std::string>>(FXCollections::observableArrayList<std::string>(
                                "Default (Arrows on right (Vertical))",
                                "Arrows on right (Horizontal)",
                                "Arrows on left (Vertical)",
                                "Arrows on left (Horizontal)",
                                "Split (Vertical)",
                                "Split (Horizontal)"));
                spinnerStyleClassOptions->getSelectionModel()->selectedItemProperty().addListener([this](const auto&, const std::string&, const std::string& newValue) {
                    for (Control* each : all())
                    {
                        each->getStyleClass().removeAll(
                                Spinner<int>::STYLE_CLASS_ARROWS_ON_RIGHT_HORIZONTAL,
                                Spinner<int>::STYLE_CLASS_ARROWS_ON_LEFT_VERTICAL,
                                Spinner<int>::STYLE_CLASS_ARROWS_ON_LEFT_HORIZONTAL,
                                Spinner<int>::STYLE_CLASS_SPLIT_ARROWS_VERTICAL,
                                Spinner<int>::STYLE_CLASS_SPLIT_ARROWS_HORIZONTAL);
                        if (newValue == "Arrows on right (Horizontal)")
                            each->getStyleClass().add(Spinner<int>::STYLE_CLASS_ARROWS_ON_RIGHT_HORIZONTAL);
                        else if (newValue == "Arrows on left (Vertical)")
                            each->getStyleClass().add(Spinner<int>::STYLE_CLASS_ARROWS_ON_LEFT_VERTICAL);
                        else if (newValue == "Arrows on left (Horizontal)")
                            each->getStyleClass().add(Spinner<int>::STYLE_CLASS_ARROWS_ON_LEFT_HORIZONTAL);
                        else if (newValue == "Split (Vertical)")
                            each->getStyleClass().add(Spinner<int>::STYLE_CLASS_SPLIT_ARROWS_VERTICAL);
                        else if (newValue == "Split (Horizontal)")
                            each->getStyleClass().add(Spinner<int>::STYLE_CLASS_SPLIT_ARROWS_HORIZONTAL);
                    }
                });
                spinnerStyleClassOptions->getSelectionModel()->select(0);

                auto wrapAroundCheckBox = std::make_shared<CheckBox>();
                wrapAroundCheckBox->selectedProperty().addListener([this](const auto&, bool, bool newValue) {
                    integers->getValueFactory()->setWrapAround(newValue);
                    doubles->getValueFactory()->setWrapAround(newValue);
                    texts->getValueFactory()->setWrapAround(newValue);
                });

                auto editableCheckBox = std::make_shared<CheckBox>();
                integers->editableProperty().bind(editableCheckBox->selectedProperty());
                doubles->editableProperty().bind(editableCheckBox->selectedProperty());
                texts->editableProperty().bind(editableCheckBox->selectedProperty());

                auto rtlCheckBox = std::make_shared<CheckBox>();
                rtlCheckBox->selectedProperty().addListener([this](const auto&, bool, bool newValue) {
                    for (Control* each : all())
                        each->setNodeOrientation(newValue ? NodeOrientation::RIGHT_TO_LEFT : NodeOrientation::INHERIT);
                });

                auto grid = std::make_shared<GridPane>();
                grid->setHgap(10);
                grid->setVgap(10);
                grid->setPadding(Insets(10));

                int row = 0;

                grid->add(std::make_shared<Label>("Value Factory:"), 0, row);
                grid->add(spinnerValueFactoryOptions, 1, row++);

                grid->add(std::make_shared<Label>("Style Class:"), 0, row);
                grid->add(spinnerStyleClassOptions, 1, row++);

                grid->add(std::make_shared<Label>("Wrap around:"), 0, row);
                grid->add(wrapAroundCheckBox, 1, row++);

                grid->add(std::make_shared<Label>("Editable:"), 0, row);
                grid->add(editableCheckBox, 1, row++);

                grid->add(std::make_shared<Label>("Right-to-left:"), 0, row);
                grid->add(rtlCheckBox, 1, row++);

                return grid;
            }

        private:
            std::shared_ptr<StackPane> spinner; ///< where the spinner of the chosen type is
            const std::shared_ptr<Spinner<int>> integers = std::make_shared<Spinner<int>>();
            const std::shared_ptr<Spinner<double>> doubles = std::make_shared<Spinner<double>>();
            const std::shared_ptr<Spinner<std::string>> texts = std::make_shared<Spinner<std::string>>();

            [[nodiscard]] std::vector<Control*> all() const { return {integers.get(), doubles.get(), texts.get()}; }
            void show(const cnaui::scene::NodePtr& chosen)
            {
                if (spinner)
                    spinner->getChildren().setAll(chosen);
            }
            template <typename T>
            static void watch(Spinner<T>& spinner)
            {
                spinner.valueProperty().addListener([](const auto&, const T& oldValue, const T& newValue) {
                    std::cout << "value changed: '" << valueText(oldValue) << "' -> '" << valueText(newValue) << "'\n";
                });
                spinner.getEditor()->textProperty().addListener([](const auto&, const std::string& oldValue, const std::string& newValue) {
                    std::cout << "text changed: '" << oldValue << "' -> '" << newValue << "'\n";
                });
            }
        };
    }

    SamplePtr makeSpinnerDemo() { return std::make_shared<SpinnerDemo>(); }
}
