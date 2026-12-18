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

    //TODO: Add a case for EACH Action type in the Design mode or Play mode, Do not add the "Cancel" action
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
        //todo-DONE LOJY
        pAct = new DeleteGameObj(this);
        break;
          
    case New_game: //added-lojy
        pAct = new NewGameAction(this);
        break;

    case SAVE_GRID:
        //todo
         break;
    case LOAD_GRID:
        //todo
        break;

    case  EXIT_playmode:
        //todo
        break;
   
    case  ROLL_DICE:
        //todo
        break;

    case New_game:
        //todo
        break;
          
    case  Input_Dice_value:
        //todo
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
