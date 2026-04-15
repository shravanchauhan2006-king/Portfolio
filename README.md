# Student Management System

A comprehensive console-based Student Management System developed in C++ with file-based data persistence.

## Features

✅ **Add Students** - Add new student records with auto-generated IDs
✅ **Display All** - View all student records in a formatted table
✅ **Search** - Search by ID, Name, or Course
✅ **Update** - Modify existing student information
✅ **Delete** - Remove student records with confirmation
✅ **Sort** - Sort students by Name, GPA, ID, or Age
✅ **Statistics** - View GPA statistics and distribution with visual charts

## Technical Features

- **File Persistence**: Data is stored in `students.dat` using delimiter-separated format
- **Input Validation**: Validates email format, GPA range (0-10), and age (5-120)
- **Colorized Output**: ANSI color codes for better readability
- **Cross-platform**: Works on Windows and Linux/Unix systems

## Data Storage

Student information is stored in `students.dat` with the following fields:
```
ID | Name | Age | Course | GPA | Email | Phone
```

Example:
```
1001|John Doe|20|Computer Science|8.50|john@example.com|9876543210
1002|Jane Smith|19|Information Technology|9.25|jane@example.com|8765432109
```

## Student Structure

```cpp
struct Student {
    int         id;        // Auto-generated unique ID
    std::string name;      // Full name
    int         age;       // Age (5-120)
    std::string course;    // Course/Major
    double      gpa;       // GPA (0.0-10.0)
    std::string email;     // Email address
    std::string phone;     // Phone number
};
```

## Menu Options

```
1. Add New Student      - Add a new student record
2. Display All Students - View all records in tabular format
3. Search Student       - Search by ID, Name, or Course
4. Update Student       - Modify student information
5. Delete Student       - Delete a student record
6. Sort & View Students - Sort and display students
7. Statistics           - View GPA statistics and distribution
0. Exit                 - Exit the application
```

## Compilation

### On Windows (with g++/MinGW):
```bash
g++ -o StudentManagementSystem.exe StudentManagementSystem.cpp
```

### On Linux/MacOS:
```bash
g++ -o StudentManagementSystem StudentManagementSystem.cpp
```

### With Visual Studio:
Create a new C++ Console Application and add `StudentManagementSystem.cpp` to your project.

## Running the Application

### On Windows:
```bash
StudentManagementSystem.exe
```

### On Linux/MacOS:
```bash
./StudentManagementSystem
```

## Usage Example

1. **Add a Student**:
   - Choose option [1]
   - Enter student details (ID will be auto-generated)
   - Data is automatically saved to `students.dat`

2. **Search a Student**:
   - Choose option [3]
   - Select search criteria (ID, Name, or Course)
   - Enter search term (supports partial matching for name/course)

3. **View Statistics**:
   - Choose option [7]
   - See total students, average GPA, highest/lowest GPA
   - View GPA distribution with visual bar charts

## Input Validation

The system validates:
- **Name**: Cannot be empty
- **Age**: Must be between 5 and 120
- **Course**: Cannot be empty
- **GPA**: Must be between 0.0 and 10.0
- **Email**: Must contain '@' and '.' (basic validation)
- **Phone**: Stored as entered (no specific format required)

## File Format

The `students.dat` file uses pipe (|) as delimiter for easy parsing:

```
ID|Name|Age|Course|GPA|Email|Phone
```

## Features in Detail

### Statistics
- Total number of students
- Average GPA
- Highest GPA with student name
- Lowest GPA with student name
- GPA Distribution breakdown:
  - Excellent (8.5-10)
  - Good (7.0-8.4)
  - Average (5.0-6.9)
  - Below Average (0.0-4.9)

### Search Functionality
- **By ID**: Exact match
- **By Name**: Partial case-insensitive match
- **By Course**: Partial case-insensitive match

### Sort Options
- Name (A-Z)
- GPA (High to Low)
- ID (Ascending)
- Age (Ascending)

## Color Coding

- Green: Success messages, high values
- Red: Errors, deletions, low values
- Yellow: Warnings, average values
- Cyan: Headers, structural elements
- Magenta: GPA values
- White: General text

## Error Handling

- Gracefully handles malformed data in file
- Validates all user inputs
- Handles file I/O errors
- Clear error messages for user guidance

## Future Enhancements

- Database integration (SQLite, MySQL)
- Student comparison and analytics
- Export to CSV/Excel
- Batch import functionality
- Password protection
- User authentication
- Advanced filtering options

## Notes

- All data is case-sensitive except for search operations
- Phone numbers are stored as strings (any format accepted)
- GPA precision is limited to 2 decimal places
- IDs start from 1001 and increment automatically
- Update operation allows selective field updating

---

**Developed**: Console-based C++ Application  
**Platform**: Cross-platform (Windows, Linux, MacOS)  
**Standard**: C++11 or later  
**Dependencies**: None (uses only standard library)
