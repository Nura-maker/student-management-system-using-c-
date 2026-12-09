//# Student Record Management System Using Doubly Linked List

 //Project Description
//Our project is a Student Record Management System implemented using a Doubly Linked List data structure.
//The purpose of this project is to store, manage, and organize student records efficiently. Each student record contains:
//- Student ID
//- Student Name
//- Department
//- GPA
//In this system, each node contains a student record along with two pointers:
//- Previous Pointer (prev)
//- Next Pointer (next)
//We also use two special pointers:
//- Head Pointer: points to the first node
//- Tail Pointer: points to the last node
//Because we use a Doubly Linked List, we can traverse the records in both forward and backward directions.
// Operations Implemented
 //1. Add Student at Beginning
//This operation inserts a new student record at the start of the list.
 //2. Add Student at End
//This operation inserts a new student record at the end of the list.
 //3. Insert Student at Specific Position
//This operation allows inserting a student record at any position in the list.
 //4. Display Forward
//Displays all student records from head to tail.
 //5. Display Backward
//Displays all student records from tail to head.
 //6. Search Student
//Finds a student record using the student's unique ID.
 //7. Update Student
//Modifies the student's name, department, and GPA.
 //8. Delete Student
//Removes a student record using the student ID.
 //9. Count Students
//Calculates the total number of student records stored in the system.
 //10. Duplicate ID Checking
//Prevents insertion of students with existing IDs to maintain data integrity.
 //# Why We Used Doubly Linked List
//We selected a Doubly Linked List because:
//- It supports insertion and deletion efficiently.
//- It allows traversal in both directions.
//- It can grow dynamically without a fixed size.
//- It is suitable for managing student records.

//## Conclusion
//this project demonstrates how a Doubly Linked List can be used to manage student information efficiently through insertion, deletion, searching, updating, counting, and traversal operations while maintaining unique student IDs.

#include <iostream>
#include <string>
using namespace std;

struct Student{
    int id;
    string name;
    string dept;
    float gpa;
};

struct Node{
    Student data;

    Node *prev,*next;
};

Node *head=NULL,*tail=NULL;
//DublicateID()Function
bool duplicateID(int id){
    Node *temp=head;
    while(temp){
        if(temp->data.id==id) return true;
        temp=temp->next;
    }
    return false;
}
//Input Student() Function
Student inputStudent(){
    Student s;
    cout<<"ID: ";
    cin>>s.id;
    if(duplicateID(s.id)){
        cout<<"Duplicate ID!\n";
        s.id=-1;
        return s;
    }
    cin.ignore();
    cout<<"Name: ";
    getline(cin,s.name);
    cout<<"Department: ";
    getline(cin,s.dept);
    cout<<"GPA: ";
    cin>>s.gpa;
    return s;
}
//Add beginning() Function
void addBeginning(){
    Student s=inputStudent();
    if(s.id==-1) return;
    Node *n=new Node{s,NULL,head};
    if(!head) head=tail=n;
    else{
        head->prev=n;
        head=n;
    }
    cout<<"Student Added.\n";
}
//Add End()Function
void addEnd(){
    Student s=inputStudent();
    if(s.id==-1) return;
    Node *n=new Node{s,tail,NULL};
    if(!tail) head=tail=n;
    else{
        tail->next=n;
        tail=n;
    }
    cout<<"Student Added.\n";
}
//Insert Position() Function
void insertPosition(){
    int pos;
    cout<<"Position: ";
    cin>>pos;
    if(pos<=1){
        addBeginning();
        return;
    }
    Student s=inputStudent();
    if(s.id==-1) return;
    Node *temp=head;
    int count=1;
    while(temp && count<pos-1){
        temp=temp->next;
        count++;
    }
    if(!temp || temp==tail){
        Node *n=new Node{s,tail,NULL};
        if(!tail) head=tail=n;
        else{
            tail->next=n;
            tail=n;
        }
    }
    else{
        Node *n=new Node{s,temp,temp->next};
        temp->next->prev=n;
        temp->next=n;
    }
    cout<<"Student Inserted.\n";
}
//Display Function
void displayForward(){
    if(!head){
        cout<<"List Empty.\n";
        return;
    }
    Node *temp=head;
    while(temp){
        cout<<"\nID: "<<temp->data.id
            <<"\nName: "<<temp->data.name
            <<"\nDepartment: "<<temp->data.dept
            <<"\nGPA: "<<temp->data.gpa
            <<"\n------------------";
        temp=temp->next;
    }
    cout<<endl;
}

void displayBackward(){
    if(!tail){
        cout<<"List Empty.\n";
        return;
    }
    Node *temp=tail;
    while(temp){
        cout<<"\nID: "<<temp->data.id
            <<"\nName: "<<temp->data.name
            <<"\nDepartment: "<<temp->data.dept
            <<"\nGPA: "<<temp->data.gpa
            <<"\n------------------";
        temp=temp->prev;
    }
    cout<<endl;
}
//Search function
void searchStudent(){
    int id;
    cout<<"Enter ID: ";
    cin>>id;
    Node *temp=head;
    while(temp){
        if(temp->data.id==id){
            cout<<"\nStudent Found\n";
            cout<<"ID: "<<temp->data.id
                <<"\nName: "<<temp->data.name
                <<"\nDepartment: "<<temp->data.dept
                <<"\nGPA: "<<temp->data.gpa<<endl;
            return;
        }
        temp=temp->next;
    }
    cout<<"Student Not Found.\n";
}
//Update ()Function
void updateStudent(){
    int id;
    cout<<"Enter ID: ";
    cin>>id;
    Node *temp=head;
    while(temp){
        if(temp->data.id==id){
            cin.ignore();
            cout<<"New Name: ";
            getline(cin,temp->data.name);
            cout<<"New Department: ";
            getline(cin,temp->data.dept);
            cout<<"New GPA: ";
            cin>>temp->data.gpa;
            cout<<"Updated Successfully.\n";
            return;
        }
        temp=temp->next;
    }
    cout<<"Student Not Found.\n";
}
//Delete() Function
void deleteStudent(){
    int id;
    cout<<"Enter ID: ";
    cin>>id;
    Node *temp=head;
    while(temp){
        if(temp->data.id==id){
            if(head==tail) head=tail=NULL;
            else if(temp==head){
                head=head->next;
                head->prev=NULL;
            }
            else if(temp==tail){
                tail=tail->prev;
                tail->next=NULL;
            }
            else{
                temp->prev->next=temp->next;
                temp->next->prev=temp->prev;
            }
            delete temp;
            cout<<"Deleted Successfully.\n";
            return;
        }
        temp=temp->next;
    }
    cout<<"Student Not Found.\n";
}
//Count() Function
void countStudents(){
    int count=0;
    Node *temp=head;
    while(temp){
        count++;
        temp=temp->next;
    }
    cout<<"Total Students: "<<count<<endl;
}
//Main() Function
int main(){
    int choice;
    do{
        cout<<"\n";
        cout<<"==========================================\n";
        cout<<"    Student Record Management System\n";
        cout<<"==========================================\n";
        cout<<"1. Add at Beginning\n";
        cout<<"2. Add at End\n";
        cout<<"3. Insert at Position\n";
        cout<<"4. Display Forward\n";
        cout<<"5. Display Backward\n";
        cout<<"6. Search Student\n";
        cout<<"7. Update Student\n";
        cout<<"8. Delete Student\n";
        cout<<"9. Count Students\n";
        cout<<"0. Exit\n";
        cout<<"Choice: ";
        cout<<"==========================================\n";
        cout<<"Enter your choice: ";
        cin>>choice;

        switch(choice){
            case 1:addBeginning();break;
            case 2:addEnd();break;
            case 3:insertPosition();break;
            case 4:displayForward();break;
            case 5:displayBackward();break;
            case 6:searchStudent();break;
            case 7:updateStudent();break;
            case 8:deleteStudent();break;
            case 9:countStudents();break;
            case 0:cout<<"Thank You!\n";break;
            default:cout<<"Invalid Choice!\n";
        }
    }while(choice!=0);
    return 0;
}
   