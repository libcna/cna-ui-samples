// SPDX-License-Identifier: BSD-3-Clause
// PaginationApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see ../../../LICENSE),
// ported to CNAUI. The original is java/ensemble/samples/controls/pagination/PaginationApp.java.
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/geometry/Pos.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/scene/control/Label.hpp>
#include <CNAUI/scene/control/Pagination.hpp>
#include <CNAUI/scene/image/Image.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/layout/VBox.hpp>

#include "../../Sample.hpp"

using namespace cnaui::scene;
using namespace cnaui::scene::control;
using namespace cnaui::scene::layout;
using cnaui::geometry::Pos;
namespace playground = ensemble::playground;

namespace
{
    /// A sample that demonstrates pagination.
    class PaginationApp final : public ensemble::SampleApp
    {
    public:
        ensemble::ParentPtr createContent() override
        {
            auto outerBox = std::make_shared<VBox>();
            outerBox->setAlignment(Pos::CENTER);

            // Images for our pages
            for (int i = 0; i < 7; i++)
                images[i] = std::make_shared<cnaui::scene::image::Image>(ensemble::resource(urls[i]), false);

            pagination = std::make_shared<Pagination>(7);
            pagination->setPageFactory([this](int pageIndex) -> NodePtr { return createAnimalPage(pageIndex); });

            // Style can be numeric page indicators or bullet indicators
            auto styleButton = std::make_shared<Button>("Toggle pagination style");
            styleButton->setOnAction([this] {
                auto& styleClass = pagination->getStyleClass();
                if (!styleClass.contains(Pagination::STYLE_CLASS_BULLET))
                    styleClass.add(Pagination::STYLE_CLASS_BULLET);
                else
                    styleClass.remove(Pagination::STYLE_CLASS_BULLET);
            });

            outerBox->getChildren().addAll(pagination, styleButton);
            return outerBox;
        }

    private:
        std::shared_ptr<cnaui::scene::image::Image> images[7];
        static constexpr const char* urls[] = {
            "/ensemble/samples/shared-resources/Animal1.jpg",
            "/ensemble/samples/shared-resources/Animal2.jpg",
            "/ensemble/samples/shared-resources/Animal3.jpg",
            "/ensemble/samples/shared-resources/Animal4.jpg",
            "/ensemble/samples/shared-resources/Animal5.jpg",
            "/ensemble/samples/shared-resources/Animal6.jpg",
            "/ensemble/samples/shared-resources/Animal7.jpg"
        };
        std::shared_ptr<Pagination> pagination;

        // Creates the content for a single page
        std::shared_ptr<VBox> createAnimalPage(int pageIndex)
        {
            auto box = std::make_shared<VBox>();
            auto iv = std::make_shared<cnaui::scene::image::ImageView>(images[pageIndex]);
            box->setAlignment(Pos::CENTER);
            auto desc = std::make_shared<Label>("PAGE " + std::to_string(pageIndex + 1));
            box->getChildren().addAll(iv, desc);
            return box;
        }
    };

    const ensemble::Registration registration("Controls", "Pagination", [] { return std::make_shared<PaginationApp>(); });
}
