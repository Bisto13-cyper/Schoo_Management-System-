#ifndef SCHOOLSYSTEM_H
#define SCHOOLSYSTEM_H

#include <string>
#include <vector>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <fstream>


struct subject {
    std::string name;
    int degree;
};

struct student {
    std::string name;
    int id;
    subject sub[5];
};
        struct update {std::string name;int index; } ;
int generateid();
std::string get_subjectrate(int degree);
std::string get_studentrate(int degree);
int gettotal(student s);

class SBST {
private:
    struct Node1 {
        student data;
        Node1 *right, *left;
        Node1();
        void setdata(student s){ data=s;}
void setright(Node1* r){ right=r;}
void setleft(Node1* l){ left=l; }
student getdata(){ return data; }
Node1 *getright(){ return right; }
Node1 *getleft(){ return left; }

    };
    std::vector<Node1*> ranking;
    Node1 *root;
    Node1* Insert (Node1* r, student s);
    void printstudent (Node1* r);
    Node1 *Search (Node1* r,int item);
    Node1* Delete(Node1 *r, int item);
    Node1* Findmin(Node1 *r);
    void cleartree(Node1* r);
    void Inorder (Node1 *r);
    void Inorder2(Node1* r,  std::vector<update>& updates);
public:
    SBST();
    void savefile ( std::string csubject [5],  std::string &school, std::string &pas, int &rank,bool &open);
    bool loadfile ( std::string csubject [5],  std::string &school, std::string &pas,int &rank,bool &open);
    void insert(student s);
    void info();
    void search(int id);
    void deletestudent(int id);
     bool isempty(){return root==NULL;}
    void rankingstudent(int num);
    void sucandfail();
    void editstudent(int id);
    void editsub( std::vector<update>& updates );
    bool isfound(int id);
    int numofstudent ();
    std::string getname(int id);
    ~SBST();
};

#endif