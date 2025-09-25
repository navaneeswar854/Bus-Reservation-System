#include <string>
#include <vector>
#include <tuple>
#include <unordered_map>
#include <iostream>

using namespace std;

static vector<tuple<int , vector<string> , vector<int>>> stopandbus; 

class Route {
private:
    int routeID;
    string startLocation;
    string endLocation;
    vector<string> stops;
    vector<int> buses;

friend class Admin;

public:
    

    Route(int id, const string& start, const string& end );

    int getRouteID() const;
    string getStartLocation() const;
    string getEndLocation() const;

    void setstops(string&);

    int checkstop(string&);
    void displaystops() const;
    friend ostream& operator<<(ostream& os, Route& route);
    bool operator ==(int);
};

class Seats {
private:
    int totalSeats;
    vector<bool> seatAvailability;

friend class Bus;

public:
    Seats(int total=0);

    int getTotalSeats() const;
    void settotalseats(int);
    bool isSeatAvailable(int seatNumber) const;
    bool reserveSeat(int seatNumber);
    void displaySeatStatus() const;

    friend ostream& operator<<(ostream& os, const Seats& seats);
};

class Bus {
private:
    int busID,routeID;
    string busModel;
    string numberplate;
    int seatCapacity;
    string drivername;
    string drivercontact;

friend class Admin;

public:
    
    Seats seats;

    Bus(int id,int routeid, const string& plate, const string& model, int capacity);

    int getBusID() const;
    string getBusModel() const;
    string getnumberplate() const;
    int getSeatCapacity() const;

    void setSeatCapacity(int capacity);
    void setrouteID(int);
    void cancelSeat(int);

    friend ostream& operator<<(ostream& os, const Bus& bus);
    bool operator ==(int ID);
};


class Person {
protected:
    string username;
    string password;
    string contact;
public:
    Person(const string& user = "", const string& pass = "", const string& cont = "");
    //virtual destructor
    virtual ~Person() = default;

    virtual string getUsername() const;
    virtual string getPass() const;
    virtual void setUsername(const string& newUsername);
    virtual void setPassword(const string& newPass);
    virtual void setContact(const string& newContact);

    // Pure virtual function to ensure polymorphic behavior
    virtual void displayInfo() const = 0;
};


template <typename T>
void displayItems(const vector<T>& items, const string& header) {
    cout << header << ":\n";
    for (const auto& item : items) {
        cout << item << "\n";
    }
    cout << endl;
}


class Admin : public Person{

public:
    
    vector<Bus> managedBuses;
    vector<Bus> freeBuses;
    vector<Route> routes;

    Admin(const string& ="", const string& ="", const string& ="");

     //virtual functions
    void setUsername(const string& newUsername);
    void setContact(const string& newContact);
    void setPassword(const string& newPassword);
    string getPass();
    string getUsername ()const;
    // Implementing the pure virtual function from Person
    void displayInfo() const override;

    //Admin class functions
    int gettotalBuses();
    int gettotalRoutes();

    void addRoute(int);
    void addBus(int);
    void removeBus(int );
    void removeRoute(int);

    void displayManagedBuses() const;
    int displayemptyBuses() const;
    int displayallotedBuses() ;
    void displayRoutes() const;

    void allotbus(int);
    void deallocatebus(int);
    void availablebuses(string& , string& ,vector<int>&);

    friend ostream& operator<<(ostream& os, const Admin& admin);
};


class User : public Person{
private:

    vector<int> book;
    unordered_map<int,vector<int>> booked;

public:
    User(const string& user= "", const string& pass= "", const string& ph= "");
    ~User();

    string getUsername() const;
    string getPhone() const;
    string getPass() const;
 // Implementing the pure virtual function from Person
    void displayInfo() const override;

    void setUsername(const string& newUsername);
    void setContact(const string& newContact);
    void setPassword(const string& newPassword);
    void addreservation(int , int);
    void displaybooked();
    void cancelseat( int , int);

    friend ostream& operator<<(ostream& os, const User& user);
    bool operator==(string other) const;
};
