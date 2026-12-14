#include <iostream>
#include <string>

using namespace std;

// Overloaded functions (Week 8)
double calculateBill(double fee, int days, double roomRate, double medicine);
double calculateBill(double fee, int days, double roomRate, double medicine, double discount);

// Recursive function (Week 8)
int countDaysRecursive(int days);

// Functions using pass-by-value and pass-by-reference (Week 7)
void drawLine(char ch, int count);
void checkAvailability(int beds, bool d1Free, bool d2Free, bool d3Free);
void addPatient(int& beds, bool& d1Free, bool& d2Free, bool& d3Free,
    string& lastPatientName, string& lastPatientDoctor, double& lastPatientBill);
void dischargePatient(int& beds, bool& d1Free, bool& d2Free, bool& d3Free,
    string& lastDischargeSummary);

int main() {
    int availableBeds = 10;
    bool d1Free = true; // Dr. Ayesha (General) - 1500
    bool d2Free = true; // Dr. Bilal (Heart) - 3000
    bool d3Free = true; // Dr. Sana (Bones) - 2500

    string lastPatientName = "None";
    string lastPatientDoctor = "None";
    double lastPatientBill = 0.0;
    string lastDischargeSummary = "No patient discharged yet.";

    int choice;

    do {
        drawLine('=', 48);
        cout << "    HOSPITAL PATIENT MANAGEMENT SYSTEM\n";
        drawLine('-', 48);
        cout << "1. Check Doctor & Bed Availability\n";
        cout << "2. Add Patient, Assign Doctor & Calculate Cost\n";
        cout << "3. View Last Saved Patient Record\n";
        cout << "4. Discharge Patient & Discharge Summary\n";
        cout << "5. Exit\n";
        drawLine('=', 48);
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            checkAvailability(availableBeds, d1Free, d2Free, d3Free);
        }
        else if (choice == 2) {
            addPatient(availableBeds, d1Free, d2Free, d3Free,
                lastPatientName, lastPatientDoctor, lastPatientBill);
        }
        else if (choice == 3) {
            drawLine('*', 48);
            cout << "PATIENT HISTORY SUMMARY\n";
            cout << "Patient Name   : " << lastPatientName << endl;
            cout << "Assigned Doctor: " << lastPatientDoctor << endl;
            cout << "Estimated Bill : Rs. " << lastPatientBill << endl;
            cout << "Discharge Note : " << lastDischargeSummary << endl;
            drawLine('*', 48);
        }
        else if (choice == 4) {
            dischargePatient(availableBeds, d1Free, d2Free, d3Free, lastDischargeSummary);
        }
        else if (choice == 5) {
            cout << "Program closed.\n";
        }
        else {
            cout << "Wrong choice! Try again.\n";
        }

    } while (choice != 5);

    return 0;
}

// Nested for loop for pattern/border (Week 6)
void drawLine(char ch, int count) {
    for (int i = 0; i < 1; i++) {
        for (int j = 0; j < count; j++) {
            cout << ch;
        }
        cout << endl;
    }
}

void checkAvailability(int beds, bool d1Free, bool d2Free, bool d3Free) {
    cout << "\nAvailable Beds: " << beds << endl;
    cout << "1. Dr. Ayesha (General, Fee 1500): " << (d1Free ? "Available" : "Busy") << endl;
    cout << "2. Dr. Bilal  (Heart, Fee 3000)  : " << (d2Free ? "Available" : "Busy") << endl;
    cout << "3. Dr. Sana   (Bones, Fee 2500)  : " << (d3Free ? "Available" : "Busy") << endl;
}

// Overloaded function without discount
double calculateBill(double fee, int days, double roomRate, double medicine) {
    return fee + (days * roomRate) + medicine;
}

// Overloaded function with discount
double calculateBill(double fee, int days, double roomRate, double medicine, double discount) {
    double total = fee + (days * roomRate) + medicine;
    return total - (total * discount / 100.0);
}

// Recursive function with base case
int countDaysRecursive(int days) {
    if (days <= 0) {
        return 0;
    }
    return 1 + countDaysRecursive(days - 1);
}

void addPatient(int& beds, bool& d1Free, bool& d2Free, bool& d3Free,
    string& lastPatientName, string& lastPatientDoctor, double& lastPatientBill) {
    if (beds <= 0) {
        cout << "No beds available!\n";
        return;
    }

    int id, age, docChoice, days;
    string name, condition;
    double roomRate = 0.0, medicine = 0.0, fee = 0.0;

    cout << "\nEnter Patient ID: ";
    cin >> id;
    cin.ignore();

    cout << "Enter Patient Name: ";
    getline(cin, name);

    cout << "Enter Age: ";
    cin >> age;
    cin.ignore();

    cout << "Enter Medical Condition: ";
    getline(cin, condition);

    checkAvailability(beds, d1Free, d2Free, d3Free);
    cout << "Choose Doctor (1, 2, or 3): ";
    cin >> docChoice;

    // Nested if-else (Week 4)
    if (docChoice == 1) {
        if (d1Free) {
            d1Free = false;
            fee = 1500.0;
            lastPatientDoctor = "Dr. Ayesha";
        }
        else {
            cout << "Dr. Ayesha is busy!\n";
            return;
        }
    }
    else if (docChoice == 2) {
        if (d2Free) {
            d2Free = false;
            fee = 3000.0;
            lastPatientDoctor = "Dr. Bilal";
        }
        else {
            cout << "Dr. Bilal is busy!\n";
            return;
        }
    }
    else if (docChoice == 3) {
        if (d3Free) {
            d3Free = false;
            fee = 2500.0;
            lastPatientDoctor = "Dr. Sana";
        }
        else {
            cout << "Dr. Sana is busy!\n";
            return;
        }
    }
    else {
        cout << "Invalid doctor selection!\n";
        return;
    }

    cout << "Enter Stay Days: ";
    cin >> days;

    if (days <= 3) {
        roomRate = 2000.0;
    }
    else if (days <= 7) {
        roomRate = 1800.0;
    }
    else {
        roomRate = 1500.0;
    }

    cout << "Enter Medicine Cost: ";
    cin >> medicine;

    char discChoice;
    cout << "Any discount? (y/n): ";
    cin >> discChoice;

    double bill;
    if (discChoice == 'y' || discChoice == 'Y') {
        double disc;
        cout << "Enter discount %: ";
        cin >> disc;
        bill = calculateBill(fee, days, roomRate, medicine, disc);
    }
    else {
        bill = calculateBill(fee, days, roomRate, medicine);
    }

    beds--;
    lastPatientName = name;
    lastPatientBill = bill;

    cout << "Patient added! Total days counted recursively: " << countDaysRecursive(days) << endl;
    cout << "Estimated Cost: Rs. " << bill << endl;
}

void dischargePatient(int& beds, bool& d1Free, bool& d2Free, bool& d3Free,
    string& lastDischargeSummary) {
    int docChoice, days;
    string name, summary;
    double roomRate, medicine, fee = 0.0;

    cout << "\n--- Discharge Patient ---\n";
    cout << "Enter Patient Name: ";
    cin.ignore();
    getline(cin, name);

    cout << "Enter Doctor ID (1=Ayesha, 2=Bilal, 3=Sana): ";
    cin >> docChoice;

    if (docChoice == 1) {
        fee = 1500.0;
        d1Free = true;
    }
    else if (docChoice == 2) {
        fee = 3000.0;
        d2Free = true;
    }
    else if (docChoice == 3) {
        fee = 2500.0;
        d3Free = true;
    }
    else {
        cout << "Invalid doctor ID!\n";
        return;
    }

    cout << "Enter Actual Days Stayed: ";
    cin >> days;
    cout << "Enter Room Rate per Day: ";
    cin >> roomRate;
    cout << "Enter Final Medicine Cost: ";
    cin >> medicine;
    cin.ignore();

    cout << "Enter Discharge Summary: ";
    getline(cin, summary);

    double finalBill = calculateBill(fee, days, roomRate, medicine);

    if (beds < 10) {
        beds++;
    }

    lastDischargeSummary = name + " -> " + summary;

    drawLine('=', 48);
    cout << "DISCHARGE SUMMARY FOR " << name << endl;
    cout << "Days Stayed : " << days << endl;
    cout << "Final Bill  : Rs. " << finalBill << endl;
    cout << "Summary     : " << summary << endl;
    drawLine('=', 48);
}