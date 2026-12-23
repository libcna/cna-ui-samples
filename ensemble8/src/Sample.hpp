// SPDX-License-Identifier: MIT
// What the browser knows of a sample. Not part of Ensemble8: there each sample is an Application with createContent(),
// and the shell finds them by reflection; here each port registers itself.
#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include <CNAUI/scene/Parent.hpp>

#include "Playground.hpp"

namespace ensemble
{
    using ParentPtr = std::shared_ptr<cnaui::scene::Parent>;

    /// One sample: the Application of Ensemble8 without start() and main(), which the browser takes over.
    class SampleApp
    {
    public:
        virtual ~SampleApp() = default;
        virtual ParentPtr createContent() = 0;
        /// For samples that animate: called once the content is shown, and when it goes away.
        virtual void play() {}
        virtual void stop() {}
        /// What the source names with @playground, in its order.
        virtual std::vector<PlaygroundItem> playground() { return {}; }
    };
    using SampleAppPtr = std::shared_ptr<SampleApp>;

    struct SampleInfo
    {
        std::string category; ///< as in Ensemble8: "Layout", "Graphics 2d/Shapes", ...
        std::string name;     ///< @sampleName of the Java source
        std::function<SampleAppPtr()> make;
    };

    /// All registered samples, in the order of registration.
    inline std::vector<SampleInfo>& samples()
    {
        static std::vector<SampleInfo> all;
        return all;
    }

    /// Registers a sample when the program starts: `const ensemble::Registration registration("Layout", "HBox", ...);`.
    struct Registration
    {
        Registration(std::string category, std::string name, std::function<SampleAppPtr()> make)
        {
            samples().push_back({std::move(category), std::move(name), std::move(make)});
        }
    };

    /// getClass().getResource...() of Java: the resources of the samples lie next to the sources.
    inline std::string resource(const std::string& path) { return std::string(ENSEMBLE8_RESOURCES) + path; }
}
