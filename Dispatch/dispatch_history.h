#ifndef DISPATCH_HISTORY_H
#define DISPATCH_HISTORY_H

#include <string>
#include <vector>

struct DispatchRecord {
    std::string dispatchId;
    std::string orderId;
    std::string dispatchDate;
    std::string status;
};

class DispatchHistory {
private:
    std::string fileName;
    std::vector<DispatchRecord> records;

public:
    explicit DispatchHistory(const std::string& file = "Data/dispatch.txt");

    void load();
    bool addRecord(const DispatchRecord& record);
    void display() const;
    const std::vector<DispatchRecord>& getRecords() const;
};

#endif
