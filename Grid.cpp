#include "Grid.h"
#include "Cell.h"
#include "GameObject.h"
#include "Elevator.h"
#include "Card.h"
#include "Player.h"

Grid::Grid(Input * pIn, Output * pOut) : pIn(pIn), pOut(pOut), currPlayerNumber(0), Clipboard(NULL), endGame(false)
{
    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            CellList[i][j] = new Cell(i, j);
        }
    }

    for (int i = 0; i < MaxPlayerCount; i++)
    {
        PlayerList[i] = new Player(CellList[NumVerticalCells - 1][0], i);
        PlayerList[i]->Draw(pOut);
    }
}
void Grid::CheckEndGame()
{
    // The game only ends once the round is finished
    if (currPlayerNumber != 0)
        return;

    int bestWallet = -1;
    int winnersCount = 0;
    int at99Count = 0;
    string winners = "";

    for (int i = 0; i < MaxPlayerCount; i++)
    {
        if (PlayerList[i]->GetCell()->GetCellPosition().GetCellNum() != 99)
            continue;

        at99Count++;
        int w = PlayerList[i]->GetWallet();

        if (w > bestWallet)             // new best wallet -> new leader
        {
            bestWallet = w;
            winners = "P" + to_string(i);
            winnersCount = 1;
        }
        else if (w == bestWallet)       // same wallet -> tie
        {
            winners += " & P" + to_string(i);
            winnersCount++;
        }
    }

    if (at99Count == 0)
        return;                         // nobody reached 99 yet

    endGame = true;

    if (at99Count == 1)
    {
        PrintErrorMessage("Game over! " + winners + " reached cell 99 and wins. Click to continue ...");
    }
    else if (winnersCount == 1)
    {
        PrintErrorMessage("Game over! " + to_string(at99Count) + " players reached cell 99. "
            + winners + " wins with the highest wallet (" + to_string(bestWallet) + "). Click to continue ...");
    }
    else
    {
        PrintErrorMessage("Game over! It's a tie between " + winners
            + " with " + to_string(bestWallet) + " coins each. Click to continue ...");
    }
}
Grid::~Grid()
{
    delete pIn;
    delete pOut;

    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            delete CellList[i][j];
        }
    }

    for (int i = 0; i < MaxPlayerCount; i++)
    {
        delete PlayerList[i];
    }
}
Cell* Grid::Getcell(const CellPosition& p) {
    Cell* c;
    c = CellList[p.VCell()][p.HCell()];
    return c;
}

Cell* Grid::AddObjectToCell(GameObject * pNewObject)
{
  
    CellPosition pos;
    pos = pNewObject->GetPosition();
    CellList[pos.VCell()][pos.HCell()]->SetGameObject(pNewObject);
    pNewObject->SetCell(CellList[pos.VCell()][pos.HCell()]);
    return CellList[pos.VCell()][pos.HCell()];
}

void Grid::RemoveObjectFromCell(const CellPosition & pos)
{
    if (pos.IsValidCell())
    {
        CellList[pos.VCell()][pos.HCell()]->SetGameObject(NULL);
        CellList[pos.VCell()][pos.HCell()]->DrawCellOrCard(pOut);
    }
    
}

void Grid::DeleteObjFromCell(const CellPosition& pos)
{
    if (pos.IsValidCell())
        CellList[pos.VCell()][pos.HCell()]->DeleteGameObject();
}

void Grid::UpdatePlayerCell(Player * player, const CellPosition & newPosition)
{
    Cell* oldCell = player->GetCell();
    player->ClearDrawing(pOut);

    for (int i = 0; i < MaxPlayerCount; i++)
    {
        if (PlayerList[i] != player && PlayerList[i]->GetCell() == oldCell)
            PlayerList[i]->Draw(pOut);
    }


    player->SetCell(CellList[newPosition.VCell()][newPosition.HCell()]);
    player->Draw(pOut);
}

Input* Grid::GetInput() const { return pIn; }
Output* Grid::GetOutput() const { return pOut; }

void Grid::SetClipboard(Card * card) { Clipboard = card; }
Card* Grid::GetClipboard() const { return Clipboard; }

void Grid::SetEndGame(bool endGame) { this->endGame = endGame; }
bool Grid::GetEndGame() const { return endGame; }

void Grid::AdvanceCurrentPlayer()
{
    currPlayerNumber = (currPlayerNumber + 1) % MaxPlayerCount;
}

Player* Grid::GetCurrentPlayer() const
{
    return PlayerList[currPlayerNumber];
}


void Grid::ResetAllPlayers()
{
    for (int i = 0; i < MaxPlayerCount; i++)

    {
        PlayerList[i]->ClearDrawing(pOut);
        PlayerList[i]->SetCell(CellList[NumVerticalCells - 1][0]);
        PlayerList[i]->Draw(pOut);

        PlayerList[i]->Reset();
    }
  
    currPlayerNumber = 0;
    endGame = false;
}

void Grid::SaveAll(ofstream & OutFile, ObjectType ObT)
{
     for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
            switch (ObT)
            {
            case Elevator_Type:
            {
                Elevator* pObj = dynamic_cast<Elevator*>(CellList[i][j]->GetGameObject());
                if (pObj)
                {
                    pObj->Save(OutFile);
                }
                break;
            }
            case Card_Type:
            {
                Card* pObj = dynamic_cast<Card*>(CellList[i][j]->GetGameObject());
                if (pObj)
                {
                    pObj->Save(OutFile);
                }
                break;
            }
            default:
                break;
            }
        }
    }


int Grid::CountObjects(ObjectType ObT) const
{
    int count = 0;
    GameObject* pObj = NULL;
    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            if (ObT == Elevator_Type)
                pObj = CellList[i][j]->HasElevator();
            else
                pObj = CellList[i][j]->HasCard();

            if (pObj != NULL)
                count++;
        }
    }
    return count;

}

void Grid::ClearGrid()
{
    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            GameObject* pObj = CellList[i][j]->GetGameObject();
            if (pObj != NULL)
            {
       
                if (dynamic_cast<Card*>(pObj) || dynamic_cast<Elevator*>(pObj))
                {
                    CellList[i][j]->SetGameObject(NULL);
                  
                }
            }
        }
        
    }
}

Elevator* Grid::GetNextElevator(const CellPosition & position)
{
    int startH = position.HCell();
    for (int i = position.VCell(); i >= 0; i--)
    {
        for (int j = startH; j < NumHorizontalCells; j++)
        {
            GameObject* pObj = CellList[i][j]->GetGameObject();
            Elevator* pElevator = dynamic_cast<Elevator*>(pObj);
            if (pElevator) return pElevator;
        }
        startH = 0;
    }
    return NULL;
}

void Grid::ConnectAllElevators()
{
        for (int i = NumVerticalCells - 1; i >= 0; i--)
        {
            for (int j = 0; j < NumHorizontalCells; j++)
            {
                Elevator* pElev = CellList[i][j]->HasElevator();
                if (pElev != NULL)
                    pElev->ConnectTargets(this);
            }
        }
    }



void Grid::UpdateInterface() const
{
    if (UI.InterfaceMode == MODE_DESIGN)
    {
        for (int i = NumVerticalCells - 1; i >= 0; i--)
        {
            for (int j = 0; j < NumHorizontalCells; j++)
            {
                CellList[i][j]->DrawCellOrCard(pOut);
            }
        }

        for (int i = NumVerticalCells - 1; i >= 0; i--)
        {
            for (int j = 0; j < NumHorizontalCells; j++)
            {
                CellList[i][j]->DrawElevator(pOut);
            }
        }

        for (int i = 0; i < MaxPlayerCount; i++)
        {
            PlayerList[i]->Draw(pOut);
        }
    }
    else
    {
        string playersInfo = "";
        for (int i = 0; i < MaxPlayerCount; i++)
        {
            PlayerList[i]->AppendPlayerInfo(playersInfo);
            if (i < MaxPlayerCount - 1) playersInfo += ", ";
        }
        playersInfo += " | Turn = P" + to_string(currPlayerNumber);
        pOut->PrintPlayersInfo(playersInfo);
    }
}

void Grid::PrintErrorMessage(string msg)
{
    pOut->PrintMessage(msg);
    int x, y;
    pIn->GetPointClicked(x, y);
    pOut->ClearStatusBar();
}
