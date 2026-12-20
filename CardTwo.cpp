#include"CardTwo.h"

CardTwo::CardTwo(const CellPosition& pos) : Card(pos), walletAmount(0){}
CardTwo::~CardTwo() {}

void CardTwo::ReadCardParametersEdit(Grid* pGrid)
{
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    pOut->PrintMessage("Edit CardTwo: Enter the new amount of coins to Add to landing player:");
    walletAmount = pIn->GetInteger(pOut);

    while (walletAmount <= 0)
    {
        pOut->PrintMessage("Invalid amount! Enter a positive integer value...");
        walletAmount = pIn->GetInteger(pOut);
    }

    pOut->ClearStatusBar();
}

void CardTwo::ReadCardParameters(Grid* pGrid)
{
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    pOut->PrintMessage("New CardTwo: Enter amount of coins to Add to landing player :");
    walletAmount = pIn->GetInteger(pOut);

    while (walletAmount <= 0)
    {
        pOut->PrintMessage("Invalid amount! Enter a positive integer value...");
        walletAmount = pIn->GetInteger(pOut);
    }

    pOut->ClearStatusBar();
}
void CardTwo::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 2. Click to continue ...");
    int currentWallet = pPlayer->GetWallet();
    pPlayer->SetWallet(currentWallet + walletAmount+10); //added 10 because when execute it add the value -10
    pGrid->PrintErrorMessage("Card 2 executed: Added " + to_string(walletAmount) + " coins to your wallet.");
}
void CardTwo::Save(ofstream& OutFile)
{
    OutFile << "2" << " " << position.GetCellNum() << " " << walletAmount << endl;

}
void CardTwo::Load(ifstream& InFile)
{
    InFile >> walletAmount;
}

void CardTwo::Draw(Output* pOut) const {
    pOut->DrawCardNumber(position, 2);
}