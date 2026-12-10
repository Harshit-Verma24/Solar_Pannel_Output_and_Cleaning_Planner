#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <cmath>
#include <cctype>

using namespace std;

// ---------------------------- CONSTANTS ----------------------------
const int MAX_PANELS = 50;
const float PERFORMANCE_FACTOR = 0.80f; // Illustrative system efficiency

// ------------------------ USER-DEFINED TYPES ------------------------
enum PanelStatus { ACTIVE = 1, INACTIVE = 2, UNDER_MAINTENANCE = 3 };

struct PanelLocation {
    int rooftopNumber = 0;
    string direction = "Not specified";
};

// A union stores one electrical reading at a time.
union ElectricalReading {
    float voltage;
    float current;
    ElectricalReading() : voltage(0.0f) {}
};

// -------------------------- INPUT HELPERS ---------------------------
void clearInputLine() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string& prompt, int minValue, int maxValue) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minValue && value <= maxValue) {
            clearInputLine();
            return value;
        }
        cout << "Invalid input. Enter a whole number from " << minValue
             << " to " << maxValue << ".\n";
        cin.clear();
        clearInputLine();
    }
}

float readFloat(const string& prompt, float minValue, float maxValue) {
    float value;
    while (true) {
        cout << prompt;
        if (cin >> value && isfinite(value) && value >= minValue && value <= maxValue) {
            clearInputLine();
            return value;
        }
        cout << "Invalid input. Enter a number from " << minValue
             << " to " << maxValue << ".\n";
        cin.clear();
        clearInputLine();
    }
}

string readText(const string& prompt, bool allowEmpty = false) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);
        if (allowEmpty || !value.empty()) return value;
        cout << "This field cannot be empty. Please try again.\n";
    }
}

string readOptionalText(const string& prompt, const string& currentValue) {
    cout << prompt << " [current: " << currentValue << "] (press Enter to keep): ";
    string value;
    getline(cin, value);
    return value.empty() ? currentValue : value;
}

// ---------------------------- SOLAR PANEL ---------------------------
class SolarPanel {
private:
    string panelID;
    string panelName;
    PanelLocation location;
    string panelType;
    float capacityWatts;
    float dustLevel;
    int cleaningIntervalDays;
    int daysSinceLastCleaning;
    PanelStatus status;

    static int registeredPanelCount;

    string statusText() const {
        switch (status) {
            case ACTIVE: return "Active";
            case INACTIVE: return "Inactive";
            case UNDER_MAINTENANCE: return "Under Maintenance";
            default: return "Unknown";
        }
    }

public:
    SolarPanel()
        : capacityWatts(0), dustLevel(0), cleaningIntervalDays(30),
          daysSinceLastCleaning(0), status(INACTIVE) {}

    // Getters use const member functions to avoid changing an object.
    string getPanelID() const { return panelID; }
    string getPanelName() const { return panelName; }
    float getCapacity() const { return capacityWatts; }
    float getDustLevel() const { return dustLevel; }
    int getDaysSinceCleaning() const { return daysSinceLastCleaning; }
    int getCleaningInterval() const { return cleaningIntervalDays; }
    PanelStatus getStatus() const { return status; }

    static int getRegisteredPanelCount() { return registeredPanelCount; }
    static void setRegisteredPanelCount(int count) { registeredPanelCount = count; }

    void inputNewPanel() {
        cout << "\n--- Register New Solar Panel ---\n";
        panelID = readText("Enter unique panel ID: ");
        panelName = readText("Enter panel name: ");
        panelType = readText("Enter panel type (e.g. Monocrystalline): ");
        location.rooftopNumber = readInt("Enter rooftop number: ", 1, 10000);
        location.direction = readText("Enter panel direction (North/South/East/West): ");
        capacityWatts = readFloat("Enter panel capacity in watts: ", 1.0f, 1000000.0f);
        dustLevel = readFloat("Enter current dust level (0-100%): ", 0.0f, 100.0f);
        cleaningIntervalDays = readInt("Enter recommended cleaning interval in days: ", 1, 3650);
        daysSinceLastCleaning = readInt("Days since last cleaning: ", 0, 36500);
        status = static_cast<PanelStatus>(readInt(
            "Status (1=Active, 2=Inactive, 3=Under Maintenance): ", 1, 3));
    }

    void updateDetails() {
        cout << "\n--- Update Panel: " << panelID << " ---\n";
        cout << "Panel ID is kept unchanged to protect record identity.\n";
        panelName = readOptionalText("Panel name", panelName);
        panelType = readOptionalText("Panel type", panelType);
        location.direction = readOptionalText("Direction", location.direction);

        cout << "Current rooftop number: " << location.rooftopNumber << '\n';
        if (readInt("Change rooftop number? (1=Yes, 0=No): ", 0, 1))
            location.rooftopNumber = readInt("New rooftop number: ", 1, 10000);

        cout << "Current capacity: " << capacityWatts << " W\n";
        if (readInt("Change capacity? (1=Yes, 0=No): ", 0, 1))
            capacityWatts = readFloat("New capacity in watts: ", 1.0f, 1000000.0f);

        cout << "Current dust level: " << dustLevel << "%\n";
        if (readInt("Change dust level? (1=Yes, 0=No): ", 0, 1))
            setDustLevel(readFloat("New dust level (0-100%): ", 0.0f, 100.0f));

        cout << "Current cleaning interval: " << cleaningIntervalDays << " days\n";
        if (readInt("Change cleaning interval? (1=Yes, 0=No): ", 0, 1))
            cleaningIntervalDays = readInt("New interval in days: ", 1, 3650);

        cout << "Days since last cleaning: " << daysSinceLastCleaning << '\n';
        if (readInt("Change days since cleaning? (1=Yes, 0=No): ", 0, 1))
            daysSinceLastCleaning = readInt("New number of days: ", 0, 36500);

        cout << "Current status: " << statusText() << '\n';
        if (readInt("Change status? (1=Yes, 0=No): ", 0, 1))
            status = static_cast<PanelStatus>(readInt(
                "New status (1=Active, 2=Inactive, 3=Under Maintenance): ", 1, 3));

        cout << "Panel details updated successfully.\n";
    }

    // this pointer explicitly refers to the current object's data member.
    void setDustLevel(float newDustLevel) {
        this->dustLevel = newDustLevel;
    }

    void markCleaned() {
        dustLevel = 0.0f;
        daysSinceLastCleaning = 0;
    }

    float calculateExpectedOutput(float sunlightHours) const {
        // Result is in kWh; this is an estimate, not a sensor measurement.
        return (capacityWatts * sunlightHours * PERFORMANCE_FACTOR) / 1000.0f;
    }

    string cleaningRecommendation() const {
        if (status == INACTIVE) return "Panel is inactive; inspect before scheduling cleaning.";
        if (status == UNDER_MAINTENANCE) return "Panel is under maintenance; coordinate with service staff.";
        if (dustLevel > 60.0f) return "Highly recommended: clean the panel soon.";
        if (dustLevel > 40.0f) return "Cleaning recommended: dust level is elevated.";
        if (dustLevel > 20.0f) return "Monitor: recheck the dust level soon.";
        return "No immediate cleaning indicated; continue monitoring.";
    }

    bool isCleaningDueByInterval() const {
        return daysSinceLastCleaning >= cleaningIntervalDays;
    }

    void displayCleaningStatus() const {
        cout << "Panel: " << panelID << " | Dust: " << fixed << setprecision(1)
             << dustLevel << "% | Days since cleaning: " << daysSinceLastCleaning
             << "/" << cleaningIntervalDays << "\n  " << cleaningRecommendation() << '\n';
        if (isCleaningDueByInterval())
            cout << "  Schedule alert: configured cleaning interval has been reached.\n";
        else
            cout << "  Schedule: configured interval has not yet been reached.\n";
    }

    void display() const {
        cout << left << setw(12) << panelID << setw(20) << panelName
             << setw(19) << panelType << setw(11) << capacityWatts
             << setw(10) << dustLevel << setw(20) << statusText()
             << "Rooftop " << location.rooftopNumber << " (" << location.direction << ")\n";
    }

    // Demonstrates a union in a meaningful electrical-reading context.
    void showElectricalReadingExample() const {
        ElectricalReading reading;
        cout << "\nElectrical reading example for " << panelID << ":\n";
        reading.voltage = readFloat("Enter voltage (V): ", 0.0f, 2000.0f);
        cout << "Voltage reading: " << reading.voltage << " V\n";
        reading.current = readFloat("Enter current (A): ", 0.0f, 1000.0f);
        cout << "Current reading: " << reading.current << " A\n";
        cout << "Note: a union shares memory, so only its most recently assigned member is retained.\n";
    }

    friend void displayPanelPrivateSummary(const SolarPanel& panel);
    friend class SolarReport;
};

int SolarPanel::registeredPanelCount = 0;

// Friend function: can access private members for a focused report.
void displayPanelPrivateSummary(const SolarPanel& panel) {
    cout << "\nPrivate panel summary (friend function)\n"
         << "ID: " << panel.panelID << " | Name: " << panel.panelName
         << " | Capacity: " << panel.capacityWatts << " W"
         << " | Dust: " << panel.dustLevel << "%\n";
}

// Friend class: report generation is separated from panel data storage.
class SolarReport {
public:
    void displayPanelReport(const SolarPanel& panel) const {
        cout << "\n========== PANEL REPORT ==========\n";
        cout << "Panel ID: " << panel.panelID << '\n'
             << "Panel name: " << panel.panelName << '\n'
             << "Panel type: " << panel.panelType << '\n'
             << "Location: Rooftop " << panel.location.rooftopNumber
             << ", " << panel.location.direction << '\n'
             << "Capacity: " << panel.capacityWatts << " W\n"
             << "Dust level: " << panel.dustLevel << "%\n"
             << "Cleaning interval: " << panel.cleaningIntervalDays << " days\n"
             << "Days since cleaning: " << panel.daysSinceLastCleaning << '\n'
             << "=================================\n";
    }
};

// --------------------------- SOLAR MANAGER -------------------------
class SolarManager {
private:
    SolarPanel panels[MAX_PANELS]; // Array of objects
    int panelCount;
    int cleaningActivities;
    SolarReport report;

    int findPanelIndex(const string& id) const {
        for (int i = 0; i < panelCount; ++i) {
            if (panels[i].getPanelID() == id) return i;
        }
        return -1;
    }

    SolarPanel* findPanel(const string& id) {
        int index = findPanelIndex(id);
        return (index == -1) ? nullptr : &panels[index];
    }

    void printTableHeader() const {
        cout << left << setw(12) << "ID" << setw(20) << "Name"
             << setw(19) << "Type" << setw(11) << "Capacity"
             << setw(10) << "Dust %" << setw(20) << "Status" << "Location\n";
        cout << string(105, '-') << '\n';
    }

public:
    SolarManager() : panelCount(0), cleaningActivities(0) {}

    void registerPanel() {
        if (panelCount >= MAX_PANELS) {
            cout << "Panel storage is full. Maximum capacity is " << MAX_PANELS << ".\n";
            return;
        }
        SolarPanel newPanel;
        newPanel.inputNewPanel();
        if (findPanelIndex(newPanel.getPanelID()) != -1) {
            cout << "A panel with this ID already exists. Registration cancelled.\n";
            return;
        }
        panels[panelCount] = newPanel;
        ++panelCount;
        SolarPanel::setRegisteredPanelCount(panelCount);
        cout << "Panel registered successfully.\n";
    }

    void displayAllPanels() const {
        if (panelCount == 0) {
            cout << "No panels are registered yet.\n";
            return;
        }
        printTableHeader();
        // Pointer arithmetic traverses the array of objects.
        const SolarPanel* panelPointer = panels;
        for (int i = 0; i < panelCount; ++i)
            (panelPointer + i)->display();
    }

    void searchPanelMenu() {
        string id = readText("Enter panel ID to search: ");
        SolarPanel* panel = findPanel(id); // Pointer to the matching object
        if (panel == nullptr) {
            cout << "No panel found with ID " << id << ".\n";
            return;
        }
        report.displayPanelReport(*panel);
        displayPanelPrivateSummary(*panel);
    }

    void updatePanelMenu() {
        string id = readText("Enter panel ID to update: ");
        SolarPanel* panel = findPanel(id);
        if (!panel) {
            cout << "Panel not found.\n";
            return;
        }
        panel->updateDetails();
    }

    void deletePanelMenu() {
        string id = readText("Enter panel ID to delete: ");
        int index = findPanelIndex(id);
        if (index == -1) {
            cout << "Panel not found.\n";
            return;
        }
        cout << "Delete panel " << id << "?\n";
        if (!readInt("Confirm (1=Yes, 0=No): ", 0, 1)) {
            cout << "Deletion cancelled.\n";
            return;
        }
        for (int i = index; i < panelCount - 1; ++i)
            panels[i] = panels[i + 1];
        --panelCount;
        panels[panelCount] = SolarPanel();
        SolarPanel::setRegisteredPanelCount(panelCount);
        cout << "Panel deleted successfully.\n";
    }

    void calculateOutputMenu() {
        string id = readText("Enter panel ID: ");
        SolarPanel* panel = findPanel(id);
        if (!panel) {
            cout << "Panel not found.\n";
            return;
        }
        if (panel->getStatus() != ACTIVE) {
            cout << "Output estimate is available only for active panels.\n";
            return;
        }
        float sunlightHours = readFloat("Enter sunlight hours for the day: ", 0.0f, 24.0f);
        cout << fixed << setprecision(2)
             << "Estimated daily electricity output: "
             << panel->calculateExpectedOutput(sunlightHours) << " kWh\n"
             << "(Estimate uses an illustrative 80% performance factor.)\n";
    }

    void cleaningRecommendationMenu() {
        string id = readText("Enter panel ID: ");
        SolarPanel* panel = findPanel(id);
        if (!panel) {
            cout << "Panel not found.\n";
            return;
        }
        panel->displayCleaningStatus();
        cout << "\nThe dust thresholds are configurable project rules, not universal scientific limits.\n";
    }

    void updateDustLevelMenu() {
        string id = readText("Enter panel ID: ");
        SolarPanel* panel = findPanel(id);
        if (!panel) {
            cout << "Panel not found.\n";
            return;
        }
        float dust = readFloat("Enter new dust level (0-100%): ", 0.0f, 100.0f);
        panel->setDustLevel(dust);
        cout << "Dust level updated.\n";
    }

    void markPanelCleanedMenu() {
        string id = readText("Enter panel ID to mark as cleaned: ");
        SolarPanel* panel = findPanel(id);
        if (!panel) {
            cout << "Panel not found.\n";
            return;
        }
        if (!readInt("Confirm that this panel has been cleaned (1=Yes, 0=No): ", 0, 1)) {
            cout << "Operation cancelled.\n";
            return;
        }
        panel->markCleaned();
        ++cleaningActivities;
        cout << "Panel marked as cleaned. Dust reset to 0% and cleaning-day counter reset to 0.\n";
        cout << "Cleaning activity count this session: " << cleaningActivities << '\n';
    }

    void allCleaningStatuses() const {
        if (panelCount == 0) {
            cout << "No panels are registered yet.\n";
            return;
        }
        cout << "\n========== CLEANING STATUS OF ALL PANELS ==========\n";
        for (int i = 0; i < panelCount; ++i) {
            panels[i].displayCleaningStatus();
            cout << string(55, '-') << '\n';
        }
    }

    void panelStatistics() const {
        if (panelCount == 0) {
            cout << "No panel statistics are available yet. Register a panel first.\n";
            return;
        }
        int active = 0, inactive = 0, maintenance = 0, cleaningRecommended = 0;
        float totalDust = 0.0f, totalCapacity = 0.0f;
        for (int i = 0; i < panelCount; ++i) {
            totalDust += panels[i].getDustLevel();
            totalCapacity += panels[i].getCapacity();
            if (panels[i].getStatus() == ACTIVE) ++active;
            else if (panels[i].getStatus() == INACTIVE) ++inactive;
            else ++maintenance;
            if (panels[i].getDustLevel() > 40.0f || panels[i].isCleaningDueByInterval())
                ++cleaningRecommended;
        }
        cout << "\n============== PANEL STATISTICS ==============\n"
             << "Total registered panels : " << panelCount << '\n'
             << "Active panels            : " << active << '\n'
             << "Inactive panels          : " << inactive << '\n'
             << "Under maintenance        : " << maintenance << '\n'
             << "Cleaning action flagged  : " << cleaningRecommended << '\n'
             << fixed << setprecision(2)
             << "Average dust level       : " << totalDust / panelCount << "%\n"
             << "Combined rated capacity : " << totalCapacity << " W\n"
             << "Cleaning activities      : " << cleaningActivities << " (this session)\n"
             << "==============================================\n";
    }

    void electricalReadingMenu() {
        string id = readText("Enter panel ID: ");
        SolarPanel* panel = findPanel(id);
        if (!panel) {
            cout << "Panel not found.\n";
            return;
        }
        panel->showElectricalReadingExample();
    }

    void run() {
        int choice;
        do {
            cout << "\n===============================================\n"
                 << "       SOLAR PANEL OUTPUT & CLEANING PLANNER\n"
                 << "===============================================\n\n"
                 << "PANEL MANAGEMENT\n"
                 << " 1. Register New Solar Panel\n"
                 << " 2. View All Registered Panels\n"
                 << " 3. Search Panel by ID\n"
                 << " 4. Update Panel Details\n"
                 << " 5. Delete Solar Panel\n\n"
                 << "ENERGY MANAGEMENT\n"
                 << " 6. Calculate Expected Electricity Output\n\n"
                 << "CLEANING MANAGEMENT\n"
                 << " 7. Check Cleaning Recommendation\n"
                 << " 8. Update Dust Level\n"
                 << " 9. Mark Panel as Cleaned\n"
                 << "10. View Cleaning Status of All Panels\n\n"
                 << "SYSTEM INFORMATION\n"
                 << "11. View Panel Statistics\n"
                 << "12. Enter Sample Electrical Readings\n"
                 << " 0. Exit\n"
                 << "-----------------------------------------------\n";
            choice = readInt("Enter your choice: ", 0, 12);
            switch (choice) {
                case 1: registerPanel(); break;
                case 2: displayAllPanels(); break;
                case 3: searchPanelMenu(); break;
                case 4: updatePanelMenu(); break;
                case 5: deletePanelMenu(); break;
                case 6: calculateOutputMenu(); break;
                case 7: cleaningRecommendationMenu(); break;
                case 8: updateDustLevelMenu(); break;
                case 9: markPanelCleanedMenu(); break;
                case 10: allCleaningStatuses(); break;
                case 11: panelStatistics(); break;
                case 12: electricalReadingMenu(); break;
                case 0: cout << "Thank you for using Solar Panel Planner.\n"; break;
            }
        } while (choice != 0);
    }
};

int main() {
    SolarManager manager;
    manager.run();
    return 0;
}
