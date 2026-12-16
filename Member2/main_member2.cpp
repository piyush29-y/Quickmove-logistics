#include <iostream>
#include <filesystem>
#include "Goods_Order/goods_receipt.h"
#include "Goods_Order/order.h"
using namespace std;
int main(){
    filesystem::create_directories("Data");
    int choice;
    do{
        cout<<"\n===== QUICKMOVE LOGISTICS - MEMBER 2 =====\n";
        cout<<"1. Goods Receipt\n2. Order Management\n0. Exit\nChoice: ";
        if(!(cin>>choice)){ cout<<"Enter a number.\n"; cin.clear(); cin.ignore(10000,'\n'); continue; }
        switch(choice){
            case 1: goodsReceiptMenu(); break;
            case 2: orderMenu(); break;
            case 0: cout<<"Member 2 module closed.\n"; break;
            default: cout<<"Invalid choice.\n";
        }
    }while(choice!=0);
    return 0;
}
