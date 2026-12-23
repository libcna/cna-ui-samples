// SPDX-License-Identifier: MIT
// DemoApp.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../LICENSE), ported to CNAUI. The
// statements are in the order of the original, so that the two files can be read next to each other.
#include <algorithm>
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/application/Application.hpp>
#include <CNAUI/geometry/Insets.hpp>
#include <CNAUI/scene/Scene.hpp>
#include <CNAUI/scene/control/ListCell.hpp>
#include <CNAUI/scene/control/ListView.hpp>
#include <CNAUI/scene/control/TextArea.hpp>
#include <CNAUI/scene/layout/GridPane.hpp>
#include <CNAUI/scene/layout/Priority.hpp>
#include <CNAUI/scene/layout/StackPane.hpp>
#include <CNAUI/stage/Stage.hpp>

#include "Samples.hpp"

using namespace cnaui;
using namespace cnaui::scene::control;
using cnaui::geometry::Insets;
using cnaui::scene::layout::GridPane;
using cnaui::scene::layout::Priority;
using cnaui::scene::layout::StackPane;
using samples::SamplePtr;

namespace samples
{
    std::vector<SamplePtr> allSamples()
    {
        return {makeAccordionDemo(), makeButtonBarDemo(), makeButtonDemo(), makeCheckBoxDemo(), makeChoiceBoxDemo(), makeColorPickerDemo(), makeComboBoxDemo(), makeContextMenuDemo(), makeDatePickerDemo(), makeDialogsDemo(), makeHTMLEditorDemo(), makeHyperlinkDemo(), makeListViewDemo(), makeMenuBarDemo(), makeMenuButtonDemo(), makePaginationDemo(), makePasswordFieldDemo(), makeProgressBarDemo(), makeProgressIndicatorDemo(), makeRadioButtonDemo(), makeScrollBarDemo(), makeScrollPaneDemo(), makeSeparatorDemo(), makeSliderDemo(), makeSpinnerDemo(), makeSplitMenuButtonDemo(), makeSplitPaneDemo(), makeTabPaneDemo(), makeTableViewDemo(), makeTextAreaDemo(), makeTextFieldDemo(), makeTitledPaneDemo(), makeToggleButtonDemo(), makeToolBarDemo(), makeToolTipDemo(), makeTreeTableViewDemo(), makeTreeViewDemo()};
    }
}

class DemoApp : public application::Application
{
    std::vector<SamplePtr> samples;

public:
    void start(stage::Stage& primaryStage) override
    {
        samples = samples::allSamples();
        std::ranges::sort(samples, [](const SamplePtr& a, const SamplePtr& b) { return a->getName() < b->getName(); });

        // simple UI to show demos - listview on left, demo area in center (with optional control panel area), console output at bottom
        auto demoPane = std::make_shared<StackPane>();
        demoPane->getStyleClass().add("demo-pane");

        auto controlPane = std::make_shared<StackPane>();
        controlPane->getStyleClass().addAll("control-pane");
        controlPane->setManaged(false);

        auto console = std::make_shared<TextArea>();
        console->setPrefRowCount(10);
        console->getStyleClass().add("console");

        auto samplesList = std::make_shared<ListView<SamplePtr>>();
        samplesList->getStyleClass().add("samples-list");
        samplesList->getItems().addAll(samples);
        // An anonymous ListCell in Java.
        class SampleCell final : public ListCell<SamplePtr>
        {
        protected:
            void updateItem(const SamplePtr& item, bool empty) override
            {
                ListCell<SamplePtr>::updateItem(item, empty);
                if (empty)
                    setText("");
                else
                    setText(item->getName());
            }
        };
        samplesList->setCellFactory([](ListView<SamplePtr>&) -> std::shared_ptr<ListCell<SamplePtr>> { return std::make_shared<SampleCell>(); });
        samplesList->getSelectionModel()->selectedItemProperty().addListener(
            [demoPane = demoPane.get(), controlPane = controlPane.get(), console = console.get()](const auto&, const SamplePtr&, const SamplePtr& newSample) {
                if (!newSample) // Java would throw here; nothing is selected any more
                    return;
                // when selection changes, update the demo area
                demoPane->getChildren().clear();
                newSample->buildDemo(*demoPane, [console](const std::string& str) { console->setText(str + "\r\n" + console->getText()); });

                controlPane->getChildren().clear();
                if (auto panel = newSample->buildControlPanel())
                    controlPane->getChildren().add(*panel);

                // show control pane?
                const bool showControlPane = !controlPane->getChildren().isEmpty();
                controlPane->setManaged(showControlPane);
                controlPane->setVisible(showControlPane);

                console->clear();
            });

        auto gridPane = std::make_shared<GridPane>();
        gridPane->add(samplesList, 0, 0, 1, 2);
        gridPane->add(demoPane, 1, 0, 1, 1);
        gridPane->add(controlPane, 2, 0, 1, 1);
        gridPane->add(console, 1, 1, 2, 1);

        GridPane::setVgrow(demoPane, Priority::ALWAYS);
        GridPane::setHgrow(demoPane, Priority::ALWAYS);
        GridPane::setHgrow(console, Priority::ALWAYS);

        GridPane::setMargin(samplesList, Insets(10));
        GridPane::setMargin(demoPane, Insets(10, 10, 0, 0));
        GridPane::setMargin(controlPane, Insets(10, 10, 0, 0));
        GridPane::setMargin(console, Insets(10, 10, 10, 0));

        auto scene = std::make_shared<scene::Scene>(gridPane, 1400, 900);
        scene->getStylesheets().add(std::string(FX_UI_CONTROLS_RESOURCES) + "/ch3styles.css"); // in place of getResource()
        primaryStage.setScene(scene);
        primaryStage.setTitle("Chapter 3 UI Controls Samples");
        primaryStage.show();
    }
};

int main(int argc, char** argv) { return application::Application::launch<DemoApp>(argc, argv); }
