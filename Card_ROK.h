#pragma once
#include "ChessCard.h"
class Card_ROK : public ChessCard
{
public:
	Card_ROK(const CellPosition& pos);

	virtual bool inrange(const CellPosition& cellPos) const; 
	virtual void Apply(Grid* pGrid, Player* pPlayer);
	virtual Card* Copy() const;
	virtual ~Card_ROK();
};

