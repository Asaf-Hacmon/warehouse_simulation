#pragma once
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <vector>

#include "Order.h"
#include "Customer.h"
#include "Volunteer.h"
#include "Action.h"


enum class ActionStatus;
enum class OrderStatus;
class BaseAction;
class Volunteer;

// Warehouse responsible for Volunteers, Customers Actions, and Orders.


class WareHouse {

    public:
        WareHouse(const string &configFilePath);
        void start();
        void addOrder(Order* order);
        void addAction(BaseAction* action);
        Customer &getCustomer(int customerId) const;
        Volunteer &getVolunteer(int volunteerId) const;
        Order &getOrder(int orderId) const;
        const vector<BaseAction*> &getActions() const;
        void close();
        void open();
        //added rule of 5
        //decleration for parsing function
        void parseAndInsert(const string &configFilePath);
        //decleration fo copy constructor
        WareHouse(const WareHouse& other);
        //decleration for assignment operator
        WareHouse &operator=(const WareHouse& other);
        //decleration for destructor
        ~WareHouse();
        //decleration for move constructor
        WareHouse(WareHouse&& other) noexcept;
        //decleration for move assignment operator
        WareHouse& operator=(WareHouse&& other) noexcept;
        //added
        void makeStep();
        void addCustomer(Customer* order);
        int getOrderCounter() const;
        int getCustomerCounter() const;
        int getVolunteerCounter() const;
        void printOrdersId(int customerId) const;
        string statusToString(OrderStatus status) const;
        string statusToString(ActionStatus status) const;
        void actionsLogPrint() const;
    
    private:
        
        bool isOpen;
        vector<BaseAction*> actionsLog;
        vector<Volunteer*> volunteers;
        vector<Order*> pendingOrders;
        vector<Order*> inProcessOrders;
        vector<Order*> completedOrders;
        vector<Customer*> customers;
        int customerCounter; //For assigning unique customer IDs
        int volunteerCounter; //For assigning unique volunteer IDs
        int orderCounter; //For assigning unique order ID's
        Order *defaultOrderptr;
        SoldierCustomer *defaultCustomerptr;
        DriverVolunteer *defaultVolunteerptr;        
};