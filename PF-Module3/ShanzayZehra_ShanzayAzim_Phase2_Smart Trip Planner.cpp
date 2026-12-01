#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// GLOBAL CONSTANTS

const int ROWDESTIN = 4, COLACTIV = 5;

// FUNCTION DECLARATIONS
void displayMenu();

int selectDestination( string& destinationName,string destinations[ROWDESTIN],
    int transport[ROWDESTIN],int accomodation[ROWDESTIN],int food[ROWDESTIN]);

void displayActivity(string activities[COLACTIV]);

double selectActivity(string& selectedActivities, string Activites[COLACTIV], int activCost[ROWDESTIN][COLACTIV],int destin_choice);

bool budgetCheck(double total, double budget);

void lookupActivity(int activCost[ROWDESTIN][COLACTIV], string Activites[COLACTIV],string destinations[ROWDESTIN]);

void exitProgram();

double calculateTotal(int people, int days, int nights,
    int rooms, double totalActiv,
   double total_destin,int transport[ROWDESTIN],int accomodation[ROWDESTIN],int food[ROWDESTIN],int destin_choice);

// MAIN FUNCTION

int main()
{
    int choice,destin_choice;
    int people, days, nights, rooms;

    //double transport, accommodation, food;
    double totalActiv, total, budget,total_destin=0;

    string destinations[ROWDESTIN] = { "Muree","Hunza","Swat","Naran" };
    string Activites[COLACTIV] = { "Sightseeing", "Hiking", "Boating", "Museum", "Adventure" };

    string selectedActivities;
    string destinationName;

    int transport[ROWDESTIN] = { 4000,15000,6000,8000 };
    int accomodation[ROWDESTIN] = { 9000,12000,8000,10000 };
    int food[ROWDESTIN] = { 3000,3000,2000,2500 };

    int activCost[ROWDESTIN][COLACTIV] =
    {
        { 500, 1000, 800, 300 ,1500 }, 
        { 700, 1200, 1500, 400, 2000 },
        { 400, 900, 1000, 350, 1800 },
        { 600, 1500, 1200, 300, 2200 }
    };

    while (true)
    {
        displayMenu();

        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1)
        {
            // SELECT DESTINATION
            destin_choice = selectDestination(destinationName,destinations,transport,accomodation,food);

            // ENTER NUMBER OF TRAVELLERS
            cout << "\nEnter number of travellers: ";
            cin >> people;

            while (people < 1 || people > 10)
            {
                cout << "Invalid! Enter again (1-10): ";
                cin >> people;
            }

            // ENTER TRIP DURATION
            cout << "Enter trip duration in days: ";
            cin >> days;

            while (days < 1 || days > 30)
            {
                cout << "Invalid! Enter again (1-30): ";
                cin >> days;
            }

            // CALCULATE NIGHTS AND ROOMS
            nights = days - 1;
            if (people % 2 == 0)
            {
                rooms = people / 2;
            }
            else
            rooms = (people + 1) / 2;

            // SELECT ACTIVITIES
            displayActivity(Activites);

            selectedActivities = "";

            totalActiv = selectActivity(selectedActivities, Activites,activCost,destin_choice);

            // ENTER BUDGET
            cout << "\nEnter your budget: ";
            cin >> budget;

            while (budget <= 0)
            {
                cout << "Enter a positive budget: ";
                cin >> budget;
            }

            // CALCULATE TOTAL COST
            total = calculateTotal(people, days, nights,
                rooms, totalActiv, total_destin,transport,accomodation,food,destin_choice);

            // DISPLAY TRIP SUMMARY
            cout << fixed << setprecision(0);

            cout << "\n\t\t TRIP SUMMARY \t\t\n";

            cout << "Destination: " << destinationName << endl;
            cout << "Number of travellers: " << people << endl;
            cout << "Duration: " << days << " days\n";

            cout << "\nSelected Activities:\n";

            if (selectedActivities == "")
                cout << "None\n";
            else
                cout << selectedActivities;

            // DISPLAY EXPENSES
            cout << "\n\t\t COST BREAKDOWN \t\t\n";

            cout << "Accommodation: PKR "
                << rooms * nights * accomodation[destin_choice-1]
                << endl;
            
            cout << "Transport: PKR "
                << people * transport[destin_choice-1]
                << endl;

            cout << "Food: PKR "
                << people * days * food[destin_choice-1]
                << endl;

            cout << "Activities: PKR "
                << people * totalActiv << endl;

            cout << "Total Estimated Cost: PKR "
                << total << endl;

            cout << "\nEntered Budget: PKR "
                << budget << endl;

            // CHECK BUDGET
            if (budgetCheck(total, budget))
            {
                cout << "\nWITHIN BUDGET - remaining PKR "
                    << budget - total << endl;
            }
            else
            {
                cout << "\nOVER BUDGET - exceeded by PKR "
                    << total - budget << endl;
            }
        }

        else if (choice == 2)
        {
            for (int i = 0;i < ROWDESTIN;i++)
            {
                cout << "\n" << destinations[i] << ": " << endl;
                for (int j = i;j == i; j++)
                {
                    cout <<"Accomodation "<< accomodation[i] << ", Transport " << transport[i] << ", Food " << food[i] << endl;
                }
            }
        }

        else if (choice == 3)
        {
            lookupActivity(activCost,Activites,destinations);
        }

        else if (choice == 4)
        {
            exitProgram();
            break;
        }

        else
        {
            cout << "\nInvalid menu choice!\n";
        }
    }

    return 0;
}


// FUNCTION 1: DISPLAY MENU

void displayMenu()
{
    cout << "\n\t\tSMART TRAVEL PLANNER\n";

    cout << "1. Plan a Trip\n";
    cout << "2. View Available Destinations\n";
    cout << "3. Activity Cost \n";
    cout << "4. Exit\n";
}


// FUNCTION 2: SELECT DESTINATION

int selectDestination(string& destinationName, string destinations[ROWDESTIN],
    int transport[ROWDESTIN], int accomodation[ROWDESTIN], int food[ROWDESTIN])
{
    int choice;

    cout << "\n\t\tDESTINATIONS\n";


    for (int i = 0;i < ROWDESTIN;i++)
    {
        cout << (i + 1) << ". " << destinations[i] << "\n";
    }

    cout << "Select destination: ";
    cin >> choice;

    while (choice < 1 || choice > 4)
    {
        cout << "Invalid choice! Select again: ";
        cin >> choice;
    }
    
    destinationName = destinations[choice - 1];

    return choice;
}


// FUNCTION 3: DISPLAY ACTIVITIES

void displayActivity(string Activities[COLACTIV])
{

    cout << "\n\t\tAVAILABLE ACTIVITIES\n";

    for (int i = 0;i < COLACTIV;i++)
    {
        cout << (i + 1) << ". " << Activities[i] << "\n";
    }
    
}


// FUNCTION 4: SELECT ACTIVITIES

double selectActivity(string& selectedActivities,string Activites[COLACTIV], int activCost[ROWDESTIN][COLACTIV],int destin_choice)
{
    int choice_activ;

    double totalActiv = 0;

    bool selected[COLACTIV] = {false,false,false,false,false};

    cout << "Enter 0 when finished selecting activities.\n";

    while (true)
    {
        cout << "\nSelect activity: ";
        cin >> choice_activ;

        if (choice_activ == 0)
        {
            break;
        }

        if (choice_activ < 1 || choice_activ > 5)
        {
            cout << "Invalid activity choice!\n";
            continue;
        }
        for (int i = 0;i < COLACTIV;i++)
        {
            if (i == (choice_activ-1))
            {
                if (selected[i])
                {
                    cout << "Already Selected!" << endl;
                }
                else
                {
                    totalActiv += activCost[destin_choice-1][i];
                    selected[choice_activ-1] = true;
                    
                        selectedActivities += Activites[i] + "\n";
                   
                    cout << Activites[i] << " selected." << endl;
                }
                break;
            }
        }
    }

    return totalActiv;
}


// FUNCTION 5: CHECK BUDGET

bool budgetCheck(double total, double budget)
{
    if (total <= budget)
    {
        return true;
    }
    else
    {
        return false;
    }
}


// FUNCTION 6: EXIT PROGRAM

void exitProgram()
{
    cout << "\nThank you for using ";
    cout << "Smart Travel Planner!\n";
    cout << "Goodbye!\n";
}


// FUNCTION 7: CALCULATE TOTAL

double calculateTotal(int people, int days, int nights,
    int rooms, double totalActiv, double total_destin,int transport[ROWDESTIN], int accomodation[ROWDESTIN], int food[ROWDESTIN],int destin_choice)
{
    int i=0;
    while (i != (destin_choice-1))
    {
        i++;
    }
    if(i==(destin_choice-1))
    {
        total_destin= (people * transport[i]) +
            (rooms * accomodation[i] * nights) +
            (people * food[i] * days);
    } 

    double total = total_destin + (people * totalActiv);

    return total;
}
void lookupActivity(int activCost[ROWDESTIN][COLACTIV], string Activites[COLACTIV],string destinations[ROWDESTIN])
{
    string city,activity;
    int row=-1, col=-1;

    cout << "\n\t\tACTIVITY COST DISPLAY\n" << endl;

    cout << "\n\t\tDESTINATIONS\n";


    for (int i = 0;i < ROWDESTIN;i++)
    {
        cout << (i + 1) << ". " << destinations[i] << "\n";
    }

    displayActivity(Activites);

    
    cout << "\nEnter city name:";
    cin >> city;
    cout << "Enter activity name:";
    cin >> activity;
    
    for (int i = 0;i < ROWDESTIN;i++)
    {
        if(city==destinations[i])
        {
            row = i;
            break;
        }
    }
    for (int i = 0;i < COLACTIV;i++)
    {
        if (activity == Activites[i])
        {
            col = i;
            break;
        }
    }

    if (row != -1 && col != -1)
    {
        cout << "\nCost: PKR " << activCost[row][col] << endl;
    }
    else
    {
        cout << "\nInvalid Enter!\n Please try typing as shown in menu's." << endl;
    }
}
