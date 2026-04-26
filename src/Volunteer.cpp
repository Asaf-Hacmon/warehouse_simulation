#include "../include/Volunteer.h"

//Volunteer
Volunteer::Volunteer(int id, const string &name)
    :completedOrderId(NO_ORDER), activeOrderId(NO_ORDER), id(id), name(name){}

int Volunteer::getId() const{
    return id;
}

const string &Volunteer::getName() const{
    return name;
}

int Volunteer::getActiveOrderId() const{
    return activeOrderId;
}

int Volunteer::getCompletedOrderId() const{
    return completedOrderId;
}

bool Volunteer::isBusy() const{
    return activeOrderId != NO_ORDER;
}

void Volunteer::setActiveOrderId(int id) {
    activeOrderId = id;
}

void Volunteer::setCompletedOrderId(int id) {
    completedOrderId = id;
}

//Collector Volunteer
CollectorVolunteer::CollectorVolunteer(int id, const string &name, int coolDown)
    :Volunteer(id, name), coolDown(coolDown), timeLeft(0), type(volType::COLLECTOR){}

CollectorVolunteer *CollectorVolunteer::clone()const{
    return new CollectorVolunteer(*this);
}

void CollectorVolunteer::step() {
    if(isBusy())
        decreaseCoolDown();
}

int CollectorVolunteer::getCoolDown() const{
    return coolDown;
}

int CollectorVolunteer::getTimeLeft() const{
    return timeLeft;
}

bool CollectorVolunteer::decreaseCoolDown(){
    if (timeLeft > 0) {
        timeLeft--;
        return timeLeft == 0;
    }
    return true;
}

bool CollectorVolunteer::hasOrdersLeft() const {
    return true;
}

bool CollectorVolunteer::canTakeOrder(const Order &order) const {
    return !isBusy() && order.getStatus() == OrderStatus::PENDING;
}

void CollectorVolunteer::acceptOrder(const Order &order) {
    //if(canTakeOrder(order)){
        activeOrderId = order.getId();
        timeLeft = coolDown;
    //}
}

string CollectorVolunteer::toString() const {
    return "completedOrderId: " + std::to_string(completedOrderId)
    + ", activeOrderId: " + std::to_string(activeOrderId) 
    + ", id: " + std::to_string(getId()) + ", name: " + getName()
    + ", coolDown: " + std::to_string(coolDown) + ", timeLeft: " + std::to_string(timeLeft) + ".";
}

volType CollectorVolunteer::getType() const{
    return type;
}

//LimitedCollector Volunteer
LimitedCollectorVolunteer::LimitedCollectorVolunteer(int id, const string &name, int coolDown ,int maxOrders)
    :CollectorVolunteer(id, name, coolDown), maxOrders(maxOrders), ordersLeft(maxOrders), type(volType::COLLECTOR){}

LimitedCollectorVolunteer *LimitedCollectorVolunteer::clone() const {
    return new LimitedCollectorVolunteer(*this);
}

bool LimitedCollectorVolunteer::hasOrdersLeft() const {
    return ordersLeft > 0;
}

bool LimitedCollectorVolunteer::canTakeOrder(const Order &order) const {
    return hasOrdersLeft() && !isBusy() && order.getStatus() == OrderStatus::PENDING;
}

void LimitedCollectorVolunteer::acceptOrder(const Order &order) {
    //if(canTakeOrder(order)){
        CollectorVolunteer::acceptOrder(order);
        ordersLeft--;
    //}
}

int LimitedCollectorVolunteer::getMaxOrders() const{
    return maxOrders;
}

int LimitedCollectorVolunteer::getNumOrdersLeft() const{
    return ordersLeft;
}

string LimitedCollectorVolunteer::toString() const {
    return "Limited collector: " + CollectorVolunteer::toString() + ", maxOrders: " + std::to_string(maxOrders)
    + ", ordersLeft: " + std::to_string(ordersLeft) + ".";
}

volType LimitedCollectorVolunteer::getType() const{
    return type;
}

//DriverVolunteer
DriverVolunteer::DriverVolunteer(int id, const string &name, int maxDistance, int distancePerStep)
    :Volunteer(id, name), maxDistance(maxDistance), distancePerStep(distancePerStep), distanceLeft(0), type(volType::DRIVER){
}

DriverVolunteer *DriverVolunteer::clone() const{
    return new DriverVolunteer(*this);
}

int DriverVolunteer::getDistanceLeft() const{
    return distanceLeft;
}

int DriverVolunteer::getMaxDistance() const{
    return maxDistance;
}

int DriverVolunteer::getDistancePerStep() const{
    return distancePerStep;
}

bool DriverVolunteer::decreaseDistanceLeft(){
    if (distanceLeft > 0) 
        distanceLeft -= distancePerStep;
    if (distanceLeft < 0){
        distanceLeft = 0;
        return distanceLeft == 0;
    }
    return true;
}

bool DriverVolunteer::hasOrdersLeft() const {
    return true;
}

bool DriverVolunteer::canTakeOrder(const Order &order) const {
    return !isBusy() && order.getStatus() == OrderStatus::COLLECTING;
}

void DriverVolunteer::acceptOrder(const Order &order) {
    //if(canTakeOrder(order)){
        activeOrderId = order.getId();
        distanceLeft = order.getDistance();
    //}
}

void DriverVolunteer::step() {
    if(isBusy())
        decreaseDistanceLeft();
}

string DriverVolunteer::toString() const {
    return "completedOrderId: " + std::to_string(completedOrderId)
    + ", activeOrderId: " + std::to_string(activeOrderId) 
    + ", id: " + std::to_string(getId()) + ", name: " + getName()
    + ", maxDistance: " + std::to_string(maxDistance) + ", distancePerStep: " + std::to_string(distancePerStep)
    + ", distanceLeft: " + std::to_string(distanceLeft) + ".";
}

volType DriverVolunteer::getType() const{
    return type;
}


//LimitedDriverVolunteer
LimitedDriverVolunteer::LimitedDriverVolunteer(int id, const string &name, int maxDistance, int distancePerStep, int maxOrders)
    : DriverVolunteer(id, name, maxDistance, distancePerStep), maxOrders(maxOrders), ordersLeft(maxOrders), type(volType::DRIVER) {}

LimitedDriverVolunteer *LimitedDriverVolunteer::clone() const {
    return new LimitedDriverVolunteer(*this);
}

int LimitedDriverVolunteer::getMaxOrders() const{
    return maxOrders;
}

int LimitedDriverVolunteer::getNumOrdersLeft() const{
    return ordersLeft;
}

bool LimitedDriverVolunteer::hasOrdersLeft() const {
    return ordersLeft > 0;
}

bool LimitedDriverVolunteer::canTakeOrder(const Order &order) const {
    return !isBusy() && hasOrdersLeft() && order.getStatus() == OrderStatus::COLLECTING;
}

void LimitedDriverVolunteer::acceptOrder(const Order &order) {
    //if(canTakeOrder(order)){
        DriverVolunteer::acceptOrder(order);
        ordersLeft--;
    //}
}

string LimitedDriverVolunteer::toString() const {
    return "Limited Driver:" + DriverVolunteer::toString() + ", maxOrders: " + std::to_string(maxOrders)
    + ", ordersLeft: " + std::to_string(ordersLeft) + ".";
}

volType LimitedDriverVolunteer::getType() const{
    return type;
}