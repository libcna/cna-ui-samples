// SPDX-License-Identifier: BSD-3-Clause
// GridPaneApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/layout/gridpane/GridPaneApp.java.
#include <memory>
#include <string>

#include <CNAUI/geometry/HPos.hpp>
#include <CNAUI/geometry/Insets.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/control/Separator.hpp>
#include <CNAUI/scene/control/TextField.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/layout/GridPane.hpp>
#include <CNAUI/scene/layout/VBox.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::image;
using namespace cnaui::scene::layout;
using cnaui::geometry::HPos;
using cnaui::geometry::Insets;

namespace
{
    /// An example of a GridPane layout. There is more than one approach to using a GridPane. The code can specify which
    /// rows and/or columns should contain the content. Alternatively, the code can alter the constraints of the rows
    /// and/or columns themselves, either by specifying the preferred minimum or  maximum heights or widths, or by
    /// specifying the percentage of the GridPane that belongs to certain rows or columns.  Note that grid lines can be
    /// made visible to help in debugging.
    class GridPaneApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto vbox = std::make_shared<VBox>();

            const std::string percent = "Content placement by influencing row and column percentages.";
            auto gridPerCaption = std::make_shared<Label>(percent);
            gridPerCaption->setWrapText(true);
            auto gridPer = createGridPanePercentage();

            const std::string them = "Content placement by influencing the rows and columns themselves:";
            auto gridRCInfoCaption = std::make_shared<Label>(them);
            gridRCInfoCaption->setWrapText(true);
            auto gridRCInfo = createGridPaneRCInfo();

            const std::string specify = "Content placement by specifying rows and columns:";
            auto gridConstCaption = std::make_shared<Label>(specify);
            gridConstCaption->setWrapText(true);
            auto gridConst = createGridPaneConst();

            vbox->getChildren().addAll(gridPerCaption, gridPer, std::make_shared<Separator>());
            vbox->getChildren().addAll(gridRCInfoCaption, gridRCInfo, std::make_shared<Separator>());
            vbox->getChildren().addAll(gridConstCaption, gridConst);

            return vbox;
        }

    private:
        //The resulting GridPane places the child by influencing the rows and columns
        //via GridRowInfo and GridColumnInfo. This grid uses the percentages
        static std::shared_ptr<GridPane> createGridPanePercentage()
        {
            auto grid = std::make_shared<GridPane>();
            grid->setPadding(Insets(8, 8, 8, 8));

            auto rowinfo3 = std::make_shared<RowConstraints>();
            rowinfo3->setPercentHeight(50);

            auto colInfo2 = std::make_shared<ColumnConstraints>();
            colInfo2->setPercentWidth(25);

            auto colInfo3 = std::make_shared<ColumnConstraints>();
            colInfo3->setPercentWidth(50);

            grid->getRowConstraints().add(rowinfo3);//2*50 percent
            grid->getRowConstraints().add(rowinfo3);

            grid->getColumnConstraints().add(colInfo2); //25 percent
            grid->getColumnConstraints().add(colInfo3); //50 percent
            grid->getColumnConstraints().add(colInfo2); //25 percent

            auto condLabel = std::make_shared<Label>(" Member Name:");
            GridPane::setHalignment(condLabel, HPos::RIGHT);
            GridPane::setConstraints(condLabel, 0, 0);
            auto condValue = std::make_shared<Label>("MyName");
            GridPane::setMargin(condValue, Insets(0, 0, 0, 10));
            GridPane::setConstraints(condValue, 1, 0);

            auto acctLabel = std::make_shared<Label>("Member Number:");
            GridPane::setHalignment(acctLabel, HPos::RIGHT);
            GridPane::setConstraints(acctLabel, 0, 1);
            auto textBox = std::make_shared<TextField>("Your number");
            GridPane::setMargin(textBox, Insets(10, 10, 10, 10));
            GridPane::setConstraints(textBox, 1, 1);

            auto button = std::make_shared<Button>("Help");
            GridPane::setConstraints(button, 2, 1);
            GridPane::setMargin(button, Insets(10, 10, 10, 10));
            GridPane::setHalignment(button, HPos::CENTER);

            GridPane::setConstraints(condValue, 1, 0);
            grid->getChildren().addAll(condLabel, condValue, button, acctLabel, textBox);
            return grid;
        }

        // The resulting GridPane places the child by influencing the
        // rows and columns themselves
        // via GridRowInfo and GridColumnInfo. This grid uses the preferred
        // width/height and max/min width/height.
        static std::shared_ptr<GridPane> createGridPaneRCInfo()
        {
            auto grid = std::make_shared<GridPane>();
            grid->setPadding(Insets(8, 8, 8, 8));

            auto rowinfo = std::make_shared<RowConstraints>(40, 40, 40);
            auto colinfo = std::make_shared<ColumnConstraints>(90, 90, 90);

            for (int i = 0; i <= 2; i++)
                grid->getRowConstraints().add(rowinfo);

            for (int j = 0; j <= 2; j++)
                grid->getColumnConstraints().add(colinfo);

            auto category = std::make_shared<Label>("Category:");
            GridPane::setHalignment(category, HPos::RIGHT);
            auto categoryValue = std::make_shared<Label>("Coffee");
            auto company = std::make_shared<Label>("Type:");
            GridPane::setHalignment(company, HPos::RIGHT);
            auto companyValue = std::make_shared<Label>("Kona");
            auto rating = std::make_shared<Label>("Rating:");
            GridPane::setHalignment(rating, HPos::RIGHT);
            auto ratingValue = std::make_shared<Label>("Excellent");

            const std::string IMAGE = "/ensemble/samples/shared-resources/icon-48x48.png";
            auto ICON_48 = std::make_shared<Image>(ensemble::resource(IMAGE));
            auto imageView = std::make_shared<ImageView>(ICON_48);
            GridPane::setHalignment(imageView, HPos::CENTER);

            //Place content
            GridPane::setConstraints(category, 0, 0);
            GridPane::setConstraints(categoryValue, 1, 0);
            GridPane::setConstraints(company, 0, 1);
            GridPane::setConstraints(companyValue, 1, 1);
            GridPane::setConstraints(imageView, 2, 1);
            GridPane::setConstraints(rating, 0, 2);
            GridPane::setConstraints(ratingValue, 1, 2);
            grid->getChildren().addAll(category, categoryValue, company,
                                       companyValue, imageView, rating, ratingValue);
            return grid;
        }

        // Places child by specifying rows & columns in GridPane.setConstraints()
        static std::shared_ptr<GridPane> createGridPaneConst()
        {
            auto grid = std::make_shared<GridPane>();
            grid->setHgap(4);
            grid->setVgap(6);
            grid->setPadding(Insets(8, 8, 8, 8));
            grid->setGridLinesVisible(true);
            auto& content = grid->getChildren();

            auto label = std::make_shared<Label>("Name:");
            GridPane::setConstraints(label, 0, 0);
            GridPane::setHalignment(label, HPos::RIGHT);
            content.add(label);

            label = std::make_shared<Label>("John Q. Public");
            GridPane::setConstraints(label, 1, 0, 2, 1);
            GridPane::setHalignment(label, HPos::LEFT);
            content.add(label);

            label = std::make_shared<Label>("Address:");
            GridPane::setConstraints(label, 0, 1);
            GridPane::setHalignment(label, HPos::RIGHT);
            content.add(label);

            label = std::make_shared<Label>("12345 Main Street, Some City, CA");
            GridPane::setConstraints(label, 1, 1, 5, 1);
            GridPane::setHalignment(label, HPos::LEFT);
            content.add(label);

            return grid;
        }
    };

    const ensemble::Registration registration("Layout", "GridPane", [] { return std::make_shared<GridPaneApp>(); });
}
