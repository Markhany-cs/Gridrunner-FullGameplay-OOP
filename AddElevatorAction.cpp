#include "AddElevatorAction.h"

#include "Input.h"
#include "Output.h"
#include "Elevator.h"
#include "Grid.h"

AddElevatorAction::AddElevatorAction(ApplicationManager *pApp) : Action(pApp)
{
    // Initializes the pManager pointer of Action via base class constructor
    actualNumberOftargetPositions = 0;
}

AddElevatorAction::~AddElevatorAction()
{
}

//TODO Complete the function, it gets a valid cell for the source or the target elevator 
void AddElevatorAction::getValidCell(CellPosition& pos,bool isTargetCellElevator)
{
    // Get pointers to Input / Output interfaces from Grid
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();
    Input* pIn = pGrid->GetInput();

    
    bool valid = false;
    while (!valid)
    {

        int x = -1; int y = -1;
        pIn->GetPointClicked(x,y);
        if (pIn->IsCancel(x,y))
        {
            CancelAction();
            return;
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
            // Target Validation: Cannot target itself
            
        }
        // Validate Row Restriction Rule: Source Cell cannot be on Row 1 (Cells 1-11) or Row 9 (Cells 89-99)
        // Vertical cell index vCell is 0-indexed (Row 0 is top / Row 8 is bottom)
       

        // Validate Cell Restriction Rule: : Cell cannot be Start Cell (1) or End Cell (99)
       

        //Check if it contains another GameObject
       
        valid = true;
    }
}
//TODO complete the function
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

    // 2. Read a correct number of connected exit target elevators (1 to 4)
    pOut->PrintMessage("Enter number of connected target exit elevators (1 to 4):");
    int numTargets = 0;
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
        getValidCell(targetPos,true);
        targetPositions[i]=targetPos;
    }

    // Clear status bar after reading inputs
    pOut->ClearStatusBar();
}

// Execute the action
void AddElevatorAction::Execute() 
{
    // 1. Read parameters first
    ReadActionParameters();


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
