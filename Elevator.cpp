#include "Elevator.h"
#include "Player.h"
#include <cstdlib>

Elevator::Elevator(const CellPosition& elevatorPos)
    : GameObject(elevatorPos)
{
    targetElevatorsCells = new Cell* [4];
    actualNumofConnectedElevators = 0;
    gameObjectCell = NULL;
} 

Elevator::~Elevator()
{
}

void Elevator::Draw(Output* pOut) const
{
    pOut->DrawElevator(gameObjectCell->GetCellPosition());
}

//TODO for Each elevator in the target elevators add the other Connected Elevators to the target elevator cells
void Elevator::formElevatorsGroup()
{
    int j = 0;
    
        
    

}

void Elevator::Apply(Grid* pGrid, Player* pPlayer)
{
    ///TODO: Implement this function as mentioned in the guideline steps (numbered below) below
    // Check Elevator Rules in phase 1 Document 
    // 
    // == Here are some guideline steps (numbered below) to implement this function ==

    // 1- Print a message "You have reached a Elevator. Click to continue ..." and wait mouse click

    // 2- Apply the Elevator's effect by moving the player to the exit elevator Cell Position
    //  --> Randomly pick one connected exit elevator
    //  --> Apply Downward Bypass Fee Rule (20 coins) if the player has coins >= 20, if he refuses
    //      to apply the rule or he does not have enough coins, move him to the downward exit elevator.
    //  --> Apply the actual Mmvement to the chosen exit elevator cell grid.
    //
    // Review the "pGrid" functions and decide which function can be used for that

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

//TODO: Complete all other class functions
