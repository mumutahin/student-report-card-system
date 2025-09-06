#include <bits/stdc++.h>
#include<windows.h>
using namespace std;

pair<string, float> getGradeInfo(int mark)
{
    if (mark >= 80)
        return {"A+", 4.00};
    else if (mark >= 75)
        return {"A", 3.75};
    else if (mark >= 70)
        return {"A-", 3.50};
    else if (mark >= 65)
        return {"B+", 3.25};
    else if (mark >= 60)
        return {"B", 3.00};
    else if (mark >= 55)
        return {"B-", 2.75};
    else if (mark >= 50)
        return {"C+", 2.50};
    else if (mark >= 45)
        return {"C", 2.25};
    else if (mark >= 40)
        return {"D", 2.00};
    else
        return {"F", 0.00};
}

struct Student
{
    string id;
    string name;
    string studentClass;
    string section;
    unordered_map<string, int> marks;
    float gpa;

    Student() : gpa(0.0f) {}

    void calculateGPA()
    {
        if (marks.empty())
        {
            gpa = 0.0;
            return;
        }
        float totalPoints = 0.0;
        for (auto &m : marks)
        {
            totalPoints += getGradeInfo(m.second).second;
        }
        gpa = totalPoints / marks.size();
    }

    void displayReport() const
    {

        cout << "\033[1mID      : " << id << "\n"
             << "\033[1mName    : " << name << "\n"
             << "\033[1mClass   : " << studentClass << "\n"
             << "\033[1mSection : " << section << "\033[0m\n";

        cout << "\nSubject-wise Details:\n\n";
        cout << left << "\033[1;33mSubject\033[0m" << string(15 - 7, ' ')   // "Subject" = 7
         << "\033[1;33mMarks\033[0m"<< string(10 - 5, ' ')   // "Marks" = 5
         << "\033[1;33mGrade\033[0m"<< string(10 - 5, ' ')   // "Grade" = 5
         << "\033[1;33mPoint\033[0m" << "\n";
         cout << string(45, '-') << "\n";
        for (const auto &m : marks)
        {
            pair<string, float> gradeInfo = getGradeInfo(m.second);
            string grade = gradeInfo.first;
            float point = gradeInfo.second;
            cout << left << setw(15) << m.first << setw(10) << m.second << setw(10) << grade << fixed << setprecision(2) << point << "\n";
        }
        cout << string(45, '-') << "\n";
        cout << "\n\033[1m\033[1;36mOverall GPA : \033[0m" << fixed << setprecision(2) << gpa << "\n";
    }
};

vector<Student> studentList;

// Helper functions

void clearScreen()
{
    system("cls");
}

string toLower(const string &s)
{
    string lower = s;
    for (char &c : lower)
        c = tolower(c);
    return lower;
}

bool isAlphanumeric(const string &s)
{
    for (char c : s)
        if (!isalnum(c))
            return false;
    return true;
}

bool isAlpha(const string &s)
{
    for (char c : s)
        if (!isalpha(c))
            return false;
    return true;
}

bool isValidName(const string &name)
{
    int dotCount = 0;
    for (char c : name)
    {
        if (isalpha(c) || c == ' ')
            continue;
        else if (c == '.')
        {
            ++dotCount;
            if (dotCount > 1)
                return false;
        }
        else
            return false;
    }
    return true;
}

void waitForEnter()
{
    cout << "\n\nPress Enter to return to main menu...";
    cin.get();
    clearScreen();
}

Student *findStudentByID(const string &id)
{
    for (auto &s : studentList)
        if (s.id == id)
            return &s;
    return nullptr;
}

void displayStudentList(const vector<Student> &list, const string &header)
{
    clearScreen();
    cout << "\n--- " << header << " ---\n\n";
    cout << left << setw(15) << "ID"
         << setw(25) << "Name"
         << setw(10) << "Class"
         << setw(10) << "Section" << "\n";
    cout << string(60, '-') << "\n";

    for (const auto &s : list)
    {
        cout << left << setw(15) << s.id
             << setw(25) << s.name
             << setw(10) << s.studentClass
             << setw(10) << s.section << "\n";
    }
}

void handleFullRecordMenu()
{
    while (true)
    {
        cout << "\nOptions:\n";
        cout << "\n1. View full record of a student\n";
        cout << "0. Return\n";

        int option;
        while (true)
        {
            cout << "\nEnter your choice: ";
            if (cin >> option)
                break;
            cout << "\nInvalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        if (option == 0)
            break;

        else if (option == 1)
        {
            cout << "\nEnter student ID: ";
            string id;
            cin >> id;
            id = toLower(id);
            Student *s = findStudentByID(id);
            if (s)
            {
                clearScreen();
                cout << "\n--- Full Record ---\n\n";
                s->displayReport();

                char backChoice;
                while (true)
                {
                    cout << "\nReturn to student list? (y/n): ";
                    cin >> backChoice;
                    backChoice = tolower(backChoice);
                    if (backChoice == 'y' || backChoice == 'n')
                    {
                        clearScreen();
                        break;
                    }
                    else
                        cout << "\nInvalid input. Please enter 'y' or 'n'.\n";
                }
            }
            else
                cout << "\nStudent with ID '" << id << "' not found.\n";
        }
        else
            cout << "\nInvalid option. Please choose 1 or 0.\n";
    }
}

int getPositiveInteger(const string &prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value && value > 0)
            return value;
        cout << "Invalid input. Please enter a positive integer.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string getAlphanumericInput(const string &prompt)
{
    string input;
    while (true)
    {
        cout << prompt;
        cin >> input;
        if (isAlphanumeric(input))
            return toLower(input);
        cout << "Invalid input. Section must be alphanumeric.\n";
    }
}

// File operations

void saveToFile(bool showMessage = true)
{
    ofstream fout("./students.txt");

    if (!fout)
    {
        cerr << "Error saving file.\n";
        return;
    }

    for (const auto &s : studentList)
    {
        fout << s.id << "," << s.name << "," << s.studentClass << "," << s.section << "," << s.gpa;
        for (auto &m : s.marks)
            fout << "," << m.first << ":" << m.second;
        fout << "\n";
    }

    fout.flush();
    fout.close();

    if (showMessage)
        cout << "Data saved to file.\n";
}

bool loadFromFile()
{
    ifstream fin("./students.txt");
    if (!fin)
    {
        clearScreen();
        cout << "No saved file found.\n";
        return false;
    }

    studentList.clear();
    string line;
    while (getline(fin, line))
    {
        try
        {
            Student s;
            s.marks.clear();

            size_t pos = 0;
            vector<string> tokens;
            while ((pos = line.find(',')) != string::npos)
            {
                string token = line.substr(0, pos);
                if (!token.empty() && token.back() == '\r')
                    token.pop_back();
                tokens.push_back(token);
                line.erase(0, pos + 1);
            }

            if (!line.empty() && line.back() == '\r')
                line.pop_back();
            tokens.push_back(line);

            if (tokens.size() < 5)
            {
                cerr << "Warning: Skipping malformed line: " << line << endl;
                continue;
            }

            s.id = toLower(tokens[0]);
            s.name = tokens[1];
            s.studentClass = tokens[2];
            s.section = toLower(tokens[3]);
            s.gpa = stof(tokens[4]);

            for (size_t i = 5; i < tokens.size(); ++i)
            {
                string token = tokens[i];
                if (!token.empty() && token.back() == '\r')
                    token.pop_back();
                size_t sep = token.find(':');
                if (sep != string::npos)
                {
                    string sub = toLower(token.substr(0, sep));
                    int mark = stoi(token.substr(sep + 1));
                    s.marks[sub] = mark;
                }
            }

            studentList.push_back(s);
        }
        catch (exception &e)
        {
            cerr << "Error reading line: " << line << "\nReason: " << e.what() << endl;
        }
    }

    fin.close();
    return true;
}

// Main functions

void addStudent()
{
    Student s;
    clearScreen();
    cout << "\033[1;36m+----------------------------------------------------+\033[0m\n";
    cout << "\033[1;36m|                \033[1;32mAdd New Student                     \033[1;36m|\n";
    cout << "\033[1;36m+----------------------------------------------------+\033[0m";
    while (true)
    {
        cout << "\nEnter ID[\033[1;31mEx:C241000\033[0m]     : ";
        string inputID;
        cin >> inputID;

        if (!isAlphanumeric(inputID))
        {
            cout << "\n\033[1;31mInvalid ID.Input only alphabets and numbers.\033[0m\n";
            continue;
        }

        string idKey = toLower(inputID);
        if (findStudentByID(idKey))
        {
            cout << "\n\033[;31mID already exists.Enter a different ID.\033[0m\n";
            continue;
        }

        s.id = idKey;
        break;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (true)
    {
        cout << "Enter Name               : ";
        getline(cin, s.name);
        if (s.name.empty())
        {
            cout << "\n033[1;31mName cannot be empty.\n";
            continue;
        }
        if (isValidName(s.name))
            break;
        cout << "\n\033[1;31mInvalid name.Only letters, spaces, and a single '.' allowed.\033[0m\n";
    }

    int cls = getPositiveInteger("Enter Class [\033[1;31mEx:2,3,4\033[0m]   : ");
    s.studentClass = to_string(cls);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string section = getAlphanumericInput("Enter Section[\033[1;31m3AM,2AF\033[0m]   : ");
    s.section = toLower(section);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    int numSubjects;
    while (true)
    {
        cout << "Enter number of subjects : ";
        if (cin >> numSubjects && numSubjects > 0)
            break;
        cout << "\n\033[1;31mInvalid number of subjects. Please enter a positive integer.\033[0m\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    for (int i = 0; i < numSubjects; ++i)
    {
        string subject;
        int mark;
        while (true)
        {
            cout << "Subject name             : ";
            cin >> subject;
            if (isAlpha(subject))
            {
                subject = toLower(subject);
                break;
            }
            cout << "\n\033[1;31mSubject type invalid, input only alphabets.\033[0m\n";
        }
        while (true)
        {
            cout << "Marks                    : ";
            if (cin >> mark && mark >= 0 && mark <= 100)
                break;
            cout << "\n\033[1;31mInvalid marks. Marks should be between 0 and 100.\033[0m\n";
            cin.clear();
            cin.ignore(1000, '\n');
        }
        s.marks[subject] = mark;
    }

    s.calculateGPA();

    studentList.push_back(s);
    saveToFile(false);

    clearScreen();
    cout << "\n\n\033[1;36m+----------------------------------------------------+\033[0m\n";
    cout << "\033[1;36m|           \033[1;32mStudent added successfully!              \033[1;36m|\n";
    cout << "\033[1;36m+----------------------------------------------------+\033[0m\n";
    system("pause");
    clearScreen();

}

void searchStudentByID()
{
    string id;
    clearScreen();
    cout << "\n\033[1;36m+----------------------------------------------------+\033[0m\n";
    cout << "\033[1;36m|\033[1;32m           Search Student by ID                     \033[1;36m|\033[0m\n";
    cout << "\033[1;36m+----------------------------------------------------+\033[0m";
    cout << "\nEnter student ID to search : ";
    cin >> id;
    id = toLower(id);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Student *found = findStudentByID(id);
    clearScreen();
    cout << "\n\033[1;36m+----------------------------------------------------+\033[0m\n";
    cout << "\033[1;36m|\033[1;32m                 Searched Result                    \033[1;36m|\033[0m\n";
    cout << "\033[1;36m+----------------------------------------------------+\033[0m\n\n";
    if (found) found->displayReport();
    else cout << "\n\n\033[1;31mStudent not found.\033[0m\n";

    waitForEnter();
}

void sortStudentsByGPA()
{
    clearScreen();
    cout << "\n\033[1;36m+----------------------------------------------------+\033[0m\n";
    cout << "\033[1;36m|\033[1;32m                Sort Students by GPA                  \033[1;36m|\033[0m\n";
    cout << "\033[1;36m+----------------------------------------------------+\033[0m\n";

    int cls = getPositiveInteger("\nEnter class [\033[1;31mEx:2,3\033[0m]   : ");

    string section = getAlphanumericInput("Enter section [\033[1;31mEx:2,3\033[0m] : ");
    section = toLower(section);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    vector<Student> filtered;
    for (const Student &s : studentList)
    {
        if (s.studentClass == to_string(cls) && toLower(s.section) == section)
        {
            filtered.push_back(s);
        }
    }

    if (filtered.empty())
    {
        cout << "\n\033[1;31mNo students found for class " << cls << " and section " << section << ".\033[0m\n";
    }
    else
    {
        sort(filtered.begin(), filtered.end(), [](const Student &a, const Student &b)
        {
            return a.gpa > b.gpa;
        });
        clearScreen();
        cout << "\n\033[1;32mStudents sorted by GPA [Class " << cls << ", Section " << section << "]:\n\n";

        cout << left
         << "\033[1;33mRank\033[0m" << string(6 - 4, ' ')     // "Rank" = 4
         << "\033[1;33mID\033[0m"   << string(10 - 2, ' ')    // "ID" = 2
         << "\033[1;33mName\033[0m" << string(20 - 4, ' ')    // "Name" = 4
         << "\033[1;33mGPA\033[0m"  << string(6 - 3, ' ')     // "GPA" = 3
         << "\033[1;33mGrade\033[0m" << "\n";

        cout << string(52, '-') << "\n";

        int rank = 1;
        for (const Student &s : filtered)
        {
            float avgMark = 0.0f;
            for (const auto &m : s.marks)
            {
                avgMark += m.second;
            }
            avgMark /= s.marks.size();
            string grade = getGradeInfo(static_cast<int>(avgMark)).first;

            cout << left << setw(6) << rank++
                 << setw(10) << s.id
                 << setw(20) << s.name
                 << fixed << setprecision(2) << setw(6) << s.gpa
                 << setw(10) << grade << "\n";
        }
    }

    waitForEnter();
}

void calculateRanks()
{
    clearScreen();
    cout << "\n\033[1;36m+----------------------------------------------------+\033[0m\n";
    cout << "\033[1;36m|\033[1;32m               Calculate Ranks by GPA                 \033[1;36m|\033[0m\n";
    cout << "\n\033[1;36m+----------------------------------------------------+\033[0m\n";
    int cls = getPositiveInteger("Enter class : ");
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    vector<Student> filtered;
    for (const Student &s : studentList)
        if (s.studentClass == to_string(cls))
            filtered.push_back(s);

    if (filtered.empty())
    {
        cout << "\033[1;31mNo students found for class " << cls << ".\033[0m\n";
    }
    else
    {
        sort(filtered.begin(), filtered.end(), [](const Student &a, const Student &b)
        {
            return a.gpa > b.gpa;
        });
        clearScreen();
        cout << "\n\033[1;32mTop students by GPA [Class " << cls << "]:\n\n";
        cout << left
         << "\033[1;33mRank\033[0m" << string(6 - 4, ' ')     // "Rank" = 4
         << "\033[1;33mID\033[0m"   << string(10 - 2, ' ')    // "ID" = 2
         << "\033[1;33mName\033[0m" << string(20 - 4, ' ')    // "Name" = 4
         << "\033[1;33mGPA\033[0m"  << string(6 - 3, ' ')     // "GPA" = 3
         << "\033[1;33mGrade\033[0m" << "\n";
        cout << string(42, '-') << "\n";

        int rank = 1;
        for (const Student &s : filtered)
        {
            float avgMark = 0.0f;
            for (const auto &m : s.marks)
            {
                avgMark += m.second;
            }
            avgMark /= s.marks.size();
            string grade = getGradeInfo(static_cast<int>(avgMark)).first;

            cout << left << setw(6) << rank++
                 << setw(10) << s.id
                 << setw(20) << s.name
                 << fixed << setprecision(2) << setw(6) << s.gpa
                 << setw(10) << grade << "\n";
        }
    }

    waitForEnter();
}

void updateStudent()
{
    clearScreen();
    cout << "\n\033[1;36m+----------------------------------------------------+\033[0m\n";
    cout << "\033[1;36m|\033[1;32m                Update Student Information           \033[1;36m|\033[0m";
    cout << "\n\033[1;36m+----------------------------------------------------+\033[0m\n";
    string id;
    cout << "\nEnter student ID to update : ";
    cin >> id;
    id = toLower(id);

    Student *s = findStudentByID(id);
    if (!s)
    {
        clearScreen();
        cout << "\033[1;31mStudent with ID '" << id << "' not found.\033[0m\n";
        return;
    }

    cout << "\n\033[1;32mCurrent details:\033[0m\n";
    s->displayReport();

    int choice;
    do
    {
        cout << "\n\033[1m\033[1;32mWhat would you like to update?\033[0m\n";
        cout << "1. ID\n2. Name\n3. Class\n4. Section\n5. Add Subject\n";
        cout << "6. Delete Subject\n7. Update Subject Marks\n0. Cancel\n";
        cout << "Enter choice : ";
        cin >> choice;
        choice = tolower(choice);
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
        case 1:
        {
            string newID;
            while (true)
            {
                cout << "Enter new ID : ";
                cin >> newID;
                newID = toLower(newID);

                if (!isAlphanumeric(newID))
                {
                    cout << "\033[1;31mInvalid ID.Input only alphabets and numbers.\033[0m\n";
                    continue;
                }

                if (newID == s->id)
                {
                    char confirm;
                    cout << "\033[1;31mThis is already the current ID. Do you still want to proceed? (y/n): \033[0m";
                    cin >> confirm;
                    if (tolower(confirm) != 'y')
                    {
                        cout << "\033[1;31mUpdate cancelled.\033[0m\n";
                        break;
                    }
                }

                if (newID != s->id && findStudentByID(newID))
                {
                    cout << "\033[1;31mID already exists. Please enter a different ID.\033[0m\n";
                    continue;
                }

                s->id = newID;
                clearScreen();
                cout << "\033[1;32mID updated successfully.\033[0m\n";
                break;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }

        case 2:
        {
            string newName;
            while (true)
            {
                cout << "Enter new name : ";
                getline(cin, newName);
                if (newName.empty())
                {
                    cout << "\033[1;31mName cannot be empty.\033[0m\n";
                    continue;
                }
                if (isValidName(newName))
                {
                    s->name = newName;
                    clearScreen();
                    cout << "\033[1;32mName updated successfully.\033[0m\n";
                    break;
                }
                cout << "\033[1;31mInvalid name. Only letters, spaces, and a single '.' allowed.\033[0m\n";
            }
            break;
        }

        case 3:
        {
            int newClass;
            while (true)
            {
                cout << "Enter new class : ";
                if (cin >> newClass && newClass > 0)
                {
                    string newClassStr = to_string(newClass);
                    if (newClassStr == s->studentClass)
                    {
                        char confirm;
                        cout << "\033[1;31mThis is already the current class. Do you still want to proceed? (y/n): \033[0m";
                        cin >> confirm;
                        if (tolower(confirm) != 'y')
                        {
                            cout << "\033[1;31mUpdate cancelled.\033[0m\n";
                            break;
                        }
                    }
                    s->studentClass = newClassStr;
                    clearScreen();
                    cout << "\033[1;32mClass updated successfully.\033[0m\n";
                    break;
                }
                cout << "\033[1;31mInvalid input. Please enter a positive integer.\033[0m\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }

        case 4:
        {
            string newSection;
            while (true)
            {
                cout << "Enter new section : ";
                cin >> newSection;
                if (isAlphanumeric(newSection))
                {
                    newSection = toLower(newSection);
                    if (newSection == s->section)
                    {
                        char confirm;
                        cout << "\033[1;31mThis is already the current section. Do you still want to proceed? (y/n): \033[0m";
                        cin >> confirm;
                        if (tolower(confirm) != 'y')
                        {
                            cout << "\033[1;31mUpdate cancelled.\033[0m\n";
                            break;
                        }
                    }
                    s->section = newSection;
                    clearScreen();
                    cout << "\033[1;32mSection updated successfully.\033[0m\n";
                    break;
                }
                cout << "\033[1;32mInvalid section. Must be alphanumeric.\033[0m\n";
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }

        case 5:
        {
            int numAdd;
            while (true)
            {
                cout << "How many subjects do you want to add? ";
                if (cin >> numAdd && numAdd > 0)
                    break;
                cout << "\033[1;31mInvalid input. Please enter a positive number.\033[0m\n";
                cin.clear();
                cin.ignore(1000, '\n');
            }

            for (int i = 0; i < numAdd; ++i)
            {
                string subject;
                int mark;
                while (true)
                {
                    cout << "Enter subject name : ";
                    cin >> subject;
                    subject = toLower(subject);
                    if (!isAlpha(subject))
                    {
                        cout << "\033[1;31mInvalid subject. Only alphabets allowed.\033[0m\n";
                        continue;
                    }
                    if (s->marks.count(subject))
                    {
                        cout << "\033[1;31mSubject already exists. Please enter a different subject.\033[0m\n";
                        continue;
                    }
                    break;
                }
                while (true)
                {
                    cout << "Enter marks (0-100) : ";
                    if (cin >> mark && mark >= 0 && mark <= 100)
                        break;
                    cout << "\033[1;31mInvalid marks. Enter between 0 and 100.\033[0m\n";
                    cin.clear();
                    cin.ignore(1000, '\n');
                }
                s->marks[subject] = mark;
            }
            clearScreen();
            cout << "\033[1;32mSubjects added successfully.\033[0m\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }

        case 6:
        {
            if (s->marks.empty())
            {
                cout << "\033[1;31mNo subjects to delete.\033[0m\n";
                break;
            }

            string subjectToDelete;
            cout << "Enter subject name to delete : ";
            cin >> subjectToDelete;
            subjectToDelete = toLower(subjectToDelete);
            if (s->marks.erase(subjectToDelete))
                cout << "\033[1;32mSubject deleted successfully.\033[0m\n";
            else
                cout << "\033[1;31mSubject not found.\033[0m\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }

        case 7:
        {
            if (s->marks.empty())
            {
                cout << "\033[1;31mNo subjects to update.\033[0m\n";
                break;
            }

            string subjectToUpdate;
            cout << "Enter subject name to update : ";
            cin >> subjectToUpdate;
            subjectToUpdate = toLower(subjectToUpdate);
            auto it = s->marks.find(subjectToUpdate);
            if (it != s->marks.end())
            {
                int newMark;
                while (true)
                {
                    cout << "Enter new marks (0-100): ";
                    if (cin >> newMark && newMark >= 0 && newMark <= 100)
                        break;
                    cout << "\033[1;31mInvalid marks. Enter between 0 and 100.\033[0m\n";
                    cin.clear();
                    cin.ignore(1000, '\n');
                }
                it->second = newMark;
                clearScreen();
                cout << "\033[1;32mMarks updated successfully.\033[0m\n";
            }
            else
                cout << "\033[1;31mSubject not found.\033[0m\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }

        case 0:
        {
            clearScreen();
            break;
        }

        default:
        {
           clearScreen();
            cout << "\033[1;31mInvalid choice. Try again.\033[0m\n";
            break;
        }
        }

        s->calculateGPA();
        saveToFile(false);

    }
    while (choice != 0);
}

void displayStudents()
{
    if (studentList.empty())
    {
        clearScreen();
        cout << "\n\033[1;31mNo student records available.\033[0m" << endl;
        return;
    }

    while (true)
    {
        clearScreen();
        cout << "\n\033[1;36m+----------------------------------------------------+\033[0m\n";
        cout << "\033[1;36m|\033[1;32m                   Display Students                 \033[1;36m|\033[0m\n";
        cout << "\033[1;36m+----------------------------------------------------+\033[0m\n";
        cout << "1. Display all students (sorted by ID)\n";
        cout << "2. Display students by class and section\n";
        cout << "0. Return to main menu\n";

        int choice;
        while (true)
        {
            cout << "\nEnter your choice: ";
            if (cin >> choice)
                break;
            cout << "\n\033[1;31mInvalid input. Please enter a number.\033[0m\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        if (choice == 0)
        {
            clearScreen();
            return;
        }

        else if (choice == 1)
        {
            vector<Student> sortedList = studentList;
            sort(sortedList.begin(), sortedList.end(), [](const Student &a, const Student &b)
            {
                return a.id < b.id;
            });

            while (true)
            {
                displayStudentList(sortedList, "\033[1;32mStudent List (Sorted by ID)\033[0m");
                handleFullRecordMenu();

                char again;
                cout << "\033[1mReturn to student list? (y/n) : \033[0m";
                cin >> again;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                if (tolower(again) != 'y')
                {
                    clearScreen();
                    break;
                }
            }
        }

        else if (choice == 2)
        {
            int cls = getPositiveInteger("Enter class   : ");
            string section = getAlphanumericInput("Enter section : ");

            section = toLower(section);
            string clsStr = to_string(cls);

            vector<Student> filtered;
            for (const Student &s : studentList)
                if (s.studentClass == clsStr && s.section == section)
                    filtered.push_back(s);

            if (filtered.empty())
            {
                cout << "\n\033[1;31mNo students found in Class " << cls << ", Section " << section << ".\033[0m\n";
                waitForEnter();
                continue;
            }

            sort(filtered.begin(), filtered.end(), [](const Student &a, const Student &b)
            {
                return a.id < b.id;
            });

            while (true)
            {
                displayStudentList(filtered, "\033[1;32mStudents of Class " + clsStr + " Section \033[0m" + section);
                handleFullRecordMenu();

                char again;
                cout << "\033[1mReturn to student list? (y/n) : \033[0m";
                cin >> again;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                if (tolower(again) != 'y')
                {
                    clearScreen();
                    break;
                }
            }
        }

        else
        {
            cout << "\033[1;31mInvalid input. Please choose 1, 2, or 0.\033[0m\n";
        }
    }
}

void deleteStudent()
{
    clearScreen();
    cout << "\n\033[1;36m+----------------------------------------------------+\033[0m\n";
    cout << "\033[1;36m|\033[1;32m                    Delete Student                  \033[1;36m|\033[0m";
    cout << "\n\033[1;36m+----------------------------------------------------+\033[0m\n";
    string id;
    cout << "\nEnter student ID to delete : ";
    cin >> id;
    id = toLower(id);

    Student *s = findStudentByID(id);
    if (!s)
    {
        clearScreen();
        cout << "\033[1;31mStudent with ID '" << id << "' not found.\033[0m\n";
        return;
    }

    clearScreen();
    cout << "\n\033[1;36m+----------------------------------------------------+\033[0m\n";
    cout << "\033[1;36m|\033[1;32m                Student Record Found                 \033[1;36m|\033[0m";
    cout << "\n\033[1;36m+----------------------------------------------------+\033[0m\n\n";
    s->displayReport();

    char confirm;
    cout << "\nAre you sure you want to delete this student? (y/n): ";
    cin >> confirm;

    if (tolower(confirm) == 'y')
    {
        auto it = remove_if(studentList.begin(), studentList.end(), [&](const Student &stu)
        {
            return stu.id == id;
        });
        studentList.erase(it, studentList.end());

        saveToFile(false);
        clearScreen();
        cout << "\033[1;32mStudent with ID '" << id << "' has been deleted.\033[0m\n";
    }
    else
    {
        clearScreen();
        cout << "\033[1;31mDeletion canceled. Student not deleted.\033[0m\n";
    }
}

void showGradeTable()
{
    clearScreen();
    cout << "\n\033[1;36m+----------------------------------------------------+\033[0m\n";
    cout << "\033[1;36m|\033[1;32m                  Grading Table                     \033[1;36m|\033[0m";
    cout << "\n\033[1;36m+----------------------------------------------------+\033[0m\n\n";
    cout << left
         << "\033[33mMarks(%)\033[0m" << string(20 - 8, ' ')   // "Marks(%)" = 8
         << "\033[33mGrade\033[0m"    << string(15 - 5, ' ')   // "Grade" = 5
         << "\033[33mPoint\033[0m"    << string(10 - 5, ' ')   // "Point" = 5
         << "\n";
    cout << string(45, '-') << "\n";
    cout << "80 or above        A+            4.00\n";
    cout << "75 - 79            A             3.75\n";
    cout << "70 - 74            A-            3.50\n";
    cout << "65 - 69            B+            3.25\n";
    cout << "60 - 64            B             3.00\n";
    cout << "55 - 59            B-            2.75\n";
    cout << "50 - 54            C+            2.50\n";
    cout << "45 - 49            C             2.25\n";
    cout << "40 - 44            D             2.00\n";
    cout << "Below 40           F             0.00\n\n";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    waitForEnter();
}

void menu()
{
    const int boxWidth = 52;  // Width of the menu box
    const int totalWidth = 80; // Terminal width
    const int leftPadding = (totalWidth - boxWidth) / 2;

    auto center = [&](const string& line) {
        cout << setw(leftPadding) << "" << line << endl;
    };
    int choice;
    do
    {
        center("\033[1;36m+----------------------------------------------------+\033[0m");
        center("\033[1;36m|\033[1;32m            STUDENT REPORT CARD SYSTEM              \033[1;36m|\033[0m");
        center("\033[1;36m|----------------------------------------------------|\033[0m");
        center("\033[1;36m| \033[1;37m1. Add Student                                     \033[1;36m|\033[0m");
        center("\033[1;36m| \033[1;37m2. Search Student by ID                            \033[1;36m|\033[0m");
        center("\033[1;36m| \033[1;37m3. Sort by GPA                                     \033[1;36m|\033[0m");
        center("\033[1;36m| \033[1;37m4. Display Rankings                                \033[1;36m|\033[0m");
        center("\033[1;36m| \033[1;37m5. Update Student Info                             \033[1;36m|\033[0m");
        center("\033[1;36m| \033[1;37m6. Display All Students                            \033[1;36m|\033[0m");
        center("\033[1;36m| \033[1;37m7. Delete Student Record                           \033[1;36m|\033[0m");
        center("\033[1;36m| \033[1;37m8. Show Grading Table                              \033[1;36m|\033[0m");
        center("\033[1;36m| \033[1;37m0. Exit                                            \033[1;36m|\033[0m");
        center("\033[1;36m+----------------------------------------------------+\033[0m");
        cout << setw(leftPadding) << "" << "\033[1;32mEnter choice: \033[0m";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addStudent();
            break;
        case 2:
            searchStudentByID();
            break;
        case 3:
            sortStudentsByGPA();
            break;
        case 4:
            calculateRanks();
            break;
        case 5:
            updateStudent();
            break;
        case 6:
            displayStudents();
            break;
        case 7:
            deleteStudent();
            break;
        case 8:
            showGradeTable();
            break;
        case 0:
            cout << "\nExiting...\n";
            break;
        default:
            clearScreen();
            cout << "Invalid choice!\n";
            break;
        }

    }
    while (choice != 0);
}

int main()
{
    loadFromFile();
    clearScreen();
    menu();
    return 0;
}
