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

bool duplicateID(int id){
    Node *temp=head;
    while(temp){
        if(temp->data.id==id) return true;
        temp=temp->next;
    }
    return false;
}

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

void countStudents(){
    int count=0;
    Node *temp=head;
    while(temp){
        count++;
        temp=temp->next;
    }
    cout<<"Total Students: "<<count<<endl;
}

int main(){
    int choice;
    do{
        cout<<"\n===== STUDENT MANAGEMENT SYSTEM =====\n";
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