#include "AddElevatorAction.h"

#include "Input.h"
#include "Output.h"
#include "Elevator.h"
#include "Grid.h"

AddElevatorAction::AddElevatorAction(ApplicationManager *pApp) : Action(pApp)
{
    // Initializes the pManager pointer of Action via base class constructor
    actualNumberOftargetPositions = 0;
    cancelled = false;
}

AddElevatorAction::~AddElevatorAction()
{
}

//Done by mark
bool AddElevatorAction::getValidCell(CellPosition& pos,bool isTargetCellElevator)
{
    // Get pointers to Input / Output interfaces from Grid
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();
    Input* pIn = pGrid->GetInput();

   
 
    bool valid = false;
    while (!valid)
    {

        int x = -1; int y = -1;
        pIn->GetPointClicked(x, y); //to check if the user press the cnacel icon,,,x and y are sent by refrence
        if (pIn->IsCancel(x, y))
        {
            CancelAction();
            return false;
        }
        CellPosition p(x, y);
        pos = p;
        //General Validation
        if (!pos.IsValidCell()) //if the postion is not valid
        {
            pGrid->PrintErrorMessage("Error: Elevator cannot be placed out of the grid! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
        }

       //Validation of target the same start cell
       else if (isTargetCellElevator)  
         {  
           if (startPos.GetCellNum() == pos.GetCellNum())//if the selected pos of the target elevator is the source elevator cell.
           {
               pGrid->PrintErrorMessage("this cell is the source elevator, please select a valid cell...: ");
           }
            
         }
        //Check if it contains another GameObject
        else if (pGrid->Getcell(pos)->HasElevator()!=NULL || pGrid->Getcell(pos)->HasCard()!=NULL)
        {
            pGrid->PrintErrorMessage("this cell contain another GameObject, please select a valid cell : ");
            
        }
        //check if the postion is in the first or last row which is forbidden
        else if(pos.GetCellNum() < 12 || pos.GetCellNum() > 88)
        {
            pGrid->PrintErrorMessage("You can't put elevator here, please select a valid cell from cell no 12 to 88: ");
        }
        else //lw el mkan monasb
        {
            valid = true;
            return true;
        }
    }
    return true;
}
//Done by mark
void AddElevatorAction::ReadActionParameters()

{    // Get pointers to Input / Output interfaces from Grid
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();
    Input* pIn = pGrid->GetInput();
    
    // 1. Read a correct source cell position
    pOut->PrintMessage("New Elevator: Click on its Source Cell...");
    if (!getValidCell(startPos, false)) //if the postion is wrong for a source elevator
    { 
        return;
    }

    // 2. Read a correct number of connected exit target elevators (1 to 4)
    pOut->PrintMessage("Enter number of connected target exit elevators (1 to 4):");
    int numTargets = 0;
    numTargets= pIn->GetInteger(pOut);
    while (numTargets < 1 || numTargets>4)
    {
        pOut->PrintMessage("Please Enter vaid number from 1 to 4 :");
        numTargets = pIn->GetInteger(pOut);
    }
    actualNumberOftargetPositions = numTargets;
  
  
    // 3. Read a correct target cell position for each elevator
    for (int i = 0; i < numTargets; ++i)
    {
        pOut->PrintMessage("Click on Target Exit Elevator #" + to_string(i + 1) + "...");
        CellPosition targetPos;
        getValidCell(targetPos,false);
        targetPositions[i]=targetPos;
    }

    pOut->ClearStatusBar();
}

// Execute the action
void AddElevatorAction::Execute() 
{
    // 1. Read parameters first
    ReadActionParameters();
    if (cancelled) return; //if the action is canceld dont add any elevators

    // 2. Create Source Elevator object and Target Elevator objects with parameters read
    Elevator* pSourceElevator = new Elevator(startPos);
    Elevator ** pTargetElevators= new Elevator*[4];
    for (int i = 0; i < actualNumberOftargetPositions; i++)
    {
        pTargetElevators[i] = new Elevator(targetPositions[i]);
    }
    //3. Add them to cells in grid and assign them to the Source Elevator
    Grid* pGrid = pManager->GetGrid();
    //first add the source elevator
    pGrid->AddObjectToCell(pSourceElevator);
    //second add the target elevators
    for (int i = 0; i < actualNumberOftargetPositions; i++)
    {
        Cell* TargetCell= pGrid->AddObjectToCell(pTargetElevators[i]);
        pSourceElevator->AddTargetElevatorCell(TargetCell); //to make source know its targets
    }
    //4.Form the elevator group
    pSourceElevator->formElevatorsGroup();
  
}
