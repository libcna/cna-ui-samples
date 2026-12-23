// SPDX-License-Identifier: BSD-3-Clause
// BrickBreakerApp.java, Level.java, LevelData.java, Splash.java, Ball.java, Bat.java, Bonus.java, Brick.java, Config.java
// and Utils.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The originals are in java/ensemble/samples/graphics2d/brickbreaker/.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <memory>
#include <random>
#include <string>
#include <vector>

#include <CNAUI/animation/AnimationTimer.hpp>
#include <CNAUI/animation/KeyFrame.hpp>
#include <CNAUI/animation/KeyValue.hpp>
#include <CNAUI/animation/Timeline.hpp>
#include <CNAUI/application/Platform.hpp>
#include <CNAUI/geometry/Rectangle2D.hpp>
#include <CNAUI/geometry/VPos.hpp>
#include <CNAUI/scene/Group.hpp>
#include <CNAUI/scene/Parent.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/input/KeyEvent.hpp>
#include <CNAUI/scene/input/MouseEvent.hpp>
#include <CNAUI/scene/layout/Pane.hpp>
#include <CNAUI/scene/paint/Color.hpp>
#include <CNAUI/scene/shape/Rectangle.hpp>
#include <CNAUI/scene/text/Font.hpp>
#include <CNAUI/scene/text/Text.hpp>
#include <CNAUI/util/Duration.hpp>

#include "../../Sample.hpp"

using namespace cnaui::animation;
using namespace cnaui::scene;
using namespace cnaui::scene::image;
using namespace cnaui::scene::input;
using namespace cnaui::scene::layout;
using namespace cnaui::scene::paint;
using namespace cnaui::scene::shape;
using namespace cnaui::scene::text;
using cnaui::geometry::Rectangle2D;
using cnaui::geometry::VPos;
using cnaui::util::Duration;

namespace
{
    namespace Utils
    {
        // Returns random integer number from 0 to max - 1
        int random(int max)
        {
            static std::mt19937 engine{std::random_device{}()};
            return static_cast<int>(std::uniform_real_distribution<double>(0, 1)(engine) * max);
        }

        // Returns sign of the value
        int sign(double n)
        {
            if (n == 0)
                return 0;
            if (n > 0)
                return 1;
            return -1;
        }
    }

    namespace Config
    {
        constexpr double ANIMATION_TIME_SCALE = .5;
        constexpr int MAX_LIVES = 9;
        // Screen info
        constexpr int FIELD_BRICK_IN_ROW = 15;
        constexpr int SCREEN_WIDTH = 960;
        constexpr int SCREEN_HEIGHT = 720;
        constexpr int INFO_TEXT_SPACE = 10;
        // Game field info
        constexpr int BRICK_WIDTH = 48;
        constexpr int BRICK_HEIGHT = 24;
        constexpr int SHADOW_WIDTH = 10;
        constexpr int SHADOW_HEIGHT = 16;
        constexpr double BALL_MIN_SPEED = 3;
        constexpr double BALL_MAX_SPEED = BRICK_HEIGHT;
        constexpr double BALL_MIN_COORD_SPEED = 2;
        constexpr double BALL_SPEED_INC = 0.1f;
        constexpr int BAT_Y = SCREEN_HEIGHT - 40;
        constexpr int BAT_SPEED = 8;
        constexpr int BONUS_SPEED = 3;
        constexpr int FIELD_WIDTH = FIELD_BRICK_IN_ROW * BRICK_WIDTH;
        constexpr int FIELD_HEIGHT = FIELD_WIDTH;
        constexpr int FIELD_Y = SCREEN_HEIGHT - FIELD_HEIGHT;

        constexpr int IMAGE_BACKGROUND = 0;
        constexpr int IMAGE_BAT_LEFT = 1;
        constexpr int IMAGE_BAT_CENTER = 2;
        constexpr int IMAGE_BAT_RIGHT = 3;
        constexpr int IMAGE_BALL_0 = 4;
        constexpr int IMAGE_LOGO = 10;
        constexpr int IMAGE_SPLASH_BRICK = 11;
        constexpr int IMAGE_SPLASH_BREAKER = 13;
        constexpr int IMAGE_SPLASH_PRESSANYKEY = 15;
        constexpr int IMAGE_SPLASH_STRIKE = 17;
        constexpr int IMAGE_READY = 20;
        constexpr int IMAGE_GAMEOVER = 21;

        std::vector<ImagePtr>& getBricksImages()
        {
            static std::vector<ImagePtr> bricksImages;
            return bricksImages;
        }
        std::vector<ImagePtr>& getBonusesImages()
        {
            static std::vector<ImagePtr> bonusesImages;
            return bonusesImages;
        }
        std::vector<ImagePtr>& getImages()
        {
            static std::vector<ImagePtr> images;
            return images;
        }

        void initialize()
        {
            const auto load = [](const char* path) { return std::make_shared<Image>(ensemble::resource(std::string("/ensemble/samples/shared-resources/brickImages/") + path)); };
            getImages().clear();
            getBricksImages().clear();
            getBonusesImages().clear();
            for (const char* path : {"background.png", "bat/left.png", "bat/center.png", "bat/right.png", "ball/ball0.png", "ball/ball1.png", "ball/ball2.png", "ball/ball3.png",
                                     "ball/ball4.png", "ball/ball5.png", "logo.png", "splash/brick.png", "splash/brickshadow.png", "splash/breaker.png", "splash/breakershadow.png",
                                     "splash/pressanykey.png", "splash/pressanykeyshadow.png", "splash/strike.png", "splash/strikeshadow.png", "splash/sun.png", "ready.png", "gameover.png"})
                getImages().push_back(load(path));
            for (const char* path : {"brick/blue.png", "brick/broken1.png", "brick/broken2.png", "brick/brown.png", "brick/cyan.png", "brick/green.png", "brick/grey.png",
                                     "brick/magenta.png", "brick/orange.png", "brick/red.png", "brick/violet.png", "brick/white.png", "brick/yellow.png"})
                getBricksImages().push_back(load(path));
            for (const char* path : {"bonus/ballslow.png", "bonus/ballfast.png", "bonus/catch.png", "bonus/batgrow.png", "bonus/batreduce.png", "bonus/ballgrow.png",
                                     "bonus/ballreduce.png", "bonus/strike.png", "bonus/extralife.png"})
                getBonusesImages().push_back(load(path));
        }
    }

    namespace LevelData
    {
        const std::string NEXT_LEVEL = "---";

        const std::vector<std::string> LEVELS_DATA = {
        "", "", "", "", "WWWWWWWWWWWWWWW", "WYYWYYWYWYYWYYW", "WWWWWWWWWWWWWWW", "WWWWWWWWWWWWWWW",
        "RWRWRWRWRWRWRWR", "WRWRWRWRWRWRWRW", "WWWWWWWWWWWWWWW", "LLLLLLLLLLLLLLL", NEXT_LEVEL, "", "", "", "", "",
        "W              ", "WO             ", "WOG            ", "WOGR           ", "WOGRB          ",
        "WOGRBC         ", "WOGRBCL        ", "WOGRBCLV       ", "WOGRBCLVY      ", "WOGRBCLVYM     ",
        "WOGRBCLVYMW    ", "WOGRBCLVYMWO   ", "WOGRBCLVYMWOG  ", "WOGRBCLVYMWOGR ", "22222222222222B", NEXT_LEVEL,
        "", "", "", "00    000000000", "", "    222 222 222", "    2G2 2G2 2G2", "    222 222 222", "",
        "  222 222 222  ", "  2R2 2R2 2R2  ", "  222 222 222  ", "", "222 222 222    ", "2L2 2L2 2L2    ",
        "222 222 222    ", NEXT_LEVEL, "RRRRRRRRRRRRRRR", "RWWWWWWWWWWWWWR", "RWRRRRRRRRRRRWR", "RWRWWWWWWWWWRWR",
        "RWRWRRRRRRRWRWR", "RWRWR     RWRWR", "RWRWR     RWRWR", "RWRWR     RWRWR", "RWRWR     RWRWR",
        "RWRWR     RWRWR", "RWRW2222222WRWR", "", "", "222222222222222", NEXT_LEVEL, "", "    Y     Y    ",
        "    Y     Y    ", "     Y   Y     ", "     Y   Y     ", "    2222222    ", "   222222222   ",
        "   22R222R22   ", "  222R222R222  ", " 2222222222222 ", " 2222222222222 ", " 2222222222222 ",
        " 2 222222222 2 ", " 2 2       2 2 ", " 2 2       2 2 ", "    222 222    ", "    222 222    ", NEXT_LEVEL,
        "OOOOOOOOOOOOOOO", "OOOOOOOOOOOOOOO", "OOOOOOOOOOOOOOO", "", "", "GGGGGGGGGGGGGGG", "GGGGGGGGGGGGGGG",
        "GGGGGGGGGGGGGGG", "", "", "YYYYYYWWWYYYYYY", "222222WWW222222", "YYYYYYWWWYYYYYY", "YYY0       0YYY",
        "YY           YY", "Y             Y", NEXT_LEVEL, "R O Y W G B C M", "R O Y W G B C M", "R O Y W G B C M",
        "R O Y W G B C M", "R O Y W G B C M", "R O Y W G B C M", "R O Y W G B C M", "R O Y W G B C M",
        "R O Y W G B C M", "R O Y W G B C M", "R O Y W G B C M", "R O Y W G B C M", "R O Y W G B C M",
        "R O Y W G B C M", "R O Y W G B C M", "R O Y W G B C M", "R O Y W G B C M", "R O Y W G B C M",
        "R O Y W G B C M", "2 2 2 2 2 2 2 2", NEXT_LEVEL, "", "", "RRR YYY G G RRR", "  R Y Y G G R R",
        "  R Y Y G G R R", "  R YYY G G RRR", "  R Y Y G G R R", "  R Y Y G G R R", "RR  Y Y  G  R R",
        "               ", "    222 2 2    ", "    2   2 2    ", "    2   2 2    ", "    222  2     ",
        "    2   2 2    ", "    2   2 2    ", "    2   2 2    ",
        };

        std::vector<int>& levelsOffsets()
        {
            static std::vector<int> offsets;
            return offsets;
        }

        void initLevelsOffsets()
        {
            if (levelsOffsets().empty())
            {
                levelsOffsets().push_back(-1);
                for (int i = 0; i < static_cast<int>(LEVELS_DATA.size()); i++)
                    if (LEVELS_DATA[static_cast<std::size_t>(i)] == NEXT_LEVEL)
                        levelsOffsets().push_back(i);
                levelsOffsets().push_back(static_cast<int>(LEVELS_DATA.size()) + 1);
            }
        }

        int getLevelsCount()
        {
            initLevelsOffsets();
            return static_cast<int>(levelsOffsets().size()) - 1;
        }

        /// Arrays.copyOfRange() pads the last level with a null row; an empty row places the same no bricks.
        std::vector<std::string> getLevelData(int level)
        {
            initLevelsOffsets();
            if (level < 1 || level > getLevelsCount())
                return {};
            std::vector<std::string> rows;
            for (int i = levelsOffsets()[static_cast<std::size_t>(level - 1)] + 1; i < levelsOffsets()[static_cast<std::size_t>(level)]; i++)
                rows.push_back(i < static_cast<int>(LEVELS_DATA.size()) ? LEVELS_DATA[static_cast<std::size_t>(i)] : std::string());
            return rows;
        }
    }

    class Ball final : public Parent
    {
    public:
        static constexpr int DEFAULT_SIZE = 2;
        static constexpr int MAX_SIZE = 5;

        Ball()
        {
            getChildren().add(imageView);
            changeSize(DEFAULT_SIZE);
            setMouseTransparent(true);
        }

        [[nodiscard]] int getSize() const { return size; }
        [[nodiscard]] int getDiameter() const { return diameter; }

        void changeSize(int newSize)
        {
            size = newSize;
            imageView->setImage(Config::getImages()[static_cast<std::size_t>(Config::IMAGE_BALL_0 + size)]);
            diameter = static_cast<int>(imageView->getImage()->getWidth()) - Config::SHADOW_WIDTH;
        }

    private:
        int size = 0;
        int diameter = 0;
        const std::shared_ptr<ImageView> imageView = std::make_shared<ImageView>();
    };

    class Bat final : public Parent
    {
    public:
        static constexpr int DEFAULT_SIZE = 2;
        static constexpr int MAX_SIZE = 7;

        [[nodiscard]] int getSize() const { return size; }
        [[nodiscard]] int getWidth() const { return width; }
        [[nodiscard]] int getHeight() const { return height; }

        void changeSize(int newSize)
        {
            this->size = newSize;
            width = size * 12 + 45;
            const double rightWidth = RIGHT->getWidth() - Config::SHADOW_WIDTH;
            const double centerWidth = width - LEFT->getWidth() - rightWidth;
            centerImageView->setViewport(Rectangle2D((CENTER->getWidth() - centerWidth) / 2, 0, centerWidth, CENTER->getHeight()));
            rightImageView->setTranslateX(width - rightWidth);
        }

        Bat()
        {
            height = static_cast<int>(CENTER->getHeight()) - Config::SHADOW_HEIGHT;
            auto group = std::make_shared<Group>();
            leftImageView->setImage(LEFT);
            centerImageView->setImage(CENTER);
            centerImageView->setTranslateX(LEFT->getWidth());
            rightImageView->setImage(RIGHT);
            changeSize(DEFAULT_SIZE);
            group->getChildren().addAll(leftImageView, centerImageView, rightImageView);
            getChildren().add(group);
            setMouseTransparent(true);
        }

    private:
        const ImagePtr LEFT = Config::getImages()[Config::IMAGE_BAT_LEFT];
        const ImagePtr CENTER = Config::getImages()[Config::IMAGE_BAT_CENTER];
        const ImagePtr RIGHT = Config::getImages()[Config::IMAGE_BAT_RIGHT];
        int size = 0;
        int width = 0;
        int height = 0;
        const std::shared_ptr<ImageView> leftImageView = std::make_shared<ImageView>();
        const std::shared_ptr<ImageView> centerImageView = std::make_shared<ImageView>();
        const std::shared_ptr<ImageView> rightImageView = std::make_shared<ImageView>();
    };

    class Bonus final : public Parent
    {
    public:
        static constexpr int TYPE_SLOW = 0;
        static constexpr int TYPE_FAST = 1;
        static constexpr int TYPE_CATCH = 2;
        static constexpr int TYPE_GROW_BAT = 3;
        static constexpr int TYPE_REDUCE_BAT = 4;
        static constexpr int TYPE_GROW_BALL = 5;
        static constexpr int TYPE_REDUCE_BALL = 6;
        static constexpr int TYPE_STRIKE = 7;
        static constexpr int TYPE_LIFE = 8;
        static constexpr int COUNT = 9;
        static constexpr std::array<const char*, COUNT> NAMES = {"SLOW", "FAST", "CATCH", "GROW BAT", "REDUCE BAT", "GROW BALL", "REDUCE BALL", "STRIKE", "LIFE"};

        [[nodiscard]] int getHeight() const { return height; }
        [[nodiscard]] int getWidth() const { return width; }
        [[nodiscard]] int getType() const { return type; }

        explicit Bonus(int type_) : type(type_)
        {
            getChildren().add(content);
            const ImagePtr image = Config::getBonusesImages()[static_cast<std::size_t>(type)];
            width = static_cast<int>(image->getWidth()) - Config::SHADOW_WIDTH;
            height = static_cast<int>(image->getHeight()) - Config::SHADOW_HEIGHT;
            content->setImage(image);
            setMouseTransparent(true);
        }

    private:
        int type;
        int width = 0;
        int height = 0;
        const std::shared_ptr<ImageView> content = std::make_shared<ImageView>();
    };

    class Brick final : public Parent
    {
    public:
        static constexpr int TYPE_BLUE = 0;
        static constexpr int TYPE_BROKEN1 = 1;
        static constexpr int TYPE_BROKEN2 = 2;
        static constexpr int TYPE_BROWN = 3;
        static constexpr int TYPE_CYAN = 4;
        static constexpr int TYPE_GREEN = 5;
        static constexpr int TYPE_GREY = 6;
        static constexpr int TYPE_MAGENTA = 7;
        static constexpr int TYPE_ORANGE = 8;
        static constexpr int TYPE_RED = 9;
        static constexpr int TYPE_VIOLET = 10;
        static constexpr int TYPE_WHITE = 11;
        static constexpr int TYPE_YELLOW = 12;

        explicit Brick(int newType)
        {
            getChildren().add(content);
            changeType(newType);
            setMouseTransparent(true);
        }

        [[nodiscard]] int getType() const { return type; }

        bool kick()
        {
            if (type == TYPE_GREY)
                return false;
            if (type == TYPE_BROKEN1)
            {
                changeType(TYPE_BROKEN2);
                return false;
            }
            return true;
        }

        static int getBrickType(const std::string& s)
        {
            if (s == "L")
                return TYPE_BLUE;
            if (s == "2")
                return TYPE_BROKEN1;
            if (s == "B")
                return TYPE_BROWN;
            if (s == "C")
                return TYPE_CYAN;
            if (s == "G")
                return TYPE_GREEN;
            if (s == "0")
                return TYPE_GREY;
            if (s == "M")
                return TYPE_MAGENTA;
            if (s == "O")
                return TYPE_ORANGE;
            if (s == "R")
                return TYPE_RED;
            if (s == "V")
                return TYPE_VIOLET;
            if (s == "W")
                return TYPE_WHITE;
            if (s == "Y")
                return TYPE_YELLOW;
            std::puts("Unknown brick type '{s}'");
            return TYPE_WHITE;
        }

    private:
        int type = 0;
        const std::shared_ptr<ImageView> content = std::make_shared<ImageView>();

        void changeType(int newType)
        {
            this->type = newType;
            const ImagePtr image = Config::getBricksImages()[static_cast<std::size_t>(type)];
            content->setImage(image);
            content->setFitWidth(Config::FIELD_WIDTH / 15);
        }
    };

    class Splash;
    class Level;

    class MainFrame
    {
    public:
        // Current state of the game. The next values are available
        // 0 - Splash
        static constexpr int SPLASH = 0;

        explicit MainFrame(Pane& root_) : root(root_) {}

        [[nodiscard]] int getState() const { return state; }
        [[nodiscard]] int getScore() const { return score; }
        void setScore(int score_) { this->score = score_; }
        [[nodiscard]] int getLifeCount() const { return lifeCount; }
        void setLifeCount(int count) { lifeCount = count; }
        void increaseLives() { lifeCount = std::min(lifeCount + 1, Config::MAX_LIVES); }
        void decreaseLives() { lifeCount--; }

        // Initializes game (lifes, scores etc)
        void startGame()
        {
            lifeCount = 3;
            score = 0;
            changeState(1);
        }

        void endGame();
        void restartGame();
        void changeState(int newState);

    private:
        // Instance of scene root node
        Pane& root;
        // Instance of splash (if exists)
        std::shared_ptr<Splash> splash;
        // Instance of level (if exists)
        std::shared_ptr<Level> level;
        // Number of lifes
        int lifeCount = 0;
        // Current score
        int score = 0;
        // 1..Level.LEVEL_COUNT - Level
        int state = SPLASH;
        // The splash or level that changeState() replaced: it may be the one whose handler called it, and Java lets that
        // go on, so it lives until the next change.
        std::vector<std::shared_ptr<Node>> retired;
    };

    class Splash final : public Parent
    {
    public:
        explicit Splash(MainFrame& mainFrame)
        {
            state = STATE_SHOW_TITLE;
            stateArg = 0;
            initTimeline();
            background->setFocusTraversable(true);
            background->setImage(Config::getImages()[Config::IMAGE_BACKGROUND]);
            background->setFitWidth(Config::SCREEN_WIDTH);
            background->setFitHeight(Config::SCREEN_HEIGHT);
            background->setOnMousePressed([&mainFrame](MouseEvent&) { mainFrame.startGame(); });
            background->setOnKeyPressed([&mainFrame](KeyEvent&) { mainFrame.startGame(); });

            brick->setImage(Config::getImages()[Config::IMAGE_SPLASH_BRICK]);
            brick->setTranslateX(-1000);
            brick->setTranslateY(brick->getImage()->getHeight());

            breaker->setImage(Config::getImages()[Config::IMAGE_SPLASH_BREAKER]);
            breaker->setTranslateX(-1000);
            breaker->setTranslateY(brick->getTranslateY() + brick->getImage()->getHeight() * 5 / 4);

            strike->setImage(Config::getImages()[Config::IMAGE_SPLASH_STRIKE]);
            strike->setTranslateY(brick->getTranslateY() - (strike->getImage()->getHeight() - brick->getImage()->getHeight()) / 2);
            strike->setVisible(false);

            pressanykey->setImage(Config::getImages()[Config::IMAGE_SPLASH_PRESSANYKEY]);
            pressanykey->setTranslateX((Config::SCREEN_WIDTH - pressanykey->getImage()->getWidth()) / 2);
            const double y = breaker->getTranslateY() + breaker->getImage()->getHeight();
            pressanykey->setTranslateY(y + (Config::SCREEN_HEIGHT - y) / 2);
            pressanykey->setOpacity(0);

            auto group = std::make_shared<Group>();
            group->getChildren().add(background);
            group->getChildren().addAll(brick, breaker, strike, pressanykey);
            getChildren().add(group);
        }

        void start()
        {
            background->requestFocus();
            timeline->play();
        }

        void stop() { timeline->stop(); }

    private:
        static constexpr int STATE_SHOW_TITLE = 0;
        static constexpr int STATE_SHOW_STRIKE = 1;
        static constexpr int STATE_SUN = 2;
        const std::shared_ptr<ImageView> background = std::make_shared<ImageView>();
        const std::shared_ptr<ImageView> brick = std::make_shared<ImageView>();
        const std::shared_ptr<ImageView> breaker = std::make_shared<ImageView>();
        std::shared_ptr<Timeline> timeline;
        int state = 0;
        int stateArg = 0;
        const std::shared_ptr<ImageView> strike = std::make_shared<ImageView>();
        const std::shared_ptr<ImageView> pressanykey = std::make_shared<ImageView>();

        void initTimeline()
        {
            timeline = std::make_shared<Timeline>();
            timeline->setCycleCount(Timeline::INDEFINITE);
            const KeyFrame kf(Duration::millis(40), [this] {
                if (state == STATE_SHOW_TITLE)
                {
                    stateArg++;
                    const int center = Config::SCREEN_WIDTH / 2;
                    const int offset = static_cast<int>(std::cos(stateArg / 4.0) * (40 - stateArg) / 40 * center);
                    brick->setTranslateX(center - brick->getImage()->getWidth() / 2 + offset);
                    breaker->setTranslateX(center - breaker->getImage()->getWidth() / 2 - offset);
                    if (stateArg == 40)
                    {
                        stateArg = 0;
                        state = STATE_SHOW_STRIKE;
                    }
                    return;
                }
                if (state == STATE_SHOW_STRIKE)
                {
                    if (stateArg == 0)
                    {
                        strike->setTranslateX(breaker->getTranslateX() + brick->getImage()->getWidth());
                        strike->setScaleX(0);
                        strike->setScaleY(0);
                        strike->setVisible(true);
                    }
                    stateArg++;
                    const double coef = static_cast<float>(stateArg) / 30.0f;
                    brick->setTranslateX(breaker->getTranslateX() + (breaker->getImage()->getWidth() - brick->getImage()->getWidth()) / 2.0f * (1 - coef));
                    strike->setScaleX(coef);
                    strike->setScaleY(coef);
                    strike->setRotate((30 - stateArg) * 2);
                    if (stateArg == 30)
                    {
                        stateArg = 0;
                        state = STATE_SUN;
                    }
                    return;
                }
                // Here state == STATE_SUN
                if (pressanykey->getOpacity() < 1)
                    pressanykey->setOpacity(pressanykey->getOpacity() + 0.05f);
                stateArg--;
            });
            timeline->getKeyFrames().add(kf);
        }
    };

    class Level final : public Parent
    {
    public:
        Level(MainFrame& mainFrame_, int levelNumber_) : mainFrame(mainFrame_)
        {
            getChildren().add(group);
            initContent(levelNumber_);
        }

        void start()
        {
            startingTimeline->play();
            animationTimer->start();
            group->getChildren().get(0)->requestFocus();
            updateScore(0);
            updateLives();
        }

        void stop()
        {
            startingTimeline->pause();
            animationTimer->stop();
        }

        void restart()
        {
            if (message->isVisible())
                startingTimeline->play();
            animationTimer->start();
        }

    private:
        static constexpr double MOB_SCALING = 1.5f;
        MainFrame& mainFrame;
        std::vector<std::shared_ptr<Brick>> bricks;
        int brickCount = 0;
        std::vector<std::shared_ptr<Brick>> fadeBricks;
        std::vector<std::shared_ptr<Bonus>> bonuses;
        const std::shared_ptr<Group> group = std::make_shared<Group>();
        std::vector<std::shared_ptr<Bonus>> lives;
        int catchedBonus = 0;
        // States
        // 0 - starting level
        // 1 - ball is catched
        // 2 - playing
        // 3 - game over
        static constexpr int STARTING_LEVEL = 0;
        static constexpr int BALL_CATCHED = 1;
        static constexpr int PLAYING = 2;
        static constexpr int GAME_OVER = 3;
        int state = 0;
        int batDirection = 0;
        double ballDirX = 0;
        double ballDirY = 0;
        int levelNumber = 0;
        std::shared_ptr<Bat> bat;
        std::shared_ptr<Ball> ball;
        std::shared_ptr<Text> roundCaption;
        std::shared_ptr<Text> round;
        std::shared_ptr<Text> scoreCaption;
        std::shared_ptr<Text> score;
        std::shared_ptr<Text> livesCaption;
        std::shared_ptr<ImageView> message;
        std::shared_ptr<Timeline> startingTimeline;
        std::shared_ptr<AnimationTimer> animationTimer;
        std::shared_ptr<Group> infoPanel;

        /// The AnimationTimer of the original's anonymous class.
        class Timer final : public AnimationTimer
        {
        public:
            explicit Timer(Level& owner) : owner_(owner) {}
            void handle(long long) override { owner_.handleFrame(); }

        private:
            Level& owner_;
        };

        void initStartingTimeline()
        {
            startingTimeline = std::make_shared<Timeline>();
            const KeyFrame kf1(Duration::millis(500),
                               [this] {
                                   message->setVisible(true);
                                   state = STARTING_LEVEL;
                                   bat->setVisible(false);
                                   ball->setVisible(false);
                               },
                               KeyValue(message->opacityProperty(), 0));
            const KeyFrame kf2(Duration::millis(1500), KeyValue(message->opacityProperty(), 1));
            const KeyFrame kf3(Duration::millis(3000), KeyValue(message->opacityProperty(), 1));
            const KeyFrame kf4(Duration::millis(4000),
                               [this] {
                                   message->setVisible(false);
                                   bat->setTranslateX((Config::FIELD_WIDTH - bat->getWidth()) / 2.0);
                                   ball->setTranslateX((Config::FIELD_WIDTH - ball->getDiameter()) / 2.0);
                                   ball->setTranslateY(Config::BAT_Y - ball->getDiameter());
                                   ballDirX = (Utils::random(2) * 2 - 1) * Config::BALL_MIN_COORD_SPEED;
                                   ballDirY = -Config::BALL_MIN_SPEED;
                                   bat->setVisible(true);
                                   ball->setVisible(true);
                                   state = BALL_CATCHED;
                               },
                               KeyValue(message->opacityProperty(), 0));
            startingTimeline->getKeyFrames().addAll(kf1, kf2, kf3, kf4);
        }

        void initTimeline()
        {
            mainFrame.setLifeCount(3);
            mainFrame.setScore(0);
            animationTimer = std::make_shared<Timer>(*this);
        }

        void handleFrame()
        {
            const double speedFactor = Config::ANIMATION_TIME_SCALE;
            // Process fadeBricks
            for (auto it = fadeBricks.begin(); it != fadeBricks.end();)
            {
                const auto brick = *it;
                brick->setOpacity(brick->getOpacity() - 0.1 * speedFactor);
                if (brick->getOpacity() <= 0)
                {
                    brick->setVisible(false);
                    it = fadeBricks.erase(it);
                }
                else
                    ++it;
            }
            // Move bat if needed
            if (batDirection != 0 && state != STARTING_LEVEL)
                moveBat(bat->getTranslateX() + batDirection);
            // Process bonuses
            for (auto it = bonuses.begin(); it != bonuses.end();)
            {
                const auto bonus = *it;
                if (bonus->getTranslateY() > Config::SCREEN_HEIGHT)
                {
                    bonus->setVisible(false);
                    it = bonuses.erase(it);
                    group->getChildren().remove(bonus);
                    continue;
                }
                bonus->setTranslateY(bonus->getTranslateY() + Config::BONUS_SPEED * speedFactor);
                if (bonus->getTranslateX() + bonus->getWidth() > bat->getTranslateX() && bonus->getTranslateX() < bat->getTranslateX() + bat->getWidth() &&
                    bonus->getTranslateY() + bonus->getHeight() > bat->getTranslateY() && bonus->getTranslateY() < bat->getTranslateY() + bat->getHeight())
                {
                    // Bonus is catched
                    updateScore(100);
                    catchedBonus = bonus->getType();
                    bonus->setVisible(false);
                    it = bonuses.erase(it);
                    group->getChildren().remove(bonus);
                    if (bonus->getType() == Bonus::TYPE_SLOW)
                    {
                        ballDirX /= 1.5;
                        ballDirY /= 1.5;
                        correctBallSpeed();
                    }
                    else if (bonus->getType() == Bonus::TYPE_FAST)
                    {
                        ballDirX *= 1.5;
                        ballDirY *= 1.5;
                        correctBallSpeed();
                    }
                    else if (bonus->getType() == Bonus::TYPE_GROW_BAT)
                    {
                        if (bat->getSize() < Bat::MAX_SIZE)
                        {
                            bat->changeSize(bat->getSize() + 1);
                            if (bat->getTranslateX() + bat->getWidth() > Config::FIELD_WIDTH)
                                bat->setTranslateX(Config::FIELD_WIDTH - bat->getWidth());
                        }
                    }
                    else if (bonus->getType() == Bonus::TYPE_REDUCE_BAT)
                    {
                        if (bat->getSize() > 0)
                        {
                            const int oldWidth = bat->getWidth();
                            bat->changeSize(bat->getSize() - 1);
                            bat->setTranslateX(bat->getTranslateX() + ((oldWidth - bat->getWidth()) / 2));
                        }
                    }
                    else if (bonus->getType() == Bonus::TYPE_GROW_BALL)
                    {
                        if (ball->getSize() < Ball::MAX_SIZE)
                        {
                            ball->changeSize(ball->getSize() + 1);
                            if (state == BALL_CATCHED)
                                ball->setTranslateY(Config::BAT_Y - ball->getDiameter());
                        }
                    }
                    else if (bonus->getType() == Bonus::TYPE_REDUCE_BALL)
                    {
                        if (ball->getSize() > 0)
                        {
                            ball->changeSize(ball->getSize() - 1);
                            if (state == BALL_CATCHED)
                                ball->setTranslateY(Config::BAT_Y - ball->getDiameter());
                        }
                    }
                    else if (bonus->getType() == Bonus::TYPE_LIFE)
                    {
                        mainFrame.increaseLives();
                        updateLives();
                    }
                    continue;
                }
                ++it;
            }
            if (state != PLAYING)
                return;
            double newX = ball->getTranslateX() + ballDirX;
            double newY = ball->getTranslateY() + ballDirY;
            bool inverseX = false;
            bool inverseY = false;
            if (newX < 0)
            {
                newX = -newX;
                inverseX = true;
            }
            const int BALL_MAX_X = Config::FIELD_WIDTH - ball->getDiameter();
            if (newX > BALL_MAX_X)
            {
                newX = BALL_MAX_X - (newX - BALL_MAX_X);
                inverseX = true;
            }
            if (newY < Config::FIELD_Y)
            {
                newY = 2 * Config::FIELD_Y - newY;
                inverseY = true;
            }
            // Determine hit bat and ball
            if (ballDirY > 0 && ball->getTranslateY() + ball->getDiameter() < Config::BAT_Y && newY + ball->getDiameter() >= Config::BAT_Y &&
                newX >= bat->getTranslateX() - ball->getDiameter() && newX < bat->getTranslateX() + bat->getWidth() + ball->getDiameter())
            {
                inverseY = true;
                // Speed up ball
                const double speed = std::sqrt(ballDirX * ballDirX + ballDirY * ballDirY);
                ballDirX *= (speed + Config::BALL_SPEED_INC) / speed;
                ballDirY *= (speed + Config::BALL_SPEED_INC) / speed;
                // Correct ballDirX and ballDirY
                const double offsetX = newX + ball->getDiameter() / 2 - bat->getTranslateX() - bat->getWidth() / 2;
                // Don't change direction if center of bat was used
                if (std::abs(offsetX) > bat->getWidth() / 4)
                {
                    ballDirX += offsetX / 5;
                    const double MAX_COORD_SPEED = std::sqrt(speed * speed - Config::BALL_MIN_COORD_SPEED * Config::BALL_MIN_COORD_SPEED);
                    if (std::abs(ballDirX) > MAX_COORD_SPEED)
                        ballDirX = Utils::sign(ballDirX) * MAX_COORD_SPEED;
                    ballDirY = Utils::sign(ballDirY) * std::sqrt(speed * speed - ballDirX * ballDirX);
                }
                correctBallSpeed();
                if (catchedBonus == Bonus::TYPE_CATCH)
                {
                    newY = Config::BAT_Y - ball->getDiameter();
                    state = BALL_CATCHED;
                }
            }
            // Determine hit ball and brick
            int firstCol = static_cast<int>(newX / Config::BRICK_WIDTH);
            int secondCol = static_cast<int>((newX + ball->getDiameter()) / Config::BRICK_WIDTH);
            int firstRow = static_cast<int>((newY - Config::FIELD_Y) / Config::BRICK_HEIGHT);
            int secondRow = static_cast<int>((newY - Config::FIELD_Y + ball->getDiameter()) / Config::BRICK_HEIGHT);
            if (ballDirX > 0)
                std::swap(firstCol, secondCol);
            if (ballDirY > 0)
                std::swap(firstRow, secondRow);
            const auto vertBrick = getBrick(firstRow, secondCol);
            const auto horBrick = getBrick(secondRow, firstCol);
            if (vertBrick)
            {
                kickBrick(firstRow, secondCol);
                if (catchedBonus != Bonus::TYPE_STRIKE)
                    inverseY = true;
            }
            if (horBrick && (firstCol != secondCol || firstRow != secondRow))
            {
                kickBrick(secondRow, firstCol);
                if (catchedBonus != Bonus::TYPE_STRIKE)
                    inverseX = true;
            }
            if (firstCol != secondCol || firstRow != secondRow)
            {
                const auto diagBrick = getBrick(firstRow, firstCol);
                if (diagBrick && diagBrick != vertBrick && diagBrick != horBrick)
                {
                    kickBrick(firstRow, firstCol);
                    if (!vertBrick && !horBrick && catchedBonus != Bonus::TYPE_STRIKE)
                    {
                        inverseX = true;
                        inverseY = true;
                    }
                }
            }
            ball->setTranslateX(newX);
            ball->setTranslateY(newY);
            if (inverseX)
                ballDirX = -ballDirX;
            if (inverseY)
                ballDirY = -ballDirY;
            if (ball->getTranslateY() > Config::SCREEN_HEIGHT)
            {
                // Ball was lost
                lostLife();
            }
        }

        void initLevel()
        {
            const std::vector<std::string> level = LevelData::getLevelData(levelNumber);
            for (std::size_t row = 0; row < level.size(); row++)
                for (int col = 0; col < Config::FIELD_BRICK_IN_ROW; col++)
                {
                    const std::string& rowString = level[row];
                    std::shared_ptr<Brick> brick;
                    if (col < static_cast<int>(rowString.size()))
                    {
                        const std::string type = rowString.substr(static_cast<std::size_t>(col), 1);
                        if (type != " ")
                        {
                            brick = std::make_shared<Brick>(Brick::getBrickType(type));
                            brick->setTranslateX(col * Config::BRICK_WIDTH);
                            brick->setTranslateY(Config::FIELD_Y + static_cast<int>(row) * Config::BRICK_HEIGHT);
                            if (brick->getType() != Brick::TYPE_GREY)
                                brickCount++;
                        }
                    }
                    bricks.push_back(brick);
                }
        }

        [[nodiscard]] std::shared_ptr<Brick> getBrick(int row, int col) const
        {
            const int i = row * Config::FIELD_BRICK_IN_ROW + col;
            if (col < 0 || col >= Config::FIELD_BRICK_IN_ROW || row < 0 || i >= static_cast<int>(bricks.size()))
                return nullptr;
            return bricks[static_cast<std::size_t>(i)];
        }

        void updateScore(int inc)
        {
            mainFrame.setScore(mainFrame.getScore() + inc);
            score->setText(std::to_string(mainFrame.getScore()));
        }

        void moveBat(double newX)
        {
            double x = newX;
            if (x < 0)
                x = 0;
            if (x + bat->getWidth() > Config::FIELD_WIDTH)
                x = Config::FIELD_WIDTH - bat->getWidth();
            if (state == BALL_CATCHED)
            {
                double ballX = ball->getTranslateX() + x - bat->getTranslateX();
                if (ballX < 0)
                    ballX = 0;
                const double BALL_MAX_X = Config::FIELD_WIDTH - ball->getDiameter();
                if (ballX > BALL_MAX_X)
                    ballX = BALL_MAX_X;
                ball->setTranslateX(ballX);
            }
            bat->setTranslateX(x);
        }

        void kickBrick(int row, int col)
        {
            const auto brick = getBrick(row, col);
            if (!brick || (catchedBonus != Bonus::TYPE_STRIKE && !brick->kick()))
                return;
            updateScore(10);
            if (brick->getType() != Brick::TYPE_GREY)
            {
                brickCount--;
                if (brickCount == 0)
                    mainFrame.changeState(mainFrame.getState() + 1);
            }
            bricks[static_cast<std::size_t>(row * Config::FIELD_BRICK_IN_ROW + col)] = nullptr;
            fadeBricks.push_back(brick);
            if (Utils::random(8) == 0 && bonuses.size() < 5)
            {
                auto bonus = std::make_shared<Bonus>(Utils::random(Bonus::COUNT));
                bonus->setTranslateY(brick->getTranslateY());
                bonus->setVisible(true);
                bonus->setTranslateX(brick->getTranslateX() + (Config::BRICK_WIDTH - bonus->getWidth()) / 2);
                group->getChildren().add(bonus);
                bonuses.push_back(bonus);
            }
        }

        void updateLives()
        {
            while (static_cast<int>(lives.size()) > mainFrame.getLifeCount())
            {
                const auto lifeBat = lives.back();
                lives.pop_back();
                infoPanel->getChildren().remove(lifeBat);
            }
            // Add lifes (but no more than 9)
            const int maxVisibleLifes = 9;
            const double scale = 0.8;
            for (int life = static_cast<int>(lives.size()); life < std::min(mainFrame.getLifeCount(), maxVisibleLifes); life++)
            {
                auto lifeBonus = std::make_shared<Bonus>(Bonus::TYPE_LIFE);
                lifeBonus->setScaleX(scale);
                lifeBonus->setScaleY(scale);
                lifeBonus->setTranslateX(livesCaption->getTranslateX() + livesCaption->getBoundsInLocal().getWidth() + (life % 3) * lifeBonus->getWidth());
                lifeBonus->setTranslateY(livesCaption->getTranslateY() + (life / 3) * lifeBonus->getHeight() * MOB_SCALING);
                lives.push_back(lifeBonus);
                infoPanel->getChildren().add(lifeBonus);
            }
        }

        void correctBallSpeed()
        {
            double speed = std::sqrt(ballDirX * ballDirX + ballDirY * ballDirY);
            if (speed > Config::BALL_MAX_SPEED)
            {
                ballDirX *= Config::BALL_MAX_SPEED / speed;
                ballDirY *= Config::BALL_MAX_SPEED / speed;
                speed = Config::BALL_MAX_SPEED;
            }
            if (speed < Config::BALL_MIN_SPEED)
            {
                ballDirX *= Config::BALL_MIN_SPEED / speed;
                ballDirY *= Config::BALL_MIN_SPEED / speed;
                speed = Config::BALL_MIN_SPEED;
            }
            if (std::abs(ballDirX) < Config::BALL_MIN_COORD_SPEED)
            {
                ballDirX = Utils::sign(ballDirX) * Config::BALL_MIN_COORD_SPEED;
                ballDirY = Utils::sign(ballDirY) * std::sqrt(speed * speed - ballDirX * ballDirX);
            }
            else if (std::abs(ballDirY) < Config::BALL_MIN_COORD_SPEED)
            {
                ballDirY = Utils::sign(ballDirY) * Config::BALL_MIN_COORD_SPEED;
                ballDirX = Utils::sign(ballDirX) * std::sqrt(speed * speed - ballDirY * ballDirY);
            }
        }

        void lostLife()
        {
            mainFrame.decreaseLives();
            if (mainFrame.getLifeCount() < 0)
            {
                state = GAME_OVER;
                ball->setVisible(false);
                bat->setVisible(false);
                message->setImage(Config::getImages()[Config::IMAGE_GAMEOVER]);
                message->setTranslateX((Config::FIELD_WIDTH - message->getImage()->getWidth()) / 2);
                message->setTranslateY(Config::FIELD_Y + (Config::FIELD_HEIGHT - message->getImage()->getHeight()) / 2);
                message->setVisible(true);
                message->setOpacity(1);
            }
            else
            {
                updateLives();
                bat->changeSize(Bat::DEFAULT_SIZE);
                ball->changeSize(Ball::DEFAULT_SIZE);
                bat->setTranslateX((Config::FIELD_WIDTH - bat->getWidth()) / 2);
                ball->setTranslateX(Config::FIELD_WIDTH / 2 - ball->getDiameter() / 2);
                ball->setTranslateY(Config::BAT_Y - ball->getDiameter());
                state = BALL_CATCHED;
                catchedBonus = 0;
                ballDirX = (Utils::random(2) * 2 - 1) * Config::BALL_MIN_COORD_SPEED;
                ballDirY = -Config::BALL_MIN_SPEED;
            }
        }

        void initInfoPanel()
        {
            infoPanel = std::make_shared<Group>();
            roundCaption = std::make_shared<Text>();
            roundCaption->setText("ROUND");
            roundCaption->setTextOrigin(VPos::TOP);
            roundCaption->setFill(Color::rgb(51, 102, 51));
            const Font f("Impact", 18);
            roundCaption->setFont(f);
            roundCaption->setTranslateX(30);
            roundCaption->setTranslateY(128);
            round = std::make_shared<Text>();
            round->setTranslateX(roundCaption->getTranslateX() + roundCaption->getBoundsInLocal().getWidth() + Config::INFO_TEXT_SPACE);
            round->setTranslateY(roundCaption->getTranslateY());
            round->setText(std::to_string(levelNumber));
            round->setTextOrigin(VPos::TOP);
            round->setFont(f);
            round->setFill(Color::rgb(0, 204, 102));

            scoreCaption = std::make_shared<Text>();
            scoreCaption->setText("SCORE");
            scoreCaption->setFill(Color::rgb(51, 102, 51));
            scoreCaption->setTranslateX(30);
            scoreCaption->setTranslateY(164);
            scoreCaption->setTextOrigin(VPos::TOP);
            scoreCaption->setFont(f);
            score = std::make_shared<Text>();
            score->setTranslateX(scoreCaption->getTranslateX() + scoreCaption->getBoundsInLocal().getWidth() + Config::INFO_TEXT_SPACE);
            score->setTranslateY(scoreCaption->getTranslateY());
            score->setFill(Color::rgb(0, 204, 102));
            score->setTextOrigin(VPos::TOP);
            score->setFont(f);
            score->setText("");

            livesCaption = std::make_shared<Text>();
            livesCaption->setText("LIFE");
            livesCaption->setTranslateX(30);
            livesCaption->setTranslateY(200);
            livesCaption->setFill(Color::rgb(51, 102, 51));
            livesCaption->setTextOrigin(VPos::TOP);
            livesCaption->setFont(f);
            const Color INFO_LEGEND_COLOR = Color::rgb(0, 114, 188);
            const int infoWidth = Config::SCREEN_WIDTH - Config::FIELD_WIDTH;
            auto black = std::make_shared<Rectangle>();
            black->setWidth(infoWidth);
            black->setHeight(Config::SCREEN_HEIGHT);
            black->setFill(Color::BLACK);
            auto verLine = std::make_shared<ImageView>();
            verLine->setImage(std::make_shared<Image>(ensemble::resource("/ensemble/samples/shared-resources/brickImages/vline.png")));
            verLine->setTranslateX(3);
            auto logo = std::make_shared<ImageView>();
            logo->setImage(Config::getImages()[Config::IMAGE_LOGO]);
            logo->setTranslateX(30);
            logo->setTranslateY(30);
            auto legend = std::make_shared<Text>();
            legend->setTranslateX(30);
            legend->setTranslateY(310);
            legend->setText("LEGEND");
            legend->setFill(INFO_LEGEND_COLOR);
            legend->setTextOrigin(VPos::TOP);
            legend->setFont(Font("Impact", 18));
            infoPanel->getChildren().addAll(black, verLine, logo, roundCaption, round, scoreCaption, score, livesCaption, legend);
            for (int i = 0; i < Bonus::COUNT; i++)
            {
                auto bonus = std::make_shared<Bonus>(i);
                auto text = std::make_shared<Text>();
                text->setTranslateX(100);
                text->setTranslateY(350 + i * 40);
                text->setText(Bonus::NAMES[static_cast<std::size_t>(i)]);
                text->setFill(INFO_LEGEND_COLOR);
                text->setTextOrigin(VPos::TOP);
                text->setFont(Font("Arial", 12));
                bonus->setTranslateX(30 + (820 - 750 - bonus->getWidth()) / 2);
                bonus->setTranslateY(text->getTranslateY() - (bonus->getHeight() - text->getBoundsInLocal().getHeight()) / 2);
                // Workaround JFXC-2379
                infoPanel->getChildren().addAll(bonus, text);
            }
            infoPanel->setTranslateX(Config::FIELD_WIDTH);
        }

        void initContent(int level)
        {
            catchedBonus = 0;
            state = STARTING_LEVEL;
            batDirection = 0;
            levelNumber = level;
            ball = std::make_shared<Ball>();
            ball->setVisible(false);
            bat = std::make_shared<Bat>();
            bat->setTranslateY(Config::BAT_Y);
            bat->setVisible(false);
            message = std::make_shared<ImageView>();
            message->setImage(Config::getImages()[Config::IMAGE_READY]);
            message->setTranslateX((Config::FIELD_WIDTH - message->getImage()->getWidth()) / 2);
            message->setTranslateY(Config::FIELD_Y + (Config::FIELD_HEIGHT - message->getImage()->getHeight()) / 2);
            message->setVisible(false);
            initLevel();
            initStartingTimeline();
            initTimeline();
            initInfoPanel();
            auto background = std::make_shared<ImageView>();
            background->setFocusTraversable(true);
            background->setImage(Config::getImages()[Config::IMAGE_BACKGROUND]);
            background->setFitWidth(Config::SCREEN_WIDTH);
            background->setFitHeight(Config::SCREEN_HEIGHT);
            background->setOnMouseMoved([this](MouseEvent& me) {
                moveBat(me.getX() - bat->getWidth() / 2);
                me.consume();
            });
            background->setOnMouseDragged([this](MouseEvent& me) {
                // Support touch-only devices like some mobile phones
                moveBat(me.getX() - bat->getWidth() / 2);
                me.consume();
            });
            background->setOnMousePressed([this, background = background.get()](MouseEvent& me) {
                background->requestFocus();
                if (state == PLAYING)
                {
                    // Support touch-only devices like some mobile phones
                    moveBat(me.getX() - bat->getWidth() / 2);
                }
                if (state == BALL_CATCHED)
                    state = PLAYING;
                if (state == GAME_OVER)
                    mainFrame.changeState(MainFrame::SPLASH);
                me.consume();
            });
            background->setOnKeyPressed([this](KeyEvent& ke) {
                if ((ke.getCode() == KeyCode::POWER) || (ke.getCode() == KeyCode::X))
                    cnaui::application::Platform::exit();
                if (state == BALL_CATCHED && (ke.getCode() == KeyCode::SPACE || ke.getCode() == KeyCode::ENTER || ke.getCode() == KeyCode::PLAY))
                    state = PLAYING;
                if (state == GAME_OVER)
                    mainFrame.changeState(MainFrame::SPLASH);
                if (state == PLAYING && ke.getCode() == KeyCode::Q)
                {
                    // Lost life
                    lostLife();
                    return;
                }
                if ((ke.getCode() == KeyCode::LEFT || ke.getCode() == KeyCode::TRACK_PREV))
                    batDirection = -Config::BAT_SPEED;
                if ((ke.getCode() == KeyCode::RIGHT || ke.getCode() == KeyCode::TRACK_NEXT))
                    batDirection = Config::BAT_SPEED;
                if (ke.getCode() != KeyCode::TAB)
                    ke.consume();
            });
            background->setOnKeyReleased([this](KeyEvent& ke) {
                if (ke.getCode() == KeyCode::LEFT || ke.getCode() == KeyCode::RIGHT || ke.getCode() == KeyCode::TRACK_PREV || ke.getCode() == KeyCode::TRACK_NEXT)
                {
                    batDirection = 0;
                    ke.consume();
                }
            });
            group->getChildren().add(background);
            for (int row = 0; row < static_cast<int>(bricks.size()) / Config::FIELD_BRICK_IN_ROW; row++)
                for (int col = 0; col < Config::FIELD_BRICK_IN_ROW; col++)
                    if (const auto b = getBrick(row, col)) //tmp
                        group->getChildren().add(b);
            group->getChildren().addAll(message, ball, bat, infoPanel);
        }
    };

    void MainFrame::endGame()
    {
        if (splash)
            splash->stop();
        if (level)
            level->stop();
    }

    void MainFrame::restartGame()
    {
        if (splash)
            splash->start();
        if (level)
            level->restart();
    }

    void MainFrame::changeState(int newState)
    {
        this->state = newState;
        if (splash)
            splash->stop();
        if (level)
            level->stop();
        retired.clear();
        if (state < 1 || state > LevelData::getLevelsCount())
        {
            if (level)
            {
                root.getChildren().remove(level);
                retired.push_back(level);
            }
            level = nullptr;
            splash = std::make_shared<Splash>(*this);
            root.getChildren().add(splash);
            splash->start();
        }
        else
        {
            if (splash)
            {
                root.getChildren().remove(splash);
                retired.push_back(splash);
            }
            splash = nullptr;
            if (level)
            {
                root.getChildren().remove(level);
                retired.push_back(level);
            }
            level = std::make_shared<Level>(*this, state);
            root.getChildren().add(level);
            level->start();
        }
    }

    class BrickBreakerApp final : public ensemble::SampleApp
    {
    public:
        [[nodiscard]] MainFrame& getMainFrame() const { return *mainFrame; }

        ensemble::ParentPtr createContent() override
        {
            Config::initialize();
            auto root = std::make_shared<Pane>();
            root->setPrefSize(960, 720);
            root->setMaxSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);
            root->setMinSize(Pane::USE_PREF_SIZE, Pane::USE_PREF_SIZE);
            mainFrame = std::make_unique<MainFrame>(*root);
            mainFrame->changeState(MainFrame::SPLASH);
            root_ = root;
            return root;
        }

        void stop() override { getMainFrame().endGame(); }
        void play() override { getMainFrame().restartGame(); }

    private:
        std::shared_ptr<Pane> root_;
        std::unique_ptr<MainFrame> mainFrame;
    };

    const ensemble::Registration registration("Graphics 2d", "Brick Breaker", [] { return std::make_shared<BrickBreakerApp>(); });
}
