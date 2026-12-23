// SPDX-License-Identifier: BSD-3-Clause
// SpinnerApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/spinner/SpinnerApp.java.
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/collections/FXCollections.hpp>
#include <CNAUI/scene/control/Spinner.hpp>
#include <CNAUI/scene/control/SpinnerValueFactory.hpp>
#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/layout/TilePane.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using cnaui::geometry::Pos;
namespace playground = ensemble::playground;

namespace
{
    /// A sample that demonstrates the Spinner control. Java gives raw spinners value factories of three types; a spinner of
    /// C++ has the type of its values.
    class SpinnerApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            const std::string styles[] = {
                "spinner",  // defaults to arrows on right stacked vertically
                Spinner<int>::STYLE_CLASS_ARROWS_ON_RIGHT_HORIZONTAL,
                Spinner<int>::STYLE_CLASS_ARROWS_ON_LEFT_VERTICAL,
                Spinner<int>::STYLE_CLASS_ARROWS_ON_LEFT_HORIZONTAL,
                Spinner<int>::STYLE_CLASS_SPLIT_ARROWS_VERTICAL,
                Spinner<int>::STYLE_CLASS_SPLIT_ARROWS_HORIZONTAL
            };

            auto tilePane = std::make_shared<TilePane>();
            tilePane->setPrefColumns(6);     //preferred columns
            tilePane->setPrefRows(3);        //preferred rows
            tilePane->setHgap(20);
            tilePane->setVgap(30);
            auto root = std::make_shared<Pane>();
            root->setMinSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);
            root->setMaxSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);

            for (const auto& style : styles)
            {
                /* Integer spinners */
                auto svf = std::make_shared<IntegerSpinnerValueFactory>(1, 99);
                auto sp = std::make_shared<Spinner<int>>();
                sp->setValueFactory(svf);
                sp->getStyleClass().add(style);
                sp->setPrefWidth(80);
                tilePane->getChildren().add(sp);
            }

            for (const auto& style : styles)
            {
                /* Double spinners */
                auto svf = std::make_shared<DoubleSpinnerValueFactory>(0.0, 1.0, 0.5, 0.01);
                auto sp = std::make_shared<Spinner<double>>();
                sp->setValueFactory(svf);
                sp->getStyleClass().add(style);
                sp->setPrefWidth(90);
                tilePane->getChildren().add(sp);
            }

            for (const auto& style : styles)
            {
                /* String spinners */
                auto items = cnaui::collections::FXCollections::observableArrayList<std::string>("Grace", "Matt", "Katie");
                auto svf = std::make_shared<ListSpinnerValueFactory<std::string>>(items);
                auto sp = std::make_shared<Spinner<std::string>>();
                sp->setValueFactory(svf);
                sp->setPrefWidth(100);
                sp->getStyleClass().add(style);
                tilePane->getChildren().add(sp);
            }

            root->getChildren().add(tilePane);
            return root;
        }
    };

    const ensemble::Registration registration("Controls", "SpinnerApp", [] { return std::make_shared<SpinnerApp>(); });
}
