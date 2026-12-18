#pragma once
#include"Action.h"
#include<fstream>
#include<string>
#include<iostream>
using namespace std;
class SaveGridAction :public Action {
	string fileName;
public:
	SaveGridAction(ApplicationManager* pApp);
	virtual void ReadActionParameters();
	virtual void Execute();
	virtual ~SaveGridAction();


};