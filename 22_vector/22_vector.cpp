#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <iomanip>
using namespace std;

struct Time {
    short h, m, s;

    bool operator<(const Time& other) const {
        if (h != other.h) return h < other.h;
        if (m != other.m) return m < other.m;
        return s < other.s;
    }
};

class Train {
private:
    int number;
    Time departureTime;
    string destination;

public:
    Train() : number(0), departureTime{ 0, 0, 0 }, destination("") {}
    Train(int num, Time time, string dest) : number(num), departureTime(time), destination(dest) {}

    int getNumber() const { return number; }
    Time getDepartureTime() const { return departureTime; }
    string getDestination() const { return destination; }

    void setDepartureTime(Time newTime) { departureTime = newTime; }

    void print() const {
        cout << "Train #" << number << " | Destination: " << destination << " | Departure: "
            << setfill('0') << setw(2) << departureTime.h << ":"
            << setfill('0') << setw(2) << departureTime.m << ":"
            << setfill('0') << setw(2) << departureTime.s << "\n";
    }

    bool operator<(const Train& other) const {
        return departureTime < other.departureTime;
    }

    friend ostream& operator<<(ostream& os, const Train& train) {
        os << train.number << "\n"
            << train.departureTime.h << " " << train.departureTime.m << " " << train.departureTime.s << "\n"
            << train.destination << "\n";
        return os;
    }

    friend istream& operator>>(istream& is, Train& train) {
        if (!(is >> train.number >> train.departureTime.h >> train.departureTime.m >> train.departureTime.s)) {
            return is;
        }
        is.ignore();
        getline(is, train.destination);
        return is;
    }
};

class Railway {
private:
    vector<Train> trains;

public:
    void addTrain(const Train& train) {
        trains.push_back(train);
    }

    void showAll() const {
        if (trains.empty()) {
            cout << "No trains in the system.\n";
            return;
        }
        for (size_t i = 0; i < trains.size(); ++i) {
            trains[i].print();
        }
    }

    void showByNumber(int number) const {
        for (size_t i = 0; i < trains.size(); ++i) {
            if (trains[i].getNumber() == number) {
                trains[i].print();
                return;
            }
        }
        cout << "Train #" << number << " not found.\n";
    }

    void editDepartureTime(int number, Time newTime) {
        for (size_t i = 0; i < trains.size(); ++i) {
            if (trains[i].getNumber() == number) {
                trains[i].setDepartureTime(newTime);
                cout << "Departure time updated for train #" << number << ".\n";
                return;
            }
        }
        cout << "Train #" << number << " not found.\n";
    }

    void sortByDepartureTime() {
        sort(trains.begin(), trains.end());
        cout << "Trains sorted by departure time.\n";
    }

    void showByDestination(const string& destination) const {
        bool found = false;
        for (size_t i = 0; i < trains.size(); ++i) {
            if (trains[i].getDestination() == destination) {
                trains[i].print();
                found = true;
            }
        }
        if (!found) {
            cout << "No trains found heading to " << destination << ".\n";
        }
    }

    void saveToFile(const string& filename) const {
        ofstream outFile(filename);
        if (!outFile.is_open()) {
            cout << "Error opening file for writing.\n";
            return;
        }
        for (size_t i = 0; i < trains.size(); ++i) {
            outFile << trains[i];
        }
        outFile.close();
        cout << "Data saved to " << filename << ".\n";
    }

    void loadFromFile(const string& filename) {
        ifstream inFile(filename);
        if (!inFile.is_open()) {
            cout << "Error opening file for reading.\n";
            return;
        }
        trains.clear();
        Train temp;
        while (inFile >> temp) {
            trains.push_back(temp);
        }
        inFile.close();
        cout << "Data loaded from " << filename << ".\n";
    }
};

int main() {
    Railway railway;
    int choice;

    while (true) {
        cout << "\n=== RAILWAY STATION SYSTEM ===\n"
            << "1. Add train\n"
            << "2. Show all trains\n"
            << "3. Find train by number\n"
            << "4. Edit departure time\n"
            << "5. Sort trains by departure time\n"
            << "6. Show trains by destination\n"
            << "7. Save to file\n"
            << "8. Load from file\n"
            << "0. Exit\n"
            << "Choose option: ";
        cin >> choice;

        if (choice == 0) break;

        if (choice == 1) {
            int num;
            Time t;
            string dest;
            cout << "Enter train number: ";
            cin >> num;
            cout << "Enter departure time (h m s): ";
            cin >> t.h >> t.m >> t.s;
            cin.ignore();
            cout << "Enter destination: ";
            getline(cin, dest);
            railway.addTrain(Train(num, t, dest));
        }
        else if (choice == 2) {
            railway.showAll();
        }
        else if (choice == 3) {
            int num;
            cout << "Enter train number: ";
            cin >> num;
            railway.showByNumber(num);
        }
        else if (choice == 4) {
            int num;
            Time t;
            cout << "Enter train number: ";
            cin >> num;
            cout << "Enter new departure time (h m s): ";
            cin >> t.h >> t.m >> t.s;
            railway.editDepartureTime(num, t);
        }
        else if (choice == 5) {
            railway.sortByDepartureTime();
        }
        else if (choice == 6) {
            string dest;
            cin.ignore();
            cout << "Enter destination: ";
            getline(cin, dest);
            railway.showByDestination(dest);
        }
        else if (choice == 7) {
            railway.saveToFile("trains.txt");
        }
        else if (choice == 8) {
            railway.loadFromFile("trains.txt");
        }
        else {
            cout << "Invalid option.\n";
        }
    }
}
