#include <iostream>
#include <list>
#include <string>
#include <fstream>
#include <iomanip>
using namespace std;

struct Date {
    short day, month, year;

    bool operator==(const Date& other) const {
        return day == other.day && month == other.month && year == other.year;
    }

    bool operator<(const Date& other) const {
        if (year != other.year) return year < other.year;
        if (month != other.month) return month < other.month;
        return day < other.day;
    }
};

class TicketRequest {
private:
    string destination;
    int flightNumber;
    string passengerName;
    Date departureDate;

public:
    TicketRequest() : destination(""), flightNumber(0), passengerName(""), departureDate{ 0, 0, 0 } {}
    TicketRequest(string dest, int flight, string passenger, Date date)
        : destination(dest), flightNumber(flight), passengerName(passenger), departureDate(date) {
    }

    string getDestination() const { return destination; }
    int getFlightNumber() const { return flightNumber; }
    string getPassengerName() const { return passengerName; }
    Date getDepartureDate() const { return departureDate; }

    void print() const {
        cout << "Flight #" << flightNumber
            << " | Destination: " << destination
            << " | Passenger: " << passengerName
            << " | Date: "
            << setfill('0') << setw(2) << departureDate.day << "."
            << setfill('0') << setw(2) << departureDate.month << "."
            << departureDate.year << "\n";
    }

    friend ostream& operator<<(ostream& os, const TicketRequest& req) {
        os << req.flightNumber << "\n"
            << req.departureDate.day << " " << req.departureDate.month << " " << req.departureDate.year << "\n"
            << req.destination << "\n"
            << req.passengerName << "\n";
        return os;
    }

    friend istream& operator>>(istream& is, TicketRequest& req) {
        if (!(is >> req.flightNumber >> req.departureDate.day >> req.departureDate.month >> req.departureDate.year)) {
            return is;
        }
        is.ignore();
        getline(is, req.destination);
        getline(is, req.passengerName);
        return is;
    }
};

class TicketSystem {
private:
    list<TicketRequest> requests;

public:
    void addRequest(const TicketRequest& req) {
        requests.push_back(req);
        cout << "Request added.\n";
    }

    void removeByPassenger(const string& passenger) {
        size_t oldSize = requests.size();
        requests.remove_if([&passenger](const TicketRequest& req) {
            return req.getPassengerName() == passenger;
            });
        if (requests.size() < oldSize) {
            cout << "Removed " << (oldSize - requests.size()) << " request(s).\n";
        }
        else {
            cout << "No requests found for passenger: " << passenger << ".\n";
        }
    }

    void removeByFlight(int flightNumber) {
        size_t oldSize = requests.size();
        requests.remove_if([flightNumber](const TicketRequest& req) {
            return req.getFlightNumber() == flightNumber;
            });
        if (requests.size() < oldSize) {
            cout << "Removed " << (oldSize - requests.size()) << " request(s).\n";
        }
        else {
            cout << "No requests found for flight #" << flightNumber << ".\n";
        }
    }

    void showByFlight(int flightNumber) const {
        bool found = false;
        for (const auto& req : requests) {
            if (req.getFlightNumber() == flightNumber) {
                req.print();
                found = true;
            }
        }
        if (!found) {
            cout << "No requests found for flight #" << flightNumber << ".\n";
        }
    }

    void showByDate(const Date& date) const {
        bool found = false;
        for (const auto& req : requests) {
            if (req.getDepartureDate() == date) {
                req.print();
                found = true;
            }
        }
        if (!found) {
            cout << "No requests found for this date.\n";
        }
    }

    void showAll() const {
        if (requests.empty()) {
            cout << "The request list is empty.\n";
            return;
        }
        for (const auto& req : requests) {
            req.print();
        }
    }

    void sortByDate() {
        requests.sort([](const TicketRequest& a, const TicketRequest& b) {
            return a.getDepartureDate() < b.getDepartureDate();
            });
        cout << "Requests sorted by departure date.\n";
    }

    void sortByDestination() {
        requests.sort([](const TicketRequest& a, const TicketRequest& b) {
            return a.getDestination() < b.getDestination();
            });
        cout << "Requests sorted by destination.\n";
    }

    void saveToFile(const string& filename) const {
        ofstream outFile(filename);
        if (!outFile.is_open()) {
            cout << "Error opening file for writing.\n";
            return;
        }
        for (const auto& req : requests) {
            outFile << req;
        }
        outFile.close();
        cout << "Requests saved to " << filename << ".\n";
    }

    void loadFromFile(const string& filename) {
        ifstream inFile(filename);
        if (!inFile.is_open()) {
            cout << "Error opening file for reading.\n";
            return;
        }
        requests.clear();
        TicketRequest temp;
        while (inFile >> temp) {
            requests.push_back(temp);
        }
        inFile.close();
        cout << "Requests loaded from " << filename << ".\n";
    }
};

int main() {
    TicketSystem system;
    int choice;

    while (true) {
        cout << "\n=== AIRLINE TICKET REQUESTS SYSTEM ===\n"
            << "1. Add request\n"
            << "2. Remove requests by passenger\n"
            << "3. Remove requests by flight number\n"
            << "4. Show requests by flight number\n"
            << "5. Show requests by departure date\n"
            << "6. Show all requests\n"
            << "7. Sort requests by date\n"
            << "8. Sort requests by destination\n"
            << "9. Save to file\n"
            << "10. Load from file\n"
            << "0. Exit\n"
            << "Choose option: ";
        cin >> choice;

        if (choice == 0) break;

        if (choice == 1) {
            string dest, passenger;
            int flight;
            Date date;
            cin.ignore();
            cout << "Enter destination: ";
            getline(cin, dest);
            cout << "Enter flight number: ";
            cin >> flight;
            cin.ignore();
            cout << "Enter passenger surname and initials: ";
            getline(cin, passenger);
            cout << "Enter desired departure date (day month year): ";
            cin >> date.day >> date.month >> date.year;
            system.addRequest(TicketRequest(dest, flight, passenger, date));
        }
        else if (choice == 2) {
            string passenger;
            cin.ignore();
            cout << "Enter passenger surname and initials: ";
            getline(cin, passenger);
            system.removeByPassenger(passenger);
        }
        else if (choice == 3) {
            int flight;
            cout << "Enter flight number: ";
            cin >> flight;
            system.removeByFlight(flight);
        }
        else if (choice == 4) {
            int flight;
            cout << "Enter flight number: ";
            cin >> flight;
            system.showByFlight(flight);
        }
        else if (choice == 5) {
            Date date;
            cout << "Enter departure date (day month year): ";
            cin >> date.day >> date.month >> date.year;
            system.showByDate(date);
        }
        else if (choice == 6) {
            system.showAll();
        }
        else if (choice == 7) {
            system.sortByDate();
        }
        else if (choice == 8) {
            system.sortByDestination();
        }
        else if (choice == 9) {
            system.saveToFile("requests.txt");
        }
        else if (choice == 10) {
            system.loadFromFile("requests.txt");
        }
        else {
            cout << "Invalid option.\n";
        }
    }
}
