#include "CardFive.h"
CardFive::CardFive(const CellPosition& pos) : Card(pos), stepcount(0)
{

}

CardFive::~CardFive()
{}

void CardFive::ReadCardParametersEdit(Grid* pGrid)
{
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    pOut->PrintMessage("Edit CardFive: Enter the new number of steps to make landing player walk forward:");
    stepcount = pIn->GetInteger(pOut);

    while (stepcount <= 0)
    {
        pOut->PrintMessage("Invalid amount! Enter a positive integer value...");
        stepcount = pIn->GetInteger(pOut);
    }

    pOut->ClearStatusBar();
}

void CardFive::ReadCardParameters(Grid* pGrid)
{
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    pOut->PrintMessage("New CardFive: Enter number of steps to make landing player wall forward:");
    stepcount = pIn->GetInteger(pOut);

    while (stepcount <= 0)
    {
        pOut->PrintMessage("Invalid amount! Enter a positive integer value...");
        stepcount = pIn->GetInteger(pOut);
    }

    pOut->ClearStatusBar();
}
void CardFive::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 5. Click to continue ...");
    //Have to be checked by Mark
    pPlayer->Move(pGrid,stepcount);
    pGrid->PrintErrorMessage("Card 5 executed: You moved " + to_string(stepcount) + " Forward.");
}
void CardFive::Save(ofstream& OutFile)
{
    OutFile << "5" << " " << position.GetCellNum() << " " << stepcount << endl;

}
void CardFive::Load(ifstream& InFile)
{
    InFile >> stepcount;
}

void CardFive::Draw(Output* pOut) const {
    pOut->DrawCardNumber(position, 5);
}