// SPDX-License-Identifier: BSD-3-Clause
// ProgressIndicatorApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/controls/progressindicator/ProgressIndicatorApp.java.
#include <format>
#include <memory>
#include <string>

#include <CNAUI/animation/KeyFrame.hpp>
#include <CNAUI/animation/KeyValue.hpp>
#include <CNAUI/animation/Timeline.hpp>
#include <CNAUI/beans/binding/Bindings.hpp>
#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/control/ProgressIndicator.hpp>
#include <CNAUI/scene/layout/GridPane.hpp>
#include <CNAUI/util/Duration.hpp>

#include "../../Sample.hpp"

using namespace cnaui::animation;
using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using cnaui::util::Duration;

namespace
{
    /// A sample that demonstrates the Progress Indicator control in various modes.
    class ProgressIndicatorApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto gridPane = std::make_shared<GridPane>();

            auto p1 = std::make_shared<ProgressIndicator>();
            p1->setPrefSize(50, 50);

            auto p2 = std::make_shared<ProgressIndicator>(0.25);
            p2->setPrefSize(50, 50);

            auto p3 = std::make_shared<ProgressIndicator>(0.5);
            p3->setPrefSize(50, 50);

            auto p4 = std::make_shared<ProgressIndicator>(1.0);
            p4->setPrefSize(50, 50);

            // styled ProgressIndicator
            auto p5 = std::make_shared<ProgressIndicator>();
            p5->setPrefSize(100, 100);
            p5->styleProperty().bind(cnaui::beans::binding::Bindings::createStringBinding(
                    [p5 = p5.get()]() -> std::string {
                        const double percent = p5->getProgress();
                        if (percent < 0)
                            // progress bar went indeterminate
                            return ""; // null in Java
                        //
                        // poor man's gradient for stops: red, yellow 50%, green
                        // Based on http://en.wikibooks.org/wiki/Color_Theory/Color_gradient#Linear_RGB_gradient_with_6_segments
                        //
                        const double m = (2.0 * percent);
                        const int n = static_cast<int>(m);
                        const double f = m - n;
                        const int t = static_cast<int>(255 * f);
                        int r = 0, g = 0, b = 0;
                        switch (n)
                        {
                        case 0:
                            r = 255;
                            g = t;
                            b = 0;
                            break;
                        case 1:
                            r = 255 - t;
                            g = 255;
                            b = 0;
                            break;
                        case 2:
                            r = 0;
                            g = 255;
                            b = 0;
                            break;
                        }
                        const std::string style = std::format("-fx-progress-color: rgb({},{},{})", r, g, b);
                        return style;
                    },
                    p5->progressProperty()));

            // animate the styled ProgressIndicator
            timeline->setCycleCount(Timeline::INDEFINITE);
            timeline->setAutoReverse(true);

            const KeyValue kv0(p5->progressProperty(), 0);
            const KeyValue kv1(p5->progressProperty(), 1);
            const KeyFrame kf0(Duration::ZERO, kv0);
            const KeyFrame kf1(Duration::millis(3000), kv1);

            timeline->getKeyFrames().addAll(kf0, kf1);

            gridPane->add(p1, 1, 0);
            gridPane->add(p2, 0, 1);
            gridPane->add(p3, 1, 1);
            gridPane->add(p4, 2, 1);
            gridPane->add(p5, 1, 2);

            gridPane->setHgap(20);
            gridPane->setVgap(20);
            gridPane->setAlignment(cnaui::geometry::Pos::CENTER);

            return gridPane;
        }

        void play() override { timeline->play(); }
        void stop() override { timeline->stop(); }

    private:
        const std::shared_ptr<Timeline> timeline = std::make_shared<Timeline>();
    };

    const ensemble::Registration registration("Controls", "Progress Indicator", [] { return std::make_shared<ProgressIndicatorApp>(); });
}
