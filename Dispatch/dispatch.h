#ifndef DISPATCH_H
#define DISPATCH_H

#include "dispatch_history.h"

#include <string>
#include <vector>

// This module reads the shared Orders file.
// Expected orders.txt format:
// orderID|locationID|productID|quantity|priority|status
//
// Priority rule:
// 0 = normal order (FIFO queue)
// 1 = highest urgent priority; 2, 3, ... = lower urgent priority.
// Equal urgent priorities are processed FIFO.

struct DispatchOrder {
    std::string orderId;
    std::string locationId;
    std::string productId;
    int quantity = 0;
    int priority = 0;
    std::string status;
    unsigned long long arrivalSequence = 0;
};

class DispatchManager {
private:
    std::string ordersFile;
    std::string stockFile;
    std::string dispatchFile;

    std::vector<DispatchOrder> orders;
    DispatchHistory history;
    unsigned long long nextSequence;

    void loadOrders();
    bool saveOrders() const;
    bool deductStock(const std::string& productId, int quantity);
    bool alreadyDispatched(const std::string& orderId) const;
    std::string generateDispatchId() const;
    std::string currentDateTime() const;
    void rebuildQueues();

public:
    DispatchManager(
        const std::string& ordersPath = "Data/orders.txt",
        const std::string& stockPath = "Data/stock.txt",
        const std::string& dispatchPath = "Data/dispatch.txt"
    );

    void load();
    void processNormalQueue();
    void processPriorityQueue();
    void viewDispatchStatus() const;
    void viewDispatchHistory() const;
    void runMenu();
};

#endif
