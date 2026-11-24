#pragma once
#include <string>
#include <vector>

using namespace std;

// One product line of a bill, kept in memory for display / printing (not stored in Bill.txt;
// the stored lines live in BillDetail.txt).
struct BillItem {
    string barcode;
    string productAcronym;
    double unitPriceWithoutTax = 0.0;
    double taxPerUnit = 0.0;
    double discountPerUnit = 0.0;
    double quantity = 0.0;

    double getLineSubtotal() const { return unitPriceWithoutTax * quantity; }
    double getLineTax() const { return taxPerUnit * quantity; }
    double getLineDiscount() const { return discountPerUnit * quantity; }
    double getLinePayable() const { return getLineSubtotal() + getLineTax() - getLineDiscount(); }
};

class Bill {
public:
    Bill();
    Bill(
        const string& billId,
        const string& customerName,
        const string& orderId,
        double totalBillWithoutTax,
        double totalTax,
        double totalApplicableDiscount,
        double totalPayableBill,
        double amountReceived,
        double balanceReturned,
        const string& billPaymentStatus,
        double seasonalDiscount,
        double specialDiscount,
        const string& billDate,
        const string& billTime
        );

    const string& getBillId() const;
    const string& getCustomerName() const;
    const string& getOrderId() const;
    double getTotalBillWithoutTax() const;
    double getTotalTax() const;
    double getTotalApplicableDiscount() const;
    double getTotalPayableBill() const;
    double getAmountReceived() const;
    double getBalanceReturned() const;
    const string& getBillPaymentStatus() const;
    double getSeasonalDiscount() const;
    double getSpecialDiscount() const;
    const string& getBillDate() const;
    const string& getBillTime() const;

    void setBillId(const string& value);
    void setCustomerName(const string& value);
    void setOrderId(const string& value);
    void setTotalBillWithoutTax(double value);
    void setTotalTax(double value);
    void setTotalApplicableDiscount(double value);
    void setTotalPayableBill(double value);
    void setAmountReceived(double value);
    void setBalanceReturned(double value);
    void setBillPaymentStatus(const string& value);
    void setSeasonalDiscount(double value);
    void setSpecialDiscount(double value);
    void setBillDate(const string& value);
    void setBillTime(const string& value);

    // Short names used by the UI (same values as the longer getters above)
    double getTotalWithoutTax() const { return totalBillWithoutTax_; }
    double getTotalDiscount() const { return totalApplicableDiscount_; }
    double getTotalPayable() const { return totalPayableBill_; }
    const string& getPaymentStatus() const { return billPaymentStatus_; }

    // Product lines for display / printing. Not part of Bill.txt.
    const vector<BillItem>& getItems() const { return items_; }
    void setItems(const vector<BillItem>& items) { items_ = items; }

    void recalculateAmounts();
    bool hasValidNineDigitBillId() const;
    bool isValid() const;

private:
    string billId_;
    string customerName_;
    string orderId_;
    double totalBillWithoutTax_;
    double totalTax_;
    double totalApplicableDiscount_;
    double totalPayableBill_;
    double amountReceived_;
    double balanceReturned_;
    string billPaymentStatus_;
    double seasonalDiscount_;
    double specialDiscount_;
    string billDate_;
    string billTime_;
    vector<BillItem> items_;
};