// SPDX-License-Identifier: BSD-3-Clause
// ScrollBarApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/scrollbar/ScrollBarApp.java.
#include <memory>

#include <CNAUI/geometry/Orientation.hpp>
#include <CNAUI/scene/Group.hpp>
#include <CNAUI/scene/control/ScrollBar.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Circle.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::shape;
using cnaui::scene::paint::Color;

namespace
{
    /// A sample showing horizontal and vertical scroll bars.
    class ScrollBarApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto bg = std::make_shared<Rectangle>(xBarWidth + yBarWidth,
                                                  xBarHeight + yBarHeight,
                                                  Color::rgb(90, 90, 90));
            auto box = std::make_shared<Rectangle>(100, 100, Color::rgb(150, 150, 150));
            box->setTranslateX(147);
            box->setTranslateY(147);

            // create moveable circle
            circle = std::make_shared<Circle>(45, 45, circleRadius, Color::rgb(90, 210, 210));
            circle->setOpacity(0.4);
            circle->relocate(0, 15);

            // create horizontal scrollbar
            xscrollBar = horizontalScrollBar();
            xscrollBar->setUnitIncrement(20.0);
            xscrollBar->valueProperty().addListener([this](const auto&, double, double) {
                // changes the x position of the circle
                setScrollValueX(xscrollBar->getValue(), *circle);
            });

            // create vertical scrollbar
            yscrollBar = verticalScrollBar();
            yscrollBar->setUnitIncrement(20.0);
            yscrollBar->valueProperty().addListener([this](const auto&, double, double) {
                // changes the y position of the circle
                setScrollValueY(yscrollBar->getValue(), *circle);
            });

            //shift position of vertical scrollbar to right side of scene
            yscrollBar->setTranslateX(yBarHeight);
            yscrollBar->setTranslateY(yBarWidth);
            yscrollBar->setOrientation(cnaui::geometry::Orientation::VERTICAL);

            auto group = std::make_shared<Group>();
            group->getChildren().addAll(bg, box, circle, xscrollBar, yscrollBar);
            return group;
        }

    private:
        std::shared_ptr<Circle> circle;
        std::shared_ptr<ScrollBar> xscrollBar;
        std::shared_ptr<ScrollBar> yscrollBar;
        double xscrollValue = 0;
        double yscrollValue = 15;
        static constexpr int xBarWidth = 393;
        static constexpr int xBarHeight = 15;
        static constexpr int yBarWidth = 15;
        static constexpr int yBarHeight = 393;
        static constexpr int circleRadius = 90;

        // Create a ScrollBar with given parameters
        static std::shared_ptr<ScrollBar> horizontalScrollBar()
        {
            auto scrollBar = std::make_shared<ScrollBar>();
            scrollBar->setMinSize(-1, -1);
            scrollBar->setPrefSize(xBarWidth, xBarHeight);
            scrollBar->setMaxSize(xBarWidth, xBarHeight);
            scrollBar->setVisibleAmount(50);
            scrollBar->setMax(xBarWidth - (2 * circleRadius));
            return scrollBar;
        }

        // Create a ScrollBar with given parameters
        static std::shared_ptr<ScrollBar> verticalScrollBar()
        {
            auto scrollBar = std::make_shared<ScrollBar>();
            scrollBar->setMinSize(-1, -1);
            scrollBar->setPrefSize(yBarWidth, yBarHeight);
            scrollBar->setMaxSize(yBarWidth, yBarHeight);
            scrollBar->setVisibleAmount(50);
            scrollBar->setMax(yBarHeight - (2 * circleRadius));
            return scrollBar;
        }

        // Updates x values
        void setScrollValueX(double v, Circle& c)
        {
            xscrollValue = v;
            c.relocate(xscrollValue, yscrollValue);
        }

        // Updates x values
        void setScrollValueY(double v, Circle& c)
        {
            yscrollValue = v + xBarHeight;
            c.relocate(xscrollValue, yscrollValue);
        }
    };

    const ensemble::Registration registration("Controls", "ScrollBar", [] { return std::make_shared<ScrollBarApp>(); });
}
