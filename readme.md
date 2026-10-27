# 📋 Student Report Card Management System

A **C++ console application** for managing student academic records. Built using file handling (binary files) to persistently store, retrieve, update, and delete student data with automatic grade calculation.

---

## 📌 Table of Contents

- [Features](#features)
- [Project Structure](#project-structure)
- [How It Works](#how-it-works)
- [Grade Calculation](#grade-calculation)
- [How to Compile & Run](#how-to-compile--run)
- [Menu Navigation](#menu-navigation)
- [Input / Output Examples](#input--output-examples)
  - [1. Adding a Student Record](#1-adding-a-student-record)
  - [2. Displaying All Records](#2-displaying-all-records)
  - [3. Searching a Student by Roll Number](#3-searching-a-student-by-roll-number)
  - [4. Modifying a Student Record](#4-modifying-a-student-record)
  - [5. Deleting a Student Record](#5-deleting-a-student-record)
  - [6. Viewing Class Result (Tabular)](#6-viewing-class-result-tabular)
- [Data Storage](#data-storage)
- [Author](#author)

---

## ✨ Features

| Feature | Description |
|---|---|
| ➕ Create Record | Add a new student with marks in 5 subjects |
| 📄 Display All | View all stored student records |
| 🔍 Search Record | Look up a student by roll number |
| ✏️ Modify Record | Update any existing student's details |
| 🗑️ Delete Record | Remove a student record permanently |
| 📊 Class Result | View all students in a formatted tabular report |
| 🎓 Auto Grading | Automatically calculate percentage and grade |

---

## 🗂️ Project Structure

```
Student-Report-Card-Management-System/
├── student-report-card-project.cpp   # Main source code
├── student.dat                        # Binary data file (auto-created at runtime)
└── readme.md                          # Project documentation
```

---

## ⚙️ How It Works

The program uses a `student` class that stores:

| Field | Type | Description |
|---|---|---|
| `rollno` | `int` | Unique student roll number |
| `name` | `char[50]` | Student name (up to 50 characters) |
| `p_marks` | `int` | Physics marks (out of 100) |
| `c_marks` | `int` | Chemistry marks (out of 100) |
| `m_marks` | `int` | Maths marks (out of 100) |
| `e_marks` | `int` | English marks (out of 100) |
| `cs_marks` | `int` | Computer Science marks (out of 100) |
| `per` | `double` | Calculated percentage |
| `grade` | `char` | Calculated grade (A / B / C / F) |

All records are saved as binary data to `student.dat` using `fstream`.

---

## 🎓 Grade Calculation

The grade is automatically calculated based on the average percentage across all 5 subjects:

| Percentage | Grade |
|---|---|
| ≥ 60% | **A** |
| ≥ 50% | **B** |
| ≥ 33% | **C** |
| < 33% | **F** (Fail) |

> **Formula:** `percentage = (Physics + Chemistry + Maths + English + CS) / 5.0`

---

## 🚀 How to Compile & Run

### Using g++ (MinGW / GCC)
```bash
g++ student-report-card-project.cpp -o student_report
./student_report
```

### Using an IDE
Open `student-report-card-project.cpp` in any C++ IDE (Code::Blocks, Dev-C++, Visual Studio) and run it directly.

> **Note:** The binary data file `student.dat` is created automatically in the working directory when you first add a student record.

---

## 🗺️ Menu Navigation

```
STUDENT
 REPORT CARD
  PROJECT

MADE BY : Poonam Mahawar
COLLEGE : IIIT Bhagalpur
[Press ENTER to continue]

        MAIN MENU

    01. RESULT MENU
    02. ENTRY/EDIT MENU
    03. EXIT

    Please Select Your Option (1-3):
```

### Entry/Edit Menu
```
        ENTRY MENU

    1. CREATE STUDENT RECORD
    2. DISPLAY ALL STUDENTS RECORDS
    3. SEARCH STUDENT RECORD
    4. MODIFY STUDENT RECORD
    5. DELETE STUDENT RECORD
    6. BACK TO MAIN MENU

    Please Enter Your Choice (1-6):
```

### Result Menu
```
        RESULT MENU

    1. Class Result
    2. Student Report Card
    3. Back to Main Menu

    Enter Choice (1/2/3)?
```

---

## 📥📤 Input / Output Examples

---

### 1. Adding a Student Record

**Navigation:** `Main Menu → 2 (Entry/Edit Menu) → 1 (Create Student Record)`

**Input:**
```
Enter The roll number of student: 101

Enter The Name of student: Rahul Sharma

Enter The marks in physics out of 100 : 78
Enter The marks in chemistry out of 100 : 85
Enter The marks in maths out of 100 : 90
Enter The marks in english out of 100 : 72
Enter The marks in computer science out of 100 : 95
```

**Output:**
```
Student record Has Been Created
[Press ENTER to continue]
```

> The record is saved to `student.dat`. The percentage (84.00%) and grade (A) are automatically calculated.

---

### 2. Displaying All Records

**Navigation:** `Main Menu → 2 (Entry/Edit Menu) → 2 (Display All Students Records)`

**Input:** *(No input required — reads directly from file)*

**Output:**
```
        DISPLAY ALL RECORD !!!

Roll number of student : 101
Name of student : Rahul Sharma
Marks in Physics : 78
Marks in Chemistry : 85
Marks in Maths : 90
Marks in English : 72
Marks in Computer Science : 95
Percentage of student is  : 84.00
Grade of student is : A

====================================

Roll number of student : 102
Name of student : Priya Verma
Marks in Physics : 45
Marks in Chemistry : 50
Marks in Maths : 38
Marks in English : 55
Marks in Computer Science : 42
Percentage of student is  : 46.00
Grade of student is : C

====================================
[Press ENTER to continue]
```

---

### 3. Searching a Student by Roll Number

**Navigation:** `Main Menu → 2 (Entry/Edit Menu) → 3 (Search Student Record)`

**Input:**
```
Please Enter The roll number: 101
```

**Output (Record Found):**
```
Roll number of student : 101
Name of student : Rahul Sharma
Marks in Physics : 78
Marks in Chemistry : 85
Marks in Maths : 90
Marks in English : 72
Marks in Computer Science : 95
Percentage of student is  : 84.00
Grade of student is : A
[Press ENTER to continue]
```

**Output (Record Not Found):**
```
record not exist
[Press ENTER to continue]
```

---

### 4. Modifying a Student Record

**Navigation:** `Main Menu → 2 (Entry/Edit Menu) → 4 (Modify Student Record)`

**Input (Step 1 — Enter roll number to modify):**
```
Please Enter The roll number: 101
```

**Output (shows existing data):**
```
Roll number of student : 101
Name of student : Rahul Sharma
Marks in Physics : 78
Marks in Chemistry : 85
Marks in Maths : 90
Marks in English : 72
Marks in Computer Science : 95
Percentage of student is  : 84.00
Grade of student is : A

Please Enter The New Details of student
```

**Input (Step 2 — Enter updated data):**
```
Enter The roll number of student: 101

Enter The Name of student: Rahul Sharma

Enter The marks in physics out of 100 : 88
Enter The marks in chemistry out of 100 : 91
Enter The marks in maths out of 100 : 94
Enter The marks in english out of 100 : 80
Enter The marks in computer science out of 100 : 97
```

**Output:**
```
     Record Updated
[Press ENTER to continue]
```

**Output (if roll number does not exist):**
```
 Record Not Found
[Press ENTER to continue]
```

---

### 5. Deleting a Student Record

**Navigation:** `Main Menu → 2 (Entry/Edit Menu) → 5 (Delete Student Record)`

**Input:**
```
Please Enter The roll number: 102
```

**Output:**
```
    Record Deleted ..
[Press ENTER to continue]
```

> **How it works internally:** The program copies all records *except* the deleted one into a temporary file `Temp.dat`, then replaces `student.dat` with it.

---

### 6. Viewing Class Result (Tabular)

**Navigation:** `Main Menu → 1 (Result Menu) → 1 (Class Result)`

**Input:** *(No input required)*

**Output:**
```
        ALL STUDENTS RESULT

=============================================================
R.No       Name          P   C   M   E   CS   %age   Grade
=============================================================
101      Rahul Sharma    88  91  94  80  97   90.00    A
103      Anita Singh     55  60  48  65  52   56.00    B
104      Mohit Kumar     30  28  35  40  25   31.60    F
=============================================================
[Press ENTER to continue]
```

#### Viewing Individual Student Report Card

**Navigation:** `Main Menu → 1 (Result Menu) → 2 (Student Report Card)`

**Input:**
```
Enter Roll Number Of Student : 103
```

**Output:**
```
Roll number of student : 103
Name of student : Anita Singh
Marks in Physics : 55
Marks in Chemistry : 60
Marks in Maths : 48
Marks in English : 65
Marks in Computer Science : 52
Percentage of student is  : 56.00
Grade of student is : B
[Press ENTER to continue]
```

---

## 💾 Data Storage

- All records are stored in a **binary file** named `student.dat` in the same directory as the executable.
- The file is created automatically when the first record is added.
- Records are stored using C++ `fstream` with binary I/O (`ios::binary`).
- The file persists between program runs — your data is saved permanently.

---

## 👤 Author

**Poonam Mahawar**  
IIIT Bhagalpur
