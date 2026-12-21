#include <sstream>
#include <string>
#include <limits>
//***************************************************************
//                   HEADER FILES USED IN PROJECT
//****************************************************************

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>     // strcmp, strstr, strlen
#include <cctype>      // tolower
#include <cstdlib>     // system, remove, rename
#include <conio.h>     // _getch() for password masking (Windows)
using namespace std;

//***************************************************************
//                   PROJECT CONSTANTS
//****************************************************************

const int  MAX_STUDENTS    = 200;
const char ADMIN_PASSWORD[] = "admin123";   // Entry/Edit menu password
const char DATA_FILE[]      = "student.dat";
const char REPORT_FILE[]    = "student_report.txt";

//***************************************************************
//                   CLASS USED IN PROJECT
//****************************************************************

class student
{
    int    rollno;
    char   name[50];
    int    p_marks, c_marks, m_marks, e_marks, cs_marks;
    double per;
    char   grade;

    void calculate();   // Private: auto-called after getdata()

public:
    bool        getdata();           // Accept student data (with validation)
    void        showdata()     const; // Display full record
    void        show_tabular() const; // Display in one-line tabular format

    // Accessor (getter) functions
    int         retrollno()    const { return rollno;   }
    double      getper()       const { return per;      }
    char        getgrade()     const { return grade;    }
    const char* getname()      const { return name;     }
    int         getp()         const { return p_marks;  }
    int         getchem()      const { return c_marks;  }
    int         getmath()      const { return m_marks;  }
    int         gete()         const { return e_marks;  }
    int         getcs()        const { return cs_marks; }
};

//***************************************************************
//              CALCULATE PERCENTAGE AND GRADE
//   Formula : percentage = (P + C + M + E + CS) / 5.0
//   Grade   : A >= 60 | B >= 50 | C >= 33 | F < 33
//****************************************************************

void student::calculate()
{
    per = (p_marks + c_marks + m_marks + e_marks + cs_marks) / 5.0;
    if      (per >= 60) grade = 'A';
    else if (per >= 50) grade = 'B';
    else if (per >= 33) grade = 'C';
    else                grade = 'F';
}

//***************************************************************
//        FUNCTION TO GET STUDENT DATA FROM USER
//    NEW: Input validation ensures marks are within 0-100
//****************************************************************

static bool readNumber(const char* prompt, int low, int high, int& value)
{
    string line;
    while (cout << prompt && getline(cin, line))
    {
        istringstream input(line);
        char extra;
        int number;
        if ((input >> number) && !(input >> extra) && number >= low && number <= high)
        {
            value = number;
            return true;
        }
        cout << "Enter a whole number from " << low << " to " << high << ".\n";
    }
    return false;
}

bool student::getdata()
{
    if (!readNumber("\n Roll number: ", 1, numeric_limits<int>::max(), rollno))
        return false;
    string line;
    for (;;)
    {
        cout << "\n Student name (1-49 bytes): ";
        if (!getline(cin, line)) return false;
        if (line.size() < sizeof(name) && line.find_first_not_of(" \t\r") != string::npos)
            break;
    }
    strcpy(name, line.c_str());
    if (!readNumber("\n Physics (0-100): ", 0, 100, p_marks) ||
        !readNumber("\n Chemistry (0-100): ", 0, 100, c_marks) ||
        !readNumber("\n Maths (0-100): ", 0, 100, m_marks) ||
        !readNumber("\n English (0-100): ", 0, 100, e_marks) ||
        !readNumber("\n Computer Science (0-100): ", 0, 100, cs_marks))
        return false;
    calculate();
    return true;
}

//***************************************************************
//              FUNCTION TO SHOW STUDENT DATA
//****************************************************************

void student::showdata() const
{
    cout << "\n Roll Number          : " << rollno;
    cout << "\n Name                 : " << name;
    cout << "\n Marks in Physics     : " << p_marks;
    cout << "\n Marks in Chemistry   : " << c_marks;
    cout << "\n Marks in Maths       : " << m_marks;
    cout << "\n Marks in English     : " << e_marks;
    cout << "\n Marks in Comp. Sci.  : " << cs_marks;
    cout << "\n Percentage           : " << per << "%";
    cout << "\n Grade                : " << grade;
}

//***************************************************************
//          FUNCTION TO SHOW STUDENT DATA IN TABULAR FORMAT
//****************************************************************

void student::show_tabular() const
{
    cout << left  << setw(8)  << rollno
         << setw(20) << name
         << right << setw(5)  << p_marks
                  << setw(5)  << c_marks
                  << setw(5)  << m_marks
                  << setw(5)  << e_marks
                  << setw(5)  << cs_marks
                  << setw(9)  << fixed << setprecision(2) << per
                  << setw(7)  << grade
         << "\n";
}

//***************************************************************
//                   FUNCTION DECLARATIONS
//****************************************************************

// Core CRUD operations
void write_student();
void display_all();
void display_sp(int);
void modify_student(int);
void delete_student(int);

// Result / report functions
void class_result();
void class_statistics();  // NEW: Analytics & statistics
void sort_records();       // NEW: Sort by %, name, or roll no
void export_report();      // NEW: Export to student_report.txt

// Search functions
void search_by_name();     // NEW: Case-insensitive partial name search

// Helper functions
bool rollno_exists(int);   // NEW: Duplicate roll number check
bool verify_password();    // NEW: Password-masked admin login

// Menu / UI functions
void result();
void intro();
void entry_menu();

//***************************************************************
//                   THE MAIN FUNCTION OF PROGRAM
//****************************************************************

int main()
{
    char ch;
    cout.setf(ios::fixed | ios::showpoint);
    cout << setprecision(2);
    intro();
    do
    {
        system("cls");
        cout << "\n\n\n\t MAIN MENU";
        cout << "\n\n\t 01. RESULT MENU";
        cout << "\n\n\t 02. ENTRY/EDIT MENU  [Password Protected]";
        cout << "\n\n\t 03. EXIT";
        cout << "\n\n\t Please Select Your Option (1-3) : ";
        if (!(cin >> ch)) exit(0);
        switch (ch)
        {
            case '1': result();      break;
            case '2': entry_menu();  break;
            case '3':                break;
            default : cout << "\a";
        }
    } while (ch != '3');
    return 0;
}

//***************************************************************
//    HELPER: CHECK IF A ROLL NUMBER ALREADY EXISTS IN FILE
//    NEW FEATURE: Prevents duplicate records
//****************************************************************

bool rollno_exists(int n)
{
    student st;
    ifstream inFile(DATA_FILE, ios::binary);
    if (!inFile) return false;
    while (inFile.read(reinterpret_cast<char*>(&st), sizeof(student)))
    {
        if (st.retrollno() == n)
        {
            inFile.close();
            return true;
        }
    }
    inFile.close();
    return false;
}

//***************************************************************
//    HELPER: ADMIN PASSWORD VERIFICATION
//    NEW FEATURE: Masks password input with '*' using _getch()
//    Default password : admin123
//****************************************************************

bool verify_password()
{
    char pass[30];
    int  idx = 0;
    char ch;

    cout << "\n\n\t Enter Admin Password : ";
    while ((ch = (char)_getch()) != '\r' && idx < 29)
    {
        if (ch == '\b')   // Handle backspace
        {
            if (idx > 0) { cout << "\b \b"; idx--; }
        }
        else
        {
            cout << '*';
            pass[idx++] = ch;
        }
    }
    pass[idx] = '\0';
    cout << "\n";

    if (strcmp(pass, ADMIN_PASSWORD) == 0)
        return true;

    cout << "\n\t [!] Incorrect Password! Access Denied.";
    cin.ignore();
    cin.get();
    return false;
}

//***************************************************************
//    FUNCTION TO WRITE (CREATE) A STUDENT RECORD IN FILE
//    NEW FEATURE: Checks for duplicate roll number before saving
//****************************************************************

void write_student()
{
    student st;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (!st.getdata()) return;

    // Duplicate roll number check
    if (rollno_exists(st.retrollno()))
    {
        cout << "\n\n [!] Roll Number " << st.retrollno()
             << " already exists! Record NOT saved.";
        cout << "\n     Use the Modify option to update an existing record.";
        cin.get();
        return;
    }

    ofstream outFile(DATA_FILE, ios::binary | ios::app);
    outFile.write(reinterpret_cast<char*>(&st), sizeof(student));
    outFile.close();
    cout << "\n\n Student record Has Been Created Successfully!";
    cin.get();
}

//***************************************************************
//          FUNCTION TO READ ALL RECORDS FROM FILE
//****************************************************************

void display_all()
{
    student st;
    ifstream inFile(DATA_FILE, ios::binary);
    if (!inFile)
    {
        cout << "File could not be open !! Press any Key...";
        cin.ignore(); cin.get();
        return;
    }
    int count = 0;
    cout << "\n\n\n\t\t DISPLAY ALL RECORDS\n";
    while (inFile.read(reinterpret_cast<char*>(&st), sizeof(student)))
    {
        st.showdata();
        cout << "\n\n ====================================\n";
        count++;
    }
    inFile.close();
    if (count == 0)
        cout << "\n No records found in file.";
    else
        cout << "\n Total Records : " << count;
    cin.ignore();
    cin.get();
}

//***************************************************************
//       FUNCTION TO READ A SPECIFIC RECORD (BY ROLL NUMBER)
//****************************************************************

void display_sp(int n)
{
    student st;
    ifstream inFile(DATA_FILE, ios::binary);
    if (!inFile)
    {
        cout << "File could not be open !! Press any Key...";
        cin.ignore(); cin.get();
        return;
    }
    bool flag = false;
    while (inFile.read(reinterpret_cast<char*>(&st), sizeof(student)))
    {
        if (st.retrollno() == n)
        {
            st.showdata();
            flag = true;
        }
    }
    inFile.close();
    if (!flag)
        cout << "\n\n Record not found for Roll Number : " << n;
    cin.ignore();
    cin.get();
}

//***************************************************************
//         NEW FEATURE : SEARCH STUDENT BY NAME
//    Case-insensitive partial name matching using strstr()
//    Example: searching "raj" will match "Rajesh", "RAJAN"
//****************************************************************

void search_by_name()
{
    student st;
    ifstream inFile(DATA_FILE, ios::binary);
    if (!inFile)
    {
        cout << "File could not be open !! Press any Key...";
        cin.ignore(); cin.get();
        return;
    }

    char keyword[50], lkw[50], lname[50];
    cout << "\n\n Enter Name or Keyword to Search : ";
    cin.getline(keyword, 50);   // cin.ignore() already called before this

    // Convert keyword to lowercase for case-insensitive matching
    int klen = (int)strlen(keyword);
    for (int i = 0; i < klen; i++)
        lkw[i] = (char)tolower((unsigned char)keyword[i]);
    lkw[klen] = '\0';

    bool found = false;
    cout << "\n Search Results for \"" << keyword << "\" :\n";
    cout << " =========================================\n";

    while (inFile.read(reinterpret_cast<char*>(&st), sizeof(student)))
    {
        // Convert student name to lowercase
        const char* sname = st.getname();
        int slen = (int)strlen(sname);
        for (int i = 0; i < slen; i++)
            lname[i] = (char)tolower((unsigned char)sname[i]);
        lname[slen] = '\0';

        // Partial match: check if keyword appears anywhere in name
        if (strstr(lname, lkw) != nullptr)
        {
            st.showdata();
            cout << "\n\n ====================================\n";
            found = true;
        }
    }
    inFile.close();

    if (!found)
        cout << "\n No records found matching \"" << keyword << "\"\n";
    cin.get();
}

//***************************************************************
//              FUNCTION TO MODIFY RECORD IN FILE
//****************************************************************

void modify_student(int n)
{
    bool found = false;
    student st;
    fstream File(DATA_FILE, ios::binary | ios::in | ios::out);
    if (!File)
    {
        cout << "File could not be open !! Press any Key...";
        cin.ignore(); cin.get();
        return;
    }
    while (!found && File.read(reinterpret_cast<char*>(&st), sizeof(student)))
    {
        if (st.retrollno() == n)
        {
            st.showdata();
            cout << "\n\n Please Enter The New Details of Student:\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (!st.getdata()) return;
            if (st.retrollno() != n && rollno_exists(st.retrollno()))
            {
                cout << "\n Roll number already exists. Record unchanged.";
                cin.get();
                return;
            }
            int pos = (-1) * static_cast<int>(sizeof(st));
            File.seekp(pos, ios::cur);
            File.write(reinterpret_cast<char*>(&st), sizeof(student));
            cout << "\n\n\t Record Updated Successfully!";
            found = true;
        }
    }
    File.close();
    if (!found)
        cout << "\n\n Record Not Found for Roll Number : " << n;
    if (!found) cin.ignore();
    cin.get();
}

//***************************************************************
//              FUNCTION TO DELETE RECORD FROM FILE
//   Uses Temp.dat as intermediate buffer, then replaces original
//****************************************************************

void delete_student(int n)
{
    student st;
    ifstream inFile(DATA_FILE, ios::binary);
    if (!inFile)
    {
        cout << "File could not be open !! Press any Key...";
        cin.ignore(); cin.get();
        return;
    }
    ofstream outFile("Temp.dat", ios::binary);
    bool found = false;
    inFile.seekg(0, ios::beg);
    while (inFile.read(reinterpret_cast<char*>(&st), sizeof(student)))
    {
        if (st.retrollno() != n)
            outFile.write(reinterpret_cast<char*>(&st), sizeof(student));
        else
            found = true;
    }
    outFile.close();
    inFile.close();
    remove(DATA_FILE);
    rename("Temp.dat", DATA_FILE);
    if (found)
        cout << "\n\n\t Record Deleted Successfully!";
    else
        cout << "\n\n\t Record Not Found for Roll Number : " << n;
    cin.ignore();
    cin.get();
}

//***************************************************************
//         FUNCTION TO DISPLAY ALL STUDENTS GRADE REPORT
//                      (Tabular Format)
//****************************************************************

void class_result()
{
    student st;
    ifstream inFile(DATA_FILE, ios::binary);
    if (!inFile)
    {
        cout << "File could not be open !! Press any Key...";
        cin.ignore(); cin.get();
        return;
    }
    cout << "\n\n\t\t ALL STUDENTS RESULT\n\n";
    cout << " ================================================================\n";
    cout << left  << setw(8)  << " R.No"
         << setw(20) << "Name"
         << right << setw(5)  << "P"
                  << setw(5)  << "C"
                  << setw(5)  << "M"
                  << setw(5)  << "E"
                  << setw(5)  << "CS"
                  << setw(9)  << "%age"
                  << setw(7)  << "Grade"
         << "\n";
    cout << " ================================================================\n";
    while (inFile.read(reinterpret_cast<char*>(&st), sizeof(student)))
        st.show_tabular();
    cout << " ================================================================\n";
    inFile.close();
    cin.ignore();
    cin.get();
}

//***************************************************************
//         NEW FEATURE : CLASS STATISTICS & ANALYTICS
//   Displays: class average, topper, lowest scorer, pass/fail
//             count, grade distribution, subject-wise toppers
//****************************************************************

void class_statistics()
{
    student arr[MAX_STUDENTS];
    int count = 0;

    ifstream inFile(DATA_FILE, ios::binary);
    if (!inFile)
    {
        cout << "File could not be open !! Press any Key...";
        cin.ignore(); cin.get();
        return;
    }
    while (count < MAX_STUDENTS &&
           inFile.read(reinterpret_cast<char*>(&arr[count]), sizeof(student)))
        count++;
    inFile.close();

    if (count == 0)
    {
        cout << "\n No records found! Add student records first.";
        cin.ignore(); cin.get();
        return;
    }

    // Initialize with first record
    double totalPer = 0;
    double maxPer   = arr[0].getper(), minPer = arr[0].getper();
    int    topIdx   = 0, weakIdx = 0;
    int    passCount = 0;
    int    aCount = 0, bCount = 0, cCount = 0, fCount = 0;
    int    maxP = arr[0].getp(),    pTop = 0;
    int    maxC = arr[0].getchem(), cTop = 0;
    int    maxM = arr[0].getmath(), mTop = 0;
    int    maxE = arr[0].gete(),    eTop = 0;
    int    maxCS= arr[0].getcs(),   csTop= 0;

    for (int i = 0; i < count; i++)
    {
        totalPer += arr[i].getper();

        // Topper and weakest
        if (arr[i].getper() > maxPer) { maxPer = arr[i].getper(); topIdx  = i; }
        if (arr[i].getper() < minPer) { minPer = arr[i].getper(); weakIdx = i; }

        // Pass / fail
        if (arr[i].getgrade() != 'F') passCount++;

        // Grade distribution
        switch (arr[i].getgrade())
        {
            case 'A': aCount++; break;
            case 'B': bCount++; break;
            case 'C': cCount++; break;
            default : fCount++; break;
        }

        // Subject-wise toppers
        if (arr[i].getp()    > maxP)  { maxP  = arr[i].getp();    pTop  = i; }
        if (arr[i].getchem() > maxC)  { maxC  = arr[i].getchem(); cTop  = i; }
        if (arr[i].getmath() > maxM)  { maxM  = arr[i].getmath(); mTop  = i; }
        if (arr[i].gete()    > maxE)  { maxE  = arr[i].gete();    eTop  = i; }
        if (arr[i].getcs()   > maxCS) { maxCS = arr[i].getcs();   csTop = i; }
    }

    double avgPer   = totalPer / count;
    double passRate = (passCount * 100.0) / count;
    int    failCount= count - passCount;

    cout << "\n\n\t\t CLASS STATISTICS & ANALYTICS\n";
    cout << " =============================================================\n";
    cout << left << setw(28) << " Total Students"     << ": " << count              << "\n";
    cout << left << setw(28) << " Class Average"      << ": " << fixed << setprecision(2)
                                                              << avgPer << "%"       << "\n";
    cout << left << setw(28) << " Class Topper"       << ": " << arr[topIdx].getname()
                                                              << "  (" << maxPer << "%)" << "\n";
    cout << left << setw(28) << " Lowest Scorer"      << ": " << arr[weakIdx].getname()
                                                              << "  (" << minPer << "%)" << "\n";
    cout << left << setw(28) << " Students Passed"    << ": " << passCount
                                                              << "  (" << setprecision(1) << passRate << "%)" << "\n";
    cout << left << setw(28) << " Students Failed"    << ": " << failCount              << "\n";
    cout << " =============================================================\n";
    cout << " Grade Distribution :\n";
    cout << "   Grade A  (>= 60%) : " << aCount << " student(s)\n";
    cout << "   Grade B  (>= 50%) : " << bCount << " student(s)\n";
    cout << "   Grade C  (>= 33%) : " << cCount << " student(s)\n";
    cout << "   Grade F  (<  33%) : " << fCount << " student(s)\n";
    cout << " =============================================================\n";
    cout << " Subject-wise Toppers :\n";
    cout << "   Physics          : " << arr[pTop].getname()  << "  (" << maxP  << " marks)\n";
    cout << "   Chemistry        : " << arr[cTop].getname()  << "  (" << maxC  << " marks)\n";
    cout << "   Maths            : " << arr[mTop].getname()  << "  (" << maxM  << " marks)\n";
    cout << "   English          : " << arr[eTop].getname()  << "  (" << maxE  << " marks)\n";
    cout << "   Computer Science : " << arr[csTop].getname() << "  (" << maxCS << " marks)\n";
    cout << " =============================================================\n";

    cin.ignore();
    cin.get();
}

//***************************************************************
//         NEW FEATURE : SORT AND DISPLAY RECORDS
//   Sort criteria : 1. Percentage (Desc)
//                   2. Name       (A-Z)
//                   3. Roll No    (Asc)
//   Algorithm     : Bubble Sort (in-memory, display only)
//****************************************************************

void sort_records()
{
    student arr[MAX_STUDENTS];
    int count = 0;

    ifstream inFile(DATA_FILE, ios::binary);
    if (!inFile)
    {
        cout << "File could not be open !! Press any Key...";
        cin.ignore(); cin.get();
        return;
    }
    while (count < MAX_STUDENTS &&
           inFile.read(reinterpret_cast<char*>(&arr[count]), sizeof(student)))
        count++;
    inFile.close();

    if (count == 0)
    {
        cout << "\n No records found! Add student records first.";
        cin.ignore(); cin.get();
        return;
    }

    char ch;
    cout << "\n\n\t SORT RECORDS BY :";
    cout << "\n\n\t 1. Percentage   (Highest First)";
    cout << "\n\n\t 2. Name         (Alphabetical A-Z)";
    cout << "\n\n\t 3. Roll Number  (Ascending)";
    cout << "\n\n\t Enter Choice (1/2/3) : ";
    if (!(cin >> ch)) exit(0);

    // Bubble Sort (in-memory)
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            bool doSwap = false;
            if      (ch == '1' && arr[j].getper()    < arr[j+1].getper())            doSwap = true;
            else if (ch == '2' && strcmp(arr[j].getname(), arr[j+1].getname()) > 0)  doSwap = true;
            else if (ch == '3' && arr[j].retrollno() > arr[j+1].retrollno())         doSwap = true;

            if (doSwap)
            {
                student temp = arr[j];
                arr[j]       = arr[j+1];
                arr[j+1]     = temp;
            }
        }
    }

    system("cls");
    const char* label = (ch == '1') ? "SORTED BY PERCENTAGE (Highest First)"
                      : (ch == '2') ? "SORTED BY NAME (A-Z)"
                      :               "SORTED BY ROLL NUMBER (Ascending)";
    cout << "\n\n\t " << label << "\n\n";
    cout << " ================================================================\n";
    cout << left  << setw(8)  << " R.No"
         << setw(20) << "Name"
         << right << setw(5)  << "P"
                  << setw(5)  << "C"
                  << setw(5)  << "M"
                  << setw(5)  << "E"
                  << setw(5)  << "CS"
                  << setw(9)  << "%age"
                  << setw(7)  << "Grade"
         << "\n";
    cout << " ================================================================\n";
    for (int i = 0; i < count; i++)
        arr[i].show_tabular();
    cout << " ================================================================\n";

    cin.ignore();
    cin.get();
}

//***************************************************************
//         NEW FEATURE : EXPORT REPORT TO TEXT FILE
//   Exports all student records + class average to
//   student_report.txt in the same directory as the exe
//****************************************************************

void export_report()
{
    student st;
    ifstream inFile(DATA_FILE, ios::binary);
    if (!inFile)
    {
        cout << "File could not be open !! Press any Key...";
        cin.ignore(); cin.get();
        return;
    }

    ofstream repFile(REPORT_FILE, ios::out);

    repFile << " ================================================================\n";
    repFile << "          STUDENT REPORT CARD MANAGEMENT SYSTEM\n";
    repFile << "                     Exported Report\n";
    repFile << " ================================================================\n";
    repFile << left  << setw(8)  << " R.No"
            << setw(20) << "Name"
            << right << setw(5)  << "PHY"
                     << setw(5)  << "CHM"
                     << setw(5)  << "MTH"
                     << setw(5)  << "ENG"
                     << setw(5)  << "CS"
                     << setw(9)  << "%age"
                     << setw(7)  << "Grade"
            << "\n";
    repFile << " ================================================================\n";

    int    count    = 0;
    double totalPer = 0;

    while (inFile.read(reinterpret_cast<char*>(&st), sizeof(student)))
    {
        repFile << left  << setw(8)  << st.retrollno()
                << setw(20) << st.getname()
                << right << setw(5)  << st.getp()
                         << setw(5)  << st.getchem()
                         << setw(5)  << st.getmath()
                         << setw(5)  << st.gete()
                         << setw(5)  << st.getcs()
                         << setw(9)  << fixed << setprecision(2) << st.getper()
                         << setw(7)  << st.getgrade()
                << "\n";
        totalPer += st.getper();
        count++;
    }
    inFile.close();

    repFile << " ================================================================\n";
    if (count > 0)
        repFile << " Class Average  : " << fixed << setprecision(2)
                << totalPer / count << "%\n";
    repFile << " Total Students : " << count << "\n";
    repFile << " ================================================================\n";
    repFile << "   Generated by: Student Report Card Management System\n";
    repFile << "   Author      : Poonam Mahawar, IIIT Bhagalpur\n";
    repFile.close();

    cout << "\n\n [SUCCESS] Report exported to '" << REPORT_FILE << "'!";
    cout << "\n           File is saved in the same folder as the program.";
    cin.ignore();
    cin.get();
}

//***************************************************************
//              FUNCTION TO DISPLAY RESULT MENU
//   Now includes: Statistics, Sort, Export options
//****************************************************************

void result()
{
    char ch;
    int  rno;
    system("cls");
    cout << "\n\n\n\t RESULT MENU";
    cout << "\n\n\t 1. Class Result          (Tabular View)";
    cout << "\n\n\t 2. Student Report Card   (By Roll Number)";
    cout << "\n\n\t 3. Class Statistics      (Analytics)";
    cout << "\n\n\t 4. Sort & Display Records";
    cout << "\n\n\t 5. Export Report to File";
    cout << "\n\n\t 6. Back to Main Menu";
    cout << "\n\n\n\t Enter Choice (1-6) : ";
    if (!(cin >> ch)) exit(0);
    system("cls");
    switch (ch)
    {
        case '1': class_result();    break;
        case '2':
            cout << "\n\n\t Enter Roll Number of Student : ";
            cin  >> rno;
            display_sp(rno);
            break;
        case '3': class_statistics(); break;
        case '4': sort_records();     break;
        case '5': export_report();    break;
        case '6':                     break;
        default : cout << "\a";
    }
}

//***************************************************************
//                   INTRODUCTION FUNCTION
//****************************************************************

void intro()
{
    cout << "\n\n\n\t\t   STUDENT";
    cout << "\n\n\t\t REPORT CARD";
    cout << "\n\n\t\t   PROJECT";
    cout << "\n\n\n\t MADE BY : Poonam Mahawar";
    cout << "\n\t COLLEGE : IIIT Bhagalpur";
    cout << "\n\n\t Press ENTER to continue...";
    cin.get();
}

//***************************************************************
//        ENTRY / EDIT MENU FUNCTION
//   NEW FEATURE: Password protected (default: admin123)
//   NEW OPTION : Search by Name added as option 4
//****************************************************************

void entry_menu()
{
    // Password verification gate
    if (!verify_password())
        return;

    char ch;
    int  num;
    system("cls");
    cout << "\n\n\n\t ENTRY / EDIT MENU";
    cout << "\n\n\t 1. CREATE STUDENT RECORD";
    cout << "\n\n\t 2. DISPLAY ALL STUDENTS RECORDS";
    cout << "\n\n\t 3. SEARCH STUDENT RECORD  (By Roll Number)";
    cout << "\n\n\t 4. SEARCH STUDENT RECORD  (By Name)";
    cout << "\n\n\t 5. MODIFY STUDENT RECORD";
    cout << "\n\n\t 6. DELETE STUDENT RECORD";
    cout << "\n\n\t 7. BACK TO MAIN MENU";
    cout << "\n\n\t Please Enter Your Choice (1-7) : ";
    if (!(cin >> ch)) exit(0);
    system("cls");
    switch (ch)
    {
        case '1': write_student();  break;
        case '2': display_all();    break;
        case '3':
            cout << "\n\n\t Please Enter The Roll Number : ";
            cin  >> num;
            display_sp(num);
            break;
        case '4':
            cin.ignore();           // Consume '\n' left by cin >> ch
            search_by_name();
            break;
        case '5':
            cout << "\n\n\t Please Enter The Roll Number : ";
            cin  >> num;
            modify_student(num);
            break;
        case '6':
            cout << "\n\n\t Please Enter The Roll Number : ";
            cin  >> num;
            delete_student(num);
            break;
        case '7': break;
        default : cout << "\a"; entry_menu(); break;
    }
}

//***************************************************************
//                      END OF PROJECT
//***************************************************************
