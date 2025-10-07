# Medicine Inventory Manager

A C++ console application for managing medicine inventory using efficient data structures (min-heap and hash map).

## Features

- Add new medicines with details (name, batch number, expiry date, quantity)
- View medicine closest to expiry
- Automatically remove expired medicines
- Search medicines by name or batch number
- Update medicine stock quantities
- Display all medicines sorted by expiry date
- Persistent storage in CSV format
- Low stock alerts
- Color-coded console output

## Data Structures Used

1. **Priority Queue (Min-Heap)** - For maintaining medicines ordered by expiry date
2. **Unordered Map** - For quick lookups by batch number

## Requirements

- C++17 or later
- Make (optional, for using Makefile)
- G++ compiler

## Build Instructions

### Using Make

```bash
# Build the project
make build

# Run the program
make run

# Clean build files
make clean
```

### Without Make

```bash
# Build
g++ -std=c++17 src/*.cpp -o MedicineInventoryManager

# Run
./MedicineInventoryManager
```

## File Structure

```
MedicineInventoryManager/
│── src/
│   ├── main.cpp
│   ├── Medicine.h
│   ├── Medicine.cpp
│   ├── Inventory.h
│   ├── Inventory.cpp
│── data/
│   └── medicines.txt
│── bin/
│── Makefile
│── README.md
```

## Usage

1. Choose options from the menu by entering numbers 1-7.
2. Follow the prompts to perform various operations.
3. Data is automatically saved when exiting the program.

## Data Format

The medicines.txt file uses CSV format:
```
name,batchNo,expiryDate,quantity
```

Example:
```
Paracetamol,PARA001,2026-03-15,100
```

## Features to Add

1. Support for medicine categories
2. Price tracking
3. GUI interface using Qt/SFML
4. Export reports to CSV/PDF
5. Multi-user support with authentication

## Contributing

Feel free to submit issues and pull requests.
