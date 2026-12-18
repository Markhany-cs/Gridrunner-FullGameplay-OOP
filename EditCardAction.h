#pragma once
#include "Action.h"
class EditCardAction : public Action {
private:
	CellPosition cardposition;
public:
	EditCardAction(ApplicationManager* pApp);
	void getValidCell(CellPosition& pos);
	virtual void CancelAction();
	virtual void Execute();
	virtual void ReadActionParameters();
	virtual ~EditCardAction();
	
};