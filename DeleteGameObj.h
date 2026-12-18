#pragma once
#include <iostream>
using namespace std;
#include "Action.h"
#include "CellPosition.h"
class DeleteGameObj :
    public Action
{
    CellPosition cellpos;
public:
    DeleteGameObj(ApplicationManager* pApp);
    virtual void ReadActionParameters();
    virtual void Execute();
    virtual~DeleteGameObj();

};

