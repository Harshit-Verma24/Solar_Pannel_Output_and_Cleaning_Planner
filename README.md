# Solar Panel Output and Cleaning Planner

A C++ based solar panel management application designed to estimate daily energy output, monitor dust accumulation, manage cleaning schedules, and maintain panel records.

The application provides a structured way to manage solar installations, evaluate panel performance, identify panels requiring maintenance, and maintain persistent records. It uses Object-Oriented Programming, file handling, exception handling, templates, and STL components to build a modular and extensible management system.

---

## Project Overview

The Solar Panel Output and Cleaning Planner helps users maintain records of solar panels and monitor their estimated energy production under different operating conditions.

Each panel record contains information such as:

- Panel ID
- Installation location
- Panel technology
- Rated capacity in watts
- Average sunlight hours per day
- Dust accumulation percentage
- Days since last cleaning

Based on these parameters, the system estimates daily energy output and determines whether a panel requires cleaning or maintenance.

The application supports multiple panel technologies, record management, panel comparison, sorting, maintenance review, data persistence, and activity tracking.

---

## Key Features

- Register and manage different types of solar panels
- Prevent duplicate panel IDs
- Validate user input and panel parameters
- Calculate estimated daily energy output
- Monitor dust accumulation and cleaning requirements
- Update panel condition readings
- Record cleaning activities
- Search for panels using unique IDs
- Compare the estimated output of two panels
- Sort panels according to estimated energy output
- Generate a system overview and maintenance summary
- Remove panel records with confirmation
- Save and restore panel data using binary file handling
- Maintain an activity log for operations performed during the current session
- Handle invalid input, missing records, and storage errors
- Manage panel objects using modern C++ ownership techniques

---

## Energy Output Calculation

The estimated daily energy output is calculated using the following formula:

**E = (C × H × η × (1 - D/100)) / 1000**

| Symbol | Description |
|---|---|
| E | Estimated daily output in kWh |
| C | Rated panel capacity in watts |
| H | Average sunlight hours per day |
| η | Panel efficiency |
| D | Dust accumulation percentage |

The application uses different efficiency values for the supported panel technologies.

> Note: This calculation provides an indicative estimate based on the entered values. Actual solar output may vary with weather, temperature, shading, installation angle, inverter losses, and other environmental factors.

---

# Development Phases

The application was developed incrementally, with each phase extending the previous implementation and introducing additional C++ concepts and functionality.

## Phase 1 — Core Application and Object-Oriented Design

The first phase established the basic structure of the solar panel management system and implemented the core operations using in-memory data storage.

### Features Implemented

- Basic solar panel registration
- Panel ID validation and duplicate prevention
- Storage of panel information in program memory
- Viewing registered panel records
- Searching for a panel by ID
- Updating dust readings
- Estimating daily solar output
- Generating cleaning recommendations
- Comparing panel information
- Menu-driven user interaction

### C++ Concepts Implemented

| Concept | Implementation |
|---|---|
| Classes and Objects | Solar panel and management system modelling |
| Encapsulation | Keeping panel data and operations together |
| Structures | Grouping related panel information |
| Enumerations | Representing fixed categories and panel states |
| Unions | Demonstrating alternative data representation |
| Static Members | Tracking shared information such as panel count |
| Friend Functions | Allowing controlled external access to class data |
| Friend Classes | Supporting collaboration between related classes |
| Pointers | Accessing and managing panel objects |
| Arrays | Maintaining a fixed-size collection of panel records |
| Functions | Separating registration, search, update, and display operations |
| Input Validation | Ensuring that panel details are within acceptable limits |

**Purpose:** Establish a working panel management application with a clear class-based structure and basic operational functionality.

## Phase 2 — File Handling and Persistent Storage

The second phase introduced persistent data storage so that panel information could be retained after the program terminated.

### Features Implemented

- Saving panel records to a binary file
- Loading saved records when the application starts
- Adding new records to the stored collection
- Searching saved records by panel ID
- Updating stored panel information
- Reading and writing structured records
- Supporting record-based file operations
- Maintaining panel information across application sessions

### C++ Concepts Implemented

| Concept | Implementation |
|---|---|
| Constructors | Initializing panel objects with required values |
| Copy Constructors | Creating panel objects from existing objects |
| Initializer Lists | Initializing members efficiently |
| Destructors | Releasing resources when objects are destroyed |
| Binary File Handling | Storing and retrieving structured records |
| File Streams | Using `ifstream` and `ofstream` |
| Sequential Access | Reading records in order |
| Random Access | Updating records at selected file positions |
| File Positioning | Using file position and seek operations |
| Object Lifecycle | Managing initialization, use, and destruction |

**Purpose:** Transform the application from a temporary in-memory system into a persistent record management solution.

## Phase 3 — Advanced OOP and Runtime Polymorphism

The third phase extended the application using advanced Object-Oriented Programming techniques to support multiple solar panel technologies through a common interface.

### Features Implemented

- Support for Monocrystalline and Polycrystalline solar panels
- Technology-specific efficiency and cleaning thresholds
- Common panel interface for management operations
- Runtime selection of panel behaviour
- Panel comparison and output evaluation
- Conversion of panel information into summary data
- Dynamic object creation and deletion
- Continued binary storage and reconstruction of derived panel objects

### C++ Concepts Implemented

| Concept | Implementation |
|---|---|
| Inheritance | Technology-specific panel classes derived from a common base |
| Abstract Classes | Defining a shared interface for solar panels |
| Pure Virtual Functions | Requiring derived classes to implement technology-specific behaviour |
| Virtual Functions | Supporting runtime polymorphism |
| Function Overriding | Providing specialised behaviour in derived classes |
| Virtual Destructors | Ensuring correct destruction through base-class pointers |
| Operator Overloading | Comparing panels and displaying panel objects |
| Type Conversion | Converting panel objects into numeric and summary representations |
| Dynamic Memory | Creating and managing panel objects dynamically |
| Pointers to Base Classes | Handling different panel types through a common interface |
| Object Cloning | Supporting polymorphic object copying |
| Data Reconstruction | Restoring the correct derived type from saved records |

**Purpose:** Improve modularity and extensibility by allowing different panel technologies to share a common management system while retaining their specialised behaviour.

## Phase 4 — Exception Handling, Templates, and STL

The fourth phase enhanced the application with safer error handling, reusable generic components, and standard library-based data management.

### Features Implemented

- Structured exception handling for invalid operations
- Custom exceptions for duplicate IDs and missing panels
- File operation error handling
- Reusable numeric input validation
- Generic activity log management
- Dynamic panel collection management
- Efficient panel ID lookup
- Maintenance filtering using STL algorithms
- Sorting panel records by estimated output
- System summaries using collection algorithms
- Automatic memory management using smart pointers
- Improved handling of application and storage errors

### C++ Concepts Implemented

| Concept | Implementation |
|---|---|
| Exception Handling | Managing runtime errors without abruptly terminating the application |
| `try`, `catch`, and `throw` | Detecting, raising, and handling errors |
| Custom Exceptions | Defining application-specific error types |
| Multiple Catch Blocks | Handling different errors with appropriate messages |
| Exception Rethrowing | Preserving and forwarding errors to higher-level handlers |
| Function Templates | Reusable generic numeric input validation |
| Class Templates | Generic activity log management |
| STL `vector` | Dynamic storage of solar panel objects |
| STL `map` | Panel ID-based lookup |
| STL Iterators | Traversing and processing collections |
| `find_if` | Locating matching elements in a collection |
| `sort` | Arranging panels according to estimated output |
| `count_if` | Counting panels requiring maintenance |
| `copy_if` | Filtering panels that meet maintenance conditions |
| `for_each` | Processing and displaying panel information |
| `max_element` | Identifying the panel with the highest estimated output |
| `remove_if` | Removing matching records from a collection |
| Smart Pointers | Managing object lifetime using `unique_ptr` |

**Purpose:** Improve reliability, reduce manual memory management, simplify collection processing, and make the application easier to maintain and extend.

---

## Application Workflow

1. Start the application.
2. Load existing panel records from the binary data file.
3. Display the main menu.
4. Register new panels or perform operations on existing records.
5. Validate input and handle any errors.
6. Calculate panel output and cleaning requirements as needed.
7. Update panel information or generate summaries.
8. Save panel records before exiting.
9. Restore saved records during the next application session.

## Main Menu Operations

| Option | Operation |
|---|---|
| 1 | Register a new panel |
| 2 | View registered panels |
| 3 | Find panel details |
| 4 | Update dust reading |
| 5 | Record panel cleaning |
| 6 | Compare two panels |
| 7 | Review cleaning requirements |
| 8 | Sort panels by estimated output |
| 9 | View system overview |
| 10 | View session activity |
| 11 | Remove a panel |
| 12 | Save and exit |

---

## Technologies Used

| Technology | Purpose |
|---|---|
| C++ | Core application development |
| C++11 | Language standard |
| Object-Oriented Programming | Modelling panels and management operations |
| Generic Programming | Reusable templates |
| Standard Template Library | Collections, iterators, and algorithms |
| Binary File Handling | Persistent storage of panel records |
| Smart Pointers | Automatic object lifetime management |
| Exception Handling | Error detection and recovery |
| GCC / G++ | Compilation and execution |

---

## Project Structure

```text
SolarPanelPlanner/
│
├── SolarPanelPlanner_Phase1.cpp
├── SolarPanelPlanner_Phase2.cpp
├── SolarPanelPlanner_Phase3.cpp
├── SolarPanelPlanner_Phase4.cpp
│
├── README.md
│
└── solar_panels_phase4.dat
