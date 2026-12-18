#include "CardSix.h"
CardSix::CardSix(const CellPosition& pos) : Card(pos), stepcount(0)
{

}

CardSix::~CardSix()
{}

void CardSix::ReadCardParametersEdit(Grid* pGrid)
{
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    pOut->PrintMessage("Edit CardSix: Enter the new number of steps to make landing player walk backward:");
    stepcount = pIn->GetInteger(pOut);

    while (stepcount <= 0)
    {
        pOut->PrintMessage("Invalid amount! Enter a positive integer value...");
        stepcount = pIn->GetInteger(pOut);
    }

    pOut->ClearStatusBar();
}

void CardSix::ReadCardParameters(Grid* pGrid)
{
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    pOut->PrintMessage("New CardSix: Enter number of steps to make landing player walk backward:");
    stepcount = pIn->GetInteger(pOut);

    while (stepcount <= 0)
    {
        pOut->PrintMessage("Invalid amount! Enter a positive integer value...");
        stepcount = pIn->GetInteger(pOut);
    }

    pOut->ClearStatusBar();
}
void CardSix::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 6. Click to continue ...");
    //Have to be checked by Mark
    pPlayer->Move(pGrid, 0-stepcount);
    pGrid->PrintErrorMessage("Card 6 executed: You moved " + to_string(stepcount) + " Backward.");
}
void CardSix::Save(ofstream& OutFile)
{
    OutFile << "6" << " " << position.GetCellNum() << " " << stepcount << endl;

}
void CardSix::Load(ifstream& InFile)
{
    InFile >> stepcount;
}

void CardSix::Draw(Output* pOut) const {
    pOut->DrawCardNumber(position, 6);
}