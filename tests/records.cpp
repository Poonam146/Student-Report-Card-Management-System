// Run in a dedicated test directory. The fixture must never overwrite user data.
#define main report_menu_main
#include "../student-report-card-project.cpp"
#undef main
#include <cassert>

int main()
{
    if (ifstream(DATA_FILE).good()) return 2;
    istringstream data("0\nabc\n1\n \n" + string(50, 'x') +
        "\nAda Lee\n-1\n101\n60x\n1.5\n60\n0\n100\n70\n70\n"
        "2\nBob\n50\n50\n50\n50\n50\n"
        "\n2\nChanged\n30\n30\n30\n30\n30\n\n"
        "\n1\nUpdated\n33\n33\n33\n33\n33\n\n"
        "3\nIncomplete\n42\n");
    streambuf* previous = cin.rdbuf(data.rdbuf());
    student a, b;
    assert(a.getdata() && b.getdata());
    assert(a.retrollno() == 1 && !strcmp(a.getname(), "Ada Lee"));
    assert(a.getper() == 60 && a.getgrade() == 'A' && b.getgrade() == 'B');
    {
        ofstream out(DATA_FILE, ios::binary);
        out.write(reinterpret_cast<char*>(&a), sizeof(a));
        out.write(reinterpret_cast<char*>(&b), sizeof(b));
        assert(out);
    }
    modify_student(1);
    assert(rollno_exists(1));
    modify_student(1);
    {
        ifstream in(DATA_FILE, ios::binary);
        assert(in.read(reinterpret_cast<char*>(&a), sizeof(a)));
        assert(in.read(reinterpret_cast<char*>(&b), sizeof(b)));
        assert(a.getgrade() == 'C' && !strcmp(a.getname(), "Updated"));
        assert(b.retrollno() == 2 && !strcmp(b.getname(), "Bob"));
    }
    assert(!a.getdata());
    cin.rdbuf(previous);
    remove(DATA_FILE);
    cout << "\nRecord tests passed\n";
}
