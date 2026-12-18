#include "Elevator.h"
#include "Player.h"
#include <cstdlib>
#include <time.h>
#include<string>
Elevator::Elevator(const CellPosition& elevatorPos):GameObject(elevatorPos)
{
    targetElevatorsCells = new Cell* [4];
    actualNumofConnectedElevators = 0;
    gameObjectCell = NULL;
    groupNo = 0;
} 

Elevator::~Elevator()
{
}

void Elevator::Draw(Output* pOut) const
{
    pOut->DrawElevator(gameObjectCell->GetCellPosition());
}
void Elevator::AddTargetElevatorCell(Cell* c)
{
    if (actualNumofConnectedElevators < 4 && c!=NULL)
    {
        targetElevatorsCells[actualNumofConnectedElevators - 1] = c;
        actualNumofConnectedElevators++;
    }
    else
    {
        return;
    }
}

//TODO for Each elevator in the target elevators add the other Connected Elevators to the target elevator cells
void Elevator::formElevatorsGroup()
{
    int j = 0;
    if()
        
    

}

void Elevator::Apply(Grid* pGrid, Player* pPlayer)
{
    ///Done by mark

    // 1- Print a message "You have reached a Elevator. Click to continue ..." and wait mouse click
    Output* pOut = pGrid->GetOutput();
    pOut->PrintMessage("You have reached a Elevator. Click to continue ...");
    Input* pIn = pGrid->GetInput();
    CellPosition pos;
    pos=pIn->GetCellClicked();

    // 2- Apply the Elevator's effect by moving the player to the exit elevator Cell Position
  
    //  --> Randomly pick one connected exit elevator
     srand((int)time(NULL)); // time is for different seed each run
    int elevnum = 0 + rand() % (actualNumofConnectedElevators); // from 1 to actual number of connected


    //  --> Apply Downward Bypass Fee Rule (20 coins) if the player has coins >= 20, if he refuses
    int targetelevnum = targetElevatorsCells[elevnum]->GetCellPosition().GetCellNumFromPosition((targetElevatorsCells[elevnum]->GetCellPosition());
        int sourceelevnum = pPlayer->GetCell()->GetCellPosition().GetCellNumFromPosition(pPlayer->GetCell()->GetCellPosition());
        if (targetelevnum < sourceelevnum)// means if the target is under the source
        {
            Output* pOut = pGrid->GetOutput();
            if (pPlayer->GetWallet() >= 20)
            {
                pOut->PrintMessage("You are going to go down,You can pay 20 pound and still at your location ,Enter Y if you accept :");
                Input* pIn = pGrid->GetInput();
                string ans = pIn->GetSrting(pOut);
                if (ans == "Y")
                {
                    pPlayer->SetWallet(pPlayer->GetWallet() - 20);
                }
                else //if he dont want to go down
                {
                    pOut->PrintMessage("You are going to go down because you refused to pay...");
                    pGrid->UpdatePlayerCell(pPlayer, targetElevatorsCells[elevnum]->GetCellPosition());

                }
            }
            //      to apply the rule or he does not have enough coins, move him to the downward exit elevator.
            //  --> Apply the actual Mmvement to the chosen exit elevator cell grid.
  
            else
            {
                pOut->PrintMessage("You are going to go down because you dont have enough money...");
                pGrid->UpdatePlayerCell(pPlayer, targetElevatorsCells[elevnum]->GetCellPosition());
            }
        }
        else //if the target elevator is up
        {
            pOut->PrintMessage("You are going up...");
            pGrid->UpdatePlayerCell(pPlayer, targetElevatorsCells[elevnum]->GetCellPosition());
        }
}
void Elevator::Save(ofstream& OutFile)
{
    OutFile << position.GetCellNum() << " " << actualNumofConnectedElevators;
    for (int i = 0; i < actualNumofConnectedElevators; i++)
        OutFile << " " << targetElevatorsCells[i]->GetCellPosition().GetCellNum();
    OutFile << endl;
}
int Elevator::getActualNumofConnectedElevators() const
{
    return actualNumofConnectedElevators;
}

const Cell** Elevator::getTargetElevatorsCells() const
{
    return targetElevatorsCells;
}


void Elevator::Save(ofstream& OutFile)
{
    OutFile << position.GetCellNum() << " " << actualNumofConnectedElevators;
    for (int i = 0; i < actualNumofConnectedElevators; i++)
        OutFile << " " << targetElevatorsCells[i]->GetCellPosition().GetCellNum();
    OutFile << endl;
}