#pragma once

#include "ChessCard.h"
class Card_KNG : public ChessCard
{
public:
	Card_KNG(const CellPosition& pos);
	virtual bool inrange(const CellPosition & cellPos) const;
	virtual void ApplyOnPlayer(Grid* pGrid, Player* pPlayer); 
	virtual void Apply(Grid* pGrid, Player* pPlayer);
	virtual bool CanBeAdded(Grid* pGrid); 
	virtual Card* Copy() const;
	virtual ~Card_KNG(); 
};