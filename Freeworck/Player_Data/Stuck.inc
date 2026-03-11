CMD:stuck(playerid, params[])
{
    if((gettime() - pData[playerid][pStuck]) < 60) return Error(playerid, "Tunggu 1 menit untuk mengulangi pelaporan.");
    Dialog_Show(playerid, Stuckk, DIALOG_STYLE_LIST, "Stuck", "Wrong virtual world id.\nWrong interior id.\nStuck inside house/business/etc\nStuck at blueberry\nDeath without reason\nFreeze without reason", "Report", "Close");
    return 1;
}

Dialog:Stuckk(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        new Float:x, Float:y, Float:z;
        GetPlayerPos(playerid, x, y, z);
        switch(listitem)
        {
            case 0: SendAdminMessage(TOMATO, "STUCK: [%d] %s ( %.19s )  current vw: [ %d ] | location: [%s] | jailed: [%s].", playerid, ReturnName2(playerid), inputtext, GetPlayerVirtualWorld(playerid), GetLocation(x, y, z), (!pData[playerid][pJailTime]) ? ("No") : ("Yes")), SetPVarInt(playerid, "stuckHelp", 1);
            case 1: SendAdminMessage(TOMATO, "STUCK: [%d] %s ( %.14s )  current interior: [ %d ] | location: [%s] | jailed: [%s].", playerid, ReturnName2(playerid), inputtext, GetPlayerInterior(playerid), GetLocation(x, y, z), (!pData[playerid][pJailTime]) ? ("No") : ("Yes")), SetPVarInt(playerid, "stuckHelp", 2);
            case 2: SendAdminMessage(TOMATO, "STUCK: [%d] %s ( %s )  current vw/int: [ %d/%d ] | location: [%s] | jailed: [%s].", playerid, ReturnName2(playerid), inputtext, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid), GetLocation(x,y,z), (!pData[playerid][pJailTime]) ? ("No") : ("Yes")), SetPVarInt(playerid, "stuckHelp", 3);
            case 3: SendAdminMessage(TOMATO, "STUCK: [%d] %s ( %s )  curr vw/int: [ %d/%d ] | loc / curr position: [%s, %.1f|%.1f|%.1f] | jailed: [%s].", playerid, ReturnName2(playerid), inputtext, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid), GetLocation(x, y, z), x, y, z, (!pData[playerid][pJailTime]) ? ("No") : ("Yes")), SetPVarInt(playerid, "stuckHelp", 4);
            case 4: SendAdminMessage(TOMATO, "STUCK: [%d] %s ( %.5s )  curr vw/int: [ %d/%d ] | location: [%s] | injured: [%s] | jailed: [%s].", playerid, ReturnName2(playerid), inputtext, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid), GetLocation(x, y, z), (!pData[playerid][pInjured]) ? ("No") : ("Yes"), (!pData[playerid][pJailTime]) ? ("No") : ("Yes")), SetPVarInt(playerid, "stuckHelp", 5);
            case 5: SendAdminMessage(TOMATO, "STUCK: [%d] %s ( %.6s )  curr vw/int: [ %d/%d ] | freeze: [%s] | jailed: [%s].", playerid, ReturnName2(playerid), inputtext, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid), (!pData[playerid][pFreeze]) ? ("No") : ("Yes"), (!pData[playerid][pJailTime]) ? ("No") : ("Yes")), SetPVarInt(playerid, "stuckHelp", 6);
        }
        pData[playerid][pStuck] = gettime();
    }
    return 1;
}

CMD:unstuck(playerid, params[])
{
    if (pData[playerid][pAdmin] < 1)
        return PermissionError(playerid);

    static userid;
    if(sscanf(params, "u", userid)) return Usage(playerid, "/unstuck [playerid/PartOfName]");
    if (userid == INVALID_PLAYER_ID || !pData[playerid][pSpawned]) return Error(playerid, "Invalid playerid or name!");
    if((gettime() - pData[userid][pStuck]) > 60) return Error(playerid, "This player is'nt request anything.");
    pData[userid][pStuck] = (gettime()-60);

    switch (GetPVarInt(userid, "stuckHelp")) {
        case 1: 
        {
            SetPlayerVirtualWorld(userid, 0);
        }
        case 2: 
        {
            SetPlayerInterior(userid, 0);
        }
        case 3: 
        {
            pilihanspawn(userid);
            SetPlayerVirtualWorld(userid, 0);
            SetPlayerInterior(userid, 0);
        }
        case 4: 
        {
            pilihanspawn(userid);
            SetPlayerVirtualWorld(userid, 0);
            SetPlayerInterior(userid, 0);
        }
        case 5: 
        {
			SetPlayerHealth(userid, pData[playerid][pHealth]);
            AccountData[userid][pInjured] = false;
            AccountData[userid][pDead] = false;
            AccountData[userid][pInjuredTime] = 0;            
			pData[userid][pSick] = 0;
			ClearAnimations(userid);
			TogglePlayerControllable(userid, 1);
            SetPlayerArmedWeapon(userid, 0);
            ShowInjuredTextDraw(userid, false);
        }
        case 6: 
        {
            TogglePlayerControllable(userid, 1);
        }
    }

    SendCustomMessage(userid, "STUCK REQUEST","Administrator/Helper "RED_E"%s "WHITE_E"accept your stuck request.", pData[playerid][pAdminname]);
    SendAdminMessage(TOMATO, "STUCK REQUEST: %s accept %s stuck request.", pData[playerid][pAdminname], ReturnName2(userid));
    return 1;
}