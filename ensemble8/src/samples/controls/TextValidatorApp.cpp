// SPDX-License-Identifier: BSD-3-Clause
// TextValidatorApp.java and its Validator, ValidationResult, ValidationEvent, ValidatorPane and TextInputValidatorPane of
// Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE), ported to CNAUI.
// The originals are in java/ensemble/samples/controls/text/textvalidator/.
#include <charconv>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <utility>

#include <CNAUI/beans/property/Properties.hpp>
#include <CNAUI/event/Event.hpp>
#include <CNAUI/event/EventType.hpp>
#include <CNAUI/geometry/Insets.hpp>
#include <CNAUI/scene/control/TextField.hpp>
#include <CNAUI/scene/layout/Region.hpp>
#include <CNAUI/scene/layout/StackPane.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;

namespace
{
    /// ValidationResult.java. It extends Parent in Java without being shown; here it is a value.
    class ValidationResult
    {
    public:
        enum class Type { ERROR, WARNING, SUCCESS };
        ValidationResult(std::string message, Type type) : message_(std::move(message)), type_(type) {}
        [[nodiscard]] const std::string& getMessage() const { return message_; }
        [[nodiscard]] Type getType() const { return type_; }

    private:
        std::string message_;
        Type type_;
    };

    /// Validator.java: no result stands for Java's null, success.
    template <typename C>
    using Validator = std::function<std::optional<ValidationResult>(C& control)>;

    /// ValidationEvent.java
    class ValidationEvent : public cnaui::event::Event
    {
    public:
        static const cnaui::event::EventType<ValidationEvent> ANY_EVENT;
        explicit ValidationEvent(std::optional<ValidationResult> result) : Event(ANY_EVENT), result_(std::move(result)) {}
        [[nodiscard]] const std::optional<ValidationResult>& getResult() const { return result_; }

    private:
        std::optional<ValidationResult> result_;
    };
    const cnaui::event::EventType<ValidationEvent> ValidationEvent::ANY_EVENT(cnaui::event::Event::ANY, "VALIDATION");

    /// ValidatorPane.java
    template <typename C>
    class ValidatorPane : public Region
    {
    public:
        ValidatorPane()
        {
            content.addListener([this](const auto&, const std::shared_ptr<C>& oldValue, const std::shared_ptr<C>& newValue) {
                if (oldValue)
                    getChildren().remove(oldValue);
                if (newValue)
                    getChildren().add(0, newValue);
            });
        }

        [[nodiscard]] const std::shared_ptr<C>& getContent() const { return content.get(); }
        void setContent(std::shared_ptr<C> value) { content.set(std::move(value)); }
        cnaui::beans::property::ObjectProperty<std::shared_ptr<C>>& contentProperty() { return content; }

        [[nodiscard]] const Validator<C>& getValidator() const { return validator.get(); }
        void setValidator(Validator<C> value) { validator.set(std::move(value)); }

        [[nodiscard]] const std::optional<ValidationResult>& getValidationResult() const { return validationResult; }

    protected:
        void handleValidationResult(std::optional<ValidationResult> result)
        {
            getStyleClass().removeAll("validation-error", "validation-warning");
            if (result)
            {
                if (result->getType() == ValidationResult::Type::ERROR)
                    getStyleClass().add("validation-error");
                else if (result->getType() == ValidationResult::Type::WARNING)
                    getStyleClass().add("validation-warning");
            }
            validationResult = result;
            ValidationEvent event(std::move(result));
            fireEvent(event);
        }

        void layoutChildren() override
        {
            if (const auto& c = content.get())
                c->resizeRelocate(0, 0, getWidth(), getHeight());
        }
        [[nodiscard]] double computeMaxHeight(double d) const override { return content.get() ? content.get()->maxHeight(d) : Region::computeMaxHeight(d); }
        [[nodiscard]] double computeMinHeight(double d) const override { return content.get() ? content.get()->minHeight(d) : Region::computeMinHeight(d); }
        [[nodiscard]] double computePrefHeight(double d) const override { return content.get() ? content.get()->prefHeight(d) : Region::computePrefHeight(d); }
        [[nodiscard]] double computePrefWidth(double d) const override { return content.get() ? content.get()->prefWidth(d) : Region::computePrefWidth(d); }
        [[nodiscard]] double computeMaxWidth(double d) const override { return content.get() ? content.get()->maxWidth(d) : Region::computeMaxWidth(d); }
        [[nodiscard]] double computeMinWidth(double d) const override { return content.get() ? content.get()->minWidth(d) : Region::computeMinWidth(d); }

    private:
        cnaui::beans::property::ObjectProperty<std::shared_ptr<C>> content{this, "content", nullptr};
        cnaui::beans::property::ObjectProperty<Validator<C>> validator{this, "validator", nullptr};
        std::optional<ValidationResult> validationResult; // a read-only property in Java
    };

    /// TextInputValidatorPane.java
    template <typename C>
    class TextInputValidatorPane final : public ValidatorPane<C>
    {
    public:
        TextInputValidatorPane()
        {
            this->contentProperty().addListener([this](const auto&, const std::shared_ptr<C>&, const std::shared_ptr<C>& newValue) {
                textListener.reset();
                if (newValue)
                    textListener.emplace(newValue->textProperty().subscribe([this] {
                        const auto& v = this->getValidator();
                        this->handleValidationResult(v ? v(*this->getContent()) : std::optional(ValidationResult("", ValidationResult::Type::SUCCESS)));
                    }));
            });
        }

    private:
        std::optional<cnaui::util::ScopedSubscription> textListener;
    };

    /// A sample that demonstrates text validation. If the value in the TextField is a small number, the field becomes
    /// yellow. If the value in the TextField is not a number, the field becomes red.
    class TextValidatorApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto dateField = std::make_shared<TextField>();
            dateField->setPromptText("Enter a Large Number");
            dateField->setMaxHeight(TextField::USE_PREF_SIZE);

            auto pane = std::make_shared<TextInputValidatorPane<TextField>>();
            pane->setContent(dateField);
            pane->setValidator([](TextField& control) -> std::optional<ValidationResult> {
                std::string text = control.getText();
                const auto first = text.find_first_not_of(" \t"), last = text.find_last_not_of(" \t");
                if (first == std::string::npos)
                    return std::nullopt;
                text = text.substr(first, last - first + 1);
                // Double.parseDouble: the whole text a number, or a NumberFormatException
                double d = 0;
                const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), d);
                if (error != std::errc() || end != text.data() + text.size())
                    // failed
                    return ValidationResult("Bad number", ValidationResult::Type::ERROR);
                if (d < 1000)
                    return ValidationResult("Should be > 1000", ValidationResult::Type::WARNING);
                return std::nullopt; // succeeded
            });

            auto rootSP = std::make_shared<StackPane>();
            rootSP->setPadding(cnaui::geometry::Insets(12));
            rootSP->getChildren().add(pane);
            const std::string validatorCss = ensemble::resource("/ensemble/samples/controls/text/textvalidator/Validators.css");
            pane->getStylesheets().add(validatorCss);
            return rootSP;
        }
    };

    const ensemble::Registration registration("Controls/Text", "Text Validator", [] { return std::make_shared<TextValidatorApp>(); });
}
