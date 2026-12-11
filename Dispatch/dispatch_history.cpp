#include "dispatch_history.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

DispatchHistory::DispatchHistory(const std::string& file)
    : fileName(file) {
    load();
}

void DispatchHistory::load() {
    records.clear();

    std::ifstream input(fileName);
    if (!input.is_open()) {
        return; // A missing history file is valid on the first run.
    }

    std::string line;
    while (std::getline(input, line)) {
        if (line.empty()) continue;

        std::stringstream row(line);
        DispatchRecord record;

        if (std::getline(row, record.dispatchId, '|') &&
            std::getline(row, record.orderId, '|') &&
            std::getline(row, record.dispatchDate, '|') &&
            std::getline(row, record.status)) {
            records.push_back(record);
        }
    }
}

bool DispatchHistory::addRecord(const DispatchRecord& record) {
    for (const auto& oldRecord : records) {
        if (oldRecord.dispatchId == record.dispatchId ||
            oldRecord.orderId == record.orderId) {
            return false;
        }
    }

    std::ofstream output(fileName, std::ios::app);
    if (!output.is_open()) {
        std::cerr << "Error: Could not open " << fileName << " for writing.\n";
        return false;
    }

    output << record.dispatchId << '|'
           << record.orderId << '|'
           << record.dispatchDate << '|'
           << record.status << '\n';

    if (!output.good()) {
        std::cerr << "Error: Failed while saving dispatch history.\n";
        return false;
    }

    records.push_back(record);
    return true;
}

void DispatchHistory::display() const {
    if (records.empty()) {
        std::cout << "\nNo dispatch history found.\n";
        return;
    }

    std::cout << "\n---------------- DISPATCH HISTORY ----------------\n";
    std::cout << std::left
              << std::setw(14) << "Dispatch ID"
              << std::setw(14) << "Order ID"
              << std::setw(24) << "Dispatch Date"
              << "Status\n";
    std::cout << "--------------------------------------------------\n";

    for (const auto& record : records) {
        std::cout << std::left
                  << std::setw(14) << record.dispatchId
                  << std::setw(14) << record.orderId
                  << std::setw(24) << record.dispatchDate
                  << record.status << '\n';
    }
}

const std::vector<DispatchRecord>& DispatchHistory::getRecords() const {
    return records;
}
