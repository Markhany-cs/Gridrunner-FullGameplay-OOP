#pragma once
#include"Action.h"

class NewGameAction :public Action {

public:
	NewGameAction(ApplicationManager* App);
	virtual void ReadActionParameters();
	virtual void Execute();
	virtual ~NewGameAction();








};
