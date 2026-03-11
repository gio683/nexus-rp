#include <YSI\y_hooks>

/*
    Gacha System - Full Feature
    - Dialog spin animation
    - Weapon reward requires level 6+
    - Ticket shop with 3D label + pickup
    - Buy limit: 2 tickets per 3 days
    - MySQL database for ticket shops
*/

// ============================================================
// DEFINES
// ============================================================
#define DIALOG_GACHA            9800
#define DIALOG_GACHA_RESULT     9801
#define DIALOG_TIKET_BUY        9802
#define DIALOG_EDIT_TIKET       9803
#define DIALOG_EDIT_TIKET_PRICE 9804
#define DIALOG_DELETE_TIKET     9805

#define MAX_ITEM_GACHA          32
#define MAX_GACHA_SHOP          20
#define GACHA_SPIN_SPEED        150
#define GACHA_DURATION          4000
#define GACHA_BUY_LIMIT         2
#define GACHA_BUY_RESET_DAYS    3

#define COLOR_GACHA             0x00E5FFFF
#define COLOR_GACHA_ERR         0xFF4444FF
#define COLOR_GACHA_OK          0x44FF44FF

// ============================================================
// ITEM TYPES
// 0=Zonk  1=Money  2=VIP  3=Vehicle  4=Level  5=Ticket  6=Weapon
// ============================================================
enum E_GACHA_ITEM {
    gacha_item_name[40],
    gacha_item_type,
    gacha_item_value,
    gacha_item_value2   // VIP: days | Weapon: ammo
};

new GachaItems[MAX_ITEM_GACHA][E_GACHA_ITEM] = {
    // ZONK (8)
    {"Zonk! Bad luck...",           0, 0,       0},
    {"Zonk! Try again!",            0, 0,       0},
    {"Zonk! Not your day!",         0, 0,       0},
    {"Zonk! Better luck next!",     0, 0,       0},
    {"Zonk! So close!",             0, 0,       0},
    {"Zonk! Lmao!",                 0, 0,       0},
    {"Zonk! RNG hates you!",        0, 0,       0},
    {"Zonk! Oof!",                  0, 0,       0},

    // MONEY (5) - GTA SA dollar amounts, mid-range
    {"$50,000 Cash",                1, 50000,   0},
    {"$150,000 Cash",               1, 150000,  0},
    {"$350,000 Cash",               1, 350000,  0},
    {"$750,000 Cash",               1, 750000,  0},
    {"$1,500,000 Cash",             1, 1500000, 0},

    // VIP (4)
    {"VIP Level 1 - 3 Days",        2, 1,       3},
    {"VIP Level 2 - 7 Days",        2, 2,       7},
    {"VIP Level 3 - 14 Days",       2, 3,       14},
    {"VIP Level 4 - 30 Days",       2, 4,       30},

    // VEHICLE (8)
    {"Vehicle: NRG-500",            3, 522,     0},
    {"Vehicle: Sultan",             3, 560,     0},
    {"Vehicle: Infernus",           3, 411,     0},
    {"Vehicle: Turismo",            3, 451,     0},
    {"Vehicle: Bullet",             3, 541,     0},
    {"Vehicle: Cheetah",            3, 415,     0},
    {"Vehicle: Banshee",            3, 429,     0},
    {"Vehicle: Comet",              3, 480,     0},

    // WEAPON (4) - requires level 6+
    {"Weapon: AK-47 + 500 Ammo",    6, 30,      500},
    {"Weapon: M4 + 500 Ammo",       6, 31,      500},
    {"Weapon: Sniper + 100 Ammo",   6, 34,      100},
    {"Weapon: Desert Eagle + 200",  6, 24,      200},

    // LEVEL & TICKET (3)
    {"Level +3",                    4, 3,       0},
    {"Level +5",                    4, 5,       0},
    {"2x Gacha Ticket",             5, 2,       0}
};

// ============================================================
// GACHA SHOP DATA
// ============================================================
enum E_GSHOP {
    gs_id,
    gs_price,
    Float:gs_x,
    Float:gs_y,
    Float:gs_z,
    gs_label,
    gs_pickup,
    bool:gs_active
};

new GachaShop[MAX_GACHA_SHOP][E_GSHOP];
new gShopCount = 0;

// ============================================================
// PLAYER DATA
// ============================================================
new TiketGacha[MAX_PLAYERS];
new GachaBuyCount[MAX_PLAYERS];
new GachaBuyReset[MAX_PLAYERS];
new bool:IsGachaRunning[MAX_PLAYERS];
new GachaTimer[MAX_PLAYERS];
new GachaFrame[MAX_PLAYERS];
new GachaStopTimer[MAX_PLAYERS];
new GachaEditShop[MAX_PLAYERS];

// ============================================================
// FORWARD
// ============================================================
forward GachaSpinTick(playerid);
forward GachaStop(playerid);
forward OnGachaShopLoaded();
forward OnGachaShopInserted(playerid);
forward OnGachaShopDeleted(shopidx);

// ============================================================
// HELPER: Create 3D label + pickup
// ============================================================
CreateGachaShopLabel(shopid)
{
    if(!GachaShop[shopid][gs_active]) return;

    new lstr[128];
    format(lstr, sizeof(lstr),
        "[Gacha Shop]\nPrice: {FFFF00}$%d {FFFFFF}per ticket\nWalk into the pickup to buy",
        GachaShop[shopid][gs_price]);

    if(GachaShop[shopid][gs_label] != -1)
        DestroyDynamic3DTextLabel(Text3D:GachaShop[shopid][gs_label]);

    GachaShop[shopid][gs_label] = _:CreateDynamic3DTextLabel(
        lstr, 0xFFFFFFFF,
        GachaShop[shopid][gs_x],
        GachaShop[shopid][gs_y],
        GachaShop[shopid][gs_z],
        10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0
    );

    if(GachaShop[shopid][gs_pickup] != -1)
        DestroyDynamicPickup(GachaShop[shopid][gs_pickup]);

    GachaShop[shopid][gs_pickup] = CreateDynamicPickup(
        1239, 1,
        GachaShop[shopid][gs_x],
        GachaShop[shopid][gs_y],
        GachaShop[shopid][gs_z],
        -1, -1, -1, 20.0
    );
}

DestroyGachaShopLabel(shopid)
{
    if(GachaShop[shopid][gs_label] != -1)
    {
        DestroyDynamic3DTextLabel(Text3D:GachaShop[shopid][gs_label]);
        GachaShop[shopid][gs_label] = -1;
    }
    if(GachaShop[shopid][gs_pickup] != -1)
    {
        DestroyDynamicPickup(GachaShop[shopid][gs_pickup]);
        GachaShop[shopid][gs_pickup] = -1;
    }
}

// ============================================================
// HELPER: Spin dialog
// ============================================================
ShowGachaSpin(playerid)
{
    new string[512], line[64];
    new cur = GachaFrame[playerid] % MAX_ITEM_GACHA;

    string = "{FFFFFF}+--------------------------------+\n";
    for(new i = 0; i < 6; i++)
    {
        new idx = (cur + i) % MAX_ITEM_GACHA;
        if(i == 2)
            format(line, sizeof(line), "{FFFF00}>> %-30s <<\n", GachaItems[idx][gacha_item_name]);
        else
            format(line, sizeof(line), "{FFFFFF}   %-30s\n", GachaItems[idx][gacha_item_name]);
        strcat(string, line);
    }
    strcat(string, "{FFFFFF}+--------------------------------+");

    ShowPlayerDialog(playerid, DIALOG_GACHA, DIALOG_STYLE_MSGBOX,
        "{00E5FF}[ GACHA SPIN ]", string, "", "");
}

// ============================================================
// HELPER: Give reward
// ============================================================
GiveGachaReward(playerid, rewardid)
{
    new msg[128];
    new Float:x, Float:y, Float:z, Float:a;

    switch(GachaItems[rewardid][gacha_item_type])
    {
        case 0: // Zonk
        {
            SendClientMessage(playerid, COLOR_GACHA_ERR, "[Gacha] Zonk! Better luck next time.");
        }
        case 1: // Money
        {
            GiveMoney(playerid, GachaItems[rewardid][gacha_item_value]);
            format(msg, sizeof(msg), "[Gacha] Congrats! You received $%d!", GachaItems[rewardid][gacha_item_value]);
            SendClientMessage(playerid, COLOR_GACHA_OK, msg);
        }
        case 2: // VIP
        {
            AccountData[playerid][pVip] = GachaItems[rewardid][gacha_item_value];
            AccountData[playerid][pVipTime] = gettime() + (GachaItems[rewardid][gacha_item_value2] * 86400);
            format(msg, sizeof(msg), "[Gacha] Congrats! You received VIP Level %d for %d days!", GachaItems[rewardid][gacha_item_value], GachaItems[rewardid][gacha_item_value2]);
            SendClientMessage(playerid, COLOR_GACHA_OK, msg);
        }
        case 3: // Vehicle
        {
            GetPlayerPos(playerid, x, y, z);
            GetPlayerFacingAngle(playerid, a);
            new color1 = random(99), color2 = random(99);
            new cQuery[1024];
            mysql_format(g_SQL, cQuery, sizeof(cQuery),
                "INSERT INTO `vehicle` (`owner`, `model`, `color1`, `color2`, `x`, `y`, `z`, `a`) VALUES (%d, %d, %d, %d, '%f', '%f', '%f', '%f')",
                pData[playerid][pID], GachaItems[rewardid][gacha_item_value], color1, color2, x, y, z, a);
            mysql_tquery(g_SQL, cQuery, "OnVehCreated", "ddddddffff",
                playerid, playerid, pData[playerid][pID],
                GachaItems[rewardid][gacha_item_value], color1, color2, x, y, z, a);
            format(msg, sizeof(msg), "[Gacha] Congrats! You received %s! Check /mypv", GachaItems[rewardid][gacha_item_name]);
            SendClientMessage(playerid, COLOR_GACHA_OK, msg);
        }
        case 4: // Level
        {
            AccountData[playerid][pLevel] += GachaItems[rewardid][gacha_item_value];
            SetPlayerScore(playerid, AccountData[playerid][pLevel]);
            format(msg, sizeof(msg), "[Gacha] Congrats! You received +%d Levels!", GachaItems[rewardid][gacha_item_value]);
            SendClientMessage(playerid, COLOR_GACHA_OK, msg);
        }
        case 5: // Ticket
        {
            TiketGacha[playerid] += GachaItems[rewardid][gacha_item_value];
            format(msg, sizeof(msg), "[Gacha] Congrats! You received %d Gacha Ticket(s)!", GachaItems[rewardid][gacha_item_value]);
            SendClientMessage(playerid, COLOR_GACHA_OK, msg);
        }
        case 6: // Weapon - requires level 6+
        {
            if(AccountData[playerid][pLevel] < 6)
            {
                TiketGacha[playerid]++;
                SendClientMessage(playerid, COLOR_GACHA_ERR, "[Gacha] You received a weapon reward but your level is below 6.");
                SendClientMessage(playerid, COLOR_GACHA_ERR, "[Gacha] Your ticket has been refunded!");
            }
            else
            {
                GiveWeaponToPlayer(playerid, GachaItems[rewardid][gacha_item_value], GachaItems[rewardid][gacha_item_value2]);
                format(msg, sizeof(msg), "[Gacha] Congrats! You received %s!", GachaItems[rewardid][gacha_item_name]);
                SendClientMessage(playerid, COLOR_GACHA_OK, msg);
            }
        }
    }
}

// ============================================================
// TIMER CALLBACKS
// ============================================================
public GachaSpinTick(playerid)
{
    if(!IsGachaRunning[playerid]) return 1;
    GachaFrame[playerid]++;
    ShowGachaSpin(playerid);
    return 1;
}

public GachaStop(playerid)
{
    if(!IsGachaRunning[playerid]) return 1;

    KillTimer(GachaTimer[playerid]);
    IsGachaRunning[playerid] = false;

    new reward = random(MAX_ITEM_GACHA);

    new result[256];
    format(result, sizeof(result),
        "{FFFFFF}You received:\n\n{FFFF00}[ %s ]\n\n{FFFFFF}Reward has been given!",
        GachaItems[reward][gacha_item_name]);

    ShowPlayerDialog(playerid, DIALOG_GACHA_RESULT, DIALOG_STYLE_MSGBOX,
        "{00E5FF}[ GACHA RESULT ]", result, "Close", "");

    TiketGacha[playerid]--;
    GiveGachaReward(playerid, reward);
    return 1;
}

// ============================================================
// DATABASE CALLBACKS
// ============================================================
public OnGachaShopLoaded()
{
    new rows = cache_num_rows();
    for(new i = 0; i < rows && gShopCount < MAX_GACHA_SHOP; i++)
    {
        new idx = gShopCount;
        cache_get_value_name_int(i, "id",    GachaShop[idx][gs_id]);
        cache_get_value_name_int(i, "price", GachaShop[idx][gs_price]);
        cache_get_value_name_float(i, "x",   GachaShop[idx][gs_x]);
        cache_get_value_name_float(i, "y",   GachaShop[idx][gs_y]);
        cache_get_value_name_float(i, "z",   GachaShop[idx][gs_z]);
        GachaShop[idx][gs_label]  = -1;
        GachaShop[idx][gs_pickup] = -1;
        GachaShop[idx][gs_active] = true;
        CreateGachaShopLabel(idx);
        gShopCount++;
    }
    return 1;
}

public OnGachaShopInserted(playerid)
{
    new idx = gShopCount;
    new dbid = cache_insert_id();

    if(dbid <= 0)
    {
        SendClientMessage(playerid, COLOR_GACHA_ERR, "[Gacha] ERROR: Failed to insert shop into database! Check table 'gacha_shop' exists.");
        print("[Gacha] ERROR: OnGachaShopInserted - cache_insert_id() returned 0. Table may not exist!");
        return 1;
    }

    // Retrieve stored PVars
    new price     = GetPVarInt(playerid, "GS_Price");
    new Float:x   = GetPVarFloat(playerid, "GS_X");
    new Float:y   = GetPVarFloat(playerid, "GS_Y");
    new Float:z   = GetPVarFloat(playerid, "GS_Z");

    GachaShop[idx][gs_id]     = dbid;
    GachaShop[idx][gs_price]  = price;
    GachaShop[idx][gs_x]      = x;
    GachaShop[idx][gs_y]      = y;
    GachaShop[idx][gs_z]      = z;
    GachaShop[idx][gs_label]  = -1;
    GachaShop[idx][gs_pickup] = -1;
    GachaShop[idx][gs_active] = true;
    CreateGachaShopLabel(idx);
    gShopCount++;

    new msg[128];
    format(msg, sizeof(msg), "[Gacha] Shop created! ID: %d | Price: $%d | Use /listtiketshop to view all.", dbid, price);
    SendClientMessage(playerid, COLOR_GACHA_OK, msg);

    // Cleanup PVars
    DeletePVar(playerid, "GS_Price");
    DeletePVar(playerid, "GS_X");
    DeletePVar(playerid, "GS_Y");
    DeletePVar(playerid, "GS_Z");
    return 1;
}

public OnGachaShopDeleted(shopidx)
{
    GachaShop[shopidx][gs_active] = false;
    return 1;
}

// ============================================================
// HOOKS
// ============================================================
hook OnGameModeInit()
{
    print("[Gacha] Initializing gacha system...");
    // Synchronous - pastikan tabel ada dulu sebelum SELECT
    mysql_query(g_SQL,
        "CREATE TABLE IF NOT EXISTS `gacha_shop` (`id` INT AUTO_INCREMENT PRIMARY KEY, `price` INT DEFAULT 5000, `x` FLOAT NOT NULL DEFAULT 0, `y` FLOAT NOT NULL DEFAULT 0, `z` FLOAT NOT NULL DEFAULT 0)",
        false);
    mysql_tquery(g_SQL, "SELECT * FROM `gacha_shop`", "OnGachaShopLoaded", "");
    print("[Gacha] Gacha system loaded!");
    return 1;
}

hook OnPlayerConnect(playerid)
{
    TiketGacha[playerid]     = 0;
    GachaBuyCount[playerid]  = 0;
    GachaBuyReset[playerid]  = 0;
    IsGachaRunning[playerid] = false;
    GachaFrame[playerid]     = 0;
    GachaEditShop[playerid]  = -1;
    return 1;
}

hook OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    if(dialogid == DIALOG_GACHA)
    {
        if(IsGachaRunning[playerid]) ShowGachaSpin(playerid);
        return 1;
    }

    if(dialogid == DIALOG_GACHA_RESULT) return 1;

    if(dialogid == DIALOG_TIKET_BUY)
    {
        if(!response) return 1;
        new shopid = GetPVarInt(playerid, "NearGachaShop");
        if(shopid < 0 || shopid >= gShopCount || !GachaShop[shopid][gs_active]) return 1;

        // Check reset timer
        if(gettime() > GachaBuyReset[playerid])
        {
            GachaBuyCount[playerid] = 0;
            GachaBuyReset[playerid] = gettime() + (GACHA_BUY_RESET_DAYS * 86400);
        }

        if(GachaBuyCount[playerid] >= GACHA_BUY_LIMIT)
        {
            new diff  = GachaBuyReset[playerid] - gettime();
            new hours = diff / 3600;
            new mins  = (diff % 3600) / 60;
            new msg[128];
            format(msg, sizeof(msg), "[Gacha] Buy limit reached (%d/%d). Resets in %dh %dm.", GACHA_BUY_LIMIT, GACHA_BUY_LIMIT, hours, mins);
            return SendClientMessage(playerid, COLOR_GACHA_ERR, msg);
        }

        new price = GachaShop[shopid][gs_price];
        if(GetMoney(playerid) < price)
            return SendClientMessage(playerid, COLOR_GACHA_ERR, "[Gacha] You don't have enough money!");

        GiveMoney(playerid, -price);
        TiketGacha[playerid]++;
        GachaBuyCount[playerid]++;

        new msg[128];
        format(msg, sizeof(msg), "[Gacha] Ticket purchased for $%d! Tickets: %d | Bought: %d/%d this period.",
            price, TiketGacha[playerid], GachaBuyCount[playerid], GACHA_BUY_LIMIT);
        SendClientMessage(playerid, COLOR_GACHA_OK, msg);
        return 1;
    }

    if(dialogid == DIALOG_EDIT_TIKET)
    {
        if(!response) return 1;
        new shopid = GachaEditShop[playerid];
        if(shopid < 0 || shopid >= gShopCount || !GachaShop[shopid][gs_active]) return 1;

        switch(listitem)
        {
            case 0: // Move to current position
            {
                new Float:x, Float:y, Float:z;
                GetPlayerPos(playerid, x, y, z);
                GachaShop[shopid][gs_x] = x;
                GachaShop[shopid][gs_y] = y;
                GachaShop[shopid][gs_z] = z;

                new query[256];
                mysql_format(g_SQL, query, sizeof(query),
                    "UPDATE `gacha_shop` SET `x`='%f', `y`='%f', `z`='%f' WHERE `id`=%d",
                    x, y, z, GachaShop[shopid][gs_id]);
                mysql_tquery(g_SQL, query);

                DestroyGachaShopLabel(shopid);
                CreateGachaShopLabel(shopid);
                SendClientMessage(playerid, COLOR_GACHA_OK, "[Gacha] Shop location updated to your position.");
            }
            case 1: // Change price
            {
                ShowPlayerDialog(playerid, DIALOG_EDIT_TIKET_PRICE, DIALOG_STYLE_INPUT,
                    "{00E5FF}[ Edit Shop Price ]",
                    "{FFFFFF}Enter new ticket price:", "Confirm", "Cancel");
            }
            case 2: // Delete - show confirmation first
            {
                new confirm[128];
                format(confirm, sizeof(confirm),
                    "Are you sure you want to delete Shop ID {FFFF00}%d{FFFFFF}?\nPrice: $%d | Pos: %.1f, %.1f, %.1f\n\n{FF4444}This action cannot be undone!",
                    GachaShop[shopid][gs_id], GachaShop[shopid][gs_price],
                    GachaShop[shopid][gs_x], GachaShop[shopid][gs_y], GachaShop[shopid][gs_z]);
                ShowPlayerDialog(playerid, DIALOG_DELETE_TIKET, DIALOG_STYLE_MSGBOX,
                    "{FF4444}[ Delete Gacha Shop ]", confirm, "Yes, Delete", "Cancel");
            }
        }
        return 1;
    }

    if(dialogid == DIALOG_EDIT_TIKET_PRICE)
    {
        if(!response) return 1;
        new shopid = GachaEditShop[playerid];
        if(shopid < 0 || shopid >= gShopCount) return 1;

        new newprice = strval(inputtext);
        if(newprice <= 0)
            return SendClientMessage(playerid, COLOR_GACHA_ERR, "[Gacha] Invalid price!");

        GachaShop[shopid][gs_price] = newprice;

        new query[128];
        mysql_format(g_SQL, query, sizeof(query),
            "UPDATE `gacha_shop` SET `price`=%d WHERE `id`=%d",
            newprice, GachaShop[shopid][gs_id]);
        mysql_tquery(g_SQL, query);

        DestroyGachaShopLabel(shopid);
        CreateGachaShopLabel(shopid);

        new msg[64];
        format(msg, sizeof(msg), "[Gacha] Shop price updated to $%d.", newprice);
        SendClientMessage(playerid, COLOR_GACHA_OK, msg);
        return 1;
    }

    if(dialogid == DIALOG_DELETE_TIKET)
    {
        if(!response) return 1;
        new shopid = GachaEditShop[playerid];
        if(shopid < 0 || shopid >= gShopCount || !GachaShop[shopid][gs_active]) return 1;

        new query[128];
        mysql_format(g_SQL, query, sizeof(query),
            "DELETE FROM `gacha_shop` WHERE `id`=%d", GachaShop[shopid][gs_id]);
        mysql_tquery(g_SQL, query, "OnGachaShopDeleted", "d", shopid);

        DestroyGachaShopLabel(shopid);

        new msg2[64];
        format(msg2, sizeof(msg2), "[Gacha] Shop ID %d has been permanently deleted.", GachaShop[shopid][gs_id]);
        SendClientMessage(playerid, COLOR_GACHA_OK, msg2);
        return 1;
    }

    return 0;
}

// Hook name too long for YSI - use public callback directly
public OnPlayerPickUpDynamicPickup(playerid, pickupid)
{
    for(new i = 0; i < gShopCount; i++)
    {
        if(!GachaShop[i][gs_active]) continue;
        if(GachaShop[i][gs_pickup] != pickupid) continue;

        SetPVarInt(playerid, "NearGachaShop", i);

        if(gettime() > GachaBuyReset[playerid])
            GachaBuyCount[playerid] = 0;

        new info[256];
        format(info, sizeof(info),
            "Price: {FFFF00}$%d {FFFFFF}per ticket\nYour tickets: {FFFF00}%d\n{FFFFFF}Bought this period: {FFFF00}%d/%d\n\nPurchase 1 ticket?",
            GachaShop[i][gs_price], TiketGacha[playerid],
            GachaBuyCount[playerid], GACHA_BUY_LIMIT);

        ShowPlayerDialog(playerid, DIALOG_TIKET_BUY, DIALOG_STYLE_MSGBOX,
            "{00E5FF}[ Gacha Ticket Shop ]", info, "Buy", "Cancel");
        return 1;
    }
    return 0;
}

// ============================================================
// COMMANDS
// ============================================================

CMD:gacha(playerid, params[])
{
    if(IsGachaRunning[playerid])
        return SendClientMessage(playerid, COLOR_GACHA_ERR, "[Gacha] You are already spinning!");

    if(TiketGacha[playerid] < 1)
        return SendClientMessage(playerid, COLOR_GACHA_ERR, "[Gacha] You have no tickets! Find a Gacha Shop nearby.");

    IsGachaRunning[playerid] = true;
    GachaFrame[playerid]     = 0;

    ShowGachaSpin(playerid);
    GachaTimer[playerid]     = SetTimerEx("GachaSpinTick", GACHA_SPIN_SPEED, true, "d", playerid);
    GachaStopTimer[playerid] = SetTimerEx("GachaStop", GACHA_DURATION, false, "d", playerid);
    return 1;
}

CMD:myticket(playerid, params[])
{
    if(gettime() > GachaBuyReset[playerid])
        GachaBuyCount[playerid] = 0;

    new msg[128];
    format(msg, sizeof(msg), "[Gacha] Tickets: {FFFF00}%d {FFFFFF}| Bought this period: {FFFF00}%d/%d",
        TiketGacha[playerid], GachaBuyCount[playerid], GACHA_BUY_LIMIT);
    SendClientMessage(playerid, COLOR_GACHA, msg);
    return 1;
}

CMD:settiketgacha(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 5)
        return PermissionError(playerid);

    new targetid, amount;
    if(sscanf(params, "ud", targetid, amount))
        return Usage(playerid, "/settiketgacha [id/name] [amount]");

    if(!IsPlayerConnected(targetid))
        return Error(playerid, "Player not found!");

    TiketGacha[targetid] = amount;
    new msg[128];
    format(msg, sizeof(msg), "[Gacha] Set {FFFF00}%s{FFFFFF} tickets to %d.", AccountData[targetid][pName], amount);
    SendClientMessage(playerid, COLOR_GACHA_OK, msg);
    Servers(targetid, "An admin set your gacha tickets to %d.", amount);
    return 1;
}

CMD:givetiketgacha(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 5)
        return PermissionError(playerid);

    new targetid, amount;
    if(sscanf(params, "ud", targetid, amount))
        return Usage(playerid, "/givetiketgacha [id/name] [amount]");

    if(!IsPlayerConnected(targetid))
        return Error(playerid, "Player not found!");

    TiketGacha[targetid] += amount;
    new msg[128];
    format(msg, sizeof(msg), "[Gacha] Gave {FFFF00}%d ticket(s){FFFFFF} to %s. Total: %d.",
        amount, AccountData[targetid][pName], TiketGacha[targetid]);
    SendClientMessage(playerid, COLOR_GACHA_OK, msg);
    Servers(targetid, "An admin gave you %d gacha ticket(s)! Total: %d.", amount, TiketGacha[targetid]);
    return 1;
}

CMD:createtiketshop(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 5)
        return PermissionError(playerid);

    if(gShopCount >= MAX_GACHA_SHOP)
        return Error(playerid, "Maximum gacha shops reached!");

    new price;
    if(sscanf(params, "d", price) || price <= 0)
        return Usage(playerid, "/createtiketshop [price]");

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    // Store as PVar
    SetPVarInt(playerid, "GS_Price", price);
    SetPVarFloat(playerid, "GS_X", x);
    SetPVarFloat(playerid, "GS_Y", y);
    SetPVarFloat(playerid, "GS_Z", z);

    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `gacha_shop` (`price`, `x`, `y`, `z`) VALUES (%d, '%f', '%f', '%f')",
        price, x, y, z);
    mysql_tquery(g_SQL, query, "OnGachaShopInserted", "d", playerid);

    new dbgmsg[128];
    format(dbgmsg, sizeof(dbgmsg), "[Gacha] Running query: %s", query);
    print(dbgmsg);
    SendClientMessage(playerid, COLOR_GACHA, "[Gacha] Creating shop, please wait...");
    return 1;
}

CMD:edittiket(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 5)
        return PermissionError(playerid);

    new shopdbid;
    if(sscanf(params, "d", shopdbid))
        return Usage(playerid, "/edittiket [shop id]");

    new found = -1;
    for(new i = 0; i < gShopCount; i++)
    {
        if(GachaShop[i][gs_active] && GachaShop[i][gs_id] == shopdbid)
        {
            found = i;
            break;
        }
    }

    if(found == -1)
        return Error(playerid, "Shop ID not found! Use /listtiketshop to see all IDs.");

    GachaEditShop[playerid] = found;

    new header[64];
    format(header, sizeof(header), "{00E5FF}[ Edit Shop ID: %d | Price: $%d ]", GachaShop[found][gs_id], GachaShop[found][gs_price]);

    ShowPlayerDialog(playerid, DIALOG_EDIT_TIKET, DIALOG_STYLE_LIST,
        header,
        "Move to my location\nChange price\nDelete shop",
        "Select", "Cancel");
    return 1;
}

CMD:listtiketshop(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 5)
        return PermissionError(playerid);

    if(gShopCount == 0)
        return SendClientMessage(playerid, COLOR_GACHA_ERR, "[Gacha] No shops yet. Use /createtiketshop [price].");

    SendClientMessage(playerid, COLOR_GACHA, "[Gacha] ======= Gacha Shop List =======");
    for(new i = 0; i < gShopCount; i++)
    {
        if(!GachaShop[i][gs_active]) continue;
        new msg[128];
        format(msg, sizeof(msg), "  ID: %d | Price: $%d | Pos: %.1f, %.1f, %.1f",
            GachaShop[i][gs_id], GachaShop[i][gs_price],
            GachaShop[i][gs_x], GachaShop[i][gs_y], GachaShop[i][gs_z]);
        SendClientMessage(playerid, 0xFFFFFFFF, msg);
    }
    return 1;
}

// Reset buy limit for a specific player (for testing)
CMD:resettiketshop(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 5)
        return PermissionError(playerid);

    new targetid;
    if(sscanf(params, "u", targetid))
    {
        // No target = reset self
        GachaBuyCount[playerid] = 0;
        GachaBuyReset[playerid] = 0;
        SendClientMessage(playerid, COLOR_GACHA_OK, "[Gacha] Your ticket buy limit has been reset.");
        return 1;
    }

    if(!IsPlayerConnected(targetid))
        return Error(playerid, "Player not found!");

    GachaBuyCount[targetid] = 0;
    GachaBuyReset[targetid] = 0;

    new msg[128];
    format(msg, sizeof(msg), "[Gacha] Reset ticket buy limit for %s.", AccountData[targetid][pName]);
    SendClientMessage(playerid, COLOR_GACHA_OK, msg);
    Servers(targetid, "Your gacha ticket buy limit has been reset by an admin.");
    return 1;
}
