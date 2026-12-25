// SPDX-License-Identifier: MIT
// A browser of the ported samples of Ensemble8: the categories and samples as a tree on the left, the chosen sample on
// the right. Not a port of the shell of Ensemble8, which needs Lucene for its search and a WebView for its pages.
//
// usage: ensemble8 [Category/Name]   opens that sample, for example "Layout/HBox"
#include <algorithm>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <tuple>
#include <vector>

#include <CNAUI/application/Application.hpp>
#include <CNAUI/geometry/Insets.hpp>
#include <CNAUI/scene/Scene.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/control/TreeItem.hpp>
#include <CNAUI/scene/control/TreeView.hpp>
#include <CNAUI/scene/layout/BorderPane.hpp>
#include <CNAUI/scene/layout/StackPane.hpp>
#include <CNAUI/scene/layout/VBox.hpp>
#include <CNAUI/stage/Stage.hpp>

#include "Sample.hpp"

using namespace cnaui;
using namespace cnaui::scene::control;
using cnaui::scene::layout::BorderPane;
using cnaui::scene::layout::StackPane;
using cnaui::scene::layout::VBox;

class EnsembleApp : public application::Application
{
public:
    void start(stage::Stage& stage) override
    {
        auto root = std::make_shared<TreeItem<std::string>>("Samples");
        root->setExpanded(true);
        // The categories nest at "/" as in Ensemble8 ("Animation/Transitions" lies in "Animation"); all in the order of
        // their names.
        std::vector<std::size_t> order(ensemble::samples().size());
        for (std::size_t i = 0; i < order.size(); ++i)
            order[i] = i;
        std::ranges::sort(order, [](std::size_t a, std::size_t b) {
            const auto& x = ensemble::samples()[a];
            const auto& y = ensemble::samples()[b];
            return std::tie(x.category, x.name) < std::tie(y.category, y.name);
        });
        std::map<std::string, std::shared_ptr<TreeItem<std::string>>> categories;
        const std::function<std::shared_ptr<TreeItem<std::string>>(const std::string&)> category = [&](const std::string& path) {
            auto& found = categories[path];
            if (!found)
            {
                const auto slash = path.rfind('/');
                found = std::make_shared<TreeItem<std::string>>(slash == std::string::npos ? path : path.substr(slash + 1));
                found->setExpanded(true);
                (slash == std::string::npos ? root : category(path.substr(0, slash)))->getChildren().add(found);
            }
            return found;
        };
        byIndex_.resize(order.size());
        for (const std::size_t i : order)
        {
            const auto& info = ensemble::samples()[i];
            auto item = std::make_shared<TreeItem<std::string>>(info.name);
            category(info.category)->getChildren().add(item);
            items_[item.get()] = i;
            byIndex_[i] = item;
        }

        auto tree = std::make_shared<TreeView<std::string>>(root);
        tree->setShowRoot(false);
        tree->setPrefWidth(230);
        title_ = std::make_shared<Label>("Choose a sample");
        title_->setStyle("-fx-font-size: 1.5em;");
        area_ = std::make_shared<StackPane>();
        playground_ = std::make_shared<VBox>(4);
        playground_->setPadding(geometry::Insets(0, 0, 0, 10));
        playground_->setPrefWidth(220);
        auto right = std::make_shared<BorderPane>(area_, title_, playground_, nullptr, nullptr);
        right->setPadding(geometry::Insets(10));
        auto layout = std::make_shared<BorderPane>(right, nullptr, nullptr, nullptr, tree);

        tree->getSelectionModel()->selectedItemProperty().addListener([this](const auto&, const auto&, const std::shared_ptr<TreeItem<std::string>>& item) {
            if (const auto found = items_.find(item.get()); found != items_.end())
                show(found->second);
        });

        // --still=<category/name> shows the content of one sample alone in a window of its size, without starting its
        // animations: its first frame, for a picture beside that of the original (not part of Ensemble8).
        if (const auto still = getParameters().getNamed().find("still"); still != getParameters().getNamed().end())
        {
            for (std::size_t i = 0; i < byIndex_.size(); ++i)
                if (ensemble::samples()[i].category + "/" + ensemble::samples()[i].name == still->second)
                {
                    current_ = ensemble::samples()[i].make();
                    stage.setScene(std::make_shared<scene::Scene>(current_->createContent()));
                    current_->stop(); // also what a sample starts itself, as 3D Sphere its rotation
                    stage.setX(0);
                    stage.setY(0);
                    stage.show();
                    return;
                }
        }

        // A sample named on the command line is opened at once.
        if (!getParameters().getUnnamed().empty())
            for (std::size_t i = 0; i < byIndex_.size(); ++i)
                if (ensemble::samples()[i].category + "/" + ensemble::samples()[i].name == getParameters().getUnnamed().front())
                    tree->getSelectionModel()->select(tree->getRow(byIndex_[i]));

        stage.setScene(std::make_shared<scene::Scene>(layout, 1024, 768));
        stage.setTitle("Ensemble8 samples on CNAUI");
        stage.show();
    }

    void stop() override
    {
        if (current_)
            current_->stop();
    }

private:
    void show(std::size_t index)
    {
        if (current_)
            current_->stop();
        playground_->getChildren().clear(); // its editors are bound to the properties of the old sample
        const auto& info = ensemble::samples()[index];
        current_ = info.make();
        title_->setText(info.category + " / " + info.name);
        area_->getChildren().setAll(current_->createContent());
        const auto items = current_->playground();
        if (!items.empty())
            playground_->getChildren().add(std::make_shared<Label>("Playground"));
        for (const auto& item : items)
            playground_->getChildren().addAll(std::make_shared<Label>(item.name), item.editor());
        current_->play();
    }

    std::map<const TreeItem<std::string>*, std::size_t> items_;
    std::vector<std::shared_ptr<TreeItem<std::string>>> byIndex_;
    std::shared_ptr<Label> title_;
    std::shared_ptr<StackPane> area_;
    std::shared_ptr<VBox> playground_;
    ensemble::SampleAppPtr current_;
};

int main(int argc, char** argv) { return application::Application::launch<EnsembleApp>(argc, argv); }
