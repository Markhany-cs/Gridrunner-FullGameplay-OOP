#include "ApplicationManager.h"
#include "Grid.h"

// Actions Includes
#include "AddElevatorAction.h"
#include "AddCardAction.h"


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
        pOut->CreatePlayModeToolBar();
        pGrid->SetClipboard(NULL);
        break;

    case TO_DESIGN_MODE:
        pOut->CreateDesignModeToolBar();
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
