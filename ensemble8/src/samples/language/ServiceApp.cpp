// SPDX-License-Identifier: BSD-3-Clause
// ServiceApp.java, GetDailySalesService.java, GetDailySalesTask.java and DailySales.java of Ensemble8 (Copyright (c) 2008, 2016, Oracle and/or its
// affiliates; BSD 3-Clause, see ../../../LICENSE), ported to CNAUI. The originals are in
// java/ensemble/samples/language/concurrency/service/.
#include <chrono>
#include <ctime>
#include <memory>
#include <string>
#include <thread>

#include <CNAUI/collections/FXCollections.hpp>
#include <CNAUI/concurrent/Service.hpp>
#include <CNAUI/reflect/TypeRegistry.hpp>
#include <CNAUI/scene/control/ProgressIndicator.hpp>
#include <CNAUI/scene/control/TableView.hpp>
#include <CNAUI/scene/control/cell/PropertyValueFactory.hpp>
#include <CNAUI/scene/control/Button.hpp>
#include <CNAUI/geometry/Insets.hpp>
#include <CNAUI/scene/layout/VBox.hpp>
#include <CNAUI/scene/layout/Region.hpp>
#include <CNAUI/scene/layout/StackPane.hpp>

#include "../../Sample.hpp"

using namespace cnaui::concurrent;
using namespace cnaui::scene::control;
using namespace cnaui::scene::control::cell;
using namespace cnaui::scene::layout;
using cnaui::collections::FXCollections;
using cnaui::collections::ObservableList;

namespace
{
    /// A java.util.Date as the sample uses it: made from a time, written as Date.toString() writes it.
    class Date
    {
    public:
        Date() : time_(std::time(nullptr)) {}
        explicit Date(std::time_t seconds) : time_(seconds) {}
        /// "Thu Jan 01 00:00:00 UTC 1970", in the local time zone.
        [[nodiscard]] std::string toString() const
        {
            char text[64] = {};
            std::strftime(text, sizeof text, "%a %b %d %H:%M:%S %Z %Y", std::localtime(&time_)); // NOLINT(concurrency-mt-unsafe): not shared
            return text;
        }

    private:
        std::time_t time_;
    };

    /// A class containing information about daily sales.
    class DailySales
    {
    public:
        DailySales() = default;
        DailySales(int id, int qty, Date date) : dailySalesId(id), quantity(qty), date(date) {}
        [[nodiscard]] int getDailySalesId() const { return dailySalesId; }
        void setDailySalesId(int id) { dailySalesId = id; }
        [[nodiscard]] int getQuantity() const { return quantity; }
        void setQuantity(int qty) { quantity = qty; }
        [[nodiscard]] Date getDate() const { return date; }
        void setDate(Date value) { date = value; }

    private:
        int dailySalesId = 0;
        int quantity = 0;
        Date date;
    };
    using DailySalesPtr = std::shared_ptr<DailySales>;
    using Sales = std::shared_ptr<ObservableList<DailySalesPtr>>;

    /// A task that waits a while and then returns the daily sales.
    class GetDailySalesTask final : public Task<Sales>
    {
    protected:
        Sales call() override
        {
            for (int i = 0; i < 500; i++)
            {
                updateProgress(i, 500);
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
            }
            auto sales = FXCollections::observableArrayList<DailySalesPtr>();
            sales->add(std::make_shared<DailySales>(1, 5000, Date()));
            sales->add(std::make_shared<DailySales>(2, 2473, Date(0)));
            return sales;
        }
    };

    /// C++ has no reflection: what PropertyValueFactory finds by name is described once. DailySales has getters and no
    /// properties, which PropertyValueFactory reads as in JavaFX.
    void describe(const std::string& name)
    {
        cnaui::reflect::TypeRegistry::add<DailySales>(name)
            .value("dailySalesId", &DailySales::getDailySalesId)
            .value("quantity", &DailySales::getQuantity)
            .value("date", [](const DailySales& sales) { return sales.getDate().toString(); });
    }

    /// The columns of the original, raw TableColumns that show what the getters give as text.
    void addColumns(TableView<DailySalesPtr>& tableView)
    {
        auto idCol = std::make_shared<TableColumn<DailySalesPtr, std::string>>();
        idCol->setText("ID");
        idCol->setCellValueFactory(PropertyValueFactory<DailySalesPtr, std::string>("dailySalesId"));
        idCol->setPrefWidth(32);
        tableView.getColumns().add(idCol);
        auto qtyCol = std::make_shared<TableColumn<DailySalesPtr, std::string>>();
        qtyCol->setText("Qty");
        qtyCol->setCellValueFactory(PropertyValueFactory<DailySalesPtr, std::string>("quantity"));
        qtyCol->setPrefWidth(60);
        tableView.getColumns().add(qtyCol);
        auto dateCol = std::make_shared<TableColumn<DailySalesPtr, std::string>>();
        dateCol->setText("Date");
        dateCol->setCellValueFactory(PropertyValueFactory<DailySalesPtr, std::string>("date"));
        dateCol->setMinWidth(240);
        tableView.getColumns().add(dateCol);
    }

    /// A service that makes a task for fetching the data each time it runs.
    class GetDailySalesService final : public Service<Sales>
    {
    protected:
        /// Create and return the task for fetching the data.
        std::shared_ptr<Task<Sales>> createTask() override { return std::make_shared<GetDailySalesTask>(); }
    };

    /// This sample demonstrates the use of a Service: Refresh runs it again, and a progress indicator shows its progress.
    class ServiceApp final : public ensemble::SampleApp
    {
    public:
        ServiceApp() { describe("ensemble.samples.language.concurrency.service.DailySales"); }

        ensemble::ParentPtr createContent() override
        {
            auto vbox = std::make_shared<VBox>(5);
            vbox->setPadding(cnaui::geometry::Insets(12));
            auto tableView = std::make_shared<TableView<DailySalesPtr>>();
            auto button = std::make_shared<Button>("Refresh");
            button->setOnAction([this] { service->restart(); });
            vbox->setPrefHeight(160);
            vbox->getChildren().addAll(tableView, button);
            auto veil = std::make_shared<Region>();
            veil->setStyle("-fx-background-color: rgba(0, 0, 0, 0.4)");
            veil->setPrefSize(240, 160);
            auto p = std::make_shared<ProgressIndicator>();
            p->setMaxSize(140, 140);
            // Define table columns
            addColumns(*tableView);
            p->progressProperty().bind(service->progressProperty());
            veil->visibleProperty().bind(service->runningProperty());
            p->visibleProperty().bind(service->runningProperty());
            tableView->itemsProperty().bind(service->valueProperty());
            tableView->setMinSize(240, 140);
            auto stack = std::make_shared<StackPane>();
            stack->getChildren().addAll(vbox, veil, p);
            service->start();
            return stack;
        }

    private:
        std::shared_ptr<GetDailySalesService> service = std::make_shared<GetDailySalesService>();
    };

    const ensemble::Registration registration("Language/Concurrency", "Service", [] { return std::make_shared<ServiceApp>(); });
}
