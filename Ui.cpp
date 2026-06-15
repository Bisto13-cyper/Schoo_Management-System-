#include <iostream>
#include <limits>
#include "Ui.h"

int getInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.good()) return value;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "wrong input please add number\n";
    }
}

double getDouble(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.good()) return value;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "wrong input please add number\n";
    }
}

void controlmenu(std::string &pas, SBST &School, std::string sub[5], int& ranking,bool done,std::string &Sname,bool &open) {
    std::string check;
    bool accept = false,exit=false;
    if(exit) return;
    for (int i = 0; i < 3; i++) {
        std::cout << "Enter password : ";
        std::getline(std::cin, check);
        if (check == pas) { accept = true; break; }
    }
    
    if (!accept) { std::cout << "Acces denied \n"; return; }

    while (accept) {
                if(exit) break;
        std::cout << "0-add subjects \n1- Add student \n2- Search for student \n3- delete student \n4- show all student \n5- show ranking \n6- show success and failed students \n7-edit student \n8-edit subject \n9-save \n10- Exit \n11-settings \n";
        int ch = getInt("Enter your choice : ");
        if (ch == 0) done = true;
        else if (!done && ch >= 1 && ch < 9) { std::cout << "You should add subjects first \n"; continue; }
        else if(School.isempty()&&ch>=2&&ch<=7) {std::cout<<"You should add students first \n"; continue;}
        switch (ch) {
            case 0: {
                std::cin.ignore();
                for (int i = 0; i < 5; i++) {
                    if (sub[i] == "") {
                        std::cout << "Enter subject name : ";
                        std::getline(std::cin, sub[i]);
                        if(sub[i].empty()){std::cout<<"You Should add name of subject"; i--; continue;}
                    } else std::cout << "subject " << i + 1 << " is already added \n";
                }
            } break;
            case 1: {
                student s;
                std::cout << "Enter student name :";
                std::cin.ignore();
                while(true){
                std::getline(std::cin, s.name);
                if(s.name.empty()) continue;
                break;
                }
                    do{
                s.id = generateid();
                }while (School.isfound(s.id));
                for (int i = 0; i < 5; i++) {
                    std::cout << "Enter " << sub[i] << " degree : ";
                    s.sub[i].degree = getInt("");
                    
                    if (s.sub[i].degree < 0 || s.sub[i].degree > 100) { i--; continue; }
                    s.sub[i].name = sub[i];
                }
                School.insert(s);
                std::cout << "Student id is :" << s.id << "\n";
            } break;
            case 2: { int id = getInt("Enter id to search : "); School.search(id); } break;
            case 3: { int id = getInt("Enter id to delete : "); School.deletestudent(id); } break;
            case 4: School.info(); break;
            case 5: {
                if(!(ranking==0)) {
                    std::cout<<"Ranking is showing , Do want to stop it (y/n)";
                    char choice;
                    std::cin>>choice;
                if (choice == 'y' || choice == 'Y') {ranking=0; break;}
                }
                
                    std::cout<<"Students is :"<<School.numofstudent()<<" Student \n";
                                 int num=0;
                    while (true) {
                num = getInt("Enter numbers of student to show in ranking : ");
                if (num<=0) {std::cout<<"Add correct number \n"; continue;}
                if(num>School.numofstudent()){std::cout<<"your students is "<<School.numofstudent()<<" You cannot choose than it\n"; continue;}
              break;
            }
                School.rankingstudent(num);
                std::cout << "Do you want to add their on leader board ? (y/n) : ";
                char choice; std::cin >> choice;
                if (choice == 'y' || choice == 'Y') ranking = num;
                else if(choice=='n'||choice=='N') break;
                else std::cout<<"Wrong Input \n";
            } 
            case 6: School.sucandfail(); break;
            case 7: { int id = getInt("Enter student id to edit : "); School.editstudent(id); } break;
case 8 : {
  std::vector < update> news;
for (int i=0;i<5;i++){
    std::cout<<i+1<<"-  "<<sub[i]<<"\n";
}
int subjectIndex;
bool ok=true;
while(true){
    std::cout<<"Enter subject number to edit press 0 to exit: ";
        int subjectIndex = getInt("");
         if(subjectIndex == 0)  {  ok=false; break; }
if(subjectIndex >= 1 && subjectIndex <= 5) {
    std::cout<<"Enter new subject name: ";
    std::cin.ignore();
    std::getline(std::cin,sub[subjectIndex-1]);
    news.push_back({sub[subjectIndex-1],subjectIndex});
    std::cout<<"Do you want to update another subject ? (y/n): ";
    char choice;
    std::cin >> choice;
    if(choice == 'y' || choice == 'Y') 
        continue; 
        else if (choice=='n' || choice == 'N')
    break;
    else std::cout<<"Invalid choise \n";
}
else
std::cout<<"Invalaid subject number \n";

}
if(ok)
while(true){
std::cout<<"Do you want to update new only 1 or all 2  ";
int cho=getInt("enter your choise : ");
if(cho==1){
    std::cout<<"Done \n";

    break;
}
if(cho==2){
        std::cout<<"Done \n";
School.editsub(news);
break;
}
else std::cout<<"Invalid number \n";
}      
      }      break;
            case 9: School.savefile(sub,Sname,pas,ranking,open); std::cout<<"Saved ! \n"; break;
            case 10: accept = false; break;
        case 11: {
            if(exit)break;
                            std::cin.ignore();
        std::cout<<"enter your password \n";
        std::string che;
        std::getline(std::cin,che);
        if(pas!=che){std::cout<<"Wrong ! \n"; break;}
            while(true){
                if(exit) break;
        std::cout<<"1-Change school name \n2-change password \n3-close/open students menu \n0-exit\n";
        int se;
        se=getInt("");
        std::cin.ignore();
        if(se==1){std::cout<<"enter new name \n"; std::string newna; std::getline(std::cin,newna);
        std::cout<<"Old : "<<Sname<<"new : "<<newna<<"  Are you sure change ? (y/n)   :";
        char sure; std::cin>>sure;
         if (sure== 'y' ||sure== 'Y' ){
            std::cout<<"Name changed \n";
         Sname=newna;
         break;
}
         else  if (  sure== 'n' ||sure== 'N' ) break;
         else std::cout<<"wrong input \n";
        }
            else     if(se==2){
                        std::cout<<"enter new password \n";
                        std::string newpas;
                        while(true){
                        getline(std::cin,newpas);
                        if(newpas.empty() ) continue;
                        break;
                        }
                        std::cout<<"Are you sure to change it (y/n)    :";
                        char sure;
std::cin>>sure;
     if (sure== 'y' ||sure== 'Y' ){   pas=newpas; exit=true;}
     else  if (  sure== 'n' ||sure== 'N' ) break;
         else std::cout<<"wrong input \n";
            }
             if(se==3){
        if(open){ std::cout<<"State : Open\n wanna close it ? (y/n)"; char X; std::cin>>X; if(X=='y'||X=='Y')open=false; else if(X=='N'||X=='n') {} else std::cout<<"Error" ; }
    else if(!open){ std::cout<<"State : Close\n wanna open it ? (y/n)"; char X; std::cin>>X; if(X=='y'||X=='Y')open=true; else if(X=='N'||X=='n') {} else std::cout<<"Error" ; }

    }
   else if(se==0) break;
    else std::cout<<"Wrong Input \n";
            }

        }

            break;
            default: std::cout << "Invalid choice \n";
            }
        }
    }


void studentmenu(std::string Sname, SBST &School, int ranking) {
    int id = -1, choice;
    while (true) {
        std::cout << "Hello To " << Sname << " School \n 1-sign in with id \n 2- menu \n 3- sign out \n 0- exit \n";
        choice = getInt("Enter your choice: ");
        if (choice == 0) break;
        switch (choice) {
            case 1: {
                if(id==-1){
                int ch = getInt("Enter your id (0 to exit): ");
                if (ch != 0 && School.isfound(ch)) { std::cout << "Welcome back, " << School.getname(ch) << "!\n"; id = ch; }
                else std::cout << "Id isn't found \n";
            }             else std::cout<<"You've already singend in \n"; break;} 
            case 2: {
                if (id == -1) { std::cout << "You should sign in first \n"; break; }
                int ch = getInt("1- show leader board \n2-show my info \nChoice: ");
                if (ch == 1) School.rankingstudent(ranking);
                else if (ch == 2) School.search(id);
            } break;
            case 3: { id = -1; std::cout << "You have signed out \n"; } break;
        }
    }
}