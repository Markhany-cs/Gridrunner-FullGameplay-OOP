#pragma once
#include"Action.h"
#include<fstream>
#include<string>
#include<iostream>
using namespace std;
class LoadGridAction :public Action {
	string fileName;
	
public:
	LoadGridAction(ApplicationManager* pApp);
	virtual void ReadActionParameters();
	virtual void Execute();
	virtual ~LoadGridAction();

};