#pragma once
#include <string>
#include <vector>
#include "BillDetail.h"

using namespace std;

// Reads and writes BillDetail.txt - one row per product on a bill:
//   BillId#ProductAcronym#UnitPriceWithoutTax#Quantity#DiscountOnProduct
class BillDetailFileHandler {
public:
    explicit BillDetailFileHandler(string billDetailFilePath = "BillDetail.txt");

    // Saves all lines of ONE bill (every detail must carry the same, valid Bill ID).
    // Any lines already stored for that bill are replaced, other bills are untouched.
    bool saveBillDetails(const vector<BillDetail>& details) const;
    vector<BillDetail> loadBillDetails() const;
    vector<BillDetail> findBillDetailsById(const string& billId) const;
    // Replaces the stored lines of 'billId' with 'details' (used after a paid order is edited).
    // An empty 'details' removes the bill's lines.
    bool updateBillDetails(const string& billId, const vector<BillDetail>& details) const;
    bool removeBillDetails(const string& billId) const;
    bool validateBillDetail(const BillDetail& detail) const;

    const string& filePath() const { return billDetailFilePath_; }

private:
    string formatLine(const BillDetail& detail) const;
    bool parseLine(const string& rawLine, BillDetail& out) const;
    bool replaceBill(const string& billId, const vector<BillDetail>& details) const;

    string billDetailFilePath_;
};
