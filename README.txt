SMART PARKING MANAGEMENT SYSTEM (C++)

REQUIREMENTS
- C++17 compiler (MinGW g++ recommended)
- VS Code or any C++ IDE

HOW TO RUN (VS CODE TERMINAL)
1. Open this folder in VS Code.
2. Open Terminal > New Terminal.
3. Compile:
   g++ -std=c++17 main.cpp -o parking.exe
4. Run:
   .\parking.exe

ADMIN LOGIN
Password: 1234

PARKING SLOT TYPES
- Slots 1-8: Regular
- Slots 9-10: EV
- Slots 11-12: Emergency (reserved)

IMPORTANT
This is an educational console-based simulation.
Sensors, automatic gates, number-plate recognition, GPS navigation,
online booking and payment gateways are simulated. Real integration
requires appropriate hardware, APIs and/or a database.

Parking records are saved in parking_data.txt in the working directory.
The hourly rate is Rs. 30 and can be changed in main.cpp.
