#include <iostream>
#include <ctime>
#include "SchoolSystem.h"
#include "Ui.h"

int main() {
    srand(time(0));
    SBST School;
        std::string school="", pas="", subname[5];
            int rank = 0; bool done,open=false;
    done=  School.loadfile (subname,school,pas,rank,open);
       if(school==""||pas==""){
        while(true){
    std::cout << "Hello Admin for start please add school name and password : \n";
   if(school.empty()) {std::cout << "School name : ";       std::getline(std::cin, school);}
    if(school.empty()){std::cout<<"You Should add name "; continue;}
     std::cout << "Password :";         std::getline(std::cin, pas);
        if(pas.empty()){std::cout<<"You Should add Password "; continue;}
        else break;
        }
       }
    while(true) {
        std::cout << "Welcome To " << school << " school \n Are you a student (1) or an admin (2) ? to exit (0) \n";
        int choice = getInt("Enter your choice : ");
     if(choice==1) if (open) studentmenu( school,School,rank); else std::cout<<"Student menu closed right now \n";
     if(choice==2) controlmenu( pas,School,subname,rank,done,school,open);
        else if (choice == 0) {School.savefile(subname,school,pas,rank,open);    break;}
        else std::cout << "Invalid choice\n";
    }
    return 0;
}