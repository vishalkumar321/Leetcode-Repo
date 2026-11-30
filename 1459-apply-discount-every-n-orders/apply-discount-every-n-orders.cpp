class Cashier {
private:
    unordered_map<int, int> price;
    int n;
    int discount;
    int customerCount;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        customerCount = 0;

        for (int i = 0; i < products.size(); i++) {
            price[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        customerCount++;

        double totalBill = 0;

        for (int i = 0; i < product.size(); i++) {
            int productId = product[i];
            int quantity = amount[i];

            int productPrice = price[productId];

            totalBill += productPrice * quantity;
        }

        if (customerCount % n == 0) {
            double discountAmount = totalBill * discount / 100.0;
            totalBill = totalBill - discountAmount;
        }

        return totalBill;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */