/*
    =====================================
         Jun's HelpDesk App v0
    =====================================

    C++ project built from scratch.
    Practising OOP, error handling, and 
    building a simple menu-driven app.

    Inspired by the HelpDesk ticketing system
    I actually built at HTX — but this time
    in raw C++ instead of Power Apps 

    Still a work in progress — more features
    coming as I learn more!

    - Qi Jun
    - April 2026

    =====================================
    Compile : g++ -std=c++11 -o helpdesk helpdesk_app.cpp
    Run     : ./helpdesk
    =====================================
*/



// includes
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <algorithm>
#include <limits>


// Exceptions ( custom for easier understanding  )

class NotFoundException : public std::runtime_error{
    public :
    NotFoundException(const std::string& msg) : std::runtime_error(msg){}
};

class ValidationException : public std::runtime_error{
    public:
    ValidationException(const std::string& msg) : std::runtime_error(msg){}

};


//Tickets

class Ticket{

private:
        int id;
        std::string title;
        std::string category;
        std::string priority;
        std::string status;


public:

        //Constructor
        Ticket( int id , std::string title, std::string category, std::string priority )
        : id(id), title(title), category(category),priority(priority), status("Open")
        {
            //If title is empty during constructing then exception error
            if(title.empty()) throw ValidationException("Title cannot be empty");

            //If category is empty during constructing then exception error
            if(category.empty()) throw ValidationException("Category cannot be empty");

            //If priority is not valid during constructing then exception error
            if (priority != "Low" && priority != "Medium" && priority != "High") 
            {
              throw ValidationException("Priority must be Low, Medium, or High");
            }

        }

        //Getter ID
        int getID() const { return id;}

        //Getter Status
        std::string getStatus() const { return status;}

        //Getter Category
        std::string getCategory() const {return category;}

        //Close Ticket
        void close(){

            if(status == "Closed")
            {
               throw ValidationException("Ticket is already closed!");
            }

            else
            {
                status = "Closed";
            }

        }

        //Display Ticket Info
        void display() const {

            std::cout << "  ID        : " << id << "\n"    
                      << "  Title     : " << title << "\n"
                      << "  Category  : " << category << "\n"
                      << "  Priority  : " << priority << "\n"
                      << "  Status    : " << status << "\n"
                      << "  ------------------------------\n";
        }


}; // End of Class Ticket



//Helpdesk Service
class HelpDeskService {

private:
    std::vector<Ticket> tickets;
    int nextId = 1;
    
    //Find Ticket by ID
    Ticket& findbyID(int id){
        for (auto& t : tickets){
            if (t.getID() == id){
                return t;
            }
                
        }
        throw NotFoundException("Ticket #" + std::to_string(id) + " is not found");
    }


public:

    //Create a new ticket based on user input
    void createTicket (const std::string& title,
                       const std::string& category,
                       const std::string& priority){

        tickets.emplace_back(nextId++, title, category, priority);
        std::cout<< "Ticket #" << (nextId -1 ) << " is created" << std::endl;

    }


    //View all ticekets open or closed
    void viewAll(){
        
        //If no ticket in the vector
        if(tickets.empty()){
            std::cout<<"No ticket is found"<< std::endl;
            return;
        }

        //If there is ticket in the vector
        std::cout<< "\n ===========All Tickets=========="<<std::endl;
        for (const auto& t : tickets){
            t.display();
        }

    }

    //View all open tickets only
    void viewOpen(){
        std::cout<< "\n ===========Open Tickets=========="<<std::endl;

        bool isEnd = false;

        for( const auto& t : tickets){
            if(t.getStatus() == "Open"){
                t.display();
                isEnd=true;
            }
        }

        //If cannot find open tickets
        if (!isEnd){
            std::cout<<"No Open Ticket Left" << std::endl;
        }
       
        
    }

    //View tickert by ID
    void viewTicket(int id){
        Ticket& t = findbyID(id);
        std::cout<< "\n ===========Ticket Detail=========="<<std::endl;
        t.display();
    }

    //Closing ticket
    void closeTicket(int id){
        Ticket& t = findbyID(id);
        t.close();
        std::cout<<" Ticket #"<<id<<" closed.\n";
    }



};




// ---- Helper: get int input safely ----
int getIntInput(const std::string& prompt) {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return val;
        }
        std::cout << "❌ Invalid input. Please enter a number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// ---- Helper: get string input ----
std::string getStringInput(const std::string& prompt) {
    std::cout << prompt;
    std::string val;
    std::getline(std::cin, val);
    return val;
}



//Big Main!!!

int main(){

    HelpDeskService helpdesk;


    //Main Menu
    std::cout << "============================\n";
    std::cout << "       Jun HelpDesk V0      \n";
    std::cout << "============================\n";

    while(true){

        std::cout << "\n1. Create ticket\n"
                << "2. View all tickets\n"
                << "3. View open tickets\n"
                << "4. View ticket by ID\n"
                << "5. Close ticket\n"
                << "6. Exit\n";

        
        int choice = getIntInput("\nChoose an Option: \n");
        
    try{
            switch (choice){

                //Create tix
                case 1: {
                    std::string title    = getStringInput("Title: ");
                    std::string category = getStringInput("Category (IT/Access/Hardware): ");
                    std::string priority = getStringInput("Priority (Low/Medium/High): ");
                    helpdesk.createTicket(title, category, priority);
                    break;
                    }

                //View all tix
                case 2: {

                    helpdesk.viewAll();
                    break;


                }

            

                //View open tix
                case 3:{

                    helpdesk.viewOpen();
                    break;
                }

                //View tix by their specific id user
                case 4:{
                    int id = getIntInput("Enter a ticket ID to view details : ");
                    helpdesk.viewTicket(id);
                    break; 
                }

                //Close a tix
                case 5:{

                    int id = getIntInput("Enter a ticket ID to close : ");
                    helpdesk.closeTicket(id);
                    break;
                }
            
                // ByeBye
                case 6: {
                        std::cout << "Goodbye!\n";
                        return 0;
                    }
                    
                    default:
                        std::cout << "❌ Invalid option. Choose 1-6.\n";  
            }
        
         } catch (const NotFoundException& e) {
            std::cerr << "❌ Not found: " << e.what() << "\n";
        } catch (const ValidationException& e) {
            std::cerr << "❌ Validation error: " << e.what() << "\n";
        } catch (const std::exception& e) {
            std::cerr << "❌ Error: " << e.what() << "\n";
        }


    }


    return 0;
}