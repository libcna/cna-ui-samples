// SPDX-License-Identifier: BSD-3-Clause
// TextFieldApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/text/textfield/TextFieldApp.java.
#include <memory>
#include <string>

#include <CNAUI/scene/control/TextField.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;

namespace
{
    /// Demonstrates a TextField control that allows you to enter text.
    class TextFieldApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto text = std::make_shared<TextField>("Text");
            text->setMaxSize(140, TextField::USE_COMPUTED_SIZE);
            return text;
        }
    };

    const ensemble::Registration registration("Controls/Text", "Text Field", [] { return std::make_shared<TextFieldApp>(); });
}
