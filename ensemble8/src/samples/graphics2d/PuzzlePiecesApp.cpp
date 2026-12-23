// SPDX-License-Identifier: BSD-3-Clause
// PuzzlePiecesApp.java, Desk.java and Piece.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates;
// BSD 3-Clause, see ../../../LICENSE), ported to CNAUI. The originals are in java/ensemble/samples/graphics2d/puzzle/.
#include <memory>
#include <random>
#include <vector>

#include <CNAUI/animation/KeyFrame.hpp>
#include <CNAUI/animation/KeyValue.hpp>
#include <CNAUI/animation/Timeline.hpp>
#include <CNAUI/geometry/Insets.hpp>
#include <CNAUI/geometry/Point2D.hpp>
#include <CNAUI/scene/Parent.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/effect/Effects.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/input/MouseEvent.hpp>
#include <CNAUI/scene/layout/HBox.hpp>
#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/layout/VBox.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Circle.hpp>
#include <CNAUI/scene/shape/Ellipse.hpp>
#include <CNAUI/scene/shape/Path.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>
#include <CNAUI/util/Duration.hpp>

#include "../../Sample.hpp"

using namespace cnaui::animation;
using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::effect;
using namespace cnaui::scene::image;
using namespace cnaui::scene::input;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::paint;
using namespace cnaui::scene::shape;
using cnaui::geometry::Insets;
using cnaui::geometry::Point2D;
using cnaui::util::Duration;

namespace
{
    /// Represents a single jigsaw piece.
    class Piece final : public Parent
    {
    public:
        static constexpr int SIZE = 100;

        Piece(const std::shared_ptr<Image>& image, double correctX, double correctY, bool topTab, bool leftTab, bool bottomTab, bool rightTab, double deskWidth, double deskHeight)
            : correctX_(correctX), correctY_(correctY), hasTopTab(topTab), hasLeftTab(leftTab), hasBottomTab(bottomTab), hasRightTab(rightTab)
        {
            // configure clip
            pieceClip = createPiece();
            pieceClip->setFill(Color::WHITE);
            pieceClip->setStroke(nullptr);
            // add a stroke
            pieceStroke = createPiece();
            pieceStroke->setFill(nullptr);
            pieceStroke->setStroke(Color::BLACK);
            // create image view
            imageView->setImage(image);
            imageView->setClip(pieceClip);
            setFocusTraversable(true);
            getChildren().addAll(imageView, pieceStroke);
            // turn on caching so the jigsaw piece is fasr to draw when dragging
            setCache(true);
            // start in inactive state
            setInactive();

            // add listeners to support dragging
            setOnMousePressed([this](MouseEvent& me) {
                toFront();
                startDragX = getTranslateX();
                startDragY = getTranslateY();
                dragAnchor = Point2D(me.getSceneX(), me.getSceneY());
            });
            setOnMouseReleased([this](MouseEvent&) {
                if (getTranslateX() < (10) && getTranslateX() > (-10) && getTranslateY() < (10) && getTranslateY() > (-10))
                {
                    setTranslateX(0);
                    setTranslateY(0);
                    setInactive();
                }
            });
            setOnMouseDragged([this, deskWidth, deskHeight](MouseEvent& me) {
                const double newTranslateX = startDragX + me.getSceneX() - dragAnchor.getX();
                const double newTranslateY = startDragY + me.getSceneY() - dragAnchor.getY();
                const double minTranslateX = -45.0f - correctX_;
                const double maxTranslateX = (deskWidth - Piece::SIZE + 50.0f) - correctX_;
                const double minTranslateY = -30.0f - correctY_;
                const double maxTranslateY = (deskHeight - Piece::SIZE + 70.0f) - correctY_;
                if ((newTranslateX > minTranslateX) && (newTranslateX < maxTranslateX) && (newTranslateY > minTranslateY) && (newTranslateY < maxTranslateY))
                {
                    setTranslateX(newTranslateX);
                    setTranslateY(newTranslateY);
                }
            });
        }

        void setActive()
        {
            setDisable(false);
            setEffect(std::make_shared<DropShadow>());
            toFront();
        }

        void setInactive()
        {
            setEffect(nullptr);
            setDisable(true);
            toBack();
        }

        [[nodiscard]] double getCorrectX() const { return correctX_; }
        [[nodiscard]] double getCorrectY() const { return correctY_; }

    private:
        const double correctX_;
        const double correctY_;
        const bool hasTopTab;
        const bool hasLeftTab;
        const bool hasBottomTab;
        const bool hasRightTab;
        double startDragX = 0;
        double startDragY = 0;
        std::shared_ptr<Shape> pieceStroke;
        std::shared_ptr<Shape> pieceClip;
        const std::shared_ptr<ImageView> imageView = std::make_shared<ImageView>();
        Point2D dragAnchor;

        std::shared_ptr<Shape> createPiece()
        {
            std::shared_ptr<Shape> shape = createPieceRectangle();
            if (hasRightTab)
                shape = Shape::union_(*shape, *createPieceTab(69.5f, 0.0f, 10.0f, 17.5f, 50.0f, -12.5f, 11.5f, 25.0f, 56.25f, -14.0f, 6.25f, 56.25f, 14.0f, 6.25f));
            if (hasBottomTab)
                shape = Shape::union_(*shape, *createPieceTab(0.0f, 69.5f, 17.5f, 10.0f, -12.5f, 50.0f, 25.0f, 11.0f, -14.0f, 56.25f, 6.25f, 14.0f, 56.25f, 6.25f));
            if (hasLeftTab)
                shape = Shape::subtract(*shape, *createPieceTab(-31.0f, 0.0f, 10.0f, 17.5f, -50.0f, -12.5f, 11.0f, 25.0f, -43.75f, -14.0f, 6.25f, -43.75f, 14.0f, 6.25f));
            if (hasTopTab)
                shape = Shape::subtract(*shape, *createPieceTab(0.0f, -31.0f, 17.5f, 10.0f, -12.5f, -50.0f, 25.0f, 12.5f, -14.0f, -43.75f, 6.25f, 14.0f, -43.75f, 6.25f));
            shape->setTranslateX(correctX_);
            shape->setTranslateY(correctY_);
            shape->setLayoutX(50.0f);
            shape->setLayoutY(50.0f);
            return shape;
        }

        static std::shared_ptr<Rectangle> createPieceRectangle()
        {
            auto rec = std::make_shared<Rectangle>();
            rec->setX(-50);
            rec->setY(-50);
            rec->setWidth(SIZE);
            rec->setHeight(SIZE);
            return rec;
        }

        static std::shared_ptr<Shape> createPieceTab(double eclipseCenterX, double eclipseCenterY, double eclipseRadiusX, double eclipseRadiusY, double rectangleX, double rectangleY,
                                                     double rectangleWidth, double rectangleHeight, double circle1CenterX, double circle1CenterY, double circle1Radius,
                                                     double circle2CenterX, double circle2CenterY, double circle2Radius)
        {
            const Ellipse e(eclipseCenterX, eclipseCenterY, eclipseRadiusX, eclipseRadiusY);
            const Rectangle r(rectangleX, rectangleY, rectangleWidth, rectangleHeight);
            std::shared_ptr<Shape> tab = Shape::union_(e, r);
            const Circle c1(circle1CenterX, circle1CenterY, circle1Radius);
            tab = Shape::subtract(*tab, c1);
            const Circle c2(circle2CenterX, circle2CenterY, circle2Radius);
            tab = Shape::subtract(*tab, c2);
            return tab;
        }
    };

    /// Node that represents the playing area/desktop where the puzzle pieces sit
    class Desk final : public Pane
    {
    public:
        Desk(int numOfColumns, int numOfRows)
        {
            setStyle("-fx-background-color: #cccccc; "
                     "-fx-border-color: #464646; "
                     "-fx-effect: innershadow( two-pass-box , rgba(0,0,0,0.8) , 15, 0.0 , 0 , 4 );");
            const double DESK_WIDTH = Piece::SIZE * numOfColumns;
            const double DESK_HEIGHT = Piece::SIZE * numOfRows;
            setPrefSize(DESK_WIDTH, DESK_HEIGHT);
            setMaxSize(DESK_WIDTH, DESK_HEIGHT);
            autosize();
            // create path for lines
            auto grid = std::make_shared<Path>();
            grid->setStroke(Color::rgb(70, 70, 70));
            getChildren().add(grid);
            // create vertical lines
            for (int col = 0; col < numOfColumns - 1; col++)
                grid->getElements().addAll(std::make_shared<MoveTo>(Piece::SIZE + Piece::SIZE * col, 5), std::make_shared<LineTo>(Piece::SIZE + Piece::SIZE * col, Piece::SIZE * numOfRows - 5));
            // create horizontal lines
            for (int row = 0; row < numOfRows - 1; row++)
                grid->getElements().addAll(std::make_shared<MoveTo>(5, Piece::SIZE + Piece::SIZE * row), std::make_shared<LineTo>(Piece::SIZE * numOfColumns - 5, Piece::SIZE + Piece::SIZE * row));
        }

    protected:
        void layoutChildren() override {}
    };

    /// A sample in which an image is broken into pieces to create a jigsaw puzzle.
    class PuzzlePiecesApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            // load puzzle image
            const auto image = std::make_shared<Image>(ensemble::resource("/ensemble/samples/shared-resources/PuzzlePieces-picture.jpg"));
            const int numOfColumns = static_cast<int>(image->getWidth() / Piece::SIZE);
            const int numOfRows = static_cast<int>(image->getHeight() / Piece::SIZE);
            // create desk
            auto desk = std::make_shared<Desk>(numOfColumns, numOfRows);
            // create puzzle pieces
            for (int col = 0; col < numOfColumns; col++)
                for (int row = 0; row < numOfRows; row++)
                {
                    const int x = col * Piece::SIZE;
                    const int y = row * Piece::SIZE;
                    pieces.push_back(std::make_shared<Piece>(image, x, y, row > 0, col > 0, row < numOfRows - 1, col < numOfColumns - 1, desk->getWidth(), desk->getHeight()));
                }
            for (const auto& piece : pieces)
                desk->getChildren().add(piece);

            // create button box
            auto shuffleButton = std::make_shared<Button>("Shuffle");
            shuffleButton->setStyle("-fx-font-size: 2em;");
            shuffleButton->setOnAction([this, desk = desk.get()] {
                if (timeline)
                    timeline->stop();
                timeline = std::make_shared<Timeline>();
                for (const auto& piece : pieces)
                {
                    piece->setActive();
                    const double shuffleX = random() * (desk->getWidth() - Piece::SIZE + 48.0f) - 24.0f - piece->getCorrectX();
                    const double shuffleY = random() * (desk->getHeight() - Piece::SIZE + 30.0f) - 15.0f - piece->getCorrectY();
                    timeline->getKeyFrames().add(KeyFrame(Duration::seconds(1), KeyValue(piece->translateXProperty(), shuffleX), KeyValue(piece->translateYProperty(), shuffleY)));
                }
                timeline->playFromStart();
            });
            auto solveButton = std::make_shared<Button>("Solve");
            solveButton->setStyle("-fx-font-size: 2em;");
            solveButton->setOnAction([this] {
                if (timeline)
                    timeline->stop();
                timeline = std::make_shared<Timeline>();
                for (const auto& piece : pieces)
                {
                    piece->setInactive();
                    timeline->getKeyFrames().add(KeyFrame(Duration::seconds(1), KeyValue(piece->translateXProperty(), 0), KeyValue(piece->translateYProperty(), 0)));
                }
                timeline->playFromStart();
            });
            auto buttonBox = std::make_shared<HBox>(8);
            buttonBox->getChildren().addAll(shuffleButton, solveButton);
            // create vbox for desk and buttons
            auto vb = std::make_shared<VBox>(10);
            vb->getChildren().addAll(desk, buttonBox);
            vb->setPadding(Insets(15, 24, 15, 24));
            vb->setMaxSize(VBox::USE_PREF_SIZE, VBox::USE_PREF_SIZE);
            vb->setMinSize(VBox::USE_PREF_SIZE, VBox::USE_PREF_SIZE);
            return vb;
        }

    private:
        std::shared_ptr<Timeline> timeline;
        std::vector<std::shared_ptr<Piece>> pieces;
        std::mt19937 engine{std::random_device{}()};

        /// Math.random(): a number from 0 up to 1.
        double random() { return std::uniform_real_distribution<double>(0, 1)(engine); }
    };

    const ensemble::Registration registration("Graphics 2d", "Puzzle Pieces", [] { return std::make_shared<PuzzlePiecesApp>(); });
}
