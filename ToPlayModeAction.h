#pragma once
#include"Action.h"
class ToPlayModeAction :public Action {

	ToPlayModeAction(ApplicationManager* pApp);
	virtual void ReadActionParameters();
	virtual void Execute();
	virtual ~ToPlayModeAction();
};