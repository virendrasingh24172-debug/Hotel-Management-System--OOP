# Hotel Management System (C++ OOP)

A console-based Hotel Management System developed in **C++** using Object-Oriented Programming concepts. It is suitable as a B.Tech CSE OOP mini-project and can be pushed directly to GitHub.

## Modules

1. **Manage room details** – display rooms and add new rooms with type and price.
2. **Room availability and booking** – view available rooms and book a room for a guest.
3. **Guest check-in/check-out** – check in using a booking ID; check out and release the room.
4. **Bills and payments** – calculate room charges, 5% GST, and total payable amount.

## OOP concepts used

- **Classes and Objects:** `Room`, `Guest`, `Booking`, and `HotelManagementSystem`.
- **Encapsulation:** data members are private and accessed through public methods.
- **Abstraction:** hotel operations are exposed through simple menu methods.
- **Composition:** the hotel system manages collections of rooms, guests, and bookings.
- **Constructors:** initialize room, guest, and booking objects.

## Requirements

- C++ compiler supporting C++11 or later (g++ recommended).
- Windows, Linux, or macOS terminal.

## Run the project

### Windows (MinGW / MSYS2)

Open PowerShell or the terminal in this project folder:

```bash
g++ -std=c++11 -Wall -Wextra -o hotel main.cpp
.\hotel.exe
```

### Linux / macOS

```bash
g++ -std=c++11 -Wall -Wextra -o hotel main.cpp
./hotel
```

The program creates `hotel_data.txt` in the current working directory to save room, guest, and booking data. Keep this file in the same folder when reopening the program. It is generated automatically after the first save/change.

## How to use

1. Run the program.
2. Select **1** to add a room, or use the sample rooms already included.
3. Select **2** to see available rooms.
4. Select **3** to book a room and note the Booking ID.
5. Select **4** and enter that Booking ID to check in.
6. Select **6** to view the bill.
7. Select **5** to check out. The bill is displayed and the room becomes available again.
8. Select **0** to save and exit.

## Notes / project scope

- This is an educational console project. It does not connect to a real payment gateway.
- The bill uses a sample GST rate of 5%; change it in `calculateBill()` if your assignment specifies a different rate.
- Data is stored locally in a simple text file; this is not a production hotel database.
- Do not commit personal or real guest information to a public repository. For GitHub, use only sample/test data.

## Suggested GitHub repository name

`hotel-management-system-oop`

## Author

Add your name, roll number, college, and subject here before submission.
