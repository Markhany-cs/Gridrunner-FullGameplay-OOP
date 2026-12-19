#include "CardOne.h"

CardOne::CardOne(const CellPosition & pos) : Card(pos), walletAmount(0)
{
  
}

CardOne::~CardOne()
{
}

void CardOne::ReadCardParametersEdit(Grid* pGrid)
{
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    pOut->PrintMessage("Edit CardOne: Enter the new amount of coins to deduct from landing player:");
    walletAmount = pIn->GetInteger(pOut);

    while (walletAmount <= 0)
    {
        pOut->PrintMessage("Invalid amount! Enter a positive integer value...");
        walletAmount = pIn->GetInteger(pOut);
    }

    pOut->ClearStatusBar();
}

void CardOne::ReadCardParameters(Grid * pGrid)
{
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    pOut->PrintMessage("New CardOne: Enter amount of coins to deduct from landing player:");
    walletAmount = pIn->GetInteger(pOut);

    while (walletAmount <= 0)
    {
        pOut->PrintMessage("Invalid amount! Enter a positive integer value...");
        walletAmount = pIn->GetInteger(pOut);
    }

    pOut->ClearStatusBar();
}

void CardOne::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 1. Click to continue ...");
    int currentWallet = pPlayer->GetWallet();
    if (pPlayer->GetWallet() < walletAmount)
    {
        pPlayer->SetWallet(0);
        pGrid->PrintErrorMessage("Card 1 executed: Deducted " + to_string(currentWallet) + " only coins from your wallet bec you dont have " + to_string(walletAmount) + "...Presss anywhere to continue:");
    }
    else
    {
     pPlayer->SetWallet(currentWallet - walletAmount);
     pGrid->PrintErrorMessage("Card 1 executed: Deducted " + to_string(walletAmount) + " coins from your wallet...Presss anywhere to continue:");
    }
   
}

void CardOne::Save(ofstream & OutFile)
{
    OutFile << "1" << " " << position.GetCellNum()<< " " << walletAmount << endl;
    
}
void CardOne::Load(ifstream & InFile)
{
    InFile >> walletAmount;
}

void CardOne::Draw(Output* pOut) const {
    pOut->DrawCardNumber(position, 1);
}