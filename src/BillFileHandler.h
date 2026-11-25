#pragma once
#include <optional>
#include <string>
#include <vector>
#include "Bill.h"


class BillFileHandler {
public:
    explicit BillFileHandler(std::string billFilePath = "Bill.txt");

    bool saveBill(const Bill& bill) const;
    vector<Bill> loadBills() const;
    optional<Bill> findBillById(const string& billId) const;
    optional<Bill> findBillByOrderId(const string& orderId) const;
    // Removes one bill's row (used to undo a half-finished payment). true if nothing is left to remove.
    bool removeBill(const string& billId) const;
    const string& filePath() const { return billFilePath_; }
    bool validateBillRecord(const Bill& bill) const;
    const std::string& billFilePath() const { return billFilePath_; }

private:
    static std::string encodeToken(const std::string& raw);
    static std::string decodeToken(const std::string& token);

    std::string formatBillLine(const Bill& bill) const;
    bool parseBillLine(const std::string& rawLine, Bill& out) const;
    bool writeLinesAtomic(const std::string& targetPath, const std::vector<std::string>& lines) const;

    std::string billFilePath_;
};