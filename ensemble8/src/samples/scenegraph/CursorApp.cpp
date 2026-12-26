// SPDX-License-Identifier: BSD-3-Clause
// CursorApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/scenegraph/events/cursor/CursorApp.java.
#include <memory>

#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/Cursor.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/layout/TilePane.hpp>

#include "../../Sample.hpp"

using namespace cnaui;
using namespace cnaui::scene;

namespace
{
    /// A sample that demonstrates changing the cursor icon.
    class CursorApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto tilePaneRoot = std::make_shared<layout::TilePane>(5, 5);
            tilePaneRoot->setMinSize(layout::TilePane::USE_PREF_SIZE, layout::TilePane::USE_PREF_SIZE);
            tilePaneRoot->setMaxSize(layout::TilePane::USE_PREF_SIZE, layout::TilePane::USE_PREF_SIZE);
            tilePaneRoot->setHgap(2);
            tilePaneRoot->setVgap(2);
            for (const Cursor& cursor : {Cursor::DEFAULT, Cursor::CROSSHAIR, Cursor::TEXT, Cursor::WAIT, Cursor::SW_RESIZE, Cursor::SE_RESIZE, Cursor::NW_RESIZE,
                                         Cursor::NE_RESIZE, Cursor::N_RESIZE, Cursor::S_RESIZE, Cursor::W_RESIZE, Cursor::E_RESIZE, Cursor::OPEN_HAND,
                                         Cursor::CLOSED_HAND, Cursor::HAND, Cursor::DISAPPEAR, Cursor::MOVE, Cursor::H_RESIZE, Cursor::V_RESIZE, Cursor::NONE})
                tilePaneRoot->getChildren().add(createBox(cursor));
            return tilePaneRoot;
        }

    private:
        static std::shared_ptr<Node> createBox(const Cursor& cursor)
        {
            auto label = std::make_shared<control::Label>(cursor.toString());
            label->setAlignment(geometry::Pos::CENTER);
            label->setPrefSize(85, 65);
            label->setStyle("-fx-border-color: #aaaaaa; -fx-background-color: #dddddd;");
            label->setCursor(cursor);
            return label;
        }
    };

    const ensemble::Registration registration("Scenegraph/Events", "Cursor", [] { return std::make_shared<CursorApp>(); });
}
