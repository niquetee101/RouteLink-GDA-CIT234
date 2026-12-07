/*
 * RouteLink GDA - CIT234 Final Project
 * Student: Tenique Phillip
 * Student ID: AI2025018623
 *
 * Data Structures:
 * 1. Doubly Linked List - stores bus route stops.
 * 2. Queue - manages buses waiting at the terminal.
 *
 * Algorithms:
 * 1. Linear Search - searches for a bus stop.
 * 2. Insertion Sort - arranges stops alphabetically.
 * 3. Selection Sort - compares another sorting method.
 *
 * Interface update:
 * Added a blue-themed console layout, clearer menu sections,
 * status information, and formatted output messages.
 */

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>
#include <iomanip>
#include <stdexcept>
#include <cstdlib>

using namespace std;

// ANSI colour codes. These work in the VS Code integrated terminal.
namespace UI {
    const string RESET      = "\033[0m";
    const string BOLD       = "\033[1m";

    // RouteLink GDA uses a blue-only colour theme.
    const string NAVY       = "\033[38;5;17m";
    const string DARK_BLUE  = "\033[38;5;25m";
    const string BLUE       = "\033[34m";
    const string SKY_BLUE   = "\033[38;5;39m";
    const string LIGHT_BLUE = "\033[38;5;117m";
    const string PALE_BLUE  = "\033[38;5;153m";
    const string WHITE_BLUE = "\033[38;5;159m";
    const string GREY_BLUE  = "\033[38;5;60m";
}

// Displays a consistent divider throughout the application.
void printDivider() {
    cout << UI::GREY_BLUE
         << "------------------------------------------------------------"
         << UI::RESET << "\n";
}

// Displays a success message.
void showSuccess(const string& message) {
    cout << UI::LIGHT_BLUE << "[SUCCESS] " << message
         << UI::RESET << "\n";
}

// Displays an error message.
void showError(const string& message) {
    cout << UI::DARK_BLUE << "[NOTICE] " << message
         << UI::RESET << "\n";
}

// Pauses so the user can read the result before returning to the menu.
void pauseScreen() {
    cout << "\n" << UI::GREY_BLUE
         << "Press Enter to return to the main menu..."
         << UI::RESET;
    string pauseInput;
    getline(cin, pauseInput);
}

// Represents one stop in the doubly linked list.
struct Stop {
    string name;
    Stop* prev;
    Stop* next;

    Stop(string stopName) {
        name = stopName;
        prev = NULL;
        next = NULL;
    }
};

// Represents one bus in the queue.
struct Bus {
    string plate;
    Bus* next;

    Bus(string busPlate) {
        plate = busPlate;
        next = NULL;
    }
};

// Counts the stops so the dashboard can display the route size.
int countStops(Stop* head) {
    int count = 0;
    Stop* curr = head;

    while (curr != NULL) {
        count++;
        curr = curr->next;
    }

    return count;
}

// Counts the buses currently waiting in the queue.
int countBuses(Bus* front) {
    int count = 0;
    Bus* curr = front;

    while (curr != NULL) {
        count++;
        curr = curr->next;
    }

    return count;
}

// Displays the application title and a small status dashboard.
void showHeader(Stop* head, Bus* front, Stop* currentStop) {
    cout << "\n";
    cout << UI::SKY_BLUE << UI::BOLD;
    cout << "============================================================\n";
    cout << "                       ROUTELINK GDA                       \n";
    cout << "              GRENADA BUS INFORMATION SYSTEM               \n";
    cout << "============================================================\n";
    cout << UI::RESET;

    cout << UI::WHITE_BLUE << "  ROUTE STATUS  " << UI::RESET << "\n";
    cout << UI::LIGHT_BLUE << "[READY]" << UI::RESET << "\n";

    cout << UI::BLUE << "  Stops: " << UI::RESET
         << countStops(head) << "     ";

    cout << UI::BLUE << "Buses waiting: " << UI::RESET
         << countBuses(front) << "\n";

    cout << UI::BLUE << "  Current stop: " << UI::RESET;

    if (currentStop != NULL) {
        cout << UI::PALE_BLUE << currentStop->name << UI::RESET << "\n";
    } else {
        cout << UI::GREY_BLUE << "None" << UI::RESET << "\n";
    }

    printDivider();
}

// Displays all stops from the beginning to the end.
void showStops(Stop* head) {
    cout << "\n" << UI::SKY_BLUE << UI::BOLD
         << "                 ROUTE STOP DIRECTORY\n"
         << UI::RESET;
    printDivider();

    if (head == NULL) {
        showError("There are no stops on this route.");
        return;
    }

    int num = 1;
    Stop* curr = head;

    while (curr != NULL) {
        cout << UI::PALE_BLUE << setw(2) << num << ". "
             << UI::RESET << UI::WHITE_BLUE << curr->name
             << UI::RESET << "\n";

        curr = curr->next;
        num++;
    }

    printDivider();
    cout << UI::GREY_BLUE << "Total stops: " << num - 1
         << UI::RESET << "\n";
}

// Adds a new stop to the end of the linked list.
void addStop(Stop*& head, Stop*& tail, string name) {
    if (name.empty()) {
        showError("Stop name cannot be empty.");
        return;
    }

    Stop* newStop = new Stop(name);

    if (head == NULL) {
        head = newStop;
        tail = newStop;
    } else {
        tail->next = newStop;
        newStop->prev = tail;
        tail = newStop;
    }

    showSuccess("Added stop: " + name);
}

// Removes a stop using its name.
void removeStop(Stop*& head, Stop*& tail,
                Stop*& currentStop, string name) {
    Stop* curr = head;

    // Find the stop that matches the entered name.
    while (curr != NULL && curr->name != name) {
        curr = curr->next;
    }

    if (curr == NULL) {
        showError("Stop '" + name + "' was not found.");
        return;
    }

    // If the removed stop is the current stop,
    // move the current position to a neighbouring stop.
    if (currentStop == curr) {
        if (curr->next != NULL) {
            currentStop = curr->next;
        } else {
            currentStop = curr->prev;
        }
    }

    // Update the previous node or move the head.
    if (curr->prev != NULL) {
        curr->prev->next = curr->next;
    } else {
        head = curr->next;
    }

    // Update the next node or move the tail.
    if (curr->next != NULL) {
        curr->next->prev = curr->prev;
    } else {
        tail = curr->prev;
    }

    string removedName = curr->name;
    delete curr;

    // If the list is now empty, reset all pointers.
    if (head == NULL) {
        tail = NULL;
        currentStop = NULL;
    }

    showSuccess("Removed stop: " + removedName);
}

// Searches for a stop using Linear Search.
void searchStop(Stop* head, string target) {
    Stop* curr = head;
    int pos = 1;

    while (curr != NULL) {
        if (curr->name == target) {
            cout << UI::LIGHT_BLUE << "[FOUND] " << UI::RESET
                 << UI::WHITE_BLUE << target << UI::RESET
                 << " is stop number "
                 << UI::PALE_BLUE << pos << UI::RESET << ".\n";
            return;
        }

        curr = curr->next;
        pos++;
    }

    showError("Could not find '" + target + "' on this route.");
}

// Adds a bus to the back of the queue (Enqueue).
void busArrives(Bus*& front, Bus*& rear, string plate) {
    if (plate.empty()) {
        showError("Bus plate cannot be empty.");
        return;
    }

    Bus* newBus = new Bus(plate);

    if (rear == NULL) {
        front = newBus;
        rear = newBus;
    } else {
        rear->next = newBus;
        rear = newBus;
    }

    showSuccess("Bus " + plate + " joined the back of the queue.");
}

// Removes the bus at the front of the queue (Dequeue).
void busLeaves(Bus*& front, Bus*& rear) {
    if (front == NULL) {
        showError("No buses are waiting at the terminal.");
        return;
    }

    Bus* leavingBus = front;
    string leavingPlate = leavingBus->plate;

    front = front->next;

    if (front == NULL) {
        rear = NULL;
    }

    delete leavingBus;

    showSuccess("Bus " + leavingPlate + " has departed.");
}

// Displays all buses currently waiting.
void showBuses(Bus* front) {
    cout << "\n" << UI::SKY_BLUE << UI::BOLD
         << "                  TERMINAL BUS QUEUE\n"
         << UI::RESET;
    printDivider();

    if (front == NULL) {
        showError("No buses are currently waiting.");
        return;
    }

    int pos = 1;
    Bus* curr = front;

    while (curr != NULL) {
        cout << UI::PALE_BLUE << setw(2) << pos << ". "
             << UI::RESET << "Bus "
             << UI::WHITE_BLUE << curr->plate << UI::RESET;

        if (pos == 1) {
            cout << "  " << UI::LIGHT_BLUE << "<-- NEXT TO DEPART"
                 << UI::RESET;
        }

        cout << "\n";
        curr = curr->next;
        pos++;
    }

    printDivider();
    cout << UI::GREY_BLUE << "Buses in queue: " << pos - 1
         << UI::RESET << "\n";
}

// Insertion Sort arranges stop names alphabetically.
void insertionSort(vector<string> names) {
    int comparisons = 0;
    int shifts = 0;

    for (int i = 1; i < (int)names.size(); i++) {
        string current = names[i];
        int j = i - 1;

        while (j >= 0) {
            comparisons++;

            if (names[j] > current) {
                names[j + 1] = names[j];
                shifts++;
                j--;
            } else {
                break;
            }
        }

        names[j + 1] = current;
    }

    cout << "\n" << UI::SKY_BLUE << UI::BOLD
         << "              INSERTION SORT - A TO Z\n"
         << UI::RESET;
    printDivider();

    if (names.empty()) {
        showError("There are no stops to sort.");
    }

    for (int i = 0; i < (int)names.size(); i++) {
        cout << UI::PALE_BLUE << setw(2) << i + 1 << ". "
             << UI::RESET << names[i] << "\n";
    }

    printDivider();
    cout << UI::BLUE << "Comparisons: " << UI::RESET
         << comparisons << "\n";
    cout << UI::BLUE << "Shifts: " << UI::RESET
         << shifts << "\n";
}

// Selection Sort finds the smallest name in each round.
void selectionSort(vector<string> names) {
    int comparisons = 0;
    int swaps = 0;

    for (int i = 0; i < (int)names.size() - 1; i++) {
        int smallest = i;

        for (int j = i + 1; j < (int)names.size(); j++) {
            comparisons++;

            if (names[j] < names[smallest]) {
                smallest = j;
            }
        }

        if (smallest != i) {
            swap(names[i], names[smallest]);
            swaps++;
        }
    }

    cout << "\n" << UI::SKY_BLUE << UI::BOLD
         << "              SELECTION SORT - A TO Z\n"
         << UI::RESET;
    printDivider();

    if (names.empty()) {
        showError("There are no stops to sort.");
    }

    for (int i = 0; i < (int)names.size(); i++) {
        cout << UI::PALE_BLUE << setw(2) << i + 1 << ". "
             << UI::RESET << names[i] << "\n";
    }

    printDivider();
    cout << UI::BLUE << "Comparisons: " << UI::RESET
         << comparisons << "\n";
    cout << UI::BLUE << "Swaps: " << UI::RESET
         << swaps << "\n";
}

// Frees all remaining linked-list nodes before exit.
void clearStops(Stop*& head, Stop*& tail) {
    while (head != NULL) {
        Stop* temp = head;
        head = head->next;
        delete temp;
    }

    tail = NULL;
}

// Frees all remaining bus queue nodes before exit.
void clearBuses(Bus*& front, Bus*& rear) {
    while (front != NULL) {
        Bus* temp = front;
        front = front->next;
        delete temp;
    }

    rear = NULL;
}

int main() {
    // Create the doubly linked list of route stops.
    Stop* head = NULL;
    Stop* tail = NULL;

    addStop(head, tail, "Melville Street");
    addStop(head, tail, "Tanteen");
    addStop(head, tail, "Grand Anse");
    addStop(head, tail, "True Blue");

    // Create the queue of buses at the terminal.
    Bus* front = NULL;
    Bus* rear = NULL;

    busArrives(front, rear, "H-4102");
    busArrives(front, rear, "H-8819");

    // Tracks the user's current position on the route.
    Stop* currentStop = head;

    // Clear the startup messages before showing the main interface.
    system("cls");

    int choice = -1;

    while (choice != 0) {
        showHeader(head, front, currentStop);

        cout << UI::SKY_BLUE << UI::BOLD
             << "                       MAIN MENU\n"
             << UI::RESET;

        cout << UI::WHITE_BLUE << "  ROUTE MANAGEMENT\n" << UI::RESET;
        cout << "  [1]  View all bus stops\n";
        cout << "  [2]  Navigate to next stop\n";
        cout << "  [3]  Navigate to previous stop\n";
        cout << "  [4]  Add a new bus stop\n";
        cout << "  [5]  Remove a bus stop\n";
        cout << "  [6]  Search for a bus stop\n";

        cout << "\n" << UI::WHITE_BLUE << "  TERMINAL MANAGEMENT\n"
             << UI::RESET;
        cout << "  [7]  View waiting buses\n";
        cout << "  [8]  Register an arriving bus\n";
        cout << "  [9]  Process next departing bus\n";

        cout << "\n" << UI::WHITE_BLUE << "  ALGORITHM DEMONSTRATION\n"
             << UI::RESET;
        cout << "  [10] Sort stops alphabetically (compare both sorts)\n";

        cout << "\n";
        cout << UI::DARK_BLUE << "  [0]  Exit RouteLink GDA"
             << UI::RESET << "\n";

        printDivider();
        cout << UI::PALE_BLUE << "  Enter your choice: "
             << UI::RESET;

        // Read the menu choice safely as text.
        string input;
        getline(cin, input);

        try {
            size_t used = 0;
            choice = stoi(input, &used);

            if (used != input.length()) {
                throw invalid_argument("Invalid input");
            }
        } catch (...) {
            showError("Invalid input. Please enter a menu number.");
            pauseScreen();
            continue;
        }

        if (choice == 1) {
            showStops(head);

        } else if (choice == 2) {
            if (currentStop != NULL && currentStop->next != NULL) {
                currentStop = currentStop->next;
                showSuccess("You are now at: " + currentStop->name);
            } else {
                showError("You are already at the last stop, or no stops exist.");
            }

        } else if (choice == 3) {
            if (currentStop != NULL && currentStop->prev != NULL) {
                currentStop = currentStop->prev;
                showSuccess("You are now at: " + currentStop->name);
            } else {
                showError("You are already at the first stop, or no stops exist.");
            }

        } else if (choice == 4) {
            string newName;

            cout << "\nEnter the new stop name: ";
            getline(cin, newName);

            addStop(head, tail, newName);

            if (currentStop == NULL) {
                currentStop = head;
            }

        } else if (choice == 5) {
            string name;

            cout << "\nEnter the name of the stop to remove: ";
            getline(cin, name);

            removeStop(head, tail, currentStop, name);

        } else if (choice == 6) {
            string findName;

            cout << "\nEnter the stop name to search for: ";
            getline(cin, findName);

            searchStop(head, findName);

        } else if (choice == 7) {
            showBuses(front);

        } else if (choice == 8) {
            string plate;

            cout << "\nEnter bus plate: ";
            getline(cin, plate);

            busArrives(front, rear, plate);

        } else if (choice == 9) {
            busLeaves(front, rear);

        } else if (choice == 10) {
            // Copy names so sorting does not change the route list.
            vector<string> names;

            Stop* curr = head;

            while (curr != NULL) {
                names.push_back(curr->name);
                curr = curr->next;
            }

            insertionSort(names);
            selectionSort(names);

            cout << "\n" << UI::GREY_BLUE
                 << "Note: Sorting is performed on a copy. "
                 << "The original route order is unchanged."
                 << UI::RESET << "\n";

        } else if (choice == 0) {
            cout << "\n";
            printDivider();
            cout << UI::SKY_BLUE << UI::BOLD
                 << "       Thank you for using ROUTELINK GDA!\n"
                 << "             Have a safe journey.\n"
                 << UI::RESET;
            printDivider();

        } else {
            showError("Please select a valid menu option.");
        }

        // Pause after each operation so its result remains visible.
        if (choice != 0) {
            pauseScreen();
        }
    }

    // Release dynamically allocated memory before the program ends.
    clearStops(head, tail);
    clearBuses(front, rear);

    return 0;
}
