// SPDX-License-Identifier: BSD-3-Clause
// TextFormatterApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/text/textformatter/TextFormatterApp.java.
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/beans/property/Properties.hpp>
#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/control/TextField.hpp>
#include <CNAUI/scene/control/TextFormatter.hpp>
#include <CNAUI/util/converter/CurrencyStringConverter.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using cnaui::geometry::Pos;
namespace playground = ensemble::playground;

namespace
{
    /// Demonstrates a TextField control with a TextFormatter that filters and formats the content.
    class TextFormatterApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            // NumberFormat.getCurrencyInstance() and a FormatStringConverter of it, in the locale en-US: C++ has no
            // currency of a locale
            auto converter = std::make_shared<cnaui::util::converter::CurrencyStringConverter>();
            formatter = std::make_shared<TextFormatter<double>>(converter);
            formatter->valueProperty().bindBidirectional(price);
            auto text = std::make_shared<TextField>();
            text->setTextFormatter(formatter);
            text->setMaxSize(140, TextField::USE_COMPUTED_SIZE);
            return text;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                playground::number("price", price, 0, 10000),
            };
        }

    private:
        cnaui::beans::property::DoubleProperty price{this, "price", 1200.555};
        std::shared_ptr<TextFormatter<double>> formatter;
    };

    const ensemble::Registration registration("Controls/Text", "Text Formatter", [] { return std::make_shared<TextFormatterApp>(); });
}
