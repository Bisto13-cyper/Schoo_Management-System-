#ifndef UI_H
#define UI_H

#include <string>
#include "SchoolSystem.h"

int getInt(const std::string& prompt);
double getDouble(const std::string& prompt);
void controlmenu(std::string &pas, SBST &School, std::string sub[5], int& ranking,bool done,std::string &Sname,bool &open);
void studentmenu(std::string Sname, SBST &School, int ranking);

#endif