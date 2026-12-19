#include "Action.h"
#include "Grid.h"
#include "Input.h"
#include "Output.h"
Action::Action(ApplicationManager* pApp) : pManager(pApp),cancelled(false)
{
	// The constructor initializes the ApplicationManager pointer data member
}

void Action::CancelAction()
{
	cancelled = true;
	pManager->GetOutput()->PrintMessage("You have cancelled the action");
}

Action::~Action()
{
}

