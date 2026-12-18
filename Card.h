#pragma once

#include "GameObject.h"
#include "Player.h"
class Player;
// Base Abstract Class for all Program Cards (Card 1 to Card 13)
class Card : public GameObject
{

public:
    Card(const CellPosition & pos);
    virtual ~Card();
    virtual void ReadCardParameters(Grid * pGrid)=0;
    virtual void ReadCardParametersEdit(Grid* pGrid)=0;

};
