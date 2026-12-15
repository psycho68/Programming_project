#pragma once
#include "ChessCard.h"
class Card_NYT : public ChessCard
	{
		void GiveBonus(Grid* pGrid, Player* pTarget); 

	public:
		Card_NYT(const CellPosition& pos);

		virtual bool inrange(const CellPosition& cellPos) const; 
		virtual void Apply(Grid* pGrid, Player* pPlayer);
		virtual Card* Copy() const;

		virtual ~Card_NYT();
	};


