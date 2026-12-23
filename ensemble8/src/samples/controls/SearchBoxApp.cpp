// SPDX-License-Identifier: BSD-3-Clause
// SearchBoxApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/text/searchbox/SearchBoxApp.java.
#include <memory>
#include <string>

#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/Control.hpp>
#include <CNAUI/scene/control/TextField.hpp>
#include <CNAUI/scene/layout/Region.hpp>
#include <CNAUI/scene/layout/VBox.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;

namespace
{
    /// SearchBox.java of the same sample.
    class SearchBox final : public Region
    {
    public:
        SearchBox()
        {
            setId("SearchBox");
            getStyleClass().add("search-box");
            setMinHeight(24);
            setPrefSize(200, 24);
            setMaxSize(Control::USE_PREF_SIZE, Control::USE_PREF_SIZE);
            clearButton = std::make_shared<Button>();
            clearButton->setVisible(false);
            clearButton->setOnAction([this] {
                textBox->setText("");
                textBox->requestFocus();
            });
            textBox = std::make_shared<TextField>();
            textBox->setPromptText("Search");
            textBox->textProperty().addListener([this](const auto&, const std::string&, const std::string&) {
                clearButton->setVisible(textBox->getText().length() != 0);
            });
            getChildren().addAll(textBox, clearButton);
        }

    protected:
        void layoutChildren() override
        {
            textBox->resize(getWidth(), getHeight());
            clearButton->resizeRelocate(getWidth() - 18, 6, 12, 13);
        }

    private:
        std::shared_ptr<TextField> textBox;
        std::shared_ptr<Button> clearButton;
    };

    /// A sample that demonstrates use of CSS to create a search box.
    class SearchBoxApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            const std::string searchBoxCss = ensemble::resource("/ensemble/samples/controls/text/searchbox/SearchBox.css");
            auto vbox = std::make_shared<VBox>();
            vbox->getStylesheets().add(searchBoxCss);
            vbox->setPrefWidth(200);
            vbox->setMaxWidth(Control::USE_PREF_SIZE);
            vbox->getChildren().add(std::make_shared<SearchBox>());
            return vbox;
        }
    };

    const ensemble::Registration registration("Controls/Text", "Search Box", [] { return std::make_shared<SearchBoxApp>(); });
}
