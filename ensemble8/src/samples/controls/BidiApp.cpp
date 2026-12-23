// SPDX-License-Identifier: BSD-3-Clause
// BidiApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/text/bidi/BidiApp.java.
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/Group.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/text/Font.hpp>
#include <CNAUI/scene/text/Text.hpp>
#include <CNAUI/scene/text/TextFlow.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using cnaui::geometry::Pos;
namespace playground = ensemble::playground;

namespace
{
    /// Demonstrates bi-directional text.
    class BidiApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            using namespace cnaui::scene::text;
            const Font font("Tahoma", 48);

            text1 = std::make_shared<Text>("He said \u0627\u0644\u0633\u0644\u0627\u0645");
            text1->setFill(cnaui::scene::paint::Color::RED);
            text1->setFont(font);

            text2 = std::make_shared<Text>(" \u0639\u0644\u064a\u0643\u0645 to me.");
            text2->setFill(cnaui::scene::paint::Color::BLUE);
            text2->setFont(font);

            auto flow = std::make_shared<TextFlow>();
            flow->getChildren().addAll(text1, text2);
            return std::make_shared<Group>(flow);
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                playground::flag("He said... strikethrough", text1->strikethroughProperty()),
                playground::flag("He said... underline", text1->underlineProperty()),
                playground::paint("He said... fill", text1->fillProperty()),
                playground::number("He said... rotate", text1->rotateProperty(), -180, 180),
                // translateX and translateY have no range in the original; 0 to 100 is chosen here
                playground::number("He said... translateX", text1->translateXProperty(), 0, 100),
                playground::number("He said... translateY", text1->translateYProperty(), 0, 100),
                playground::flag("...to me. strikethrough", text2->strikethroughProperty()),
                playground::flag("...to me. underline", text2->underlineProperty()),
                playground::paint("...to me. fill", text2->fillProperty()),
                playground::number("...to me. rotate", text2->rotateProperty(), -180, 180),
                playground::number("...to me. translateX", text2->translateXProperty(), 0, 100),
                playground::number("...to me. translateY", text2->translateYProperty(), 0, 100),
            };
        }

    private:
        std::shared_ptr<cnaui::scene::text::Text> text1;
        std::shared_ptr<cnaui::scene::text::Text> text2;
    };

    const ensemble::Registration registration("Controls/Text", "Bidi", [] { return std::make_shared<BidiApp>(); });
}
