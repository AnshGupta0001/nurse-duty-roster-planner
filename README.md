# Nurse Duty Roster Rotation Planner (C++ OOP Project)

A **Hospital Management** backend system written in C++ using Object-Oriented Programming (OOP) to plan, validate, and display a **7-day weekly duty roster** for nurses across **Morning**, **Evening**, and **Night** shifts.

---

## Problem Statement & Rules

1. **7-Day Shift Grid & Nurse Storage using Arrays:**
   - Stores nurses in an array of `Nurse` objects (`Nurse nurses[MAX_NURSES]`).
   - Stores the weekly schedule in a 2D array of `Shift` objects (`Shift grid[DAYS][SHIFTS]` for `7 days × 3 shifts`).
2. **Chainable Assignments (`*this` Pointer):**
   - `Nurse::assignShift(day, shift)` returns `Nurse&` (`*this`) so multiple shifts can be assigned to a nurse in one chained statement.
   - `RosterPlanner::addNurse(...)` and `RosterPlanner::assignShift(...)` return `RosterPlanner&` (`*this`).
3. **Rest-Period & Daily Rule Enforcement (Exception Handling):**
   - **No Two Shifts in One Day:** Rejects assigning a second shift on the same day.
   - **Consecutive Night Shift Limit:** Rejects assigning more than `maxNights` (default `2`) consecutive night shifts.
   - **Turnaround Rest Period:** Rejects assigning a `Morning` shift immediately after a `Night` shift.
4. **Minimum Shift Coverage:**
   - Ensures each shift meets its minimum required nurse count (`verifyMinimumCoverage()` & `autoFillMinimum()`).
5. **Tabular Output:**
   - Displays both a **Weekly Shift Roster Table** (`[Assigned/Min]`) and a **Nurse-Wise Weekly Schedule Table** (`M`, `E`, `N`, `-`).

---

## OOP Concepts Used

| Concept | Where It Is Used |
| --- | --- |
| **Classes & Objects** | `Nurse`, `Shift`, `RosterPlanner` |
| **Constructors** | Default & parameterized constructors in `Nurse`, `Shift`, and `RosterPlanner` |
| **Array of Objects** | `Nurse nurses[MAX_NURSES]` and `Shift grid[7][3]` |
| **`this` Pointer** | Accessing members (`this->...`) and returning `*this` for method chaining |
| **Exception Handling** | `try`, `throw runtime_error(...)`, and `catch (const exception &e)` |

---

## How to Compile & Run

### Using `g++` / `clang++` in Terminal or VS Code

```bash
g++ -std=c++17 nurse_roster_system.cpp -o nurse_roster_system
./nurse_roster_system
```

*(On macOS, `clang++ -std=c++17 nurse_roster_system.cpp -o nurse_roster_system && ./nurse_roster_system` also works.)*

---

## How to Use the System (Interactive Menu)

1. **Startup:** Enter minimum required nurses for **Morning**, **Evening**, and **Night** shifts (e.g., `2`, `2`, `1`).
2. **Menu Options:**
   - `1. Add Nurse` — Enter Nurse ID, Name, and max consecutive nights (default `2`).
   - `2. Assign Shift to Nurse` — Enter Nurse ID, Day (`0=Mon` to `6=Sun`), and Shift (`0=Morning`, `1=Evening`, `2=Night`). Invalid rules throw an exception and are rejected.
   - `3. Auto-Fill Remaining Shifts` — Automatically assigns eligible nurses to meet minimum shift counts while obeying rest rules.
   - `4. Verify Minimum Coverage` — Checks that all 21 weekly shifts meet minimum required nurses.
   - `5. Display Roster Table` — Prints the formatted weekly shift table and nurse-wise schedule.
   - `6. Load Sample Nurses` — Loads 8 sample nurses (demonstrating `*this` chaining) for quick testing.
   - `0. Exit` — Exits the program.

---

## Example Chaining (`*this`)

```cpp
Nurse alice(101, "Alice");
alice.assignShift(0, 0)  // Mon Morning
     .assignShift(1, 1)  // Tue Evening
     .assignShift(2, 2)  // Wed Night
     .assignShift(3, 2); // Thu Night
```

---

## Project Files

- `nurse_roster_system.cpp` — Simple, standalone interactive C++ file (recommended for VS Code).
- `README.md` — Project documentation.
