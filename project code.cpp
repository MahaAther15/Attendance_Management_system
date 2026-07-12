#include<iostream>   //input output
#include<iomanip>    //for setw
#include<string>     //getline
#include<conio.h>    //getch
#include<fstream>    //file system
#include<windows.h>  //color text 
using namespace std;
// File paths for storing user and student data
const string studentFilePath = "students.txt";
const string userFilePath = "users.txt";
// Function to set text color (for Windows only)
void setColor(int colorCode){
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), colorCode);
#endif
}
void clearScreen(){
    system("cls");
}
// Structure to store user data
struct User{
    string username;
    string password;
};
User users[100];  // Array to store registered users
int userCount=0;
string getHiddenPassword(){
    string password;
    char ch;
    while ((ch=getch())!='\r'){ // '\r' is Enter key
        if (ch=='\b'){ // Handle backspace
            if(!password.empty()){
                cout<<"\b \b"; // Erase the last '*'
                password.pop_back();
            }
        }else{
            password.push_back(ch);
            cout<<'*';
        }
    }
    cout << endl;
    return password;
}
void registerUser(){
    clearScreen();
    setColor(13); // Light magenta
    cout<<"\n--- Register ---\n";
    setColor(15); // White
    string username,password;
    cout<<"Enter a username: ";
    cin>>username;
    cout<<"Enter a password: ";
    password = getHiddenPassword();
    // Check if username already exists
    for(int i=0;i<userCount;i++){
        if(users[i].username==username) {
            setColor(12); // Light red
            cout<<"Username already exists. Please try again.\n";
            setColor(15); // White
            return;
        }
    }
    // Add new user to the array
    users[userCount].username=username;
    users[userCount].password=password;
    userCount++;
    // Save user data to file
    ofstream userFile(userFilePath,ios::app);
    if(userFile.is_open()){
        userFile<<username<<","<<password<<"\n";
        userFile.close();
    }else{
        cout<<"Error saving user data!"<<endl;
    }
    setColor(10); // Light green
    cout<<"Registration successful!\n";
    setColor(15); // White
}
bool loginUser() {
    clearScreen();
    setColor(13); // Light magenta
    cout<<"\n--- Login ---\n";
    setColor(15); // White
    string username,password;
    cout<<"Enter your username: ";
    cin>>username;
    cout<<"Enter your password: ";
    password = getHiddenPassword();
    // Check if username and password match
    for(int i=0;i<userCount;i++) {
        if (users[i].username==username && users[i].password==password) {
            return true;
        }
    }
    return false;
}
// Doubly Linked List for Student Management
class Node{
public:
    string name;
    int rollNo;
    int totalClasses;
    int presentClasses;
    Node* next;
    Node* prev;
    //constructor
    Node(string name,int rollNo){
    	this->name=name;
    	this->rollNo=rollNo;
    	totalClasses=0;
    	presentClasses=0;
    	next=nullptr;
    	prev=nullptr;
	}
    void displayInfo(){
    	cout<<"-----------------------------------" << endl;
        cout<<"Name           Roll No   Present Classes   Total Classes" << endl;
        cout<<"-----------------------------------" << endl;
        cout<<"Name: "<<name<<endl;
        cout<<"Roll No: "<<rollNo<<endl;
        cout<<"Total Classes: "<<totalClasses<<endl;
        cout<<"Present Classes: "<<presentClasses<<endl;
        if (totalClasses>0){
            float percentage=(float(presentClasses)/totalClasses)*100;
            cout<<"Attendance Percentage: "<<percentage<<"%"<<endl;
        }else{
            cout<<"Attendance Percentage: N/A (No classes yet)"<<endl;
        }
    }
};
//student list class for different functions
class StudentList{
private:
    Node* head;
    Node* tail;
public:
    StudentList(){
    	head=nullptr;
    	tail=nullptr;
    }
    //add student function
    void addStudent(){
        string name;
        int rollNo;
        system("cls");
        cout<<"\nEnter Student Name: ";
        cin.ignore();
        getline(cin,name);
        cout<<"Enter Roll Number: ";
        cin>>rollNo;
        Node* newStudent=new Node(name,rollNo);
        if(head==nullptr){
            head=tail=newStudent;
        }else{
            tail->next=newStudent;
            newStudent->prev=tail;
            tail=newStudent;
        }
        cout<<"Student added successfully!"<<endl;
        saveStudentData(); // Save to file after adding a new student
    }
    void addStudentFromFile(Node* student){
        if(head==nullptr){
            head=tail=student;
        }else{
            tail->next=student;
            student->prev=tail;
            tail=student;
        }
    }
    //mark attendance function
    void markAttendance(){
    if(head==nullptr){
        cout<<"No students available to mark attendance."<<endl;
        return;
    }
    setColor(13);
    cout<<"Mark Attendance for class BSSE_A(3rd)"<<endl;
    string date;
    setColor(7);
    cout<<"Enter Attendance Date (DD/MM/YYYY): ";
    cin.ignore();
    getline(cin,date);
    Node* temp=head;
    while(temp!=nullptr){
        char attendance;
        cout<<"\nMark attendance for "<<temp->name<<"(Roll No: "<<temp->rollNo<<")[P/A]: ";
        cin>>attendance;
        temp->totalClasses++;
        if(attendance=='P' || attendance=='p'){
            temp->presentClasses++;
        }
        temp=temp->next;
    }
    cout<<"\nAttendance marked successfully!"<<endl;
    saveAttendanceData(date); // Save attendance with the date to the file
    }
    //delete student function
    void deleteStudent(int rollNo){
        if(head==nullptr){
            cout<<"No students in the list."<<endl;
            return;
        }
        Node* temp=head;
        if(temp!=nullptr && temp->rollNo==rollNo){
            head=temp->next;
            if(head!=nullptr){
                head->prev=nullptr;
            }else{
                tail=nullptr;
            }
            delete temp;
            cout<<"Student with Roll No "<<rollNo<<" deleted successfully!"<<endl;
            saveStudentData(); // Save to file after deleting a student
            return;
        }
        while(temp!=nullptr && temp->rollNo!=rollNo){
            temp=temp->next;
        }
        if(temp==nullptr){
            cout<<"Student with Roll No "<<rollNo<<" not found."<<endl;
            return;
        }
        if(temp->next!=nullptr){
            temp->next->prev=temp->prev;
        }else{
            tail=temp->prev;
        }
        if(temp->prev!=nullptr){
            temp->prev->next=temp->next;
        }
        delete temp;
        cout<<"Student with Roll No "<<rollNo<<"deleted successfully!"<<endl;
        saveStudentData(); // Save to file after deleting a student
    }
    //display students  
    void displayAllStudents() {
     if (head == nullptr) {
        cout << "No students in the list." << endl;
        return;   
    }
    setColor(11);
    cout<<"\nClass: BSSE_A" << endl;
    cout<<"Date: 29-12-2024" << endl;
    setColor(7);
    cout << "-----------------------------------------------------------------------------\n";
    cout << left << setw(15) << "Name" 
         << setw(10) << "Roll No" 
         << setw(18) << "Present Classes" 
         << setw(15) << "  Total Classes" 
         << setw(20) <<"  Attendance Percentage\n";
    cout << "-------------------------------------------------------------------------------\n";
    Node* temp = head;
    while (temp != nullptr) {
        float percentage = (temp->presentClasses / (float)temp->totalClasses) * 100;
        cout<<left<<setw(15)<<temp->name <<setw(10)<<temp->rollNo <<setw(18)
		<<temp->presentClasses <<setw(15)<<temp->totalClasses <<
		setw(20)<<fixed<<setprecision(2)<<percentage<<"%"<<endl;
        temp=temp->next;
    }
    cout << "-----------------------------------" << endl;
    setColor(7);
    }

    //search module
    void searchStudentByRollNo(int rollNo){
        if(head==nullptr){
            cout<<"No students in the list."<<endl;
            return;
        }
        Node* temp=head;
        while(temp!=nullptr && temp->rollNo!=rollNo){
            temp=temp->next;
        }
        if(temp!=nullptr){
            cout<<"Student found:"<<endl;
            temp->displayInfo();
        }else{
            cout<<"Student with Roll No "<<rollNo<<" not found."<<endl;
        }
    }
    //edit student module
    void editStudentAttendance(int rollNo){
        if(head==nullptr){
            cout<<"No students in the list."<<endl;
            return;
        }
        Node* temp=head;
        while(temp!=nullptr && temp->rollNo!=rollNo){
            temp=temp->next;
        }
        if(temp!=nullptr){
            int newPresent;
            cout<<"Editing attendance for "<<temp->name<<"(Roll No: "<<rollNo<<")"<<endl;
            cout<<"Enter new present classes: (1 for present // 0 for absent)";
            cin>>newPresent;
            temp->presentClasses=newPresent;
            cout<<"Attendance updated successfully!"<<endl;
            saveStudentData(); // Save to file after editing attendance
        }else{
            cout<<"Student with Roll No"<<rollNo<<" not found."<<endl;
        }
    }
    //save student data to file
    void saveStudentData(){
        ofstream studentFile(studentFilePath); // Overwrite to prevent duplication
        if(studentFile.is_open()){
            Node* temp=head;
                while(temp!=nullptr){
                    studentFile<<temp->name<<" "<<temp->rollNo<<" "<<"\n";
                    temp=temp->next;
                }
            studentFile.close();
        }else{
            cout<<"Error saving student data!"<<endl;
        }
    }
    //save attendance data of student in file
    void saveAttendanceData(string& date){
        ofstream attendanceFile("attendance.txt",ios::app); // Append to avoid overwriting
        if(attendanceFile.is_open()){
        attendanceFile<<"-----------------------------------\n";
        attendanceFile<<"Class=BSSE_A\n";
        attendanceFile<<"Date: "<<date<<"\n";
        attendanceFile<<"-----------------------------------\n";
        attendanceFile<<"Name   Roll No  Present Classes  Total Classes\n";
        attendanceFile<<"-----------------------------------\n";
        Node* temp=head;
        while(temp!=nullptr){
            attendanceFile<<temp->name<<"   "<<temp->rollNo<<"      " 
                           <<temp->presentClasses<<"               " 
                           <<temp->totalClasses<<"\n";
            temp=temp->next;
        }
        attendanceFile<<"-----------------------------------\n";
        attendanceFile.close();
        }else{
        cout<<"Error saving attendance data!"<<endl;
        }
    }
    //load student from file in list
    void loadStudentData(){
    ifstream studentFile(studentFilePath);
    if(studentFile.is_open()){
        string name;
        int rollNo;
        while(studentFile>>name>>rollNo){
            Node* temp=head;
            bool exists=false;
            while(temp!=nullptr){
                if(temp->rollNo==rollNo){
                    exists=true;
                    break;
                }
                temp=temp->next;
            }
            if(!exists){
                Node* newStudent=new Node(name,rollNo);
                addStudentFromFile(newStudent);
            }
        }
        studentFile.close();
    }else{
        cout<<"Error loading student data!"<<endl;
    }
}
    //destructor
    ~StudentList(){
        Node* current=head;
        while(current!=nullptr){
            Node* nextStudent=current->next;
            delete current;
            current=nextStudent;
        }
    }
};
void loadUserData() {
    ifstream userFile(userFilePath);
    if (userFile.is_open()) {
        string line;
        while (getline(userFile, line)) {
            size_t delimiterPos = line.find(',');
            if (delimiterPos != string::npos) {
                users[userCount].username = line.substr(0, delimiterPos);
                users[userCount].password = line.substr(delimiterPos + 1);
                userCount++;
            }
        }
        userFile.close();
    }
}
//main function 
int main(){
    int choice;
    StudentList studentList; // Initialize the student list
    //Load students from the file on program start
    studentList.loadStudentData();
    // Load users data when the program starts
    loadUserData();
    while(true){
        clearScreen();
        setColor(11);// Light cyan
        cout<<"***************************************"<<endl;
        cout<<"*                                     *"<<endl;
        cout<<"*      WELCOME TO THE LOGIN PAGE      *"<<endl;
        cout<<"*                                     *"<<endl;
        cout<<"***************************************"<<endl;
        setColor(15); // Reset to default color
        cout<<"\n\n";
        cout<<"1. Register\n";
        cout<<"2. Login\n";
        cout<<"3. Exit\n";
        cout<<"Enter your choice: ";
        cin>>choice;
        switch(choice){
        case 1:
            registerUser();
            break;
        case 2:
            if(loginUser()){
                setColor(10); // Light green
                cout<<"\nLogin successful! Welcome!\n";
                setColor(15); // White
                // Once logged in, show the student management options
                int studentChoice;
                do{
                    clearScreen();
                    cout<<"\n--- Student Management Menu ---\n";
                    cout<<"1. Add Student\n";
                    cout<<"2. Mark Attendance\n";
                    cout<<"3. Display All Students\n";
                    cout<<"4. Delete Student\n";
                    cout<<"5. Search Student by Roll No\n";
                    cout<<"6. Edit Student Attendance\n";
                    cout<<"7. Logout\n";
                    cout<<"Enter your choice: ";
                    cin>>studentChoice;
                    switch(studentChoice){
                    case 1:
                        studentList.addStudent();
                        break;
                    case 2:
                        studentList.markAttendance();
                        break;
                    case 3:
                        studentList.displayAllStudents();
                        break;
                    case 4:{
                        int rollNo;
                        cout<<"Enter Roll No of the student to delete: ";
                        cin>>rollNo;
                        studentList.deleteStudent(rollNo);
                        break;
                    }
                    case 5:{
                        int rollNo;
                        cout<<"Enter Roll No to search: ";
                        cin>>rollNo;
                        studentList.searchStudentByRollNo(rollNo);
                        break;
                    }
                    case 6:{
                        int rollNo;
                        cout<<"Enter Roll No to edit attendance: ";
                        cin>>rollNo;
                        studentList.editStudentAttendance(rollNo);
                        break;
                    }
                    case 7:
                        cout<<"Logging out...\n";
                        break;
                    default:
                        cout<<"Invalid choice. Please try again.\n";
                    }
                    if(studentChoice!=7){
                        cout<<"\nPress any key to continue...";
                        _getch();
                    }
                }while(studentChoice!=7);
            }else{
                setColor(12); // Light red
                cout<<"\nInvalid username or password. Try again.\n";
                setColor(15); // White
            }
            break;
        case 3:
            setColor(14); // Yellow
            cout<<"\nExiting the program. Goodbye!\n";
            setColor(15); // White
            return 0;
        default:
            setColor(12); // Light red
            cout<<"\nInvalid choice. Please try again.\n";
            setColor(15); // White
        }
        cout<<"\nPress any key to continue...";
        _getch();
    }
    return 0;
}