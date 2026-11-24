#pragma once
#include <string>

using namespace std;

// One product line of a bill (one row of BillDetail.txt).
// Prices are per unit WITHOUT tax; the discount is the total discount given on this line.
class BillDetail {
public:
    BillDetail();
    BillDetail(
        const string& billId,
        const string& productAcronym,
        double productUnitPriceWithoutTax,
        double productQuantity,
        double discountOnBoughtProduct
    );

    const string& getBillId() const;
    const string& getProductAcronym() const;
    double getProductUnitPriceWithoutTax() const;
    double getProductQuantity() const;
    double getDiscountOnBoughtProduct() const;

    void setBillId(const string& value);
    void setProductAcronym(const string& value);
    void setProductUnitPriceWithoutTax(double value);
    void setProductQuantity(double value);
    void setDiscountOnBoughtProduct(double value);

    // unit price * quantity (before tax and discount)
    double getLineSubtotal() const;
    bool hasValidNineDigitBillId() const;
    bool isValid() const;

private:
    string billId_;
    string productAcronym_;
    double productUnitPriceWithoutTax_;
    double productQuantity_;
    double discountOnBoughtProduct_;
};
