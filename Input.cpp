#include "Input.h"
#include "Output.h"



Input::Input(window* pW)
{
	pWind = pW;
}

void Input::GetPointClicked(int& x, int& y) const
{
	pWind->WaitMouseClick(x, y);
}

string Input::GetString(Output* pO) const
{
	string Label;
	char Key;
	while (1)
	{
		pWind->WaitKeyPress(Key);
		if (Key == 27)	// ESCAPE
			return "";
		if (Key == 13)	// ENTER
			return Label;
		if (Key == 8)           // BACKSPACE
		{
			if (!Label.empty())
				Label.resize(Label.size() - 1);
		}
		else
			Label += Key;

		pO->PrintMessage(Label);
	}
}

int Input::GetInteger(Output* pO) const
{
	string str = GetString(pO);
	if (str.empty())
		return 0;

	try {
		return std::stoi(str);
	}
	catch (...) {
		return 0;
	}
}

//DONE -LOJY
ActionType Input::GetUserAction() const
{
	//Complete the function

	int x = -1, y = -1;
	GetPointClicked(x, y);

	// Design Mode UI Handling
	if (UI.InterfaceMode == MODE_DESIGN)
	{
		if (y >= 0 && y < UI.ToolBarHeight)
		{
			int ClickedItemOrder = (x / UI.MenuItemWidth);

			switch (ClickedItemOrder)
			{
			case ITM_ADD_ELEVATOR:  return ADD_ELEVATOR;
			case ITM_ADD_CARD:   return ADD_CARD;
			case ITM_EXIT: return EXIT;
			case ITM_SWITCH_TO_PLAY_MODE: return TO_PLAY_MODE;
			case ITM_DELETE_CARD: return DELETE_CARD;
			case ITM_SAVE_GRID:  return SAVE_GRID;
			case ITM_LOAD_GRID: return LOAD_GRID;
			case ITM_CANCEL_ACTION: return CANCEL_ACTION;
			case ITM_Edit_Card: return Edit_Card;
			default: return EMPTY;
			}
		}

		if ((y >= UI.ToolBarHeight) && (y < UI.height - UI.StatusBarHeight))
		{
			return GRID_AREA;
		}

		return STATUS;
	}
	// Play Mode UI Handling
	else
	{
		if (y >= 0 && y < UI.ToolBarHeight) {

			int ClickedItemOrder = (x / UI.MenuItemWidth);

			switch (ClickedItemOrder) {
			case ITM_EXIT_playmode: return EXIT;
			case ITM_SWITCH_TO_DESIGN_MODE: return TO_DESIGN_MODE;
			case ITM_ROLL_DICE: return ROLL_DICE;
			case ITM_New_game:            return New_game;
			case ITM_Input_Dice_value:  return Input_Dice_value;


			default: return EMPTY;
			}
		}
		if ((y >= UI.ToolBarHeight) && (y < UI.height - UI.StatusBarHeight))
		{
			return GRID_AREA;
		}
		return STATUS;
	}
}

//DONE-LOJY
CellPosition Input::GetCellFromPoint(int x, int y) const
{
	CellPosition cellPos;   // (-1,-1)
	if (x >= 0 && y >= UI.ToolBarHeight && y < UI.height - UI.StatusBarHeight)
	{
		cellPos.SetVCell((y - UI.ToolBarHeight) / UI.CellHeight); // pixel coordinates of x and y onto a row and column
		cellPos.SetHCell(x / UI.CellWidth);
	}
	return cellPos;
}
CellPosition Input::GetCellClicked() const
{
	int x, y;
	pWind->WaitMouseClick(x, y);
	return GetCellFromPoint(x, y);
}
void Input::deletelastMouseclick()
{
	pWind->FlushMouseQueue();   // deletes clicks that were made earlier //written in cmugraphics
}
//new complete the function according to your cancel icon place
bool Input::IsCancel(int x, int y) const
{
	if (UI.InterfaceMode == MODE_DESIGN)
	{
		if ((y >= 0) && (y < UI.ToolBarHeight))
		{
			int ClickedItem = x / UI.MenuItemWidth;
			return ClickedItem == ITM_CANCEL_ACTION;
		}
	}
	
	return false;   // TODO: write the real check--DONE LOJY
}