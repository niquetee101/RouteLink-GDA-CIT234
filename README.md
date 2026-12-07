# RouteLink GDA
### Grenada Bus Information System

## 1. Project Overview

RouteLink GDA is a C++ console-based bus information system developed for the CIT234 Data Structures and Algorithms course.

The application is designed as a prototype for organizing bus route stops and managing buses waiting at a terminal. Users interact with the system through a numbered console menu.

## 2. How the Program Works

When the application starts, it automatically loads sample bus stops and waiting buses. The main menu then allows the user to select different operations by entering a number.

After selecting an option, the program performs the requested operation and displays a result. The user can press Enter to return to the main menu and continue using the application.

### Initial Sample Data

**Bus Stops:**
- Melville Street
- Tanteen
- Grand Anse
- True Blue

**Waiting Buses:**
- H-4102
- H-8819

## 3. Main Menu and How to Use It

Enter the corresponding number in the console to perform an operation.

| Option | Function | What it does |
|---|---|---|
| 1 | View all bus stops | Displays all stops currently stored in the route. |
| 2 | Navigate to next stop | Moves the current position to the next stop. |
| 3 | Navigate to previous stop | Moves the current position to the previous stop. |
| 4 | Add a new bus stop | Prompts the user to enter a stop name and adds it to the end of the route. |
| 5 | Remove a bus stop | Prompts for a stop name and removes the matching stop. |
| 6 | Search for a bus stop | Searches the route for a stop entered by the user. |
| 7 | View waiting buses | Displays all buses currently in the terminal queue. |
| 8 | Register an arriving bus | Prompts for a bus plate identifier and adds the bus to the back of the queue. |
| 9 | Process next departing bus | Removes the bus at the front of the queue. |
| 10 | Sort stops alphabetically | Displays the results of Insertion Sort and Selection Sort for comparison. |
| 0 | Exit | Closes the application. |

## 4. Example of Using the Application

The following examples demonstrate how a user can interact with the program.

**Adding a bus stop:**

1. Enter `4` in the main menu.
2. When prompted, type `Gouyave`.
3. The program adds Gouyave to the end of the route and displays a success message.

**Searching for a bus stop:**

1. Enter `6` in the main menu.
2. Type `Gouyave` when prompted.
3. The program searches through the stops and displays the position if the stop is found.

**Managing the bus queue:**

1. Enter `7` to view the waiting buses.
2. Enter `8` to register an arriving bus and provide its plate identifier.
3. Enter `9` to process the next departing bus.

The queue follows the First In, First Out (FIFO) principle, meaning the bus that arrives first leaves first.

## 5. Data Structures Used

**Doubly Linked List**

Used to store the bus route stops. Each stop contains a name, a pointer to the previous stop and a pointer to the next stop. This allows users to navigate in both directions and add or remove stops.

**Queue**

Used to manage buses waiting at the terminal. Each bus is represented by a node, with front and rear pointers used to manage arrivals and departures.

## 6. Algorithms Used

- **Linear Search:** Checks each stop in the linked list until the requested stop is found or the end of the list is reached.
- **Insertion Sort:** Arranges a copy of the stop names in alphabetical order by inserting each name into its correct position.
- **Selection Sort:** Arranges a copy of the stop names by repeatedly selecting the smallest remaining name.

Both sorting algorithms are demonstrated for comparison. The original route order is not changed by the sorting operation.

## 7. How to Compile and Run

The project requires a C++ compiler, such as GCC/MinGW.

1. Open the folder containing `main.cpp` in a terminal.
2. Compile the program:

```bash
g++ -std=c++11 main.cpp -o RouteLink.exe
```

3. Run the application on Windows:

```bash
.\RouteLink.exe
```

The RouteLink GDA main menu will appear in the console.

The program can also be opened and executed using Dev-C++ through **Execute → Compile & Run**.

## 8. Project Limitations

RouteLink GDA is a demonstration prototype. It uses sample bus stops and bus identifiers and does not provide live bus tracking, official route schedules or permanent database storage.

## 9. Course Information

**Course:** CIT234 – Data Structures and Algorithms  
**Project:** RouteLink GDA – Grenada Bus Information System  
**Programming Language:** C++
