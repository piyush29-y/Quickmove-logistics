QUICKMOVE LOGISTICS - MEMBER 2 MODULE

Compile from the QuickMove_Member2 folder:
g++ -std=c++17 main_member2.cpp Goods_Order/goods_receipt.cpp Goods_Order/order.cpp -o Member2_Test.exe

Run in PowerShell:
.\Member2_Test.exe

Keep the terminal's current directory at this project root because data paths are Data/... .

File formats:
products.txt: productID|productName|reorderLevel
stock.txt: productID|binID|quantity
receipts.txt: receiptID|productID|quantityReceived|binID
orders.txt: orderID|customerID|productID|quantity|priority|status

Priority convention in this starter code: 1=Urgent, 2=Normal. Confirm with the team.

Stock policy:
- Goods receipt increases stock.
- Confirmed orders reserve available stock logically.
- Order creation does not physically deduct stock.
- Member 3 must deduct stock once during dispatch and change status to Dispatched.
- Cancelling a confirmed order releases its logical reservation.

This is a standalone Member 2 test harness. For the final application, merge
the agreed common.h and let the team's main.cpp call goodsReceiptMenu()
and orderMenu(), or the individual functions, as agreed by the team.


SAMPLE DATA INCLUDED FOR DEMONSTRATION
- Products: P101, P102 and P103.
- Stock: P101=120 in BIN-A1; P102=60 in BIN-A2; P103=30 in BIN-B1.
- Receipt history: R1001 and R1002. The stock totals above already include these receipts.
- Orders: O1001 (Normal, 15 units of P101) and O1002 (Urgent, 5 units of P102).
- The sample orders are Confirmed and therefore reserved logically; available stock is reduced by these amounts when creating further orders.

INTEGRATION NOTE
- This module currently uses priority 1=Urgent and 2=Normal. Confirm the exact numeric convention with Member 3 before integration.
- Member 3 should deduct physical stock once at dispatch and update the order status to Dispatched. Do not deduct stock at order creation.
