#ifndef INPUT_H
#define INPUT_H

#include "DEFS.h"
#include "UI_Info.h" 
#include "CMUgraphics.h"
#include "CellPosition.h"

class Output;

class Input
{
private:
	window* pWind;

public:
	Input(window* pW);

	void GetPointClicked(int& x, int& y) const;
	string GetString(Output* pO) const;
	int GetInteger(Output* pO) const;
	CellPosition GetCellFromPoint(int x, int y) const;
	ActionType GetUserAction() const;
	CellPosition GetCellClicked() const;
	void deletelastMouseclick(); //to delete the last click to fix somthing in add card action //written in cmugraphics
	//new complete the function according to your cancel icon place
	bool IsCancel(int x, int y) const;
};

#endif

