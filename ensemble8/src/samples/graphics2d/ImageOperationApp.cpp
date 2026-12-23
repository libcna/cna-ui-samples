// SPDX-License-Identifier: BSD-3-Clause
// ImageOperationApp.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its affiliates; BSD 3-Clause, see
// ../../../LICENSE), ported to CNAUI. The original is java/ensemble/samples/graphics2d/images/imageoperator/ImageOperationApp.java.
#include <cmath>
#include <memory>
#include <numbers>
#include <vector>

#include <CNAUI/beans/property/Properties.hpp>
#include <CNAUI/scene/image/ImageView.hpp>
#include <CNAUI/scene/image/PixelWriter.hpp>
#include <CNAUI/scene/image/WritableImage.hpp>
#include <CNAUI/scene/layout/StackPane.hpp>
#include <CNAUI/scene/paint/Color.hpp>

#include "../../Playground.hpp"
#include "../../Sample.hpp"

using namespace cnaui::scene::image;
using namespace cnaui::scene::layout;
using cnaui::scene::paint::Color;
namespace playground = ensemble::playground;

namespace
{
    /// A sample that demonstrates the use of two different constructors in the Image class.
    class ImageOperationApp final : public ensemble::SampleApp
    {
    public:
        cnaui::beans::property::DoubleProperty& gridSizeProperty() { return gridSize; }
        cnaui::beans::property::DoubleProperty& hueFactorProperty() { return hueFactor; }
        cnaui::beans::property::DoubleProperty& hueOffsetProperty() { return hueOffset; }

        ensemble::ParentPtr createContent() override
        {
            auto root = std::make_shared<StackPane>();
            img = std::make_shared<WritableImage>(200, 200);
            const auto render = [this](const cnaui::beans::Observable&) { renderImage(*img, gridSize.get(), hueFactor.get(), hueOffset.get()); };
            gridSize.addListener(cnaui::beans::InvalidationListener(render));
            hueFactor.addListener(cnaui::beans::InvalidationListener(render));
            hueOffset.addListener(cnaui::beans::InvalidationListener(render));
            renderImage(*img, 3.0, 12.0, 240.0);
            auto view = std::make_shared<ImageView>(img);
            root->getChildren().add(view);
            return root;
        }

        std::vector<ensemble::PlaygroundItem> playground() override
        {
            return {
                playground::number("Grid Size", gridSize, 0, 10),
                playground::number("Hue Factor", hueFactor, 0, 32),
                playground::number("Hue Offset", hueOffset, 0, 360),
            };
        }

    private:
        cnaui::beans::property::DoubleProperty gridSize{3.0};
        cnaui::beans::property::DoubleProperty hueFactor{12.0};
        cnaui::beans::property::DoubleProperty hueOffset{240.0};
        std::shared_ptr<WritableImage> img;

        static void renderImage(WritableImage& img, double gridSize, double hueFactor, double hueOffset)
        {
            const auto pw = img.getPixelWriter();
            const double w = img.getWidth();
            const double h = img.getHeight();
            double xRatio = 0.0;
            double yRatio = 0.0;
            double hue = 0.0;

            for (int y = 0; y < h; y++)
            {
                for (int x = 0; x < w; x++)
                {
                    xRatio = x / w;
                    yRatio = y / h;
                    hue = std::sin(yRatio * (gridSize * std::numbers::pi)) * std::sin(xRatio * (gridSize * std::numbers::pi)) * std::tan(hueFactor / 20.0) * 360.0 + hueOffset;
                    const Color c = Color::hsb(hue, 1.0, 1.0);
                    pw->setColor(x, y, c);
                }
            }
        }
    };

    const ensemble::Registration registration("Graphics 2d/Images", "Image Operation", [] { return std::make_shared<ImageOperationApp>(); });
}
