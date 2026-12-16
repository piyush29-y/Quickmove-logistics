#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include "order.h"
#include "../common.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <limits>
#include <cstdio>
using namespace std;

static const string PRODUCT_FILE="Data/products.txt";
static const string STOCK_FILE="Data/stock.txt";
static const string ORDER_FILE="Data/orders.txt";

static void clearInputOrder(){ cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); }
static bool productExistsOrder(const string& id){
    ifstream f(PRODUCT_FILE); string line;
    while(getline(f,line)){ stringstream ss(line); string saved; getline(ss,saved,'|'); if(saved==id) return true; }
    return false;
}
static int physicalStock(const string& id){
    ifstream f(STOCK_FILE); string line; int total=0;
    while(getline(f,line)){
        stringstream ss(line); string pid,bin,qty;
        if(getline(ss,pid,'|')&&getline(ss,bin,'|')&&getline(ss,qty) && pid==id){
            try{ int n=stoi(qty); if(n>0) total+=n; }catch(...){}
        }
    }
    return total;
}
static vector<Order> loadOrders(){
    vector<Order> rows; ifstream f(ORDER_FILE); string line;
    while(getline(f,line)){
        stringstream ss(line); Order o{}; string qty,priority;
        if(getline(ss,o.orderID,'|')&&getline(ss,o.customerID,'|')&&getline(ss,o.productID,'|')&&
           getline(ss,qty,'|')&&getline(ss,priority,'|')&&getline(ss,o.status)){
            try{ o.quantity=stoi(qty); o.priority=stoi(priority); rows.push_back(o); }catch(...){}
        }
    }
    return rows;
}
static bool saveOrders(const vector<Order>& rows){
    const string temp = ORDER_FILE + ".tmp";
    ofstream f(temp);

    if(!f){
        cout << "Cannot write temporary orders file.\n";
        return false;
    }

    for(const Order& o : rows){
        f << o.orderID << "|"
          << o.customerID << "|"
          << o.productID << "|"
          << o.quantity << "|"
          << o.priority << "|"
          << o.status << "\n";
    }

    f.close();

    if(!f){
        cout << "Error writing temporary orders file.\n";
        return false;
    }

    if(!MoveFileExA(
        temp.c_str(),
        ORDER_FILE.c_str(),
        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH
    )){
        cout << "Could not safely replace orders file.\n";
        cout << "Windows error code: " << GetLastError() << "\n";
        return false;
    }

    return true;
}
static int reservedStock(const vector<Order>& rows,const string& productID){
    int total=0; for(const Order& o:rows) if(o.productID==productID && o.status=="Confirmed") total+=o.quantity;
    return total;
}
static bool idExists(const vector<Order>& rows,const string& id){
    for(const Order& o:rows) {
        if(o.orderID==id) return true;
    }
    return false;
}
void createOrder(){
    vector<Order> rows=loadOrders(); Order o{};
    cout<<"\n--- Create Order ---\nOrder ID: "; cin>>o.orderID;
    if(o.orderID.empty()||idExists(rows,o.orderID)){ cout<<"Invalid or duplicate Order ID.\n"; return; }
    cout<<"Customer ID: "; cin>>o.customerID;
    cout<<"Product ID: "; cin>>o.productID;
    if(!productExistsOrder(o.productID)){ cout<<"Product not found in catalogue.\n"; return; }
    cout<<"Quantity: ";
    if(!(cin>>o.quantity)||o.quantity<=0){ cout<<"Quantity must be positive.\n"; clearInputOrder(); return; }
    cout<<"Priority (1=Urgent, 2=Normal): ";
    if(!(cin>>o.priority)||(o.priority!=1&&o.priority!=2)){ cout<<"Priority must be 1 or 2.\n"; clearInputOrder(); return; }

    int physical=physicalStock(o.productID);
    int reserved=reservedStock(rows,o.productID);
    int available=physical-reserved;
    cout<<"Physical stock: "<<physical<<" | Reserved: "<<reserved<<" | Available: "<<available<<"\n";
    if(o.quantity>available){ cout<<"Insufficient stock. Order rejected and not saved.\n"; return; }

    o.status="Confirmed"; rows.push_back(o);
    if(!saveOrders(rows)) return;
    cout<<"Order confirmed and saved. Stock is reserved logically, not deducted yet.\n";
    cout<<"Member 3 must deduct physical stock once during dispatch and change status to Dispatched.\n";
}
void viewOrders(){
    vector<Order> rows=loadOrders(); cout<<"\n--- All Orders ---\n";
    if(rows.empty()){ cout<<"No orders found.\n"; return; }
    cout<<"Order ID | Customer | Product | Qty | Priority | Status\n";
    for(const Order& o:rows) cout<<o.orderID<<" | "<<o.customerID<<" | "<<o.productID<<" | "<<o.quantity<<" | "<<(o.priority==1?"Urgent":"Normal")<<" | "<<o.status<<"\n";
}
void cancelOrder(){
    vector<Order> rows=loadOrders(); string id; cout<<"Order ID to cancel: "; cin>>id;
    for(Order& o:rows) if(o.orderID==id){
        if(o.status=="Dispatched"){ cout<<"Dispatched order cannot be cancelled.\n"; return; }
        if(o.status=="Cancelled"){ cout<<"Order is already cancelled.\n"; return; }
        if(o.status!="Confirmed"){ cout<<"Order is not eligible for cancellation.\n"; return; }
        o.status="Cancelled";
        if(saveOrders(rows)) cout<<"Order cancelled. Its reserved quantity is available again.\n";
        return;
    }
    cout<<"Order ID not found.\n";
}
void orderMenu(){
    int ch;
    do{
        cout<<"\n=== ORDER MANAGEMENT ===\n1. Create Order\n2. View Orders\n3. Cancel Order\n0. Back\nChoice: ";
        if(!(cin>>ch)){ cout<<"Enter a number.\n"; clearInputOrder(); ch=-1; continue; }
        switch(ch){ case 1:createOrder();break; case 2:viewOrders();break; case 3:cancelOrder();break; case 0:break; default:cout<<"Invalid choice.\n"; }
    }while(ch!=0);
}
