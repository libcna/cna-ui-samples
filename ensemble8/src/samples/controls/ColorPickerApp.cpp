// SPDX-License-Identifier: BSD-3-Clause
// ColorPickerApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/colorpicker/ColorPickerApp.java.
#include <algorithm>
#include <cctype>
#include <format>
#include <memory>
#include <string>

#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/ColorPicker.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/layout/VBox.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/text/Font.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using cnaui::geometry::Pos;

namespace
{
    /// A sample that demonstrates the ColorPicker.
    class ColorPickerApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto colorPicker = std::make_shared<ColorPicker>(cnaui::scene::paint::Color::GREEN);
            auto coloredText = std::make_shared<Label>("Colors");
            coloredText->setFont(cnaui::scene::text::Font(53));
            auto coloredButton = std::make_shared<Button>("Colored Control");
            const auto c = colorPicker->getValue();
            coloredText->setTextFill(c);
            coloredButton->setStyle(createRGBString(c));

            colorPicker->setOnAction([colorPicker = colorPicker.get(), coloredText = coloredText.get(), coloredButton = coloredButton.get()] {
                const auto newColor = colorPicker->getValue();
                coloredText->setTextFill(newColor);
                coloredButton->setStyle(createRGBString(newColor));
            });

            auto outerVBox = std::make_shared<VBox>(coloredText, coloredButton, colorPicker);
            outerVBox->setAlignment(Pos::CENTER);
            outerVBox->setSpacing(20);
            outerVBox->setMaxSize(VBox::USE_PREF_SIZE, VBox::USE_PREF_SIZE);
            return outerVBox;
        }

    private:
        // String.format("%f") of Java writes six places
        static std::string createRGBString(const cnaui::scene::paint::Color& c)
        {
            return std::format("-fx-base: rgb({:.6f},{:.6f},{:.6f});", (c.getRed() * 255),
                               (c.getGreen() * 255), (c.getBlue() * 255));
        }
    };

    const ensemble::Registration registration("Controls", "ColorPicker", [] { return std::make_shared<ColorPickerApp>(); });
}
