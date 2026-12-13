#include <windows.h>
#include <stdio.h>
#include "dune2000.h"
#include "patch.h"
#include "macros/patch.h"
#include "stats.h"

bool LiveStatsEnabled = true;
bool MeIsSpectator = false;

void DrawLiveStats(TImage *image)
{
    if (!SpawnerActive || !MeIsSpectator || !gLose || !LiveStatsEnabled || gGameType != GAME_NETWORK) return;
    int y = GameHeight - 250;
    const int textColor = 0;
    const int rowHeight = 20;
    
    int row = 1;
    BlitStringPal(image, "Infantry Owned", 3, (rowHeight * row++) + y, 1, textColor);
    BlitStringPal(image, "H. Vehicles Owned", 3, (rowHeight * row++) + y, 1, textColor);
    BlitStringPal(image, "L. Vehicles Owned", 3, (rowHeight * row++) + y, 1, textColor);
    BlitStringPal(image, "Buildings Owned", 3, (rowHeight * row++) + y, 1, textColor);
    BlitStringPal(image, "Units Killed", 3, (rowHeight * row++) + y, 1, textColor);
    BlitStringPal(image, "Buildings Destroyed", 3, (rowHeight * row++) + y, 1, textColor);
    BlitStringPal(image, "Money Harvested", 3, (rowHeight * row++) + y, 1, textColor);
    BlitStringPal(image, "Credits", 3, (rowHeight * row++) + y, 1, textColor);
    BlitStringPal(image, "Starport Deliveries", 3, (rowHeight * row++) + y, 1, textColor);
    
    BlitStringPal(image, "Press 'Tab' to toggle live stats", 3, (rowHeight * ++row) + y, 1, textColor);

    for (int i = 0, column = 0; i < gTotalPlayers; i++)
    {
        if (IsSpectator(i)) continue;
        int x = 112 + (column++ * 60);
        char buffer[16];
        CSide *side = GetSide(i);
        row = 0;
        
        BlitStringPal(image, NetPlayerNamesArray[i], x, (rowHeight * row++) + y, 1, textColor);
        
        sprintf(buffer, "%d", GetInfantryOwned(i));
        BlitStringPal(image, buffer, x, (rowHeight * row++) + y, 1, textColor);

        sprintf(buffer, "%d", GetHeavyVehiclesOwned(i));
        BlitStringPal(image, buffer, x, (rowHeight * row++) + y, 1, textColor);
        
        sprintf(buffer, "%d", GetLightVehiclesOwned(i));
        BlitStringPal(image, buffer, x, (rowHeight * row++) + y, 1, textColor);

        sprintf(buffer, "%d", side->__BuildingsBuilt);
        BlitStringPal(image, buffer, x, (rowHeight * row++) + y, 1, textColor);

        sprintf(buffer, "%d", side->__UnitsKilled);
        BlitStringPal(image, buffer, x, (rowHeight * row++) + y, 1, textColor);

        sprintf(buffer, "%d", side->__BuildingsKilled);
        BlitStringPal(image, buffer, x, (rowHeight * row++) + y, 1, textColor);

        sprintf(buffer, "%d", side->__SpiceHarvested);
        BlitStringPal(image, buffer, x, (rowHeight * row++) + y, 1, textColor);

        sprintf(buffer, "%d", side->SpiceReal + side->CashReal);
        BlitStringPal(image, buffer, x, (rowHeight * row++) + y, 1, textColor);
        
        sprintf(buffer, "%d", side->__UnitsBuiltPerType[(int)_templates_GroupIDs.Frigate]);
        BlitStringPal(image, buffer, x, (rowHeight * row++) + y, 1, textColor);
    }
}

bool IsSpectator(uint8_t sideId)
{
    for (int i = 0; i < 6; i++)
    {
        if (strlen(NetPlayersExt[i].name) == 0) break; //reached last player
        if (NetPlayersExt[i].house == sideId) return NetPlayersExt[i].isSpectator;
    }
    return false;
}
