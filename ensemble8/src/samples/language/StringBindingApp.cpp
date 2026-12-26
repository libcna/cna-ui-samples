// SPDX-License-Identifier: BSD-3-Clause
// StringBindingApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/language/stringbinding/StringBindingApp.java.
#include <cctype>
#include <ctime>
#include <format>
#include <memory>
#include <optional>
#include <string>

#include <CNAUI/beans/binding/StringBinding.hpp>
#include <CNAUI/geometry/Insets.hpp>
#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/control/TextField.hpp>
#include <CNAUI/scene/layout/VBox.hpp>

#include "../../Sample.hpp"

using namespace cnaui;
using namespace cnaui::scene;

namespace
{
    struct Date
    {
        int year, month, day; ///< month 1 to 12
    };

    /// SimpleDateFormat("MM/dd/yyyy") with setLenient(false), as far as the sample uses it: parse() reads the numbers
    /// from the start of the text, of any number of digits, and ignores what follows them; a day that the month does not
    /// have is refused. Throws nothing: an empty optional stands for Java's ParseException.
    std::optional<Date> parse(const std::string& text)
    {
        std::size_t at = 0;
        const auto number = [&]() -> std::optional<int> {
            const std::size_t start = at;
            long long value = 0;
            while (at < text.size() && std::isdigit(static_cast<unsigned char>(text[at])) && value < 100'000'000)
                value = value * 10 + (text[at++] - '0');
            return at == start ? std::nullopt : std::optional<int>(static_cast<int>(value));
        };
        const auto slash = [&] { return at < text.size() && text[at] == '/' ? (++at, true) : false; };
        const auto month = number();
        if (!month || !slash())
            return std::nullopt;
        const auto day = number();
        if (!day || !slash())
            return std::nullopt;
        const auto year = number();
        if (!year)
            return std::nullopt;
        const bool leap = (*year % 4 == 0 && *year % 100 != 0) || *year % 400 == 0;
        constexpr int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        if (*month < 1 || *month > 12 || *day < 1 || *day > days[*month - 1] + (*month == 2 && leap ? 1 : 0) || *year < 1)
            return std::nullopt;
        return Date{*year, *month, *day};
    }

    /// The day of the year (1 to 366), as Calendar.DAY_OF_YEAR gives it.
    int dayOfYear(const Date& date)
    {
        std::tm tm{};
        tm.tm_year = date.year - 1900;
        tm.tm_mon = date.month - 1;
        tm.tm_mday = date.day;
        tm.tm_hour = 12;
        std::mktime(&tm);
        return tm.tm_yday + 1;
    }

    Date today()
    {
        const std::time_t now = std::time(nullptr);
        const std::tm* local = std::localtime(&now); // NOLINT(concurrency-mt-unsafe): the UI thread only
        return {local->tm_year + 1900, local->tm_mon + 1, local->tm_mday};
    }

    /// The text of the label: a StringBinding of its own, as in the original.
    class BirthBinding final : public beans::binding::StringBinding
    {
    public:
        explicit BirthBinding(control::TextField& dateField) : dateField(dateField) { bind(dateField.textProperty()); }

    protected:
        [[nodiscard]] std::string computeValue() const override
        {
            const auto date = parse(dateField.getText());
            if (!date)
                return "Enter your valid birth date (mm/dd/yyyy)";
            const Date now = today();
            if (dayOfYear(*date) == dayOfYear(now) - 1 && date->year == now.year)
                return "You were born yesterday";
            if (dayOfYear(*date) == dayOfYear(now) && date->year == now.year)
                return "You were born today";
            return std::format("You were born {:02}/{:02}/{:04}", date->month, date->day, date->year);
        }

    private:
        control::TextField& dateField;
    };

    /// A sample that demonstrates how to bind text properties so the value of the bound property is updated
    /// automatically when the value of the original property is changed.
    class StringBindingApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto dateField = std::make_shared<control::TextField>();
            dateField->setPromptText("Enter a birth date");
            dateField->setMaxHeight(control::TextField::USE_PREF_SIZE);
            dateField->setMaxWidth(control::TextField::USE_PREF_SIZE);
            auto label = std::make_shared<control::Label>();
            label->setWrapText(true);
            label->textProperty().bind(std::make_shared<BirthBinding>(*dateField));
            auto vBox = std::make_shared<layout::VBox>(7);
            vBox->setPadding(geometry::Insets(12));
            vBox->getChildren().addAll(label, dateField);
            vBox->setAlignment(geometry::Pos::CENTER);
            return vBox;
        }
    };

    const ensemble::Registration registration("Language", "String Binding", [] { return std::make_shared<StringBindingApp>(); });
}
