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
    if (currPlayerNumber != 0) //el game msh hatkhls 8er lw el turn 3la el p0 yaani el round khelst
        return;

    int winnerwallet = -1;
    int winnersCount = 0;
    int atlastcell = 0;
    string winners = "";
    //1]get the number of the winners and the massege to print
    for (int i = 0; i < MaxPlayerCount; i++)
    {
        if (PlayerList[i]->GetCell()->GetCellPosition().GetCellNum() != 99) //yaani lw el player dh mwslsh akhr cell
        {
            continue;
        }

        atlastcell++;
        int w = PlayerList[i]->GetWallet();

        if (w > winnerwallet)             // new best wallet-->this player is the new leader 
        {
            winnerwallet = w;
            winners = "P" + to_string(i);
            winnersCount = 1;
        }
        else if (w == winnerwallet)       // 2 players has the same wallet-->tie
        {
            winners += " & P" + to_string(i);
            winnersCount++;
        }
    }

    if (atlastcell == 0)   //if no player has reached the lastcell yet
    {
        return;
    }

       endGame = true;

    if (atlastcell == 1) //if only one player reached the finsh line
    {
        PrintErrorMessage("Game over! and the winner is " + winners + " .Click to continue ...");
    }
    else if (winnersCount == 1) //if more than one player reached the last cell but only one is the wnner
    {
        PrintErrorMessage("Game over! " + winners + " wins with the highest wallet (" + to_string(winnerwallet) + "). Click to continue ...");
    }
    else //More than one player reached the last cell and all are tie
    {
        PrintErrorMessage("Game over! It's a tie between " + winners + ".Click to continue ...");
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
       

        PlayerList[i]->Reset();
    }
    for (int i = 0; i < MaxPlayerCount; i++) //bec if they are on same loop, only one player will be drawn
    {
        PlayerList[i]->Draw(pOut);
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
