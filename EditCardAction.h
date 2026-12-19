#pragma once
#include "Action.h"
class EditCardAction : public Action {
private:
	CellPosition cardPosition;
public:
	EditCardAction(ApplicationManager* pApp);
	bool getValidCell(CellPosition& pos);
	virtual void ReadActionParameters();
	virtual void Execute();
	virtual ~EditCardAction();
	
};