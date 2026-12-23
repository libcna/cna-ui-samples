// SPDX-License-Identifier: BSD-3-Clause
// ChoiceBoxApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/choicebox/ChoiceBoxApp.java.
#include <memory>
#include <string>

#include <CNAUI/scene/control/ChoiceBox.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;

namespace
{
    /// An example of a ChoiceBox with several options. The ChoiceBox control displays a default or current selection, with
    /// an icon to click that expands the list for a selection.
    class ChoiceBoxApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto cb = std::make_shared<ChoiceBox<std::string>>(); // a raw ChoiceBox in Java, of texts
            cb->getItems().addAll("Dog", "Cat", "Horse");
            cb->getSelectionModel()->selectFirst();
            return cb;
        }
    };

    const ensemble::Registration registration("Controls", "ChoiceBox", [] { return std::make_shared<ChoiceBoxApp>(); });
}
