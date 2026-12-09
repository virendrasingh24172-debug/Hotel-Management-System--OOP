#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <ctime>

using namespace std;

class Room {
private:
    int roomNumber;
    string type;
    double pricePerNight;
    bool available;

public:
    Room(int number = 0, string roomType = "Standard", double price = 0.0)
        : roomNumber(number), type(roomType), pricePerNight(price), available(true) {}

    int getRoomNumber() const { return roomNumber; }
    string getType() const { return type; }
    double getPrice() const { return pricePerNight; }
    bool isAvailable() const { return available; }
    void setAvailable(bool status) { available = status; }

    void display() const {
        cout << left << setw(12) << roomNumber << setw(16) << type
             << "Rs. " << setw(13) << fixed << setprecision(2) << pricePerNight
             << (available ? "Available" : "Occupied") << '\n';
    }
};

class Guest {
private:
    int guestId;
    string name;
    string phone;

public:
    Guest(int id = 0, string guestName = "", string guestPhone = "")
        : guestId(id), name(guestName), phone(guestPhone) {}

    int getId() const { return guestId; }
    string getName() const { return name; }
    string getPhone() const { return phone; }
};

class Booking {
private:
    int bookingId;
    int guestId;
    int roomNumber;
    int nights;
    bool checkedIn;

public:
    Booking(int id, int gId, int room, int stay)
        : bookingId(id), guestId(gId), roomNumber(room), nights(stay), checkedIn(false) {}

    int getId() const { return bookingId; }
    int getGuestId() const { return guestId; }
    int getRoomNumber() const { return roomNumber; }
    int getNights() const { return nights; }
    bool isCheckedIn() const { return checkedIn; }
    void setCheckedIn(bool value) { checkedIn = value; }
};

class HotelManagementSystem {
private:
    vector<Room> rooms;
    vector<Guest> guests;
    vector<Booking> bookings;
    int nextGuestId = 1;
    int nextBookingId = 1001;

    Room* findRoom(int number) {
        for (auto &room : rooms)
            if (room.getRoomNumber() == number) return &room;
        return nullptr;
    }

    Guest* findGuest(int id) {
        for (auto &guest : guests)
            if (guest.getId() == id) return &guest;
        return nullptr;
    }

    Booking* findBooking(int id) {
        for (auto &booking : bookings)
            if (booking.getId() == id) return &booking;
        return nullptr;
    }

    void pause() {
        cout << "\nPress Enter to continue...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
    }

    int readInt(const string& prompt) {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value) return value;
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    string readLine(const string& prompt) {
        string value;
        cout << prompt;
        getline(cin >> ws, value);
        return value;
    }

    void saveData() const {
        ofstream out("hotel_data.txt");
        if (!out) {
            cerr << "Warning: could not save hotel_data.txt\n";
            return;
        }
        out << rooms.size() << '\n';
        for (const auto& r : rooms)
            out << r.getRoomNumber() << '\n' << r.getType() << '\n'
                << r.getPrice() << '\n' << r.isAvailable() << '\n';
        out << guests.size() << '\n';
        for (const auto& g : guests)
            out << g.getId() << '\n' << g.getName() << '\n' << g.getPhone() << '\n';
        out << bookings.size() << '\n';
        for (const auto& b : bookings)
            out << b.getId() << '\n' << b.getGuestId() << '\n' << b.getRoomNumber()
                << '\n' << b.getNights() << '\n' << b.isCheckedIn() << '\n';
        out << nextGuestId << '\n' << nextBookingId << '\n';
    }

    void loadData() {
        ifstream in("hotel_data.txt");
        if (!in) return;

        size_t count;
        if (!(in >> count)) return;
        for (size_t i = 0; i < count; ++i) {
            int number, available;
            double price;
            string type;
            in >> number;
            in.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(in, type);
            in >> price >> available;
            rooms.emplace_back(number, type, price);
            rooms.back().setAvailable(available != 0);
        }

        in >> count;
        for (size_t i = 0; i < count; ++i) {
            int id;
            string name, phone;
            in >> id;
            in.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(in, name);
            getline(in, phone);
            guests.emplace_back(id, name, phone);
        }

        in >> count;
        for (size_t i = 0; i < count; ++i) {
            int id, guestId, room, nights, checkedIn;
            in >> id >> guestId >> room >> nights >> checkedIn;
            bookings.emplace_back(id, guestId, room, nights);
            bookings.back().setCheckedIn(checkedIn != 0);
        }
        in >> nextGuestId >> nextBookingId;
    }

    void seedRooms() {
        if (!rooms.empty()) return;
        rooms.emplace_back(101, "Single", 1200);
        rooms.emplace_back(102, "Single", 1200);
        rooms.emplace_back(201, "Double", 2000);
        rooms.emplace_back(202, "Double", 2000);
        rooms.emplace_back(301, "Deluxe", 3500);
    }

public:
    HotelManagementSystem() {
        loadData();
        seedRooms();
    }

    // Module 1: Manage room details
    void showRooms() const {
        cout << "\n--- ROOM DETAILS ---\n";
        cout << left << setw(12) << "Room No." << setw(16) << "Room Type"
             << setw(20) << "Price/Night" << "Status\n";
        cout << string(62, '-') << '\n';
        for (const auto& room : rooms) room.display();
    }

    void addRoom() {
        int number = readInt("Enter room number: ");
        if (findRoom(number)) {
            cout << "Room number already exists.\n";
            return;
        }
        string type = readLine("Enter room type: ");
        double price;
        cout << "Enter price per night (Rs.): ";
        while (!(cin >> price) || price <= 0) {
            cout << "Enter a valid positive price: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        rooms.emplace_back(number, type, price);
        saveData();
        cout << "Room added successfully.\n";
    }

    // Module 2: Availability and room booking
    void checkAvailability() const {
        cout << "\n--- AVAILABLE ROOMS ---\n";
        bool found = false;
        for (const auto& room : rooms) {
            if (room.isAvailable()) {
                room.display();
                found = true;
            }
        }
        if (!found) cout << "No rooms are currently available.\n";
    }

    void bookRoom() {
        checkAvailability();
        int roomNo = readInt("\nEnter room number to book: ");
        Room* room = findRoom(roomNo);
        if (!room || !room->isAvailable()) {
            cout << "Room not found or already occupied.\n";
            return;
        }

        string name = readLine("Enter guest name: ");
        string phone = readLine("Enter guest phone number: ");
        int nights = readInt("Enter number of nights: ");
        if (nights <= 0) {
            cout << "Number of nights must be greater than zero.\n";
            return;
        }

        int guestId = nextGuestId++;
        guests.emplace_back(guestId, name, phone);
        int bookingId = nextBookingId++;
        bookings.emplace_back(bookingId, guestId, roomNo, nights);
        room->setAvailable(false);
        saveData();

        cout << "\nBooking successful!\nGuest ID: " << guestId
             << "\nBooking ID: " << bookingId << '\n';
    }

    // Module 3: Guest check-in and check-out
    void checkIn() {
        int id = readInt("Enter booking ID for check-in: ");
        Booking* booking = findBooking(id);
        if (!booking) {
            cout << "Booking not found.\n";
            return;
        }
        if (booking->isCheckedIn()) {
            cout << "Guest is already checked in.\n";
            return;
        }
        booking->setCheckedIn(true);
        saveData();
        cout << "Check-in completed for booking " << id << ".\n";
    }

    void checkOut() {
        int id = readInt("Enter booking ID for check-out: ");
        Booking* booking = findBooking(id);
        if (!booking) {
            cout << "Booking not found.\n";
            return;
        }
        if (!booking->isCheckedIn()) {
            cout << "Please complete check-in before check-out.\n";
            return;
        }

        Room* room = findRoom(booking->getRoomNumber());
        Guest* guest = findGuest(booking->getGuestId());
        if (room) room->setAvailable(true);
        cout << "\n--- CHECK-OUT SUMMARY ---\n";
        cout << "Guest: " << (guest ? guest->getName() : "Unknown") << '\n';
        cout << "Room: " << booking->getRoomNumber() << '\n';
        cout << "Nights: " << booking->getNights() << '\n';
        calculateBill(*booking);
        bookings.erase(remove_if(bookings.begin(), bookings.end(),
            [id](const Booking& b) { return b.getId() == id; }), bookings.end());
        saveData();
        cout << "Check-out completed. Room is now available.\n";
    }

    // Module 4: Bill calculation and payment
    void calculateBill(const Booking& booking) const {
        const Room* room = nullptr;
        for (const auto& r : rooms)
            if (r.getRoomNumber() == booking.getRoomNumber()) room = &r;

        if (!room) {
            cout << "Room details unavailable; bill cannot be calculated.\n";
            return;
        }

        double subtotal = room->getPrice() * booking.getNights();
        double tax = subtotal * 0.05;
        double total = subtotal + tax;
        cout << fixed << setprecision(2);
        cout << "Rate per night : Rs. " << room->getPrice() << '\n';
        cout << "Room charges   : Rs. " << subtotal << '\n';
        cout << "GST (5%)       : Rs. " << tax << '\n';
        cout << "Total payable  : Rs. " << total << '\n';
    }

    void showBill() const {
        int id = readInt("Enter booking ID to calculate bill: ");
        const Booking* booking = nullptr;
        for (const auto& b : bookings)
            if (b.getId() == id) booking = &b;
        if (!booking) {
            cout << "Booking not found.\n";
            return;
        }
        calculateBill(*booking);
        cout << "Payment status: Due (payment is recorded as settled at checkout).\n";
    }

    void run() {
        int choice;
        do {
            cout << "\n====================================\n";
            cout << "       HOTEL MANAGEMENT SYSTEM\n";
            cout << "====================================\n";
            cout << "1. Manage room details\n";
            cout << "2. Check room availability\n";
            cout << "3. Book a room\n";
            cout << "4. Guest check-in\n";
            cout << "5. Guest check-out\n";
            cout << "6. Calculate bill\n";
            cout << "7. Display all rooms\n";
            cout << "0. Save and exit\n";
            cout << "------------------------------------\n";
            choice = readInt("Enter your choice: ");

            switch (choice) {
                case 1: addRoom(); break;
                case 2: checkAvailability(); break;
                case 3: bookRoom(); break;
                case 4: checkIn(); break;
                case 5: checkOut(); break;
                case 6: showBill(); break;
                case 7: showRooms(); break;
                case 0: saveData(); cout << "Data saved. Thank you!\n"; break;
                default: cout << "Invalid choice. Try again.\n";
            }
            if (choice != 0) pause();
        } while (choice != 0);
    }
};

int main() {
    HotelManagementSystem hotel;
    hotel.run();
    return 0;
}
