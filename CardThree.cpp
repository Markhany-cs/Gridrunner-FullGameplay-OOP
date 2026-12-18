#include "CardThree.h"
CardThree::CardThree(const CellPosition& pos) : Card(pos) {}
CardThree::~CardThree() {}

void CardThree::ReadCardParametersEdit(Grid* pGrid) {}
void CardThree::ReadCardParameters(Grid* pGrid) {}
void CardThree::Apply(Grid* pGrid, Player* pPlayer) {
    pGrid->PrintErrorMessage("You have reached Card 3. You will lose your next 2 turns. Click to continue ...");
    pPlayer->SetSkipTurns(2);
}

void CardThree::Save(ofstream& OutFile)
{
    OutFile << "3" << " " << position.GetCellNum() << endl;

}
void CardThree::Load(ifstream& InFile){}

void CardThree::Draw(Output* pOut) const {
    pOut->DrawCardNumber(position, 3);
}