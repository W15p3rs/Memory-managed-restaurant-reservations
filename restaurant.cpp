#include "Restaurant.hpp"
#include "Customer.hpp"
#include "removeElement.hpp"

#include <iostream>

using namespace std;


int Restaurant::initialTableCount(int TableCount){
    for(int i = 1; i<= TableCount; i++){
        Tables.push_back(std::make_unique<Table>(i));
    }
    return 0;
}

bool Restaurant::reserveTable(std::shared_ptr<Customer>& customer){

    for(std::unique_ptr<Table>& tablePtr : Tables){
        Table& table = *tablePtr;

        if(table.getIsAvailable()){
            table.reserve();
            return true;
        }
    }

    waitlist.push_back(customer);
    return false;
}

void Restaurant::releaseTable(int TableNumber){
    
    for(std::unique_ptr<Table>& table : Tables){
        if((*table).getNumber() && (*table).getIsAvailable()){
            (*table).release();
            Restaurant::notifyWaitlist();
        };
    }
}

void Restaurant::printWaitlist(){
    cout << "The following people are waiting for a table: " << endl;
    for (const std::weak_ptr<Customer>& bider : waitlist) {
        if (auto customerPtr = bider.lock()) {
            cout << customerPtr->getName() << endl;
        } else {
            cout << "[Customer no longer available]" << endl;
        }
    }
}


//update waitlist
void Restaurant::notifyWaitlist(){
    if(waitlist.empty()){
        return;
    }
    else{
        std::shared_ptr<Customer> customer;
        customer = waitlist.front().lock();
        if(customer){
            reserveTable(customer);
            removeElement(waitlist, customer);
        }
        else{
            cout << "The customer is no longer available." << endl;
            removeElement(waitlist, customer);
        }
    }
}