#include <YSI\y_hooks>

/*
    Sweeper Job System
    - 3 routes with checkpoints
    - Vehicle model 574
    - Pay per checkpoint (route 1: $1000, route 2: $2000, route 3: $3500)
    - 5 minute cooldown after job done
    - Countdown timer if player exits vehicle
    - MySQL for saving spawn/checkpoint/finish locations
*/

// ============================================================
// DEFINES
// ============================================================
#define DIALOG_SWEEPER_ROUTE    9810
#define MAX_SWEEPER_ROUTES      3
#define MAX_SWEEPER_CP          50
#define SWEEPER_VEHICLE_MODEL   574
#define SWEEPER_EXIT_COUNTDOWN  10
#define SWEEPER_COOLDOWN        300     // 5 minutes in seconds

#define COLOR_SWEEPER           0x00E5FFFF
#define COLOR_SWEEPER_ERR       0xFF4444FF
#define COLOR_SWEEPER_OK        0x44FF44FF

// ============================================================
// ROUTE DATA
// ============================================================
enum E_SWEEPER_ROUTE {
    sr_pay,                         // pay per checkpoint
    sr_cp_count,                    // total checkpoints set
    Float:sr_spawn_x,
    Float:sr_spawn_y,
    Float:sr_spawn_z,
    Float:sr_spawn_a,
    Float:sr_finish_x,
    Float:sr_finish_y,
    Float:sr_finish_z,
    Float:sr_cp_x[MAX_SWEEPER_CP],
    Float:sr_cp_y[MAX_SWEEPER_CP],
    Float:sr_cp_z[MAX_SWEEPER_CP],
    bool:sr_spawn_set,
    bool:sr_finish_set,
    sr_vehicle                      // spawned vehicle id
};

new SweeperRoute[MAX_SWEEPER_ROUTES][E_SWEEPER_ROUTE];

// ============================================================
// PLAYER DATA
// ============================================================
new bool:IsOnSweeper[MAX_PLAYERS];
new SweeperPlayerRoute[MAX_PLAYERS];    // which route player is on (0-2)
new SweeperPlayerCP[MAX_PLAYERS];       // current checkpoint index
new SweeperVehicle[MAX_PLAYERS];        // vehicle id player is using
new SweeperCooldown[MAX_PLAYERS];       // timestamp when cooldown expires
new SweeperCountdown[MAX_PLAYERS];      // exit countdown value
new SweeperCountdownTimer[MAX_PLAYERS]; // timer id for countdown
new Text3D:SweeperLabel[MAX_PLAYERS];   // 3D text above head

// Pickup & label for spawn points
new SweeperSpawnPickup[MAX_SWEEPER_ROUTES];
new Text3D:SweeperSpawnLabel[MAX_SWEEPER_ROUTES];

// ============================================================
// FORWARD
// ============================================================
forward SweeperCountdownTick(playerid);
forward OnSweeperDataLoaded();
forward OnSweeperSpawnSaved(routeid);
forward OnSweeperFinishSaved(routeid);
forward OnSweeperCPSaved(routeid, cpidx);

// ============================================================
// HELPER: Spawn vehicle for route
// ============================================================
SpawnSweeperVehicle(routeid)
{
    if(!SweeperRoute[routeid][sr_spawn_set]) return;
    if(SweeperRoute[routeid][sr_vehicle] != INVALID_VEHICLE_ID)
        DestroyVehicle(SweeperRoute[routeid][sr_vehicle]);

    SweeperRoute[routeid][sr_vehicle] = CreateVehicle(
        SWEEPER_VEHICLE_MODEL,
        SweeperRoute[routeid][sr_spawn_x],
        SweeperRoute[routeid][sr_spawn_y],
        SweeperRoute[routeid][sr_spawn_z],
        SweeperRoute[routeid][sr_spawn_a],
        3, 3, -1
    );

    new plate[16];
    format(plate, sizeof(plate), "SWEEP-%d", routeid + 1);
    SetVehicleNumberPlate(SweeperRoute[routeid][sr_vehicle], plate);
}

// ============================================================
// HELPER: Create spawn label + pickup
// ============================================================
CreateSweeperSpawnLabel(routeid)
{
    if(!SweeperRoute[routeid][sr_spawn_set]) return;

    if(SweeperSpawnLabel[routeid] != Text3D:INVALID_3DTEXT_ID)
        DestroyDynamic3DTextLabel(SweeperSpawnLabel[routeid]);
    if(SweeperSpawnPickup[routeid] != -1)
        DestroyDynamicPickup(SweeperSpawnPickup[routeid]);

    new lstr[128];
    format(lstr, sizeof(lstr),
        "[Sweeper Job]\nRoute %d | Pay: {FFFF00}$%d/checkpoint\n{FFFFFF}Enter vehicle to start",
        routeid + 1, SweeperRoute[routeid][sr_pay]);

    SweeperSpawnLabel[routeid] = CreateDynamic3DTextLabel(
        lstr, 0xFFFFFFFF,
        SweeperRoute[routeid][sr_spawn_x],
        SweeperRoute[routeid][sr_spawn_y],
        SweeperRoute[routeid][sr_spawn_z] + 1.0,
        15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0
    );

    SweeperSpawnPickup[routeid] = CreateDynamicPickup(
        1239, 1,
        SweeperRoute[routeid][sr_spawn_x],
        SweeperRoute[routeid][sr_spawn_y],
        SweeperRoute[routeid][sr_spawn_z],
        -1, -1, -1, 10.0
    );
}

// ============================================================
// HELPER: Show next checkpoint
// ============================================================
ShowSweeperCheckpoint(playerid)
{
    new routeid = SweeperPlayerRoute[playerid];
    new cpidx   = SweeperPlayerCP[playerid];

    if(cpidx >= SweeperRoute[routeid][sr_cp_count])
    {
        // All checkpoints done - show finish
        if(SweeperRoute[routeid][sr_finish_set])
        {
            SetPlayerCheckpoint(playerid,
                SweeperRoute[routeid][sr_finish_x],
                SweeperRoute[routeid][sr_finish_y],
                SweeperRoute[routeid][sr_finish_z],
                5.0);
        }
    }
    else
    {
        SetPlayerCheckpoint(playerid,
            SweeperRoute[routeid][sr_cp_x][cpidx],
            SweeperRoute[routeid][sr_cp_y][cpidx],
            SweeperRoute[routeid][sr_cp_z][cpidx],
            5.0);
    }
}

// ============================================================
// HELPER: Start countdown when player exits vehicle
// ============================================================
StartSweeperCountdown(playerid)
{
    SweeperCountdown[playerid] = SWEEPER_EXIT_COUNTDOWN;
    SweeperCountdownTimer[playerid] = SetTimerEx("SweeperCountdownTick", 1000, true, "d", playerid);

    new msg[64];
    format(msg, sizeof(msg), "~r~Return to vehicle: ~w~%d", SweeperCountdown[playerid]);
    GameTextForPlayer(playerid, msg, 1500, 3);

    // 3D label above head
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    if(SweeperLabel[playerid] != Text3D:INVALID_3DTEXT_ID)
        DestroyDynamic3DTextLabel(SweeperLabel[playerid]);

    new lstr[32];
    format(lstr, sizeof(lstr), "{FF4444}Return: %d", SweeperCountdown[playerid]);
    SweeperLabel[playerid] = CreateDynamic3DTextLabel(lstr, 0xFF4444FF, x, y, z + 1.5, 10.0, playerid, INVALID_VEHICLE_ID, 1, 0, 0);
}

StopSweeperCountdown(playerid)
{
    if(SweeperCountdownTimer[playerid] != -1)
    {
        KillTimer(SweeperCountdownTimer[playerid]);
        SweeperCountdownTimer[playerid] = -1;
    }
    SweeperCountdown[playerid] = 0;
    if(SweeperLabel[playerid] != Text3D:INVALID_3DTEXT_ID)
    {
        DestroyDynamic3DTextLabel(SweeperLabel[playerid]);
        SweeperLabel[playerid] = Text3D:INVALID_3DTEXT_ID;
    }
}

// ============================================================
// HELPER: Stop job, reset player
// ============================================================
StopSweeperJob(playerid, bool:failed)
{
    StopSweeperCountdown(playerid);
    DisablePlayerCheckpoint(playerid);
    IsOnSweeper[playerid]  = false;

    // Respawn vehicle at spawn point
    new routeid = SweeperPlayerRoute[playerid];
    SpawnSweeperVehicle(routeid);

    if(failed)
    {
        SendClientMessage(playerid, COLOR_SWEEPER_ERR, "[Sweeper] You left the vehicle! Job cancelled and vehicle returned to spawn.");
    }
}

// ============================================================
// TIMER: Countdown tick
// ============================================================
public SweeperCountdownTick(playerid)
{
    // Check if player is back in sweeper vehicle
    if(GetPlayerVehicleID(playerid) == SweeperVehicle[playerid])
    {
        StopSweeperCountdown(playerid);
        return 1;
    }

    SweeperCountdown[playerid]--;

    // Update 3D label
    if(SweeperLabel[playerid] != Text3D:INVALID_3DTEXT_ID)
    {
        new lstr[32];
        format(lstr, sizeof(lstr), "{FF4444}Return: %d", SweeperCountdown[playerid]);
        UpdateDynamic3DTextLabelText(SweeperLabel[playerid], 0xFF4444FF, lstr);
    }

    new msg[64];
    format(msg, sizeof(msg), "~r~Return to vehicle: ~w~%d", SweeperCountdown[playerid]);
    GameTextForPlayer(playerid, msg, 1500, 3);

    if(SweeperCountdown[playerid] <= 0)
    {
        StopSweeperJob(playerid, true);
    }
    return 1;
}

// ============================================================
// DATABASE CALLBACKS
// ============================================================
public OnSweeperDataLoaded()
{
    new rows = cache_num_rows();
    for(new i = 0; i < rows; i++)
    {
        new routeid;
        cache_get_value_name_int(i, "routeid", routeid);
        if(routeid < 0 || routeid >= MAX_SWEEPER_ROUTES) continue;

        new rtype[16];
        cache_get_value_name(i, "type", rtype);

        new Float:x, Float:y, Float:z, Float:a;
        cache_get_value_name_float(i, "x", x);
        cache_get_value_name_float(i, "y", y);
        cache_get_value_name_float(i, "z", z);
        cache_get_value_name_float(i, "a", a);

        if(!strcmp(rtype, "spawn"))
        {
            SweeperRoute[routeid][sr_spawn_x]   = x;
            SweeperRoute[routeid][sr_spawn_y]   = y;
            SweeperRoute[routeid][sr_spawn_z]   = z;
            SweeperRoute[routeid][sr_spawn_a]   = a;
            SweeperRoute[routeid][sr_spawn_set] = true;
            SpawnSweeperVehicle(routeid);
            CreateSweeperSpawnLabel(routeid);
        }
        else if(!strcmp(rtype, "finish"))
        {
            SweeperRoute[routeid][sr_finish_x]   = x;
            SweeperRoute[routeid][sr_finish_y]   = y;
            SweeperRoute[routeid][sr_finish_z]   = z;
            SweeperRoute[routeid][sr_finish_set] = true;
        }
        else if(!strcmp(rtype, "checkpoint"))
        {
            new cpidx = SweeperRoute[routeid][sr_cp_count];
            if(cpidx < MAX_SWEEPER_CP)
            {
                SweeperRoute[routeid][sr_cp_x][cpidx] = x;
                SweeperRoute[routeid][sr_cp_y][cpidx] = y;
                SweeperRoute[routeid][sr_cp_z][cpidx] = z;
                SweeperRoute[routeid][sr_cp_count]++;
            }
        }
    }
    printf("[Sweeper] Data loaded. Route 1: %d CPs | Route 2: %d CPs | Route 3: %d CPs",
        SweeperRoute[0][sr_cp_count],
        SweeperRoute[1][sr_cp_count],
        SweeperRoute[2][sr_cp_count]);
    return 1;
}

public OnSweeperSpawnSaved(routeid)
{
    printf("[Sweeper] Route %d spawn saved to DB.", routeid + 1);
    return 1;
}

public OnSweeperFinishSaved(routeid)
{
    printf("[Sweeper] Route %d finish saved to DB.", routeid + 1);
    return 1;
}

public OnSweeperCPSaved(routeid, cpidx)
{
    printf("[Sweeper] Route %d checkpoint %d saved.", routeid + 1, cpidx + 1);
    return 1;
}

// ============================================================
// HOOKS
// ============================================================
hook OnGameModeInit()
{
    // Init route pay
    SweeperRoute[0][sr_pay] = 1000;
    SweeperRoute[1][sr_pay] = 2000;
    SweeperRoute[2][sr_pay] = 3500;

    // Init vehicles
    for(new i = 0; i < MAX_SWEEPER_ROUTES; i++)
    {
        SweeperRoute[i][sr_vehicle]     = INVALID_VEHICLE_ID;
        SweeperRoute[i][sr_cp_count]    = 0;
        SweeperRoute[i][sr_spawn_set]   = false;
        SweeperRoute[i][sr_finish_set]  = false;
        SweeperSpawnPickup[i]           = -1;
        SweeperSpawnLabel[i]            = Text3D:INVALID_3DTEXT_ID;
    }

    // Create table & load data
    mysql_query(g_SQL,
        "CREATE TABLE IF NOT EXISTS `sweeper_data` (`id` INT AUTO_INCREMENT PRIMARY KEY, `routeid` INT, `type` VARCHAR(16), `x` FLOAT, `y` FLOAT, `z` FLOAT, `a` FLOAT DEFAULT 0)",
        false);
    mysql_tquery(g_SQL, "SELECT * FROM `sweeper_data` ORDER BY `id` ASC", "OnSweeperDataLoaded", "");

    print("[Sweeper] Sweeper job system loaded!");
    return 1;
}

hook OnPlayerConnect(playerid)
{
    IsOnSweeper[playerid]           = false;
    SweeperPlayerRoute[playerid]    = -1;
    SweeperPlayerCP[playerid]       = 0;
    SweeperVehicle[playerid]        = INVALID_VEHICLE_ID;
    SweeperCooldown[playerid]       = 0;
    SweeperCountdown[playerid]      = 0;
    SweeperCountdownTimer[playerid] = -1;
    SweeperLabel[playerid]          = Text3D:INVALID_3DTEXT_ID;
    return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
    if(IsOnSweeper[playerid])
        StopSweeperJob(playerid, true);
    return 1;
}

hook OnPlayerStateChange(playerid, newstate, oldstate)
{
    if(!IsOnSweeper[playerid]) return 1;

    // Player entered vehicle
    if(newstate == PLAYER_STATE_DRIVER)
    {
        if(GetPlayerVehicleID(playerid) == SweeperVehicle[playerid])
            StopSweeperCountdown(playerid);
    }
    // Player exited vehicle
    if(oldstate == PLAYER_STATE_DRIVER && newstate == PLAYER_STATE_ONFOOT)
    {
        if(SweeperCountdownTimer[playerid] == -1)
            StartSweeperCountdown(playerid);
    }
    return 1;
}

hook OnPlayerEnterCheckpoint(playerid)
{
    if(!IsOnSweeper[playerid]) return 1;
    if(GetPlayerVehicleID(playerid) != SweeperVehicle[playerid]) return 1;

    new routeid = SweeperPlayerRoute[playerid];
    new cpidx   = SweeperPlayerCP[playerid];

    // Check if this is finish checkpoint
    if(cpidx >= SweeperRoute[routeid][sr_cp_count])
    {
        // JOB DONE!
        DisablePlayerCheckpoint(playerid);
        IsOnSweeper[playerid] = false;
        SweeperCooldown[playerid] = gettime() + SWEEPER_COOLDOWN;

        new total = SweeperRoute[routeid][sr_cp_count] * SweeperRoute[routeid][sr_pay];
        GiveMoney(playerid, total);

        new msg[128];
        format(msg, sizeof(msg), "[Sweeper] Job complete! Route %d | %d checkpoints | Earned: {FFFF00}$%d",
            routeid + 1, SweeperRoute[routeid][sr_cp_count], total);
        SendClientMessage(playerid, COLOR_SWEEPER_OK, msg);
        SendClientMessage(playerid, COLOR_SWEEPER, "[Sweeper] Vehicle returned to spawn. Cooldown: 5 minutes.");

        // Respawn vehicle
        SpawnSweeperVehicle(routeid);
        return 1;
    }

    // Normal checkpoint
    GiveMoney(playerid, SweeperRoute[routeid][sr_pay]);
    SweeperPlayerCP[playerid]++;

    new msg[96];
    format(msg, sizeof(msg), "[Sweeper] Checkpoint %d/%d | +{FFFF00}$%d",
        cpidx + 1, SweeperRoute[routeid][sr_cp_count], SweeperRoute[routeid][sr_pay]);
    SendClientMessage(playerid, COLOR_SWEEPER_OK, msg);

    ShowSweeperCheckpoint(playerid);
    return 1;
}

public OnPlayerPickUpDynamicPickup(playerid, pickupid)
{
    for(new i = 0; i < MAX_SWEEPER_ROUTES; i++)
    {
        if(SweeperSpawnPickup[i] != pickupid) continue;
        if(!SweeperRoute[i][sr_spawn_set]) continue;

        // Check cooldown
        if(gettime() < SweeperCooldown[playerid])
        {
            new diff = SweeperCooldown[playerid] - gettime();
            new msg[96];
            format(msg, sizeof(msg), "[Sweeper] Cooldown active. Wait %d minute(s) %d second(s).", diff / 60, diff % 60);
            return SendClientMessage(playerid, COLOR_SWEEPER_ERR, msg);
        }

        if(IsOnSweeper[playerid])
            return SendClientMessage(playerid, COLOR_SWEEPER_ERR, "[Sweeper] You are already on a sweeper job!");

        // Show route selection dialog
        new info[512];
        format(info, sizeof(info),
            "Route\tPay per CP\tCheckpoints\n"
            "Route 1\t$%d\t%d CPs\n"
            "Route 2\t$%d\t%d CPs\n"
            "Route 3\t$%d\t%d CPs",
            SweeperRoute[0][sr_pay], SweeperRoute[0][sr_cp_count],
            SweeperRoute[1][sr_pay], SweeperRoute[1][sr_cp_count],
            SweeperRoute[2][sr_pay], SweeperRoute[2][sr_cp_count]);

        SetPVarInt(playerid, "SweeperPickupRoute", i);
        ShowPlayerDialog(playerid, DIALOG_SWEEPER_ROUTE, DIALOG_STYLE_TABLIST_HEADERS,
            "{00E5FF}[ Sweeper Job - Choose Route ]",
            info,
            "Start", "Cancel");
        break;
    }
    return 1;
}

hook OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    if(dialogid == DIALOG_SWEEPER_ROUTE)
    {
        if(!response) return 1;

        new routeid = listitem; // 0, 1, or 2

        if(!SweeperRoute[routeid][sr_spawn_set])
            return SendClientMessage(playerid, COLOR_SWEEPER_ERR, "[Sweeper] This route spawn is not set yet!");

        if(!SweeperRoute[routeid][sr_finish_set])
            return SendClientMessage(playerid, COLOR_SWEEPER_ERR, "[Sweeper] This route finish is not set yet!");

        if(SweeperRoute[routeid][sr_cp_count] == 0)
            return SendClientMessage(playerid, COLOR_SWEEPER_ERR, "[Sweeper] This route has no checkpoints set yet!");

        if(SweeperRoute[routeid][sr_vehicle] == INVALID_VEHICLE_ID)
            return SendClientMessage(playerid, COLOR_SWEEPER_ERR, "[Sweeper] Vehicle not available! Try again.");

        // Start job
        IsOnSweeper[playerid]        = true;
        SweeperPlayerRoute[playerid] = routeid;
        SweeperPlayerCP[playerid]    = 0;
        SweeperVehicle[playerid]     = SweeperRoute[routeid][sr_vehicle];

        // Teleport player into vehicle
        PutPlayerInVehicle(playerid, SweeperRoute[routeid][sr_vehicle], 0);
        ShowSweeperCheckpoint(playerid);

        new msg[128];
        format(msg, sizeof(msg), "[Sweeper] Route %d started! %d checkpoints | $%d per checkpoint. Good luck!",
            routeid + 1, SweeperRoute[routeid][sr_cp_count], SweeperRoute[routeid][sr_pay]);
        SendClientMessage(playerid, COLOR_SWEEPER_OK, msg);
        return 1;
    }
    return 0;
}

// ============================================================
// ADMIN COMMANDS
// ============================================================

// Set spawn location for a route
CMD:csweeper(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 5)
        return PermissionError(playerid);

    new routeid;
    if(sscanf(params, "d", routeid) || routeid < 1 || routeid > 3)
        return Usage(playerid, "/csweeper [1/2/3]");

    routeid--; // convert to 0-based

    new Float:x, Float:y, Float:z, Float:a;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, a);

    SweeperRoute[routeid][sr_spawn_x]   = x;
    SweeperRoute[routeid][sr_spawn_y]   = y;
    SweeperRoute[routeid][sr_spawn_z]   = z;
    SweeperRoute[routeid][sr_spawn_a]   = a;
    SweeperRoute[routeid][sr_spawn_set] = true;

    // Delete old and re-insert
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "DELETE FROM `sweeper_data` WHERE `routeid`=%d AND `type`='spawn'", routeid);
    mysql_tquery(g_SQL, query);

    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `sweeper_data` (`routeid`,`type`,`x`,`y`,`z`,`a`) VALUES (%d,'spawn','%f','%f','%f','%f')",
        routeid, x, y, z, a);
    mysql_tquery(g_SQL, query, "OnSweeperSpawnSaved", "d", routeid);

    // Respawn vehicle and label
    SpawnSweeperVehicle(routeid);
    CreateSweeperSpawnLabel(routeid);

    new msg[96];
    format(msg, sizeof(msg), "[Sweeper] Route %d spawn set at your location!", routeid + 1);
    SendClientMessage(playerid, COLOR_SWEEPER_OK, msg);
    return 1;
}

// Set finish location for a route
CMD:fsweeper(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 5)
        return PermissionError(playerid);

    new routeid;
    if(sscanf(params, "d", routeid) || routeid < 1 || routeid > 3)
        return Usage(playerid, "/fsweeper [1/2/3]");

    routeid--;

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    SweeperRoute[routeid][sr_finish_x]   = x;
    SweeperRoute[routeid][sr_finish_y]   = y;
    SweeperRoute[routeid][sr_finish_z]   = z;
    SweeperRoute[routeid][sr_finish_set] = true;

    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "DELETE FROM `sweeper_data` WHERE `routeid`=%d AND `type`='finish'", routeid);
    mysql_tquery(g_SQL, query);

    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `sweeper_data` (`routeid`,`type`,`x`,`y`,`z`) VALUES (%d,'finish','%f','%f','%f')",
        routeid, x, y, z);
    mysql_tquery(g_SQL, query, "OnSweeperFinishSaved", "d", routeid);

    new msg[96];
    format(msg, sizeof(msg), "[Sweeper] Route %d finish set at your location!", routeid + 1);
    SendClientMessage(playerid, COLOR_SWEEPER_OK, msg);
    return 1;
}

// Add checkpoint for a route
CMD:scpsweeper(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 5)
        return PermissionError(playerid);

    new routeid;
    if(sscanf(params, "d", routeid) || routeid < 1 || routeid > 3)
        return Usage(playerid, "/scpsweeper [1/2/3]");

    routeid--;

    if(SweeperRoute[routeid][sr_cp_count] >= MAX_SWEEPER_CP)
    {
        new msg[96];
        format(msg, sizeof(msg), "[Sweeper] Route %d has reached the maximum of %d checkpoints!", routeid + 1, MAX_SWEEPER_CP);
        return SendClientMessage(playerid, COLOR_SWEEPER_ERR, msg);
    }

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    new cpidx = SweeperRoute[routeid][sr_cp_count];
    SweeperRoute[routeid][sr_cp_x][cpidx] = x;
    SweeperRoute[routeid][sr_cp_y][cpidx] = y;
    SweeperRoute[routeid][sr_cp_z][cpidx] = z;
    SweeperRoute[routeid][sr_cp_count]++;

    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `sweeper_data` (`routeid`,`type`,`x`,`y`,`z`) VALUES (%d,'checkpoint','%f','%f','%f')",
        routeid, x, y, z);
    mysql_tquery(g_SQL, query, "OnSweeperCPSaved", "dd", routeid, cpidx);

    new msg[96];
    format(msg, sizeof(msg), "[Sweeper] Route %d checkpoint %d/%d added at your location!",
        routeid + 1, cpidx + 1, MAX_SWEEPER_CP);
    SendClientMessage(playerid, COLOR_SWEEPER_OK, msg);
    return 1;
}

// Clear all checkpoints for a route (reset)
CMD:clrscpsweeper(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 5)
        return PermissionError(playerid);

    new routeid;
    if(sscanf(params, "d", routeid) || routeid < 1 || routeid > 3)
        return Usage(playerid, "/clrscpsweeper [1/2/3]");

    routeid--;

    SweeperRoute[routeid][sr_cp_count] = 0;

    new query[128];
    mysql_format(g_SQL, query, sizeof(query),
        "DELETE FROM `sweeper_data` WHERE `routeid`=%d AND `type`='checkpoint'", routeid);
    mysql_tquery(g_SQL, query);

    new msg[96];
    format(msg, sizeof(msg), "[Sweeper] All checkpoints for Route %d cleared!", routeid + 1);
    SendClientMessage(playerid, COLOR_SWEEPER_OK, msg);
    return 1;
}

// Info about all routes
CMD:sweepinfo(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 5)
        return PermissionError(playerid);

    SendClientMessage(playerid, COLOR_SWEEPER, "[Sweeper] ======= Route Info =======");
    for(new i = 0; i < MAX_SWEEPER_ROUTES; i++)
    {
        new msg[128];
        format(msg, sizeof(msg), "  Route %d | Pay: $%d | CPs: %d/%d | Spawn: %s | Finish: %s",
            i + 1,
            SweeperRoute[i][sr_pay],
            SweeperRoute[i][sr_cp_count], MAX_SWEEPER_CP,
            SweeperRoute[i][sr_spawn_set]  ? "SET" : "NOT SET",
            SweeperRoute[i][sr_finish_set] ? "SET" : "NOT SET");
        SendClientMessage(playerid, 0xFFFFFFFF, msg);
    }
    return 1;
}
