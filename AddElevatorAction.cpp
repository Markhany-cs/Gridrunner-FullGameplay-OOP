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

void AddElevatorAction::CancelAction() {
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();
    pOut->PrintMessage("You have cancelled the action");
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
        pIn->GetPointClicked(x, y);
        if (pIn->IsCancel(x, y))
        {
            CancelAction();
            return false;
        }
        CellPosition p(x, y);
        pos = p;
    
        //General Validation
        if (!pos.IsValidCell())
        {
            pGrid->PrintErrorMessage("Error: Elevator cannot be placed out of the grid! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
            continue;
        }

        //Validation of target the same start cell
       if (isTargetCellElevator)
         {
           if (startPos.GetCellNum() == pos.GetCellNum())
           {
               pGrid->PrintErrorMessage("this cell is the source elevator, please select a valid cell...: ");
               continue;
           }
            
         }
        //Check if it contains another GameObject
        if (pGrid->Getcell(pos)->HasElevator()!=NULL || pGrid->Getcell(pos)->HasCard()!=NULL)
        {
            pGrid->PrintErrorMessage("this cell contain another GameObject, please select a valid cell : ");
            continue;
        }
         if(pos.GetCellNum() < 12 || pos.GetCellNum() > 88)
        {
             pGrid->PrintErrorMessage("You can't put elevator here, please select a valid cell from cell no 12 to 88: ");
            continue;
        }
        // Validate Row Restriction Rule: Source Cell cannot be on Row 1 (Cells 1-11) or Row 9 (Cells 89-99)
        // Vertical cell index vCell is 0-indexed (Row 0 is top / Row 8 is bottom)
      
        valid = true;
       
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
    CellPosition pos;
    getValidCell(pos,false);
    startPos = pos;
    if (!getValidCell(startPos, 0))
    {
        cancelled = true;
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
    bool valid = false;
    while (!valid)
    {
        actualNumberOftargetPositions = numTargets;
        valid = true;
    }
  
    // 3. Read a correct target cell position for each elevator
    for (int i = 0; i < numTargets; ++i)
    {
        pOut->PrintMessage("Click on Target Exit Elevator #" + to_string(i + 1) + "...");
        CellPosition targetPos;
        if (!getValidCell(targetPos, true))
        {
            cancelled = true;
            return;
        }
        targetPositions[i] = targetPos;
    }

    pOut->ClearStatusBar();
}


// Execute the action
void AddElevatorAction::Execute() 
{
    // 1. Read parameters first
    ReadActionParameters();
    if (cancelled) return;

    // 2. Create Source Elevator object and Target Elevator objects with parameters read
    Elevator* pSourceElevator = new Elevator(startPos);
    Elevator ** pTargetElevators= new Elevator*[4];
    for (int i = 0; i < actualNumberOftargetPositions; i++)
    {
        pTargetElevators[i] = new Elevator(targetPositions[i]);
    }

    
    //3. Add them to cells in grid and assign them to the Source Elevator
    Grid* pGrid = pManager->GetGrid();
    pGrid->AddObjectToCell(pSourceElevator);

    for (int i = 0; i < actualNumberOftargetPositions; i++)
    {
        Cell* TargetCell= pGrid->AddObjectToCell(pTargetElevators[i]);
        pSourceElevator->AddTargetElevatorCell(TargetCell);
    }
    //4.Form the elevator group
    pSourceElevator->formElevatorsGroup();
  
}
