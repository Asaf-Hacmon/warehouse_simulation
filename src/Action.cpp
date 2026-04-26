#include "../include/Action.h"
#include "../include/WareHouse.h"
using namespace std;
extern WareHouse* backup;

//BaseAction
BaseAction::BaseAction()
    :errorMsg(""), status(ActionStatus::ERROR){}

ActionStatus BaseAction::getStatus() const {
    return status;
}

void BaseAction::complete() {
    status = ActionStatus::COMPLETED;
}

void BaseAction::error(string errorMsg) {
    status = ActionStatus::ERROR;
    this->errorMsg = std::move(errorMsg);
    cout << "ERROR: " + getErrorMsg() << endl;
}

string BaseAction::getErrorMsg() const {
    return errorMsg;
}

string BaseAction::statusToString(OrderStatus status) const{
    switch(status){
        case OrderStatus::PENDING:
            return "Pending";
        case OrderStatus::COLLECTING:
            return "Collecting";
        case OrderStatus::DELIVERING:
            return "Delivering";
        case OrderStatus::COMPLETED:
            return "Completed";
    }
    return "NO STATUS";
}

//SimulateStep
SimulateStep::SimulateStep(int numOfSteps)
    :BaseAction(), numOfSteps(numOfSteps) {}

void SimulateStep::act(WareHouse &wareHouse) {
    int i = 0;
    int loops = getNumOfSteps();
    while(i < loops){
        wareHouse.makeStep();
        i++;
    }
    complete();

}

std::string SimulateStep::toString() const {
    //return "SimulateStep, number of steps is: " + std::to_string(numOfSteps) + ".";
    return "step " + std::to_string(numOfSteps);
}

SimulateStep *SimulateStep::clone() const {
    return new SimulateStep(*this);
}

int SimulateStep::getNumOfSteps() const{
    return numOfSteps;
}

//AddOrder
AddOrder::AddOrder(int id)
    :customerId(id){}

void AddOrder::act(WareHouse &wareHouse) {
    if(wareHouse.getCustomer(customerId).getId() != -1 && wareHouse.getCustomer(customerId).canMakeOrder()){
        int distance = wareHouse.getCustomer(customerId).getCustomerDistance();
        int orderCounter = wareHouse.getOrderCounter();
        Order* order = new Order(orderCounter, customerId, distance);
        wareHouse.addOrder(order);
        wareHouse.getCustomer(customerId).addOrder(orderCounter);
        complete();

    }
    else error("Cannot place this order.");
}

string AddOrder::toString() const {
    //return "AddOrder, id: " + std::to_string(customerId) + ".";
    return "order " + std::to_string(customerId);
}

AddOrder *AddOrder::clone() const {
    return new AddOrder(*this);
}

int AddOrder::getCustomerId() const{
    return customerId;
}

//omer
AddCustomer::AddCustomer(const string &customerName, const string &customerType, int distance, int maxOrders)
    : customerName(customerName), customerType(stringToType(customerType)), distance(distance), maxOrders(maxOrders) {}

void AddCustomer::act(WareHouse &wareHouse) {
    if (customerType == CustomerType::Civilian){
        CivilianCustomer* customer = new CivilianCustomer(wareHouse.getCustomerCounter(), customerName, distance, maxOrders);
        wareHouse.addCustomer(customer);
    }
    else if(customerType == CustomerType::Soldier){
        SoldierCustomer* customer = new SoldierCustomer(wareHouse.getCustomerCounter(), customerName, distance, maxOrders);
        wareHouse.addCustomer(customer);
    }
    complete();
}

AddCustomer *AddCustomer::clone() const {
    return new AddCustomer(*this);
}

string AddCustomer::typeToString(CustomerType type) const{
    switch(type){
        case(CustomerType::Soldier):
            return "Soldier";
        case(CustomerType::Civilian):
            return "Civilian";    
    }
    return "NO TYPE";
}

CustomerType AddCustomer::stringToType(string type) const {
    
        if(type == "soldier")
            return CustomerType::Soldier;

        else //if ("civilian"):
            return CustomerType::Civilian;    
}

string AddCustomer::toString() const {
    /*return "AddCustomer, customer name: " + customerName + 
    ", customer type: " + typeToString(customerType) + ", distance: " + std::to_string(distance) +
    ", max orders: " + std::to_string(maxOrders) + ".";
    */
   return "customer " + customerName + " " + typeToString(customerType) + " " + std::to_string(distance) + " " + std::to_string(maxOrders);
}

//Status
PrintOrderStatus::PrintOrderStatus(int id)
    : orderId(id) {}

void PrintOrderStatus::act(WareHouse &wareHouse) {
    OrderStatus status = wareHouse.getOrder(orderId).getStatus();
    int customerId = wareHouse.getOrder(orderId).getCustomerId();
    int collectorId = wareHouse.getOrder(orderId).getCollectorId();
    int driverId = wareHouse.getOrder(orderId).getDriverId();
    if(wareHouse.getOrder(orderId).getId() != -1){
        cout << "OrderId: " + std::to_string(orderId) + "." << endl;
        cout << "OrderStatus :" + statusToString(status) + "." << endl;
        cout << "CustomerId: " + std::to_string(customerId) + "." << endl;
        if(collectorId != -1)
            cout << "CollectorId: " + std::to_string(collectorId) + "." << endl;
        else
            cout << "CollectorId: None." << endl;
        if(driverId != -1)
            cout << "DriverId: " + std::to_string(driverId) + "." << endl;
        else
            cout << "DriverId: None." << endl;
        complete();
    }
    else
        error("Order doesnt exist.");
}


PrintOrderStatus *PrintOrderStatus::clone() const {
    return new PrintOrderStatus(*this);
}

string PrintOrderStatus::toString() const {
    //return "PrintOrderStatus, OrderId: " + std::to_string(orderId) + ".";
    return "orderStatus " + std::to_string(orderId);
}


//PrintCustomerStatus
PrintCustomerStatus::PrintCustomerStatus(int customerId)
    :customerId(customerId) {}

void PrintCustomerStatus::act(WareHouse &wareHouse) {
    if(wareHouse.getCustomer(customerId).getId() != -1){
        wareHouse.printOrdersId(customerId);
        complete();
    }
    else
        error("Customer doesn't exist.");
}

PrintCustomerStatus *PrintCustomerStatus::clone() const {
    return new PrintCustomerStatus(*this);
}

string PrintCustomerStatus::toString() const {
    //return "PrintCustomerStatus, CustomerId: " + std::to_string(customerId) + ".";
    return "customerStatus " + std::to_string(customerId);
}

//PrintVolunteerStatus
PrintVolunteerStatus::PrintVolunteerStatus(int id)
    : volunteerId(id) {}

void PrintVolunteerStatus::act(WareHouse &wareHouse) {
    int orderId = wareHouse.getVolunteer(volunteerId).getActiveOrderId();
    if(wareHouse.getVolunteer(volunteerId).getId() != -1){
        cout << "VolunteerId: " + std::to_string(volunteerId) + "." << endl;
        cout << "isBusy: " + boolToString((wareHouse.getVolunteer(volunteerId).isBusy())) + "." << endl;
        if(wareHouse.getVolunteer(volunteerId).isBusy()){
            cout << "orderId: " + std::to_string(orderId) << endl;
            switch(wareHouse.getVolunteer(volunteerId).getType()){
                case volType::COLLECTOR:
                    if(CollectorVolunteer* collector = dynamic_cast<CollectorVolunteer*>(&wareHouse.getVolunteer(volunteerId))){
                        cout << "timeLeft: " + std::to_string(collector->getTimeLeft()) << endl;
                        break;
                    }
                case volType::DRIVER:
                    if(DriverVolunteer* driver = dynamic_cast<DriverVolunteer*>(&wareHouse.getVolunteer(volunteerId))){
                        cout << "distanceLeft: " + std::to_string(driver->getDistanceLeft()) << endl;
                        break;
                    }
            }
        }
            
        else{
            cout << "orderId: None." << endl;
            switch(wareHouse.getVolunteer(volunteerId).getType()){
                case (volType::COLLECTOR):
                    cout << "timeLeft: None." << endl;
                    break;
                case (volType::DRIVER):
                    cout << "distanceLeft: None." << endl;
                    break;
            }
        }
        if(LimitedCollectorVolunteer* limitedCollector = dynamic_cast<LimitedCollectorVolunteer*>(&wareHouse.getVolunteer(volunteerId)))
            cout << "OrdersLeft: " + std::to_string(limitedCollector->getNumOrdersLeft()) + "." << endl;
        else if(LimitedDriverVolunteer* limitedDriver = dynamic_cast<LimitedDriverVolunteer*>(&wareHouse.getVolunteer(volunteerId)))
            cout << "OrdersLeft: " + std::to_string(limitedDriver->getNumOrdersLeft()) + "." << endl;
        else
            cout << "OrdersLeft: No Limit." << endl; 
        
        complete();
    }
    else
        error("Volunteer doesn't exist");

}

PrintVolunteerStatus *PrintVolunteerStatus::clone() const {
    return new PrintVolunteerStatus(*this);
}

string PrintVolunteerStatus::toString() const {
    //return "PrintVolunteerStatus, VolunteerId: " + std::to_string(volunteerId) + ".";
    return "volunteerStatus " + std::to_string(volunteerId);
}

string PrintVolunteerStatus::boolToString(bool TorF) const{
    if(TorF)
        return "true";
    return "false";
}

//PrintActionsLog
PrintActionsLog::PrintActionsLog(){}

void PrintActionsLog::act(WareHouse &wareHouse) {
    wareHouse.actionsLogPrint();
    complete();
}

PrintActionsLog *PrintActionsLog::clone() const {
    return new PrintActionsLog(*this);
}

string PrintActionsLog::toString() const {
    return "log";
}

//Close
Close::Close(){}

void Close::act(WareHouse &wareHouse) {
    //delete backup;
    wareHouse.close();
    complete();
}

Close *Close::clone() const {
    return new Close(*this);
}

string Close::toString() const {
    return "close";
}

//BackupWareHouse
BackupWareHouse::BackupWareHouse(){}

void BackupWareHouse::act(WareHouse &wareHouse) {
     if (backup != nullptr) 
         delete backup;
    backup = new WareHouse(wareHouse);

    complete();
}

BackupWareHouse *BackupWareHouse::clone() const {
    return new BackupWareHouse(*this);
}

string BackupWareHouse::toString() const {
    return "backup";
}

//RestoreWareHouse
RestoreWareHouse::RestoreWareHouse(){}

void RestoreWareHouse::act(WareHouse &wareHouse) {
    if (backup != nullptr) {        
        wareHouse = *backup;
        complete(); 
    } else 
        error("No backup available.");
}

RestoreWareHouse *RestoreWareHouse::clone() const {
    return new RestoreWareHouse(*this);
}

string RestoreWareHouse::toString() const {
    return "restore";
}


