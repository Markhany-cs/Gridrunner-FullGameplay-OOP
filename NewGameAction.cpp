#include "NewGameAction.h"
#include"Grid.h"
#include"Output.h"

NewGameAction::NewGameAction(ApplicationManager* App):Action(App)
{
}
void NewGameAction::ReadActionParameters() {

}

void NewGameAction::Execute() {
	Grid* pGrid = pManager->GetGrid();
	pGrid->ResetAllPlayers();
}



NewGameAction::~NewGameAction()
{
}
