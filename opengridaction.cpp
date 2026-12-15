#include "opengridaction.h"
#include "ApplicationManager.h"
#include "Grid.h"
#include "Input.h"
#include "Output.h"
#include "Card_LDR.h"
#include "Card_SNK.h"
#include "Card_CEL.h"
#include "Card_KNG.h"
#include "Card_QUN.h"
#include "Card_ROK.h"
#include "Card_NYT.h"
#include "Card_CRD.h"
#include "Card_MOV.h"
#include "Card_DIC.h"
#include "Card_BNS.h"
#include<fstream>
opengridaction::opengridaction(ApplicationManager* pApp) :Action(pApp) {};
void opengridaction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();
	pOutput->PrintMessage("Enter file name: ");
	filename = pInput->GetString(pOutput); // zay elsave bezabt
}
void opengridaction::Execute()
{
	ReadActionParameters();
	Grid* pGrid = pManager->GetGrid();
	Output* pOutput = pGrid->GetOutput();
	ifstream InFile(filename); // open file
	if (!InFile.is_open())
	{
		pGrid->PrintErrorMessage(" cannot open file ");
		return;
	}
	pGrid->cleargrid();
	int count; // aadad elkrout
	InFile >> count; // zay elcin bs mn elfile badal elkeyboard
	string code;
	InFile >> code; // recieve elcode 
	while (!InFile.eof()) //eof function returns true if the end of file has been read
	{
		Card* pCard = NULL;
		if (code == "LDR") { pCard = new Card_LDR(CellPosition()); }
		else if (code == "SNK") { pCard = new Card_SNK(CellPosition()); }
		else if (code == "CEL") { pCard = new Card_CEL(CellPosition()); }
		else if (code == "KNG") { pCard = new Card_KNG(CellPosition()); }
		else if (code == "QUN") { pCard = new Card_QUN(CellPosition()); }
		else if (code == "ROK") { pCard = new Card_ROK(CellPosition()); }
		else if (code == "NYT") { pCard = new Card_NYT(CellPosition()); }
		else if (code == "CRD") { pCard = new Card_CRD(CellPosition()); }
		else if (code == "MOV") { pCard = new Card_MOV(CellPosition()); }
		else if (code == "DIC") { pCard = new Card_DIC(CellPosition()); }
		else if (code == "BNS") { pCard = new Card_BNS(CellPosition()); }
		if (pCard != NULL)
		{
			pCard->Load(InFile); // elcard byakhod eldata btaato we by set elposition bta3o
			if (!pGrid->AddCardToCell(pCard)) { delete pCard; }
		}
		InFile >> code; // code bta3 elnext card
	}

	InFile.close();
	pOutput->PrintMessage(" grid opened ");
}
opengridaction::~opengridaction() {};