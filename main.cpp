#include <iostream>
#include <string>
#include <queue>
#include <vector>
#include <unordered_set>

using namespace std;

enum Side {
    BUY,
    SELL,
};

struct Order{
    int id;
    Side order_type;
    int quantity;
    int timestamp;
    int price;
};

struct bidComparison {
    bool operator()(Order order_1, Order order_2) {
        return order_1.price < order_2.price;
    }
};
struct askComparison {
    bool operator()(Order order_1, Order order_2) {
        return order_1.price > order_2.price;
    }
};
class OrderBook {
    public:
    priority_queue<Order, vector<Order>,bidComparison> bids;
    priority_queue<Order, vector<Order>, askComparison> asks;
    string name;
    int nextID;
    unordered_set<int> cancelledOrders;

    OrderBook(string x){
        name = x;
        nextID = 0;
    }

    void add_order(int quantity, int price, Side type) {
        Order order;
        order.price = price ;
        order.quantity = quantity;
        nextID +=1 ;
        order.id = nextID;
        if (type == BUY) {
            while (true) {
                if (asks.empty()) {
                    break;
                }
                Order top = asks.top() ;
                if (cancelledOrders.count(top.id)){
                    asks.pop();
                    continue;
                }
                if (top.price <= order.price and order.quantity != 0) {
                    asks.pop();
                    if (top.quantity < order.quantity){
                        order.quantity -= top.quantity;
                        top.quantity = 0;
                    } else if (top.quantity == order.quantity) {
                        top.quantity -= order.quantity;
                        break;
                    } else {
                        top.quantity -= order.quantity;
                        asks.push(top);
                    }
                } else {
                    break;
                }
            }
            if (order.quantity > 0) {
                bids.push(order);
            }
        } else if (type == SELL) {
            while (true) {
                if (bids.empty()) {
                break; 
                }
                Order top = bids.top();
                if (cancelledOrders.count(top.id)) {
                    asks.pop();
                    continue;
                }
                if (top.price >= order.price and order.quantity != 0) {
                    bids.pop();
                    if (top.quantity == order.quantity) {
                        order.quantity -= top.quantity;
                        break;
                    } else if (top.quantity > order.quantity) {
                        top.quantity -= order.quantity;
                        bids.push(top);
                    } else if (order.quantity > top.quantity){
                        order.quantity -= top.quantity;
                        top.quantity = 0;
                    }
                } else {
                    break;
                }
            }
            if (order.quantity > 0) {
                asks.push(order);
            }
        }
    }

    void printOrder(){
        priority_queue<Order, vector<Order>, bidComparison> temp = bids;
        cout << "    All Current Bids   " << endl ;
        cout << "--------------------------" << endl ;
        while (!(temp.empty())) {
            Order curr = temp.top();
            cout << "ID "<< curr.id << ". Price: "<< curr.price << ". Quantity: " << curr.quantity << ". Timestamp: "<< curr.timestamp << endl;
            temp.pop();
        }
        priority_queue<Order, vector<Order>, askComparison> temp2 = asks;
        cout << "    All Current Asks   " << endl ;
        cout << "--------------------------" << endl ;
        while (!(temp2.empty())) {
            Order curr = temp2.top();
            cout << "ID "<< curr.id << ". Price: "<< curr.price << ". Quantity: " << curr.quantity << ". Timestamp: "<< curr.timestamp << endl;
            temp2.pop();
        }
    }

    void cancelOrder(int ID){
        cancelledOrders.insert(ID);
    }
};


int main() {
    OrderBook testBook("BTC-USD");

    cout << "--- Initializing Order Book Test ---" << endl;

    cout << "\n[Step 1] Adding initial resting orders..." << endl;
    testBook.add_order(10, 100, BUY); 
    testBook.add_order(5, 95, BUY);   
    testBook.add_order(10, 110, SELL);
    testBook.add_order(8, 115, SELL); 

    // 2. Exact match scenario
    cout << "\n[Step 2] Executing exact match (Sell 10 @ $100 -> matches ID 1)..." << endl;
    testBook.add_order(10, 100, SELL);

    // 3. Partial fill scenario (Order leaves a remainder on the book)
    cout << "\n[Step 3] Executing partial fill (Buy 15 @ $110 -> matches ID 3, leaves 5 resting)..." << endl;
    testBook.add_order(15, 110, BUY); 

    // 4. Order book look right now
    cout << "\n--- Current State After Initial Matches ---" << endl;
    testBook.printOrder();

    // 5. Sweeping multiple levels
    cout << "\n[Step 4] Adding more sell depth..." << endl;
    testBook.add_order(3, 105, SELL);  // Sell 3 @ $105
    testBook.add_order(5, 108, SELL);  // Sell 5 @ $108
    
    cout << "\n[Step 5] Sweeping multiple levels (Large Buy 20 @ $115 -> should eat remainder of ID 6, ID 7, ID 8, and part of ID 4)..." << endl;
    testBook.add_order(20, 115, BUY);  // 9

    // 6. Adding a few more mixed orders to wrap up
    cout << "\n[Step 6] Adding final mixed orders..." << endl;
    testBook.add_order(12, 98, BUY);   //Resting Buy
    testBook.add_order(2, 90, SELL);   // Market-market cross (eats into ID 2)
    testBook.add_order(15, 120, SELL); // Resting Sell

    // Final State
    cout << "\n--- Final Order Book State ---" << endl;
    testBook.printOrder();

    return 0;
}