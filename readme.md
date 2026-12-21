# Student Report Card Management System

A **C++ console application** that manages student academic records using binary file handling. Records are stored permanently in `student.dat` and survive between program runs.

---

## Features

| # | Feature | Description |
|---|---|---|
| 1 | Create Record | Add a new student with marks in 5 subjects |
| 2 | Display All | View all stored student records |
| 3 | Search by Roll No | Look up a student by roll number |
| 4 | Search by Name | Case-insensitive partial name search |
| 5 | Modify Record | Update an existing student's details |
| 6 | Delete Record | Remove a student record permanently |
| 7 | Class Result | Tabular view of all students |
| 8 | Class Statistics | Topper, avg %, pass/fail count, grade distribution, subject-wise toppers |
| 9 | Sort Records | Sort by Percentage / Name / Roll Number using Bubble Sort |
| 10 | Export Report | Save full class report to `student_report.txt` |
| 11 | Input Validation | Marks must be between 0 and 100 |
| 12 | Duplicate Check | Prevents two students from sharing the same roll number |
| 13 | Password Protection | Entry/Edit menu requires admin password (`admin123`) with `*` masking |
| 14 | Auto Grade Calculation | Percentage and grade calculated automatically on save |

---

## Project Structure

```
Student-Report-Card-Management-System/
├── student-report-card-project.cpp   # Source code (~900 lines)
├── student_report.exe                 # Compiled executable (after build)
├── student.dat                        # Binary data file (auto-created at runtime)
├── student_report.txt                 # Exported text report (created on export)
└── readme.md
```

---

## How to Compile and Run

### Requirements
- Windows OS
- MinGW / g++ compiler

### Step 1 — Compile

Open PowerShell or Command Prompt in the project folder:

```powershell
g++ student-report-card-project.cpp -o student_report.exe
```

### Step 2 — Run

```powershell
.\student_report.exe
```

Or simply **double-click `student_report.exe`** in File Explorer.

> The data file `student.dat` is created automatically when you add the first record.  
> Admin password for Entry/Edit menu: **`admin123`**

---

## Grade Calculation

| Percentage | Grade |
|---|---|
| >= 60% | A |
| >= 50% | B |
| >= 33% | C |
| < 33%  | F (Fail) |

**Formula:** `percentage = (Physics + Chemistry + Maths + English + CS) / 5.0`

---

## Menu Reference

### Splash Screen (on startup)
```
        STUDENT
      REPORT CARD
        PROJECT

  MADE BY : Poonam Mahawar
  COLLEGE : IIIT Bhagalpur

  Press ENTER to continue...
```

### Main Menu
```
  MAIN MENU

  01. RESULT MENU
  02. ENTRY/EDIT MENU  [Password Protected]
  03. EXIT

  Please Select Your Option (1-3) :
```

### Result Menu
```
  RESULT MENU

  1. Class Result          (Tabular View)
  2. Student Report Card   (By Roll Number)
  3. Class Statistics      (Analytics)
  4. Sort & Display Records
  5. Export Report to File
  6. Back to Main Menu

  Enter Choice (1-6) :
```

### Entry / Edit Menu *(requires password)*
```
  ENTRY / EDIT MENU

  1. CREATE STUDENT RECORD
  2. DISPLAY ALL STUDENTS RECORDS
  3. SEARCH STUDENT RECORD  (By Roll Number)
  4. SEARCH STUDENT RECORD  (By Name)
  5. MODIFY STUDENT RECORD
  6. DELETE STUDENT RECORD
  7. BACK TO MAIN MENU

  Please Enter Your Choice (1-7) :
```

### Sort Sub-Menu
```
  SORT RECORDS BY :

  1. Percentage   (Highest First)
  2. Name         (Alphabetical A-Z)
  3. Roll Number  (Ascending)

  Enter Choice (1/2/3) :
```

---

## Input / Output Examples

---

### Adding a Student Record
**Path:** Main Menu `2` → password `admin123` → `1`

```
 Enter The Roll Number of Student : 101
 Enter The Name of Student        : Rahul Sharma
 Enter Marks in Physics       (0-100) : 78
 Enter Marks in Chemistry     (0-100) : 85
 Enter Marks in Maths         (0-100) : 90
 Enter Marks in English       (0-100) : 72
 Enter Marks in Computer Sci. (0-100) : 95

 Student record Has Been Created Successfully!
```

**Invalid marks (validation in action):**
```
 Enter Marks in Physics (0-100) : 110
   [!] Invalid! Marks must be between 0 and 100.
 Enter Marks in Physics (0-100) :
```

**Duplicate roll number:**
```
 [!] Roll Number 101 already exists! Record NOT saved.
     Use the Modify option to update an existing record.
```

---

### Password Protection
**Path:** Main Menu `2`
```
  Enter Admin Password : ********

  [!] Incorrect Password! Access Denied.
```
*Correct password (`admin123`) opens the Entry/Edit menu.*

---

### Displaying All Records
**Path:** Main Menu `2` → `admin123` → `2`
```
         DISPLAY ALL RECORDS

 Roll Number          : 101
 Name                 : Rahul Sharma
 Marks in Physics     : 78
 Marks in Chemistry   : 85
 Marks in Maths       : 90
 Marks in English     : 72
 Marks in Comp. Sci.  : 95
 Percentage           : 84.00%
 Grade                : A

 ====================================

 Total Records : 1
```

---

### Search by Roll Number
**Path:** Main Menu `2` → `admin123` → `3`
```
  Please Enter The Roll Number : 101

 Roll Number          : 101
 Name                 : Rahul Sharma
 ...
 Percentage           : 84.00%
 Grade                : A
```

**Not found:**
```
 Record not found for Roll Number : 999
```

---

### Search by Name (partial, case-insensitive)
**Path:** Main Menu `2` → `admin123` → `4`
```
 Enter Name or Keyword to Search : rahul

 Search Results for "rahul" :
 =========================================
 Roll Number          : 101
 Name                 : Rahul Sharma
 ...
 Percentage           : 84.00%
 Grade                : A

 ====================================
```
> Searching `"rahul"` matches `"Rahul Sharma"`, `"RAHUL"`, `"Rahul Verma"` etc.

**Not found:**
```
 No records found matching "xyz"
```

---

### Class Result (Tabular)
**Path:** Main Menu `1` → `1`
```
         ALL STUDENTS RESULT

 ================================================================
  R.No  Name                    P    C    M    E   CS     %age  Grade
 ================================================================
 101    Rahul Sharma            78   85   90   72   95    84.00      A
 102    Priya Verma             45   50   38   55   42    46.00      C
 103    Anita Singh             60   72   68   75   80    71.00      A
 ================================================================
```

---

### Class Statistics & Analytics
**Path:** Main Menu `1` → `3`
```
         CLASS STATISTICS & ANALYTICS

 =============================================================
 Total Students              : 3
 Class Average               : 67.00%
 Class Topper                : Anita Singh  (71.00%)
 Lowest Scorer               : Priya Verma  (46.00%)
 Students Passed             : 2  (66.7%)
 Students Failed             : 1
 =============================================================
 Grade Distribution :
   Grade A  (>= 60%) : 2 student(s)
   Grade B  (>= 50%) : 0 student(s)
   Grade C  (>= 33%) : 1 student(s)
   Grade F  (<  33%) : 0 student(s)
 =============================================================
 Subject-wise Toppers :
   Physics          : Rahul Sharma  (78 marks)
   Chemistry        : Anita Singh   (72 marks)
   Maths            : Rahul Sharma  (90 marks)
   English          : Anita Singh   (75 marks)
   Computer Science : Anita Singh   (80 marks)
 =============================================================
```

---

### Sort Records
**Path:** Main Menu `1` → `4` → choose sort type

**Sorted by Percentage (choice 1):**
```
  SORTED BY PERCENTAGE (Highest First)

 ================================================================
  R.No  Name                    P    C    M    E   CS     %age  Grade
 ================================================================
 103    Anita Singh             60   72   68   75   80    71.00      A
 101    Rahul Sharma            78   85   90   72   95    84.00      A
 102    Priya Verma             45   50   38   55   42    46.00      C
 ================================================================
```

---

### Export Report to File
**Path:** Main Menu `1` → `5`
```
 [SUCCESS] Report exported to 'student_report.txt'!
           File is saved in the same folder as the program.
```

**Contents of `student_report.txt`:**
```
 ================================================================
          STUDENT REPORT CARD MANAGEMENT SYSTEM
                     Exported Report
 ================================================================
  R.No  Name                  PHY  CHM  MTH  ENG   CS     %age  Grade
 ================================================================
 101    Rahul Sharma           78   85   90   72   95    84.00      A
 103    Anita Singh            60   72   68   75   80    71.00      A
 ================================================================
 Class Average  : 77.50%
 Total Students : 2
 ================================================================
   Generated by: Student Report Card Management System
   Author      : Poonam Mahawar, IIIT Bhagalpur
```

---

### Modify a Record
**Path:** Main Menu `2` → `admin123` → `5` → enter roll number

```
  Please Enter The Roll Number : 101

 Roll Number          : 101
 Name                 : Rahul Sharma
 ...

 Please Enter The New Details of Student:

 Enter The Roll Number of Student : 101
 ...

      Record Updated Successfully!
```

**Not found:**
```
 Record Not Found for Roll Number : 999
```

---

### Delete a Record
**Path:** Main Menu `2` → `admin123` → `6` → enter roll number

```
  Please Enter The Roll Number : 102

      Record Deleted Successfully!
```

**Not found:**
```
      Record Not Found for Roll Number : 999
```

---

## Data Storage

| File | Purpose |
|---|---|
| `student.dat` | Binary file — stores all student records persistently |
| `student_report.txt` | Text file — generated when you choose Export Report |
| `Temp.dat` | Temporary file used during delete operation (auto-deleted) |

---

## C++ Concepts Used

- Classes, Objects, Encapsulation, Accessor (getter) functions
- Binary File I/O (`ifstream`, `ofstream`, `fstream`, `ios::binary`)
- Input validation with `do-while` loops
- Bubble Sort algorithm (in-memory array sorting)
- Case-insensitive string search (`strstr`, `tolower`, `<cctype>`)
- Password masking with `_getch()` from `<conio.h>`
- `iomanip` for formatted console output (`setw`, `setprecision`, `left/right`)

---

## Author

**Poonam Mahawar**  
IIIT Bhagalpur

## Record entry and tests

Enter a positive roll number, a nonblank name up to 49 bytes, and five whole marks from 0 to 100. Invalid fields prompt again. Changing a roll number to one already in use leaves the original record intact.

Run the regression tests from the project root with MinGW in PowerShell. Use a new directory for the temporary data file.

```powershell
g++ -std=c++11 tests/records.cpp -o records.exe
New-Item -ItemType Directory record-test
Set-Location record-test
..\records.exe
```
