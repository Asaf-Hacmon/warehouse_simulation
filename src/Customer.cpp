#include "../include/Customer.h"

//Customer
Customer::Customer(int id, const string &name, int locationDistance, int maxOrders)
    :id(id), name(name), locationDistance(locationDistance), maxOrders(maxOrders), ordersId() {}

const string &Customer::getName() const{
    return name;
}

int Customer::getId() const{
    return id;
}

int Customer::getCustomerDistance() const{
    return locationDistance;
}

int Customer::getMaxOrders() const{
    return maxOrders;
}

int Customer::getNumOrders() const{
    return ordersId.size();
}

bool Customer::canMakeOrder() const{
    return getNumOrders() < maxOrders;
}

const vector<int> &Customer::getOrdersId() const{
    return ordersId;
}

int Customer::addOrder(int orderId){
    if(canMakeOrder()){
        ordersId.push_back(orderId);
        return orderId;
    }
    else{
        return -1;
    }
}

int Customer::getLocationDistance() const{
    return locationDistance;
}

//SoldierCustomer
SoldierCustomer::SoldierCustomer(int id, const string &name, int locationDistance, int maxOrders)
    :Customer(id,name,locationDistance,maxOrders){}

SoldierCustomer *SoldierCustomer::clone() const{
    return new SoldierCustomer(*this);
}

string SoldierCustomer::toString() const{
    return "Soldier Customer, id: " + std::to_string(getId()) + ", name: " + getName() + ", locationDistance: "
    + std::to_string(getLocationDistance()) + ", maxOrders: " + std::to_string(getMaxOrders())
    + ", number of orders made: " + std::to_string(getNumOrders()) + ".";
}

//CivilianCustomer
CivilianCustomer::CivilianCustomer(int id, const string &name, int locationDistance, int maxOrders)
    :Customer(id,name,locationDistance,maxOrders){}

CivilianCustomer *CivilianCustomer::clone() const{
    return new CivilianCustomer(*this);
}

string CivilianCustomer::toString() const{
    return "Civilian Customer, id: " + std::to_string(getId()) + ", name: " + getName() + ", locationDistance: "
    + std::to_string(getLocationDistance()) + ", maxOrders: " + std::to_string(getMaxOrders())
    + ", number of orders made: " + std::to_string(getNumOrders()) + ".";
}

