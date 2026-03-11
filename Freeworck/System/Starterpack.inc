#include <YSI\y_hooks>

/*
    Starter Pack System
    - Dynamic pickup + 3D label
    - Press ALT (keybind Y/action) near pickup to claim
    - Reward: Sanchez (model 461) permanent + VIP Level 1 3 days
    - One time claim only (saved to DB)
    - Admin cmd: /starter, /editstarter
*/

// ============================================================
// DEFINES
// ============================================================
#define DIALOG_STARTERPACK          9820
#define DIALOG_EDITSTARTER          9821
#define DIALOG_EDITSTARTER_CONFIRM  9822

#define COLOR_SP                    0x00E5FFFF
#define COLOR_SP_ERR                0xFF4444FF
#define COLOR_SP_OK                 0x44FF44FF

// ============================================================
// STARTER PACK LOCATION DATA
// ============================================================
new bool:StarterPackSet    = false;
new Float:StarterPackX     = 0.0;
new Float:StarterPackY     = 0.0;
new Float:StarterPackZ     = 0.0;
new StarterPackPickup      = -1;
new Text3D:StarterPackLabel = Text3D:INVALID_3DTEXT_ID;

// ============================================================
// PLAYER DATA
// ============================================================
new bool:HasClaimedStarter[MAX_PLAYERS];

// ============================================================
// FORWARD
// ============================================================
forward OnStarterPackLoaded();
forward OnStarterPackSaved();
forward OnStarterClaimLoaded(playerid);
forward OnStarterClaimSaved(playerid);

// ============================================================
// HELPER: Create pickup + 3D label
// ============================================================
CreateStarterPackPoint()
{
    if(!StarterPackSet) return;

    // Destroy old
    if(StarterPackPickup != -1)
    {
        DestroyDynamicPickup(StarterPackPickup);
        StarterPackPickup = -1;
    }
    if(StarterPackLabel != Text3D:INVALID_3DTEXT_ID)
    {
        DestroyDynamic3DTextLabel(StarterPackLabel);
        StarterPackLabel = Text3D:INVALID_3DTEXT_ID;
    }

    // Create new
    StarterPackLabel = CreateDynamic3DTextLabel(
        "[Starter Pack]\n{FFFF00}Press 'Y' / ALT {FFFFFF}to claim\n{00FF00}Sanchez + VIP Level 1 (3 Days)",
        0xFFFFFFFF,
        StarterPackX, StarterPackY, StarterPackZ + 0.5,
        15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0
    );

    StarterPackPickup = CreateDynamicPickup(
        1239, 1,
        StarterPackX, StarterPackY, StarterPackZ,
        -1, -1, -1, 10.0
    );
}

// ============================================================
// HELPER: Give starter pack reward
// ============================================================
GiveStarterPack(playerid)
{
    // VIP Level 1 - 3 days
    AccountData[playerid][pVip]     = 1;
    AccountData[playerid][pVipTime] = gettime() + (3 * 86400);

    // Sanchez permanent (model 461) - insert to vehicle DB like createpv
    new Float:x, Float:y, Float:z, Float:a;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, a);

    new query[1024];
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `vehicle` (`owner`, `model`, `color1`, `color2`, `x`, `y`, `z`, `a`) VALUES (%d, 461, 3, 3, '%f', '%f', '%f', '%f')",
        pData[playerid][pID], x, y, z, a);
    mysql_tquery(g_SQL, query, "OnVehCreated", "ddddddffff",
        playerid, playerid, pData[playerid][pID],
        461, 3, 3, x, y, z, a);

    SendClientMessage(playerid, COLOR_SP_OK, "[Starter Pack] Welcome! You received:");
    SendClientMessage(playerid, COLOR_SP_OK, "[Starter Pack] - Sanchez (permanent vehicle) - check /mypv");
    SendClientMessage(playerid, COLOR_SP_OK, "[Starter Pack] - VIP Level 1 for 3 days");
    SendClientMessage(playerid, COLOR_SP,    "[Starter Pack] This is a one-time reward. Enjoy!");
}

// ============================================================
// DATABASE CALLBACKS
// ============================================================
public OnStarterPackLoaded()
{
    if(!cache_num_rows()) return 1;

    cache_get_value_name_float(0, "x", StarterPackX);
    cache_get_value_name_float(0, "y", StarterPackY);
    cache_get_value_name_float(0, "z", StarterPackZ);
    StarterPackSet = true;

    CreateStarterPackPoint();
    print("[StarterPack] Location loaded from database.");
    return 1;
}

public OnStarterPackSaved()
{
    print("[StarterPack] Location saved to database.");
    return 1;
}

public OnStarterClaimLoaded(playerid)
{
    if(cache_num_rows() > 0)
        HasClaimedStarter[playerid] = true;
    else
        HasClaimedStarter[playerid] = false;
    return 1;
}

public OnStarterClaimSaved(playerid)
{
    GiveStarterPack(playerid);
    return 1;
}

// ============================================================
// HOOKS
// ============================================================
hook OnGameModeInit()
{
    // Create tables
    mysql_query(g_SQL,
        "CREATE TABLE IF NOT EXISTS `starterpack_location` (`id` INT AUTO_INCREMENT PRIMARY KEY, `x` FLOAT, `y` FLOAT, `z` FLOAT)",
        false);
    mysql_query(g_SQL,
        "CREATE TABLE IF NOT EXISTS `starterpack_claimed` (`id` INT AUTO_INCREMENT PRIMARY KEY, `userid` INT UNIQUE)",
        false);

    // Load location
    mysql_tquery(g_SQL, "SELECT * FROM `starterpack_location` LIMIT 1", "OnStarterPackLoaded", "");
    print("[StarterPack] Starter pack system loaded!");
    return 1;
}

hook OnPlayerConnect(playerid)
{
    HasClaimedStarter[playerid] = false;
    return 1;
}

hook OnPlayerSpawn(playerid)
{
    // Check if player has claimed when they spawn (after login)
    if(pData[playerid][pID] > 0)
    {
        new query[128];
        mysql_format(g_SQL, query, sizeof(query),
            "SELECT `id` FROM `starterpack_claimed` WHERE `userid`=%d LIMIT 1",
            pData[playerid][pID]);
        mysql_tquery(g_SQL, query, "OnStarterClaimLoaded", "d", playerid);
    }
    return 1;
}

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
    // ALT key = KEY_ACTION (key 8)
    if(!StarterPackSet) return 1;
    if(!(newkeys & KEY_ACTION)) return 1;

    // Check if near starter pack pickup
    if(!IsPlayerInRangeOfPoint(playerid, 3.0, StarterPackX, StarterPackY, StarterPackZ))
        return 1;

    // Already claimed
    if(HasClaimedStarter[playerid])
        return SendClientMessage(playerid, COLOR_SP_ERR, "[Starter Pack] You have already claimed your starter pack!");

    // Show confirmation dialog
    ShowPlayerDialog(playerid, DIALOG_STARTERPACK, DIALOG_STYLE_MSGBOX,
        "{00E5FF}[ Starter Pack ]",
        "{FFFFFF}Welcome to the server!\n\nClaim your one-time starter pack:\n\n{FFFF00}* Sanchez {FFFFFF}(permanent vehicle)\n{FFFF00}* VIP Level 1 {FFFFFF}(3 days)\n\n{FF4444}This can only be claimed once!",
        "Claim", "Cancel");
    return 1;
}

hook OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    if(dialogid == DIALOG_STARTERPACK)
    {
        if(!response) return 1;

        if(HasClaimedStarter[playerid])
            return SendClientMessage(playerid, COLOR_SP_ERR, "[Starter Pack] Already claimed!");

        // Save claim to DB then give reward
        HasClaimedStarter[playerid] = true;
        new query[128];
        mysql_format(g_SQL, query, sizeof(query),
            "INSERT IGNORE INTO `starterpack_claimed` (`userid`) VALUES (%d)",
            pData[playerid][pID]);
        mysql_tquery(g_SQL, query, "OnStarterClaimSaved", "d", playerid);
        return 1;
    }

    if(dialogid == DIALOG_EDITSTARTER)
    {
        if(!response) return 1;
        switch(listitem)
        {
            case 0: // Move to my location
            {
                new Float:x, Float:y, Float:z;
                GetPlayerPos(playerid, x, y, z);
                StarterPackX = x;
                StarterPackY = y;
                StarterPackZ = z;
                StarterPackSet = true;

                new query[256];
                mysql_query(g_SQL, "DELETE FROM `starterpack_location`", false);
                mysql_format(g_SQL, query, sizeof(query),
                    "INSERT INTO `starterpack_location` (`x`,`y`,`z`) VALUES ('%f','%f','%f')",
                    x, y, z);
                mysql_tquery(g_SQL, query, "OnStarterPackSaved", "");

                CreateStarterPackPoint();
                SendClientMessage(playerid, COLOR_SP_OK, "[Starter Pack] Location moved to your position!");
            }
            case 1: // Delete
            {
                ShowPlayerDialog(playerid, DIALOG_EDITSTARTER_CONFIRM, DIALOG_STYLE_MSGBOX,
                    "{FF4444}[ Delete Starter Pack ]",
                    "{FFFFFF}Are you sure you want to {FF4444}delete {FFFFFF}the starter pack location?\n\nThis will remove the pickup and label.",
                    "Yes, Delete", "Cancel");
            }
        }
        return 1;
    }

    if(dialogid == DIALOG_EDITSTARTER_CONFIRM)
    {
        if(!response) return 1;

        // Destroy pickup and label
        if(StarterPackPickup != -1)
        {
            DestroyDynamicPickup(StarterPackPickup);
            StarterPackPickup = -1;
        }
        if(StarterPackLabel != Text3D:INVALID_3DTEXT_ID)
        {
            DestroyDynamic3DTextLabel(StarterPackLabel);
            StarterPackLabel = Text3D:INVALID_3DTEXT_ID;
        }

        StarterPackSet = false;
        mysql_query(g_SQL, "DELETE FROM `starterpack_location`", false);
        SendClientMessage(playerid, COLOR_SP_OK, "[Starter Pack] Location deleted.");
        return 1;
    }

    return 0;
}

// ============================================================
// COMMANDS
// ============================================================

// Show/create starter pack at current location
CMD:starter(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 5)
        return PermissionError(playerid);

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    StarterPackX   = x;
    StarterPackY   = y;
    StarterPackZ   = z;
    StarterPackSet = true;

    // Save to DB
    mysql_query(g_SQL, "DELETE FROM `starterpack_location`", false);
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `starterpack_location` (`x`,`y`,`z`) VALUES ('%f','%f','%f')",
        x, y, z);
    mysql_tquery(g_SQL, query, "OnStarterPackSaved", "");

    CreateStarterPackPoint();
    SendClientMessage(playerid, COLOR_SP_OK, "[Starter Pack] Starter pack placed at your location!");
    return 1;
}

// Edit starter pack
CMD:editstarter(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 5)
        return PermissionError(playerid);

    if(!StarterPackSet)
        return SendClientMessage(playerid, COLOR_SP_ERR, "[Starter Pack] No starter pack set yet. Use /starter first!");

    new info[128];
    format(info, sizeof(info), "Current location: {FFFF00}%.1f, %.1f, %.1f", StarterPackX, StarterPackY, StarterPackZ);
    SendClientMessage(playerid, COLOR_SP, info);

    ShowPlayerDialog(playerid, DIALOG_EDITSTARTER, DIALOG_STYLE_LIST,
        "{00E5FF}[ Edit Starter Pack ]",
        "Move to my location\nDelete",
        "Select", "Cancel");
    return 1;
}
