// SPDX-License-Identifier: BSD-3-Clause
// CalculatorApp.java, Calculator.java, Key.java and Util.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its
// affiliates; BSD 3-Clause, see ../../../LICENSE), ported to CNAUI. The originals are in
// java/ensemble/samples/graphics2d/calc/.
#include <array>
#include <charconv>
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/detail/JavaFormat.hpp>
#include <CNAUI/geometry/VPos.hpp>
#include <CNAUI/scene/Parent.hpp>
#include <CNAUI/scene/input/KeyEvent.hpp>
#include <CNAUI/scene/input/MouseEvent.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/paint/Paint.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>
#include <CNAUI/scene/text/Font.hpp>
#include <CNAUI/scene/text/Text.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::input;
using namespace cnaui::scene::paint;
using namespace cnaui::scene::shape;
using namespace cnaui::scene::text;
using cnaui::geometry::VPos;

namespace
{
    /// Double.parseDouble(): leaves @p value as it was if the text is no number, as the original's empty catch blocks do.
    void parseDouble(const std::string& text, double& value)
    {
        double result = 0;
        const auto read = std::from_chars(text.data(), text.data() + text.size(), result);
        if (read.ec == std::errc() && read.ptr == text.data() + text.size())
            value = result;
    }

    /// The enum Key.Code: a value and a text.
    struct Code
    {
        int value;
        const char* text;
        [[nodiscard]] std::string getText() const { return text; }
        [[nodiscard]] int getValue() const { return value; }
        friend bool operator==(const Code&, const Code&) = default;
    };
    namespace Codes
    {
        constexpr Code DIGIT_0{0, "0"}, DIGIT_1{1, "1"}, DIGIT_2{2, "2"}, DIGIT_3{3, "3"}, DIGIT_4{4, "4"}, DIGIT_5{5, "5"}, DIGIT_6{6, "6"}, DIGIT_7{7, "7"},
            DIGIT_8{8, "8"}, DIGIT_9{9, "9"}, M_PLUS{10, "M+"}, M_MINUS{11, "M-"}, M{12, "M"}, DIVIDE{13, "/"}, MULTIPLY{14, "X"}, ADD{15, "+"},
            SUBTRACT{16, "-"}, EQUALS{17, "="}, CLEAR{18, "C"}, DECIMAL{19, "."};
    }

    namespace Util
    {
        constexpr std::array<std::array<Code, 4>, 5> KEY_CODES = {{
            {Codes::M_PLUS, Codes::M_MINUS, Codes::M, Codes::DIVIDE},
            {Codes::DIGIT_7, Codes::DIGIT_8, Codes::DIGIT_9, Codes::MULTIPLY},
            {Codes::DIGIT_4, Codes::DIGIT_5, Codes::DIGIT_6, Codes::ADD},
            {Codes::DIGIT_1, Codes::DIGIT_2, Codes::DIGIT_3, Codes::SUBTRACT},
            {Codes::DIGIT_0, Codes::DECIMAL, Codes::CLEAR, Codes::EQUALS},
        }};
    }

    class Key final : public Parent
    {
    public:
        static constexpr double WIDTH = 50;
        static constexpr double HEIGHT = 37;

        explicit Key(Code code) : code_(code)
        {
            init();
            getChildren().addAll(background, text);
        }

        void setCellStroke(bool selected) { background->setStroke(selected ? Color::WHITE : Color::TRANSPARENT); }
        [[nodiscard]] Code getCode() const { return code_; }

    private:
        static inline const LinearGradient CELL_FILL{0, 3, 0, 28, false, CycleMethod::NO_CYCLE, std::vector<Stop>{Stop(0, Color::GRAY), Stop(0.5, Color::BLACK)}};
        static inline const LinearGradient CELL_SEL_FILL{0, 0, 0, 28, false, CycleMethod::NO_CYCLE, std::vector<Stop>{Stop(0, Color::BLACK), Stop(0.3, Color::GRAY), Stop(0.99, Color::BLACK)}};
        Code code_;
        std::shared_ptr<Rectangle> background;
        std::shared_ptr<Text> text;

        void init()
        {
            createBackground();
            createText();
            initListeners();
        }

        void initListeners()
        {
            setOnMouseEntered([this](MouseEvent&) { background->setFill(CELL_SEL_FILL); });
            setOnMouseExited([this](MouseEvent&) { background->setFill(CELL_FILL); });
        }

        void createBackground()
        {
            background = std::make_shared<Rectangle>(WIDTH, HEIGHT);
            background->setFill(CELL_FILL);
        }

        void createText()
        {
            text = std::make_shared<Text>();
            text->setFont(Font("Amble Bold Condensed", 12));
            text->setTranslateX(21);
            text->setTranslateY(17);
            text->setFill(Color::WHITE);
            text->setY(5);
            text->setText(code_.getText());
        }
    };

    class Calculator final : public Parent
    {
    public:
        Calculator()
        {
            init();
            getChildren().addAll(background, numberBackground, numberText, operationText, memoryText);
            for (const auto& key : keys)
                getChildren().add(key);
        }

    private:
        static constexpr double BORDER = 7.0;
        static constexpr double TR_Y = 44.0;
        static constexpr double WIDHT = Key::WIDTH * 4 + BORDER * 2;
        static constexpr double HEIGHT = Key::HEIGHT * 5 + BORDER * 2 + TR_Y;
        static inline const LinearGradient LINE_FILL{0, 0, 0, HEIGHT, false, CycleMethod::NO_CYCLE, std::vector<Stop>{Stop(0, Color::BLACK), Stop(0.2, Color::GRAY)}};
        static constexpr std::size_t MAX_DIGITS = 10;
        std::shared_ptr<Rectangle> background;
        std::shared_ptr<Rectangle> numberBackground;
        std::shared_ptr<Text> numberText;
        std::shared_ptr<Text> operationText;
        std::shared_ptr<Text> memoryText;
        std::array<std::shared_ptr<Key>, 20> keys;
        std::string number = "0";
        std::string operation;
        std::string memory;
        bool reset = false;
        bool decimal = false;
        bool opActive = false;
        int opCode = -1;
        double opNum1 = 0;
        double opNum2 = 0;
        double memNum = 0;
        int selIndex = 0;
        bool keyNavigatorActive = false;

        void init()
        {
            createBackground();
            createNumberBackground();
            createNumberText();
            createOperationText();
            createMemoryText();
            createKeys();
            addKeyListener();
        }

        void addKeyListener()
        {
            setOnKeyPressed([this](KeyEvent& ke) { processKeyEvent(ke); });
            setFocusTraversable(true);
            requestFocus();
        }

        void createBackground()
        {
            background = std::make_shared<Rectangle>(3, 3, WIDHT, HEIGHT);
            const LinearGradient fill(0, 0, 0, HEIGHT, false, CycleMethod::NO_CYCLE, std::vector<Stop>{Stop(0, Color::GRAY), Stop(0.2, Color::BLACK)});
            background->setFill(fill);
            background->setStroke(LINE_FILL);
            background->setStrokeWidth(3);
            background->setArcHeight(20);
            background->setArcWidth(20);
        }

        void createNumberBackground()
        {
            numberBackground = std::make_shared<Rectangle>(3 + BORDER, 3 + BORDER, WIDHT - 2 * BORDER, 35);
            const LinearGradient fill(0, 0, 0, HEIGHT, false, CycleMethod::NO_CYCLE, std::vector<Stop>{Stop(0, Color::GRAY), Stop(0.2, Color::WHITE)});
            numberBackground->setFill(fill);
            numberBackground->setStroke(LINE_FILL);
            numberBackground->setStrokeWidth(1);
            numberBackground->setArcHeight(10);
            numberBackground->setArcWidth(10);
        }

        void createNumberText()
        {
            numberText = std::make_shared<Text>();
            numberText->setTranslateY(8 + BORDER);
            numberText->setFont(Font::font("monospaced", 25));
            numberText->setFill(Color::BLACK);
            numberText->setTextOrigin(VPos::TOP);
            numberText->setText(number);
            onNewNumber();
        }

        void createOperationText()
        {
            operationText = std::make_shared<Text>();
            operationText->setTranslateX(8 + BORDER);
            operationText->setTranslateY(13 + BORDER);
            operationText->setFont(Font::font("monospaced", 10));
            operationText->setFill(Color::BLACK);
            operationText->setTextOrigin(VPos::TOP);
            onNewOperation();
        }

        void createMemoryText()
        {
            memoryText = std::make_shared<Text>();
            memoryText->setTranslateX(8 + BORDER);
            memoryText->setTranslateY(24 + BORDER);
            memoryText->setFont(Font::font("monospaced", 10));
            memoryText->setFill(Color::BLACK);
            memoryText->setTextOrigin(VPos::TOP);
            onNewMemoryOperation();
        }

        void createKeys()
        {
            for (std::size_t i = 0; i < Util::KEY_CODES.size(); i++)
                for (std::size_t j = 0; j < Util::KEY_CODES[0].size(); j++)
                {
                    auto key = std::make_shared<Key>(Util::KEY_CODES[i][j]);
                    key->setTranslateX(background->getX() + (Key::WIDTH + 1) * static_cast<double>(j) + BORDER);
                    key->setTranslateY(background->getY() + (Key::HEIGHT + 1) * static_cast<double>(i) + BORDER + TR_Y);
                    key->setOnMousePressed([this, key = key.get()](MouseEvent&) { onKey(*key); });
                    keys[i * Util::KEY_CODES[0].size() + j] = key;
                }
        }

        void onKey(const Key& key)
        {
            const Code code = key.getCode();
            if (code.getValue() >= 0 && code.getValue() <= 9)
                onDigit(code);
            else if (code == Codes::M_PLUS || code == Codes::M_MINUS || code == Codes::M)
                onMemory(code);
            else if (code == Codes::DECIMAL)
                onDecimal();
            else if (code == Codes::EQUALS)
                onEquals();
            else if (code == Codes::CLEAR)
                onClear();
            else if (code == Codes::ADD || code == Codes::SUBTRACT || code == Codes::MULTIPLY || code == Codes::DIVIDE)
                onOperations(code);
            refreshDisplay();
        }

        void onDigit(Code code)
        {
            opActive = false;
            checkReset();
            std::string tempText = number;
            if (tempText == "0")
                tempText = "";
            number = tempText + std::to_string(code.getValue());
            refreshDisplay();
        }

        void onMemory(Code code)
        {
            double tempNum = 0.0f;
            parseDouble(number, tempNum);
            if (code == Codes::M)
            {
                if (opCode == -1)
                    opNum1 = memNum;
                else
                    opNum2 = memNum;
                number = cnaui::detail::javaText(memNum);
                return;
            }
            if (code == Codes::M_PLUS)
            {
                memory = "M";
                memNum = memNum + tempNum;
            }
            else if (code == Codes::M_MINUS)
            {
                memory = "M";
                memNum = memNum - tempNum;
            }
            opCode = -1;
            reset = true;
            decimal = false;
            operation = "";
        }

        void onDecimal()
        {
            opActive = false;
            checkReset();
            if (!decimal)
            {
                number += ".";
                decimal = true;
            }
        }

        void onEquals()
        {
            performMathsOperation(!operation.empty());
            reset = true;
            decimal = false;
            operation = "";
            opActive = false;
        }

        void onClear()
        {
            reset = true;
            decimal = false;
            opCode = -1;
            opNum1 = opNum2 = memNum = 0;
            number = "0";
            operation = "";
            opActive = false;
        }

        void onOperations(Code code)
        {
            if (operation.empty())
                opCode = -1;
            operation = code.getText();
            if (opActive)
            {
                opCode = code.getValue();
                return;
            }
            opActive = true;
            if (opCode == -1)
            {
                parseDouble(number, opNum1);
                reset = true;
            }
            else
                performMathsOperation(true);
            opCode = code.getValue();
            decimal = false;
        }

        void checkReset()
        {
            if (reset)
            {
                number = "";
                reset = false;
            }
        }

        void refreshDisplay()
        {
            onNewNumber();
            onNewOperation();
            onNewMemoryOperation();
        }

        /// @param getOpNum2 false, if the last operation should be performed again, true otherwise
        void performMathsOperation(bool getOpNum2)
        {
            reset = true;
            if (getOpNum2)
                parseDouble(number, opNum2);
            if (opCode == Codes::DIVIDE.getValue())
                opNum1 = opNum1 / opNum2;
            else if (opCode == Codes::MULTIPLY.getValue())
                opNum1 = opNum1 * opNum2;
            else if (opCode == Codes::ADD.getValue())
                opNum1 = opNum1 + opNum2;
            else if (opCode == Codes::SUBTRACT.getValue())
                opNum1 = opNum1 - opNum2;
            number = cnaui::detail::javaText(opNum1);
        }

        void onNewOperation() { operationText->setText(operation); }

        void onNewNumber()
        {
            formatNumber();
            numberText->setText(number);
            numberText->setTranslateX(WIDHT - numberText->getLayoutBounds().getWidth() - 20);
        }

        void onNewMemoryOperation()
        {
            if (memNum != 0)
                memory = "M";
            else
                memory = "";
            memoryText->setText(memory);
        }

        void formatNumber()
        {
            if (number.find('.') != std::string::npos)
            {
                if (const auto eIndex = number.find('E'); eIndex != std::string::npos)
                {
                    const std::string eTemp = number.substr(eIndex);
                    if (number.size() > MAX_DIGITS)
                        number = number.substr(0, MAX_DIGITS - eTemp.size()) + eTemp;
                }
            }
            if (number == ".")
                number = "0.";
            if (number.size() > MAX_DIGITS)
                number = number.substr(0, MAX_DIGITS);
        }

        void processKeyEvent(KeyEvent& e)
        {
            const std::string text = e.getText();
            // The original's chain of ten comparisons, "0" to "9".
            constexpr std::array<Code, 10> digits = {Codes::DIGIT_0, Codes::DIGIT_1, Codes::DIGIT_2, Codes::DIGIT_3, Codes::DIGIT_4,
                                                     Codes::DIGIT_5, Codes::DIGIT_6, Codes::DIGIT_7, Codes::DIGIT_8, Codes::DIGIT_9};
            if (text.size() == 1 && text[0] >= '0' && text[0] <= '9')
                onDigit(digits[static_cast<std::size_t>(text[0] - '0')]);
            else if (text == "+")
                onOperations(Codes::ADD);
            else if (text == "-")
                onOperations(Codes::SUBTRACT);
            else if (text == "*")
                onOperations(Codes::MULTIPLY);
            else if (text == "/")
                onOperations(Codes::DIVIDE);
            else if (text == ".")
                onDecimal();
            else if (text == "=")
                onEquals();
            switch (e.getCode())
            {
            case KeyCode::DELETE:
                onClear();
                break;
            case KeyCode::LEFT:
                selIndex--;
                if (selIndex < 0)
                    selIndex = 19;
                setSelKey(selIndex);
                break;
            case KeyCode::RIGHT:
                selIndex++;
                if (selIndex > 19)
                    selIndex = 0;
                setSelKey(selIndex);
                break;
            case KeyCode::UP:
                selIndex = selIndex - 4;
                if (selIndex < 0)
                    selIndex = 20 + selIndex;
                setSelKey(selIndex);
                break;
            case KeyCode::DOWN:
                selIndex = selIndex + 4;
                if (selIndex > 19)
                    selIndex = selIndex - 20;
                setSelKey(selIndex);
                break;
            case KeyCode::ENTER:
                if (keyNavigatorActive)
                    onKey(*keys[static_cast<std::size_t>(selIndex)]);
                else
                    onEquals();
                break;
            case KeyCode::ESCAPE:
                clearSelKey();
                break;
            default:
                break;
            }
            refreshDisplay();
        }

        void setSelKey(int index)
        {
            for (const auto& key : keys)
                key->setCellStroke(false);
            keys[static_cast<std::size_t>(index)]->setCellStroke(true);
            keyNavigatorActive = true;
        }

        void clearSelKey()
        {
            for (const auto& key : keys)
                key->setCellStroke(false);
            keyNavigatorActive = false;
        }
    };

    /// A calculator that performs simple math exercises.
    class CalculatorApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override { return std::make_shared<Calculator>(); }
    };

    const ensemble::Registration registration("Graphics 2d", "Calculator", [] { return std::make_shared<CalculatorApp>(); });
}
