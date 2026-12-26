// SPDX-License-Identifier: BSD-3-Clause
// KeyStrokeMotionApp.java and LettersPane.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD
// 3-Clause, see ../../../LICENSE), ported to CNAUI. The originals are in
// java/ensemble/samples/scenegraph/events/keystrokemotion/.
#include <memory>
#include <random>
#include <string>

#include <CNAUI/animation/Interpolator.hpp>
#include <CNAUI/animation/KeyFrame.hpp>
#include <CNAUI/animation/KeyValue.hpp>
#include <CNAUI/animation/Timeline.hpp>
#include <CNAUI/geometry/VPos.hpp>
#include <CNAUI/scene/effect/Effects.hpp>
#include <CNAUI/scene/input/InputEvents.hpp>
#include <CNAUI/scene/layout/Region.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/text/Font.hpp>
#include <CNAUI/scene/text/Text.hpp>
#include <CNAUI/util/Duration.hpp>

#include "../../Sample.hpp"

using namespace cnaui;
using namespace cnaui::scene;
using namespace cnaui::animation;
using cnaui::scene::paint::Color;

namespace
{
    /// A region that shows each key pressed in it as a large letter that moves away and fades.
    class LettersPane final : public layout::Region
    {
    public:
        LettersPane()
        {
            setId("LettersPane");
            setPrefSize(240, 240);
            setFocusTraversable(true);
            setOnMousePressed([this](input::MouseEvent& me) {
                requestFocus();
                me.consume();
            });
            setOnKeyPressed([this](input::KeyEvent& ke) {
                createLetter(ke.getText());
                ke.consume();
            });
            // create press keys text
            pressText = std::make_shared<text::Text>("Press Keys");
            pressText->setTextOrigin(geometry::VPos::TOP);
            pressText->setFont(text::Font(text::Font::getDefault().getFamily(), 20));
            pressText->setLayoutY(5);
            pressText->setFill(Color::rgb(80, 80, 80));
            auto effect = std::make_shared<effect::DropShadow>();
            effect->setRadius(0);
            effect->setOffsetY(1);
            effect->setColor(Color::WHITE);
            pressText->setEffect(effect);
            getChildren().add(pressText);
        }

    protected:
        void layoutChildren() override
        {
            // center press keys text
            pressText->setLayoutX((getWidth() - pressText->getLayoutBounds().getWidth()) / 2);
        }

    private:
        std::shared_ptr<text::Text> pressText;

        void createLetter(const std::string& c)
        {
            const text::Font font(text::Font::getDefault().getFamily(), 200);
            auto letter = std::make_shared<text::Text>(c);
            letter->setFill(Color::BLACK);
            letter->setFont(font);
            letter->setTextOrigin(geometry::VPos::TOP);
            letter->setTranslateX((getWidth() - letter->getBoundsInLocal().getWidth()) / 2);
            letter->setTranslateY((getHeight() - letter->getBoundsInLocal().getHeight()) / 2);
            getChildren().add(letter);
            // over 3 seconds move letter to random position and fade it out
            const auto interp = Interpolator::SPLINE(0.295, 0.800, 0.305, 1.000);
            auto timeline = std::make_shared<Timeline>();
            Node* self = letter.get();
            timeline->getKeyFrames().add(KeyFrame(util::Duration::seconds(3),
                                                  [this, self](event::ActionEvent&) {
                                                      // we are done remove us from scene
                                                      for (int i = 0; i < getChildren().size(); ++i)
                                                          if (getChildren().get(i).get() == self)
                                                          {
                                                              getChildren().removeAt(i);
                                                              break;
                                                          }
                                                  },
                                                  KeyValue(letter->translateXProperty(), getRandom(0.0F, getWidth() - letter->getBoundsInLocal().getWidth()), interp),
                                                  KeyValue(letter->translateYProperty(), getRandom(0.0F, getHeight() - letter->getBoundsInLocal().getHeight()), interp),
                                                  KeyValue(letter->opacityProperty(), 0.0)));
            timeline->play();
        }

        static float getRandom(double min, double max)
        {
            static std::mt19937 random{std::random_device{}()};
            return static_cast<float>(std::uniform_real_distribution<float>(0, 1)(random) * (max - min) + min);
        }
    };

    /// An example of animation generated from key events. Click the grey area to give it focus and try typing letters.
    class KeyStrokeMotionApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            lettersPane = std::make_shared<LettersPane>();
            return lettersPane;
        }

    private:
        std::shared_ptr<LettersPane> lettersPane;
    };

    const ensemble::Registration registration("Scenegraph/Events", "Key Stroke Motion", [] { return std::make_shared<KeyStrokeMotionApp>(); });
}
