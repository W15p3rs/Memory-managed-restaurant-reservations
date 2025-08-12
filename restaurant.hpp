#ifndef RESTAURANT_H
#define RESTAURANT_H

#include <vector>
#include <memory>
#include "Table.hpp"
#include "Customer.hpp"


class Restaurant {
private:
    std::vector <std::unique_ptr<Table>> Tables;
    std::vector <std::shared_ptr<Customer>> activeCustomers;
    std::vector <std::weak_ptr<Customer>> waitlist;

    void notifyWaitlist();


public:

    Restaurant(int TableCount) {
        initialTableCount(TableCount);
    }

    int initialTableCount(int TableCount);

    bool reserveTable(std::shared_ptr<Customer>& customer);

    void releaseTable(int TableNumber);

    void printWaitlist();

    

};

#endif
