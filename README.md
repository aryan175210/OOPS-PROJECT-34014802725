# ERL-HUB — Emergency Relief Logistics Hub

**Course:** Object-Oriented Programming Using C++ (CIC-211)  
**Institute:** Maharaja Agrasen Institute of Technology  
**Selected assignment option:** Option 2 — Post-Earthquake Multi-Agency Emergency Relief Logistics Hub

## 1. Project overview

ERL-HUB is a console-based prototype for coordinating relief supplies and transport after an earthquake. It maintains depot inventory, prepares cargo manifests, evaluates different vehicle routes through runtime polymorphism, prioritizes medical needs, and stores incident history in a binary file.

This is an academic simulation. It uses sample data and simplified route/fuel calculations; it is not connected to live GPS, real vehicles, or emergency-service networks.

## 2. Requirements demonstrated

| CIC-211 unit | Implementation in this project |
|---|---|
| Unit I — foundations and call semantics | `ReliefOps::Logistics` and `ReliefOps::Inventory` namespaces; overloaded `allocateSupply()` functions; inline distance and payload utilities; reference return from `stockOf()`; reference parameters; `IncidentCommander` friend class accessing private depot inventory. |
| Unit II — encapsulation and operator overloading | Encapsulated `ReliefCargo`, `DistributionDepot`, `TransportVehicle`; static fleet and tonnage counters; dynamically allocated manifest; parameterized and deep-copy constructors; destructor and copy assignment; `+=`, `-=`, `==`, `<<`, and `>>` operators. |
| Unit III — inheritance and polymorphism | Abstract `ReliefVehicle`; `AerialTransport`, `GroundConvoy`, and `AmphibiousCraft`; virtual inheritance in `HybridMedicalVehicle` to resolve the diamond; composed `GPSBeacon` and `EmergencyLifeSupportUnit`; vector of base-class pointers for runtime dispatch; virtual destructor. |
| Unit IV — streams, exceptions, STL | Custom exception classes; binary `fstream` incident log with `seekp()` append position and `seekg()` reading/rollback positioning; `vector` and `unordered_map`; `sort()` and `for_each()`; `PriorityDispatchQueue<T>` template; `MedicalPriority` functor; `tableRow` stream manipulator. |

## 3. Main classes

- **ReliefCargo:** stores item name, quantity, and unit weight. Supports stock changes and stream/operator overloads.
- **DistributionDepot:** stores item quantities in an `unordered_map` and provides restock/dispatch operations.
- **IncidentCommander:** friend class used for emergency inventory overrides.
- **ReliefVehicle:** abstract base class containing common vehicle state and static network statistics.
- **AerialTransport / GroundConvoy / AmphibiousCraft:** specialized transport types with different route-speed models.
- **HybridMedicalVehicle:** combines aerial and ground capabilities through virtual inheritance.
- **TransportVehicle:** owns a dynamically allocated cargo manifest and implements deep copying.
- **PriorityDispatchQueue<T>:** generic minimum-priority queue wrapper.

## 4. Build and run

A C++17 compiler is recommended.

### Linux / macOS

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o ERL_HUB
./ERL_HUB
```

### Windows (MinGW)

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o ERL_HUB.exe
ERL_HUB.exe
```

The program creates `incident_log.bin` in the current working directory. Run the program again to append another incident record.

## 5. Expected demonstration

The sample run initializes depot stock, applies a commander override, changes cargo quantities, copies a dynamic manifest, dispatches supplies, evaluates four vehicle types, sorts medical priorities, demonstrates the template queue, prints a formatted fleet table, and reads the saved incident history. A captured run is included as `sample_output.txt`.

## 6. Notes before submission

1. Read the code and be ready to explain the Unit I–IV mapping during viva.
2. Replace sample depot/incident details with your own if required by your instructor.
3. Compile and run on the computer you will use for demonstration.
4. Submit the source and report along with the generated binary log if your instructor requests it.
5. Add your own name, roll number, section, and submission details to the report cover page before submitting.
