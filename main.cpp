#include <iostream> //lets me use cout and cin for input/output
#include <string> //lets me use strings for text like names and titles
#include <limits> //used in cin.ignore for bad inputs
#include <fstream> //write to files, gives ofstream for saving orders
#include <iomanip> //formats output to 2 decimal places
using namespace std;
//function prototypes / forward declarations
int readWholeNumber(string prompt);
string titleFor(int number);
int& stockFor(int number);
int alternativeFor(int number);
char statusFor(int held, int wanted);
bool reportOrder(int number, int wanted, double& orderCost, string& suppliedDetails);
double priceFor(int number);
char readYesNo(string prompt);
int main(){
    //y/n for next customer loop
    char anotherCustomer = 'n';
 
    //do while runs at least once, then once per customer
    do{
        //declared inside the loop so they reset for every customer
        string customerName;
        int ordersMet = 0;
        int ordersRequested = 0;
        double totalCost = 0.0;
        const int TOTAL_TITLES = 6;
        string failedTitles = "";
        //writes to orders.txt and adds to the end of the file
        ofstream orderFile("orders.txt", ios::app);
        //sets the format for 2 decimal places
        orderFile << fixed << setprecision(2);
        //prints an error message if the file cannot be opened
        if (!orderFile){
            cout << "orders.txt could not be opened and this customer’s order won’t be saved." << endl;
        }
 
        //shows the program name and asks for the customer name
    cout << "PageTurner Bookshop Stock Checker" << endl;
    cout << "Customer Name" << endl;
        //lets us take first and second name as one input including spaces, ws skips leftover spaces
        getline(cin >> ws, customerName);
        //adds headers around the customer name so it's easier to read
        orderFile << "-----------------------------------------" << endl;
        orderFile << "Customer: " << customerName << endl;
        orderFile << "-----------------------------------------" << endl;
 
    cout << "Hello " << customerName << ", let us work through the " << TOTAL_TITLES << " titles on the list." << endl;
 
 
    //goes through each title one at a time
    for (int number = 1; number <= TOTAL_TITLES; number++){
 
 
 
 
        //outputs the title we're on
        cout << endl;
        cout << "Title " <<  number << " of " << TOTAL_TITLES << ": " << titleFor(number) << endl;
 
        //asks for quantity, whole number only
        int wanted = readWholeNumber("How many copies? ");
        //skips the title if the customer doesn't want it, continue jumps to the next one
        if (wanted == 0){
            cout << "No copies requested." << endl;
            orderFile << titleFor(number) << " - Skipped: no copies requested" << endl;
            continue;
        }
        //only counts titles that are requested
        ordersRequested = ordersRequested + 1;
        orderFile <<  "Title: " << titleFor(number)<< ". " << " Quantity: " << wanted << endl;
        //decimal for orderCost, None stays if nothing is supplied
        double orderCost = 0.0;
        string suppliedDetails ("None");
        //returns true if the full order is met
        //& lets reportOrder change the real orderCost and suppliedDetails in main, not a copy
        if (reportOrder(number, wanted, orderCost, suppliedDetails)){
            ordersMet = ordersMet + 1;
            orderFile << "Order met." << endl;
        }
        else{
            orderFile << "Order incomplete." << endl;
            //building a failed order list, adds a comma if the list already has a title in it
            if (failedTitles != ""){
                failedTitles = failedTitles + ", ";
            }
 
            failedTitles = failedTitles + titleFor(number);
        }
        //adds this title's cost to the customer's running total
        totalCost = totalCost + orderCost;
        //what is supplied and its cost
        orderFile << "Supplied: " << suppliedDetails << endl;
        orderFile << "Charge: £" << orderCost << endl;
        orderFile << endl;
 
     }
 
    //summary once all titles have been checked
    cout << endl;
    cout << customerName << ", we can meet " << ordersMet << " of the " << ordersRequested << " requested orders today." << endl;
    cout << "Total cost: £" << totalCost << endl;
        orderFile << "Total Cost: £" << totalCost << endl;
    cout << "Titles we cannot supply in full: " << failedTitles << endl;
        orderFile << "Titles not fully supplied: " << failedTitles << endl;
        orderFile << endl;
        //asks if another customer needs serving, the loop repeats on y
        cout << "Serve another customer? (y/n): ";
        anotherCustomer = readYesNo("");
    }
    while (anotherCustomer == 'y' || anotherCustomer == 'Y');
    return 0;
}
//returns the title held at the given position on the shop list
string titleFor(int number){
    string titles [6] = {"Dune", "Emma", "Hamlet", "Persuasion", "Ulysses", "The Iliad"};
 
    //array starts at 0
    return titles[number - 1];
}
 
//returns how many copies the shop holds of a given title
//& gives back the real stock value so it can be changed after a sale
int& stockFor(int number){
    //static keeps the updated stock while the program runs, unless restarted
    static int stock[6] = {3, 0, 7, 2, 1, 6};
 
    return stock[number-1];
}
//returns the position of an alternative title if stock can't meet customer demand
int alternativeFor(int number){
//position of the similar title, e.g. Dune (1) -> The Iliad (6)
int alternative[6] = {6, 4, 6, 2, 6, 5};
    return alternative[number-1];
}
//compares stock with amount wanted and returns N, Y or P
//Y we can supply it, P we have some but not enough, N we have none at all
char statusFor(int held, int wanted){
    char status = ' ';
    //N means no copies so the customer cannot order, checked first
    if (held == 0){
        status = 'N';
    }
    //Y means stock is available for the amount requested
    else if (held >= wanted){
        status = 'Y';
    }
    //P means stock is available but not the amount requested
    else{
        status = 'P';
    }
 
    return status;
}
//checks the order against stock and offers a replacement or copies available, returns true only if the full amount is supplied
bool reportOrder(int number, int wanted, double& orderCost, string& suppliedDetails){
    //gets stock and status of the title
    int held = stockFor(number);
    char status = statusFor(held, wanted);
 
    //shows the status letter
    cout << "[" << status <<"] ";
 
    if (status == 'Y'){
        cout << "yes, we can supply " << wanted << " of the " << held << " we hold." << endl;
        //calculates cost and takes the copies out of stock
        orderCost = priceFor(number) * wanted;
        stockFor (number)= stockFor(number) - wanted;
        //saves what's supplied for the orders file
        suppliedDetails = to_string(wanted) + " copies of " + titleFor(number);
        return true;
    }
    //tells the customer how much stock is available if they want more than the shop stocks
    else if (status == 'P'){
        cout << "We have " << held << ",  we can not supply " << wanted << "." << endl;
 
    }
    //tells the customer we stock the title but have 0 in stock
    else{
        cout << "We stock this title, but there are none left." << endl;
 
    }
    //how many copies are short and finds the similar title
    int shortfall(wanted - held);
    int alternativeNumber(alternativeFor(number));
    //if the replacement doesn't have enough stock there's no point offering
    if (alternativeNumber > 0){
        if (stockFor(alternativeNumber) >= shortfall){
            cout << "We consider " << titleFor(alternativeNumber) << " to be a similar title. Would you like " << shortfall << " replacement copies? (y/n)" << endl;
            char acceptAlternative = readYesNo ("");
            //charges for both titles and reduces stock for both
            if (acceptAlternative== 'y' || acceptAlternative== 'Y'){
                orderCost = (held * priceFor(number)) + (shortfall * priceFor(alternativeNumber));
                suppliedDetails = to_string(held) + " copies of " + titleFor(number) + " + " +  to_string(shortfall) + " copies of " + titleFor(alternativeNumber);
                stockFor(number) = 0;
                stockFor(alternativeNumber) = stockFor(alternativeNumber) - shortfall;
                return true;
            }
            //if the replacement is refused, offers the remaining original stock
            if (held > 0){
 
                cout << "Would you like to take the  "<< held << " available amount of " << titleFor(number) << " ? (y/n)" << endl;
                char takeAvailable = readYesNo("");
                //empties stock after charging for available copies
                if (takeAvailable == 'y' || takeAvailable == 'Y'){
                    orderCost = (held * priceFor(number));
                    suppliedDetails = to_string(held) + " copies of " + titleFor(number);
                    stockFor(number) = 0;
                }
                }
        }
    }
    //false if the full amount wasn't supplied as it's not a full order
    return false;
}
//loops until the customer enters valid input (whole number between 0 and 20)
int readWholeNumber(string prompt){
    int value = 0;
 
    while (true){
        cout << prompt;
        cin >> value;
 
        //fail is true if a non-number is typed, clear resets the error
        //ignore throws away bad input so it's not read again
        if (cin.fail()){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            //lets the customer know what they're doing wrong
            cout << "Input a number only." << endl;
        }
        //rejects numbers in minus or over 20
        else if (value < 0 || value > 20){
            cout << "Quantity needs to be between 0 and 20." << endl;
        }
        //only a valid number gets out of the loop
        else{
            return value;
        }
    }
}
//returns prices of titles, positions must match for the correct name and stock amounts
double priceFor(int number){
    static double price[6] = {12.50, 8.99, 7.50, 9.99, 11.99, 6.79};
    return price[number-1];
}
//loops and only accepts y or n in lowercase and uppercase to leave the loop
char readYesNo(string prompt){
    char answer = ' ';
    while (true){
        cout << prompt;
        cin >> answer;
        //accepts lowercase and uppercase
        if (answer == 'y' || answer == 'Y' || answer == 'n' || answer == 'N'){
            return answer;
        }
        else{
            cout << "Input 'y' or 'n' ONLY" << endl;
        }
    }
}


