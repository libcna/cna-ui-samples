// SPDX-License-Identifier: MIT
// DatePickerDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE), ported to CNAUI.
// CNAUI has no Chronology (docs/api-compatibility/differences.md of CNAUI, Dates): the hijrah calendar is left out.
#include <chrono>
#include <cstdio>
#include <format>
#include <functional>
#include <memory>
#include <optional>
#include <string>

#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/CheckBox.hpp>
#include <CNAUI/scene/control/DateCell.hpp>
#include <CNAUI/scene/control/DatePicker.hpp>
#include <CNAUI/scene/control/TextField.hpp>
#include <CNAUI/scene/layout/VBox.hpp>
#include <CNAUI/util/StringConverter.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;
using cnaui::scene::layout::VBox;
using LocalDate = std::chrono::year_month_day;

namespace samples
{
    namespace
    {
        /// DateTimeFormatter.ofPattern("dd/MM/yyyy"); parse() gives no date where Java throws a DateTimeException.
        struct DateFormatter
        {
            [[nodiscard]] std::string format(const LocalDate& date) const
            {
                return std::format("{:02}/{:02}/{:04}", static_cast<unsigned>(date.day()), static_cast<unsigned>(date.month()), static_cast<int>(date.year()));
            }
            [[nodiscard]] std::optional<LocalDate> parse(const std::string& text) const
            {
                unsigned day = 0, month = 0;
                int year = 0, used = 0;
                if (text.size() != 10 || std::sscanf(text.c_str(), "%2u/%2u/%4d%n", &day, &month, &year, &used) != 3 || used != 10)
                    return std::nullopt;
                const LocalDate date{std::chrono::year{year}, std::chrono::month{month}, std::chrono::day{day}};
                return date.ok() ? std::optional(date) : std::nullopt;
            }
        };
        const DateFormatter dateFormatter;

        LocalDate today() { return LocalDate{std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now())}; }

        class DatePickerDemo final : public Sample
        {
        public:
            DatePickerDemo() : Sample("DatePicker") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console console) override
            {
                datePicker = std::make_shared<DatePicker>();
                datePicker->setOnAction([console, datePicker = datePicker.get()] {
                    const LocalDate date = datePicker->getValue();
                    console("Selected date: " + (date.ok() ? dateFormatter.format(date) : std::string("null")));
                });

                // An anonymous DateCell in Java.
                class ValidatedCell final : public DateCell
                {
                public:
                    explicit ValidatedCell(std::function<bool(const LocalDate&)> valid) : valid_(std::move(valid)) {}

                protected:
                    void updateItem(const LocalDate& date, bool empty) override
                    {
                        DateCell::updateItem(date, empty);

                        if (!valid_(date))
                            setDisable(true);
                    }

                private:
                    std::function<bool(const LocalDate&)> valid_;
                };
                datePicker->setDayCellFactory([this](DatePicker&) -> std::shared_ptr<DateCell> {
                    return std::make_shared<ValidatedCell>([this](const LocalDate& date) { return dateValidator(date); });
                });

                // An anonymous StringConverter in Java.
                class Converter final : public cnaui::util::StringConverter<LocalDate>
                {
                public:
                    Converter(DatePickerDemo& demo, Console console) : demo_(demo), console_(std::move(console)) {}
                    [[nodiscard]] std::string toString(const LocalDate& date) const override
                    {
                        if (date.ok())
                            return dateFormatter.format(date);
                        return "";
                    }
                    [[nodiscard]] LocalDate fromString(const std::string& string) const override
                    {
                        if (string.find_first_not_of(" \t") != std::string::npos)
                        {
                            const LocalDate oldValue = demo_.datePicker->getValue();
                            const auto newValue = dateFormatter.parse(string);
                            if (!newValue)
                            {
                                console_("The text \"" + string + "\" does not match the pattern \"dd/MM/yyyy\"");
                                return oldValue;
                            }

                            if (!demo_.dateValidator(*newValue))
                            {
                                console_("The date (" + dateFormatter.format(*newValue) + ") is not allowed!");
                                return oldValue;
                            }
                            return *newValue;
                        }
                        return LocalDate{};
                    }

                private:
                    DatePickerDemo& demo_;
                    Console console_;
                };
                datePicker->setConverter(std::make_shared<Converter>(*this, console));

                container.getChildren().addAll(datePicker);
            }

            std::optional<cnaui::scene::NodePtr> buildControlPanel() override
            {
                auto cbShowPromptText = std::make_shared<CheckBox>("Show prompt text (dd/MM/yyyy)");
                cbShowPromptText->selectedProperty().addListener([this](const auto&, bool, bool newValue) {
                    if (newValue) // selected
                        datePicker->setPromptText("dd/MM/yyyy");
                    else
                        datePicker->setPromptText("");
                });
                cbShowPromptText->setSelected(true);

                auto cbShowWeekNumbers = std::make_shared<CheckBox>("Show week numbers");
                cbShowWeekNumbers->selectedProperty().addListener([this](const auto&, bool, bool newValue) { datePicker->setShowWeekNumbers(newValue); });

                // The hijrah calendar needs a Chronology, which CNAUI does not have.
                auto cbShowHijrahCalendar = std::make_shared<CheckBox>("Show hijrah calendar");
                cbShowHijrahCalendar->setDisable(true);

                auto cbDisableTextEditing = std::make_shared<CheckBox>("Disable text editing");
                cbDisableTextEditing->selectedProperty().addListener([this](const auto&, bool, bool newValue) { datePicker->getEditor()->setEditable(!newValue); });

                auto cbDisableRangeSelection = std::make_shared<CheckBox>("Disable range selection (e.g. future dates)");
                cbDisableRangeSelection->selectedProperty().addListener([this](const auto&, bool, bool newValue) {
                    disableRangeSelection = newValue;

                    if (!dateValidator(datePicker->getValue()))
                        datePicker->setValue(LocalDate{});
                });

                auto btnToday = std::make_shared<Button>("Today");
                btnToday->setOnAction([this] { datePicker->setValue(today()); });

                auto vBox = std::make_shared<VBox>(cbShowPromptText, cbShowWeekNumbers, cbShowHijrahCalendar,
                                                   cbDisableTextEditing, cbDisableRangeSelection, btnToday);
                vBox->setSpacing(5.0);
                return vBox;
            }

        private:
            std::shared_ptr<DatePicker> datePicker;
            bool disableRangeSelection = false;
            // A date that is not ok() stands for null.
            bool dateValidator(const LocalDate& localDate) const
            {
                if (disableRangeSelection)
                    return localDate.ok() && !(localDate > today());
                return localDate.ok();
            }
        };
    }

    SamplePtr makeDatePickerDemo() { return std::make_shared<DatePickerDemo>(); }
}
