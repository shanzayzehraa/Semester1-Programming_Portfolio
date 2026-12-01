#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int MAX_PATIENTS = 20;
const int DOCTORS = 5;
const int BEDS = 10;
const int MEDICINES = 5;

const int ROOM_CHARGE = 3000;
const int DOCTOR_FEE = 2000;

// Patient information
int patientID[MAX_PATIENTS];
string patientName[MAX_PATIENTS];
int patientAge[MAX_PATIENTS];
int emergencyLevel[MAX_PATIENTS];
int assignedDoctor[MAX_PATIENTS];
int assignedBed[MAX_PATIENTS];
int patientBill[MAX_PATIENTS];
bool admitted[MAX_PATIENTS];

// Medicine purchases by each patient
int medicinePurchased[MAX_PATIENTS][MEDICINES];

// Doctor information
int doctorID[DOCTORS] = { 101, 102, 103, 104, 105 };

string doctorName[DOCTORS] =
{
    "Ahmed", "Sara", "Usman", "Mina", "Ali"
};

string specialization[DOCTORS] =
{
    "Cardiology", "Neurology", "General",
    "Surgery", "Pediatrics"
};

int doctorCapacity[DOCTORS] = { 3, 3, 4, 3, 2 };
int doctorPatients[DOCTORS] = { 0 };

// Medicine information
string medicineNames[MEDICINES] =
{
    "Paracetamol", "Antibiotic", "Vitamin",
    "Painkiller", "Antacid"
};

int medicineStock[MEDICINES] = { 50, 30, 40, 25, 35 };
int medicinePrice[MEDICINES] = { 100, 300, 200, 150, 120 };

// Bed information
bool bedOccupied[BEDS] = { false };

int patientCount = 0;
int nextPatientID = 1001;
int dischargedCount = 0;
int totalRevenue = 0;


// FUNCTION PROTOTYPES

int getValidInt(string message, int minimum, int maximum);
int findPatient(int id);
int findAvailableDoctor();
int findAvailableBed();

void displayDoctors();
void displayMedicines();

void admitPatient();
void displayPatients();
void searchPatient();
void dischargePatient();
void purchaseMedicine();
void sortPatients();
void hospitalReport();


// INPUT VALIDATION

int getValidInt(string message, int minimum, int maximum)
{
    int value;

    while (true)
    {
        cout << message;
        cin >> value;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');

            cout << "Invalid input. Enter a number.\n";
        }
        else if (value < minimum || value > maximum)
        {
            cout << "Enter a value between "
                << minimum << " and " << maximum << ".\n";
        }
        else
        {
            return value;
        }
    }
}


// SEARCH PATIENT

int findPatient(int id)
{
    for (int i = 0; i < patientCount; i++)
    {
        if (patientID[i] == id)
            return i;
    }

    return -1;
}


// FIND AVAILABLE DOCTOR

int findAvailableDoctor()
{
    int selected = -1;

    for (int i = 0; i < DOCTORS; i++)
    {
        if (doctorPatients[i] < doctorCapacity[i])
        {
            if (selected == -1 ||
                doctorPatients[i] < doctorPatients[selected])
            {
                selected = i;
            }
        }
    }

    return selected;
}


// FIND AVAILABLE BED

int findAvailableBed()
{
    for (int i = 0; i < BEDS; i++)
    {
        if (!bedOccupied[i])
            return i;
    }

    return -1;
}


// DISPLAY DOCTORS

void displayDoctors()
{
    cout << "\nAVAILABLE DOCTORS\n";

    for (int i = 0; i < DOCTORS; i++)
    {
        cout << doctorID[i] << " - "
            << doctorName[i]
            << " (" << specialization[i] << ")"
            << " | Patients: "
            << doctorPatients[i] << "/"
            << doctorCapacity[i] << endl;
    }
}


// DISPLAY MEDICINES

void displayMedicines()
{
    cout << "\nMEDICINE INVENTORY\n";

    for (int i = 0; i < MEDICINES; i++)
    {
        cout << i + 1 << ". "
            << medicineNames[i]
            << " | Stock: " << medicineStock[i]
            << " | Price: Rs. "
            << medicinePrice[i] << endl;
    }
}


// ADMIT PATIENT

void admitPatient()
{
    if (patientCount == MAX_PATIENTS)
    {
        cout << "Patient record capacity is full.\n";
        return;
    }

    int bed = findAvailableBed();

    if (bed == -1)
    {
        cout << "No beds available.\n";
        return;
    }

    int doctor = findAvailableDoctor();

    if (doctor == -1)
    {
        cout << "No doctors available.\n";
        return;
    }

    int i = patientCount;

    cout << "\nEnter patient name: ";
    cin >> patientName[i];

    patientAge[i] =
        getValidInt("Enter age (1-120): ", 1, 120);

    emergencyLevel[i] =
        getValidInt("Emergency level (1 Critical, 2 Serious, 3 Normal): ",
            1, 3);

    assignedDoctor[i] = doctor;
    assignedBed[i] = bed;

    patientID[i] = nextPatientID;

    patientBill[i] = 0;
    admitted[i] = true;

    for (int j = 0; j < MEDICINES; j++)
    {
        medicinePurchased[i][j] = 0;
    }

    bedOccupied[bed] = true;
    doctorPatients[doctor]++;

    patientCount++;
    nextPatientID++;

    cout << "\nPatient admitted successfully.\n";
    cout << "Patient ID: " << patientID[i] << endl;
    cout << "Assigned doctor: " << doctorName[doctor] << endl;
    cout << "Assigned bed: " << bed + 1 << endl;
}


// DISPLAY PATIENTS

void displayPatients()
{
    bool found = false;

    cout << "\nPATIENT RECORDS\n";

    for (int i = 0; i < patientCount; i++)
    {
        if (admitted[i])
        {
            found = true;

            cout << "\nPatient ID: " << patientID[i];
            cout << "\nName: " << patientName[i];
            cout << "\nAge: " << patientAge[i];

            cout << "\nEmergency level: "
                << emergencyLevel[i];

            cout << "\nDoctor: "
                << doctorName[assignedDoctor[i]];

            cout << "\nBed: " << assignedBed[i] + 1;

            cout << "\nCurrent bill: Rs. "
                << patientBill[i] << endl;
        }
    }

    if (!found)
        cout << "No admitted patients.\n";
}


// SEARCH PATIENT

void searchPatient()
{
    int id = getValidInt("Enter patient ID: ", 1, 999999);

    int i = findPatient(id);

    if (i == -1)
    {
        cout << "Patient not found.\n";
        return;
    }

    cout << "\nPATIENT DETAILS\n";
    cout << "ID: " << patientID[i] << endl;
    cout << "Name: " << patientName[i] << endl;
    cout << "Age: " << patientAge[i] << endl;

    cout << "Status: "
        << (admitted[i] ? "Admitted" : "Discharged")
        << endl;

    cout << "Doctor: "
        << doctorName[assignedDoctor[i]] << endl;

    cout << "Bed: " << assignedBed[i] + 1 << endl;

    cout << "Bill: Rs. " << patientBill[i] << endl;

    cout << "\nMedicines purchased:\n";

    for (int j = 0; j < MEDICINES; j++)
    {
        if (medicinePurchased[i][j] > 0)
        {
            cout << medicineNames[j] << " x "
                << medicinePurchased[i][j] << endl;
        }
    }
}


// PURCHASE MEDICINE

void purchaseMedicine()
{
    int id = getValidInt("Enter patient ID: ", 1, 999999);

    int i = findPatient(id);

    if (i == -1 || !admitted[i])
    {
        cout << "No active patient found with this ID.\n";
        return;
    }

    displayMedicines();

    int choice = getValidInt(
        "Choose medicine (1-5): ", 1, MEDICINES);

    int medicineIndex = choice - 1;

    int quantity = getValidInt(
        "Enter quantity: ", 1, 100);

    if (quantity > medicineStock[medicineIndex])
    {
        cout << "Insufficient medicine stock.\n";
        return;
    }

    int cost = quantity * medicinePrice[medicineIndex];

    medicineStock[medicineIndex] -= quantity;

    medicinePurchased[i][medicineIndex] += quantity;

    patientBill[i] += cost;

    cout << "Purchase successful.\n";
    cout << "Medicine cost: Rs. " << cost << endl;
    cout << "Updated bill: Rs. "
        << patientBill[i] << endl;
}


// DISCHARGE PATIENT

void dischargePatient()
{
    int id = getValidInt("Enter patient ID: ", 1, 999999);

    int i = findPatient(id);

    if (i == -1 || !admitted[i])
    {
        cout << "Active patient not found.\n";
        return;
    }

    int days = getValidInt(
        "Enter number of admitted days: ", 1, 365);

    int roomBill = days * ROOM_CHARGE;

    int finalBill = patientBill[i]
        + roomBill
        + DOCTOR_FEE;

    cout << "\nFINAL BILL\n";
    cout << "Medicine charges: Rs. "
        << patientBill[i] << endl;

    cout << "Room charges: Rs. "
        << roomBill << endl;

    cout << "Doctor fee: Rs. "
        << DOCTOR_FEE << endl;

    cout << "Total bill: Rs. "
        << finalBill << endl;

    totalRevenue += finalBill;

    patientBill[i] = finalBill;

    // Release bed
    bedOccupied[assignedBed[i]] = false;

    // Update doctor count
    doctorPatients[assignedDoctor[i]]--;

    // Change patient status
    admitted[i] = false;

    dischargedCount++;

    cout << "Patient discharged successfully.\n";
}


// SORT PATIENTS BY EMERGENCY LEVEL

void sortPatients()
{
    for (int pass = 0; pass < patientCount - 1; pass++)
    {
        for (int i = 0; i < patientCount - 1 - pass; i++)
        {
            if (emergencyLevel[i] > emergencyLevel[i + 1])
            {
                // Swap patient ID
                int tempID = patientID[i];
                patientID[i] = patientID[i + 1];
                patientID[i + 1] = tempID;

                // Swap names
                string tempName = patientName[i];
                patientName[i] = patientName[i + 1];
                patientName[i + 1] = tempName;

                // Swap ages
                int tempAge = patientAge[i];
                patientAge[i] = patientAge[i + 1];
                patientAge[i + 1] = tempAge;

                // Swap emergency levels
                int tempLevel = emergencyLevel[i];
                emergencyLevel[i] = emergencyLevel[i + 1];
                emergencyLevel[i + 1] = tempLevel;

                // Swap assigned doctors
                int tempDoctor = assignedDoctor[i];
                assignedDoctor[i] = assignedDoctor[i + 1];
                assignedDoctor[i + 1] = tempDoctor;

                // Swap assigned beds
                int tempBed = assignedBed[i];
                assignedBed[i] = assignedBed[i + 1];
                assignedBed[i + 1] = tempBed;

                // Swap bills
                int tempBill = patientBill[i];
                patientBill[i] = patientBill[i + 1];
                patientBill[i + 1] = tempBill;

                // Swap status
                bool tempStatus = admitted[i];
                admitted[i] = admitted[i + 1];
                admitted[i + 1] = tempStatus;

                // Swap medicine rows
                for (int j = 0; j < MEDICINES; j++)
                {
                    int tempMedicine = medicinePurchased[i][j];

                    medicinePurchased[i][j] =
                        medicinePurchased[i + 1][j];

                    medicinePurchased[i + 1][j] =
                        tempMedicine;
                }
            }
        }
    }

    cout << "Patients sorted by emergency level.\n";
}


// HOSPITAL REPORT

void hospitalReport()
{
    int activePatients = 0;
    int availableBeds = 0;

    int mostBusyDoctor = 0;

    for (int i = 0; i < patientCount; i++)
    {
        if (admitted[i])
            activePatients++;
    }

    for (int i = 0; i < BEDS; i++)
    {
        if (!bedOccupied[i])
            availableBeds++;
    }

    for (int i = 1; i < DOCTORS; i++)
    {
        if (doctorPatients[i] >
            doctorPatients[mostBusyDoctor])
        {
            mostBusyDoctor = i;
        }
    }

    cout << "\nHOSPITAL REPORT\n";

    cout << "Total patient records: "
        << patientCount << endl;

    cout << "Currently admitted: "
        << activePatients << endl;

    cout << "Total discharged: "
        << dischargedCount << endl;

    cout << "Total revenue: Rs. "
        << totalRevenue << endl;

    cout << "Available beds: "
        << availableBeds << "/" << BEDS << endl;

    cout << "Most occupied doctor: "
        << doctorName[mostBusyDoctor] << endl;

    cout << "Current patients: "
        << doctorPatients[mostBusyDoctor] << endl;
}


// MAIN MENU

int main()
{
    int choice;

    do
    {
        cout << "\n========== HOSPITAL MANAGEMENT ==========\n";

        cout << "1. Admit patient\n";
        cout << "2. Display patients\n";
        cout << "3. Search patient\n";
        cout << "4. Discharge patient\n";
        cout << "5. Purchase medicine\n";
        cout << "6. Display medicine inventory\n";
        cout << "7. Sort patients by emergency\n";
        cout << "8. Hospital report\n";
        cout << "9. Display doctors\n";
        cout << "10. Exit\n";

        choice = getValidInt("Enter choice: ", 1, 10);

        switch (choice)
        {
        case 1:
            admitPatient();
            break;

        case 2:
            displayPatients();
            break;

        case 3:
            searchPatient();
            break;

        case 4:
            dischargePatient();
            break;

        case 5:
            purchaseMedicine();
            break;

        case 6:
            displayMedicines();
            break;

        case 7:
            sortPatients();
            break;

        case 8:
            hospitalReport();
            break;

        case 9:
            displayDoctors();
            break;

        case 10:
            cout << "Closing hospital system.\n";
            break;
        }

    } while (choice != 10);

    return 0;
}