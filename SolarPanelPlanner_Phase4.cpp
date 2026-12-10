#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <algorithm>
#include <iterator>
#include <sstream>
#include <limits>
#include <stdexcept>
#include <cstring>
#include <ctime>
#include <cstdint>
#include <cstdio>
#include <type_traits>
#include <utility>

using namespace std;

const char DATA_FILE[] = "solar_panels_phase4.dat";
const unsigned int FILE_VERSION = 1;
const size_t MAX_PANELS = 100;

// ------------------------- Exception classes -------------------------

class PanelException : public runtime_error {
public:
    explicit PanelException(const string& message) : runtime_error(message) {}
};

class DuplicatePanelException : public PanelException {
public:
    explicit DuplicatePanelException(const string& id)
        : PanelException("A panel with ID '" + id + "' is already registered.") {}
};

class PanelNotFoundException : public PanelException {
public:
    explicit PanelNotFoundException(const string& id)
        : PanelException("No panel was found with ID '" + id + "'.") {}
};

class StorageException : public PanelException {
public:
    explicit StorageException(const string& message) : PanelException(message) {}
};

// InputException distinguishes an interrupted input stream from project errors.
class InputException : public runtime_error {
public:
    explicit InputException(const string& message) : runtime_error(message) {}
};

// ------------------------- Function template -------------------------
// Reads a numeric value and repeats the prompt until it is within range.

template <typename T>
T readNumber(const string& prompt, T minimum, T maximum) {
    static_assert(is_arithmetic<T>::value, "readNumber requires a numeric type");

    while (true) {
        cout << prompt;
        string line;

        if (!getline(cin, line)) {
            throw InputException("Input stream was closed.");
        }

        istringstream parser(line);
        T value;
        char extra;

        if ((parser >> value) && !(parser >> extra) &&
            value >= minimum && value <= maximum) {
            return value;
        }

        cout << "Please enter a valid value from "
             << minimum << " to " << maximum << ".\n";
    }
}

string readText(const string& prompt) {
    while (true) {
        cout << prompt;
        string value;

        if (!getline(cin, value)) {
            throw InputException("Input stream was closed.");
        }

        if (!value.empty()) return value;

        cout << "This field cannot be left blank. Please try again.\n";
    }
}

string currentDateTime() {
    time_t now = time(NULL);
    tm* local = localtime(&now);

    if (local == NULL) return "Time unavailable";

    char buffer[64];
    if (strftime(buffer, sizeof(buffer), "%d-%m-%Y %H:%M", local) == 0)
        return "Time unavailable";

    return string(buffer);
}

// ------------------------- Activity log / class template -------------------------

struct AuditEntry {
    string dateTime;
    string action;
    string details;
};

ostream& operator<<(ostream& output, const AuditEntry& entry) {
    output << left << setw(18) << entry.dateTime
           << setw(22) << entry.action << entry.details;

    return output;
}

template <typename T>
class AuditLog {
private:
    vector<T> entries;

public:
    void add(const T& entry) {
        entries.push_back(entry);
    }

    void display(size_t maximumEntries = 20) const {
        if (entries.empty()) {
            cout << "No activity has been recorded in this session.\n";
            return;
        }

        size_t first = entries.size() > maximumEntries
                     ? entries.size() - maximumEntries : 0;

        cout << "\nACTIVITY HISTORY\n";

        cout << left << setw(18) << "Date and time"
             << setw(22) << "Activity" << "Details\n";

        cout << string(72, '-') << '\n';

        for (typename vector<T>::const_iterator it = entries.begin() + first;
             it != entries.end(); ++it) {
            cout << *it << '\n';
        }
    }

    size_t size() const {
        return entries.size();
    }
};

// ------------------------- Panel summary and record structures -------------------------

struct PanelSummary {
    string panelId;
    string technology;
    double capacityWatts;
    double estimatedOutputKwh;
    string cleaningStatus;
};

// Only plain fixed-size fields are stored. C++ objects with strings/virtual
// functions are reconstructed when the data file is loaded.

struct FileHeader {
    char magic[8];
    uint32_t version;
    uint32_t recordCount;
};

struct PanelRecord {
    char panelId[32];
    char location[64];

    int panelType;             // 1 = Monocrystalline, 2 = Polycrystalline

    double capacityWatts;
    double sunlightHours;
    double dustPercent;

    int daysSinceCleaning;
};

// ------------------------- Abstract base class -------------------------

class SolarPanel {
private:
    string panelId;
    string location;

    double capacityWatts;
    double sunlightHours;
    double dustPercent;

    int daysSinceCleaning;

protected:
    void validateValues() const {
        if (panelId.empty())
            throw PanelException("Panel ID cannot be blank.");

        if (location.empty())
            throw PanelException("Panel location cannot be blank.");

        if (capacityWatts <= 0 || capacityWatts > 1000000)
            throw PanelException(
                "Panel capacity must be greater than 0 and no more than 1,000,000 W.");

        if (sunlightHours < 0 || sunlightHours > 24)
            throw PanelException(
                "Sunlight hours must be between 0 and 24.");

        if (dustPercent < 0 || dustPercent > 100)
            throw PanelException(
                "Dust level must be between 0 and 100 percent.");

        if (daysSinceCleaning < 0 || daysSinceCleaning > 3650)
            throw PanelException(
                "Days since cleaning must be between 0 and 3650.");
    }

public:
    SolarPanel(const string& id, const string& place, double capacity,
               double sunlight, double dust, int days)
        : panelId(id),
          location(place),
          capacityWatts(capacity),
          sunlightHours(sunlight),
          dustPercent(dust),
          daysSinceCleaning(days) {

        validateValues();
    }

    virtual ~SolarPanel() {}

    const string& getId() const {
        return panelId;
    }

    const string& getLocation() const {
        return location;
    }

    double getCapacity() const {
        return capacityWatts;
    }

    double getSunlightHours() const {
        return sunlightHours;
    }

    double getDust() const {
        return dustPercent;
    }

    int getDaysSinceCleaning() const {
        return daysSinceCleaning;
    }

    void setDust(double value) {
        if (value < 0 || value > 100)
            throw PanelException(
                "Dust level must be between 0 and 100 percent.");

        dustPercent = value;
    }

    void recordCleaning() {
        dustPercent = 0;
        daysSinceCleaning = 0;
    }

    virtual string technology() const = 0;
    virtual double efficiency() const = 0;
    virtual double cleaningThreshold() const = 0;

    virtual unique_ptr<SolarPanel> clone() const = 0;

    double estimateOutput() const {
        return capacityWatts * sunlightHours * efficiency()
             * (1.0 - dustPercent / 100.0) / 1000.0;
    }

    bool needsCleaning() const {
        return dustPercent >= cleaningThreshold()
            || daysSinceCleaning >= 30;
    }

    string cleaningAdvice() const {
        if (needsCleaning())
            return "Cleaning recommended";

        if (dustPercent >= cleaningThreshold() * 0.60)
            return "Plan cleaning soon";

        return "No immediate cleaning required";
    }

    // Phase 3 conversion operators retained for compatibility
    // with the project design.

    operator float() const {
        return static_cast<float>(capacityWatts);
    }

    operator PanelSummary() const {
        PanelSummary summary;

        summary.panelId = panelId;
        summary.technology = technology();
        summary.capacityWatts = capacityWatts;
        summary.estimatedOutputKwh = estimateOutput();
        summary.cleaningStatus = cleaningAdvice();

        return summary;
    }

    bool operator<(const SolarPanel& other) const {
        return estimateOutput() < other.estimateOutput();
    }

    bool operator==(const SolarPanel& other) const {
        return panelId == other.panelId;
    }

    PanelRecord toRecord() const {
        PanelRecord record;

        memset(&record, 0, sizeof(record));

        strncpy(record.panelId, panelId.c_str(),
                sizeof(record.panelId) - 1);

        strncpy(record.location, location.c_str(),
                sizeof(record.location) - 1);

        record.panelType =
            (technology() == "Monocrystalline") ? 1 : 2;

        record.capacityWatts = capacityWatts;
        record.sunlightHours = sunlightHours;
        record.dustPercent = dustPercent;
        record.daysSinceCleaning = daysSinceCleaning;

        return record;
    }

    virtual void display(ostream& output) const {
        output << left << setw(13) << panelId
               << setw(18) << technology()
               << setw(18) << location
               << right << setw(9) << fixed << setprecision(1)
               << capacityWatts
               << setw(9) << sunlightHours
               << setw(9) << dustPercent
               << setw(11) << setprecision(2)
               << estimateOutput()
               << "  " << cleaningAdvice();
    }
};

ostream& operator<<(ostream& output, const SolarPanel& panel) {
    panel.display(output);
    return output;
}

// ------------------------- Derived panel classes -------------------------

class MonocrystallinePanel : public SolarPanel {
public:
    MonocrystallinePanel(const string& id, const string& place,
                         double capacity, double sunlight,
                         double dust, int days)
        : SolarPanel(id, place, capacity, sunlight, dust, days) {}

    string technology() const {
        return "Monocrystalline";
    }

    double efficiency() const {
        return 0.20;
    }

    double cleaningThreshold() const {
        return 35.0;
    }

    unique_ptr<SolarPanel> clone() const {
        return unique_ptr<SolarPanel>(
            new MonocrystallinePanel(*this));
    }
};

class PolycrystallinePanel : public SolarPanel {
public:
    PolycrystallinePanel(const string& id, const string& place,
                         double capacity, double sunlight,
                         double dust, int days)
        : SolarPanel(id, place, capacity, sunlight, dust, days) {}

    string technology() const {
        return "Polycrystalline";
    }

    double efficiency() const {
        return 0.17;
    }

    double cleaningThreshold() const {
        return 30.0;
    }

    unique_ptr<SolarPanel> clone() const {
        return unique_ptr<SolarPanel>(
            new PolycrystallinePanel(*this));
    }
};

// ------------------------- Manager class -------------------------

class SolarManager {
private:
    vector< unique_ptr<SolarPanel> > panels;
    map<string, SolarPanel*> panelIndex;

    AuditLog<AuditEntry> activityLog;

    void rebuildIndex() {
        panelIndex.clear();

        for (vector< unique_ptr<SolarPanel> >::iterator it = panels.begin();
             it != panels.end(); ++it) {

            panelIndex[(*it)->getId()] = it->get();
        }
    }

    void recordActivity(const string& action, const string& details) {
        AuditEntry entry;

        entry.dateTime = currentDateTime();
        entry.action = action;
        entry.details = details;

        activityLog.add(entry);
    }

public:
    SolarManager() {}

    SolarManager(const SolarManager&) = delete;
    SolarManager& operator=(const SolarManager&) = delete;

    size_t size() const {
        return panels.size();
    }

    void addPanel(unique_ptr<SolarPanel> panel,
                  bool logActivity = true) {

        if (!panel)
            throw PanelException("Invalid panel object.");

        if (panels.size() >= MAX_PANELS)
            throw PanelException(
                "The register has reached its maximum capacity of 100 panels.");

        if (panelIndex.find(panel->getId()) != panelIndex.end())
            throw DuplicatePanelException(panel->getId());

        string id = panel->getId();

        panels.push_back(std::move(panel));

        panelIndex[id] = panels.back().get();

        if (logActivity)
            recordActivity("Panel registered", id);
    }

    SolarPanel* findPanel(const string& id) const {
        map<string, SolarPanel*>::const_iterator found =
            panelIndex.find(id);

        return (found == panelIndex.end()) ? NULL : found->second;
    }

    SolarPanel& requirePanel(const string& id) const {
        SolarPanel* panel = findPanel(id);

        if (panel == NULL)
            throw PanelNotFoundException(id);

        return *panel;
    }

    void updateDust(const string& id, double dust) {
        SolarPanel& panel = requirePanel(id);

        panel.setDust(dust);

        recordActivity("Dust updated",
                       id + " - " + to_string(dust) + "%");
    }

    void cleanPanel(const string& id) {
        SolarPanel& panel = requirePanel(id);

        panel.recordCleaning();

        recordActivity("Panel cleaned", id);
    }

    void removePanel(const string& id) {
        vector< unique_ptr<SolarPanel> >::iterator newEnd =
            remove_if(panels.begin(), panels.end(),
                [&id](const unique_ptr<SolarPanel>& panel) {
                    return panel->getId() == id;
                });

        if (newEnd == panels.end())
            throw PanelNotFoundException(id);

        panels.erase(newEnd, panels.end());

        rebuildIndex();

        recordActivity("Panel removed", id);
    }

    void listPanels() const {
        if (panels.empty()) {
            cout << "No panels are currently registered.\n";
            return;
        }

        cout << "\nREGISTERED PANEL DETAILS\n";

        cout << left << setw(13) << "Panel ID"
             << setw(18) << "Technology"
             << setw(18) << "Location"
             << right << setw(9) << "Capacity"
             << setw(9) << "Sun Hrs"
             << setw(9) << "Dust %"
             << setw(11) << "Output"
             << "  Maintenance\n";

        cout << string(116, '-') << '\n';

        for_each(panels.begin(), panels.end(),
            [](const unique_ptr<SolarPanel>& panel) {
                cout << *panel << '\n';
            });

        cout << "\nOutput is an indicative daily estimate in kWh.\n";
    }

    void showPanel(const string& id) const {
        const SolarPanel& panel = requirePanel(id);

        PanelSummary summary =
            static_cast<PanelSummary>(panel);

        cout << "\nPANEL SUMMARY\n";

        cout << "Panel ID          : " << summary.panelId << '\n';
        cout << "Technology        : " << summary.technology << '\n';
        cout << "Location          : " << panel.getLocation() << '\n';
        cout << "Capacity          : " << summary.capacityWatts << " W\n";
        cout << "Sunlight hours    : " << panel.getSunlightHours()
             << " hours\n";
        cout << "Dust level        : " << panel.getDust() << "%\n";
        cout << "Days since clean  : " << panel.getDaysSinceCleaning() << '\n';

        cout << "Estimated output  : " << fixed << setprecision(2)
             << summary.estimatedOutputKwh << " kWh/day\n";

        cout << "Maintenance       : "
             << summary.cleaningStatus << '\n';
    }

    void comparePanels(const string& firstId,
                       const string& secondId) const {

        const SolarPanel& first = requirePanel(firstId);
        const SolarPanel& second = requirePanel(secondId);

        cout << "\nPANEL COMPARISON\n";

        cout << firstId << " : " << fixed << setprecision(2)
             << first.estimateOutput() << " kWh/day\n";

        cout << secondId << " : "
             << second.estimateOutput() << " kWh/day\n";

        if (first == second) {
            cout << "Both IDs refer to the same panel.\n";
        }
        else if (first < second) {
            cout << secondId
                 << " has the higher estimated daily output.\n";
        }
        else {
            cout << firstId
                 << " has the higher estimated daily output.\n";
        }

        float firstCapacity = static_cast<float>(first);

        cout << "Capacity of " << firstId
             << " after float conversion: "
             << firstCapacity << " W\n";
    }

    void maintenanceReview() const {
        vector<SolarPanel*> allPanelPointers;

        for (vector< unique_ptr<SolarPanel> >::const_iterator it =
             panels.begin(); it != panels.end(); ++it) {

            allPanelPointers.push_back(it->get());
        }

        vector<SolarPanel*> duePanels;

        copy_if(allPanelPointers.begin(), allPanelPointers.end(),
                back_inserter(duePanels),
            [](const SolarPanel* panel) {
                return panel->needsCleaning();
            });

        size_t dueCount = static_cast<size_t>(
            count_if(panels.begin(), panels.end(),
                [](const unique_ptr<SolarPanel>& panel) {
                    return panel->needsCleaning();
                }));

        cout << "\nMAINTENANCE REVIEW\n";

        cout << "Panels registered : " << panels.size() << '\n';
        cout << "Cleaning due      : " << dueCount << '\n';

        if (duePanels.empty()) {
            cout << "No panels currently meet the cleaning criteria.\n";
            return;
        }

        cout << "\nPanels requiring attention:\n";

        for_each(duePanels.begin(), duePanels.end(),
            [](const SolarPanel* panel) {
                cout << " - " << panel->getId()
                     << " (" << panel->technology()
                     << "): " << panel->cleaningAdvice() << '\n';
            });
    }

    void sortByOutput() {
        sort(panels.begin(), panels.end(),
            [](const unique_ptr<SolarPanel>& first,
               const unique_ptr<SolarPanel>& second) {
                return *second < *first;
            });

        rebuildIndex();

        recordActivity("Register sorted",
                       "Highest estimated output first");

        cout << "Panel register sorted by estimated daily output.\n";
    }

    void dashboard() const {
        if (panels.empty()) {
            cout << "No panel data is available for the system summary.\n";
            return;
        }

        size_t monoCount = static_cast<size_t>(
            count_if(panels.begin(), panels.end(),
                [](const unique_ptr<SolarPanel>& panel) {
                    return panel->technology() == "Monocrystalline";
                }));

        size_t polyCount = panels.size() - monoCount;

        double totalOutput = 0;

        for_each(panels.begin(), panels.end(),
            [&totalOutput](const unique_ptr<SolarPanel>& panel) {
                totalOutput += panel->estimateOutput();
            });

        vector< unique_ptr<SolarPanel> >::const_iterator best =
            max_element(panels.begin(), panels.end(),
                [](const unique_ptr<SolarPanel>& first,
                   const unique_ptr<SolarPanel>& second) {
                    return first->estimateOutput()
                         < second->estimateOutput();
                });

        size_t due = static_cast<size_t>(
            count_if(panels.begin(), panels.end(),
                [](const unique_ptr<SolarPanel>& panel) {
                    return panel->needsCleaning();
                }));

        cout << "\nSYSTEM OVERVIEW\n";

        cout << "Total registered panels       : "
             << panels.size() << '\n';

        cout << "Monocrystalline panels        : "
             << monoCount << '\n';

        cout << "Polycrystalline panels        : "
             << polyCount << '\n';

        cout << "Combined estimated output     : "
             << fixed << setprecision(2)
             << totalOutput << " kWh/day\n";

        cout << "Panels requiring cleaning     : "
             << due << '\n';

        cout << "Highest-output panel          : "
             << (*best)->getId()
             << " (" << (*best)->estimateOutput()
             << " kWh/day)\n";

        cout << "Activity entries this session : "
             << activityLog.size() << '\n';
    }

    void showActivity() const {
        activityLog.display();
    }

    void save() const {
        ofstream output(DATA_FILE, ios::binary | ios::trunc);

        if (!output)
            throw StorageException(
                "Unable to open the data file for saving.");

        FileHeader header;

        memset(&header, 0, sizeof(header));

        memcpy(header.magic, "SPPLAN4", 7);

        header.version = FILE_VERSION;

        header.recordCount =
            static_cast<uint32_t>(panels.size());

        output.write(reinterpret_cast<const char*>(&header),
                     sizeof(header));

        for (vector< unique_ptr<SolarPanel> >::const_iterator it =
             panels.begin(); it != panels.end(); ++it) {

            PanelRecord record = (*it)->toRecord();

            output.write(reinterpret_cast<const char*>(&record),
                         sizeof(record));
        }

        output.flush();

        if (!output)
            throw StorageException(
                "A write error occurred while saving panel records.");

        output.close();

        if (!output)
            throw StorageException(
                "The data file could not be closed cleanly.");
    }

    void load() {
        ifstream input(DATA_FILE, ios::binary);

        if (!input)
            return; // First run: there is no data file yet.

        try {
            FileHeader header;

            input.read(reinterpret_cast<char*>(&header),
                       sizeof(header));

            if (!input)
                throw StorageException(
                    "The data file header is incomplete.");

            if (strncmp(header.magic, "SPPLAN4", 7) != 0)
                throw StorageException(
                    "The selected file is not a Phase 4 panel data file.");

            if (header.version != FILE_VERSION)
                throw StorageException(
                    "The panel data file version is not supported by this program.");

            if (header.recordCount > MAX_PANELS)
                throw StorageException(
                    "The data file contains more records than the application permits.");

            panels.clear();
            panelIndex.clear();

            for (uint32_t i = 0; i < header.recordCount; ++i) {
                PanelRecord record;

                input.read(reinterpret_cast<char*>(&record),
                           sizeof(record));

                if (!input)
                    throw StorageException(
                        "A panel record is incomplete or corrupted.");

                record.panelId[sizeof(record.panelId) - 1] = '\0';
                record.location[sizeof(record.location) - 1] = '\0';

                unique_ptr<SolarPanel> panel;

                if (record.panelType == 1) {
                    panel.reset(new MonocrystallinePanel(
                        record.panelId,
                        record.location,
                        record.capacityWatts,
                        record.sunlightHours,
                        record.dustPercent,
                        record.daysSinceCleaning));
                }
                else if (record.panelType == 2) {
                    panel.reset(new PolycrystallinePanel(
                        record.panelId,
                        record.location,
                        record.capacityWatts,
                        record.sunlightHours,
                        record.dustPercent,
                        record.daysSinceCleaning));
                }
                else {
                    throw StorageException(
                        "A saved panel has an unknown technology code.");
                }

                addPanel(std::move(panel), false);
            }

            recordActivity("Data loaded",
                to_string(panels.size()) + " panel record(s)");
        }
        catch (const PanelException&) {
            throw; // Preserve the original project-specific error for main().
        }
        catch (const exception& error) {
            throw StorageException(
                string("Unable to restore panel data: ") + error.what());
        }
    }
};

// ------------------------- User interface helpers -------------------------

void showMenu() {
    cout << "\n============================================================\n";
    cout << "          SOLAR PANEL OUTPUT AND CLEANING PLANNER\n";
    cout << "============================================================\n";

    cout << "  1. Register a new panel\n";
    cout << "  2. View registered panels\n";
    cout << "  3. Find panel details\n";
    cout << "  4. Update dust reading\n";
    cout << "  5. Record panel cleaning\n";
    cout << "  6. Compare two panels\n";
    cout << "  7. Review cleaning requirements\n";
    cout << "  8. Sort panels by estimated output\n";
    cout << "  9. View system overview\n";
    cout << " 10. View this session's activity\n";
    cout << " 11. Remove a panel\n";
    cout << " 12. Save and exit\n";

    cout << "------------------------------------------------------------\n";
}

unique_ptr<SolarPanel> createPanelFromInput() {
    cout << "\nNEW PANEL REGISTRATION\n";

    string id = readText("Panel ID: ");
    string location = readText("Installation location: ");

    cout << "Panel technology\n";
    cout << "  1. Monocrystalline\n";
    cout << "  2. Polycrystalline\n";

    int type = readNumber<int>("Select technology: ", 1, 2);

    double capacity =
        readNumber<double>("Rated capacity (W): ", 1.0, 1000000.0);

    double sunlight =
        readNumber<double>("Average sunlight hours per day: ", 0.0, 24.0);

    double dust =
        readNumber<double>("Current dust level (%): ", 0.0, 100.0);

    int days =
        readNumber<int>("Days since last cleaning: ", 0, 3650);

    if (type == 1) {
        return unique_ptr<SolarPanel>(
            new MonocrystallinePanel(
                id, location, capacity, sunlight, dust, days));
    }

    return unique_ptr<SolarPanel>(
        new PolycrystallinePanel(
            id, location, capacity, sunlight, dust, days));
}

void runApplication(SolarManager& manager) {
    bool running = true;

    while (running) {
        showMenu();

        int choice = readNumber<int>("Enter option (1-12): ", 1, 12);

        try {
            switch (choice) {
                case 1: {
                    unique_ptr<SolarPanel> panel =
                        createPanelFromInput();

                    string id = panel->getId();

                    manager.addPanel(std::move(panel));

                    cout << "Panel " << id
                         << " has been registered successfully.\n";

                    break;
                }

                case 2:
                    manager.listPanels();
                    break;

                case 3:
                    manager.showPanel(readText("Enter panel ID: "));
                    break;

                case 4: {
                    string id = readText("Enter panel ID: ");

                    double dust = readNumber<double>(
                        "Enter updated dust level (%): ", 0.0, 100.0);

                    manager.updateDust(id, dust);

                    cout << "Dust reading updated.\n";
                    break;
                }

                case 5: {
                    string id = readText("Enter panel ID: ");

                    manager.cleanPanel(id);

                    cout << "Cleaning activity recorded; "
                         << "dust level reset to 0%.\n";

                    break;
                }

                case 6: {
                    string first = readText("First panel ID: ");
                    string second = readText("Second panel ID: ");

                    manager.comparePanels(first, second);

                    break;
                }

                case 7:
                    manager.maintenanceReview();
                    break;

                case 8:
                    manager.sortByOutput();
                    manager.listPanels();
                    break;

                case 9:
                    manager.dashboard();
                    break;

                case 10:
                    manager.showActivity();
                    break;

                case 11: {
                    string id =
                        readText("Enter panel ID to remove: ");

                    string confirmation =
                        readText("Confirm removal? (Y/N): ");

                    if (confirmation == "Y" || confirmation == "y" ||
                        confirmation == "YES" || confirmation == "yes") {

                        manager.removePanel(id);

                        cout << "Panel " << id
                             << " has been removed from the register.\n";
                    }
                    else {
                        cout << "Removal cancelled. "
                             << "No panel data was changed.\n";
                    }

                    break;
                }

                case 12:
                    manager.save();

                    cout << "Panel register saved to "
                         << DATA_FILE << ".\n";

                    cout << "Session closed. Thank you.\n";

                    running = false;
                    break;
            }
        }
        catch (const DuplicatePanelException& error) {
            cerr << "Registration not completed: "
                 << error.what() << '\n';
        }
        catch (const PanelNotFoundException& error) {
            cerr << "Request not completed: "
                 << error.what() << '\n';
        }
        catch (const StorageException& error) {
            cerr << "File operation issue: "
                 << error.what() << '\n';
        }
        catch (const PanelException& error) {
            cerr << "Unable to complete the request: "
                 << error.what() << '\n';
        }
        catch (const exception& error) {
            cerr << "Unexpected error: "
                 << error.what() << '\n';
        }
    }
}

// ------------------------- Main function -------------------------

int main() {
    SolarManager manager;

    try {
        manager.load();

        cout << "Solar Panel Planner is ready. "
             << manager.size()
             << " saved panel(s) loaded.\n";

        runApplication(manager);
    }
    catch (const StorageException& error) {
        cerr << "The saved data could not be loaded: "
             << error.what() << '\n';

        cerr << "No changes have been made to the existing data file.\n";

        return 1;
    }
    catch (const InputException& error) {
        cerr << "Input ended unexpectedly: "
             << error.what() << '\n';

        return 1;
    }
    catch (const exception& error) {
        cerr << "Application could not continue: "
             << error.what() << '\n';

        return 1;
    }

    return 0;
}