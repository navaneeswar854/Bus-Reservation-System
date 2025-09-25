#include "bus.h"
#include <algorithm>


Person::Person(const string& user, const string& pass, const string& cont)
    : username(user), password(pass), contact(cont) {}
void Person::setUsername(const string& newUsername) { username = newUsername; }
void Person::setContact(const string& newContact) { contact = newContact; }
void Person::setPassword(const string& newPassword) { password = newPassword; }

string Person::getPass() const { return password; }
string Person ::getUsername ()const { return username; }








Admin::Admin(const string& user, const string& pass, const string& cont)
    :Person(user,pass,cont) {}

void Admin::displayInfo() const {
    cout << "Admin: " << username << endl<<" Contact: " << contact << endl;
}
void Admin::setUsername(const string& newUsername) { username = newUsername; }
void Admin::setContact(const string& newContact) { contact = newContact; }
void Admin::setPassword(const string& newPassword) { password = newPassword; }

string Admin::getPass() { return password; }
string Admin ::getUsername ()const { return username; }
int Admin::gettotalBuses() { return managedBuses.size(); } 
int Admin::gettotalRoutes() { return routes.size(); } 

void Admin::addBus(int busID) {
    if(busID==0) return;
    for(Bus busid:managedBuses){
        if(busid==busID){
            cout<<"There is a bus Existing with the same ID.TRY AGAIN"<<endl;
            cout<<"Bus ID(0-cancel): ";
            cin>>busID;
            this->addBus(busID);
            return;
        }
    }
    string model,number;
    int seats;
    cout<<"Bus Model       : ";
    cin>>model;
    cout<<"Number Plate    : ";
    cin>>number;
    cout<<"Seat Capacity   : ";
    cin>>seats;
    Bus bus1(busID, 0, number, model, seats);
    managedBuses.push_back(bus1);
    freeBuses.push_back(bus1);
    cout << "\nAdmin " << username << " added Bus ID: " << busID << endl;
}

void Admin::addRoute(int route){
    if(route==0) return;
    for(Route& Route:routes){
        if(Route==route){
            cout<<"There is a route Existing with the same ID.TRY AGAIN"<<endl;
            cout<<"Route ID(0-cancel): ";
            cin>>route;
            this->addRoute(route);
            return;
        }
    }
    string source,destination;
    cout<<"Source            : ";
    cin>>source;
    cout<<"Destination       : ";
    cin>>destination;
    Route route1 ( route , source , destination );
    cout << "\nEnter the Stops in between (from source to destination):\n0 - Stop entering" << endl;
    string temp;  // Make temp a regular (non-static) string

    while (true) {
        cout << "Enter stop: ";
        cin >> temp;
        if(temp=="0") break;
        route1.setstops(temp);
    }

    
    routes.push_back(route1);

    // Optional: Display all stops after input
    cout << "\nStops entered:" << endl;
    for (const string& stop : route1.stops) {
        cout << stop << " ";
    }
    cout << endl;
    
    cout << "\nAdmin " << username << " added Route ID: " << route << endl;
}

void Admin::removeBus(int busID) {
    if(busID==0) return;
    for(Bus busid: managedBuses){
        if(busid==busID){
            managedBuses.erase(remove(managedBuses.begin(), managedBuses.end(), busID), managedBuses.end());
            freeBuses.erase(remove(freeBuses.begin(), freeBuses.end(), busID), freeBuses.end());
            cout << "Admin " << username << " removed Bus ID: " << busID << endl;
            return;
        }
    }
    cout<< "There is no bus with ID " << busID << ".TRYAGAIN" <<endl;
    cin>>busID;
    this->removeBus(busID);
}

void Admin::removeRoute(int route) {
    if(route==0) return;
    for(Route Route1: routes){
        if(Route1==route){
            routes.erase(remove(routes.begin(), routes.end(), route), routes.end());
            cout << "Admin " << username << " removed Route ID: " << route << endl;
            return;
        }
    }
    cout<< "There is no route with ID " << route << ".TRYAGAIN" <<endl;
    cin>>route;
    this->removeBus(route);
}

void Admin::allotbus(int bus){
    if(bus==0) return;
    bool exist=0;
    for(Bus& bus2 : freeBuses){
        if(bus2 == bus){
            exist=1;
        }
    }
    if(!exist) return;
    cout << "Managed Routes : ";
    for(Route& route : routes){
        cout << route.routeID << " ";
    }
    cout << endl;
    int routeID;
    cout<<"Enter the route to allot(other number to GO BACK) : " <<endl;
    cin>>routeID;
    for(Route& route : routes){
        if(route == routeID){
            for(Bus& bus1 : managedBuses){
                if(bus1==bus){
                    bus1.setrouteID(routeID);
                    string name,contact;
                    cout<< "Enter Driver details :-"<<endl;
                    cout<<"Name         : " ;
                    cin>>name;
                    while(1){
                    cout<<"Contact(+91) : ";
                    cin>>contact;
                    if(contact.length()==10) break;
                    else cout<<"INVLID contact.Pls TRY AGAIN"<<endl;
                    }
                    bus1.drivername=name;
                    bus1.drivercontact=contact;
                }
            }
            cout<<endl;
            route.buses.push_back(bus);
            freeBuses.erase(remove(freeBuses.begin(), freeBuses.end(), bus), freeBuses.end());
            cout<< "Admin " << username << " alloted Bus " << bus << " to Route " << routeID << endl;
            return;
        }
    }
}

void Admin::deallocatebus(int bus){
    for(Bus& bus1 : managedBuses){
        if(bus1==bus){
            for(Route& route: routes){
                if(route==bus1.routeID){
                    route.buses.erase(remove(route.buses.begin(), route.buses.end(), bus), route.buses.end());
                    cout<< "Admin " << username << " deallocated Bus " << bus << " from Route " << bus1.routeID << endl;
                    break;
                }
            }
            freeBuses.push_back(bus1);
            bus1.routeID=0;
            break;
        }
    }
}




void Admin::displayManagedBuses() const {
    cout << "\nmanaged buses: ";
    if(managedBuses.size()==0){
        cout<<"No buses available"<<endl;
        return;
    }
    for (Bus busID : managedBuses) {
        cout << busID.getBusID() << " ";
    }
    cout << endl;
    int busid,option=1;
    while(option){
    	cout<<"\nEnter the Bus ID to view it's details(any other number to GO BACK):";
    	cin>>busid;
    	option=0;
    	for(Bus busID : managedBuses){
    		if(busID==busid){
    			cout<<busID<<endl;
    			option=1;
    			break;
    		}
    	}
    }
}

void Admin::displayRoutes() const{
    cout << "\nAvailable Routes : ";
    if(routes.size()==0){
        cout<<"No routes available"<<endl;
        return;
    }
    for (Route routeID : routes) {
        cout << routeID.getRouteID() << " ";
    }
    cout << endl;
    int routeid,option=1;
    while(option){
    	cout<<"\nEnter the Route ID to view it's details(any other number to GO BACK):";
    	cin>>routeid;
    	option=0;
    	for(Route routeID : routes){
    		if(routeID==routeid){
    			cout<<routeID;
    			option=1;
    			break;
    		}
    	}
    }
}

int Admin::displayemptyBuses() const {
    cout<<"\nFree Buses: ";
    if(freeBuses.size()==0){
        cout<<"No buses available"<<endl;
        return 1;
    }
    for (Bus busID : freeBuses) {
        cout<<busID.getBusID() << " ";
    }
    cout<<endl;
}

int Admin::displayallotedBuses() {
    cout<<"\nAlloted Buses: ";
    bool exist = false;
    for (Bus& busID : managedBuses) {
        if(busID.routeID!=0){
            cout<<busID.getBusID() << " ";
            exist = true;
        }
    }
    cout<<endl;
}

void Admin::availablebuses(string& source, string& destination, vector<int>& needbus){
    bool exist=false;
    for(Route& route : routes){
        if(route.startLocation == source){
            if(route.checkstop(destination)){
                if(route.buses.size()!=0) exist=true;
                for(int bus : route.buses){
                    needbus.push_back(bus);
                    cout << bus << " ";
                }
            }
        }
        else{
            for(int i=0; i<route.stops.size() ; i++){
                if(route.stops[i] == source){
                    for(i++ ; i<=route.stops.size() ; i++){
                        if(route.stops[i] == destination || route.endLocation==destination){
                            if(route.buses.size()!=0) exist=true;
                            for(int bus : route.buses){
                                cout << bus << " ";
                                needbus.push_back(bus);
                            }
                            break;
                        }
                    }
                }
            }
        }
    }
    if(!exist) cout<<"no buses available"<<endl;
    cout<<endl;
}

ostream& operator<<(ostream& os, const Admin& admin) {
    os << "Adminname: " << admin.username 
       << "\nContact  : " << admin.contact;
    return os;
}

User::User(const string& user, const string& pass, const string& cont)
    : Person(user,pass,cont) {}

string User::getUsername() const { return username; }
string User::getPhone() const { return contact; }
string User::getPass() const { return password; }

void User::setUsername(const string& newname) { username = newname; }
void User::setContact(const string& newPhone) { contact = newPhone; }
void User::setPassword(const string& newpass) { password = newpass; }


void User::displayInfo() const {
    cout << "User: " << username <<endl<< " Phone: " << contact << endl;
}


void User::displaybooked(){
    cout << "\nBooked Seats :-" <<endl;
    for(int bus : book){
        cout << "BusID : " << bus <<endl;
        cout << " Seats booked : ";
        for(int seat : booked[bus]){
            cout << seat << " ";
        }
        cout<<endl;
    }
}

void User::addreservation(int bus , int seat){
        booked[bus].push_back(seat);
        bool exist=false;
        for(int x : book){
            if(x == bus) 
                exist = true;
        }
        if(!exist) book.push_back(bus);
}
void User::cancelseat( int bus, int seat){
    if(booked[bus].size() == 1)
        book.erase(remove(book.begin(), book.end(), bus), book.end());
    auto it = find(booked[bus].begin(),booked[bus].end(),seat);
    if(it != booked[bus].end()){
        booked[bus].erase(it);
    }
}

ostream& operator<<(ostream& os, const User& user) {
    os <<   "Username : " << user.username 
       << "\nPhone    : " << user.contact << endl;
    return os;
}

bool User::operator==(string other) const {
    return this->username == other;
}

User::~User(){}





Bus::Bus(int id, int routeid, const string& plate, const string& model, int capacity)
    : busID(id), routeID(routeid), numberplate(plate), busModel(model), seatCapacity(capacity) {
        seats.settotalseats(capacity);
    }

int Bus::getBusID() const { return busID; }
string Bus::getBusModel() const { return busModel; }
string Bus::getnumberplate() const { return numberplate;}
int Bus::getSeatCapacity() const { return seatCapacity; }

void Bus::setrouteID(int ID) { routeID = ID; }
void Bus::setSeatCapacity(int capacity) { seatCapacity = capacity; }
void Bus::cancelSeat(int seat){
    seats.seatAvailability[seat-1] = true;
}

ostream& operator<<(ostream& os, const Bus& bus) {
    os << "\nBus ID        : " << bus.busID << "\nModel         : " << bus.busModel << "\nNumberplate   : " << bus.numberplate << "\nCapacity      : " << bus.seatCapacity << "\nRoute alloted : ";
    os<<bus.routeID << "\nDriver name   : " << bus.drivername << "\nDriver contact: " << bus.drivercontact;
    return os;
}

bool Bus::operator ==(int ID){
    if(busID==ID) return true;
    else return false;
}

Seats::Seats(int total) : totalSeats(total), seatAvailability(total, true) {}

void Seats::settotalseats(int x) { 
    totalSeats = x;
    for(int i=0;i<x;i++){
        seatAvailability.push_back(true);
    }
}
int Seats::getTotalSeats() const { return totalSeats; }
bool Seats::isSeatAvailable(int seatNumber) const { return seatAvailability[seatNumber-1]; }

bool Seats::reserveSeat(int seatNumber) {
    if( seatNumber <= 0 || seatNumber>totalSeats ){
        cout << " Seat DOESN'T exist " <<endl;
        return false;
    }
    if (seatAvailability[seatNumber-1]) {
        seatAvailability[seatNumber-1] = false;
        cout << "Seat " << seatNumber << " reserved successfully." << endl;
        return true;
    } else {
        cout << "Seat " << seatNumber << " is already reserved." << endl;
        return false;
    }
}

void Seats::displaySeatStatus() const {
    for (int i = 0; i < totalSeats; ++i) {
        cout << "Seat " << i+1 << ": " << (seatAvailability[i] ? "Available" : "Reserved") << endl;
    }
}

ostream& operator<<(ostream& os, const Seats& seats) {
    os << "Total Seats: " << seats.totalSeats;
    return os;
}



Route::Route(int id, const string& start, const string& end)
    : routeID(id), startLocation(start), endLocation(end) {}

int Route::getRouteID() const { return routeID; }
string Route::getStartLocation() const { return startLocation; }
string Route::getEndLocation() const { return endLocation; }

int Route::checkstop(string& stop){
    if(stop == startLocation) return 1;
    if(stop == endLocation) return 1;
    for(string& temp : stops){
        if(temp == stop) return 1;
    }
    return 0;
}

void Route::setstops(string& temp){
    int exist=0;
        for(string stop:stops){
            if(stop==temp){
                cout<<"-Existing stop"<<endl;
                exist = 1;
            }
        }
        if(!exist) stops.push_back(temp);
}

ostream& operator<<(ostream& os, Route& route) {
    os << "\nRoute ID      : " << route.routeID << endl;
    os << "The Route     : " << route.startLocation;
    for(string& temp : route.stops){
        os << " -> " << temp;
    }
    os << " -> " << route.endLocation <<endl;
    os << "Buses alloted : ";
    for(int bus : route.buses){
        os << bus << " ";
    }
    cout<<endl;
    return os;
}

bool Route::operator ==(int ID){
    if(routeID==ID) return true;
    else return false;
}