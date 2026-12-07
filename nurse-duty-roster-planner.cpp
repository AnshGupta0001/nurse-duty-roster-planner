#include <iostream>
#include <iomanip>
#include <limits>
#include <stdexcept>
#include <string>
using namespace std;

const int DAYS = 7;
const int SHIFTS = 3; // 0 = Morning, 1 = Evening, 2 = Night
const int MAX_NURSES = 30;

string dayNames[DAYS] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
string shiftNames[SHIFTS] = {"Morning", "Evening", "Night"};
char shiftCodes[SHIFTS] = {'M', 'E', 'N'};

class Nurse {
private:
    int id;
    string name;
    int maxNights;
    int schedule[DAYS]; // -1 = OFF, 0 = Morning, 1 = Evening, 2 = Night

public:
    // Default constructor (needed for array of Nurse objects)
    Nurse() {
        this->id = 0;
        this->name = "";
        this->maxNights = 2;
        for (int d = 0; d < DAYS; d++) {
            this->schedule[d] = -1;
        }
    }

    // Parameterized constructor
    Nurse(int id, string name, int maxNights = 2) {
        if (id <= 0) throw runtime_error("Nurse ID must be positive.");
        if (name.empty()) throw runtime_error("Nurse name cannot be empty.");
        if (maxNights < 1 || maxNights > DAYS) throw runtime_error("Max nights must be 1 to 7.");

        this->id = id;
        this->name = name;
        this->maxNights = maxNights;
        for (int d = 0; d < DAYS; d++) {
            this->schedule[d] = -1;
        }
    }

    bool canAssign(int day, int shift, string &reason) const {
        if (day < 0 || day >= DAYS || shift < 0 || shift >= SHIFTS) {
            reason = "Invalid day (0-6) or shift (0-2).";
            return false;
        }
        // Rule 1: Reject two shifts in one day
        if (this->schedule[day] != -1) {
            reason = this->name + " already has a shift on " + dayNames[day] + ".";
            return false;
        }
        // Rule 2: Reject more than maxNights consecutive night shifts
        if (shift == 2) {
            int streak = 1;
            for (int d = day - 1; d >= 0 && this->schedule[d] == 2; d--) streak++;
            for (int d = day + 1; d < DAYS && this->schedule[d] == 2; d++) streak++;
            if (streak > this->maxNights) {
                reason = this->name + " exceeds max " + to_string(this->maxNights) + " consecutive night shifts.";
                return false;
            }
        }
        // Rule 3: Rest-period rule (Morning cannot immediately follow Night)
        if ((shift == 0 && day > 0 && this->schedule[day - 1] == 2) ||
            (shift == 2 && day + 1 < DAYS && this->schedule[day + 1] == 0)) {
            reason = "Rest-period violation: Morning cannot follow Night for " + this->name + ".";
            return false;
        }
        return true;
    }

    // Chainable assign function returning *this
    Nurse& assignShift(int day, int shift) {
        string reason;
        if (!canAssign(day, shift, reason)) {
            throw runtime_error(reason);
        }
        this->schedule[day] = shift;
        return *this;
    }

    int getId() const { return this->id; }
    string getName() const { return this->name; }
    int getShift(int day) const { return this->schedule[day]; }
    int getTotalShifts() const {
        int count = 0;
        for (int d = 0; d < DAYS; d++) {
            if (this->schedule[d] != -1) count++;
        }
        return count;
    }
};

class Shift {
private:
    int minRequired;
    int assignedIds[MAX_NURSES];
    int count;

public:
    Shift() {
        this->minRequired = 1;
        this->count = 0;
    }

    void setup(int minReq) {
        if (minReq < 0 || minReq > MAX_NURSES) throw runtime_error("Invalid minimum nurses count.");
        this->minRequired = minReq;
        this->count = 0;
    }

    Shift& addNurse(int nurseId) {
        if (this->count >= MAX_NURSES) throw runtime_error("Shift capacity full.");
        this->assignedIds[this->count] = nurseId;
        this->count++;
        return *this;
    }

    bool meetsMinimum() const { return this->count >= this->minRequired; }
    int getCount() const { return this->count; }
    int getMinRequired() const { return this->minRequired; }
    int getNurseId(int index) const { return this->assignedIds[index]; }
};

class RosterPlanner {
private:
    Nurse nurses[MAX_NURSES]; // Array of Nurse objects
    int nurseCount;
    Shift grid[DAYS][SHIFTS]; // 7-day x 3-shift grid of Shift objects

    int findNurseIndex(int id) const {
        for (int i = 0; i < this->nurseCount; i++) {
            if (this->nurses[i].getId() == id) return i;
        }
        return -1;
    }

public:
    RosterPlanner(int minMorning = 2, int minEvening = 2, int minNight = 1) {
        this->nurseCount = 0;
        int mins[SHIFTS] = {minMorning, minEvening, minNight};
        for (int d = 0; d < DAYS; d++) {
            for (int s = 0; s < SHIFTS; s++) {
                this->grid[d][s].setup(mins[s]);
            }
        }
    }

    // Chainable addNurse returning *this
    RosterPlanner& addNurse(const Nurse &n) {
        if (this->nurseCount >= MAX_NURSES) throw runtime_error("Maximum nurse limit reached.");
        if (findNurseIndex(n.getId()) != -1) throw runtime_error("Nurse ID already exists.");

        this->nurses[this->nurseCount] = n;
        for (int d = 0; d < DAYS; d++) {
            int s = n.getShift(d);
            if (s != -1) {
                this->grid[d][s].addNurse(n.getId());
            }
        }
        this->nurseCount++;
        return *this;
    }

    // Chainable assignShift returning *this
    RosterPlanner& assignShift(int nurseId, int day, int shift) {
        int idx = findNurseIndex(nurseId);
        if (idx == -1) throw runtime_error("Nurse ID not found.");

        this->nurses[idx].assignShift(day, shift);
        this->grid[day][shift].addNurse(nurseId);
        return *this;
    }

    void autoFillMinimum() {
        if (this->nurseCount == 0) throw runtime_error("No nurses added yet.");
        for (int d = 0; d < DAYS; d++) {
            for (int s = 0; s < SHIFTS; s++) {
                while (!this->grid[d][s].meetsMinimum()) {
                    int bestIdx = -1;
                    int lowestShifts = DAYS + 1;
                    string dummy;

                    for (int i = 0; i < this->nurseCount; i++) {
                        if (this->nurses[i].canAssign(d, s, dummy) &&
                            this->nurses[i].getTotalShifts() < lowestShifts) {
                            lowestShifts = this->nurses[i].getTotalShifts();
                            bestIdx = i;
                        }
                    }

                    if (bestIdx == -1) {
                        throw runtime_error("Cannot meet minimum nurses on " + dayNames[d] + " " + shiftNames[s]);
                    }
                    assignShift(this->nurses[bestIdx].getId(), d, s);
                }
            }
        }
    }

    void verifyMinimumCoverage() const {
        for (int d = 0; d < DAYS; d++) {
            for (int s = 0; s < SHIFTS; s++) {
                if (!this->grid[d][s].meetsMinimum()) {
                    throw runtime_error("Minimum coverage not met on " + dayNames[d] + " " + shiftNames[s]);
                }
            }
        }
    }

    void displayRoster() const {
        cout << "\n=== WEEKLY SHIFT ROSTER (Names [Assigned/Min]) ===\n";
        cout << "----------------------------------------------------------------------------\n";
        cout << "| Day  | Morning              | Evening              | Night                |\n";
        cout << "----------------------------------------------------------------------------\n";

        for (int d = 0; d < DAYS; d++) {
            cout << "| " << left << setw(5) << dayNames[d];
            for (int s = 0; s < SHIFTS; s++) {
                string text = "";
                for (int k = 0; k < this->grid[d][s].getCount(); k++) {
                    if (k > 0) text += ", ";
                    int idx = findNurseIndex(this->grid[d][s].getNurseId(k));
                    text += this->nurses[idx].getName();
                }
                if (text.empty()) text = "(none)";
                text += " [" + to_string(this->grid[d][s].getCount()) + "/" +
                        to_string(this->grid[d][s].getMinRequired()) + "]";
                cout << "| " << setw(21) << text;
            }
            cout << "|\n";
        }
        cout << "----------------------------------------------------------------------------\n";

        cout << "\n=== NURSE SCHEDULE (M = Morning, E = Evening, N = Night, - = OFF) ===\n";
        cout << "----------------------------------------------------------------\n";
        cout << "| ID  | Nurse     | Mon | Tue | Wed | Thu | Fri | Sat | Sun |\n";
        cout << "----------------------------------------------------------------\n";
        for (int i = 0; i < this->nurseCount; i++) {
            cout << "| " << left << setw(4) << this->nurses[i].getId()
                 << "| " << setw(10) << this->nurses[i].getName();
            for (int d = 0; d < DAYS; d++) {
                int s = this->nurses[i].getShift(d);
                string code = (s == -1) ? "-" : string(1, shiftCodes[s]);
                cout << "| " << setw(4) << code;
            }
            cout << "|\n";
        }
        cout << "----------------------------------------------------------------\n";
    }
};

int readInt(string prompt) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x) return x;
        if (cin.eof()) return -1;
        cout << "Invalid input! Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main() {
    cout << "====================================================\n";
    cout << "   HOSPITAL NURSE DUTY ROSTER ROTATION PLANNER\n";
    cout << "====================================================\n";

    int minM = readInt("Min nurses for Morning shift (e.g. 2): ");
    int minE = readInt("Min nurses for Evening shift (e.g. 2): ");
    int minN = readInt("Min nurses for Night shift   (e.g. 1): ");
    if (minM < 0 || minE < 0 || minN < 0) return 0;

    try {
        RosterPlanner planner(minM, minE, minN);

        while (true) {
            cout << "\n--- MENU ---\n"
                 << "1. Add Nurse\n"
                 << "2. Assign Shift to Nurse\n"
                 << "3. Auto-Fill Remaining Shifts\n"
                 << "4. Verify Minimum Coverage\n"
                 << "5. Display Roster Table\n"
                 << "6. Load Sample Nurses (Demo with *this Chaining)\n"
                 << "0. Exit\n";

            int choice = readInt("Enter choice: ");
            if (choice == 0 || choice == -1) {
                cout << "Exiting...\n";
                break;
            }

            try {
                if (choice == 1) {
                    int id = readInt("Nurse ID: ");
                    cout << "Nurse Name: ";
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    string name;
                    getline(cin, name);
                    int maxN = readInt("Max consecutive nights (default 2): ");
                    planner.addNurse(Nurse(id, name, maxN));
                    cout << "[OK] Nurse added.\n";
                } else if (choice == 2) {
                    int id = readInt("Nurse ID: ");
                    int day = readInt("Day (0=Mon, 1=Tue, 2=Wed, 3=Thu, 4=Fri, 5=Sat, 6=Sun): ");
                    int shift = readInt("Shift (0=Morning, 1=Evening, 2=Night): ");
                    planner.assignShift(id, day, shift);
                    cout << "[OK] Shift assigned.\n";
                } else if (choice == 3) {
                    planner.autoFillMinimum();
                    cout << "[OK] Remaining shifts auto-filled.\n";
                } else if (choice == 4) {
                    planner.verifyMinimumCoverage();
                    cout << "[OK] All shifts meet minimum nurse requirements!\n";
                } else if (choice == 5) {
                    planner.displayRoster();
                } else if (choice == 6) {
                    Nurse alice(101, "Alice");
                    alice.assignShift(0, 0).assignShift(1, 1).assignShift(2, 2).assignShift(3, 2);
                    planner.addNurse(alice)
                           .addNurse(Nurse(102, "Bob")).addNurse(Nurse(103, "Clara"))
                           .addNurse(Nurse(104, "David")).addNurse(Nurse(105, "Elena"))
                           .addNurse(Nurse(106, "Farah")).addNurse(Nurse(107, "Grace"))
                           .addNurse(Nurse(108, "Hassan"));
                    cout << "[OK] 8 sample nurses loaded using *this chaining.\n";
                } else {
                    cout << "Invalid choice! Enter 0 to 6.\n";
                }
            } catch (const exception &e) {
                cout << "[REJECTED / ERROR] " << e.what() << "\n";
            }
        }
    } catch (const exception &e) {
        cout << "[FATAL ERROR] " << e.what() << "\n";
        return 1;
    }

    return 0;
}