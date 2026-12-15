#include "Card_BNS.h"

Card_BNS::Card_BNS(const CellPosition& pos) : NormalCard(pos)
{
	cardCode = "BNS";
	bonusType = "lives";
	amount = 0;
}

Card_BNS::~Card_BNS()
{
}

void Card_BNS::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	pOutput->PrintMessage("New Card_BNS: Enter the bonus type (lives / health) ...");
	bonusType = pInput->GetString(pOutput);

	while (bonusType != "lives" && bonusType != "health")
	{
		pOutput->PrintMessage("Wrong type. Type lives or health ...");
		bonusType = pInput->GetString(pOutput);
	}

	int maxAmount = 3;
	if (bonusType == "health")
		maxAmount = 100;

	pOutput->PrintMessage("New Card_BNS: Enter the amount (0 to " + to_string(maxAmount) + ") ...");
	amount = pInput->GetInteger(pOutput);

	while (amount < 0 || amount > maxAmount)
	{
		pOutput->PrintMessage("The amount must be from 0 to " + to_string(maxAmount) + ". Enter it again ...");
		amount = pInput->GetInteger(pOutput);
	}

	pOutput->ClearStatusBar();
}

void Card_BNS::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", " + bonusType + "=" + to_string(amount) + ">. Click to continue ...");

	if (bonusType == "lives")
	{
		int newLives = pPlayer->GetLives() + amount;
		if (newLives > 3) // lives never go above 3
			newLives = 3;
		pPlayer->SetLives(newLives); // health stays the same
	}
	else
	{
		int newHealth = pPlayer->GetHealth() + amount;
		if (newHealth > 100) // health never goes above 100
			newHealth = 100;
		pPlayer->SetHealth(newHealth);
	}
}

Card* Card_BNS::Copy() const
{
	Card_BNS* pCopy = new Card_BNS(position);
	pCopy->bonusType = bonusType;
	pCopy->amount = amount;
	return pCopy;
}

void Card_BNS::Save(ofstream& OutFile)
{
	OutFile << cardCode << " " << position.GetCellNum() << " " << bonusType << " " << amount << endl;
}

void Card_BNS::Load(ifstream& InFile)
{
	InFile >> bonusType >> amount;
}