#include "ApplicationManager.h"
#include "Grid.h"
#include "AddElevatorAction.h"
#include "AddCardAction.h"
#include "ExitAction.h"
#include "InputDiceValueAction.h"
#include "LoadGridAction.h"
#include "NewGameAction.h"
#include "RollDiceAction.h"
#include "SaveGridAction.h"
#include "ToPlayModeAction.h"
#include "ToDesignModeAction.h"
#include "Action.h"
#include"DeleteGameObj.h"
#include "EditCardAction.h"

ApplicationManager::ApplicationManager()
{
    pOut = new Output();
    pIn = pOut->CreateInput();
    pGrid = new Grid(pIn, pOut);
}

ApplicationManager::~ApplicationManager()
{
    delete pGrid;
}

Input* ApplicationManager::GetInput() const
{
    return pIn;
}
Output* ApplicationManager::GetOutput() const
{
    return pOut;
}

Grid* ApplicationManager::GetGrid() const
{
    return pGrid;
}

void ApplicationManager::UpdateInterface() const
{
    pGrid->UpdateInterface();
}

ActionType ApplicationManager::GetUserAction() const
{
    return pIn->GetUserAction();
}

void ApplicationManager::ExecuteAction(ActionType ActType)
{
    Action* pAct = NULL;

    //Done by all
    switch (ActType)
    {
    case ADD_ELEVATOR:
        pAct = new AddElevatorAction(this);
        break;

    case ADD_CARD:
        pAct = new AddCardAction(this);
        break;
    case TO_PLAY_MODE:
        pAct = new ToPlayModeAction(this);
        break;

    case TO_DESIGN_MODE:
        pAct = new ToDesignModeAction(this);
        break;

    case DELETE_CARD:
        pAct = new DeleteGameObj(this);
        break;
         
    case SAVE_GRID:
        pAct = new SaveGridAction(this);
         break;
    case LOAD_GRID:
        pAct = new LoadGridAction(this);
        break;

    case  EXIT_playmode:
        break;
   
    case  ROLL_DICE:
        pAct = new RollDiceAction(this);
        break;

    case New_game:
        pAct = new NewGameAction(this);
        break;
    case Edit_Card:
        pAct = new EditCardAction(this);
        break;
          
    case  Input_Dice_value:
        pAct = new InputDiceValueAction(this);
        break;

    case EXIT:
        break;

    case STATUS:
        return;
    }

    if (pAct != NULL)
    {
        pAct->Execute();
        delete pAct;
        pAct = NULL;
    }
}
