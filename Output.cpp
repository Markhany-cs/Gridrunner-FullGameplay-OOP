#include "Output.h"
#include "Input.h"
#include <fstream>
//constructor for output class
Output::Output()
{
	UI.InterfaceMode = MODE_DESIGN;

	UI.StatusBarHeight = 60;
	UI.ToolBarHeight = 55;
	UI.MenuItemWidth = 55;

	UI.width = 1213.5;
	UI.height = 610;
	UI.wx = 20;
	UI.wy = 20;

	UI.CellWidth = UI.width / NumHorizontalCells - 1;
	UI.CellHeight = (UI.height - UI.ToolBarHeight - UI.StatusBarHeight) / NumVerticalCells;

	//Spiderman theme
	UI.MsgColor = DARKBG;
	UI.PlayerInfoColor = ORANGE;
	UI.ToolBarColor = DARKBG;
	UI.StatusBarColor = SOFTPEACH;

	UI.GridLineColor = ORANGE;

	UI.CellColor_NoCard = DARKBG;
	UI.CellNumFont = 12;
	UI.CellNumColor = BLUE;

	UI.CellColor_HasCard = ORANGE;
	UI.CardNumFont = 24;
	UI.CardNumColor = DARKBG;



	UI.ElevatorXOffset = UI.CellWidth - 10;
	UI.ElevatorYOffset = UI.CellHeight - 5;

	// 4 Netrunner Avatar Colors
	UI.PlayerColors[0] = GREEN;
	UI.PlayerColors[1] = RED;
	UI.PlayerColors[2] = YELLOW;
	UI.PlayerColors[3] = BLUE;

	pWind = CreateWind(UI.width, UI.height, UI.wx, UI.wy);
	pWind->ChangeTitle("GridRunner Mainframe");

	CreateDesignModeToolBar();
	ClearGridArea();
	ClearStatusBar();
}

window* Output::CreateWind(int w, int h, int x, int y) const
{
	return new window(w, h, x, y);
}

Input* Output::CreateInput() const
{
	return new Input(pWind);
}

//TODO --> DONE BY MARK   //Column 0 starts at x = 0, column 1 at x = CellWidth, column 2 at x = 2 × CellWidth
int Output::GetCellStartX(const CellPosition& cellPos) const
{
	int x = cellPos.HCell() * UI.CellWidth;
	return x;
} //return the x coordinates of the start of the cell

//TODO --> DONE BY MARK   //Row 0 starts at y = ToolBarHeight, row 1 at ToolBarHeight + CellHeight
int Output::GetCellStartY(const CellPosition& cellPos) const
{
	int y = UI.ToolBarHeight + (cellPos.VCell() * UI.CellHeight);
	return  y;
} //return the y coordinates of the start of the cell


//TODO --> DONE BY MARK
void Output::DrawCardNumber(const CellPosition& cellPos, int cardNum) const
{
	GetCellStartX(cellPos);
	GetCellStartY(cellPos);


	string cards[noofcards];
	cards[card1] = "images\\1.jpg";
	cards[card2] = "images\\2.jpg";
	cards[card3] = "images\\3.jpg";
	cards[card4] = "images\\4.jpg";
	cards[card5] = "images\\5.jpg";
	cards[card6] = "images\\6.jpg";
	cards[card7] = "images\\7.jpg";
	cards[card8] = "images\\8.jpg";
	cards[card9] = "images\\9.jpg";
	cards[card10] = "images\\10.jpg";
	cards[card11] = "images\\11.jpg";
	cards[card12] = "images\\12.jpg";
	cards[card13] = "images\\13.jpg";
	for (int i = 1;i < noofcards;i++)
	{
		if (cardNum == i)
		{
			ifstream test(cards[i]);
			if (!test)
			{
				PrintMessage("Missing image: " + cards[i]);
			}
			else
			{
				DrawCell(cellPos, cardNum);
				break;
			}
		}
	}
}

void Output::ClearToolBar() const
{
	pWind->SetPen(UI.ToolBarColor, 1);
	pWind->SetBrush(UI.ToolBarColor);
	pWind->DrawRectangle(0, 0, UI.width, UI.ToolBarHeight);
}

void Output::ClearStatusBar() const
{
	pWind->SetPen(UI.StatusBarColor, 1);
	pWind->SetBrush(UI.StatusBarColor);
	pWind->DrawRectangle(0, UI.height - UI.StatusBarHeight, UI.width, UI.height);
}

void Output::ClearGridArea() const
{
	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			CellPosition cellPos(i, j);
			DrawCell(cellPos);
		}
	}
}

//TODO --> DONE BY MARK
void Output::CreateDesignModeToolBar() const
{
	UI.InterfaceMode = MODE_DESIGN;
	ClearToolBar();

	string MenuItemImages[DESIGN_ITM_COUNT];

	MenuItemImages[ITM_EXIT] = "images\\Menu_Exit.jpg";
	MenuItemImages[ITM_SWITCH_TO_PLAY_MODE] = "images\\Menu_SwitchToGame.jpg";
	MenuItemImages[ITM_ADD_ELEVATOR] = "images\\Add_elevator.jpg";
	MenuItemImages[ITM_ADD_CARD] = "images\\Add_card.jpg";
	MenuItemImages[ITM_COPY_CARD] = "images\\Copy.jpg";
	MenuItemImages[ITM_CUT_CARD] = "images\\Cut.jpg";
	MenuItemImages[ITM_PASTE_CARD] = "images\\Paste.jpg";
	MenuItemImages[ITM_DELETE_CARD] = "images\\Delete.jpg";
	MenuItemImages[ITM_SAVE_GRID] = "images\\Save_grid.jpg";
	MenuItemImages[ITM_LOAD_GRID] = "images\\Load.jpg";
	MenuItemImages[ITM_CANCEL_ACTION] = "images\\cancel_action.jpg";
	MenuItemImages[Edit_Card] = "images\\Edit_Card.jpg";

	for (int i = 0; i < DESIGN_ITM_COUNT; i++)
	{
		ifstream test(MenuItemImages[i]);
		if (!test)
		{
			PrintMessage("Missing image: " + MenuItemImages[i]);
			continue;   // skip this icon instead of crashing
		}
		else pWind->DrawImage(MenuItemImages[i], i * UI.MenuItemWidth, 0, UI.MenuItemWidth, UI.ToolBarHeight);
	}

}

//TODO --> DONE BY MARK
void Output::CreatePlayModeToolBar() const
{
	UI.InterfaceMode = MODE_PLAY;
	ClearToolBar();

	string MenuItemImages[PLAY_ITM_COUNT];


	MenuItemImages[ITM_EXIT_playmode] = "images\\Menu_Exit.jpg";
	MenuItemImages[ITM_SWITCH_TO_DESIGN_MODE] = "images\\Menu_SwitchToGrid.jpg";
	MenuItemImages[ITM_ROLL_DICE] = "images\\Menu_Dice.jpg";
	MenuItemImages[ITM_New_game] = "images\\New_game.jpg";
	MenuItemImages[ITM_Input_Dice_value] = "images\\Menu_InputDice.jpg";
	for (int i = 0; i < PLAY_ITM_COUNT; i++)
		pWind->DrawImage(MenuItemImages[i], i * UI.MenuItemWidth, 0, UI.MenuItemWidth, UI.ToolBarHeight);
}

void Output::PrintMessage(string msg) const
{
	ClearStatusBar();
	pWind->SetPen(UI.MsgColor);
	pWind->SetFont(16, BOLD, BY_NAME, "Consolas");
	pWind->DrawString(10, UI.height - (int)(UI.StatusBarHeight / 1.4), msg);
}

//TODO --> DONE BY MARK
void Output::PrintPlayersInfo(string info)
{
	pWind->SetPen(UI.PlayerInfoColor);
	pWind->SetFont(16, BOLD, BY_NAME, "Consolas");
	int x = 605 + 180; //could be changed
	int y = 0; //could be changed

	pWind->DrawString(x, y, info);

}

void Output::DrawCell(const CellPosition& cellPos, int cardNum) const
{
	int cellNum = cellPos.GetCellNum();
	int cellStartX = GetCellStartX(cellPos);
	int cellStartY = GetCellStartY(cellPos);

	pWind->SetPen(UI.GridLineColor, 1);
	if (cardNum == -1)  //send -1 to draw emptu cell // used in delete
		pWind->SetBrush(UI.CellColor_NoCard);
	else
		pWind->SetBrush(UI.CellColor_HasCard);

	pWind->DrawRectangle(cellStartX, cellStartY, cellStartX + UI.CellWidth, cellStartY + UI.CellHeight);

	pWind->SetPen(UI.CellNumColor);
	pWind->SetFont(UI.CellNumFont, BOLD, BY_NAME, "Consolas");

	int w = 0, h = 0;
	pWind->GetIntegerSize(w, h, cellNum);

	int x = cellStartX + (UI.CellWidth - w - 3);
	int y = cellStartY + (UI.CellHeight - h - 3);

	pWind->DrawInteger(x, y, cellNum);
	if (cardNum != -1)
	{
		int iX;
		int iY;
		if (cardNum < 10)
		{
			iX = cellStartX + (UI.CellWidth - w) / 2 - 4;
			iY = cellStartY + (UI.CellHeight - h) / 2 - 9;
		}
		else
		{
			iX = cellStartX + (UI.CellWidth - w) / 2 - 9;
			iY = cellStartY + (UI.CellHeight - h) / 2 - 9;
		}
		pWind->SetPen(UI.CardNumColor);
		pWind->SetFont(UI.CellNumFont + 20, BOLD, BY_NAME, "Consolas");
		pWind->DrawInteger(iX, iY, cardNum);
	}

}
//TODO --> DONE BY MARK
void Output::DrawPlayer(const CellPosition& cellPos, int playerNum, color playerColor) const
{
	int gap = 7;

	int col = playerNum % 2 + 2;
	int row = playerNum / 2 + 1;  //by trail

	int x = GetCellStartX(cellPos) + gap + col * (2 * 6 + gap);
	int y = GetCellStartY(cellPos) + gap + row * (2 * 6 + gap);
	pWind->SetPen(playerColor, 1);
	pWind->SetBrush(playerColor);
	pWind->DrawCircle(x, y, 8, FILLED);
}

//TODO --> DONE BY MARK
void Output::DrawElevator(const CellPosition& elevCell) const
{
	string Elevator = "images\\Menu_Elevator.jpg";
	pWind->DrawImage(Elevator, GetCellStartX(elevCell), GetCellStartY(elevCell), UI.CellWidth, UI.CellHeight);
}

Output::~Output()
{
	delete pWind;
}