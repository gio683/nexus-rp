#include <YSI_Coding\y_hooks>
#define MAX_WORKSHOP 100
#define MAX_WORKSHOP_EMPLOYEE 3
#define MAX_WORKSHOP_INT 10000

enum E_WORKSHOP
{
    WsID,
    wName[24],
    wOwner[MAX_PLAYER_NAME + 1],
    wOwnerID,
    wComp,
    wMat,
    wMoney,
    Text3D:wText,
    wPickup,
    Float:wX,
    Float:wY,
    Float:wZ,
    wStatus,
    wPrice
};
new wsData[MAX_WORKSHOP][E_WORKSHOP],
    wsEmploy[MAX_WORKSHOP][3][MAX_PLAYER_NAME + 1],
    Iterator:Workshop<MAX_WORKSHOP>;

Workshop_Refresh(id)
{
    if(id != -1)
    {
        if(IsValidDynamic3DTextLabel(wsData[id][wText]))
            DestroyDynamic3DTextLabel(wsData[id][wText]);

        if(IsValidDynamicPickup(wsData[id][wPickup]))
            DestroyDynamicPickup(wsData[id][wPickup]);

        new str[316], stats[64];
        if(wsData[id][wStatus] == 1)
        {
            stats = "{7fff00}OPEN{ffffff}";
        }
        else
        {
            stats = "{ff0000}CLOSED{ffffff}";
        }

        format(str, sizeof str,"[Workshop ID:%d]\n{ffffff}Workshop Price: {7fff00}%s{ffffff}\n{ffffff}Type '/buy' to buy this Workshop", id, FormatMoney(wsData[id][wPrice]));

        if(wsData[id][wOwnerID] != 0 || strcmp(wsData[id][wOwner], "-", true))
            format(str, sizeof str,"[Workshop ID:%d]\n{ffffff}Workshop Name: %s\n{ffffff}Workshop Owner: %s\n{ffffff}STATUS: %s\n"YELLOW_E"[Y] "WHITE_E"- Untuk Membuka Menu", id, wsData[id][wName], wsData[id][wOwner], stats);

        wsData[id][wText] = CreateDynamic3DTextLabel(str, ARWIN, wsData[id][wX], wsData[id][wY], wsData[id][wZ]+0.5, 8.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, -1, -1, -1, 8.0);
        wsData[id][wPickup] = CreateDynamicPickup(1239, 23, wsData[id][wX], wsData[id][wY], wsData[id][wZ]+0.2, 0, 0, _, 50.0);
    }
}

Workshop_Save(id)
{
    new query[2248];
    format(query, sizeof query,"UPDATE workshop SET owner='%s', ownerid='%d', name='%s', component=%d, material=%d, money=%d, posx='%f', posy='%f', posz='%f', status=%d, price=%d",
        wsData[id][wOwner],
        wsData[id][wOwnerID],
        wsData[id][wName],
        wsData[id][wComp],
        wsData[id][wMat],
        wsData[id][wMoney],
        wsData[id][wX],
        wsData[id][wY],
        wsData[id][wZ],
        wsData[id][wStatus],
        wsData[id][wPrice]);
    for(new z = 0; z < MAX_WORKSHOP_EMPLOYEE; z++)
    {
        format(query, sizeof query,"%s, employe%d='%s'", query, z, wsEmploy[id][z]);
    }
    format(query, sizeof query,"%s WHERE id = %d", query, id);
    return mysql_tquery(g_SQL, query);
}

Workshop_Reset(id)
{
    format(wsData[id][wOwner], MAX_PLAYER_NAME, "-");
    format(wsEmploy[id][0], MAX_PLAYER_NAME, "-");
    format(wsEmploy[id][1], MAX_PLAYER_NAME, "-");
    format(wsEmploy[id][2], MAX_PLAYER_NAME, "-");
    wsData[id][wOwnerID] = 0;
    wsData[id][wComp] = 0;
    wsData[id][wMat] = 0;
    wsData[id][wMoney] = 0;
    for(new z = 0; z < MAX_WORKSHOP_EMPLOYEE; z++)
    {
        format(wsEmploy[id][z], MAX_PLAYER_NAME, "-");
    }
    Workshop_Refresh(id);
}

IsWorkshopEmploye(playerid, id)
{
    if(!strcmp(wsEmploy[id][0], pData[playerid][pName], true)) return 1;
    if(!strcmp(wsEmploy[id][1], pData[playerid][pName], true)) return 1;
    if(!strcmp(wsEmploy[id][2], pData[playerid][pName], true)) return 1;
    return 0;
}

IsWorkshopOwner(playerid, id)
{
    return (wsData[id][wOwnerID] == pData[playerid][pID]) || (!strcmp(wsData[id][wOwner], pData[playerid][pName], true));
}

function LoadWorkshop()
{
    static Wsid;
    
    new rows = cache_num_rows(), owner[128], name[128];
    if(rows)
    {
        for(new i; i < rows; i++)
        {
            cache_get_value_name_int(i, "id", Wsid);
            cache_get_value_name(i, "owner", owner);
            format(wsData[Wsid][wOwner], 128, owner);            
            cache_get_value_name_int(i, "ownerid", wsData[Wsid][wOwnerID]);
            cache_get_value_name(i, "name", name);
            format(wsData[Wsid][wName], 128, name);
            cache_get_value_name_int(i, "price", wsData[Wsid][wPrice]);
            cache_get_value_name_float(i, "posx", wsData[Wsid][wX]);
            cache_get_value_name_float(i, "posy", wsData[Wsid][wY]);
            cache_get_value_name_float(i, "posz", wsData[Wsid][wZ]);
            cache_get_value_name_int(i, "component", wsData[Wsid][wComp]);
            cache_get_value_name_int(i, "material", wsData[Wsid][wMat]);
            cache_get_value_name_int(i, "money", wsData[Wsid][wMoney]);
            for(new z = 0; z < MAX_WORKSHOP_EMPLOYEE; z++)
            {
                new str[64];
                format(str, sizeof str,"employe%d", z);
                cache_get_value_name(i, str, wsEmploy[Wsid][z]);
            }
            Workshop_Refresh(Wsid);
            Iter_Add(Workshop, Wsid);
        }
        printf("[Dyanamic Workshops] %d Loaded.", rows);
    }
}

GetOwnedWorkshop(playerid)
{
    new tmpcount;
    foreach(new Wsid : Workshop)
    {
        if(!strcmp(wsData[Wsid][wOwner], pData[playerid][pName], true) || (wsData[Wsid][wOwnerID] == pData[playerid][pID]))
        {
            tmpcount++;
        }
    }
    return tmpcount;
}

ReturnPlayerWorkshopID(playerid, hslot)
{
    new tmpcount;
    if(hslot < 1 && hslot > LIMIT_PER_PLAYER) return -1;
    foreach(new Wsid : Workshop)
    {
        if(!strcmp(pData[playerid][pName], wsData[Wsid][wOwner], true) || (wsData[Wsid][wOwnerID] == pData[playerid][pID]))
        {
            tmpcount++;
            if(tmpcount == hslot)
            {
                return Wsid;
            }
        }
    }
    return -1;
}

GetAnyWorkshop()
{
    new tmpcount;
    foreach(new id : Workshop)
    {
        tmpcount++;
    }
    return tmpcount;
}

ReturnWorkshopID(slot)
{
    new tmpcount;
    if(slot < 1 && slot > MAX_WORKSHOP) return -1;
    foreach(new id : Workshop)
    {
        tmpcount++;
        if(tmpcount == slot)
        {
            return id;
        }
    }
    return -1;
}

Player_WorkshopCount(playerid)
{
    #if LIMIT_PER_PLAYER != 0
    new count;
    foreach(new i : Workshop)
    {
        if(IsWorkshopOwner(playerid, i)) count++;
    }

    return count;
    #else
    return 0;
    #endif
}

CMD:wsmenuday(playerid, params[])
{
    foreach(new id : Workshop)
    {
        if(IsPlayerInRangeOfPoint(playerid, 4.0, wsData[id][wX], wsData[id][wY], wsData[id][wZ]))
        {
            if(!IsWorkshopOwner(playerid, id) && !IsWorkshopEmploye(playerid, id))
                return Error(playerid, "You're not the Owner or Employee of this Workshop");
            
            ShowWorkshopMenu(playerid, id);
        }
    }
    return 1;
}

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
    if(PRESSED( KEY_YES ) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        foreach(new id : Workshop)
        {
            if(IsPlayerInRangeOfPoint(playerid, 4.0, wsData[id][wX], wsData[id][wY], wsData[id][wZ]))
            {
                if(!IsWorkshopOwner(playerid, id) && !IsWorkshopEmploye(playerid, id))
                    return Error(playerid, "You're not the Owner or Employee of this Workshop");
                
                ShowWorkshopMenu(playerid, id);
            }
        }
    }               
    return 1;
}

ShowWorkshopMenu(playerid, id)
{
    pData[playerid][pMenuType] = 0;
    pData[playerid][pInWs] = id;

    new str[256], vstr[64], StatusLocked[30];
    if(wsData[id][wStatus] == 1)
    {
        StatusLocked = "{FFFF00}OPEN{FFFFFF}";
    }
    else
    {
        StatusLocked = "{FF0000}CLOSE{FFFFFF}";
    }
    format(vstr, sizeof vstr,"Workshop (%s) Menu", wsData[id][wName]);
    format(str, sizeof str,"Set Workshop Name\nStatus: %s\nEmploye Menu\nComponent\t(%d/%d)\nMaterial\t(%d/%d)\nMoney\t({7fff00}%s{ffffff})",
        StatusLocked,
        wsData[id][wComp],
        MAX_WORKSHOP_INT,
        wsData[id][wMat],
        MAX_WORKSHOP_INT,
        FormatMoney(wsData[id][wMoney]));
    ShowPlayerDialog(playerid, WS_MENU, DIALOG_STYLE_LIST, vstr, str, "Select", "Cancel");
    return 1;
}
alias:createworkshop("createws")
CMD:createworkshop(playerid, params[])
{
    if(pData[playerid][pAdmin] < 5)
            return PermissionError(playerid);
    
    new query[512];
    new Wsid = Iter_Free(Workshop);
    if(Wsid == -1) return Error(playerid, "You cant create more workshop!");
    new price;
    if(sscanf(params, "d", price)) return Usage(playerid, "/createworkshop [price]");
    new totalcash[25];
    format(totalcash, sizeof totalcash,"%d00",price);
    price = strval(totalcash);
    format(wsData[Wsid][wOwner], MAX_PLAYER_NAME, "-");
    format(wsEmploy[Wsid][0], MAX_PLAYER_NAME, "-");
    format(wsEmploy[Wsid][1], MAX_PLAYER_NAME, "-");
    format(wsEmploy[Wsid][2], MAX_PLAYER_NAME, "-");
    format(wsData[Wsid][wName], 24, "-");
    GetPlayerPos(playerid, wsData[Wsid][wX], wsData[Wsid][wY], wsData[Wsid][wZ]);
    wsData[Wsid][wPrice] = price;
    wsData[Wsid][wStatus] = 0;
    wsData[Wsid][wOwnerID] = 0;

    Workshop_Refresh(Wsid);
    Iter_Add(Workshop, Wsid);

    mysql_format(g_SQL, query, sizeof(query), "INSERT INTO workshop SET id=%d, owner='%s', ownerid='%d', price=%d, posx='%f', posy='%f', posz='%f', name='%s'", Wsid, wsData[Wsid][wOwner], wsData[Wsid][wOwnerID], wsData[Wsid][wPrice], wsData[Wsid][wX], wsData[Wsid][wY], wsData[Wsid][wZ], wsData[Wsid][wName]);
    mysql_tquery(g_SQL, query, "OnWorkshopCreated", "i", Wsid);
    Info(playerid, "Created Workshop ID:%d", Wsid);
    new str[150];
    format(str,sizeof(str),"[Workshop] %s membuat workshop id %d!", GetRPName(playerid), Wsid);
    
    return 1;
}

function OnWorkshopCreated(Wsid)
{
    Workshop_Save(Wsid);
    Workshop_Refresh(Wsid);
    return 1;
}
alias:gotoworkshop("gotows")
CMD:gotoworkshop(playerid, params[])
{
    new Wsid;
    if(pData[playerid][pAdmin] < 5)
            return PermissionError(playerid);
        
    if(sscanf(params, "d", Wsid))
        return Usage(playerid, "/gotoworkshop [id]");
    if(!Iter_Contains(Workshop, Wsid)) return Error(playerid, "The Workshop you specified ID of doesn't exist.");
    SetPlayerPos(playerid, wsData[Wsid][wX], wsData[Wsid][wY], wsData[Wsid][wZ]);
    SetPlayerInterior(playerid, 0);
    SetPlayerVirtualWorld(playerid, 0);
    pData[playerid][pInDoor] = -1;
    pData[playerid][pInHouse] = -1;
    pData[playerid][pInBiz] = -1;
        
    Info(playerid, "You has teleport to Workshop id %d", Wsid);
    return 1;
}
alias:editworkshop("editws")
CMD:editworkshop(playerid, params[])
{
    static
        Wsid,
        type[24],
        string[128];

    if(pData[playerid][pAdmin] < 5)
            return PermissionError(playerid);

    if(sscanf(params, "ds[24]S()[128]", Wsid, type, string))
    {
        Usage(playerid, "/editworkshop [id] [name]");
        SendClientMessage(playerid, COLOR_YELLOW, "[NAMES]:{FFFFFF} location, status, owner, price, money, comp, mat");
        return 1;
    }
    if((Wsid < 0 || Wsid >= MAX_WORKSHOP))
        return Error(playerid, "You have specified an invalid ID.");
    if(!Iter_Contains(Workshop, Wsid)) return Error(playerid, "The Workshop you specified ID of doesn't exist.");

    if(!strcmp(type, "location", true))
    {
        GetPlayerPos(playerid, wsData[Wsid][wX], wsData[Wsid][wY], wsData[Wsid][wZ]);
        Workshop_Save(Wsid);
        Workshop_Refresh(Wsid);

        SendAdminMessage(COLOR_RED, "%s has adjusted the location of Workshop ID: %d.", pData[playerid][pAdminname], Wsid);
    }
    else if(!strcmp(type, "status", true))
    {
        new locked;

        if(sscanf(string, "d", locked))
            return Usage(playerid, "/editws [id] [locked] [0/1]");

        if(locked < 0 || locked > 1)
            return Error(playerid, "You must specify at least 0 or 1.");

        wsData[Wsid][wStatus] = locked;
        Workshop_Save(Wsid);
        Workshop_Refresh(Wsid);

        if(locked) {
            SendAdminMessage(COLOR_RED, "%s has Opened Workshop ID: %d.", pData[playerid][pAdminname], Wsid);
        }
        else {
            SendAdminMessage(COLOR_RED, "%s has Closed Workshop ID: %d.", pData[playerid][pAdminname], Wsid);
        }
    }
    else if(!strcmp(type, "price", true))
    {
        new price;

        if(sscanf(string, "d", price))
            return Usage(playerid, "/editws [id] [Price] [Amount]");

        wsData[Wsid][wPrice] = price;

        Workshop_Save(Wsid);
        Workshop_Refresh(Wsid);
        SendAdminMessage(COLOR_RED, "%s has adjusted the price of Workshop ID: %d to %d.", pData[playerid][pAdminname], Wsid, price);
    }
    else if(!strcmp(type, "money", true))
    {
        new money;

        if(sscanf(string, "d", money))
            return Usage(playerid, "/editws [id] [money] [Ammount]");

        wsData[Wsid][wMoney] = money;
        Workshop_Save(Wsid);
        Workshop_Refresh(Wsid);
        SendAdminMessage(COLOR_RED, "%s has adjusted the money of Workshop ID: %d to %s.", pData[playerid][pAdminname], Wsid, FormatMoney(money));
    }
    else if(!strcmp(type, "comp", true))
    {
        new amount;

        if(sscanf(string, "d", amount))
            return Usage(playerid, "/editws [id] [Comp] [Ammount]");

        wsData[Wsid][wComp] = amount;
        Workshop_Save(Wsid);
        Workshop_Refresh(Wsid);
        SendAdminMessage(COLOR_RED, "%s has adjusted the component of Workshop ID: %d to %d.", pData[playerid][pAdminname], Wsid, amount);
    }
    else if(!strcmp(type, "mat", true))
    {
        new amount;

        if(sscanf(string, "d", amount))
            return Usage(playerid, "/editws [id] [mat] [Ammount]");

        wsData[Wsid][wMat] = amount;
        Workshop_Save(Wsid);
        Workshop_Refresh(Wsid);
        SendAdminMessage(COLOR_RED, "%s has adjusted the material of Workshop ID: %d to %d.", pData[playerid][pAdminname], Wsid, amount);
    }
    else if(!strcmp(type, "owner", true))
    {
        new otherid;
        if(sscanf(string, "d", otherid))
            return Usage(playerid, "/editws [id] [owner] [playerid] (use '-1' to no owner/ reset)");
        if(otherid == -1)
            return format(wsData[Wsid][wOwner], MAX_PLAYER_NAME, "-");

        format(wsData[Wsid][wOwner], MAX_PLAYER_NAME, pData[otherid][pName]);
        wsData[Wsid][wOwnerID] = pData[otherid][pID];
  
        Workshop_Save(Wsid);
        Workshop_Refresh(Wsid);
        SendAdminMessage(COLOR_RED, "%s has adjusted the owner of Workshop ID: %d to %s", pData[playerid][pAdminname], Wsid, pData[otherid][pName]);
    }
    else if(!strcmp(type, "reset", true))
    {
        Workshop_Reset(Wsid);
        Workshop_Save(Wsid);
        Workshop_Refresh(Wsid);
        SendAdminMessage(COLOR_RED, "%s has reset Workshop ID: %d.", pData[playerid][pAdminname], Wsid);
    }
    else if(!strcmp(type, "delete", true))
    {
        Workshop_Reset(Wsid);
        
        DestroyDynamic3DTextLabel(wsData[Wsid][wText]);
        DestroyDynamicPickup(wsData[Wsid][wPickup]);
        
        wsData[Wsid][wX] = 0;
        wsData[Wsid][wY] = 0;
        wsData[Wsid][wZ] = 0;
        wsData[Wsid][wPrice] = 0;
        wsData[Wsid][wText] = Text3D: INVALID_3DTEXT_ID;
        wsData[Wsid][wPickup] = -1;
        
        Iter_Remove(Workshop, Wsid);
        new query[128];
        mysql_format(g_SQL, query, sizeof(query), "DELETE FROM Workshop WHERE ID=%d", Wsid);
        mysql_tquery(g_SQL, query);
        SendAdminMessage(COLOR_RED, "%s has delete Workshop ID: %d.", pData[playerid][pAdminname], Wsid);
        new str[150];
        format(str,sizeof(str),"[Workshop] %s menghapus workshop id %d!", GetRPName(playerid), Wsid);
        
    }
    return 1;
}

/*CMD:lockworkshop(playerid, params[])
{
    foreach(new Wsid : Workshop)
    {
        if(IsPlayerInRangeOfPoint(playerid, 3.5, wsData[Wsid][wX], wsData[Wsid][wY], wsData[Wsid][wZ]))
        {
            if(!IsWorkshopOwner(playerid, Wsid) && !IsWorkshopEmploye(playerid, Wsid)) return Error(playerid, "Kamu bukan pengurus Workshop ini.");
            if(!wsData[Wsid][wStatus])
            {
                wsData[Wsid][wStatus] = 1;
                Workshop_Save(Wsid);

                InfoTD_MSG(playerid, 4000, "Workshop anda berhasil ~g~Dibuka!");
                PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
            }
            else
            {
                wsData[Wsid][wStatus] = 0;
                Workshop_Save(Wsid);

                InfoTD_MSG(playerid, 4000,"Workshop anda berhasil ~r~Ditutup");
                PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
            }
            Workshop_Refresh(Wsid);
        }
    }
    return 1;
}*/
alias:myworkshop("myws")
CMD:myworkshop(playerid)
{
    if(!GetOwnedWorkshop(playerid)) return Error(playerid, "You don't have any Workshop.");
    new Wsid, _tmpstring[128], count = GetOwnedWorkshop(playerid), CMDSString[512];
    CMDSString = "";
    new lock[128];
    strcat(CMDSString,"No\tName(Status)\tLocation\n",sizeof(CMDSString));
    Loop(itt, (count + 1), 1)
    {
        Wsid = ReturnPlayerWorkshopID(playerid, itt);
        if(wsData[Wsid][wStatus] == 1)
        {
            lock = "{7FFF00}Open{ffffff}";
        }
        else
        {
            lock = "{FF0000}Closed{ffffff}";
        }
        if(itt == count)
        {
            format(_tmpstring, sizeof(_tmpstring), "%d\t%s{ffffff}(%s)\t%s{ffffff}\n", itt, wsData[Wsid][wName], lock, GetLocation(wsData[Wsid][wX], wsData[Wsid][wY], wsData[Wsid][wZ]));
        }
        else format(_tmpstring, sizeof(_tmpstring), "%d\t%s{ffffff}(%s)\t%s{ffffff}\n", itt, wsData[Wsid][wName], lock, GetLocation(wsData[Wsid][wX], wsData[Wsid][wY], wsData[Wsid][wZ]));
        strcat(CMDSString, _tmpstring);
    }
    ShowPlayerDialog(playerid, DIALOG_MY_WS, DIALOG_STYLE_TABLIST_HEADERS, "My Workshop", CMDSString, "Track", "Cancel");
    return 1;
}