#pragma once
#include "Action.h"
class EditCardAction : public Action {
private:
	CellPosition cardPosition;
public:
	EditCardAction(ApplicationManager* pApp);
	void getValidCell(CellPosition& pos);
	virtual void CancelAction();
	virtual void ReadActionParameters();
	virtual void Execute();
	virtual ~EditCardAction();
	
};