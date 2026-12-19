#include "CardFour.h"
CardFour::CardFour(const CellPosition& pos) : Card(pos) {}
CardFour::~CardFour() {}

void CardFour::ReadCardParametersEdit(Grid* pGrid) {}
void CardFour::ReadCardParameters(Grid* pGrid){}
void CardFour::Apply(Grid* pGrid, Player* pPlayer) {
    pGrid->PrintErrorMessage("You have reached Card 4. You get an extra turns. Click to continue ...");
    pPlayer->SetExtraTurn(true);
}

void CardFour::Save(ofstream& OutFile)
{
    OutFile << "4" << " " << position.GetCellNum() << endl;

}
void CardFour::Load(ifstream& InFile) {}

void CardFour::Draw(Output* pOut) const {
    pOut->DrawCardNumber(position, 4);
}