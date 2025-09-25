#include <iostream>
#include <cstring>
#include"bus.h"

using namespace std;

int main() {
    int totalbuses=0;
    string name,pass,contact;
    name=pass=contact="";
    //Getting Admin Details
    cout<<"enter the Admin Details to continue:"<<endl;
    cout<<"Admin name: ";
    cin>>name;
    while(1){
        cout<<"Password(atleast 8 characters): ";
        cin>>pass;
        if(pass.length()>=8) break;
        else cout<<"INcorrect Password.Pls TRY AGAIN"<<endl;
    }
    while(1){
        cout<<"Contact(+91): ";
        cin>>contact;
        if(contact.length()==10) break;
        else cout<<"INVLID contact.Pls TRY AGAIN"<<endl;
    }
    Admin admin(name,pass,contact);
    //vector<User> users;
     vector<Person*> people;
     people.push_back(&admin);
    int option;
    while(1){
        cout<<"\n1.Admin\n2.User\n0-EXIT"<<endl;
        cin>>option;
        switch(option){

            //ADMIN
            case 1:{
               
                    string pass1;
                    cout<<"Enter the PASSWORD(0-cancel): ";
                    cin>>pass1;

                 if (pass1 == "0") break;

                     try {
                        if (admin.getPass() != pass1) {
                              throw invalid_argument("Incorrect Password. Please try again.");
                        }
                    
                   // if(admin.getPass() == pass1){
                        while(option>=1 && option<=10){
                            cout<<"\n1.Profile\n2.Change details\n3.Add Buses\n4.Remove Buses\n5.Add Route\n6.Remove Route\n7.Allot Bus and Driver\n8.Deallocate Buses\n9.Bus Details\n10.Route Details\n11.display all buses\n0-GO BACK"<<endl;
                            cin>>option;
                            switch(option){

                                //ADMIN PROFILE
                                case 1:
                                    cout<<"\nAdmin Details:"<<endl;
                                    admin.displayInfo();
                                    //cout<<admin<<endl;
                                    option=1;
                                    break;

                                //CHANGING ADMIN DETAILS
                                case 2: 
                                    while(option>=1 && option<=3){
                                        cout<<"\n1.change Admin name\n2.change password\n3.change contact\n0-GO BACK"<<endl;
                                        cin>>option;
                                        string temp;
                                        switch(option){
                                            //CHANGING ADMIN's NAME
                                            case 1:
                                                cout<<"Enter the new Admin name: ";
                                                cin>>temp;
                                                admin.setUsername(temp);
                                                cout<<"Adminname CHANGED SUCCESSFULLY"<<endl;
                                                break;
                                            //CHANGING ADMIN's PASSWORD
                                            case 2:
                                                while(1){
                                                    cout<<"Enter the new Password(atleast 8 characters)(0-cancel): ";
                                                    cin>>temp;
                                                    if(temp=="0"){
                                                        temp=pass;
                                                        break;
                                                    }
                                                    else if(temp==pass) cout<<"Existing password.Try another"<<endl;
                                                    else if(temp.length()>=8) break;
                                                    else cout<<"INcorrect Password.Pls TRY AGAIN"<<endl;
                                                }
                                                if(temp!=pass) cout<<"Password CHANGED SUCCESSFULLY"<<endl;
                                                admin.setPassword(temp);
                                                break;
                                            //CHANGING ADMIN's CONTACT
                                            case 3:
                                                while(1){
                                                    cout<<"Contact(+91)(0-cancel): ";
                                                    cin>>temp;
                                                    if(temp=="0"){
                                                        temp=contact;
                                                        break;
                                                    }
                                                    else if(contact.length()==10) break;
                                                    else cout<<"INVLID contact.Pls TRY AGAIN"<<endl;
                                                }
                                                if(temp!=contact) cout<<"Contact CHANGED SUCCESSFULLY"<<endl;
                                                admin.setContact(temp);
                                                break;
                                            default:option=4;
                                        }
                                    }
                                    break;

                                //REMOVE BUSES
                                case 4:
                                    if(admin.gettotalBuses()==0){
                                        cout<<"There are no buses available to remove"<<endl;
                                        break;
                                    }
                                    cout<<"enter the Bus ID to remove(0-cancel): "<<endl;
                                    cin>>option;
                                    admin.removeBus(option);
                                    option=4;
                                    break;

                                //DISPLAY BUSES
                                case 9:
                                    admin.displayManagedBuses();
                                    break;

                                case 11: // Display Buses
                                   if (admin.gettotalBuses() == 0) {
                                                 cout << "No buses to display." << endl;
                                             } else {
                                         displayItems(admin.managedBuses, "Managed Buses");
                                           }
                                       break;
                                //ADD BUS
                                case 3:
                                    cout<<"\nEnter the bus details:"<<endl;
                                    cout<<"Bus ID(0-cancel): ";
                                    cin>>option;
                                    admin.addBus(option);
                                    option=3;
                                    break;
                                
                                //ADD ROUTE
                                case 5:
                                    cout<<"Enter the Route details:"<<endl;
                                    cout<<"Route ID(0-cancel): ";
                                    cin>>option;
                                    admin.addRoute(option);

                                    option=3;
                                    break;

                                //REMOVE ROUTE
                                case 6:
                                    if(admin.gettotalRoutes()==0){
                                        cout<<"There are no routes available to remove"<<endl;
                                        break;
                                    }
                                    cout<<"Enter the Route ID to remove(0-cancel): "<<endl;
                                    cin>>option;
                                    admin.removeRoute(option);
                                    option=6;
                                    break;

                                //ALLOT BUS
                                case 7:
                                    if(admin.gettotalRoutes()==0){
                                        cout<<"There are no routes available to allot"<<endl;
                                        break;
                                    }
                                    if(admin.displayemptyBuses() == 1) break;
                                    cout<<"Enter the Bus ID (any other number to GO BACK) : ";
                                    cin>>option;
                                    admin.allotbus(option);
                                    option=7;
                                    break;

                                //DEALLOT BUS
                                case 8:
                                    admin.displayallotedBuses();
                                    cout<<"Enter the Bus ID (0-cancel) : ";
                                    cin>>option;
                                    admin.deallocatebus(option);
                                    option=8;
                                    break;

                                //DISPLAY ROUTES
                                case 10:
                                    admin.displayRoutes();
                                    break;
                            }
                        }
                       // option=0;
                    
                  
                } catch (const invalid_argument& e) {
                   cerr << "Error: " << e.what() << endl;
                       // The loop will continue asking for the password again after displaying the error.
                   }
                  break;
            }
                //USER
            case 2:
                option=1;
                while(option>=1 && option<=2){
                    cout<<"\n1.Existing user\n2.New user\n0-GO BACK"<<endl;
                    cin>>option;
                    User user1;
                    switch(option){
                        case 2 :{
                            //Getting Admin Details
                            cout<<"\nEnter the User Details to continue:"<<endl;


                              while(1){
                                cout <<"\nEnter the username : ";
                                cin>>name;
                                bool exists=false;

                                 for (Person* person : people) {
                                User* user = dynamic_cast<User*>(person);
                                if (user && user->getUsername() == name) exists = true;
                            }

                                if(exists)
                                    cout<<"This username already exists.PLEASE Try another\n";
                                else
                                     break;    
                                }


                            while(1){
                                cout<<"Password(atleast 8 characters): ";
                                cin>>pass;
                                if(pass.length()>=8) break;
                                else cout<<"INcorrect Password.Pls TRY AGAIN"<<endl;
                            }
                            while(1){
                                cout<<"Contact(+91): ";
                                cin>>contact;
                                if(contact.length()==10) break;
                                else cout<<"INVLID contact.Pls TRY AGAIN"<<endl;
                            }
                            
                             User* newUser=new User(name,pass,contact);

                            people.push_back(newUser);
                            cout << "User account created SUCCESSFULLY" <<endl;
                            break;
                        }
                        case 1 :
                            while(1){
                                if(people.size()==1){
                                    cout<<"\nThere are no existing user accounts"<<endl;
                                    break;
                                }
                                cout <<"\nEnter the username(0-cancel) : ";
                                cin>>name;
                
                                option = 0;
                                if(name == "0") break;
                                for(Person* person : people){
                                     User* user = dynamic_cast<User*>(person);
                                    if(user && user->getUsername() == name) {
                                        while(1){
                                            cout<< "Password(0-cancel) : ";
                                            cin>>pass;
                                            if(pass=="0") break;
                                            if(user->getPass()==pass){
                                              option = 1;
                                              break;
                                            }
                                            cout<<"Wrong Password. TRY AGAIN"<<endl;
                                        }
                                        if(pass != "0"){
                                            while(1){
                                                cout<<"1.Profile\n2.Change details\n3.Book a Ticket\n4.Booked Tickets\n0-GOBACK" <<endl;
                                                cin>>option;
                                                if(option<=0 || option>5) break;
                                                switch(option){
                                                    case 1:
                                                        user->displayInfo();
                                                        break;
                                                    case 2:
                                                        while(option>=1 && option<=3){
                                                            cout<<"\n1.change User name\n2.change password\n3.change contact\n0-GO BACK"<<endl;
                                                            cin>>option;
                                                            string temp;
                                                            switch(option){
                                                                //CHANGING ADMIN's NAME
                                                                case 1:
                                                                    cout<<"Enter the new Username: ";
                                                                    cin>>temp;
                                                                    user->setUsername(temp);
                                                                    cout<<"Username CHANGED SUCCESSFULLY"<<endl;
                                                                    break;
                                                                //CHANGING ADMIN's PASSWORD
                                                                case 2:
                                                                    while(1){
                                                                        cout<<"Enter the new Password(atleast 8 characters)(0-cancel): ";
                                                                        cin>>temp;
                                                                        if(temp=="0"){
                                                                            temp=pass;
                                                                            break;
                                                                        }
                                                                        else if(temp==pass) cout<<"Existing password.Try another"<<endl;
                                                                        else if(temp.length()>=8) break;
                                                                        else cout<<"INcorrect Password.Pls TRY AGAIN"<<endl;
                                                                    }
                                                                    if(temp!=pass) cout<<"Password CHANGED SUCCESSFULLY"<<endl;
                                                                    user->setPassword(temp);
                                                                    break;
                                                                //CHANGING ADMIN's CONTACT
                                                                case 3:
                                                                    while(1){
                                                                        cout<<"Contact(+91)(0-cancel): ";
                                                                        cin>>temp;
                                                                        if(temp=="0"){
                                                                            temp=contact;
                                                                            break;
                                                                        }
                                                                        else if(contact.length()==10) break;
                                                                        else cout<<"INVLID contact.Pls TRY AGAIN"<<endl;
                                                                    }
                                                                    if(temp!=contact) cout<<"Contact CHANGED SUCCESSFULLY"<<endl;
                                                                    user->setContact(temp);
                                                                    break;
                                                                default:option=4;
                                                            }
                                                        }
                                                        option=2;
                                                        break;
                                                    
                                                    case 3:
                                                        while(option!=4){
                                                            cout<<"Enter the Route Details:-"<<endl;
                                                            while(1){
                                                                cout<<"Start(0-cancel)       : ";
                                                                cin>>name;
                                                                if(name=="0") break;
                                                                bool exist=false;
                                                                for(Route& temp : admin.routes){
                                                                    if(temp.checkstop(name))
                                                                        exist = true;
                                                                }
                                                                if(name=="0") break;
                                                                if(exist) break;
                                                                else cout<<"STOP doesnt exist. Try another"<<endl;
                                                            }
                                                            if(name == "0") break;
                                                            while(1){
                                                                cout<<"Destination(0-cancel) : ";
                                                                cin>>contact;
                                                                if(contact =="0") break;
                                                                bool exist=false;
                                                                for(Route& temp : admin.routes){
                                                                    if(temp.checkstop(contact))
                                                                        exist = true;
                                                                }
                                                                if(contact =="0") break;
                                                                if(exist) break;
                                                                else if(name == contact) cout<< "Start and end locations are same.Try Again"<<endl;
                                                                else cout<<"STOP doesnt exist. Try another"<<endl;
                                                            }
                                                            if(contact == "0") break;

                                                            cout << "Buses available are : " <<endl;
                                                            vector<int> needbus;
                                                            admin.availablebuses( name , contact , needbus);
                                                            cout<< "Enter bus ID to view seats(any other number to GO BACK) : ";
                                                            cin>>option;
                                                            for(int busid : needbus){
                                                                if(busid == option){
                                                                    for(Bus& bus1 : admin.managedBuses){
                                                                        if(bus1 == busid){
                                                                            bus1.seats.displaySeatStatus();
                                                                            while(1){
                                                                                cout<<"Enter the seat number to reserve : "<<endl;
                                                                                cin>>option;
                                                                                if(bus1.seats.reserveSeat(option)){
                                                                                    user->addreservation(bus1.getBusID() , option);
                                                                                    option = 4;
                                                                                    break;
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                        option = 3;
                                                        break;
                                                    case 4:
                                                        user->displaybooked();
                                                        int seat;
                                                        cout<< "Enter the busid and seat number to cancel"<<endl;
                                                        cin >> option >> seat;
                                                        user->cancelseat(option , seat);
                                                        for(Bus& bus1 : admin.managedBuses){
                                                            if(bus1 == option){
                                                                bus1.cancelSeat(seat);
                                                                break;
                                                            }
                                                        }
                                                        option = 4;
                                                        break;
                                                }
                                            }
                                        }
                                        option = 1;
                                    }
                                }
                                if(option == 1) break; 
                                cout<<"Username doesn't exist. Try another name" <<endl;
                            }
                            option = 1;
                            break;
                    }
                }
                break;
            default: exit(1);
        }
    }
}