
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <cstring>
#include <limits>
#include <cmath>

using namespace std;

// ============================================================
// SOLAR PANEL OUTPUT AND CLEANING PLANNER - PHASE 3
// CAP455 | Object-Oriented Programming Using C++
// Units IV and V: Inheritance, Overloading, Conversion,
// Dynamic Memory and Runtime Polymorphism
// ============================================================

const char DATA_FILE[] = "solar_panels.dat";
const int MAX_PANELS = 100;

// ----------------------- INPUT HELPERS -----------------------

void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string readText(const string& prompt)
{
    string value;

    while (true)
    {
        cout << prompt;
        getline(cin, value);

        if (!value.empty())
            return value;

        cout << "This field cannot be left blank.\n";
    }
}

int readInt(const string& prompt, int minimum, int maximum)
{
    int value;

    while (true)
    {
        cout << prompt;

        if (cin >> value && value >= minimum && value <= maximum)
        {
            clearInput();
            return value;
        }

        cout << "Enter a valid number between "
             << minimum << " and " << maximum << ".\n";
        clearInput();
    }
}

float readFloat(const string& prompt, float minimum, float maximum)
{
    float value;

    while (true)
    {
        cout << prompt;

        if (cin >> value && isfinite(value) &&
            value >= minimum && value <= maximum)
        {
            clearInput();
            return value;
        }

        cout << "Enter a valid value between "
             << minimum << " and " << maximum << ".\n";
        clearInput();
    }
}

void copyText(char destination[], size_t size, const string& source)
{
    if (size == 0)
        return;

    strncpy(destination, source.c_str(), size - 1);
    destination[size - 1] = '\0';
}

// ----------------------- FILE RECORD --------------------------
// Only fixed-size data is written to the binary file.
// Do not write polymorphic C++ objects directly.

struct PanelRecord
{
    char panelID[32];
    char panelName[64];
    char location[64];
    char panelType[24];

    float capacityWatts;
    float dustLevel;
    float sunlightHours;
    float efficiency;
    float lastOutput;

    int cleaningInterval;
    int daysSinceCleaning;
};

// ----------------------- CLASS-TO-CLASS CONVERSION ------------

struct PanelSummary
{
    string panelID;
    string panelName;
    string technology;
    float capacity;
    float estimatedOutput;
};

// ----------------------- ABSTRACT BASE CLASS ------------------

class SolarPanel
{
protected:
    string panelID;
    string panelName;
    string location;

    float capacityWatts;
    float dustLevel;
    float sunlightHours;
    float efficiency;
    float lastOutput;

    int cleaningInterval;
    int daysSinceCleaning;

public:
    // Default constructor
    SolarPanel()
        : panelID(""), panelName(""), location(""),
          capacityWatts(0), dustLevel(0), sunlightHours(0),
          efficiency(0), lastOutput(0),
          cleaningInterval(15), daysSinceCleaning(0)
    {
    }

    // Parameterized constructor
    SolarPanel(const string& id, const string& name,
               const string& place, float capacity,
               float dust, float sunlight, float eff,
               int interval, int days, float output)
        : panelID(id), panelName(name), location(place),
          capacityWatts(capacity), dustLevel(dust),
          sunlightHours(sunlight), efficiency(eff),
          lastOutput(output), cleaningInterval(interval),
          daysSinceCleaning(days)
    {
    }

    // Virtual destructor: safe deletion through base pointer
    virtual ~SolarPanel()
    {
    }

    // Pure virtual functions make this an abstract class
    virtual string technology() const = 0;
    virtual float estimateOutput() const = 0;
    virtual string cleaningAdvice() const = 0;
    virtual SolarPanel* clone() const = 0;

    // Common operations
    void updateDust(float dust)
    {
        dustLevel = dust;
    }

    void markCleaned()
    {
        dustLevel = 0;
        daysSinceCleaning = 0;
    }

    void updateDays(int days)
    {
        daysSinceCleaning = days;
    }

    void saveLatestEstimate()
    {
        lastOutput = estimateOutput();
    }

    // Class-to-basic conversion
    operator float() const
    {
        return capacityWatts;
    }

    // Class-to-class conversion
    operator PanelSummary() const
    {
        PanelSummary summary;
        summary.panelID = panelID;
        summary.panelName = panelName;
        summary.technology = technology();
        summary.capacity = capacityWatts;
        summary.estimatedOutput = estimateOutput();
        return summary;
    }

    // Convert object to fixed-size file record
    PanelRecord toRecord() const
    {
        PanelRecord record = {};

        copyText(record.panelID, sizeof(record.panelID), panelID);
        copyText(record.panelName, sizeof(record.panelName), panelName);
        copyText(record.location, sizeof(record.location), location);
        copyText(record.panelType, sizeof(record.panelType), technology());

        record.capacityWatts = capacityWatts;
        record.dustLevel = dustLevel;
        record.sunlightHours = sunlightHours;
        record.efficiency = efficiency;
        record.lastOutput = lastOutput;
        record.cleaningInterval = cleaningInterval;
        record.daysSinceCleaning = daysSinceCleaning;

        return record;
    }

    // Common display function
    virtual void display() const
    {
        cout << left
             << setw(16) << panelID
             << setw(22) << panelName
             << setw(19) << technology()
             << setw(12) << fixed << setprecision(1) << capacityWatts
             << setw(10) << dustLevel
             << setw(12) << estimateOutput()
             << '\n';
    }

    // Getters
    string getID() const { return panelID; }
    string getName() const { return panelName; }
    string getLocation() const { return location; }
    float getCapacity() const { return capacityWatts; }
    float getDust() const { return dustLevel; }
    float getLastOutput() const { return lastOutput; }
    int getDaysSinceCleaning() const { return daysSinceCleaning; }

    friend bool operator<(const SolarPanel&, const SolarPanel&);
    friend bool operator==(const SolarPanel&, const SolarPanel&);
    friend ostream& operator<<(ostream&, const SolarPanel&);
};

// ----------------------- DERIVED CLASS 1 ----------------------

class MonocrystallinePanel : public SolarPanel
{
public:
    MonocrystallinePanel()
        : SolarPanel()
    {
    }

    MonocrystallinePanel(const string& id, const string& name,
                         const string& place, float capacity,
                         float dust, float sunlight,
                         int interval, int days, float output)
        : SolarPanel(id, name, place, capacity, dust, sunlight,
                     0.20f, interval, days, output)
    {
    }

    // Basic-to-class conversion constructor
    explicit MonocrystallinePanel(float capacity)
        : SolarPanel("TEMP", "New Mono Panel", "Unassigned",
                     capacity, 0, 5, 0.20f, 15, 0, 0)
    {
    }

    string technology() const
    {
        return "Monocrystalline";
    }

    float estimateOutput() const
    {
        return capacityWatts * sunlightHours * efficiency
               * (1.0f - dustLevel / 100.0f) / 1000.0f;
    }

    string cleaningAdvice() const
    {
        if (dustLevel >= 35 || daysSinceCleaning >= cleaningInterval)
            return "Cleaning recommended immediately";

        if (dustLevel >= 20)
            return "Cleaning should be scheduled soon";

        return "Panel condition is satisfactory";
    }

    SolarPanel* clone() const
    {
        return new MonocrystallinePanel(*this);
    }
};

// ----------------------- DERIVED CLASS 2 ----------------------

class PolycrystallinePanel : public SolarPanel
{
public:
    PolycrystallinePanel()
        : SolarPanel()
    {
    }

    PolycrystallinePanel(const string& id, const string& name,
                         const string& place, float capacity,
                         float dust, float sunlight,
                         int interval, int days, float output)
        : SolarPanel(id, name, place, capacity, dust, sunlight,
                     0.17f, interval, days, output)
    {
    }

    // Basic-to-class conversion constructor
    explicit PolycrystallinePanel(float capacity)
        : SolarPanel("TEMP", "New Poly Panel", "Unassigned",
                     capacity, 0, 5, 0.17f, 15, 0, 0)
    {
    }

    string technology() const
    {
        return "Polycrystalline";
    }

    float estimateOutput() const
    {
        return capacityWatts * sunlightHours * efficiency
               * (1.0f - dustLevel / 100.0f) / 1000.0f;
    }

    string cleaningAdvice() const
    {
        if (dustLevel >= 30 || daysSinceCleaning >= cleaningInterval)
            return "Cleaning recommended immediately";

        if (dustLevel >= 18)
            return "Cleaning should be scheduled soon";

        return "Panel condition is satisfactory";
    }

    SolarPanel* clone() const
    {
        return new PolycrystallinePanel(*this);
    }
};

// ----------------------- OPERATOR OVERLOADING -----------------

// Compare panels according to rated capacity
bool operator<(const SolarPanel& first, const SolarPanel& second)
{
    return first.capacityWatts < second.capacityWatts;
}

bool operator==(const SolarPanel& first, const SolarPanel& second)
{
    return first.panelID == second.panelID;
}

// Display a panel through cout << object
ostream& operator<<(ostream& out, const SolarPanel& panel)
{
    out << "\nPanel ID          : " << panel.panelID
        << "\nPanel Name        : " << panel.panelName
        << "\nTechnology        : " << panel.technology()
        << "\nLocation          : " << panel.location
        << "\nRated Capacity    : " << panel.capacityWatts << " W"
        << "\nDust Level        : " << panel.dustLevel << "%"
        << "\nSunlight Hours    : " << panel.sunlightHours
        << "\nEfficiency        : " << panel.efficiency * 100 << "%"
        << "\nEstimated Output  : " << panel.estimateOutput() << " kWh/day"
        << "\nLast Saved Output : " << panel.lastOutput << " kWh/day"
        << "\nCleaning Advice   : " << panel.cleaningAdvice()
        << '\n';

    return out;
}

// ----------------------- PANEL MANAGER ------------------------

class SolarManager
{
private:
    SolarPanel* panels[MAX_PANELS];
    int panelCount;
    string fileName;

    int findPanel(const string& id) const
    {
        for (int i = 0; i < panelCount; i++)
        {
            if (panels[i]->getID() == id)
                return i;
        }

        return -1;
    }

    SolarPanel* createFromRecord(const PanelRecord& record)
    {
        string id(record.panelID);
        string name(record.panelName);
        string place(record.location);
        string type(record.panelType);

        if (type == "Monocrystalline")
        {
            return new MonocrystallinePanel(
                id, name, place, record.capacityWatts,
                record.dustLevel, record.sunlightHours,
                record.cleaningInterval, record.daysSinceCleaning,
                record.lastOutput
            );
        }

        return new PolycrystallinePanel(
            id, name, place, record.capacityWatts,
            record.dustLevel, record.sunlightHours,
            record.cleaningInterval, record.daysSinceCleaning,
            record.lastOutput
        );
    }

    bool saveAll() const
    {
        ofstream file(fileName.c_str(),
                      ios::binary | ios::out | ios::trunc);

        if (!file)
            return false;

        for (int i = 0; i < panelCount; i++)
        {
            PanelRecord record = panels[i]->toRecord();
            file.write(reinterpret_cast<const char*>(&record),
                       sizeof(record));

            if (!file)
                return false;
        }

        return true;
    }

    void loadAll()
    {
        ifstream file(fileName.c_str(), ios::binary | ios::in);

        if (!file)
            return;

        PanelRecord record;

        while (file.read(reinterpret_cast<char*>(&record),
                         sizeof(record)))
        {
            if (panelCount >= MAX_PANELS)
                break;

            // Ensure text fields are safely terminated
            record.panelID[sizeof(record.panelID) - 1] = '\0';
            record.panelName[sizeof(record.panelName) - 1] = '\0';
            record.location[sizeof(record.location) - 1] = '\0';
            record.panelType[sizeof(record.panelType) - 1] = '\0';

            panels[panelCount++] = createFromRecord(record);
        }
    }

    void printTableHeader() const
    {
        cout << left
             << setw(16) << "Panel ID"
             << setw(22) << "Panel Name"
             << setw(19) << "Technology"
             << setw(12) << "Capacity"
             << setw(10) << "Dust %"
             << setw(12) << "Output"
             << "\n";

        cout << string(91, '-') << '\n';
    }

public:
    SolarManager()
        : panelCount(0), fileName(DATA_FILE)
    {
        for (int i = 0; i < MAX_PANELS; i++)
            panels[i] = NULL;

        loadAll();
    }

    // Virtual objects are deleted through their base pointers.
    ~SolarManager()
    {
        for (int i = 0; i < panelCount; i++)
        {
            delete panels[i];
            panels[i] = NULL;
        }
    }

    void registerPanel()
    {
        if (panelCount >= MAX_PANELS)
        {
            cout << "\nStorage limit reached. No more panels can be added.\n";
            return;
        }

        cout << "\nNEW PANEL REGISTRATION\n";
        cout << "----------------------\n";

        string id = readText("Panel ID: ");

        if (findPanel(id) != -1)
        {
            cout << "A panel with this ID already exists.\n";
            return;
        }

        string name = readText("Panel name: ");
        string place = readText("Installation location: ");

        cout << "\nSelect panel technology\n";
        cout << "1. Monocrystalline\n";
        cout << "2. Polycrystalline\n";

        int type = readInt("Technology: ", 1, 2);

        float capacity = readFloat("Rated capacity (W): ", 50, 1000);
        float dust = readFloat("Current dust level (%): ", 0, 100);
        float sunlight = readFloat("Average sunlight hours/day: ", 0, 12);
        int interval = readInt("Cleaning interval (days): ", 1, 365);
        int days = readInt("Days since last cleaning: ", 0, 365);

        if (type == 1)
        {
            panels[panelCount] = new MonocrystallinePanel(
                id, name, place, capacity, dust, sunlight,
                interval, days, 0
            );
        }
        else
        {
            panels[panelCount] = new PolycrystallinePanel(
                id, name, place, capacity, dust, sunlight,
                interval, days, 0
            );
        }

        panels[panelCount]->saveLatestEstimate();
        panelCount++;

        if (saveAll())
            cout << "\nPanel registered and saved successfully.\n";
        else
            cout << "\nPanel added in memory, but file saving failed.\n";
    }

    void viewAll() const
    {
        cout << "\nREGISTERED SOLAR PANELS\n";
        cout << "-----------------------\n";

        if (panelCount == 0)
        {
            cout << "No panel records are currently available.\n";
            return;
        }

        printTableHeader();

        for (int i = 0; i < panelCount; i++)
            panels[i]->display();

        cout << "\nTotal registered panels: " << panelCount << '\n';
    }

    void searchPanel() const
    {
        cout << "\nPANEL RECORD SEARCH\n";
        cout << "-------------------\n";

        string id = readText("Enter Panel ID: ");
        int index = findPanel(id);

        if (index == -1)
        {
            cout << "No matching panel record was found.\n";
            return;
        }

        cout << *panels[index];
    }

    void updateDust()
    {
        cout << "\nUPDATE PANEL CONDITION\n";
        cout << "----------------------\n";

        string id = readText("Enter Panel ID: ");
        int index = findPanel(id);

        if (index == -1)
        {
            cout << "No matching panel record was found.\n";
            return;
        }

        float dust = readFloat("Enter revised dust level (%): ", 0, 100);
        panels[index]->updateDust(dust);
        panels[index]->saveLatestEstimate();

        if (saveAll())
            cout << "Panel condition updated successfully.\n";
        else
            cout << "Update could not be saved to the data file.\n";
    }

    void markCleaned()
    {
        cout << "\nRECORD CLEANING ACTIVITY\n";
        cout << "------------------------\n";

        string id = readText("Enter Panel ID: ");
        int index = findPanel(id);

        if (index == -1)
        {
            cout << "No matching panel record was found.\n";
            return;
        }

        panels[index]->markCleaned();
        panels[index]->saveLatestEstimate();

        if (saveAll())
            cout << "Cleaning activity recorded successfully.\n";
        else
            cout << "Cleaning details could not be saved.\n";
    }

    void comparePanels() const
    {
        cout << "\nPANEL CAPACITY COMPARISON\n";
        cout << "-------------------------\n";

        if (panelCount < 2)
        {
            cout << "At least two panels are required for comparison.\n";
            return;
        }

        string firstID = readText("First Panel ID: ");
        string secondID = readText("Second Panel ID: ");

        int firstIndex = findPanel(firstID);
        int secondIndex = findPanel(secondID);

        if (firstIndex == -1 || secondIndex == -1)
        {
            cout << "Both panel IDs must exist in the records.\n";
            return;
        }

        if (firstIndex == secondIndex)
        {
            cout << "Select two different panels for comparison.\n";
            return;
        }

        SolarPanel& first = *panels[firstIndex];
        SolarPanel& second = *panels[secondIndex];

        if (first == second)
        {
            cout << "Both references identify the same panel.\n";
        }
        else if (first < second)
        {
            cout << second.getName() << " (Panel ID: " << second.getID() << ")"
                 << " has the higher rated capacity.\n";
        }
        else
        {
            cout << first.getName() << " (Panel ID: " << first.getID() << ")"
                 << " has the higher rated capacity.\n";
        }

        // Class-to-basic conversion
        float firstCapacity = first;
        float secondCapacity = second;

        cout << fixed << setprecision(1);
        cout << "Capacity difference: "
             << fabs(firstCapacity - secondCapacity) << " W\n";

        // Class-to-class conversion
        PanelSummary summary1 = static_cast<PanelSummary>(first);

        cout << "\nSummary of first panel\n";
        cout << "Technology: " << summary1.technology << '\n';
        cout << "Estimated output: "
             << summary1.estimatedOutput << " kWh/day\n";

        PanelSummary summary2 = static_cast<PanelSummary>(second);

        cout << "\nSummary of Second panel\n";
        cout << "Technology: " << summary2.technology << '\n';
        cout << "Estimated output: "
             << summary2.estimatedOutput << " kWh/day\n";
    }

    void removePanel()
    {
        cout << "\nREMOVE PANEL RECORD\n";
        cout << "-------------------\n";

        string id = readText("Enter Panel ID to remove: ");
        int index = findPanel(id);

        if (index == -1)
        {
            cout << "No matching panel record was found.\n";
            return;
        }

        cout << "Selected panel: " << panels[index]->getName() << '\n';
        cout << "This action permanently removes the local record.\n";

        string confirmation = readText("Type YES to confirm removal: ");

        if (confirmation != "YES")
        {
            cout << "Removal cancelled.\n";
            return;
        }

        delete panels[index];
        panels[index] = NULL;

        for (int i = index; i < panelCount - 1; i++)
            panels[i] = panels[i + 1];

        panels[panelCount - 1] = NULL;
        panelCount--;

        if (saveAll())
            cout << "Panel record removed successfully.\n";
        else
            cout << "Record removed from memory, but file update failed.\n";
    }

    void showCleaningSchedule() const
    {
        cout << "\nCLEANING STATUS REPORT\n";
        cout << "----------------------\n";

        if (panelCount == 0)
        {
            cout << "No panel records are available.\n";
            return;
        }

        for (int i = 0; i < panelCount; i++)
        {
            cout << "\n" << panels[i]->getID()
                 << " | " << panels[i]->getName()
                 << "\nTechnology: " << panels[i]->technology()
                 << "\nAdvice: " << panels[i]->cleaningAdvice()
                 << '\n';
        }
    }

    void showStatistics() const
    {
        float totalCapacity = 0;
        float totalOutput = 0;

        int monoCount = 0;
        int polyCount = 0;

        for (int i = 0; i < panelCount; i++)
        {
            totalCapacity += panels[i]->getCapacity();
            totalOutput += panels[i]->estimateOutput();

            if (panels[i]->technology() == "Monocrystalline")
                monoCount++;
            else
                polyCount++;
        }

        cout << "\nSYSTEM OVERVIEW\n";
        cout << "---------------\n";
        cout << "Total panels          : " << panelCount << '\n';
        cout << "Monocrystalline       : " << monoCount << '\n';
        cout << "Polycrystalline       : " << polyCount << '\n';
        cout << fixed << setprecision(2);
        cout << "Combined capacity     : " << totalCapacity << " W\n";
        cout << "Estimated daily output: " << totalOutput << " kWh\n";
    }

    void run()
    {
        int choice;

        do
        {
            cout << "\n";
            cout << "====================================================\n";
            cout << "       SOLAR PANEL MANAGEMENT CONSOLE\n";
            cout << "====================================================\n";
            cout << "  1. Register a solar panel\n";
            cout << "  2. View registered panels\n";
            cout << "  3. Search panel record\n";
            cout << "  4. Update dust condition\n";
            cout << "  5. Record panel cleaning\n";
            cout << "  6. Compare two panels\n";
            cout << "  7. Remove a panel record\n";
            cout << "  8. View cleaning status\n";
            cout << "  9. View system overview\n";
            cout << "  0. Save and exit\n";
            cout << "----------------------------------------------------\n";

            choice = readInt("Select an option: ", 0, 9);

            switch (choice)
            {
                case 1: registerPanel(); break;
                case 2: viewAll(); break;
                case 3: searchPanel(); break;
                case 4: updateDust(); break;
                case 5: markCleaned(); break;
                case 6: comparePanels(); break;
                case 7: removePanel(); break;
                case 8: showCleaningSchedule(); break;
                case 9: showStatistics(); break;
                case 0:
                    if (saveAll())
                        cout << "\nAll records saved. Session closed.\n";
                    else
                        cout << "\nWarning: records could not be saved.\n";
                    break;
            }

        } while (choice != 0);
    }
};

// ----------------------- MAIN FUNCTION ------------------------

int main()
{
    cout << "\nSolar Panel Output and Cleaning Planner\n";
    cout << "Phase 3 | Reuse, Polymorphism and Record Management\n";

    SolarManager manager;
    manager.run();

    return 0;
}
