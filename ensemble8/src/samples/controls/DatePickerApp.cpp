// SPDX-License-Identifier: BSD-3-Clause
// DatePickerApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/controls/datepicker/DatePickerApp.java.
#include <chrono>
#include <memory>
#include <string>

#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/control/CheckMenuItem.hpp>
#include <CNAUI/scene/control/DateCell.hpp>
#include <CNAUI/scene/control/DatePicker.hpp>
#include <CNAUI/scene/control/Menu.hpp>
#include <CNAUI/scene/control/MenuBar.hpp>
#include <CNAUI/scene/control/Tooltip.hpp>
#include <CNAUI/scene/layout/HBox.hpp>
#include <CNAUI/scene/layout/VBox.hpp>
#include <CNAUI/scene/text/Text.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using LocalDate = std::chrono::year_month_day;

namespace
{
    LocalDate now() { return LocalDate{std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now())}; }

    /// A sample that demonstrates the DatePicker. There is an option to switch locales and see how DatePicker control
    /// picks it up. CNAUI has no locales (its calendar is English and its weeks start on Monday), so the menu of locales
    /// of the original, which sets Locale.setDefault() and makes the picker again, is left out.
    class DatePickerApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto datePickerText = std::make_shared<cnaui::scene::text::Text>("Date:");

            hbox = std::make_shared<HBox>(18);
            hbox->setAlignment(cnaui::geometry::Pos::CENTER);
            hbox->getChildren().add(datePickerText);

            datePicker = createDatePicker();

            auto vbox = std::make_shared<VBox>(22);
            vbox->getChildren().addAll(datePickerMenuBar, hbox);
            vbox->setPrefSize(300, 200);
            vbox->setMinSize(VBox::USE_PREF_SIZE, VBox::USE_PREF_SIZE);
            return vbox;
        }

    private:
        std::shared_ptr<DatePicker> datePicker;
        std::shared_ptr<MenuBar> datePickerMenuBar;
        const LocalDate today = now();
        const LocalDate tomorrow = std::chrono::sys_days(today) + std::chrono::days(1);
        std::shared_ptr<HBox> hbox;

        /// The DateCell of the original's anonymous class.
        class TodayCell final : public DateCell
        {
        public:
            TodayCell(LocalDate today, LocalDate tomorrow) : today_(today), tomorrow_(tomorrow) {}

        protected:
            void updateItem(const LocalDate& item, bool empty) override
            {
                DateCell::updateItem(item, empty);

                if (item < today_)
                    setStyle("-fx-background-color: #8099ff;");
                else if (item == tomorrow_)
                    setTooltip(std::make_shared<Tooltip>("Tomorrow is important"));
            }

        private:
            LocalDate today_, tomorrow_;
        };

        std::shared_ptr<DatePicker> createDatePicker()
        {
            if (datePicker)
                hbox->getChildren().remove(datePicker);
            LocalDate value{};
            if (datePicker)
                value = datePicker->getValue();
            auto picker = std::make_shared<DatePicker>();
            // day cell factory
            const DatePicker::DayCellFactory dayCellFactory = [this](DatePicker&) -> std::shared_ptr<DateCell> {
                return std::make_shared<TodayCell>(today, tomorrow);
            };
            // Create the menubar to experiment with the DatePicker
            datePickerMenuBar = createMenuBar(dayCellFactory);
            // Listen for DatePicker actions
            picker->setOnAction([this, picker = picker.get()] {
                const LocalDate isoDate = picker->getValue();
                if (isoDate.ok() && isoDate != now())
                    for (const auto& menu : datePickerMenuBar->getMenus())
                        if (menu->getText() == "Options for Locale")
                            for (const auto& menuItem : menu->getItems())
                                if (menuItem->getText() == "Set date to today")
                                    if (const auto check = std::dynamic_pointer_cast<CheckMenuItem>(menuItem); check && check->isSelected())
                                        check->setSelected(false);
            });

            hbox->getChildren().add(picker);
            if (value.ok())
                picker->setValue(value);
            return picker;
        }

        std::shared_ptr<MenuBar> createMenuBar(const DatePicker::DayCellFactory& dayCellFac)
        {
            auto menuBar = std::make_shared<MenuBar>();

            auto optionsMenu = std::make_shared<Menu>("Options for Locale");

            // Style DatePicker with cell factory
            // XXX - localize
            const std::string MSG = "Use cell factory to color past days and add tooltip to tomorrow";
            auto cellFactoryMenuItem = std::make_shared<CheckMenuItem>(MSG);
            optionsMenu->getItems().add(cellFactoryMenuItem);
            cellFactoryMenuItem->setOnAction([this, dayCellFac, item = cellFactoryMenuItem.get()] {
                if (item->isSelected())
                    datePicker->setDayCellFactory(dayCellFac);
                else
                    datePicker->setDayCellFactory(nullptr);
            });

            // Set date to today
            auto todayMenuItem = std::make_shared<CheckMenuItem>("Set date to today");
            optionsMenu->getItems().add(todayMenuItem);
            todayMenuItem->setOnAction([this, item = todayMenuItem.get()] {
                if (item->isSelected())
                    datePicker->setValue(today);
            });

            // Set date to today
            auto showWeekNumMenuItem = std::make_shared<CheckMenuItem>("Show week numbers");
            optionsMenu->getItems().add(showWeekNumMenuItem);
            showWeekNumMenuItem->setOnAction([this, item = showWeekNumMenuItem.get()] { datePicker->setShowWeekNumbers(item->isSelected()); });

            menuBar->getMenus().addAll(optionsMenu);
            return menuBar;
        }
    };

    const ensemble::Registration registration("Controls", "DatePicker", [] { return std::make_shared<DatePickerApp>(); });
}
