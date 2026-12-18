#include "ToPlayModeAction.h"
#include"Action.h"
#include"ApplicationManager.h"
#include"Grid.h"
#include"Output.h"
ToPlayModeAction::ToPlayModeAction(ApplicationManager*pApp):Action(pApp){}
void ToPlayModeAction::ReadActionParameters(){}
void ToPlayModeAction::Execute() {
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	pOut->CreatePlayModeToolBar();
}
ToPlayModeAction::~ToPlayModeAction()
{
}
