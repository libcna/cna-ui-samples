// SPDX-License-Identifier: BSD-3-Clause
// KeyEventApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/scenegraph/events/keyevent/KeyEventApp.java.
#include <memory>
#include <string>

#include <CNAUI/collections/FXCollections.hpp>
#include <CNAUI/scene/control/ListView.hpp>
#include <CNAUI/scene/control/TextField.hpp>
#include <CNAUI/scene/input/InputEvents.hpp>
#include <CNAUI/scene/layout/VBox.hpp>

#include "../../Sample.hpp"

using namespace cnaui;
using namespace cnaui::scene;

namespace
{
    /// A sample that demonstrates various key events and their use. Type in the text box to view the triggered events:
    /// key pressed, key typed and key released. Pressing the Shift, Ctrl, and Alt keys also trigger events.
    class KeyEventApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            // create a console for logging key events
            auto console = std::make_shared<control::ListView<std::string>>(collections::FXCollections::observableArrayList<std::string>());
            // listen on console items and remove old ones when we get over 20 items
            auto& items = console->getItems();
            items.addListener([&items](collections::ObservableList<std::string>::Change& change) {
                while (change.next())
                    if (change.getList().size() > 20.0)
                        items.removeAt(0); // change.getList().remove(0) in Java: CNAUI's change gives the list to read
            });
            console->setPrefHeight(150);
            console->setMaxHeight(control::ListView<std::string>::USE_PREF_SIZE);
            // create text box for typing in
            auto textBox = std::make_shared<control::TextField>();
            textBox->setPromptText("Write here");
            textBox->setStyle("-fx-font-size: 34;");
            // add a key listeners
            textBox->setOnKeyPressed([console](input::KeyEvent& ke) { console->getItems().add("Key Pressed: " + ke.getText()); });
            textBox->setOnKeyReleased([console](input::KeyEvent& ke) { console->getItems().add("Key Released: " + ke.getText()); });
            textBox->setOnKeyTyped([console](input::KeyEvent& ke) {
                std::string text = "Key Typed: " + ke.getCharacter();
                if (ke.isAltDown())
                    text += " , alt down";
                if (ke.isControlDown())
                    text += " , ctrl down";
                if (ke.isMetaDown())
                    text += " , meta down";
                if (ke.isShiftDown())
                    text += " , shift down";
                console->getItems().add(text);
            });
            auto vb = std::make_shared<layout::VBox>(10);
            vb->getChildren().addAll(textBox, console);
            return vb;
        }
    };

    const ensemble::Registration registration("Scenegraph/Events", "KeyEvent", [] { return std::make_shared<KeyEventApp>(); });
}
