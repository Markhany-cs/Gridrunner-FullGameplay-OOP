#pragma once
#include "Card.h"
class CardFour :public Card {
public:
	CardFour(const CellPosition& pos);
	virtual ~CardFour();
	virtual void ReadCardParameters(Grid* pGrid);
	virtual void ReadCardParametersEdit(Grid* pGrid);
	virtual void Apply(Grid* pGrid, Player* pPlayer) override;
	virtual void Draw(Output* pOut) const override;
	virtual void Save(ofstream& OutFile) override;
	virtual void Load(ifstream& InFile) override;
};