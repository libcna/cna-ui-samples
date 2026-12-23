// SPDX-License-Identifier: BSD-3-Clause
// TilePaneApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE), ported to
// CNAUI. The original is java/ensemble/samples/layout/tilepane/TilePaneApp.java.
#include <memory>
#include <string>

#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/layout/TilePane.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::image;
using namespace cnaui::scene::layout;
using cnaui::geometry::Pos;

namespace
{
    /// An example of a TilePane layout.
    class TilePaneApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<Pane>();
            root->setPrefSize(245, 100);
            root->setMinSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);
            root->setMaxSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);

            auto tilePane = std::make_shared<TilePane>();
            tilePane->setPrefColumns(2); //preferred columns
            tilePane->setAlignment(Pos::CENTER);

            const std::string IMAGE = "/ensemble/samples/shared-resources/icon-48x48.png";
            auto ICON_48 = std::make_shared<Image>(ensemble::resource(IMAGE));

            std::shared_ptr<Button> buttons[6];
            for (int j = 0; j < 6; j++)
            {
                buttons[j] = std::make_shared<Button>("button" + std::to_string(j + 1), std::make_shared<ImageView>(ICON_48));
                tilePane->getChildren().add(buttons[j]);
            }
            root->getChildren().add(tilePane);
            return root;
        }
    };

    const ensemble::Registration registration("Layout", "TilePane", [] { return std::make_shared<TilePaneApp>(); });
}
