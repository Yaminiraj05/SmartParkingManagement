#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <ctime>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <cctype>
using namespace std;

class ParkingSlot {
public:
    int id;
    string type, status, vehicleNumber, owner;
    time_t entryTime;
    int bookedHours;

    ParkingSlot(int i = 0, string t = "Regular")
        : id(i), type(t), status("Available"),
          vehicleNumber(""), owner(""), entryTime(0), bookedHours(0) {}
};

class SmartParking {
private:
    vector<ParkingSlot> slots;
    const string FILE_NAME = "parking_data.txt";
    const double HOURLY_RATE = 30.0;
    const string ADMIN_PASSWORD = "1234";

    void clearInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int getInt(const string& message) {
        int value;
        while (true) {
            cout << message;
            if (cin >> value) {
                clearInput();
                return value;
            }
            cout << "Invalid input! Enter a number.\n";
            clearInput();
        }
    }

    static string upper(string value) {
        transform(value.begin(), value.end(), value.begin(),
                  [](unsigned char c) { return static_cast<char>(toupper(c)); });
        return value;
    }

    void saveData() {
        ofstream file(FILE_NAME);
        if (!file) {
            cout << "Warning: Could not save parking data.\n";
            return;
        }

        for (const auto& s : slots) {
            file << s.id << '|'
                 << s.type << '|'
                 << s.status << '|'
                 << s.vehicleNumber << '|'
                 << s.owner << '|'
                 << s.entryTime << '|'
                 << s.bookedHours << '\n';
        }
    }

    void loadData() {
        ifstream file(FILE_NAME);
        if (!file) return;

        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;

            vector<string> fields;
            size_t start = 0, pos;
            while ((pos = line.find('|', start)) != string::npos) {
                fields.push_back(line.substr(start, pos - start));
                start = pos + 1;
            }
            fields.push_back(line.substr(start));

            if (fields.size() != 7) continue;

            try {
                int id = stoi(fields[0]);
                ParkingSlot* slot = findSlot(id);
                if (!slot) continue;

                slot->type = fields[1];
                slot->status = fields[2];
                slot->vehicleNumber = fields[3];
                slot->owner = fields[4];
                slot->entryTime = static_cast<time_t>(stoll(fields[5]));
                slot->bookedHours = stoi(fields[6]);
            } catch (...) {
                // Ignore malformed records.
            }
        }
    }

    ParkingSlot* findSlot(int id) {
        for (auto& s : slots)
            if (s.id == id) return &s;
        return nullptr;
    }

    void displaySlots() const {
        cout << "\n========== PARKING SLOT STATUS ==========\n";
        cout << left << setw(8) << "Slot"
             << setw(15) << "Type"
             << setw(15) << "Status" << "Vehicle\n";
        for (const auto& s : slots) {
            cout << left << setw(8) << s.id
                 << setw(15) << s.type
                 << setw(15) << s.status
                 << (s.vehicleNumber.empty() ? "-" : s.vehicleNumber)
                 << '\n';
        }
    }

    void notify(const string& message) const {
        cout << "\n[NOTIFICATION] " << message << '\n';
    }

    void navigate(int slotID) const {
        cout << "\nSMART NAVIGATION\n"
             << "Main Gate -> Parking Zone -> Slot " << slotID << '\n';
    }

    bool vehicleHasActiveRecord(const string& plate) const {
        for (const auto& s : slots)
            if (s.vehicleNumber == plate && s.status != "Available")
                return true;
        return false;
    }

public:
    SmartParking() {
        for (int i = 1; i <= 8; ++i)
            slots.emplace_back(i, "Regular");
        for (int i = 9; i <= 10; ++i)
            slots.emplace_back(i, "EV");
        for (int i = 11; i <= 12; ++i)
            slots.emplace_back(i, "Emergency");
        loadData();
    }

    void showAvailability() const {
        displaySlots();
        int available = 0, booked = 0, occupied = 0;
        for (const auto& s : slots) {
            if (s.status == "Available") ++available;
            else if (s.status == "Booked") ++booked;
            else if (s.status == "Occupied") ++occupied;
        }
        cout << "\nAvailable: " << available
             << "\nBooked: " << booked
             << "\nOccupied: " << occupied << '\n';
    }

    void bookSlot() {
        displaySlots();

        string name, plate;
        cout << "\nEnter your name: ";
        getline(cin, name);
        cout << "Enter vehicle number: ";
        getline(cin, plate);
        plate = upper(plate);

        if (name.empty() || plate.empty()) {
            cout << "Name and vehicle number cannot be empty.\n";
            return;
        }
        if (vehicleHasActiveRecord(plate)) {
            cout << "This vehicle already has an active booking or parking record.\n";
            return;
        }

        int hours = getInt("Enter booking duration (1-24 hours): ");
        if (hours < 1 || hours > 24) {
            cout << "Booking duration must be between 1 and 24 hours.\n";
            return;
        }

        int id = getInt("Select slot number: ");
        ParkingSlot* s = findSlot(id);
        if (!s || s->status != "Available") {
            cout << "Slot is unavailable or invalid.\n";
            return;
        }
        if (s->type == "Emergency") {
            cout << "Emergency slots are reserved for emergency vehicles.\n";
            return;
        }

        s->status = "Booked";
        s->vehicleNumber = plate;
        s->owner = name;
        s->bookedHours = hours;
        saveData();

        cout << "\nBooking successful!\n"
             << "Booking ID: " << id
             << "\nVehicle: " << plate
             << "\nEstimated base charge: Rs. " << hours * HOURLY_RATE << '\n';
        navigate(id);
        notify("Your parking slot has been booked.");
    }

    void vehicleEntry() {
        int id = getInt("Enter parking slot number: ");
        ParkingSlot* s = findSlot(id);
        if (!s) {
            cout << "Invalid slot.\n";
            return;
        }
        if (s->status == "Occupied") {
            cout << "Slot is already occupied.\n";
            return;
        }
        if (s->status == "Available" && s->type == "Emergency") {
            cout << "This slot is reserved for emergency vehicles.\n";
            return;
        }

        string plate;
        cout << "Enter detected vehicle number: ";
        getline(cin, plate);
        plate = upper(plate);
        if (plate.empty()) {
            cout << "Invalid vehicle number.\n";
            return;
        }

        if (s->status == "Booked" && s->vehicleNumber != plate) {
            cout << "\nWRONG PARKING DETECTED!\n"
                 << "Booked vehicle: " << s->vehicleNumber
                 << "\nDetected vehicle: " << plate << '\n';
            notify("Unauthorized vehicle detected. Entry rejected.");
            return;
        }

        if (s->status == "Available") {
            if (vehicleHasActiveRecord(plate)) {
                cout << "This vehicle already has an active parking record.\n";
                return;
            }
            s->vehicleNumber = plate;
            s->owner = "Walk-in Customer";
            s->bookedHours = 0;
        }

        s->status = "Occupied";
        s->entryTime = time(nullptr);
        saveData();

        cout << "\nVehicle entry successful.\n"
             << "Gate opened (simulation).\n"
             << "Sensor detected vehicle: " << plate << '\n';
        notify("Vehicle entered parking successfully.");
    }

    void vehicleExit() {
        string plate;
        cout << "Enter vehicle number: ";
        getline(cin, plate);
        plate = upper(plate);

        ParkingSlot* s = nullptr;
        for (auto& x : slots) {
            if (x.status == "Occupied" && x.vehicleNumber == plate) {
                s = &x;
                break;
            }
        }
        if (!s) {
            cout << "No occupied parking record found.\n";
            return;
        }

        time_t now = time(nullptr);
        double minutes = difftime(now, s->entryTime) / 60.0;
        int hours = max(1, static_cast<int>((minutes + 59.0) / 60.0));
        double amount = hours * HOURLY_RATE;

        cout << "\n========== PARKING BILL ==========\n"
             << "Vehicle Number: " << plate
             << "\nSlot Number: " << s->id
             << "\nParking Duration: " << fixed << setprecision(1)
             << minutes << " minutes"
             << "\nChargeable Hours: " << hours
             << "\nRate per Hour: Rs. " << HOURLY_RATE
             << "\nTotal Amount: Rs. " << amount << '\n';

        if (s->bookedHours > 0 && hours > s->bookedHours) {
            cout << "OVERSTAY ALERT! Booking duration exceeded.\n";
            notify("Overstay detected.");
        }

        cout << "\nSelect Payment Method:\n"
             << "1. UPI\n2. Debit/Credit Card\n3. Cash\n";
        int choice = getInt("Enter choice: ");
        if (choice < 1 || choice > 3) {
            cout << "Invalid payment method. Exit cancelled.\n";
            return;
        }

        if (choice == 1) cout << "UPI payment simulated.\n";
        else if (choice == 2) cout << "Card payment simulated.\n";
        else cout << "Cash payment recorded.\n";

        cout << "Payment of Rs. " << amount
             << " successful (simulation).\n"
             << "Gate opened (simulation). Vehicle exited.\n";

        s->status = "Available";
        s->vehicleNumber.clear();
        s->owner.clear();
        s->entryTime = 0;
        s->bookedHours = 0;
        saveData();
        notify("Parking slot is now available.");
    }

    void smartNavigation() const {
        int id = const_cast<SmartParking*>(this)->getInt("Enter your booked slot number: ");
        const ParkingSlot* s = nullptr;
        for (const auto& slot : slots)
            if (slot.id == id) s = &slot;

        if (!s || (s->status != "Booked" && s->status != "Occupied")) {
            cout << "No active booking found for this slot.\n";
            return;
        }
        navigate(id);
    }

    void nearestParkingFinder() const {
        cout << "\n===== SAMPLE NEAREST PARKING LOCATIONS =====\n"
             << "1. City Centre Parking - 0.5 km\n"
             << "2. Railway Station Parking - 1.2 km\n"
             << "3. Shopping Mall Parking - 2.0 km\n"
             << "4. Airport Parking - 4.5 km\n"
             << "\nThese are demonstration locations, not live GPS results.\n";
    }

    void adminDashboard() {
        string password;
        cout << "Enter Admin Password: ";
        getline(cin, password);
        if (password != ADMIN_PASSWORD) {
            cout << "Incorrect password.\n";
            return;
        }

        int choice;
        do {
            cout << "\n========== ADMIN DASHBOARD ==========\n"
                 << "1. View All Parking Slots\n"
                 << "2. View Parking Statistics\n"
                 << "3. View Occupied Vehicles\n"
                 << "4. Emergency Slot Status\n"
                 << "5. EV Charging Slot Status\n"
                 << "6. Wrong Parking Information\n"
                 << "7. Check Overstay Vehicles\n"
                 << "8. Logout\n";

            choice = getInt("Enter choice: ");
            switch (choice) {
            case 1:
                displaySlots();
                break;
            case 2: {
                int available = 0, booked = 0, occupied = 0;
                for (const auto& s : slots) {
                    if (s.status == "Available") ++available;
                    else if (s.status == "Booked") ++booked;
                    else if (s.status == "Occupied") ++occupied;
                }
                cout << "\nTotal Slots: " << slots.size()
                     << "\nAvailable: " << available
                     << "\nBooked: " << booked
                     << "\nOccupied: " << occupied << '\n';
                break;
            }
            case 3:
                for (const auto& s : slots)
                    if (s.status == "Occupied")
                        cout << "Slot " << s.id << " | Vehicle: "
                             << s.vehicleNumber << " | Owner: " << s.owner << '\n';
                break;
            case 4:
            case 5: {
                string type = (choice == 4) ? "Emergency" : "EV";
                for (const auto& s : slots)
                    if (s.type == type)
                        cout << "Slot " << s.id << " : " << s.status << '\n';
                break;
            }
            case 6:
                cout << "Unauthorized vehicles are rejected during vehicle entry.\n";
                break;
            case 7: {
                time_t now = time(nullptr);
                bool found = false;
                for (const auto& s : slots) {
                    if (s.status == "Occupied" && s.bookedHours > 0) {
                        double elapsed = difftime(now, s.entryTime) / 3600.0;
                        if (elapsed > s.bookedHours) {
                            cout << "OVERSTAY: Slot " << s.id
                                 << " | " << s.vehicleNumber << '\n';
                            found = true;
                        }
                    }
                }
                if (!found) cout << "No overstaying vehicles detected.\n";
                break;
            }
            case 8:
                cout << "Admin logged out.\n";
                break;
            default:
                cout << "Invalid choice.\n";
            }
        } while (choice != 8);
    }

    void run() {
        int choice;
        do {
            cout << "\n========================================\n"
                 << "       SMART PARKING MANAGEMENT\n"
                 << "========================================\n"
                 << "1. Real-Time Parking Availability\n"
                 << "2. Book Parking Slot\n"
                 << "3. Vehicle Entry / Sensor Detection\n"
                 << "4. Vehicle Exit / Digital Payment\n"
                 << "5. Smart Navigation\n"
                 << "6. Nearest Parking Finder\n"
                 << "7. Admin Dashboard\n"
                 << "8. Exit Application\n"
                 << "========================================\n";

            choice = getInt("Enter your choice: ");
            switch (choice) {
            case 1: showAvailability(); break;
            case 2: bookSlot(); break;
            case 3: vehicleEntry(); break;
            case 4: vehicleExit(); break;
            case 5: smartNavigation(); break;
            case 6: nearestParkingFinder(); break;
            case 7: adminDashboard(); break;
            case 8:
                saveData();
                cout << "Thank you for using Smart Parking!\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
            }
        } while (choice != 8);
    }
};

int main() {
    SmartParking parking;
    parking.run();
    return 0;
}
