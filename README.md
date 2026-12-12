# Limit Order Book

---

An order book is a store of buy and sell orders for a specific entity usually organised by time-price priority.
![alt text](./images/image.png)

### Market and Limit orders:

market order is to be executed immediately while limit order stays in the book in price time priority

## Levels of Order Book

### Level 1: BBO

1. Best Bid Offer - highest someone wants to buy the entity for.
2. Best Ask Offer - least someone wants to sell the entity for.

### Level 2: MBP (market by price)

This level includes more holistic view of the market. Like number of buyers/sellers per price, along with demanded quantities.

### Level 3: MBO (market by order)

L3 shows each individual order in that row and the exact order/queue position each one has

---

## Making the LOB (Only Limit Orders)

### Step1: Defining exact order and message model.

\***\*new order\*\***: comes with OrderID[unsigned integer64], side, integer price, quantity and order behaviour(market/limit) <br> \***\*Cancel Order\*\***: References an existing order ID to remove whatever quantity is still resting on the book.<br>

### Step2: Storing the Limit Orders

We store the limit orders in a 2 layer data structure.

1. Layer 1 (Price levels): Two std::maps—one for bids (descending price, so highest price is first) and one for asks (ascending price, so lowest price is first).

2. Layer 2 (Time / FIFO queue at each price): Each entry in the bids map holds a FIFO queue of buy orders at that price in arrival order, and each entry in the asks map holds a FIFO queue of sell orders at that price in arrival order. (Both sides use FIFO arrival order—new arrivals go to the back, and matching pulls from the front.)
