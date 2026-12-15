#include "savegridaction.h"
#include "ApplicationManager.h"
#include "Grid.h"
#include "Input.h"
#include "Output.h"
#include <fstream>

savegridaction::savegridaction(ApplicationManager* pApp) : Action(pApp) {}

void savegridaction::ReadActionParameters()
{
    Grid* pGrid = pManager->GetGrid();

    Input* pInput = pGrid->GetInput();
    Output* pOutput = pGrid->GetOutput();

    pOutput->PrintMessage("Enter file name:");

    filename = pInput->GetString(pOutput); // eluser haydahkalo
}

void savegridaction::Execute()
{
    ReadActionParameters();

    Grid* pGrid = pManager->GetGrid();
    Output* pOutput = pGrid->GetOutput();
    if (filename == "") // aashan mayedesh null
    {
        pGrid->PrintErrorMessage("invalid name");
        return;
    }
    ofstream OutFile(filename); // aashan law elfile name mostakhdam hayemsah eladem wyhot da badalo
    if (!OutFile.is_open())
    {
        pGrid->PrintErrorMessage(" cannot open file ");
        return;
    }
    OutFile << pGrid->CountCards() << endl; //hayakhod aadad elcards
    pGrid->SaveAll(OutFile); // loop btaady aala kol cell w tsave
    OutFile.close(); // afel elfile
    pOutput->PrintMessage("grid saved successfully");
}

savegridaction::~savegridaction() {}
