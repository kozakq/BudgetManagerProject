# Budget Manager (Qt / C++)

A desktop budget tracking application built with Qt and C++.  
It allows users to manage expenses, categorize spending, and visualize budget usage in real time.

---

## Features

### Budget Management
- Set a monthly budget through the UI
- Tracks total spending against the budget
- Persistent storage of budget using Qt `QSettings`

### Expense Tracking
- Add, edit, and delete expenses
- Each expense includes:
  - Date (auto-set to current date)
  - Amount
  - Description (optional)
  - Category
- Predefined categories:
  - Rent, Food, Transportation, Utilities, Entertainment, Investing, Other :contentReference[oaicite:0]{index=0}

### Data Persistence
- All budget and transaction data is saved locally using `QSettings`
- Data is automatically loaded on application startup and saved on exit :contentReference[oaicite:1]{index=1}

---

## Table View (Transaction Model)

- Displays all expenses in a structured table:
  - Date, Description, Category, Amount
- Row-based selection with single selection mode
- Non-editable fields for controlled data input
- Automatic column resizing for readability :contentReference[oaicite:2]{index=2}

### Expense Validation / Warnings
- Adds a warning indicator when an expense exceeds recommended category limits:
  - Rent: 40% of budget
  - Food: 15%
  - Transportation: 15%
  - Utilities: 5%
  - Entertainment: 10%
- Tooltip explains when a limit is exceeded :contentReference[oaicite:3]{index=3}

---

## Data Visualization (Pie Chart)

- Real-time pie chart of spending by category
- Includes a "Remaining" slice showing unused budget
- Automatically aggregates expenses per category :contentReference[oaicite:4]{index=4}

### Visual Budget Warnings
- Background color changes based on remaining budget:
  - Red: budget exceeded
  - Yellow: within 10% of budget
  - Default: safe range
- Tooltip provides feedback on spending status :contentReference[oaicite:5]{index=5}

---

## UI Behavior

- Buttons for:
  - Set Budget
  - Add Expense
  - Edit Expense
  - Delete Expense
- Uses dialog inputs (`QInputDialog`) for controlled data entry
- UI updates immediately after any change (table + chart refresh) :contentReference[oaicite:6]{index=6}

---

## Architecture

The project is structured into clear components:

- **BudgetManager**
  - Main UI controller
  - Handles user interaction, data loading/saving, and UI refresh

- **TransactionModel**
  - Manages table display and formatting of transaction data

- **ChartManager**
  - Builds and updates the pie chart visualization

- **DataStore**
  - Stores all transaction records in memory

---

## Build Instructions

### Requirements
- Qt (Qt Widgets + Qt Charts)
- C++17 compatible compiler
- CMake

### Build

```bash
mkdir build
cd build
cmake ..
make
