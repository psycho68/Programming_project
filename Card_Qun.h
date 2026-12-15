#pragma once
#pragma once
#include "ChessCard.h"
class Card_QUN: public ChessCard
{
public:
	Card_QUN(const CellPosition& pos);
	virtual bool inrange(const CellPosition& cellPos) const;
	virtual void ApplyOnPlayer(Grid* pGrid, Player* pPlayer);
	virtual void Apply(Grid* pGrid, Player* pPlayer);
	virtual Card* Copy() const;
	virtual ~Card_QUN(); 
};

