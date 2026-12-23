// SPDX-License-Identifier: BSD-3-Clause
// InsetTextApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/text/insettext/InsetTextApp.java.
#include <memory>
#include <string>

#include <CNAUI/scene/control/Label.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;

namespace
{
    /// A sample that shows styling of text through CSS.
    class InsetTextApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            const std::string insetTextCss = ensemble::resource("/ensemble/samples/controls/text/insettext/InsetText.css");
            auto label = std::make_shared<Label>("Label styled as a bar");
            label->setId("label1");
            label->getStylesheets().add(insetTextCss);
            return label;
        }
    };

    const ensemble::Registration registration("Controls/Text", "Inset Text", [] { return std::make_shared<InsetTextApp>(); });
}
