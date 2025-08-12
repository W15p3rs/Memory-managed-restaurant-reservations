#include <iostream>
#include "Restaurant.hpp"

using namespace std;
int main() {
  // Initialize Restaurant with 2 tables
    Restaurant myRestaurant(2);
  // Create customers and make reservations
  std::shared_ptr<Customer> someCustomer = make_shared<Customer>("Lisa");
  std::shared_ptr<Customer> anotherCustomer = make_shared<Customer>("John");
  std::shared_ptr<Customer> thirdCustomer = make_shared<Customer>("Alice");
  std::shared_ptr<Customer> fourthCustomer = make_shared<Customer>("Bob");
  
  cout << "Reserving table for " << (*someCustomer).getName() << ": " << (myRestaurant.reserveTable(someCustomer) ? "Success" : "Added to waitlist") << endl;

  myRestaurant.releaseTable(1);
  myRestaurant.printWaitlist();

  return 0;
}