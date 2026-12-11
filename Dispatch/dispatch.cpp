#include "dispatch.h"

#include <algorithm>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <queue>
#include <sstream>
#include <vector>

namespace {
    // A small linked queue is used to demonstrate FIFO dispatch.
    class NormalQueue {
    private:
        struct Node {
            DispatchOrder data;
            Node* next;
            explicit Node(const DispatchOrder& order)
                : data(order), next(nullptr) {}
        };

        Node* frontNode = nullptr;
        Node* rearNode = nullptr;

    public:
        ~NormalQueue() {
            while (!empty()) {
                pop();
            }
        }

        bool empty() const {
            return frontNode == nullptr;
        }

        void push(const DispatchOrder& order) {
            Node* node = new Node(order);

            if (rearNode == nullptr) {
                frontNode = rearNode = node;
            } else {
                rearNode->next = node;
                rearNode = node;
            }
        }

        DispatchOrder pop() {
            if (empty()) {
                throw std::runtime_error("Queue is empty");
            }

            Node* oldFront = frontNode;
            DispatchOrder result = oldFront->data;
            frontNode = frontNode->next;

            if (frontNode == nullptr) {
                rearNode = nullptr;
            }

            delete oldFront;
            return result;
        }
    };

    // A binary min-heap: lower priority number is more urgent.
    // Arrival sequence breaks ties, preserving FIFO for equal priorities.
    class UrgentPriorityQueue {
    private:
        std::vector<DispatchOrder> heap;

        static bool comesFirst(const DispatchOrder& a,
                               const DispatchOrder& b) {
            if (a.priority != b.priority) {
                return a.priority < b.priority;
            }
            return a.arrivalSequence < b.arrivalSequence;
        }

        void siftUp(std::size_t index) {
            while (index > 0) {
                std::size_t parent = (index - 1) / 2;
                if (!comesFirst(heap[index], heap[parent])) break;
                std::swap(heap[index], heap[parent]);
                index = parent;
            }
        }

        void siftDown(std::size_t index) {
            while (true) {
                std::size_t left = index * 2 + 1;
                std::size_t right = index * 2 + 2;
                std::size_t best = index;

                if (left < heap.size() &&
                    comesFirst(heap[left], heap[best])) {
                    best = left;
                }

                if (right < heap.size() &&
                    comesFirst(heap[right], heap[best])) {
                    best = right;
                }

                if (best == index) break;

                std::swap(heap[index], heap[best]);
                index = best;
            }
        }

    public:
        bool empty() const {
            return heap.empty();
        }

        void push(const DispatchOrder& order) {
            heap.push_back(order);
            siftUp(heap.size() - 1);
        }

        DispatchOrder pop() {
            if (empty()) {
                throw std::runtime_error("Priority queue is empty");
            }

            DispatchOrder result = heap.front();
            heap.front() = heap.back();
            heap.pop_back();

            if (!heap.empty()) {
                siftDown(0);
            }

            return result;
        }
    };
}

DispatchManager::DispatchManager(
    const std::string& ordersPath,
    const std::string& stockPath,
    const std::string& dispatchPath
)
    : ordersFile(ordersPath),
      stockFile(stockPath),
      dispatchFile(dispatchPath),
      history(dispatchPath),
      nextSequence(1) {
    load();
}

void DispatchManager::load() {
    std::filesystem::path ordersPath(ordersFile);
    std::filesystem::path stockPath(stockFile);
    std::filesystem::path dispatchPath(dispatchFile);

    if (ordersPath.has_parent_path()) {
        std::filesystem::create_directories(ordersPath.parent_path());
    }
    if (stockPath.has_parent_path()) {
        std::filesystem::create_directories(stockPath.parent_path());
    }
    if (dispatchPath.has_parent_path()) {
        std::filesystem::create_directories(dispatchPath.parent_path());
    }

    history.load();
    loadOrders();
}

void DispatchManager::loadOrders() {
    orders.clear();
    nextSequence = 1;

    std::ifstream input(ordersFile);
    if (!input.is_open()) {
        return; // Orders file may be created by Member 2 later.
    }

    std::string line;
    while (std::getline(input, line)) {
        if (line.empty()) continue;

        std::stringstream row(line);
        DispatchOrder order;
        std::string quantityText;
        std::string priorityText;

        if (!std::getline(row, order.orderId, '|') ||
            !std::getline(row, order.locationId, '|') ||
            !std::getline(row, order.productId, '|') ||
            !std::getline(row, quantityText, '|') ||
            !std::getline(row, priorityText, '|') ||
            !std::getline(row, order.status)) {
            continue;
        }

        try {
            order.quantity = std::stoi(quantityText);
            order.priority = std::stoi(priorityText);
        } catch (...) {
            continue; // Ignore malformed records safely.
        }

        if (order.quantity <= 0 || order.orderId.empty() ||
            order.productId.empty()) {
            continue;
        }

        order.arrivalSequence = nextSequence++;
        orders.push_back(order);
    }
}

bool DispatchManager::saveOrders() const {
    const std::string temporaryFile = ordersFile + ".tmp";
    std::ofstream output(temporaryFile);

    if (!output.is_open()) {
        std::cerr << "Error: Could not save orders.\n";
        return false;
    }

    for (const auto& order : orders) {
        output << order.orderId << '|'
               << order.locationId << '|'
               << order.productId << '|'
               << order.quantity << '|'
               << order.priority << '|'
               << order.status << '\n';
    }

    output.close();
    if (!output.good()) {
        std::filesystem::remove(temporaryFile);
        std::cerr << "Error: Failed writing orders file.\n";
        return false;
    }

    std::error_code error;
    std::filesystem::rename(temporaryFile, ordersFile, error);

    if (error) {
        // Windows may not replace an existing file with rename.
        std::filesystem::remove(ordersFile, error);
        error.clear();
        std::filesystem::rename(temporaryFile, ordersFile, error);
    }

    if (error) {
        std::cerr << "Error: Could not replace orders file: "
                  << error.message() << '\n';
        return false;
    }

    return true;
}

bool DispatchManager::alreadyDispatched(const std::string& orderId) const {
    for (const auto& record : history.getRecords()) {
        if (record.orderId == orderId &&
            record.status == "Dispatched") {
            return true;
        }
    }
    return false;
}

bool DispatchManager::deductStock(const std::string& productId, int quantity) {
    // stock.txt format: productID|binID|quantity
    struct StockRow {
        std::string product;
        std::string bin;
        int quantity;
    };

    std::vector<StockRow> stockRows;
    std::ifstream input(stockFile);

    if (!input.is_open()) {
        std::cout << "Dispatch rejected: stock file is unavailable.\n";
        return false;
    }

    std::string line;
    int totalAvailable = 0;

    while (std::getline(input, line)) {
        if (line.empty()) continue;

        std::stringstream row(line);
        StockRow item;
        std::string quantityText;

        if (!std::getline(row, item.product, '|') ||
            !std::getline(row, item.bin, '|') ||
            !std::getline(row, quantityText)) {
            continue;
        }

        try {
            item.quantity = std::stoi(quantityText);
        } catch (...) {
            continue;
        }

        if (item.quantity < 0) continue;

        if (item.product == productId) {
            totalAvailable += item.quantity;
        }

        stockRows.push_back(item);
    }
    input.close();

    if (totalAvailable < quantity) {
        std::cout << "Dispatch rejected: insufficient stock for product "
                  << productId << ". Available: " << totalAvailable
                  << ", Required: " << quantity << ".\n";
        return false;
    }

    int remaining = quantity;

    // Deduct across bins in file order, only after total stock is validated.
    for (auto& item : stockRows) {
        if (item.product == productId && remaining > 0) {
            int deduction = std::min(item.quantity, remaining);
            item.quantity -= deduction;
            remaining -= deduction;
        }
    }

    const std::string temporaryFile = stockFile + ".tmp";
    std::ofstream output(temporaryFile);

    if (!output.is_open()) {
        std::cout << "Dispatch rejected: cannot write stock file.\n";
        return false;
    }

    for (const auto& item : stockRows) {
        output << item.product << '|'
               << item.bin << '|'
               << item.quantity << '\n';
    }

    output.close();
    if (!output.good()) {
        std::filesystem::remove(temporaryFile);
        std::cout << "Dispatch rejected: failed to save stock update.\n";
        return false;
    }

    std::error_code error;
    std::filesystem::rename(temporaryFile, stockFile, error);

    if (error) {
        std::filesystem::remove(stockFile, error);
        error.clear();
        std::filesystem::rename(temporaryFile, stockFile, error);
    }

    if (error) {
        std::cout << "Dispatch rejected: could not update stock file.\n";
        return false;
    }

    return true;
}

std::string DispatchManager::generateDispatchId() const {
    int highest = 0;

    for (const auto& record : history.getRecords()) {
        if (record.dispatchId.size() > 1 &&
            record.dispatchId[0] == 'D') {
            try {
                highest = std::max(
                    highest,
                    std::stoi(record.dispatchId.substr(1))
                );
            } catch (...) {
                // Ignore non-standard IDs.
            }
        }
    }

    std::ostringstream id;
    id << 'D' << std::setw(4) << std::setfill('0') << highest + 1;
    return id.str();
}

std::string DispatchManager::currentDateTime() const {
    std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);

    if (local == nullptr) return "Unknown";

    std::ostringstream result;
    result << std::put_time(local, "%Y-%m-%d %H:%M:%S");
    return result.str();
}

void DispatchManager::rebuildQueues() {
    // Kept as a named step to make the queue-building rule explicit.
    // Queues are rebuilt from Confirmed orders on every processing request.
}

void DispatchManager::processNormalQueue() {
    loadOrders();
    history.load();

    NormalQueue normalQueue;

    for (const auto& order : orders) {
        if (order.status == "Confirmed" && order.priority == 0 &&
            !alreadyDispatched(order.orderId)) {
            normalQueue.push(order);
        }
    }

    if (normalQueue.empty()) {
        std::cout << "\nNo confirmed normal orders are waiting for dispatch.\n";
        return;
    }

    std::cout << "\nProcessing normal FIFO dispatch queue...\n";

    while (!normalQueue.empty()) {
        DispatchOrder order = normalQueue.pop();

        if (!deductStock(order.productId, order.quantity)) {
            std::cout << "Order " << order.orderId
                      << " remains Confirmed and was not dispatched.\n";
            continue;
        }

        DispatchRecord record{
            generateDispatchId(),
            order.orderId,
            currentDateTime(),
            "Dispatched"
        };

        if (!history.addRecord(record)) {
            std::cout << "Could not save dispatch record for order "
                      << order.orderId << ". Check dispatch.txt.\n";
            std::cout << "IMPORTANT: stock was already deducted; restore it "
                         "manually before retrying this order.\n";
            continue;
        }

        for (auto& storedOrder : orders) {
            if (storedOrder.orderId == order.orderId) {
                storedOrder.status = "Dispatched";
                break;
            }
        }

        if (!saveOrders()) {
            std::cout << "Warning: dispatch was recorded, but order status "
                         "could not be saved.\n";
        }

        std::cout << "Dispatched Order: " << order.orderId
                  << " | Dispatch ID: " << record.dispatchId << '\n';
    }
}

void DispatchManager::processPriorityQueue() {
    loadOrders();
    history.load();

    UrgentPriorityQueue urgentQueue;

    for (const auto& order : orders) {
        if (order.status == "Confirmed" && order.priority > 0 &&
            !alreadyDispatched(order.orderId)) {
            urgentQueue.push(order);
        }
    }

    if (urgentQueue.empty()) {
        std::cout << "\nNo confirmed urgent orders are waiting for dispatch.\n";
        return;
    }

    std::cout << "\nProcessing urgent priority queue...\n";

    while (!urgentQueue.empty()) {
        DispatchOrder order = urgentQueue.pop();

        if (!deductStock(order.productId, order.quantity)) {
            std::cout << "Order " << order.orderId
                      << " remains Confirmed and was not dispatched.\n";
            continue;
        }

        DispatchRecord record{
            generateDispatchId(),
            order.orderId,
            currentDateTime(),
            "Dispatched"
        };

        if (!history.addRecord(record)) {
            std::cout << "Could not save dispatch record for order "
                      << order.orderId << ". Check dispatch.txt.\n";
            std::cout << "IMPORTANT: stock was already deducted; restore it "
                         "manually before retrying this order.\n";
            continue;
        }

        for (auto& storedOrder : orders) {
            if (storedOrder.orderId == order.orderId) {
                storedOrder.status = "Dispatched";
                break;
            }
        }

        if (!saveOrders()) {
            std::cout << "Warning: dispatch was recorded, but order status "
                         "could not be saved.\n";
        }

        std::cout << "Dispatched Order: " << order.orderId
                  << " | Priority: " << order.priority
                  << " | Dispatch ID: " << record.dispatchId << '\n';
    }
}

void DispatchManager::viewDispatchStatus() const {
    std::ifstream input(ordersFile);

    if (!input.is_open()) {
        std::cout << "\nOrders file not found.\n";
        return;
    }

    std::cout << "\n---------------- DISPATCH STATUS ----------------\n";
    std::cout << std::left
              << std::setw(14) << "Order ID"
              << std::setw(14) << "Product ID"
              << std::setw(10) << "Quantity"
              << std::setw(10) << "Priority"
              << "Status\n";
    std::cout << "--------------------------------------------------\n";

    std::string line;
    bool found = false;

    while (std::getline(input, line)) {
        if (line.empty()) continue;

        std::stringstream row(line);
        std::string orderId, locationId, productId;
        std::string quantity, priority, status;

        if (!std::getline(row, orderId, '|') ||
            !std::getline(row, locationId, '|') ||
            !std::getline(row, productId, '|') ||
            !std::getline(row, quantity, '|') ||
            !std::getline(row, priority, '|') ||
            !std::getline(row, status)) {
            continue;
        }

        found = true;
        std::cout << std::left
                  << std::setw(14) << orderId
                  << std::setw(14) << productId
                  << std::setw(10) << quantity
                  << std::setw(10) << priority
                  << status << '\n';
    }

    if (!found) {
        std::cout << "No orders found.\n";
    }
}

void DispatchManager::viewDispatchHistory() const {
    history.display();
}

void DispatchManager::runMenu() {
    int choice;

    do {
        std::cout << "\n========== DISPATCH MANAGEMENT ==========\n";
        std::cout << "1. Process Normal FIFO Queue\n";
        std::cout << "2. Process Urgent Priority Queue\n";
        std::cout << "3. View Dispatch Status\n";
        std::cout << "4. View Dispatch History\n";
        std::cout << "0. Back to Main Menu\n";
        std::cout << "Enter choice: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input. Enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                processNormalQueue();
                break;
            case 2:
                processPriorityQueue();
                break;
            case 3:
                viewDispatchStatus();
                break;
            case 4:
                history.load();
                viewDispatchHistory();
                break;
            case 0:
                std::cout << "Returning to main menu...\n";
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);
}
