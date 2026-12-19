#pragma once


#include "GameObject.h"

// Concrete GameObject representing dynamic multi-node Elevators
class Elevator : public GameObject
{
    Cell** targetElevatorsCells; // Connected target elevator cells (1 to 4)
    int actualNumofConnectedElevators;
    int groupNo;
    int loadedCount;
    int loadedTargets[4];

public:
    Elevator(const CellPosition& elevatorPos);
    virtual ~Elevator();

    void AddTargetElevatorCell(Cell* c);

    Cell** getTargetElevatorsCells() const;
    int getActualNumofConnectedElevators() const;


    virtual void Draw(Output* pOut) const override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;

    virtual void Save(ofstream & OutFile) override;
    virtual void Load(ifstream & InFile) override;

    
    void formElevatorsGroup();//Update all other elevators in the targetElevatorsCells to have the other elevators cells

    void ConnectTargets(Grid*pGrid);


};
