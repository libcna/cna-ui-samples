// SPDX-License-Identifier: BSD-3-Clause
// ChangeListenerApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/language/changelistener/ChangeListenerApp.java.
#include <memory>
#include <vector>

#include <CNAUI/beans/Observable.hpp>
#include <CNAUI/geometry/Insets.hpp>
#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/geometry/VPos.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/effect/Effects.hpp>
#include <CNAUI/scene/layout/HBox.hpp>
#include <CNAUI/scene/layout/VBox.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>
#include <CNAUI/scene/text/Text.hpp>

#include "../../Sample.hpp"

using namespace cnaui;
using namespace cnaui::scene;

namespace
{
    /// A sample that demonstrates how to add or remove a change listener on a node (for example, a Rectangle node) for
    /// some property (for example, Rectangle.hover). Once you add a listener, the text field shows the hover property
    /// change.
    class ChangeListenerApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto outerHbox = std::make_shared<layout::HBox>();
            outerHbox->setAlignment(geometry::Pos::CENTER);
            auto vbox = std::make_shared<layout::VBox>(10);
            vbox->setPrefWidth(200);
            // create rectangle
            rect = std::make_shared<shape::Rectangle>(150, 0, 60, 60);
            rect->setFill(paint::Color::DODGERBLUE);
            rect->setEffect(std::make_shared<effect::Lighting>());
            // create text field for showing actual message
            text = std::make_shared<text::Text>(0, 0, "Add a hover listener");
            text->setStyle("-fx-font-size: 22;");
            text->setTextOrigin(geometry::VPos::TOP);
            text->setTextAlignment(text::TextAlignment::CENTER);
            // create button for adding listener
            auto buttonAdd = std::make_shared<control::Button>("Add listener");
            buttonAdd->setPrefSize(140, 18);
            buttonAdd->setOnAction([this] {
                // add the listener on property hover
                hoverListeners.push_back(rect->hoverProperty().addListener(beans::InvalidationListener([this](const beans::Observable&) { hovered(); })));
                text->setText("listener added");
            });
            // create a button for removing the listener
            auto buttonRemove = std::make_shared<control::Button>("Remove listener");
            buttonRemove->setPrefSize(140, 18);
            buttonRemove->setOnAction([this] {
                // remove the listener: the subscription of one of the times it was added, as Java removes one of them
                if (!hoverListeners.empty())
                {
                    rect->hoverProperty().removeListener(hoverListeners.back());
                    hoverListeners.pop_back();
                }
                text->setText("listener removed");
            });
            // show all nodes
            vbox->getChildren().addAll(text, buttonAdd, buttonRemove);
            outerHbox->getChildren().addAll(vbox, rect);
            outerHbox->setPadding(geometry::Insets(5, 5, 5, 5));
            return outerHbox;
        }

    private:
        std::shared_ptr<shape::Rectangle> rect;
        std::shared_ptr<text::Text> text;
        std::vector<util::Subscription> hoverListeners; ///< the InvalidationListener of the original, once for each time it was added

        void hovered()
        {
            if (rect->isHover())
                text->setText("hovered");
            else
                text->setText("not hovered");
        }
    };

    const ensemble::Registration registration("Language", "ChangeListener", [] { return std::make_shared<ChangeListenerApp>(); });
}
