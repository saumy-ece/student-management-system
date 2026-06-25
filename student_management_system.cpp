#include<iostream>
#include<fstream>
#include<string>
#include<cstdio>
using namespace std;

class Student{
public:
    int rollNo;
    string name;
    string branch;
    float cgpa;
};

void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

int main()
{
    int choice;

    do{
        cout<<"\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout<<"1. Add Student\n";
        cout<<"2. Display Students\n";
        cout<<"3. Search Student\n";
        cout<<"4. Update Student\n";
        cout<<"5. Delete Student\n";
        cout<<"6. Exit\n";
        cout<<"Enter choice: ";
        cin>>choice;

        switch(choice)
        {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: cout<<"Goodbye!\n"; break;
            default: cout<<"Invalid choice\n";
        }

    }while(choice != 6);

    return 0;
}
void addStudent()
{
    Student s;
    cout<<"enter your roll no"<<" ";
    cin>>s.rollNo;
    cin.ignore();
    cout<<"enter your name"<<" ";
    getline(cin, s.name);
    cout<<"enter your branch"<<" ";
    getline(cin, s.branch);
    cout<<"enter your cgpa"<<" ";
    cin>>s.cgpa;

    ofstream fout("students.txt", ios::app);

    if(!fout)
    {
       cout << "Error opening file\n";
       return ;
    }

    fout << s.rollNo << "|"<< s.name << "|"<< s.branch << "|"<< s.cgpa << endl;

    fout.close();
    cout<<s.rollNo<<" "<<s.name<<" "<<s.branch<<" "<<s.cgpa<<endl;
    cout << "\nStudent record saved successfully!\n";
}

void displayStudents()
{
    ifstream fin("students.txt");
    if(!fin)
    {
       cout << "Error opening file\n";
       return ;
    }
    string roll;
    string name;
    string branch;
    string cgpa;
    while(getline(fin,roll,'|'))
    {
        getline(fin,name,'|');
        getline(fin,branch,'|');
        getline(fin,cgpa);
        cout<<"Roll No : "<<roll<<'\n';
        cout<<"Name    : "<<name<<'\n';
        cout<<"Branch  : "<<branch<<'\n';
        cout<<"CGPA    : "<<cgpa<<'\n';
        cout<<"------------------------\n";
    }
    fin.close();
}

void searchStudent()
{
    ifstream fin("students.txt");
    if(!fin)
    {
       cout << "Error opening file\n";
       return ;
    }
    string roll;
    string name;
    string branch;
    string cgpa;
    cout<<"enter the roll no to search student :";
    int rollno;
    cin>>rollno;
    bool found=false;
    while(getline(fin,roll,'|'))
    {
        getline(fin,name,'|');
        getline(fin,branch,'|');
        getline(fin,cgpa);
        if(roll==to_string(rollno)){
            cout<<"Roll No : "<<roll<<'\n';
            cout<<"Name    : "<<name<<'\n';
            cout<<"Branch  : "<<branch<<'\n';
            cout<<"CGPA    : "<<cgpa<<'\n';
            found=true;
            break;
        }
    }
    if(!found){
        cout<<"student record not present\n";
    }
    fin.close();
}

void updateStudent()
{
    ifstream fin("students.txt");
    ofstream temp("temp.txt");
    if(!fin||!temp)
    {
        cout<<"Error opening file \n";
        return ;
    }
    cout<<" Enter the rollno to update";
    int targetroll;
    cin>>targetroll;
    cin.ignore();

    string roll;
    string name;
    string branch;
    string cgpa;

    cout<<"Enter new data\n";
    string newname;
    string newbranch;
    string newcgpa;

    cout<<"enter new name"<<" ";
    getline(cin, newname);
    cout<<"enter your branch"<<" ";
    getline(cin, newbranch);
    cout<<"enter your cgpa"<<" ";
    getline(cin, newcgpa);
    
    bool found=false;
    while(getline(fin,roll,'|'))
    {
        getline(fin, name,'|');
        getline(fin, branch,'|');
        getline(fin, cgpa);
        if(roll==to_string(targetroll))
        {
            temp<<roll<<"|"<<newname<<"|"<<newbranch<<"|"<<newcgpa<<'\n';
            found=true;
        }
        else{
            temp<<roll<<"|"<<name<<"|"<<branch<<"|"<<cgpa<<'\n';
        }
    }
    fin.close();
    temp.close();
    remove("students.txt");
    rename("temp.txt", "students.txt");
    if(found)
    {
       cout<<"Student updated successfully\n";
   }
   else
   {
      cout<<"Student not found\n";
   }
}

void deleteStudent()
{
     int targetroll;
    cout<<"enter the target rollno : ";
    cin>>targetroll;
    ifstream fin("students.txt");
    ofstream temp("temp.txt");
    if(!fin||!temp)
    {
        cout<<"Error opening file \n";
        return ;
    }
    string roll;
    string name;
    string branch;
    string cgpa;
    bool found=false;
    while(getline(fin,roll,'|'))
    {
        getline(fin,name,'|');
        getline(fin,branch,'|');
        getline(fin,cgpa);
        if(roll!=to_string(targetroll)){
            temp<< roll << "|" << name <<"|" << branch <<"|"<<cgpa<<'\n';
        }
        else{
            found=true;
        }
    }
    fin.close();
    temp.close();
    remove("students.txt");
    rename("temp.txt","students.txt");
    if(found){
       cout<<"Student deleted successfully\n";
    }
    else{
      cout<<"Student not found\n";
    }
}