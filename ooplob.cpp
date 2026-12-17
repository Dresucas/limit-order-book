// The actual code file
#include <cstdint> // gives fixed-width integer types
#include <map>
#include <deque>
#include <string>
#include <algorithm> // for min() function
#include <iostream>  // cout, \n, etc.

using namespace std;

enum class Side
{
    Buy,
    Sell
}; // The enum that tells the type of order.

struct Order
{
    uint64_t orderID;
    int64_t price;
    uint32_t quantity;
    Side side;
}; // The structure of each incoming order.

class OrderBook
{
private:
    map<int64_t, deque<Order>, greater<int64_t>> bids;
    map<int64_t, deque<Order>> sells;
    void match_sell(Order &incoming)
    {
        while (incoming.quantity > 0 && !bids.empty())
        {
            auto best_buy_it = bids.begin();
            if (best_buy_it->first < incoming.price)
            {
                break;
            } // if the best bid is still lower than the minimum ask, won't sell.
            auto &queue = best_buy_it->second;
            while (incoming.quantity > 0 && !queue.empty())
            {
                Order &resting = queue.front();                               // the current resting order is the first Order in the queue
                uint32_t fill_qty = min(incoming.quantity, resting.quantity); // the total trade quantity will be the min of ask and bid
                incoming.quantity -= fill_qty;
                resting.quantity -= fill_qty;
                if (resting.quantity == 0)
                {
                    queue.pop_front();
                } // if the current Order in the queue is completely fulfiled after the transaction, remove it from the queue.
            } // while there is some incoming quantity AND there do exist Buy Orders at the best price.
            if (queue.empty())
            {
                bids.erase(best_buy_it);
            } // if the queue becomes empty (that is, there is no Order at the current best price) remove the first position queue from bids.
        } // while there is some incoming quantity AND there are buyers
    } // to match the SELL ORDER with current available bids
    void match_buy(Order &incoming)
    {
        while (incoming.quantity > 0 && !sells.empty())
        {
            auto best_ask_it = sells.begin();
            if (best_ask_it->first > incoming.price)
            {
                break;
            }

            auto &queue = best_ask_it->second;
            while (incoming.quantity > 0 && !queue.empty())
            {
                Order &resting = queue.front();
                uint32_t fill_qty = min(incoming.quantity, resting.quantity);

                incoming.quantity -= fill_qty;
                resting.quantity -= fill_qty;

                if (resting.quantity == 0)
                {
                    queue.pop_front();
                }
            }
            if (queue.empty())
            {
                sells.erase(best_ask_it);
            }
        }
    } // to match the BUY ORDER with current asks

public:
    OrderBook() = default; // tells the compiler: "Generate the standard default constructor for OrderBook automatically."
    void process_order(Order incoming)
    {
        if (incoming.side == Side::Buy)
        {
            match_buy(incoming); // pass the incoming Order to buy matching function.
            if (incoming.quantity > 0)
            {
                bids[incoming.price].push_back(incoming);
            } // if after matching, some quantity of incoming Order remains unmatched, store it in the bids map.
        }
        else
        {
            match_sell(incoming); // pass the incoming Order to the ask matching function
            if (incoming.quantity > 0)
            {
                sells[incoming.price].push_back(incoming);
            } // if after matching, some quantity of incoming Order remains unmatched, store it in the sells map.
        }
    }
    void print_status(const string &label) const // tells that the values bids and sells are immutable.
    {
        cout << label
             << " -> bids levels: " << bids.size()
             << ", sells levels: " << sells.size()
             << ", top bid qty: " << (bids.empty() ? 0 : bids.begin()->second.front().quantity)
             << '\n';
    }
};

int main()
{
    OrderBook book; // initialize an OrderBook

    Order order1;
    order1.orderID = 1234;
    order1.price = 3225;
    order1.quantity = 3;
    order1.side = Side::Buy;
    book.process_order(order1);
    book.print_status("After order1");
    Order order2;
    order2.orderID = 4321;
    order2.price = 3224;
    order2.quantity = 2;
    order2.side = Side::Sell;
    book.process_order(order2);
    book.print_status("After order2");
}