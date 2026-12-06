#include "CellPosition.h"
#include "UI_Info.h"
marokk
#include "CellPosition.h"
#include "UI_Info.h"

CellPosition::CellPosition()
{
	vCell = -1;
	hCell = -1;
}

CellPosition::CellPosition(int v, int h)
{
	vCell = -1;
	hCell = -1;

	SetVCell(v);
	SetHCell(h);
}

CellPosition::CellPosition(int cellNum)
{
	(*this) = GetCellPositionFromNum(cellNum);
}

//TODO -> Done By Kerolus
bool CellPosition::SetVCell(int v) //set vertical cell after validation
{
	if (v >= 0 && v <= 8) {
		vCell = v;
		return true;
	}
	return false;

}

//TODO -> Done By Kerolus
bool CellPosition::SetHCell(int h) //set horizontal cell after validation 
{
	if (h >= 0 && h <= 10) {
		hCell = h;
		return true;
	}
	return false;
}

int CellPosition::VCell() const
{
	return vCell;
}

int CellPosition::HCell() const
{
	return hCell;
}

//TODO -> Done By Kerolus
bool CellPosition::IsValidCell() const //validates the cell's position
{
	if (this->GetCellNum() >= 1 && this->GetCellNum() <= 99) {
		return true;
	}
	else if (hCell >= 0 && hCell <= 10 && vCell >= 0 && vCell <= 8) {
		return true;
	}
	else { return false; }
}

int CellPosition::GetCellNum() const
{
	return GetCellNumFromPosition(*this);
}

//TODO -> Done By Kerolus
int CellPosition::GetCellNumFromPosition(const CellPosition& cellPosition) //get cell number from the index
{
	int x = 0;
	x = (8 - cellPosition.VCell()) * 11 + cellPosition.HCell() + 1;
	return x;
}

//TODO -> Done By Kerolus
CellPosition CellPosition::GetCellPositionFromNum(int cellNum) //return a cellposition that contains the index from its number
{
	CellPosition cellPos(0, 0);
	cellPos.SetHCell((cellNum - 1) % 11);
	cellPos.SetVCell(8 - ((cellNum - 1) / 11));
	return cellPos;
}

//TODO -> Done By Kerolus
void CellPosition::AddCellNum(int addedNum) //add the given number to cell position
{
	CellPosition cell = GetCellPositionFromNum(addedNum);
	this->SetVCell(cell.VCell() + this->VCell());
	this->SetHCell(cell.HCell() + this->HCell());
}
//CREATED BY US
bool CellPosition::isvalidtoputcard()
{
	if (this->GetCellNum() >= 2 && this->GetCellNum() <= 98) {
		return true;
	}
	else { return false; }
}
//CREATED BY all
void CellPosition::GetCellStartPixel(int& x, int& y) const
{
	x = hCell * UI.CellWidth;
	y = UI.ToolBarHeight + vCell * UI.CellHeight;
}
//new/////////////////////////////////////////////////////////////////////
CellPosition::CellPosition(int x, int y)
{

	if (y >= UI.ToolBarHeight && y <= (UI.height - UI.StatusBarHeight))
	{
		int v = (y - UI.ToolBarHeight) / UI.CellHeight;
		int h = x / UI.CellWidth;

		SetVCell(v);
		SetHCell(h);
	}
}
//new
CellPosition::CellPosition(const CellPosition& other)
{
	this->SetHCell(other.hCell);
	this->SetVCell(other.vCell);
}

