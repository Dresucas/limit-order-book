#include <cstdint>
#include <map>
#include <deque>
#include <algorithm>
using namespace std;

enum class Side
{
    Buy,
    Sell
};

struct Order
{
    uint64_t orderID;
    int64_t price;
    uint32_t quantity;
    Side side;
};

// The function for every Buy order
void match_buy(Order &incoming, map<int64_t, deque<Order>> &sells)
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
}

void match_sell(Order &incoming, map<int64_t, deque<Order>, greater<int64_t>> &bids)
{
    while (incoming.quantity > 0 && !bids.empty())
    {
        auto best_bid_it = bids.begin();
        if (best_bid_it->first < incoming.price)
        {
            break;
        }
        auto &queue = best_bid_it->second;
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
            bids.erase(best_bid_it);
        }
    }
}
int main()
{
    map<int64_t, deque<Order>, greater<int64_t>> bids;
    map<int64_t, deque<Order>> sells;
}