// SPDX-License-Identifier: MIT
// Sample.java of fx-ui-controls (MIT, Copyright (c) 2018 Jonathan Giles, see ../LICENSE), ported to CNAUI.
#pragma once

#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include <CNAUI/scene/Node.hpp>
#include <CNAUI/scene/layout/Pane.hpp>

namespace samples
{
    /// The console of the application: Consumer<String> in Java.
    using Console = std::function<void(const std::string&)>;

    /// One demonstration. In Java the name comes from the name of the class without "Demo"; C++ has no names of classes,
    /// so every sample gives it to the constructor.
    class Sample
    {
    public:
        explicit Sample(std::string name) : name_(std::move(name)) {}
        virtual ~Sample() = default;

        virtual void buildDemo(cnaui::scene::layout::Pane& container, Console console) = 0;
        [[nodiscard]] const std::string& getName() const { return name_; }
        virtual std::optional<cnaui::scene::NodePtr> buildControlPanel() { return std::nullopt; }

    private:
        std::string name_;
    };
    using SamplePtr = std::shared_ptr<Sample>;

    /// All samples: Java finds the classes of the package by reflection, which C++ does not have.
    std::vector<SamplePtr> allSamples();
}
