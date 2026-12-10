#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <cmath>
#include <cstring>
#include <fstream>

using namespace std;

// Phase 2: Unit III - constructors, destructors and binary file handling.
const char DATA_FILE[] = "solar_panels.dat";
const int TEXT_SIZE = 64;
const float PERFORMANCE_FACTOR = 0.80f;

enum PanelStatus { ACTIVE = 1, INACTIVE = 2, UNDER_MAINTENANCE = 3 };

struct PanelLocation { int rooftopNumber; char direction[TEXT_SIZE]; };

// Fixed-size record: never write std::string objects directly to a binary file.
struct PanelRecord {
    char panelID[TEXT_SIZE];
    char panelName[TEXT_SIZE];
    char panelType[TEXT_SIZE];
    int rooftopNumber;
    char direction[TEXT_SIZE];
    float capacityWatts;
    float dustLevel;
    int cleaningIntervalDays;
    int daysSinceLastCleaning;
    int status;
    float lastEstimatedOutput;
    int outputEstimateCount;
};

void clearLine() { cin.ignore(numeric_limits<streamsize>::max(), '\n'); }
int readInt(const string& prompt, int low, int high) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x && x >= low && x <= high) { clearLine(); return x; }
        cout << "Invalid input. Enter a value from " << low << " to " << high << ".\n";
        cin.clear(); clearLine();
    }
}
float readFloat(const string& prompt, float low, float high) {
    float x;
    while (true) {
        cout << prompt;
        if (cin >> x && isfinite(x) && x >= low && x <= high) { clearLine(); return x; }
        cout << "Invalid input. Enter a number from " << low << " to " << high << ".\n";
        cin.clear(); clearLine();
    }
}
string readText(const string& prompt) {
    string s;
    while (true) { cout << prompt; getline(cin, s); if (!s.empty()) return s; cout << "Value cannot be blank.\n"; }
}
string optionalText(const string& prompt, const string& current) {
    cout << prompt << " [" << current << "] (Enter keeps current): ";
    string s; getline(cin, s); return s.empty() ? current : s;
}
void copyText(char* dest, size_t size, const string& src) {
    if (!size) return;
    strncpy(dest, src.c_str(), size - 1);
    dest[size - 1] = '\0';
}
string fromText(const char* src, size_t size) {
    size_t n = 0; while (n < size && src[n]) ++n; return string(src, n);
}

class SolarPanel {
private:
    string panelID, panelName, panelType;
    PanelLocation location;
    float capacityWatts, dustLevel;
    int cleaningIntervalDays, daysSinceLastCleaning;
    PanelStatus status;
    float lastEstimatedOutput;
    int outputEstimateCount;

    string statusName() const {
        if (status == ACTIVE) return "Active";
        if (status == INACTIVE) return "Inactive";
        if (status == UNDER_MAINTENANCE) return "Under Maintenance";
        return "Unknown";
    }
public:
    // Default constructor.
    SolarPanel() : capacityWatts(0), dustLevel(0), cleaningIntervalDays(30),
        daysSinceLastCleaning(0), status(INACTIVE), lastEstimatedOutput(0), outputEstimateCount(0) {
        location.rooftopNumber = 0; copyText(location.direction, TEXT_SIZE, "Not specified");
    }
    // Parameterized constructor and member initializer list.
    SolarPanel(const string& id, const string& name, const string& type, int roof,
        const string& direction, float capacity, float dust, int interval, int days, PanelStatus st)
        : panelID(id), panelName(name), panelType(type), capacityWatts(capacity), dustLevel(dust),
          cleaningIntervalDays(interval), daysSinceLastCleaning(days), status(st),
          lastEstimatedOutput(0), outputEstimateCount(0) {
        location.rooftopNumber = roof; copyText(location.direction, TEXT_SIZE, direction);
    }
    // Copy constructor.
    SolarPanel(const SolarPanel& p)
        : panelID(p.panelID), panelName(p.panelName), panelType(p.panelType),
          capacityWatts(p.capacityWatts), dustLevel(p.dustLevel),
          cleaningIntervalDays(p.cleaningIntervalDays), daysSinceLastCleaning(p.daysSinceLastCleaning),
          status(p.status), lastEstimatedOutput(p.lastEstimatedOutput), outputEstimateCount(p.outputEstimateCount) {
        location.rooftopNumber = p.location.rooftopNumber;
        copyText(location.direction, TEXT_SIZE, fromText(p.location.direction, TEXT_SIZE));
    }
    // No manually allocated resource is owned; declared to demonstrate object lifetime.
    ~SolarPanel() {}

    string getID() const { return panelID; }
    float getDust() const { return dustLevel; }
    float getCapacity() const { return capacityWatts; }
    int getInterval() const { return cleaningIntervalDays; }
    int getDays() const { return daysSinceLastCleaning; }
    PanelStatus getStatus() const { return status; }

    void input() {
        cout << "\n--- Register Solar Panel ---\n";
        panelID = readText("Unique panel ID: ");
        panelName = readText("Panel name: ");
        panelType = readText("Panel type: ");
        location.rooftopNumber = readInt("Rooftop number: ", 1, 10000);
        copyText(location.direction, TEXT_SIZE, readText("Direction: "));
        capacityWatts = readFloat("Capacity (W): ", 1, 1000000);
        dustLevel = readFloat("Dust level (0-100%): ", 0, 100);
        cleaningIntervalDays = readInt("Cleaning interval (days): ", 1, 3650);
        daysSinceLastCleaning = readInt("Days since cleaning: ", 0, 36500);
        status = static_cast<PanelStatus>(readInt("Status (1=Active, 2=Inactive, 3=Under Maintenance): ", 1, 3));
        lastEstimatedOutput = 0; outputEstimateCount = 0;
    }
    void update() {
        panelName = optionalText("Panel name", panelName);
        panelType = optionalText("Panel type", panelType);
        copyText(location.direction, TEXT_SIZE, optionalText("Direction", fromText(location.direction, TEXT_SIZE)));
        if (readInt("Change rooftop? (1/0): ", 0, 1)) location.rooftopNumber = readInt("New rooftop: ", 1, 10000);
        if (readInt("Change capacity? (1/0): ", 0, 1)) capacityWatts = readFloat("New capacity: ", 1, 1000000);
        if (readInt("Change dust? (1/0): ", 0, 1)) dustLevel = readFloat("New dust: ", 0, 100);
        if (readInt("Change cleaning interval? (1/0): ", 0, 1)) cleaningIntervalDays = readInt("New interval: ", 1, 3650);
        if (readInt("Change days since cleaning? (1/0): ", 0, 1)) daysSinceLastCleaning = readInt("New days: ", 0, 36500);
        if (readInt("Change status? (1/0): ", 0, 1)) status = static_cast<PanelStatus>(readInt("New status (1-3): ", 1, 3));
    }
    float estimate(float sunlightHours) {
        lastEstimatedOutput = capacityWatts * sunlightHours * PERFORMANCE_FACTOR / 1000.0f;
        ++outputEstimateCount; return lastEstimatedOutput;
    }
    void setDust(float d) { dustLevel = d; }
    void markCleaned() { dustLevel = 0; daysSinceLastCleaning = 0; }
    string recommendation() const {
        if (status == INACTIVE) return "Inactive: inspect before cleaning.";
        if (status == UNDER_MAINTENANCE) return "Under maintenance: coordinate with service staff.";
        if (dustLevel > 60) return "Highly recommended: clean soon.";
        if (dustLevel > 40) return "Cleaning recommended: dust is elevated.";
        if (dustLevel > 20) return "Monitor and recheck dust level.";
        return "No immediate cleaning indicated.";
    }
    void display() const {
        cout << left << setw(12) << panelID << setw(19) << panelName << setw(17) << panelType
             << setw(10) << capacityWatts << setw(9) << dustLevel << setw(19) << statusName()
             << "Roof " << location.rooftopNumber << " (" << fromText(location.direction, TEXT_SIZE) << ")\n";
    }
    void details() const {
        cout << "\nPanel ID: " << panelID << "\nName: " << panelName << "\nType: " << panelType
             << "\nLocation: Rooftop " << location.rooftopNumber << ", " << fromText(location.direction, TEXT_SIZE)
             << "\nCapacity: " << capacityWatts << " W\nDust: " << dustLevel << "%\nCleaning interval: "
             << cleaningIntervalDays << " days\nDays since cleaning: " << daysSinceLastCleaning
             << "\nStatus: " << statusName() << "\nLast output estimate: " << lastEstimatedOutput
             << " kWh\nEstimate count: " << outputEstimateCount << "\nAdvice: " << recommendation() << '\n';
    }
    PanelRecord toRecord() const {
        PanelRecord r; memset(&r, 0, sizeof(r));
        copyText(r.panelID, TEXT_SIZE, panelID); copyText(r.panelName, TEXT_SIZE, panelName);
        copyText(r.panelType, TEXT_SIZE, panelType); r.rooftopNumber = location.rooftopNumber;
        copyText(r.direction, TEXT_SIZE, fromText(location.direction, TEXT_SIZE));
        r.capacityWatts = capacityWatts; r.dustLevel = dustLevel;
        r.cleaningIntervalDays = cleaningIntervalDays; r.daysSinceLastCleaning = daysSinceLastCleaning;
        r.status = static_cast<int>(status); r.lastEstimatedOutput = lastEstimatedOutput;
        r.outputEstimateCount = outputEstimateCount; return r;
    }
    static SolarPanel fromRecord(const PanelRecord& r) {
        SolarPanel p(fromText(r.panelID, TEXT_SIZE), fromText(r.panelName, TEXT_SIZE),
            fromText(r.panelType, TEXT_SIZE), r.rooftopNumber, fromText(r.direction, TEXT_SIZE),
            r.capacityWatts, r.dustLevel, r.cleaningIntervalDays, r.daysSinceLastCleaning,
            static_cast<PanelStatus>(r.status));
        p.lastEstimatedOutput = r.lastEstimatedOutput; p.outputEstimateCount = r.outputEstimateCount;
        return p;
    }
};

class SolarManager {
private:
    string fileName;
    int addsThisRun, updatesThisRun;
    long countRecords() const {
        ifstream in(fileName.c_str(), ios::binary | ios::ate);
        if (!in) return 0;
        streamoff bytes = in.tellg();
        if (bytes < 0) return 0;
        if (bytes % static_cast<streamoff>(sizeof(PanelRecord)) != 0)
            cout << "Warning: data file contains an incomplete trailing record.\n";
        return static_cast<long>(bytes / sizeof(PanelRecord));
    }
    long findIndex(const string& id, PanelRecord* result = NULL) const {
        ifstream in(fileName.c_str(), ios::binary);
        if (!in) return -1;
        PanelRecord r; long index = 0;
        while (in.read(reinterpret_cast<char*>(&r), sizeof(r))) {
            if (fromText(r.panelID, TEXT_SIZE) == id) { if (result) *result = r; return index; }
            ++index;
        }
        return -1;
    }
    bool readAt(long index, PanelRecord& record) const {
        ifstream file(fileName.c_str(), ios::binary);
        if (!file) return false;
        file.seekg(index * static_cast<long>(sizeof(PanelRecord)), ios::beg);
        if (!file) return false;
        file.read(reinterpret_cast<char*>(&record), sizeof(record));
        return file.gcount() == static_cast<streamsize>(sizeof(record));
    }
    bool writeAt(long index, const PanelRecord& r) {
        fstream file(fileName.c_str(), ios::binary | ios::in | ios::out);
        if (!file) return false;
        file.seekp(index * static_cast<long>(sizeof(PanelRecord)), ios::beg);
        if (!file) return false;
        file.write(reinterpret_cast<const char*>(&r), sizeof(r)); file.flush();
        return file.good();
    }
    void header() const {
        cout << left << setw(12) << "ID" << setw(19) << "Name" << setw(17) << "Type"
             << setw(10) << "Watts" << setw(9) << "Dust" << setw(19) << "Status" << "Location\n"
             << string(105, '-') << '\n';
    }
public:
    // Manager constructor uses an initializer list and ensures a data file exists.
    SolarManager() : fileName("solar_panels.dat"), addsThisRun(0), updatesThisRun(0) {
        ifstream test(fileName.c_str(), ios::binary);
        if (!test) { ofstream create(fileName.c_str(), ios::binary); }
    }
    // File streams are local objects and close automatically on scope exit.
    ~SolarManager() {}

    void registerPanel() {
        SolarPanel p; p.input();
        if (findIndex(p.getID()) >= 0) { cout << "Duplicate Panel ID. Registration cancelled.\n"; return; }
        PanelRecord r = p.toRecord();
        ofstream out(fileName.c_str(), ios::binary | ios::app);
        if (!out) { cout << "Could not open data file for writing.\n"; return; }
        out.write(reinterpret_cast<const char*>(&r), sizeof(r)); out.close();
        if (!out) cout << "Write failed; record was not confirmed.\n";
        else { ++addsThisRun; cout << "Panel saved permanently in " << fileName << ".\n"; }
    }
    void viewAll() const {
        ifstream in(fileName.c_str(), ios::binary);
        if (!in) { cout << "Could not open data file.\n"; return; }
        PanelRecord r; long n = 0; header();
        while (in.read(reinterpret_cast<char*>(&r), sizeof(r))) { SolarPanel::fromRecord(r).display(); ++n; }
        cout << "Total complete records: " << n << '\n';
    }
    void search() const {
        string id = readText("Panel ID to search: "); PanelRecord r;
        long index = findIndex(id, &r);
        if (index < 0) { cout << "Panel not found.\n"; return; }
        cout << "Found at record index " << index << ".\n"; SolarPanel::fromRecord(r).details();
    }
    void update() {
        string id = readText("Panel ID to update: "); PanelRecord r;
        long index = findIndex(id, &r);
        if (index < 0 || !readAt(index, r)) { cout << "Panel not found or record could not be read.\n"; return; }
        SolarPanel p = SolarPanel::fromRecord(r); p.details();
        cout << "\nEnter changed details (Panel ID remains unchanged).\n"; p.update();
        if (writeAt(index, p.toRecord())) { ++updatesThisRun; cout << "Updated in place using seekp().\n"; }
        else cout << "Record update failed.\n";
    }
    void outputEstimate() {
        string id = readText("Panel ID: "); PanelRecord r; long index = findIndex(id, &r);
        if (index < 0) { cout << "Panel not found.\n"; return; }
        SolarPanel p = SolarPanel::fromRecord(r);
        if (p.getStatus() != ACTIVE) { cout << "Only active panels can be estimated.\n"; return; }
        float hours = readFloat("Effective sunlight hours (0-24): ", 0, 24);
        cout << fixed << setprecision(2) << "Estimated output: " << p.estimate(hours) << " kWh\n";
        if (writeAt(index, p.toRecord())) cout << "Estimate history saved.\n";
        else cout << "Estimate calculated but could not be saved.\n";
    }
    void cleaningStatus() const {
        string id = readText("Panel ID: "); PanelRecord r;
        if (findIndex(id, &r) < 0) { cout << "Panel not found.\n"; return; }
        SolarPanel p = SolarPanel::fromRecord(r); p.details();
        cout << "Interval alert: " << (p.getDays() >= p.getInterval() ? "DUE" : "Not yet due") << '\n';
    }
    void updateDust() {
        string id = readText("Panel ID: "); PanelRecord r; long index = findIndex(id, &r);
        if (index < 0) { cout << "Panel not found.\n"; return; }
        SolarPanel p = SolarPanel::fromRecord(r); p.setDust(readFloat("New dust level (0-100%): ", 0, 100));
        cout << (writeAt(index, p.toRecord()) ? "Dust level saved.\n" : "Save failed.\n");
    }
    void markCleaned() {
        string id = readText("Panel ID: "); PanelRecord r; long index = findIndex(id, &r);
        if (index < 0) { cout << "Panel not found.\n"; return; }
        SolarPanel p = SolarPanel::fromRecord(r); p.markCleaned();
        cout << (writeAt(index, p.toRecord()) ? "Cleaning event saved.\n" : "Save failed.\n");
    }
    void statistics() const {
        ifstream in(fileName.c_str(), ios::binary); if (!in) { cout << "Cannot open file.\n"; return; }
        PanelRecord r; long total=0; int active=0, inactive=0, maintenance=0, due=0;
        double dust=0, capacity=0;
        while (in.read(reinterpret_cast<char*>(&r), sizeof(r))) {
            ++total; dust += r.dustLevel; capacity += r.capacityWatts;
            if (r.status == ACTIVE) ++active; else if (r.status == INACTIVE) ++inactive; else ++maintenance;
            if (r.dustLevel > 40 || r.daysSinceLastCleaning >= r.cleaningIntervalDays) ++due;
        }
        if (!total) { cout << "No records available.\n"; return; }
        cout << "\nTotal panels: " << total << "\nActive: " << active << "\nInactive: " << inactive
             << "\nUnder maintenance: " << maintenance << "\nCleaning flagged: " << due
             << fixed << setprecision(2) << "\nAverage dust: " << dust/total << "%\nCombined capacity: " << capacity
             << " W\nAdds this run: " << addsThisRun << "\nUpdates this run: " << updatesThisRun << '\n';
    }
    void fileInfo() const {
        cout << "\nFile: " << fileName << "\nRecord size: " << sizeof(PanelRecord)
             << " bytes\nRecord count: " << countRecords()
             << "\nFormat: fixed-size binary records\nSearch: sequential by Panel ID"
             << "\nUpdate: seekp(record index * record size)\n";
    }
    void run() {
        int choice;
        do {
            cout << "\n===============================================\n"
                 << "   SOLAR PANEL OUTPUT & CLEANING PLANNER\n"
                 << "                 PHASE 2\n"
                 << "===============================================\n"
                 << "1. Register and save panel\n2. View all saved panels\n3. Search panel by ID\n"
                 << "4. Update panel (random file position)\n5. Calculate and save output estimate\n"
                 << "6. Check cleaning status\n7. Update dust level\n8. Mark panel as cleaned\n"
                 << "9. View persistent statistics\n10. View binary file information\n0. Exit\n";
            choice = readInt("Choice: ", 0, 10);
            switch (choice) {
                case 1: registerPanel(); break; case 2: viewAll(); break; case 3: search(); break;
                case 4: update(); break; case 5: outputEstimate(); break; case 6: cleaningStatus(); break;
                case 7: updateDust(); break; case 8: markCleaned(); break; case 9: statistics(); break;
                case 10: fileInfo(); break; case 0: cout << "Records remain saved in " << fileName << ".\n"; break;
            }
        } while (choice != 0);
    }
};

int main() { SolarManager manager; manager.run(); return 0; }
