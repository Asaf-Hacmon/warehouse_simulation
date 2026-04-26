#include "../include/WareHouse.h"
using namespace std;
extern WareHouse* backup;

//rule of 5
// Copy constructor
WareHouse::WareHouse(const WareHouse& other)
    : isOpen(other.isOpen), actionsLog(), volunteers(), pendingOrders(),
      inProcessOrders(), completedOrders(), customers() , customerCounter(other.customerCounter),
      volunteerCounter(other.volunteerCounter), orderCounter(other.orderCounter),
      defaultOrderptr(other.defaultOrderptr), defaultCustomerptr(other.defaultCustomerptr),
      defaultVolunteerptr(other.defaultVolunteerptr) {

    // Copy actionsLog
    for (BaseAction* action : other.actionsLog) {
        actionsLog.push_back(action->clone());
    }

    // Copy volunteers
    for (Volunteer* volunteer : other.volunteers) {
        volunteers.push_back(volunteer->clone());
    }

    // Copy pendingOrders
    for (Order* order : other.pendingOrders) {
        pendingOrders.push_back(new Order(*order));
    }

    // Copy inProcessOrders
    for (Order* order : other.inProcessOrders) {
        inProcessOrders.push_back(new Order(*order));
    }

    // Copy completedOrders
    for (Order* order : other.completedOrders) {
        completedOrders.push_back(new Order(*order));
    }

    // Copy customers
    for (Customer* customer : other.customers) {
        customers.push_back(customer->clone());
    }
}

// Assignment operator
WareHouse& WareHouse::operator=(const WareHouse& other) {
    if (this != &other) {

        // Copy isOpen
        isOpen = other.isOpen;

        // Clear existing data
        for (auto action : actionsLog)
            delete action;
        actionsLog.clear();
        for (auto volunteer : volunteers)
            delete volunteer;
        volunteers.clear();
        for (auto order : pendingOrders)
            delete order;
        pendingOrders.clear();
        for (auto order : inProcessOrders)
            delete order;
        inProcessOrders.clear();
        for (auto order : completedOrders)
            delete order;
        completedOrders.clear();
        for (auto customer : customers)
            delete customer;
        customers.clear();

        // Copy actions log vector
        for (auto action : other.actionsLog)
            actionsLog.push_back(action->clone());

        // Copy volunteers vector
        for (auto volunteer : other.volunteers)
            volunteers.push_back(volunteer->clone());

        // Copy pending orders vector
        for (auto order : other.pendingOrders)
            pendingOrders.push_back(new Order(*order));

        // Copy in-process orders vector
        for (auto order : other.inProcessOrders)
            inProcessOrders.push_back(new Order(*order));

        // Copy completed orders vector
        for (auto order : other.completedOrders)
            completedOrders.push_back(new Order(*order));

        // Copy customers vector
        for (auto customer : other.customers)
            customers.push_back(customer->clone());

        // Copy counters
        customerCounter = other.customerCounter;
        volunteerCounter = other.volunteerCounter;
        orderCounter = other.orderCounter;

        //copy defaults
        defaultCustomerptr = other.defaultCustomerptr;
        defaultOrderptr = other.defaultOrderptr;
        defaultVolunteerptr = other.defaultVolunteerptr;
    }

    return *this;
}


//destructor:
WareHouse::~WareHouse(){
    // Delete actionsLog from heap
    for (auto action : actionsLog)
        delete action;
    actionsLog.clear();

    // Delete volunteers from heap
    for (auto volunteer : volunteers)
        delete volunteer;
    volunteers.clear();

    // Delete pendingOrders from heap
    for (auto order : pendingOrders)
        delete order;
    pendingOrders.clear();

    // Delete inProcessOrders from heap
    for (auto order : inProcessOrders)
        delete order;
    inProcessOrders.clear();

    // Delete completedOrders from heap
    for (auto order : completedOrders)
        delete order;
    completedOrders.clear();

    // Delete customers from heap
    for (auto customer : customers)
        delete customer;
    customers.clear();

    // delete defaultCustomerptr;
    // delete defaultOrderptr;
    // delete defaultVolunteerptr;
    // defaultCustomerptr = nullptr;
    // defaultOrderptr = nullptr;
    // defaultVolunteerptr = nullptr;
}


//move constructor:
WareHouse::WareHouse(WareHouse&& other) noexcept 
    : isOpen(other.isOpen),
      actionsLog(std::move(other.actionsLog)),
      volunteers(std::move(other.volunteers)),
      pendingOrders(std::move(other.pendingOrders)),
      inProcessOrders(std::move(other.inProcessOrders)),
      completedOrders(std::move(other.completedOrders)),
      customers(std::move(other.customers)),
      customerCounter(other.customerCounter),
      volunteerCounter(other.volunteerCounter),
      orderCounter(other.orderCounter), defaultOrderptr(other.defaultOrderptr),
      defaultCustomerptr(other.defaultCustomerptr), defaultVolunteerptr(other.defaultVolunteerptr) {
    //closing the moved warehouse
    other.isOpen = false;
    // Reset other counters to 0
    other.customerCounter = 0;
    other.volunteerCounter = 0;
    other.orderCounter = 0;
    // Set moved object pointers to null pointer
    other.actionsLog.clear();
    other.volunteers.clear();
    other.pendingOrders.clear();
    other.inProcessOrders.clear();
    other.completedOrders.clear();
    other.customers.clear();
    other.defaultCustomerptr = nullptr;
    other.defaultOrderptr = nullptr;
    other.defaultVolunteerptr = nullptr;
}


//move assignment operator:
WareHouse& WareHouse::operator=(WareHouse&& other) noexcept {
    if (this != &other) {
        // Clear existing data
        for (auto action : actionsLog)
            delete action;
        actionsLog.clear();
        for (auto volunteer : volunteers)
            delete volunteer;
        volunteers.clear();
        for (auto order : pendingOrders)
            delete order;
        pendingOrders.clear();
        for (auto order : inProcessOrders)
            delete order;
        inProcessOrders.clear();
        for (auto order : completedOrders)
            delete order;
        completedOrders.clear();
        for (auto customer : customers)
            delete customer;
        customers.clear();

        // Move data from other
        isOpen = other.isOpen;
        actionsLog = std::move(other.actionsLog);
        volunteers = std::move(other.volunteers);
        pendingOrders = std::move(other.pendingOrders);
        inProcessOrders = std::move(other.inProcessOrders);
        completedOrders = std::move(other.completedOrders);
        customers = std::move(other.customers);
        customerCounter = other.customerCounter;
        volunteerCounter = other.volunteerCounter;
        orderCounter = other.orderCounter;

        // Reset other and delete data from heap
        other.isOpen = false;
        other.customerCounter = 0;
        other.volunteerCounter = 0;
        other.orderCounter = 0;
        other.actionsLog.clear();
        other.volunteers.clear();
        other.pendingOrders.clear();
        other.inProcessOrders.clear();
        other.completedOrders.clear();
        other.customers.clear();
        other.defaultCustomerptr = nullptr;
        other.defaultOrderptr = nullptr;
        other.defaultVolunteerptr = nullptr;
    }
    return *this;
}
//End of rule of 5

//constructor
WareHouse::WareHouse(const string &configFilePath)
    :isOpen(false), actionsLog(), volunteers(), pendingOrders(),
    inProcessOrders(), completedOrders(), customers(),
    customerCounter(0), volunteerCounter(0), orderCounter(0), defaultOrderptr(new Order(-1,-1, 0)),
    defaultCustomerptr(new SoldierCustomer(-1,"DEFAULT CUSTOMER", 0, 0)), defaultVolunteerptr(new DriverVolunteer(-1, "DEFAULT VOLUNTEER", 0, 0)) {
    ifstream configFile(configFilePath);
    string line;
    while (getline(configFile, line)) {
        istringstream iss(line);
        string command;
        iss >> command;

        if (command == "customer") {
            string name, type;
            int distance, maxOrders;
            iss >> name >> type >> distance >> maxOrders;

            if (type == "soldier") {
                customers.push_back(new SoldierCustomer(customerCounter++, name, distance, maxOrders));
            } else if (type == "civilian") {
                customers.push_back(new CivilianCustomer(customerCounter++, name, distance, maxOrders));
            }
        } else if (command == "volunteer") {
            string name, role;
            int coolDown, maxDistance, distancePerStep, maxOrders;

            iss >> name >> role;

            if (role == "collector") {
                iss >> coolDown;
                volunteers.push_back(new CollectorVolunteer(volunteerCounter++, name, coolDown));
            } else if (role == "limited_collector") {
                iss >> coolDown >> maxOrders;
                volunteers.push_back(new LimitedCollectorVolunteer(volunteerCounter++, name, coolDown, maxOrders));
            } else if (role == "driver") {
                iss >> maxDistance >> distancePerStep;
                volunteers.push_back(new DriverVolunteer(volunteerCounter++, name, maxDistance, distancePerStep));
            } else if (role == "limited_driver") {
                iss >> maxDistance >> distancePerStep >> maxOrders;
                volunteers.push_back(new LimitedDriverVolunteer(volunteerCounter++, name, maxDistance, distancePerStep, maxOrders));
            }
        } else if (command == "#") {}     
    }

    configFile.close();
    customerCounter = customers.size();
    volunteerCounter = volunteers.size();
}

void WareHouse::start(){
    open();

    string userInput;

    while (isOpen)
    {
        cout << "Enter an action: " << endl;
        getline(cin, userInput);

        istringstream iss(userInput);
        string actionName;
        iss >> actionName;

        if(actionName == "step"){
            int steps;
            iss >> steps;
            SimulateStep* action = new SimulateStep(steps);
            action->act(*this);
            addAction(action);
        }

        else if(actionName == "order"){
            int id;
            iss >> id;
            AddOrder* action = new AddOrder(id);
            action->act(*this);
            addAction(action);
        }

        else if(actionName == "customer"){
            string customerName, customerType;
            int distance, maxOrders;
            
            iss >> customerName >> customerType >> distance >> maxOrders;
            AddCustomer* action = new AddCustomer(customerName, customerType, distance, maxOrders);
            action->act(*this);
            addAction(action);
        }

        else if(actionName == "orderStatus"){
            int orderId;
            iss >> orderId;

            PrintOrderStatus* action = new PrintOrderStatus(orderId);
            action->act(*this);
            addAction(action);
        }

        else if(actionName == "customerStatus"){
            int customerId;
            iss >> customerId;

            PrintCustomerStatus* action = new PrintCustomerStatus(customerId);
            action->act(*this);
            addAction(action);
        }

        else if(actionName == "volunteerStatus"){
            int volunteerId;
            iss >> volunteerId;

            PrintVolunteerStatus* action = new PrintVolunteerStatus(volunteerId);
            action->act(*this);
            addAction(action);
        }

        else if(actionName == "log"){
            PrintActionsLog* action = new PrintActionsLog();
            action->act(*this);
            addAction(action);
        }

        else if(actionName == "close"){
            Close* action = new Close();
            action->act(*this);
            addAction(action);
        }

        else if(actionName == "backup"){
            BackupWareHouse* action = new BackupWareHouse();
            action->act(*this);
            addAction(action);
        }

        else if(actionName == "restore"){
            RestoreWareHouse* action = new RestoreWareHouse();
            action->act(*this);
            addAction(action);
        }
    }
}

void WareHouse::addOrder(Order* order){
    pendingOrders.push_back(order);
    orderCounter++;
}

void WareHouse::addAction(BaseAction* action){
    actionsLog.push_back(action);
}

Customer &WareHouse::getCustomer(int customerId) const{
    for (const auto &customer : customers) {
        if (customer->getId() == customerId) {
            return *customer;
        }
    }
    return *defaultCustomerptr;
}

Volunteer &WareHouse::getVolunteer(int volunteerId) const{
    for (const auto &volunteer : volunteers) {
        if (volunteer->getId() == volunteerId) {
            return *volunteer;
        }
    }
    return *defaultVolunteerptr;
}

Order &WareHouse::getOrder(int orderId) const{
    for (const auto &order : pendingOrders) {
        if (order->getId() == orderId) {
            return *order;
        }
        
    }
    for (const auto &order : inProcessOrders) {
        if (order->getId() == orderId) {
            return *order;
        }
    }
    for (const auto &order : completedOrders) {
        if (order->getId() == orderId) {
            return *order;
        }
    }
    return *defaultOrderptr;
}

const vector<BaseAction*> &WareHouse::getActions() const{
    return actionsLog;
}

void WareHouse::close(){
    for(auto &order : pendingOrders){
        cout << "OrderID: " + std::to_string(order->getId()) + ", CustomerID: " +
        std::to_string(order->getCustomerId()) + ", OrderStatus: " + statusToString(order->getStatus()) << endl;
        //delete order;
    }
    //pendingOrders.clear();

    for(auto &order : inProcessOrders){
        cout << "OrderID: " + std::to_string(order->getId()) + ", CustomerID: " +
        std::to_string(order->getCustomerId()) + ", OrderStatus: " + statusToString(order->getStatus()) << endl;
        //delete order;
    }
    //inProcessOrders.clear();

    for(auto &order : completedOrders){
        cout << "OrderID: " + std::to_string(order->getId()) + ", CustomerID: " +
        std::to_string(order->getCustomerId()) + ", OrderStatus: " + statusToString(order->getStatus()) << endl;
        //delete order;
    }
    //Delete defaults from heap
    delete defaultCustomerptr;
    delete defaultOrderptr;
    delete defaultVolunteerptr;
    defaultCustomerptr = nullptr;
    defaultOrderptr = nullptr;
    defaultVolunteerptr = nullptr;

    //completedOrders.clear();

    // for(auto &action : actionsLog){
    //     delete action;
    // }
    // actionsLog.clear();

    // for(auto &volunteer : volunteers){
    //     delete volunteer;
    // }
    // volunteers.clear();

    // for(auto &customer : customers){
    //     delete customer;
    // }
    // customers.clear();

    // delete defaultCustomerptr;
    // delete defaultOrderptr;
    // delete defaultVolunteerptr;
    // defaultCustomerptr = nullptr;
    // defaultOrderptr = nullptr;
    // defaultVolunteerptr = nullptr;

    isOpen = false;
}

void WareHouse::open(){
    isOpen = true;
    cout << "WareHouse is open!" << endl;
}

void WareHouse::makeStep(){
    //first step: assigning pending orders to volunteers
    for (auto orderIter = pendingOrders.begin(); orderIter != pendingOrders.end();) {
        Order* order = *orderIter;

        // Check if the order is pending
        if (order->getStatus() == OrderStatus::PENDING) {
            bool collectorFound = false;
            // Iterate through volunteers
            for (auto volunteerIter = volunteers.begin(); volunteerIter != volunteers.end(); ++volunteerIter) {
                Volunteer* volunteer = *volunteerIter;

                // Check if the volunteer is a collector and can take the order
                if (volunteer->getType() == volType::COLLECTOR && volunteer->canTakeOrder(*order)) {
                    order->setCollectorId(volunteer->getId());
                    order->setStatus(OrderStatus::COLLECTING);
                    volunteer->acceptOrder(*order);
                    
                    // Move the order from pending to in-process
                    inProcessOrders.push_back(order);
                    orderIter = pendingOrders.erase(orderIter);
                    // Once an appropriate collector is found, break out of the loop                  
                    collectorFound = true;
                    break;  
                }
            }
            if (!collectorFound) 
                break;       
        } 
        else if (order->getStatus() == OrderStatus::COLLECTING) {
            bool driverFound = false;
            //Iterate through volunteers
            for (auto volunteerIter = volunteers.begin(); volunteerIter != volunteers.end(); ++volunteerIter) {
                Volunteer* volunteer = *volunteerIter;
                // Check if the volunteer is a driver and can take the order
                if (volunteer->getType() == volType::DRIVER && volunteer->canTakeOrder(*order)) {
                    order->setDriverId(volunteer->getId());
                    order->setStatus(OrderStatus::DELIVERING);
                    volunteer->acceptOrder(*order);

                    // Move the order from pending to in-process
                    inProcessOrders.push_back(order);
                    orderIter = pendingOrders.erase(orderIter);                
                    driverFound = true;
                    break;
                }
            }
            if(!driverFound)
                break;
        } 
        else 
            ++orderIter;         
    }           
    
    //second step: performing a step for each volunteer
    for (auto volunteerIter = volunteers.begin(); volunteerIter != volunteers.end(); ++volunteerIter) {
        Volunteer* volunteer = *volunteerIter;

        // Call the step function for each volunteer
        if (volunteer != nullptr){
            volunteer->step();
        }
        else{}
    }    
    //third step: checking if the volunteer finished his job 
    for (auto volunteerIter = volunteers.begin(); volunteerIter != volunteers.end(); ++volunteerIter) {
        Volunteer* volunteer = *volunteerIter;
        // Check if the volunteer is a collector
        if (volunteer->getType() == volType::COLLECTOR && volunteer->isBusy()) {
            int timeLeft = dynamic_cast<CollectorVolunteer*>(volunteer)->getTimeLeft();
            if(timeLeft == 0){
                // Iterate through in-process orders
                for (auto orderIter = inProcessOrders.begin(); orderIter != inProcessOrders.end();) {
                    Order* order = *orderIter;

                    // Check if the order is being collected by this volunteer and if it's finished         
                    if (order->getCollectorId() == volunteer->getId()) {
                        volunteer->setActiveOrderId(NO_ORDER);
                        volunteer->setCompletedOrderId(order->getId()); 
                    
                        // Move the order from in-process to pending                   
                        pendingOrders.push_back(order);
                        orderIter = inProcessOrders.erase(orderIter);
                        break;                   
                    }
                    else
                        ++orderIter;   
                }
            }
        }
        
        // Check if the volunteer is a driver
        else if (volunteer->getType() == volType::DRIVER && volunteer->isBusy()) {
                int distanceLeft = dynamic_cast<DriverVolunteer*>(volunteer)->getDistanceLeft();
                if(distanceLeft == 0){
                    // Iterate through in-process orders
                    for (auto orderIter = inProcessOrders.begin(); orderIter != inProcessOrders.end();) {
                        Order* order = *orderIter;

                        // Check if the order is being delivered by this volunteer and if it's finished
                        int distanceLeft = dynamic_cast<DriverVolunteer*>(volunteer)->getDistanceLeft();
                        if (distanceLeft == 0 && order->getDriverId() == volunteer->getId()) {
                            // Set the order status to complete
                            order->setStatus(OrderStatus::COMPLETED);
                            volunteer->setActiveOrderId(NO_ORDER);
                            volunteer->setCompletedOrderId(order->getId()); 

                            // Move the order from in-process to completed
                            completedOrders.push_back(order);
                            orderIter = inProcessOrders.erase(orderIter);  
                                
                                break;                                  
                        }
                        else
                            ++orderIter; 
                    }
                }
            }
    }
    //fourth step: deleting limited volunteers without orders left
    for (auto volunteerIter = volunteers.begin(); volunteerIter != volunteers.end();) {
        Volunteer* volunteer = *volunteerIter;
        if(!(volunteer->hasOrdersLeft())){
            delete volunteer;
            volunteer = nullptr;  
            volunteerIter = volunteers.erase(volunteerIter);
        } 
        else 
            ++volunteerIter;   
    }
}


void WareHouse::addCustomer(Customer* customer){
        customers.push_back(customer);
        customerCounter++;
}

int WareHouse::getOrderCounter() const{
    return orderCounter;
}

int WareHouse::getCustomerCounter() const{
    return customerCounter;
}

int WareHouse::getVolunteerCounter()const{
    return volunteerCounter;
}

void WareHouse::printOrdersId(int customerId) const{
    const vector<int>& ordersId = getCustomer(customerId).getOrdersId(); 
    if(ordersId.size() > 0){ 
        for (int orderId : ordersId) {
            const Order order = getOrder(orderId); 
            cout << "OrderId: " << order.getId() << endl;
            cout << "OrderStatus: " << statusToString(order.getStatus()) << endl; 
        }
    }
    cout << "numOrdersLeft: " +std::to_string((getCustomer(customerId).getMaxOrders() - ordersId.size())) << endl;
}

string WareHouse::statusToString(OrderStatus status) const{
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

void WareHouse::actionsLogPrint() const{
    for(auto &action : actionsLog){
        cout << action->toString() + " " + statusToString(action->getStatus()) << endl;
    }
}

string WareHouse::statusToString(ActionStatus status) const{
    switch(status){
        case(ActionStatus::ERROR):
            return "ERROR";
        case(ActionStatus::COMPLETED):
            return "COMPLETED";
    }
    return "NO STATUS";
}









