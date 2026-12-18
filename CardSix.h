#pragma once
#include "Card.h"
class CardSix :public Card {
    int stepcount; // Amount of steps to move backward

public:
    CardSix(const CellPosition& pos);
    virtual ~CardSix();

    virtual void ReadCardParametersEdit(Grid* pGrid) override;
    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual void Draw(Output* pOut) const override;
    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
};