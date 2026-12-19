#include "Elevator.h"
#include "Player.h"
#include <cstdlib>
#include "Cell.h" 
#include <time.h>
#include<string>


Elevator::Elevator(const CellPosition& elevatorPos):GameObject(elevatorPos)
{
    targetElevatorsCells = new Cell* [4];
    actualNumofConnectedElevators = 0;
    gameObjectCell = NULL;
    groupNo = 0;
    loadedCount = 0;
} 

Elevator::~Elevator()
{
    delete[] targetElevatorsCells;
}

void Elevator::Draw(Output* pOut) const
{
    pOut->DrawElevator(gameObjectCell->GetCellPosition());
}
//Done by mark
void Elevator::AddTargetElevatorCell(Cell* c)
{
    if (c == NULL || c == gameObjectCell || actualNumofConnectedElevators >= 4)  //ya3ni lw 3ayz azwd elevator wana khalas already 3nde el max el hwa 4 aw an ana msh ha add my own cell
        return;
    for (int i = 0; i < actualNumofConnectedElevators; i++)  //ya3ni lw aslun el ha3mlo add dh wa7ed mtkrr aw 3mltlo add abl keda
    {
        if (targetElevatorsCells[i] == c)
            return;
    }
    targetElevatorsCells[actualNumofConnectedElevators] = c; 
    actualNumofConnectedElevators++;
}

//TODO for Each elevator in the target elevators add the other Connected Elevators to the target elevator cells
void Elevator::formElevatorsGroup()
{
    for (int i = 0; i < actualNumofConnectedElevators; i++)
    {
        Elevator* m = targetElevatorsCells[i]->HasElevator();
        m->AddTargetElevatorCell(gameObjectCell);
        for (int j = 0; j < actualNumofConnectedElevators; j++)
        {
            if (j != i)
                m->AddTargetElevatorCell(targetElevatorsCells[j]);
        }

    }
}



///Done by mark
void Elevator::Apply(Grid* pGrid, Player* pPlayer)
{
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
    int targetelevnum = targetElevatorsCells[elevnum]->GetCellPosition().GetCellNumFromPosition((targetElevatorsCells[elevnum]->GetCellPosition()));
        int sourceelevnum = pPlayer->GetCell()->GetCellPosition().GetCellNumFromPosition(pPlayer->GetCell()->GetCellPosition());
        if (targetelevnum < sourceelevnum)// means if the target is under the source
        {
            Output* pOut = pGrid->GetOutput();
            if (pPlayer->GetWallet() >= 20)
            {
                pOut->PrintMessage("You are going to go down,You can pay 20 pound and still at your location ,Enter Y if you accept :");
                Input* pIn = pGrid->GetInput();
                string ans = pIn->GetString(pOut);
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

int Elevator::getActualNumofConnectedElevators() const
{
    return actualNumofConnectedElevators;
}

Cell** Elevator::getTargetElevatorsCells() const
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
//load
void Elevator::Load(ifstream& InFile)
{
    return;
}
//load-Done LOJY
void Elevator::Load(ifstream& InFile)
{
    InFile >> loadedCount;
    for (int i = 0; i < loadedCount; i++)
        InFile >> loadedTargets[i];
}

void Elevator::ConnectTargets(Grid* pGrid)
{
    for (int i = 0; i < loadedCount; i++)
    {
        Cell* pTarget = pGrid->Getcell(CellPosition(loadedTargets[i]);
        AddTargetElevatorCell(pTarget);
    }
}


