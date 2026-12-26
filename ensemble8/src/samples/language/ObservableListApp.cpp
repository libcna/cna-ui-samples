// SPDX-License-Identifier: BSD-3-Clause
// ObservableListApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/language/observablelist/ObservableListApp.java.
#include <cmath>
#include <memory>
#include <random>
#include <string>
#include <vector>

#include <CNAUI/collections/FXCollections.hpp>
#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/geometry/VPos.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/layout/VBox.hpp>
#include <CNAUI/scene/text/Text.hpp>

#include "../../Sample.hpp"

using namespace cnaui;
using namespace cnaui::scene;

namespace
{
    /// A sample that demonstrates the ObservableList interface, which extends the java.util.List interface. Click the
    /// button to change an integer to a new random number in a random position in the list. Once you add a listener,
    /// the index of the changed number is displayed to the left of the list.
    class ObservableListApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            // create some list with integers
            std::vector<int> listData;
            for (int i = 1; i < 10; i++)
                listData.push_back(i);
            // create observable list from this list of integers by static method of FXCollections class
            list = collections::FXCollections::observableList<int>(listData);
            // create text for showing observable list content
            auto textList = std::make_shared<text::Text>(0, 0, list->toString());
            textList->setStyle("-fx-font-size: 16;");
            textList->setTextOrigin(geometry::VPos::TOP);
            textList->setTextAlignment(text::TextAlignment::CENTER);
            // create text field for showing message
            textMessage = std::make_shared<text::Text>(0, 0, "Add a listener");
            textMessage->setStyle("-fx-font-size: 16;");
            textMessage->setTextOrigin(geometry::VPos::TOP);
            textMessage->setTextAlignment(text::TextAlignment::CENTER);
            // create button adding random integer to random position in list
            auto buttonAddNumber = std::make_shared<control::Button>("Replace random integer");
            buttonAddNumber->setPrefSize(190, 45);
            buttonAddNumber->setOnAction([this, textList] {
                const int randomIndex = static_cast<int>(std::round(random() * (list->size() - 1)));
                const int randomNumber = static_cast<int>(std::round(random() * 10));
                list->set(randomIndex, randomNumber);
                // actualise content of the text to see the result
                textList->setText(list->toString());
            });
            // create button for adding listener
            auto buttonAdd = std::make_shared<control::Button>("Add list listener");
            buttonAdd->setPrefSize(190, 45);
            buttonAdd->setOnAction([this] {
                listeners.push_back(list->addListener([this](collections::ObservableList<int>::Change& c) {
                    while (c.next())
                        textMessage->setText("replacement on index " + std::to_string(c.getFrom()));
                }));
                textMessage->setText("listener added");
            });
            // create a button for removing the listener
            auto buttonRemove = std::make_shared<control::Button>("Remove list listener");
            buttonRemove->setPrefSize(190, 45);
            buttonRemove->setOnAction([this] {
                // remove the listener: one of the times it was added, as Java removes one of them
                if (!listeners.empty())
                {
                    list->removeListener(listeners.back());
                    listeners.pop_back();
                }
                textMessage->setText("listener removed");
            });
            auto vBoxTop = std::make_shared<layout::VBox>(10);
            vBoxTop->setAlignment(geometry::Pos::CENTER);
            auto vBoxBottom = std::make_shared<layout::VBox>();
            vBoxBottom->setAlignment(geometry::Pos::CENTER);
            vBoxBottom->setSpacing(10);
            auto outerVBox = std::make_shared<layout::VBox>(10);
            outerVBox->setAlignment(geometry::Pos::CENTER);
            vBoxTop->getChildren().addAll(textMessage, buttonAdd, buttonRemove);
            vBoxBottom->getChildren().addAll(buttonAddNumber, textList);
            outerVBox->getChildren().addAll(vBoxTop, vBoxBottom);
            return outerVBox;
        }

    private:
        std::shared_ptr<collections::ObservableList<int>> list;
        std::shared_ptr<text::Text> textMessage;
        std::vector<util::Subscription> listeners; ///< the ListChangeListener of the original, once for each time it was added
        std::mt19937 engine{std::random_device{}()};

        double random() { return std::uniform_real_distribution<double>(0, 1)(engine); } // Math.random()
    };

    const ensemble::Registration registration("Language", "ObservableList", [] { return std::make_shared<ObservableListApp>(); });
}
