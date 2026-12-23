// SPDX-License-Identifier: BSD-3-Clause
// TabPaneApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/tab/TabPaneApp.java.
#include <memory>
#include <string>
#include <utility>

#include <CNAUI/geometry/Side.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/CheckBox.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/control/RadioButton.hpp>
#include <CNAUI/scene/control/Tab.hpp>
#include <CNAUI/scene/control/TabPane.hpp>
#include <CNAUI/scene/control/ToggleGroup.hpp>
#include <CNAUI/scene/control/Tooltip.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/layout/Region.hpp>
#include <CNAUI/scene/layout/StackPane.hpp>
#include <CNAUI/scene/layout/VBox.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using cnaui::geometry::Side;
using TabClosingPolicy = TabPane::TabClosingPolicy;

namespace
{
    /// TabClosingPolicy.values() with name() of Java.
    const std::pair<TabClosingPolicy, const char*> closingPolicies[] = {
        {TabClosingPolicy::SELECTED_TAB, "SELECTED_TAB"}, {TabClosingPolicy::ALL_TABS, "ALL_TABS"}, {TabClosingPolicy::UNAVAILABLE, "UNAVAILABLE"}};

    /// Some implementations of tabs using the TabPane class.
    class TabPaneApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            //Each tab illustrates different capabilities
            tabPane = std::make_shared<TabPane>();
            tabPane->setPrefSize(400, 360);
            tabPane->setMinSize(TabPane::USE_PREF_SIZE, TabPane::USE_PREF_SIZE);
            tabPane->setMaxSize(TabPane::USE_PREF_SIZE, TabPane::USE_PREF_SIZE);
            tab1 = std::make_shared<Tab>();
            tab2 = std::make_shared<Tab>();
            tab3 = std::make_shared<Tab>();
            internalTab = std::make_shared<Tab>();

            tabPane->setRotateGraphic(false);
            tabPane->setTabClosingPolicy(TabClosingPolicy::SELECTED_TAB);
            tabPane->setSide(Side::TOP);
            auto vbox = std::make_shared<VBox>();
            vbox->setSpacing(10);
            vbox->setTranslateX(10);
            vbox->setTranslateY(10);

            // Initial tab with buttons for experimenting
            tab1->setText("Tab 1");
            tab1->setTooltip(std::make_shared<Tooltip>("Tab 1 Tooltip"));
            auto image = std::make_shared<cnaui::scene::image::Image>(ensemble::resource("/ensemble/samples/controls/tab/tab_16.png"));
            tab1->setGraphic(std::make_shared<cnaui::scene::image::ImageView>(image));
            setUpControlButtons(*vbox);
            tab1->setContent(vbox);
            tabPane->getTabs().add(tab1);

            // Tab2 has longer label and toggles tab closing
            tab2->setText("Longer Tab");
            auto vboxLongTab = std::make_shared<VBox>();
            vboxLongTab->setSpacing(10);
            vboxLongTab->setTranslateX(10);
            vboxLongTab->setTranslateY(10);

            auto explainRadios = std::make_shared<Label>("Closing policy for tabs:");
            vboxLongTab->getChildren().add(explainRadios);
            auto closingPolicy = std::make_shared<ToggleGroup>();

            for (const auto& [policy, name] : closingPolicies)
            {
                auto radioButton = std::make_shared<RadioButton>(name);
                radioButton->setMnemonicParsing(false);
                radioButton->setToggleGroup(closingPolicy);
                radioButton->setOnAction([this, radioPolicy = policy] { tabPane->setTabClosingPolicy(radioPolicy); });
                if (policy == TabClosingPolicy::SELECTED_TAB)
                    radioButton->setSelected(true);
                vboxLongTab->getChildren().add(radioButton);
            }
            tab2->setContent(vboxLongTab);
            tabPane->getTabs().add(tab2);

            // Tab 3 has a checkbox for showing/hiding tab labels
            tab3->setText("Tab 3");
            auto vboxTab3 = std::make_shared<VBox>();
            vboxTab3->setSpacing(10);
            vboxTab3->setTranslateX(10);
            vboxTab3->setTranslateY(10);

            auto cb = std::make_shared<CheckBox>("Show labels on original tabs");
            cb->setSelected(true);
            cb->setOnAction([this, cb = cb.get()] {
                if (cb->isSelected())
                {
                    tab1->setText("Tab 1");
                    tab2->setText("Longer Tab");
                    tab3->setText("Tab 3");
                    internalTab->setText("Internal Tabs");
                }
                else
                {
                    tab1->setText("");
                    tab2->setText("");
                    tab3->setText("");
                    internalTab->setText("");
                }
            });
            vboxTab3->getChildren().add(cb);
            tab3->setContent(vboxTab3);
            tabPane->getTabs().add(tab3);

            // Internal Tabs
            internalTab->setText("Internal Tabs");
            setupInternalTab();
            tabPane->getTabs().add(internalTab);
            return tabPane;
        }

    private:
        std::shared_ptr<TabPane> tabPane;
        std::shared_ptr<Tab> tab1;
        std::shared_ptr<Tab> tab2;
        std::shared_ptr<Tab> tab3;
        std::shared_ptr<Tab> internalTab;

        static void toggleTabPosition(TabPane& pane)
        {
            const Side pos = pane.getSide();
            if (pos == Side::TOP)
                pane.setSide(Side::RIGHT);
            else if (pos == Side::RIGHT)
                pane.setSide(Side::BOTTOM);
            else if (pos == Side::BOTTOM)
                pane.setSide(Side::LEFT);
            else
                pane.setSide(Side::TOP);
        }

        static void toggleTabMode(TabPane& pane)
        {
            if (!pane.getStyleClass().contains(TabPane::STYLE_CLASS_FLOATING))
                pane.getStyleClass().add(TabPane::STYLE_CLASS_FLOATING);
            else
                pane.getStyleClass().remove(TabPane::STYLE_CLASS_FLOATING);
        }

        void setupInternalTab()
        {
            auto internalTabContent = std::make_shared<StackPane>();

            auto internalTabPane = std::make_shared<TabPane>();
            internalTabPane->getStyleClass().add(TabPane::STYLE_CLASS_FLOATING);
            internalTabPane->setSide(Side::LEFT);
            internalTabPane->setPrefSize(Region::USE_COMPUTED_SIZE, Region::USE_COMPUTED_SIZE);
            auto innerTab = std::make_shared<Tab>();
            innerTab->setText("Tab 1");
            auto innerVbox = std::make_shared<VBox>();
            innerVbox->setSpacing(10);
            innerVbox->setTranslateX(10);
            innerVbox->setTranslateY(10);

            auto innerTabPosButton = std::make_shared<Button>("Toggle Tab Position");
            innerTabPosButton->setOnAction([pane = internalTabPane.get()] { toggleTabPosition(*pane); });
            innerVbox->getChildren().add(innerTabPosButton);
            {
                auto innerTabModeButton = std::make_shared<Button>("Toggle Tab Mode");
                innerTabModeButton->setOnAction([pane = internalTabPane.get()] { toggleTabMode(*pane); });
                innerVbox->getChildren().add(innerTabModeButton);
            }
            innerTab->setContent(innerVbox);
            internalTabPane->getTabs().add(innerTab);

            for (int i = 1; i < 5; i++)
            {
                auto tab = std::make_shared<Tab>();
                tab->setText("Tab " + std::to_string(i));
                tab->setContent(std::make_shared<Region>());
                internalTabPane->getTabs().add(tab);
            }
            internalTabContent->getChildren().add(internalTabPane);
            internalTab->setContent(internalTabContent);
        }

        void setUpControlButtons(VBox& vbox)
        {
            // Toggle style class floating
            auto tabModeButton = std::make_shared<Button>("Toggle Tab Mode");
            tabModeButton->setOnAction([this] { toggleTabMode(*tabPane); });
            vbox.getChildren().add(tabModeButton);
            // Tab position; as in the original, this button is made but not shown
            auto tabPositionButton = std::make_shared<Button>("Toggle Tab Position");
            tabPositionButton->setOnAction([this] { toggleTabPosition(*tabPane); });
            // Add tab and switch to it
            auto newTabButton = std::make_shared<Button>("Switch to New Tab");
            newTabButton->setOnAction([this] {
                auto t = std::make_shared<Tab>("Testing");
                t->setContent(std::make_shared<Button>("Howdy"));
                tabPane->getTabs().add(t);
                tabPane->getSelectionModel()->select(t);
            });
            vbox.getChildren().add(newTabButton);
            // Add tab
            auto addTabButton = std::make_shared<Button>("Add Tab");
            addTabButton->setOnAction([this] {
                auto t = std::make_shared<Tab>("New Tab");
                t->setContent(std::make_shared<Region>());
                tabPane->getTabs().add(t);
            });
            vbox.getChildren().add(addTabButton);
        }
    };

    const ensemble::Registration registration("Controls", "TabPane", [] { return std::make_shared<TabPaneApp>(); });
}
