// SPDX-License-Identifier: MIT
// HTMLEditorDemo.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../../LICENSE) shows an HTMLEditor,
// which is drawn by a WebView. CNAUI has neither (decision 12 of CNAUI, Media and web), so this sample says so instead.
#include <memory>

#include <CNAUI/scene/control/Label.hpp>

#include "../Samples.hpp"

using namespace cnaui::scene::control;

namespace samples
{
    namespace
    {
        class HTMLEditorDemo final : public Sample
        {
        public:
            HTMLEditorDemo() : Sample("HTMLEditor") {}

            void buildDemo(cnaui::scene::layout::Pane& container, Console) override
            {
                auto missing = std::make_shared<Label>("An HTMLEditor needs a WebView, which CNAUI does not have.");
                missing->setWrapText(true);
                container.getChildren().add(missing);
            }
        };
    }

    SamplePtr makeHTMLEditorDemo() { return std::make_shared<HTMLEditorDemo>(); }
}
