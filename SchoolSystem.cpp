#include "SchoolSystem.h"
#include "Ui.h"
#include <algorithm>
#include <iomanip>
#include <iostream>

std::string get_subjectrate(int degree) {
    if (degree >= 90) return "A";
    if (degree >= 80) return "B";
    if (degree >= 70) return "C";
    if (degree >= 60) return "D";
    return "F";
}

int gettotal(student s) {
    int total = 0;
    for(int i = 0; i < 5; i++) total += s.sub[i].degree;
    return total;
}

std::string get_studentrate(int degree) {
    int d = degree * 100 / 500;
    if (d >= 90) return "A";
    if (d >= 80) return "B";
    if (d >= 70) return "C";
    if (d >= 60) return "D";
    return "F";
}

int generateid() { return 10000 + rand() % 90000; }


SBST::SBST() { root = nullptr; }

SBST::Node1::Node1() {
    data.name = ""; data.id = 0;
    right = left = nullptr;
    for(int i = 0; i < 5; i++) { data.sub[i].name = ""; data.sub[i].degree = 0; }
}

SBST::Node1* SBST::Insert(Node1* r, student s) {
    if(r == nullptr) {
        Node1* newnode = new Node1;
        ranking.push_back(newnode);
        newnode->setdata(s);
        
        return newnode;
    }
    if(s.id >= r->getdata().id) r->setright(Insert(r->getright(), s));
    else r->setleft(Insert(r->getleft(), s));
    return r;
}

void SBST::printstudent(Node1 *r) {
    const std::string Blue="\033[34m"; const std::string Green="\033[32m"; const std::string Reset="\033[0m";
    int total = gettotal(r->getdata());
    std::cout << "Name : " << r->getdata().name << "\nID : " << r->getdata().id << "\n\n";
    std::cout << std::left << Blue << std::setw(15) << "Subjects" << Green << "Degree" << Reset << "\n";
    std::cout << "-----------------------\n";
    for (int i = 0; i < 5; i++) {
        std::cout << std::left << Blue << std::setw(15) << r->getdata().sub[i].name 
                  << Green << r->getdata().sub[i].degree << Reset << "\n";
    }
    std::cout << "Total :" << total << "\nRate : " << get_studentrate(total) << "\n\n";
}

void SBST::Inorder(Node1* r) {
    if (r == nullptr) { return;}
    Inorder(r->getleft());
    printstudent(r);
    Inorder(r->getright());
}

SBST::Node1* SBST::Search(Node1* r, int item) {
    if (r == nullptr || item == r->getdata().id) return r;
    if (item > r->getdata().id) return Search(r->getright(), item);
    return Search(r->getleft(), item);
}

SBST::Node1* SBST::Delete(Node1 *r, int item) {
    if (r == nullptr) return nullptr;
    if (item > r->getdata().id) r->setright(Delete(r->getright(), item));
    else if (item < r->getdata().id) r->setleft(Delete(r->getleft(), item));
    else {
        ranking.erase(std::remove_if(ranking.begin(), ranking.end(), [item](Node1* s) {
            return s->getdata().id == item; }), ranking.end());

        if (r->getleft() == nullptr && r->getright() == nullptr) { delete r; return nullptr; }
        else if (r->getleft() == nullptr) { Node1 *temp = r->getright(); delete r; return temp; }
        else if (r->getright() == nullptr) { Node1 *temp = r->getleft(); delete r; return temp; }
        else {
            Node1* temp = Findmin(r->getright());
            r->setdata(temp->getdata());
            r->setright(Delete(r->getright(), temp->getdata().id));
        }
    }
    return r;
}

void SBST::deletestudent(int id) {
    if (Search(root, id) == nullptr) std::cout << "student not found \n";
    else { root = Delete(root, id); std::cout << "student deleted \n"; }
}
void SBST::rankingstudent(int num) {
    if(num==0) std::cout<<"No leader have added \n";
    std::sort(ranking.begin(), ranking.end(), [](Node1 *a, Node1 *b) {
        return gettotal(a->getdata()) > gettotal(b->getdata());
    });
    int rank = 1, index = 0, previous = -1;
    for (auto student : ranking) {
        if (index > 0 && gettotal(student->getdata()) != previous) rank = index + 1;
        if (rank > num) break;
        std::cout << "Rank : " << rank << "\n";
        printstudent(student);
        previous = gettotal(student->getdata());
        index++;
    }
}
void SBST::editstudent(int id) {
    Node1 *temp = Search(root, id);
    if (!temp) { std::cout << "student not found \n "; return; }
else{
                search(id);
        while(true){
std::cout<<"what do want to edit ? \n1- name \n2- degrees \n0- exit \n";
int ch=getInt ("Enter your choise : ");
if(ch==0) break;
switch (ch){
case 1 : {
std::string name;
std::cout<<"Enter new name : ";
std::cin.ignore();
                while(true){
                std::getline(std::cin, name);
                if(name.empty()) continue;
                break;
                }
                
temp->data.name=name;
}
break;
case 2 : {
for (int i=0;i<5;i++){
std::cout<<i+1<<"- "<<temp->data.sub[i].name<<" : "<<temp->data.sub[i].degree<<std::endl;
}
while(true){
std::cout<<"Enter subject number to edit ,press 0 to exit : ";
int subi =getInt("");
if(subi==0) break;
if(subi>=1 && subi<=5){
std::cout<<"Enter new degree for "<<temp->data.sub[subi-1].name<< " :";
int deg=getInt("");
if(deg<0 || deg>100){
std::cout<<"enter degree about 0 and 100 \n";
continue;
}
temp->data.sub[subi-1].degree=deg;
}
}
 }
}
        }
 }
}
SBST::Node1* SBST::Findmin(Node1 *r) {
    return (r == nullptr || r->getleft() == nullptr) ? r : Findmin(r->getleft());
}

void SBST::cleartree(Node1* r) {
    if (r == nullptr) return;
    cleartree(r->getleft());
    cleartree(r->getright());
    delete r;
}
void SBST::Inorder2(Node1* r, std::vector<update>& updates) {
    if (r == nullptr) return;
    Inorder2(r->left, updates);
    for(auto& change:updates ){
        r->data.sub[change.index-1].name=change.name;
    }
    Inorder2(r->right, updates);
}
void SBST::sucandfail(){
std::cout<<"Succesful students : \n";
            int count=0,Scount=0,Fcount=0;
    for (auto it: ranking){
if (get_studentrate(gettotal(it->getdata()))!="F"){
    printstudent(it);
    Scount++;
}
count++;
    }
    std::cout<<"Failed students : \n";
    for (auto it: ranking){
        if (get_studentrate(gettotal(it->getdata()))=="F"){
            printstudent(it);
            Fcount++;
        }
    }
    std::cout<<"Total student : "<<ranking.size()<<std::endl;
        std::cout<<"Successful student : "<<Scount<<std::endl;
        std::cout<<"Failed student : "<<Fcount<<std::endl;




}
void SBST::search(int id) {
    Node1 *temp = Search(root, id);
    if (temp == nullptr)
        std::cout << "student not found \n";
    else { 
        printstudent(temp);
    }
}
void SBST::editsub(std::vector <update> &updates ) { Inorder2(root, updates); }
void SBST::insert(student s) { root = Insert(root, s); }
void SBST::info() {std::cout<<"Students is :"<<numofstudent()<<" Student \n"; Inorder(root); }
bool SBST::isfound(int id) { return Search(root, id) != nullptr; }
int SBST :: numofstudent (){return ranking.size();}
std::string SBST::getname(int id) {
    Node1 *temp = Search(root, id);
    return (temp) ? temp->getdata().name : "";
}
void SBST::savefile( std::string csubject [5],  std::string &school, std::string &pas,int &rank,bool &open)
    {
    std::ofstream file("students.txt");
    if (file.is_open()) {
        file<<school<<"|"<<pas<<"|"<<rank<<'|';
for(int i=0;i<5;i++)
 file<<csubject[i]<<"|";
 file<<open<<"|"<<"\n";
for (auto it: ranking){
file<<it->getdata().id<<"|"<<it->getdata().name<<"|";
for(int i=0;i<5;i++)
file<<it->getdata().sub[i].name<<","<<it->getdata().sub[i].degree<<"|";
file<<"T0\n";

}
        file.close();
}
    }

bool ispurenum (std::string &str){
if (str.empty()) return false;
for (char c:str){
    if(!std::isdigit(c))
return false;
}
return true;

}
bool SBST::loadfile(std::string csubject[5], std::string &school, std::string &pas, int &rank, bool &open) {
    bool done = true;
    std::ifstream file("students.txt");
    if (!file.is_open()) return false;

    std::string line;
    if (!std::getline(file, line)) return false;
    while (!line.empty() && (line.back() == '\n' || line.back() == '\r' || line.back() == ' '))
        line.pop_back();

    if (line.length() >= 2 && line[line.length()-2] == 'T' && line[line.length()-1] == '0') {
        std::cout << "There is something wrong while loading data...\n";
        file.close();
        return false;
    }

    std::stringstream firstLineStream(line);
    std::getline(firstLineStream, school, '|');
    if (ispurenum(school) && !school.empty()) return false;
    std::getline(firstLineStream, pas, '|');

    std::string rank_str;
    std::getline(firstLineStream, rank_str, '|');
    rank = (ispurenum(rank_str) && !rank_str.empty()) ? std::stoi(rank_str) : 0;

    for (int i = 0; i < 5; i++) {
        std::getline(firstLineStream, line, '|');
        if (line.empty()) done = false;
        csubject[i] = line;
    }

    std::string op;
    std::getline(firstLineStream, op, '|');
    open = (op == "1");

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        if (line.length() < 2 || line[line.length()-2] != 'T' || line[line.length()-1] != '0') {
            std::cout << "Corrupted student record detected — skipping\n";
            continue;
        }
        line = line.substr(0, line.length() - 2); 

        std::stringstream ss(line);
        std::string idstr, deg;

        std::getline(ss, idstr, '|');
        if (!ispurenum(idstr)) continue;

        student s;
        s.id = std::stoi(idstr);
        std::getline(ss, s.name, '|');

        for (int i = 0; i < 5; i++) {
            std::getline(ss, s.sub[i].name, ',');
            std::getline(ss, deg, '|');
            s.sub[i].degree = (ispurenum(deg) && !deg.empty()) ? std::stoi(deg) : 0;
        }

        if (s.id != 0 && !s.name.empty())
            insert(s);
    }

    file.close();
    return done;
}
SBST::~SBST() { cleartree(root); ranking.clear(); }