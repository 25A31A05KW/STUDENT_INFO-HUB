#include<iostream>
#include<fstream>
#include<string>
using namespace std;

struct node
{
    string name;
    string roll;
    string student_mobile;
    string student_email;
    int passout_year;
	int year;
    string branch;
    char section;
    string parent_name;
	string parent_mobile; 
	string parent_email;
    node* next;
};

string getFileName(int year, string branch, char section)
{
    return branch + "_" + string(1, section) + "_" + to_string(year) + ".txt";
}

// ADD
void add_student()
{
    node *head=NULL,*t=NULL,*cn=NULL;
    int ch;

    int year;
    string branch;
    char section;

    bool valid=true;
    int i,count;

     while(valid){
        cout << "YEAR : ";
        cin >>year;

        if(year <= 0 || year > 4)
        {
            cout << "INVALID YEAR SELECTION\n";
            valid = true;
        }
        else
            valid = false;
    }
    valid = true;

    // BRANCH VALIDATION
    do{
        cout << "BRANCH : ";
        cin >> branch;

        if(branch!="CSE"&&branch!="ECE"&&branch!="EEE"&&branch!="CE"&&branch!="CSD"
        &&branch!="CSM"&&branch!="ME"&&branch!="IT"&&branch!="CSC"&&branch!="CHE")
        {
            cout << "INVALID BRANCH\n";
            valid=true;
        }
        else valid=false;

    }while(valid);

    valid=true;

    // SECTION VALIDATION
    do{
        cout << "SECTION : ";
        cin >> section;

        if((section<'A'||section>'F') && (section<'a'||section>'f'))
        {
            cout << "INVALID SECTION\n";
            valid=true;
        }
        else valid=false;

    }while(valid);

    string filename = getFileName(year, branch, section);
    ofstream file(filename, ios::app);

  
        

      do
{
    cn = new node();
    cn->next = NULL;

    valid = true;
    cin.ignore();

    // NAME
    while(valid){
        cout << "STUDENT_NAME : ";
        getline(cin, cn->name);

        if((cn->name[0] >= 'A' && cn->name[0] <= 'Z')||(cn->name[0] >= 'a' && cn->name[0] <= 'z'))
            valid = false;
        else
            cout << "INVALID NAME ...ENTER AGAIN\n";
    }

    cout << "ROLL NUMBER : ";
    cin >> cn->roll;

    // YEAR
    valid = true;
    while(valid){
        cout << "YEAR : ";
        cin >> cn->year;

        if(cn->year <= 0 || cn->year > 4)
        {
            cout << "INVALID YEAR SELECTION\n";
            valid = true;
        }
        else
            valid = false;
    }

    // BRANCH
    valid = true;
    while(valid){
        cout << "BRANCH (CAPITALS) : ";
        cin >> cn->branch;

        if(cn->branch!="CSE"&&cn->branch!="ECE"&&cn->branch!="EEE"&&
           cn->branch!="CE"&&cn->branch!="CSD"&&cn->branch!="CSM"&&
           cn->branch!="ME"&&cn->branch!="IT"&&cn->branch!="CSC"&&
           cn->branch!="CHE")
        {
            cout << "NO SUCH BRANCH\n";
            valid = true;
        }
        else
            valid = false;
    }

    // SECTION
    valid = true;
    while(valid){
        cout << "SECTION : ";
        cin >> cn->section;

        if((cn->section<'A'||cn->section>'F') && (cn->section<'a'||cn->section>'f'))
        {
            cout << "INVALID SECTION\n";
            valid = true;
        }
        else
            valid = false;
    }

    // MOBILE
    valid = true;
    while(valid){
        cout << "STUDENT MOBILE NUMBER : ";
        cin >> cn->student_mobile;

        count = 0;
        for(i=0; i<cn->student_mobile.length(); i++)
        {
            if(cn->student_mobile[i]>='0' && cn->student_mobile[i]<='9')
                count++;
        }

        if(count==10 && cn->student_mobile[0]>='6' && cn->student_mobile[0]<='9')
            valid = false;
        else{
            cout << "INVALID\n";
            valid = true;
        }
    }

    cout << "STUDENT EMAIL : ";
    cin >> cn->student_email;

    cout << "PASSOUT YEAR : ";
    cin >> cn->passout_year;

    cin.ignore();

    // PARENT NAME
    valid = true;
    while(valid){
        cout << "PARENT NAME : ";
        getline(cin, cn->parent_name);

        if((cn->parent_name[0] >= 'A' && cn->parent_name[0] <= 'Z')||(cn->parent_name[0] >= 'a' && cn->parent_name[0] <= 'z'))
            valid = false;
        else{
            cout << "INVALID NAME\n";
            valid = true;
        }
    }

    // PARENT MOBILE
    valid = true;
    while(valid){
        cout << "PARENT MOBILE NUMBER : ";
        cin >> cn->parent_mobile;

        int digit = 0;
        for(int j=0; j<cn->parent_mobile.length(); j++)
        {
            if(cn->parent_mobile[j]>='0' && cn->parent_mobile[j]<='9')
                digit++;
        }

        if(digit==10 && cn->parent_mobile[0]>='6' && cn->parent_mobile[0]<='9')
            valid = false;
        else{
            cout << "INVALID\n";
            valid = true;
        }
    }

    cout << "PARENT EMAIL ID : ";
    cin >> cn->parent_email;

    // LINKED LIST FIX
    if(head==NULL)
    {
        head = cn;
        t = cn;
    }
    else
    {
        t->next = cn;
        t = cn;
    }

    cout << "ADD ANOTHER STUDENT 0 OR 1 : ";
    cin >> ch;

} 
while(ch);

    // SAVE
    t=head;
    while(t!=NULL)
    {
        file << "NAME : " << t->name << endl;
        file << "ROLL NUMBER : " <<t->roll << endl;
        file << "YEAR : "<< t->year << endl;
        file << "BRANCH : "<< branch << endl;
        file << "SECTION : "<< section << endl;
        file << "STUDENT_MOBILE_NUMBER : "<< t->student_mobile << endl;
        file << "STUDENT_EMAIL : "<< t->student_email << endl;
        file << "PASSOUT_YEAR : " << t->passout_year << endl;
        file << "PARENT_NAME : "<< t->parent_name << endl;
        file << "PARENT_MOBILE_NUMBER : "<< t->parent_mobile << endl;
        file << "PARENT_EMAIL : "<< t->parent_email << endl;
        file << "---" << endl;

        t = t->next;
    }

    file.close();
    cout << "DATA SAVED\n";
}

// VIEW
void view_student()
{
    int year;
    string branch;
    char section;

    bool valid = true;
    while(valid){
        cout << "YEAR : ";
        cin >>year;

        if(year <= 0 || year > 4)
        {
            cout << "INVALID YEAR SELECTION\n";
            valid = true;
        }
        else
            valid = false;
    }
     valid = true;
    while(valid){
        cout << "BRANCH (CAPITALS) : ";
        cin >>branch;

        if(branch!="CSE"&&branch!="ECE"&&branch!="EEE"&&
           branch!="CE"&&branch!="CSD"&&branch!="CSM"&&
           branch!="ME"&&branch!="IT"&&branch!="CSC"&&
           branch!="CHE")
        {
            cout << "NO SUCH BRANCH\n";
            valid = true;
        }
        else
            valid = false;
    }
    valid = true;
    while(valid){
        cout << "SECTION : ";
        cin >> section;

        if((section<'A'||section>'F') && (section<'a'||section>'f'))
        {
            cout << "INVALID SECTION\n";
            valid = true;
        }
        else
            valid = false;
    }
    
    string filename = getFileName(year, branch, section);
    ifstream file(filename);

    if(!file){
        cout << "NO DATA\n";
        return;
    }

    string line;
    while(getline(file,line))
    {
        if(line=="---")
            cout << "------------------\n";
        else
            cout << line << endl;
    }
}

// DELETE
void delete_student()
{
    int year;
    string branch;
    char section;
    string search_roll;
    bool valid = true;
     while(valid){
        cout << "YEAR : ";
        cin >>year;

        if(year <= 0 || year > 4)
        {
            cout << "INVALID YEAR SELECTION\n";
            valid = true;
        }
        else
            valid = false;
    }
    valid = true;
     while(valid){
        cout << "BRANCH (CAPITALS) : ";
        cin >> branch;

        if(branch!="CSE"&&branch!="ECE"&&branch!="EEE"&&
           branch!="CE"&&branch!="CSD"&&branch!="CSM"&&
           branch!="ME"&&branch!="IT"&&branch!="CSC"&&
           branch!="CHE")
        {
            cout << "NO SUCH BRANCH\n";
            valid = true;
        }
        else
            valid = false;
    }
    
     valid = true;
    while(valid){
        cout << "SECTION : ";
        cin >> section;

        if((section<'A'||section>'F') && (section<'a'||section>'f'))
        {
            cout << "INVALID SECTION\n";
            valid = true;
        }
        else
            valid = false;
    }
    valid = true;
    string filename = getFileName(year, branch, section);
    ifstream file(filename);

    if(!file){
        cout << "FILE NOT FOUND\n";
        return;
    }

    ofstream temp("temp.txt");

    cout << "ENTER ROLL : ";
    cin >> search_roll;

    string name, roll, year_, branch_, section_, mobile_num, stu_email, pass_year, p_name, p_mobile, p_email, sep;
    bool found=false;

    while(getline(file,name))
    {
        getline(file,roll);
        getline(file,year_);
        getline(file,branch_);
        getline(file,section_);
        getline(file,mobile_num);
        getline(file,stu_email);
        getline(file,pass_year);
        getline(file,p_name);
        getline(file,p_mobile);
        getline(file,p_email);
        getline(file,sep);

        if(roll== "ROLL NUMBER : "+ search_roll)
        {
            found=true;
            cout << "DELETE? 1/0 : ";
            int ch;
            cin >> ch;

            if(ch==1){
                cout << "DELETED\n";
                continue;
            }
        }

        temp<<name<<endl;
		temp<<roll<<endl;
		temp<<year_<<endl;
		temp<<branch_<<endl;
		temp<<section_<<endl;
		temp<<mobile_num<<endl;
		temp<<stu_email<<endl;
		temp<<pass_year<<endl;
        temp<<p_name<<endl;
		temp<<p_mobile<<endl;
		temp<<p_email<<endl<<"---"<<endl;
    }

    file.close();
    temp.close();

    remove(filename.c_str());
    rename("temp.txt", filename.c_str());

    if(!found)
        cout << "...STUDENT NOT FOUND...\n";
}

// MAIN
int main()
{
    
    string stored_password = "1234";
    string stored_id = "KW";
    string password;
    string id;
    int count =0,i=0,attempts=3,j=0;
    cout << "---WELCOME ADMIN---\n";
    cout << "ENTER ID : ";
    cin >> id;
    cout << "ENTER PASSWORD : ";
    cin >> password;
    if(id==stored_id && password==stored_password)
    cout << "LOGIN SUCCESSFUL...\n";
    else
    {
       do
       {
        cout << "INCORRECT ID/PASSWORD...\n";
        cout << "YOU STILL HAVE "<<attempts-j<<" CHANCES\n";
        cout << "ENTER ID : ";
        cin >> id;
        cout << "ENTER PASSWORD : ";
        cin >> password;
        j++;
        if(id==stored_id && password==stored_password){
        cout << "LOGIN SUCCESSFUL...\n";
        break;
        }
        else
        {
            count++;
            i++;
        }
       }
       while(i<attempts);
    }
    if(count==3){
    cout << "TOO MANY TIMES...ACCESS BLOCKED";
    return 0;
    }


    int choice;

    do{
        cout << "\n1.ADD\n2.VIEW\n3.DELETE\n4.EXIT\n";
        cin >> choice;

        switch(choice)
        {
            case 1: add_student(); break;
            case 2: view_student(); break;
            case 3: delete_student(); break;
        }

    }while(choice!=4);

    return 0;
}
