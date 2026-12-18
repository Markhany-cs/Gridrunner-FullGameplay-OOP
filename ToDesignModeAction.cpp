#include "ToDesignModeAction.h"
#include"Action.h"
#include"Grid.h"
#include"Output.h"
ToDesignModeAction::ToDesignModeAction(ApplicationManager* pApp):Action(pApp)
{
}
void ToDesignModeAction::ReadActionParameters(){}
void ToDesignModeAction::Execute() {
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	pOut->CreateDesignModeToolBar();
}

ToDesignModeAction::~ToDesignModeAction()
{
}
