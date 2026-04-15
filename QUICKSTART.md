# Quick Start Guide - Student Management System

## Prerequisites

Before running this application, ensure you have:
- **g++ compiler** (MinGW on Windows, g++ on Linux/MacOS)
- **C++11 or later** support

### Checking g++ Installation

#### On Windows (PowerShell):
```powershell
g++ --version
```

#### On Linux/MacOS (Terminal):
```bash
g++ --version
```

If g++ is not installed:
- **Windows**: Install [MinGW](https://www.mingw-w64.org/) or use `choco install mingw-w64` (if Chocolatey is installed)
- **Linux**: `sudo apt-get install g++` (Ubuntu/Debian)
- **MacOS**: Install Xcode Command Line Tools: `xcode-select --install`

---

## Compilation Methods

### Method 1: Using Batch Script (Easiest for Windows)
```bash
build.bat
```
This will compile and optionally run the application.

### Method 2: Using PowerShell Script (Windows)
```powershell
.\build.ps1
```

### Method 3: Manual Compilation (Windows Command Prompt)
```bash
g++ -o StudentManagementSystem.exe StudentManagementSystem.cpp
```

### Method 4: Manual Compilation (Linux/MacOS Terminal)
```bash
g++ -o StudentManagementSystem StudentManagementSystem.cpp
```

### Method 5: Using Compiler Flags for Optimization
```bash
g++ -O2 -Wall -std=c++11 -o StudentManagementSystem StudentManagementSystem.cpp
```

Flags explanation:
- `-O2`: Optimization level
- `-Wall`: Show all warnings
- `-std=c++11`: Specify C++11 standard
- `-o`: Output file name

---

## Running the Application

### Method 1: Using Run Script (Windows)
```bash
run.bat
```

### Method 2: Direct Execution (After Compilation)

**Windows:**
```bash
StudentManagementSystem.exe
```

**Linux/MacOS:**
```bash
./StudentManagementSystem
```

### Method 3: Using the Build Script with Auto-Run
```bash
build.bat
```
Select 'Y' when prompted to run the application.

---

## File Information

| File | Purpose |
|------|---------|
| `StudentManagementSystem.cpp` | Main C++ source code |
| `build.bat` | Windows batch build script |
| `build.ps1` | PowerShell build script |
| `run.bat` | Windows run script |
| `students.dat` | Student data file (created automatically) |
| `README.md` | Comprehensive documentation |
| `QUICKSTART.md` | This file |

---

## Data Storage

Once the application runs, it automatically creates `students.dat` in the same directory to store student records. This file uses pipe-delimited format:

```
ID|Name|Age|Course|GPA|Email|Phone
```

---

## Basic Usage Example

1. **Start the application**
   ```bash
   StudentManagementSystem.exe
   ```

2. **Add a student** (Option 1)
   ```
   Full Name: John Doe
   Age: 20
   Course: Computer Science
   GPA: 8.5
   Email: john@example.com
   Phone: 9876543210
   ```

3. **View all students** (Option 2)
   - Displays all records in a formatted table

4. **Search a student** (Option 3)
   - Search by ID, Name, or Course
   - Supports partial matching

5. **Update a student** (Option 4)
   - Modify any student information
   - Leave blank to keep original values

6. **Delete a student** (Option 5)
   - Requires confirmation before deletion

7. **Sort students** (Option 6)
   - By Name, GPA, ID, or Age

8. **View statistics** (Option 7)
   - GPA statistics and distribution

9. **Exit** (Option 0)
   - Data is automatically saved

---

## Troubleshooting

### Issue: "g++ command not found"
**Solution**: Install g++ compiler:
- Windows: Install MinGW or use WSL (Windows Subsystem for Linux)
- Linux: `sudo apt-get install build-essential`
- MacOS: `xcode-select --install`

### Issue: "Permission denied" (Linux/MacOS)
**Solution**: Make script executable:
```bash
chmod +x StudentManagementSystem
```

### Issue: "students.dat not found" error
**Solution**: This is normal on first run. The file is created automatically when you add the first student.

### Issue: Characters appear corrupted (Windows)
**Solution**: The program uses UTF-8 encoding which should work fine. If issues persist, ensure your terminal supports UTF-8.

### Issue: Data not persisting
**Solution**: 
1. Check if `students.dat` file exists
2. Ensure write permissions in the directory
3. Check disk space availability

---

## Input Validation Rules

| Field | Rules |
|-------|-------|
| **Name** | Cannot be empty |
| **Age** | Must be 5-120 |
| **Course** | Cannot be empty |
| **GPA** | Must be 0.0-10.0 |
| **Email** | Must contain '@' and '.' |
| **Phone** | Any format accepted |

---

## Performance Notes

- The application loads all data into memory
- Suitable for up to several thousand student records
- File I/O is performed on every save operation
- Search operations are O(n) complexity

---

## Features Summary

✅ Add students with auto-generated IDs  
✅ View all students in formatted table  
✅ Search by ID, Name, or Course  
✅ Update existing records  
✅ Delete records with confirmation  
✅ Sort by Name, GPA, ID, or Age  
✅ View GPA statistics and distribution  
✅ Persistent file storage  
✅ Input validation  
✅ Colorized output  

---

## Keyboard Shortcuts

| Action | Input |
|--------|-------|
| **Select option** | Press number (0-7) + Enter |
| **Continue after operation** | Press Enter |
| **Confirm deletion** | Type 'y' or 'Y' + Enter |
| **Cancel operation** | Type anything else + Enter |

---

## Example Workflow

```
1. Start application → StudentManagementSystem.exe
2. Add Student → Option 1 → Fill details
3. Add another student → Option 1
4. View All → Option 2
5. Search → Option 3 → Search by name
6. Update → Option 4 → Modify details
7. Statistics → Option 7 → View analytics
8. Exit → Option 0
```

---

## Support & Documentation

- See `README.md` for comprehensive documentation
- All error messages are descriptive and guide you
- The application provides validation feedback
- Color coding helps identify operation status:
  - 🟢 Green: Success
  - 🔴 Red: Errors
  - 🟡 Yellow: Warnings
  - 🔵 Cyan: Headers/Info

---

## Version Information

- **Language**: C++ (C++11 or later)
- **Standard Library**: iostream, fstream, sstream, string, vector, iomanip, limits, algorithm
- **Platform**: Cross-platform (Windows, Linux, MacOS)
- **Data Format**: Pipe-delimited text file
- **No External Dependencies**

---

## Next Steps

1. Compile the program using `build.bat` (Windows) or `g++ -o StudentManagementSystem StudentManagementSystem.cpp` (Linux/MacOS)
2. Run the application
3. Start adding and managing student records
4. Explore all features
5. Refer to `README.md` for advanced functionality

Happy Management! 📚
