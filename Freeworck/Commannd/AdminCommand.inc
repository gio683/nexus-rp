//-----------[ Admin Commands Alias ]--------------
alias:admins("admin", "helpers", "helper", "staff")

//Admin Level 6
alias:setadminlevel("makeadminlevel") 
alias:setgold("setcoin")
alias:givegold("givecoin")

// Admin Level 5
alias:sethelperlevel("makehelperlevel")
alias:setadminname("setaname")
alias:setmoney("setcash")
alias:givemoney("givecash")
alias:setbankmoney("setbmoney", "setbankcash", "setbcash")
alias:givebankmoney("givebmoney", "givebankcash", "givebcash")

//Admin Level 4
alias:setvip("settempvip", "makedonator", "setdonator", "setpremium")
alias:takemoney("finemoney", "takecash", "finecash")
alias:takegold("finegold", "takecoin", "finecoin")
alias:setfaction("makefaction")
alias:setleader("makeleader")
alias:makewarga("makewarga")

//Admin Level 3
alias:oban("offlineban")
alias:banip("ipban", "bannedip")
alias:unbanip("ipunban", "unbannedip")

//Admin Level 2
alias:afix("fixveh", "repairveh", "arepair")
alias:sethp("sethealth", "setheal")
alias:setam("setarmour", "setarmor")

//Admin Level 1
alias:acmds("ahelp", "ah")
alias:hcmds("hhelp", "hh")
alias:aitems("aitem", "ainv", "ainventory")
alias:astats("check")

//-----------[ Admin Commands ]--------------

CMD:acmds(playerid)
{
	if(pData[playerid][pAdmin] < 1)
		return PermissionError(playerid);

	new line3[5480];
    strcat(line3, ""WHITE_E"The Helper\n");
    strcat(line3, ""WHITE_E"Volunteer\n");
    strcat(line3, ""WHITE_E"Helper\n");
    strcat(line3, ""GREY_E"Staff\n");
    strcat(line3, ""WHITE_E"Administrator\n");
    strcat(line3, ""GREY_E"High Admin\n");
    strcat(line3, ""WHITE_E"Head Admin\n");
    strcat(line3, ""GREY_E"Management\n");
    strcat(line3, ""GREY_E"Co Owner\n");
	strcat(line3, ""GREY_E"Owner");
    Dialog_Show(playerid, DIALOG_ACMDS, DIALOG_STYLE_LIST, "Nexus Roleplay "WHITE_E"- Admin Help", line3, "Pilih", "Batal");
	return 1;
}


CMD:dutytime(playerid, params[])
{
    if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "Kamu belum login.");
    if(CheckAdmin(playerid, 7)) return PermissionError(playerid);

    new string[800];
    mysql_format(g_SQL, string, sizeof(string), "SELECT username, admin, dutytime FROM players WHERE admin > '0' ORDER BY dutytime DESC");
    mysql_tquery(g_SQL, string, "ShowDutyTime", "d", playerid);
    return 1;
}

Function:ShowDutyTime(playerid)
{
    new sub[200], string[3000];
    format(sub, sizeof(sub), "Username\tAdmin LV\tDuty Time\n");
    strcat(string, sub);

    for(new i, x = cache_num_rows(); i < x; i++)
    {
        new username[128], admin, dutytime;
        cache_get_value_name(i, "username", username);
        cache_get_value_name_int(i, "admin", admin);
        cache_get_value_name_int(i, "dutytime", dutytime);

        if(admin > 0)
        {
            format(sub, sizeof(sub), "%s\t%d\t%d Minute\n", username, admin, dutytime);
            strcat(string, sub);
        }
    }
    Dialog_Show(playerid, ShowOnly, DIALOG_STYLE_TABLIST_HEADERS, ""LIGHT_BLUE""SERVER_NAME""WHITE" - Admin DutyTime", string, "Close", "");
    return 1;
}

CMD:up(playerid, params[])
{
    if(pData[playerid][pAdmin] < 1)
        return PermissionError(playerid);

    new Float:height;
    if(sscanf(params, "f", height))
    {
        new Float:posX, Float:posY, Float:posZ;
        GetPlayerPos(playerid, posX, posY, posZ);
        SetPlayerPos(playerid, posX, posY, posZ + height);

        SendClientMessage(playerid, COLOR_YELLOW, "You jumped up successfully!");
    }
    else
    {
        SendClientMessage(playerid, COLOR_RED, "Invalid syntax. Usage: /up [height]");
    }

    return 1;
}

CMD:checkmask(playerid, params[])
{
    if(pData[playerid][pAdmin] < 2)
        return Error(playerid, "You don't have permission to use this command.");

    SendClientMessage(playerid, COLOR_GREY, "-----------------------------------------------------------");

    foreach (new i : Player) if (pData[i][pMaskOn]) 
    {

        SendClientMessageEx(playerid, COLOR_ARWIN, "MASKED: "YELLOW_E"%d "WHITE_E"(Mask %d)", i, pData[i][pMaskID]);
    }
    SendClientMessage(playerid, COLOR_GREY, "-----------------------------------------------------------");
    return 1;
}

CMD:fine(playerid, params[])
{
    new userid, amount[32], totalcash[32], reason[32];

    if(pData[playerid][pAdmin] < 7)
        return PermissionError(playerid);

    if(sscanf(params, "us[32]s[32]", userid, amount, reason))
        return Usage(playerid, "/fine [playerid/PartOfName] [money] [reason]");

    if(userid == INVALID_PLAYER_ID)
        return Error(playerid, "Player tersebut tidak login ke server.");

    if(!(0 < strval(amount) <= 100000))
        return Error(playerid, "Money is limited from 0 to100000!");
	format(totalcash, sizeof(totalcash), "%d00", strval(amount));
    TakeMoney(userid, strval(totalcash));
    Servers(userid, "Kamu didenda oleh admin "RED_E"%s "WHITE_E"sebanyak "RED_E"$%s.", pData[playerid][pAdminname], FormatMoney(strval(totalcash)));
    SendClientMessageToAllEx(TOMATO, "AdmCmd: %s was fined by %s for $%s. Reason %s.", ReturnName(userid), ReturnName(playerid), FormatMoney(strval(totalcash)), reason);
    return 1;
}

CMD:setfg(playerid, params[])
{
	if(pData[playerid][pAdmin] < 3)
			return PermissionError(playerid);

	new otherid, intid;
	if(sscanf(params, "ui", otherid, intid))
	{
	    Usage(playerid, "/setfg <ID> <FIGHT ID>");
	    SendClientMessageEx(playerid, COLOR_GRAD2, "Available fighting styles: 4, 5, 6, 7, 15, 16.");
	    return true;
	}

	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player not on!");

	SetPlayerFightingStyle(playerid, intid);
	SendCustomMessage(otherid, "FIGHT" ,""RED_E"%s "YELLOW_E"Have changed your fight style to "SBLUE_E"%d", pData[playerid][pAdminname], intid);
	SendCustomMessage(playerid, "FIGHT" ,""YELLOW_E"You've changed fight style "RED_E"%s "YELLOW_E"to "SBLUE_E"%d", ReturnName(otherid), intid);
	pData[otherid][FightStyle] = intid;
	return 1;
}

CMD:daycmd(playerid)
{
	if(pData[playerid][pAdmin] < 1)
		return PermissionError(playerid);

	new line3[5480];
	if(pData[playerid][pAdmin] >= 11)
	{
		strcat(line3, "{ff0000}[ADMIN]: {ffffff}/setadminlvl /pasardays\n\n");
	}
	strcat(line3, "\n"BLUE_E"Nexus "WHITE_E"- Anti-Cheat is actived.\n\
	"PINK_E"NOTE: All admin commands log is saved in database! | Abuse Commands? Kick And Demote Premanent!.");
	ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "Nexus - Bantuan Admin", line3, "OK","");
	return true;
}

CMD:arelease(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 5)
        return Error(playerid, "Kamu harus menjadi Admin level 5.");

	new otherid;
	if(sscanf(params, "u", otherid))
	{
	    Usage(playerid, "/arelease <ID/Name>");
	    return true;
	}

    if(otherid == INVALID_PLAYER_ID)
        return Error(playerid, "Player tersebut belum masuk!");

	if(AccountData[otherid][pArrest] == 0)
	    return Error(playerid, "The player isn't in arrest!");

	AccountData[otherid][pArrest] = 0;
	AccountData[otherid][pArrestTime] = 0;
	SetPlayerInterior(otherid, 0);
	SetPlayerVirtualWorld(otherid, 0);
	SetPlayerPositionEx(otherid, 1526.69, -1678.05, 5.89, 267.76, 2000);
	SetPlayerSpecialAction(otherid, SPECIAL_ACTION_NONE);
	return true;
}


CMD:flipcar(playerid, params[])
{
    if(pData[playerid][pAdmin] < 2)
        return PermissionError(playerid);

    new vehicleid = GetPlayerVehicleID(playerid);
    if(vehicleid > 0 && isnull(params))
    {
        FlipVehicle(vehicleid);
        Servers(playerid, "You have flipped your current vehicle.");
    }
    else
    {
        if(sscanf(params, "d", vehicleid))
            return Usage(playerid, "/flipcar [vehicle ID]");

        else if(!IsValidVehicle(vehicleid))
            return Error(playerid, "You have specified an invalid vehicle ID.");

        FlipVehicle(vehicleid);
        Servers(playerid, "You have flipped vehicle ID: %d.", vehicleid);
    }
    return 1;
}

// CMD:getucp(playerid, params[])
// {
//     if(pData[playerid][pAdmin] < 2) return PermissionError(playerid);
//     {
//         new name;
// 		if(sscanf(params, "u", name)) return Usage(playerid, "/getucp [playerid]");
// 		{
// 			if(IsPlayerConnected(name))
// 			{
// 				SendClientMessageEx(playerid, COLOR_ARWIN, "UCP: "YELLOW_E"Character: {00FFFF}%s(pid: %d) "YELLOW_E"UCP: {00FFFF}%s", ReturnName(name), pData[name][pID], charData[name][cName]);
// 			}
// 		}
// 	}
// 	return 1;
// }

CMD:ogetucp(playerid, params[])
{
   	if(pData[playerid][pAdmin] < 1)
			return PermissionError(playerid);

	new tmp[24];
	if(sscanf(params, "s[24]", tmp))
	{
	    Usage(playerid, "/ogetucp <name player>");
	    return true;
	}
	new query[255], Cache: cache, nameucp[32], id;
	mysql_format(g_SQL, query, sizeof query, "SELECT * FROM `players` WHERE `username` = '%e' LIMIT 1", tmp);
	cache = mysql_query(g_SQL, query);
	if(!cache_num_rows()) return 0;
	for(new i; i < cache_num_rows(); i++) {

        cache_get_value_name(i, "ucp", nameucp);
		cache_get_value_name_int(i, "reg_id", id);	
		SendClientMessageEx(playerid, COLOR_ARWIN, "UCP: "YELLOW_E"Character: {00FFFF}%s(pid: %d) "YELLOW_E"UCP: {00FFFF}%s", tmp, id, nameucp);
	}
	cache_delete(cache);
	return 1;
}

CMD:ahide(playerid, params[], help)
{
    if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "Kamu belum login.");

    if(pData[playerid][pAdmin] < 8)
        return PermissionError(playerid);

    if(AccountData[playerid][pAhide] == 1)
    {
        AccountData[playerid][pAhide] = 0;
        AccountData[playerid][pAdminDuty] = 0;
        SendCustomMessage(playerid, "Admin", "Admin hide duty telah {FF0000}dinonaktifkan.");
    }
    else
    {
        AccountData[playerid][pAhide] = 1;
        AccountData[playerid][pAdminDuty] = 1;
        if(AccountData[playerid][pOnDuty])
        {
            SetFactionColor(playerid);
        }
        else
        {
            SetPlayerColor(playerid, COLOR_WHITE);
        }
        SendCustomMessage(playerid, "Admin", "Admin hide duty telah {00FF00}diaktifkan.");
    }
    return 1;
}

CMD:admins(playerid, params[], help)
{
    if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "Kamu belum login.");
    new astr[1000], count = 0;
    strcat(astr, "Username\tRank\tAdmin Div\n");
    if(AccountData[playerid][pAdmin] > 0)
    {
        foreach(new i : Player) if(AccountData[i][pAdmin] > 0 && AccountData[i][pAhide] != 1)
        {
            strcat(astr, sprintf("%s\t%s\t%s\n", AccountData[i][pAdminname], GetStaffRank(i), GetAdminDivision(AccountData[i][pAdminDiv])));
            count ++;
        }
    }
    else
    {
        foreach(new i : Player) if(AccountData[i][pAdmin] > 0 && AccountData[i][pAdminDuty] && AccountData[i][pAhide] != 1)
        {
            strcat(astr, sprintf("%s\t%s\t%s\n", AccountData[i][pAdminname], GetStaffRank(i), GetAdminDivision(AccountData[i][pAdminDiv])));
            count ++;
        }
    }
    if(count > 0) Dialog_Show(playerid, DIALOG_ADMIN_SHOW, DIALOG_STYLE_TABLIST_HEADERS, ""YELLOW""SERVER_NAME""WHITE" - Staff List", astr, "Close", "");
    else ErrorMsg(playerid, "Tidak ada admin yang bertugas.");
    return 1;
}


CMD:adminjail(playerid, params[])
{
    if(pData[playerid][pAdmin] < 1)
        if(pData[playerid][pHelper] == 0)
            return PermissionError(playerid);

    new count = 0, line3[512];
    foreach(new i:Player)
    {
        if(pData[i][pJail] > 0)
        {
            format(line3, sizeof(line3), "AdmCmd: %s\n"WHITE_E"%s [%d] [Jail Time: %d Seconds]", line3, ReturnName(i), i, AccountData[i][pJailTime]);
            count++;
        }
    }
    if(count > 0)
    {
        ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "{7fffd4}Nexus{FFFFFF} "WHITE_E"- List Admin Jail", line3, "Close", "");
    }
    else
    {
        ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "{7fffd4}Nexus{FFFFFF} "WHITE_E"- List Admin Jail", "There Are No Player At Admin Jail", "Close", "");
    }
    return 1;
}

//---------------------------[ Admin Level 1 ]--------------------
CMD:setadmindiv(playerid, params[], help)
{
	new rank, targetid;

	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "Kamu belum login.");

    if(pData[playerid][pAdmin] < 8)
            return PermissionError(playerid);

	if	(!AccountData[playerid][pAdminDuty])
		return ErrorMsg(playerid, "Tidak bisa menggunakan perintah admin saat tidak bertugas");

	if(sscanf(params, "ud", targetid, rank))
	    return SyntaxMsg(playerid, "/setadmindiv [playerid/PartOfName] [0 - 5]");

	if(rank < 0 || rank > 5) return SyntaxMsg(playerid, "/setadmindiv [playerid/PartOfName] [0 - 5]");

	if(targetid == INVALID_PLAYER_ID)
	    return ErrorMsg(playerid, "You've specified an invalid player!");

	AccountData[targetid][pAdminDiv] = rank;

	SendStaffMessage(X11_LIGHTBLUE,"[AdmCmd] "RED"%s"LIGHTBLUE" telah menetapkan divisi admin "RED"%s"LIGHTBLUE" menjadi %s", AccountData[playerid][pAdminname], ReturnName(targetid), GetAdminDivision(rank));
	Info(targetid, ""RED"%s"LIGHTBLUE" telah menetapkan divisi admin kamu menjadi %s", AccountData[playerid][pAdminname], GetAdminDivision(rank));
    new dc[10000];
    format(dc, sizeof(dc),  "```[AdmCmd] %s telah menetapkan divisi admin %d menjadi %s!```", AccountData[playerid][pAdminname], ReturnName(targetid), GetAdminDivision(rank));
    SendDiscordMessage(10, dc);    
	return 1;
}

CMD:aod(playerid, params[])
{
    if (!AccountData[playerid][IsLoggedIn])
        return ErrorMsg(playerid, "Kamu belum login.");

    if (pData[playerid][pAdmin] < 1)
        return PermissionError(playerid);

    if (!strcmp(pData[playerid][pAdminname], "None"))
        return ErrorMsg(playerid, "You don't settings name admins!");

    if (pData[playerid][pMaskOn])
        return ErrorMsg(playerid, "You must remove the Mask to use this command!");

    // ================= ON DUTY =================
    if (!AccountData[playerid][pAdminDuty])
    {
        if (GetPlayerState(playerid) != PLAYER_STATE_SPECTATING)
            SetHealth(playerid, 99999);

        SetPVarInt(playerid, "PreviousColor", GetPlayerColor(playerid));

        if (IsValidDynamic3DTextLabel(AccountData[playerid][pAdminTag]))
            DestroyDynamic3DTextLabel(AccountData[playerid][pAdminTag]);

        AccountData[playerid][pAdminDuty] = 1;

        AccountData[playerid][pAdminTag] = CreateDynamic3DTextLabel(
            sprintf("OnDuty Admin\n%s\n"LBLUE"%s | (%s)",
                pData[playerid][pAdminname],
                GetStaffRank(playerid),
                GetAdminDivision(AccountData[playerid][pAdminDiv])
            ),
            0xFFFFFFFF,
            0.0, 0.0, 0.75,
            25.0,
            .attachedplayer = playerid,
            .testlos = 1
        );

        SendStaffMessage(
            COLOR_ARWIN,
            "{FF0000}%s "YELLOW_E"Is Now On Duty As An Admin",
            pData[playerid][pAdminname]
        );

        SetPlayerColor(playerid, 0xFF0000FF);
        SetPlayerName(playerid, pData[playerid][pAdminname]);

        // ===== SHOW ADMIN DUTY TD =====
        for (new i = 0; i < 4; i++)
        {
            PlayerTextDrawShow(playerid, AdutyTD[playerid][i]);
        }
    }
    // ================= OFF DUTY =================
    else
    {
        SetHealth(playerid, 100);
        AccountData[playerid][pAdminDuty] = 0;

        if (AccountData[playerid][pOnDuty])
            SetFactionColor(playerid);
        else
            SetPlayerColor(playerid, COLOR_WHITE);

        if (IsValidDynamic3DTextLabel(AccountData[playerid][pAdminTag]))
            DestroyDynamic3DTextLabel(AccountData[playerid][pAdminTag]);

        SetPlayerName(playerid, pData[playerid][pName]);

        SendStaffMessage(
            COLOR_ARWIN,
            "{FF0000}%s "YELLOW_E"Is Now No Longer As An Admin.",
            pData[playerid][pAdminname]
        );

        new dc[256];
        format(dc, sizeof dc,
            "```[AdmCmd] %s telah aktif duty atau off duty!```",
            pData[playerid][pAdminname]
        );
        SendDiscordMessage(10, dc);

        // ===== HIDE ADMIN DUTY TD =====
        for (new i = 0; i < 4; i++)
        {
            PlayerTextDrawHide(playerid, AdutyTD[playerid][i]);
        }
    }

    return 1;
}

CMD:a(playerid, params[], help)
{
	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "Kamu belum login.");

    if(AccountData[playerid][pAdmin] < 1)
            return PermissionError(playerid);

	if(isnull(params))
	    return SyntaxMsg(playerid, "/a [admin chat]");

	SendAdminMessage(X11_WHITE, "(( Admin Chat | "RED_E"%s"WHITE_E" %s: %s ))", GetStaffRank(playerid), AccountData[playerid][pAdminname], params);

	return 1;
}

CMD:togooc(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 1)
        return PermissionError(playerid);

    if(TogOOC == 0)
    {
        SendClientMessageToAllEx(TOMATO, "{FFFF00}[OOC] Global OOC channel has been disabled by an Admin!", pData[playerid][pAdminname]);
        TogOOC = 1;
    }
    else
    {
        SendClientMessageToAllEx(TOMATO, "{FFFF00}[OOC] Global OOC channel has been enabled by an Admin!", pData[playerid][pAdminname]);
        TogOOC = 0;
    }
    return 1;
}

CMD:o(playerid, params[])
{
    if (TogOOC == 1 && pData[playerid][pAdmin] < 1)
        return Error(playerid, "GLOBAL Chat is currently closed.");

    if (isnull(params))
        return Usage(playerid, "/o [GLOBAL]");

    if (strlen(params) < 90)
    {
        foreach (new i : Player)
        {
            if (pData[i][IsLoggedIn] == true && pData[i][pSpawned] == 1)
            {
                if (pData[playerid][pAdmin] > 1 && pData[playerid][pAdminDuty] == 1)
                {
                    SendClientMessageEx(i, COLOR_WHITE, "(( "RED_E"%s{FFFFFF}: %s {FFFFFF}))", pData[playerid][pAdminname], ColouredText(params));
                }
                else
                {
                    SendClientMessageEx(i, COLOR_WHITE, "(( {33FFCC}Player %s{FFFFFF} [%d]: %s ))", ReturnName(playerid), playerid, params);
                }
            }
        }
    }
    else
        return Error(playerid, "Maximum text length is 90 characters.");

    return 1;
}

CMD:goto(playerid, params[])
{
    if(pData[playerid][pAdmin] < 1)
             return PermissionError(playerid);

    new otherid;
    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/goto [playerid/PartOfName]");

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player tidak on!");

    SendPlayerToPlayer(playerid, otherid);
    Servers(otherid, "{B0C4DE}TELEPORT: {FF0000}%s {FFFFFF}has teleported to you!", AccountData[playerid][pAdminname]);
    return 1;
}

CMD:gethere(playerid, params[])
{
    new otherid;

    if(pData[playerid][pAdmin] < 1)
             return PermissionError(playerid);

    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/gethere [playerid/PartOfName]");

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "The specified user(s) are not connected.");

    if(pData[playerid][pSpawned] == 0 || pData[otherid][pSpawned] == 0)
        return Error(playerid, "Player/Target sedang tidak spawn!");

    if(pData[playerid][pJail] > 0 || pData[otherid][pJail] > 0)
        return Error(playerid, "Player/Target sedang di jail");

    if(pData[playerid][pArrest] > 0 || pData[otherid][pArrest] > 0)
        return Error(playerid, "Player/Target sedang di arrest");

    SendPlayerToPlayer(otherid, playerid);

    SendCustomMessage(playerid, "TELEPORT" ,""YELLOW_E"You have get %s.", ReturnName(otherid));
    Servers(otherid, "TELEPORT: "YELLOW_E"You have been teleported!");
    return 1;
}

CMD:mix(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 8)
            return PermissionError(playerid);
            
    new otherid;
    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/mix [playerid/PartOfName]");

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

    SvMutePlayerEnable(otherid);
    Servers(playerid, "You have mix %s.", ReturnName(otherid));
    Servers(otherid, "You have been mix by admin %s.", AccountData[playerid][pAdminname]);
    return 1;
}

CMD:unmix(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 8)
            return PermissionError(playerid);
            
    new otherid;
    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/unmix [playerid/PartOfName]");

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

    SvMutePlayerDisable(otherid);
    Servers(playerid, "You have unmic %s.", ReturnName(otherid));
    Servers(otherid, "You have been unmic by admin %s.", AccountData[playerid][pAdminname]);
    return 1;
}

CMD:freeze(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
     		return PermissionError(playerid);
			
	new otherid;
    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/freeze [playerid/PartOfName]");

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

    AccountData[playerid][pFreeze] = 1;

    TogglePlayerControllable(otherid, 0);
    Servers(playerid, "You have frozen %s's movements.", ReturnName(otherid));
	Servers(otherid, "You have been frozen movements by admin %s.", AccountData[playerid][pAdminname]);
    return 1;
}

CMD:unfreeze(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
   		if(AccountData[playerid][pHelper] == 0)
     		return PermissionError(playerid);
			
	new otherid;
    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/unfreeze [playerid/PartOfName]");

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

    AccountData[playerid][pFreeze] = 0;

    TogglePlayerControllable(otherid, 1);
    Servers(playerid, "You have unfrozen %s's movements.", ReturnName(otherid));
	Servers(otherid, "You have been unfrozen movements by admin %s.", AccountData[playerid][pAdminname]);
    return 1;
}

CMD:revive(playerid, params[], help)
{
    if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "Kamu belum login.");

    if(AccountData[playerid][pAdmin] < 2) return PermissionError(playerid);

    if  (!AccountData[playerid][pAdminDuty])
        return ErrorMsg(playerid, "Tidak bisa menggunakan perintah admin saat tidak bertugas");

    new targetid;
    if(sscanf(params, "u", targetid))
        return SyntaxMsg(playerid, "/arevive [playerid]");

    if(targetid == INVALID_PLAYER_ID)
        return ErrorMsg(playerid, "Invalid Player ID!");

    if(!AccountData[targetid][pInjured])
        return ErrorMsg(playerid, "That player is not injured!");

    AccountData[targetid][pInjured] = 0;
    TogglePlayerControllable(targetid, true);
    AccountData[targetid][pDead] = 0;
    AccountData[targetid][pInjuredTime] = 0;
    AccountData[targetid][pSick] = 0;

    SetHealth(targetid, 100);

    ShowInjuredTextDraw(targetid, false);
    ClearAnimations(targetid, true);

    SendStaffMessage(X11_LIGHTBLUE, "%s have revived player %s.", AccountData[playerid][pAdminname],  ReturnName(targetid));
    return 1;
}

CMD:unspec(playerid, params[])
{
    if(pData[playerid][pAdmin] < 1)
            return PermissionError(playerid);

    if(GetPlayerState(playerid) != PLAYER_STATE_SPECTATING)
        return Error(playerid, "You are not spectating any player.");

    pData[pData[playerid][pSpec]][playerSpectated]--;
    PlayerSpectatePlayer(playerid, INVALID_PLAYER_ID);
    PlayerSpectateVehicle(playerid, INVALID_VEHICLE_ID);

	SetWeapons(playerid);

	// Aksesoris
	AttachPlayerToys(playerid);

    if(AccountData[playerid][pHoldWeapon] > 0)
    {
        HoldWeapon(playerid, AccountData[playerid][pHoldWeapon]);
    }

    SetSpawnInfo(playerid, 0, pData[playerid][pSkin], pData[playerid][pPosX], pData[playerid][pPosY], pData[playerid][pPosZ], pData[playerid][pPosA], 0, 0, 0, 0, 0, 0);
    TogglePlayerSpectating(playerid, false);
    pData[playerid][pSpec] = -1;
    HideSpec(playerid);

    SendStaffMessage(COLOR_RED, "Admin %s Player UnSpecs %s", AccountData[playerid][pAdminname]);
    return 1;
}   


CMD:spec(playerid, params[])
{
    if(pData[playerid][pAdmin] < 1)
            return PermissionError(playerid);

    new otherid;
    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/spec [playerid/PartOfName] - Type unspec to stop spectating.");

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player is not online ingame.");

    if(otherid == playerid)
        return Error(playerid, "You can't spectate yourself");

    if(pData[playerid][pAdmin] < pData[otherid][pAdmin])
        return Error(playerid, "You can't spectate admin higher than you.");

    if(pData[otherid][pSpawned] == 0)
    {
        Error(playerid, "%s(%i) isn't spawned!", ReturnName(otherid), otherid);
        return true;
    }

    if(GetPlayerState(playerid) != PLAYER_STATE_SPECTATING)
    {
        if (IsPlayerInEvent(playerid)) {
            ResetEventWeapons(playerid);
            eventTeams[playerid] = TEAM_NONE;
            SetPlayerTeam(playerid, NO_TEAM);
        } 
        else {        
            GetPlayerPos(playerid, pData[playerid][pPosX], pData[playerid][pPosY], pData[playerid][pPosZ]);
            GetPlayerFacingAngle(playerid, pData[playerid][pPosA]);

            pData[playerid][pInt] = GetPlayerInterior(playerid);
            pData[playerid][pWorld] = GetPlayerVirtualWorld(playerid);
        }    
    }
    SetPlayerInterior(playerid, GetPlayerInterior(otherid));
    SetPlayerVirtualWorld(playerid, GetPlayerVirtualWorld(otherid));

    TogglePlayerSpectating(playerid, true);

    if(IsPlayerInAnyVehicle(otherid))
    {
        PlayerSpectateVehicle(playerid, GetPlayerVehicleID(otherid));
    }
    else
    {
        PlayerSpectatePlayer(playerid, otherid);
    }
    new string[212];
    format(string, 212, "~g~Nama : %s %s (%d)", ReturnName(otherid), pData[otherid][pUCP], otherid);
    PlayerTextDrawSetString(playerid, SpecGrand[playerid][12], string);
    format(string, 212, "~w~Health : ~y~%.1f", pData[otherid][pHealth]);
    PlayerTextDrawSetString(playerid, SpecGrand[playerid][13], string);
    format(string, 212, "~w~Armor : ~y~%.1f", pData[otherid][pArmour]);
    PlayerTextDrawSetString(playerid, SpecGrand[playerid][14], string);
    format(string, 212, "~w~Interior : ~y~%d", GetPlayerInterior(otherid));
    PlayerTextDrawSetString(playerid, SpecGrand[playerid][15], string);
    format(string, 212, "~w~World : ~y~%d ~w~Cash: ~y~$%s", GetPlayerVirtualWorld(otherid), FormatMoney(GetMoney(otherid)));
    PlayerTextDrawSetString(playerid, SpecGrand[playerid][16], string);
    
    ShowSpec(playerid);

    pData[otherid][playerSpectated]++;
    pData[playerid][pSpec] = otherid;
    SendStaffMessage(COLOR_RED, "Admin %s Player Specs %s", AccountData[playerid][pAdminname], AccountData[otherid][pName]);
    return 1;
}

CMD:aslap(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
		if(AccountData[playerid][pHelper] == 0)
			return PermissionError(playerid);
			
	new Float:POS[3], otherid;
	if(sscanf(params, "u", otherid))
	{
	    Usage(playerid, "/aslap <ID>");
	    return true;
	}

	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

	GetPlayerPos(otherid, POS[0], POS[1], POS[2]);
	SetPlayerPos(otherid, POS[0], POS[1], POS[2] + 9.0);
	if(IsPlayerInAnyVehicle(otherid)) 
	{
		RemovePlayerFromVehicle(otherid);
		//OnPlayerExitVehicle(otherid, GetPlayerVehicleID(otherid));
	}
	SendStaffMessage(COLOR_RED, "Admin %s Has A Slap Player %s", AccountData[playerid][pAdminname], AccountData[otherid][pName]);

	PlayerPlaySound(otherid, 1130, 0.0, 0.0, 0.0);
	return 1;
}

CMD:caps(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
		if(AccountData[playerid][pHelper] == 0)
			return PermissionError(playerid);
			
	new otherid;
 	if(sscanf(params, "u", otherid))
	{
	    Usage(playerid, "/caps <ID>");
	    Info(playerid, "Function: Will disable caps for the player, type again to enable caps.");
	    return 1;
	}
	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

	if(!GetPVarType(otherid, "Caps"))
	{
	    // Disable Caps
	    SetPVarInt(otherid, "Caps", 1);
		SendClientMessageToAllEx(COLOR_RED, "Server: {ffff00}Admin %s telah menon-aktifkan anti caps kepada player %s", AccountData[playerid][pAdminname], AccountData[playerid][pName]);
	}
	else
	{
	    // Enable Caps
		DeletePVar(otherid, "Caps");
		SendClientMessageToAllEx(COLOR_RED, "Server: {ffff00}Admin %s telah meng-aktifkan anti caps kepada player %s", AccountData[playerid][pAdminname], AccountData[playerid][pName]);
	}
	return 1;
}

CMD:peject(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
		if(AccountData[playerid][pHelper] < 2)
			return PermissionError(playerid);
	new otherid;
	if(sscanf(params, "u", otherid))
	{
	    Usage(playerid, "/peject <ID>");
	    return 1;
	}

	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

	if(!IsPlayerInAnyVehicle(otherid))
	{
		Error(playerid, "Player tersebut tidak berada dalam kendaraan!");
		return 1;
	}

	new vv = GetVehicleModel(GetPlayerVehicleID(otherid));
	Servers(playerid, "You have successfully ejected %s(%i) from their %s.", AccountData[otherid][pName], otherid, GetVehicleModelName(vv - 400));
	Servers(otherid, "%s(%i) has ejected you from your %s.", AccountData[playerid][pName], playerid, GetVehicleModelName(vv));
	RemovePlayerFromVehicle(otherid);
	return 1;
}

CMD:aitems(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
		if(AccountData[playerid][pHelper] < 2)
			return PermissionError(playerid);
			
	new otherid;
	if(sscanf(params, "u", otherid))
        return Usage(playerid, "/aitems [playerid/PartOfName]");
	
	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

	if(AccountData[otherid][IsLoggedIn] == false)
        return Error(playerid, "That player is not logged in yet.");
		
	FriskInventory(playerid, otherid, false);
	return 1;
}


CMD:astats(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
		if(AccountData[playerid][pHelper] < 2)
			return PermissionError(playerid);
	new otherid;
	if(sscanf(params, "u", otherid))
        return Usage(playerid, "/check [playerid/PartOfName]");
		
	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

	if(AccountData[otherid][IsLoggedIn] == false)
        return Error(playerid, "That player is not logged in yet.");

	DisplayStats(playerid, otherid);
	return 1;
}

CMD:ostats(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
		if(AccountData[playerid][pHelper] < 2)
			return PermissionError(playerid);
			
	new name[24], PlayerName[24];
	if(sscanf(params, "s[24]", name))
	{
	    Usage(playerid, "/ostats <player name>");
 		return 1;
 	}

 	foreach(new ii : Player)
	{
		GetPlayerName(ii, PlayerName, MAX_PLAYER_NAME);

		if(!strcmp(PlayerName, name, true))
		{
			Error(playerid, "Player is online, you can use /stats on them.");
	  		return 1;
	  	}
	}

	// Load User Data
    new cVar[500];
    new cQuery[600];

	strcat(cVar, "email,admin,helper,level,levelup,vip,vip_time,gold,reg_date,last_login,money,bmoney,brek,hours,minutes,seconds,");
	strcat(cVar, "gender,age,faction,family,warn,job,job2,interior,world");

	mysql_format(g_SQL, cQuery, sizeof(cQuery), "SELECT %s FROM players WHERE username='%e' LIMIT 1", cVar, name);
	mysql_tquery(g_SQL, cQuery, "LoadStats", "is", playerid, name);
	return true;
}

CMD:acuff(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
   		if(AccountData[playerid][pHelper] == 0)
     		return PermissionError(playerid);
			
	new otherid;		
    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/acuff [playerid/PartOfName]");

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

    //if(otherid == playerid)
        //return Error(playerid, "You cannot handcuff yourself.");

    if(!NearPlayer(playerid, otherid, 5.0))
        return Error(playerid, "You must be near this player.");

    if(GetPlayerState(otherid) != PLAYER_STATE_ONFOOT)
        return Error(playerid, "The player must be onfoot before you can cuff them.");

    if(AccountData[otherid][pCuffed])
        return Error(playerid, "The player is already cuffed at the moment.");

    AccountData[otherid][pCuffed] = 1;
	SetPlayerSpecialAction(otherid, SPECIAL_ACTION_CUFFED);

	ShowDiplay(playerid, "Cuff", sprintf("You've been ~r~cuffed~w~ by %s.", AccountData[playerid][pName]), 4);

    Servers(playerid, "Player %s telah berhasil di cuffed.", AccountData[otherid][pName]);
    Servers(otherid, "Admin %s telah mengcuffed anda.", AccountData[playerid][pName]);
    return 1;
}

CMD:auncuff(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
   		if(AccountData[playerid][pHelper] == 0)
     		return PermissionError(playerid);
			
	new otherid;		
    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/auncuff [playerid/PartOfName]");

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

    //if(otherid == playerid)
        //return Error(playerid, "You cannot uncuff yourself.");

    if(!NearPlayer(playerid, otherid, 5.0))
        return Error(playerid, "You must be near this player.");

    if(!AccountData[otherid][pCuffed])
        return Error(playerid, "The player is not cuffed at the moment.");

    AccountData[otherid][pCuffed] = 0;
    SetPlayerSpecialAction(otherid, SPECIAL_ACTION_NONE);

	ShowDiplay(playerid, "UnCuff", sprintf("You've been ~g~uncuffed~w~ by %s.", AccountData[playerid][pName]), 4);
	Servers(playerid, "Player %s telah berhasil uncuffed.", AccountData[otherid][pName]);
    Servers(otherid, "Admin %s telah uncuffed tangan anda.", AccountData[playerid][pName]);
    return 1;
}

CMD:jetpack(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
   		if(AccountData[playerid][pHelper] < 2)
     		return PermissionError(playerid);
			
	new otherid;		
    if(sscanf(params, "u", otherid))
    {
        //AccountData[playerid][pJetpack] = 1;
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_USEJETPACK);
    }
    else
    {
        //AccountData[playerid][pJetpack] = 1;
        SetPlayerSpecialAction(otherid, SPECIAL_ACTION_USEJETPACK);
        Servers(playerid, "You have spawned a jetpack for %s.", AccountData[otherid][pName]);
    }
    return 1;
}

CMD:getip(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
     	return PermissionError(playerid);
		
	new otherid, PlayerIP[16], giveplayer[24];
	if(sscanf(params, "u", otherid))
 	{
  		Usage(playerid, "/getip <ID>");
		return 1;
	}
	
	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");
		
	if(AccountData[otherid][pAdmin] == 5)
 	{
  		Error(playerid, "You can't get the server owners ip!");
  		Servers(otherid, "%s(%i) tried to get your IP!", AccountData[playerid][pName], playerid);
  		return 1;
    }
	GetPlayerName(otherid, giveplayer, sizeof(giveplayer));
	GetPlayerIp(otherid, PlayerIP, sizeof(PlayerIP));

	Servers(playerid, "%s(%i)'s IP: %s", giveplayer, otherid, PlayerIP);
	return 1;
}

CMD:aka(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
     	return PermissionError(playerid);
	new otherid, PlayerIP[16], query[128];
	if(sscanf(params, "u", otherid))
	{
	    Usage(playerid, "/aka <ID/Name>");
	    return true;
	}
	
	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");
		
	if(AccountData[otherid][pAdmin] == 5)
 	{
  		Error(playerid, "You can't AKA the server owner!");
  		Servers(otherid, "%s(%i) tried to AKA you!", AccountData[playerid][pName], playerid);
  		return 1;
    }
	GetPlayerIp(otherid, PlayerIP, sizeof(PlayerIP));
	mysql_format(g_SQL, query, sizeof(query), "SELECT username FROM players WHERE IP='%s'", PlayerIP);
	mysql_tquery(g_SQL, query, "CheckPlayerIP", "is", playerid, PlayerIP);
	return true;
}

CMD:akaip(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
     	return PermissionError(playerid);
	new query[128];
	if(isnull(params))
	{
	    Usage(playerid, "/akaip <IP>");
		return true;
	}

	mysql_format(g_SQL, query, sizeof(query), "SELECT username FROM players WHERE IP='%s'", params);
	mysql_tquery(g_SQL, query, "CheckPlayerIP2", "is", playerid, params);
	return true;
}

CMD:vmodels(playerid, params[])
{
    new string[3500];

    if(AccountData[playerid][pAdmin] < 1)
     	return PermissionError(playerid);

    for (new i = 0; i < sizeof(g_arrVehicleNames); i ++)
    {
        format(string,sizeof(string), "%s%d - %s\n", string, i+400, g_arrVehicleNames[i]);
    }
    ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_LIST, "Vehicle Models", string, "Close", "");
    return 1;
}

CMD:vehname(playerid, params[]) {

	if(AccountData[playerid][pAdmin] >= 1) 
	{
		SendClientMessageEx(playerid, COLOR_YELLOW, "--------------------------------------------------------------------------------------------------------------------------------");
		SendClientMessageEx(playerid, COLOR_WHITE, "Vehicle Search:");

		new
			string[128];

		if(isnull(params)) return Error(playerid, "No keyword specified.");
		if(!params[2]) return Error(playerid, "Search keyword too short.");

		for(new v; v < sizeof(g_arrVehicleNames); v++) 
		{
			if(strfind(g_arrVehicleNames[v], params, true) != -1) {

				if(isnull(string)) format(string, sizeof(string), "%s (ID %d)", g_arrVehicleNames[v], v+400);
				else format(string, sizeof(string), "%s | %s (ID %d)", string, g_arrVehicleNames[v], v+400);
			}
		}

		if(!string[0]) Error(playerid, "No results found.");
		else if(string[127]) Error(playerid, "Too many results found.");
		else SendClientMessageEx(playerid, COLOR_WHITE, string);

		SendClientMessageEx(playerid, COLOR_YELLOW, "--------------------------------------------------------------------------------------------------------------------------------");
	}
	else
	{
		PermissionError(playerid);
	}
	return 1;
}

CMD:owarn(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 2)
	    return PermissionError(playerid);
	
	new player[24], tmp[50], PlayerName[MAX_PLAYER_NAME];
	if(sscanf(params, "s[24]s[50]", player, tmp))
		return Usage(playerid, "/owarn <name> <reason>");

	if(strlen(tmp) > 50) return Error(playerid, "Reason must be shorter than 50 characters.");

	foreach(new ii : Player)
	{
		GetPlayerName(ii, PlayerName, MAX_PLAYER_NAME);

	    if(strfind(PlayerName, player, true) != -1)
		{
			Error(playerid, "Player is online, you can use /warn on him.");
	  		return 1;
	  	}
	}
	new query[512];
	mysql_format(g_SQL, query, sizeof(query), "SELECT reg_id,warn FROM players WHERE username='%e'", player);
	mysql_tquery(g_SQL, query, "OWarnPlayer", "iss", playerid, player, tmp);
	return 1;
}

function OWarnPlayer(adminid, NameToWarn[], warnReason[])
{
	if(cache_num_rows() < 1)
	{
		return Error(adminid, "Account {ffff00}'%s' "WHITE_E"does not exist.", NameToWarn);
	}
	else
	{
	    new RegID, warn;
		cache_get_value_index_int(0, 0, RegID);
		cache_get_value_index_int(0, 1, warn);
		SendClientMessageToAllEx(COLOR_RED, "Server: {ffff00}Admin %s telah memberi warning(offline) player %s. [Reason: %s]", AccountData[adminid][pAdminname], NameToWarn, warnReason);
		new query[512];
		mysql_format(g_SQL, query, sizeof(query), "UPDATE players SET warn=%d WHERE reg_id=%d", warn+1, RegID);
		mysql_tquery(g_SQL, query);
	}
	return 1;
}

CMD:ojail(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 2)
	    return PermissionError(playerid);

	new player[24], datez, tmp[50], PlayerName[MAX_PLAYER_NAME];
	if(sscanf(params, "s[24]ds[50]", player, datez, tmp))
		return Usage(playerid, "/ojail <name> <time in minutes)> <reason>");

	if(strlen(tmp) > 50) return Error(playerid, "Reason must be shorter than 50 characters.");
	if(datez < 1 || datez > 60)
	{
 		if(AccountData[playerid][pAdmin] < 5)
   		{
			Error(playerid, "Jail time must remain between 1 and 60 minutes");
  			return 1;
   		}
	}
	foreach(new ii : Player)
	{
		GetPlayerName(ii, PlayerName, MAX_PLAYER_NAME);

	    if(strfind(PlayerName, player, true) != -1)
		{
			Error(playerid, "Player is online, you can use /jail on him.");
	  		return 1;
	  	}
	}
	new query[512];
	mysql_format(g_SQL, query, sizeof(query), "SELECT reg_id FROM players WHERE username='%e'", player);
	mysql_tquery(g_SQL, query, "OJailPlayer", "issi", playerid, player, tmp, datez);
	return 1;
}

function OJailPlayer(adminid, NameToJail[], jailReason[], jailTime)
{
	if(cache_num_rows() < 1)
	{
		return Error(adminid, "Account {ffff00}'%s' "WHITE_E"does not exist.", NameToJail);
	}
	else
	{
	    new RegID, JailMinutes = jailTime * 60;
		cache_get_value_index_int(0, 0, RegID);

		SendClientMessageToAllEx(COLOR_RED, "Server: {ffff00}Admin %s telah menjail(offline) player %s selama %d menit. [Reason: %s]", AccountData[adminid][pAdminname], NameToJail, jailTime, jailReason);
		new query[512];
		mysql_format(g_SQL, query, sizeof(query), "UPDATE players SET jail=%d WHERE reg_id=%d", JailMinutes, RegID);
		mysql_tquery(g_SQL, query);
	}
	return 1;
}

CMD:jail(playerid, params[])
{
   	if(AccountData[playerid][pAdmin] < 1)
   		if(AccountData[playerid][pHelper] < 2)
     		return PermissionError(playerid);

	new reason[60], timeSec, otherid;
	if(sscanf(params, "uD(15)S(*)[60]", otherid, timeSec, reason))
	{
	    Usage(playerid, "/jail <ID/Name> <time in minutes> <reason>)");
	    return true;
	}

	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

	if(AccountData[otherid][pJail] > 0)
	{
	    Servers(playerid, "%s(%i) is already jailed (gets out in %d minutes)", AccountData[otherid][pName], otherid, AccountData[otherid][pJailTime]);
	    Info(playerid, "/unjail <ID/Name> to unjail.");
	    return true;
	}
	if(AccountData[otherid][pSpawned] == 0)
	{
	    Error(playerid, "%s(%i) isn't spawned!", AccountData[otherid][pName], otherid);
	    return true;
	}
	if(reason[0] != '*' && strlen(reason) > 60)
	{
	 	Error(playerid, "Reason too long! Must be smaller than 60 characters!");
	   	return true;
	}
	if(timeSec < 1 || timeSec > 120)
	{
	    if(AccountData[playerid][pAdmin] < 5)
	 	{
			Error(playerid, "Jail time must remain between 1 and 120 minutes");
	    	return 1;
	  	}
	}
	AccountData[otherid][pJail] = 1;
	AccountData[otherid][pJailTime] = timeSec * 60;
	JailPlayer(otherid);
	if(reason[0] == '*')
	{
		new str[200];
		format(str, sizeof(str), "AdmCmd: %s has jailed %s for %d minute(s)", AccountData[playerid][pAdminname], AccountData[otherid][pName], timeSec);
		SendClientMessageToAllEx(COLOR_LIGHTRED, str);
	}
	else
	{
		new str[200];
		format(str, sizeof(str), "AdmCmd: %s has jailed %s for %d minute(s)", AccountData[playerid][pAdminname], AccountData[otherid][pName], timeSec);
		SendClientMessageToAllEx(COLOR_LIGHTRED, str);
		SendClientMessageToAllEx(COLOR_LIGHTRED, "Reason: %s", reason);
	}
	return 1;
}


CMD:unjail(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
   		if(AccountData[playerid][pHelper] < 2)
     		return PermissionError(playerid);

	new otherid;
	if(sscanf(params, "u", otherid))
	{
	    Usage(playerid, "/unjail <ID/Name>");
	    return true;
	}

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

	if(AccountData[otherid][pJail] == 0)
	    return Error(playerid, "The player isn't in jail!");

	AccountData[otherid][pJail] = 0;
	AccountData[otherid][pJailTime] = 0;
	SetPlayerInterior(otherid, 0);
	SetPlayerVirtualWorld(otherid, 0);
    SetPlayerPos(otherid, 652.8148,-1491.9175,17.1037);
	SetPlayerSpecialAction(otherid, SPECIAL_ACTION_NONE);

	SendClientMessageToAllEx(COLOR_LIGHTRED, "AdmCmd: %s has unjailed %s", AccountData[playerid][pAdminname], AccountData[otherid][pName]);
	return true;
}

CMD:kick(playerid, params[])
{
    static reason[128], AtmInfo[526];

	if(AccountData[playerid][pAdmin] < 1)
		if(AccountData[playerid][pHelper] == 0)
			return PermissionError(playerid);
			
	new otherid;
    if(sscanf(params, "us[128]", otherid, reason))
        return Usage(playerid, "/kick [playerid/PartOfName] [reason]");

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

    if(AccountData[otherid][pAdmin] > AccountData[playerid][pAdmin])
        return Error(playerid, "The specified player has higher authority.");

    SendClientMessageToAllEx(COLOR_LIGHTRED, "AdmCmd: %s has been kicked by %s", AccountData[otherid][pName], AccountData[playerid][pAdminname]);
    SendClientMessageToAllEx(COLOR_LIGHTRED, "Reason: %s", reason);

    format(AtmInfo, sizeof (AtmInfo),"%s", reason);
    PlayerTextDrawSetString(otherid, KickPlayerRules[otherid][20], AtmInfo);
    PlayerTextDrawSetString(otherid, KickPlayerRules[otherid][19], sprintf("Your Kick (Admin %s)", AccountData[playerid][pAdminname]));
    forex(i, 24)
    {
        PlayerTextDrawShow(otherid, KickPlayerRules[otherid][i]);
    }
    SelectTextDraw(otherid, COLOR_BLUE);
    KickEx(otherid, 500);
    return 1;
}

CMD:ban(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
			return PermissionError(playerid);

	new ban_time, datez, tmp[60], otherid, AtmInfo[526];
	if(sscanf(params, "uds[60]", otherid, datez, tmp))
	{
	    Usage(playerid, "/tempban <ID/Name> <time (in days) 0 for permanent> <reason> ");
	    return true;
	}
	
	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");
	
 	if(datez < 0) Error(playerid, "Please input a valid ban time.");
	if(AccountData[playerid][pAdmin] < 2)
	{
		if(datez > 10 || datez <= 0) return Error(playerid, "Anda hanya dapat membanned selama 1-10 hari!");
	}
	/*if(otherid == playerid)
	    return Error(playerid, "You are not able to ban yourself!");*/
	if(AccountData[otherid][pAdmin] > AccountData[playerid][pAdmin])
	{
		Servers(otherid, "** %s(%i) has just tried to ban you!", AccountData[playerid][pName], playerid);
 		Error(playerid, "You are not able to ban a admin with a higher level than you!");
 		return true;
   	}
	new PlayerIP[16], giveplayer[24];
	
   	//SetPlayerPosition(otherid, 405.1100,2474.0784,35.7369,360.0000);
	GetPlayerName(otherid, giveplayer, sizeof(giveplayer));
	GetPlayerIp(otherid, PlayerIP, sizeof(PlayerIP));

	if(!strcmp(tmp, "ab", true)) tmp = "Airbreak";
	else if(!strcmp(tmp, "ad", true)) tmp = "Advertising";
	else if(!strcmp(tmp, "ads", true)) tmp = "Advertising";
	else if(!strcmp(tmp, "hh", true)) tmp = "Health Hacks";
	else if(!strcmp(tmp, "wh", true)) tmp = "Weapon Hacks";
	else if(!strcmp(tmp, "sh", true)) tmp = "Speed Hacks";
	else if(!strcmp(tmp, "mh", true)) tmp = "Money Hacks";
	else if(!strcmp(tmp, "rh", true)) tmp = "Ram Hacks";
	else if(!strcmp(tmp, "ah", true)) tmp = "Ammo Hacks";
	if(datez != 0)
	{
		new str[200];
		format(str, sizeof(str), "AdmCmd: %s has banned %s for %d day", AccountData[playerid][pAdminname], giveplayer, datez);
		SendClientMessageToAllEx(COLOR_LIGHTRED, str);
		SendClientMessageToAllEx(COLOR_LIGHTRED, "Reason: %s", tmp);
	}
	else
	{
		new str[200];
		format(str, sizeof(str), "AdmCmd: %s has banned %s for permanent", AccountData[playerid][pAdminname], giveplayer);
		SendClientMessageToAllEx(COLOR_LIGHTRED, str);
		SendClientMessageToAllEx(COLOR_LIGHTRED, "Reason: %s", tmp);
	}
	//SetPlayerPosition(otherid, 227.46, 110.0, 999.02, 360.0000, 10);
	BanPlayerMSG(otherid, playerid, tmp);
 	if(datez != 0)
    {
		Servers(otherid, "This is a "RED_E"TEMP-BAN {ffff00}that will last for %d days.", datez);
		ban_time = gettime() + (datez * 86400);
	}
	else
	{
		Servers(otherid, "This is a "RED_E"Permanent Banned {ffff00}please contack admin for unbanned!.", datez);
		ban_time = datez;
	}
	new query[248];
	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO banneds(name, ip, admin, reason, ban_date, ban_expire) VALUES ('%s', '%s', '%s', '%s', %i, %d)", giveplayer, PlayerIP, AccountData[playerid][pAdminname], tmp, gettime(), ban_time);
	mysql_tquery(g_SQL, query);

    format(AtmInfo, sizeof (AtmInfo),"%s", tmp);
    PlayerTextDrawSetString(otherid, KickPlayerRules[otherid][20], AtmInfo);
    PlayerTextDrawSetString(otherid, KickPlayerRules[otherid][19], sprintf("Your Ban (Admin %s)", AccountData[playerid][pAdminname]));
    forex(i, 24)
    {
        PlayerTextDrawShow(otherid, KickPlayerRules[otherid][i]);
    }
    SelectTextDraw(otherid, COLOR_BLUE);
    KickEx(otherid, 500);
	return true;
}

CMD:unban(playerid, params[])
{
   	if(AccountData[playerid][pAdmin] < 1)
			return PermissionError(playerid);
	
	new tmp[24];
	if(sscanf(params, "s[24]", tmp))
	{
	    Usage(playerid, "/unban <ban name>");
	    return true;
	}
	new query[128];
	mysql_format(g_SQL, query, sizeof(query), "SELECT name,ip FROM banneds WHERE name = '%e'", tmp);
	mysql_tquery(g_SQL, query, "OnUnbanQueryData", "is", playerid, tmp);
	return 1;
}

function OnUnbanQueryData(adminid, BannedName[])
{
	if(cache_num_rows() > 0)
	{
		new banIP[16], query[128];
		cache_get_value_name(0, "ip", banIP);
		mysql_format(g_SQL, query, sizeof(query), "DELETE FROM banneds WHERE ip = '%s'", banIP);
		mysql_tquery(g_SQL, query);

		SendClientMessageToAllEx(COLOR_LIGHTRED, "AdmCmd: %s has unbanned %s from the server.", AccountData[adminid][pAdminname], BannedName);
	}
	else
	{
		Error(adminid, "No player named '%s' found on the ban list.", BannedName);
	}
	return 1;
}

CMD:warn(playerid, params[])
{
    static
        reason[32];

    if(AccountData[playerid][pAdmin] < 1)
        if(AccountData[playerid][pHelper] < 3)
			return PermissionError(playerid);
	new otherid;
    if(sscanf(params, "us[32]", otherid, reason))
        return Usage(playerid, "/warn [playerid/PartOfName] [reason]");

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

    if(AccountData[otherid][pAdmin] > AccountData[playerid][pAdmin])
        return Error(playerid, "The specified player has higher authority.");

	AccountData[otherid][pWarn]++;
	new str[200];
	format(str, sizeof(str), "AdmCmd: %s has been warned by %s, Total warning: [%d/20]", AccountData[otherid][pName], AccountData[playerid][pAdminname], AccountData[otherid][pWarn]);
	SendClientMessageToAllEx(COLOR_LIGHTRED, str);
	SendClientMessageToAllEx(COLOR_LIGHTRED, "Reason: %s", reason);
    return 1;
}

CMD:unwarn(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 1)
		if(AccountData[playerid][pHelper] < 3)
			return PermissionError(playerid);
	new otherid;
    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/unwarn [playerid/PartOfName]");

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

    AccountData[otherid][pWarn] -= 1;
    Servers(playerid, "You have unwarned 1 point %s's warnings.", AccountData[otherid][pName]);
	Servers(otherid, "%s has unwarned 1 point your warnings.", AccountData[playerid][pAdminname]);
    SendStaffMessage(COLOR_RED, "Admin %s has unwarned 1 point to %s's warnings.", AccountData[playerid][pAdminname], AccountData[otherid][pName]);
    return 1;
}

// CMD:respawnjobs(playerid, params[])
// {
// 	if(AccountData[playerid][pAdmin] < 1)
// 		if(AccountData[playerid][pHelper] < 3)
// 			return PermissionError(playerid);
			
// 	for(new xx;xx<sizeof(BusVeh);xx++)
// 	{
// 		if(IsVehicleEmpty(BusVeh[xx]))
// 		{
// 			SetVehicleToRespawn(BusVeh[xx]);
// 			SetValidVehicleHealth(BusVeh[xx], 2000);
// 			SetVehicleFuel(BusVeh[xx], 1000);
// 			SwitchVehicleDoors(BusVeh[xx], false);
// 		}
// 	}
// 	SendStaffMessage(COLOR_RED, "Admin %s has respawned Jobs vehicles.", AccountData[playerid][pAdminname]);
// 	return 1;
// }

RespawnNearbyVehicles(playerid, Float:radi)
{
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    for(new i=1; i<MAX_VEHICLES; i++)
    {
        if(GetVehicleModel(i))
        {
            new Float:posx, Float:posy, Float:posz;
            new Float:tempposx, Float:tempposy, Float:tempposz;
            GetVehiclePos(i, posx, posy, posz);
            tempposx = (posx - x);
            tempposy = (posy - y);
            tempposz = (posz - z);
            if (((tempposx < radi) && (tempposx > -radi)) && ((tempposy < radi) && (tempposy > -radi)) && ((tempposz < radi) && (tempposz > -radi)))
            {
				if(IsVehicleEmpty(i))
				{
					//SetVehicleToRespawn(i);
					SetTimerEx("RespawnPV", 3000, false, "d", i);
					SendClientMessageToAllEx(COLOR_RED, "Server: {ffff00}Admin %s telah merespawn kendaraan disekitar dengan radius %d.", AccountData[playerid][pAdminname], radi);
					SendClientMessageToAllEx(COLOR_RED, "Server: {ffff00}Jika kendaraan lumber pribadi anda terkena respawn admin gunakan /v park untuk meload kembali lumber anda!");
				}
			}
        }
    }
}

CMD:respawnrad(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
		return PermissionError(playerid);
		
	new rad;
	if(sscanf(params, "d", rad)) return Usage(playerid, "/respawnrad [radius] | respawn vehicle nearest");
	
	if(rad > 50) return Error(playerid, "Maximal 50 radius");
	RespawnNearbyVehicles(playerid, rad);
	return 1;
}

//----------------------------[ Admin Level 2 ]-----------------------
CMD:heal(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 2)
        return PermissionError(playerid);
	
	new jumlah, otherid;
	if(sscanf(params, "ud", otherid))
        return Usage(playerid, "/heal [playerid id/name]");
	
	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");
		
	SetHealth(otherid, 100);
	SendStaffMessage(COLOR_RED, "%s Has Changed Player's Blood %s", AccountData[playerid][pAdminname], AccountData[otherid][pName]);
	Servers(otherid, "Admin %s Has Changed You's Blood", AccountData[playerid][pAdminname]);
	return 1;
}

CMD:sethp(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 2)
        return PermissionError(playerid);
	
	new jumlah, otherid;
	if(sscanf(params, "ud", otherid, jumlah))
        return Usage(playerid, "/sethp [playerid id/name] <jumlah>");
	
	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");
		
	SetHealth(otherid, jumlah);
	SendStaffMessage(COLOR_RED, "%s  Has Change Player's Health %s", AccountData[playerid][pAdminname], AccountData[otherid][pName]);
	Servers(otherid, "%s Has Change Player's Health", AccountData[playerid][pAdminname]);
    new dc[10000];
    format(dc, sizeof(dc),  "```[AdmCmd] %s  Has Change Player's Health %s```", AccountData[playerid][pAdminname], AccountData[otherid][pName]);
    SendDiscordMessage(10, dc);    
	return 1;
}

CMD:aarmour(playerid, params[])
{
    if(pData[playerid][pAdmin] < 5)
        return PermissionError(playerid);
    new otherid;
    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/aarmour [playerid id/name]");
    SetArmour(otherid, 100);
    SendClientMessageEx(playerid, COLOR_ARWIN, "ARMOR: "WHITE_E"You Have Successfully Refilled The Player's Armor");
    SendClientMessageEx(otherid, COLOR_ARWIN, "ARMOR: "WHITE_E"Your Armor Has Been Successfully Set By Admin");
    new dc[10000];
    format(dc, sizeof(dc),  "```[AdmCmd] %s  Has Change Player's Armor %s```", AccountData[playerid][pAdminname], AccountData[otherid][pName]);
    SendDiscordMessage(10, dc);    
    return 1;
}

CMD:setam(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 2)
        return PermissionError(playerid);
	
	new jumlah, otherid;
	if(sscanf(params, "ud", otherid, jumlah))
        return Usage(playerid, "/setam [playerid id/name] <jumlah>");
	
	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");
	
	if(jumlah > 95)
	{
		SetArmour(otherid, 98);
	}
	else
	{
		SetArmour(otherid, jumlah);
	}
	SendStaffMessage(COLOR_RED, "%s Has Changed Player Armor %s", AccountData[playerid][pAdminname], AccountData[otherid][pName]);
	Servers(otherid, "Admin %s Has Changed You's Armor", AccountData[playerid][pAdminname]);
    new dc[10000];
    format(dc, sizeof(dc),  "```[AdmCmd] %s  Has Change Player's Armor %s```", AccountData[playerid][pAdminname], AccountData[otherid][pName]);
    SendDiscordMessage(10, dc);  
	return 1;
}

CMD:afuel(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 2)
     		return PermissionError(playerid);

	if(IsPlayerInAnyVehicle(playerid)) 
	{
		SetVehicleFuel(GetPlayerVehicleID(playerid), 100);
		Servers(playerid, "Vehicle Fueled!");
	}
	else
	{
		Error(playerid, "Kamu tidak berada didalam kendaraan apapun!");
	}
	return 1;
}

CMD:fixcj(playerid,params[]) {
	if(pData[playerid][pAdmin] < 1)
		return PermissionError(playerid);

	new otherid;
	if(sscanf(params, "u", otherid))
        return SyntaxMsg(playerid, "/fixcj [playerid]");
    Register(otherid);
	return 1;
}

CMD:afix(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 2)
     		return PermissionError(playerid);
	
    if(IsPlayerInAnyVehicle(playerid)) 
	{
        SetValidVehicleHealth(GetPlayerVehicleID(playerid), 1000);
		ValidRepairVehicle(GetPlayerVehicleID(playerid));
        Servers(playerid, "Vehicle Fixed!");
    }
	else
	{
		Error(playerid, "Kamu tidak berada didalam kendaraan apapun!");
	}
	return 1;
}

CMD:setskin(playerid, params[])
{
    new
        skinid,
		otherid;

    if(AccountData[playerid][pAdmin] < 9)
        return PermissionError(playerid);

    if(sscanf(params, "ud", otherid, skinid))
        return Usage(playerid, "/skin [playerid/PartOfName] [skin id]");

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

    if(skinid < 0 || skinid > 299)
        return Error(playerid, "Invalid skin ID. Skins range from 0 to 299.");

    SetPlayerSkin(otherid, skinid);
	AccountData[otherid][pSkin] = skinid;

    Servers(playerid, "You have set %s's skin to ID: %d.", ReturnName(otherid), skinid);
    Servers(otherid, "%s has set your skin to ID: %d.", ReturnName(playerid), skinid);
    return 1;
}

CMD:resetstress(playerid, params[])
{
    if(pData[playerid][pAdmin] < 4)
        return PermissionError(playerid);
        
    new otherid;
    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/resetstress [playerid id/name]");
        
    SendStaffMessage(COLOR_RED, "%s Has Reset Player's Stress %s", AccountData[playerid][pAdminname], AccountData[otherid][pName]);
    Servers(otherid, "%s Has Reset Player's Stress", AccountData[playerid][pAdminname]);
    pData[otherid][pBladder] = 0;
    return 1;
}


CMD:resetstressall(playerid, params[])
{
	if(pData[playerid][pAdmin] < 2)
        return PermissionError(playerid);

    new mstr[512];
	format(mstr, sizeof(mstr), "{7fffd4}AdmCmd | {ffffff}%s: has set 0 health for all online players.", pData[playerid][pAdminname]);
    foreach(new i : Player)
	{
	    pData[i][pBladder] = 0;
	    SendClientMessage(i, COLOR_RED, mstr);
	}
	return 1;
}

CMD:akill(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 2)
        return PermissionError(playerid);
	new reason[60], otherid;
	if(sscanf(params, "uS(*)[60]", otherid, reason))
	{
	    Usage(playerid, "/akill <ID/Name> <optional: reason>");
	    return 1;
	}

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

	SetPlayerHealth(otherid, 0.0);

	if(reason[0] != '*')
	{
		SendClientMessageToAllEx(COLOR_RED, "Servers: {ffff00}Admin %s has killed %s. "GREY_E"[Reason: %s]", AccountData[playerid][pAdminname], AccountData[otherid][pName], reason);
	}
	else
	{
		SendClientMessageToAllEx(COLOR_RED, "Servers: {ffff00}Admin %s has killed %s.", AccountData[playerid][pAdminname], AccountData[otherid][pName]);
	}
	return 1;
}

CMD:time(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 8)
        return PermissionError(playerid);

    new time;
    if(sscanf(params, "d", time))
    {
        Usage(playerid, "/time [Id Time]");
        return true;
    }
    SendClientMessageToAllEx(COLOR_RCONBLUE,"{add8e6}TIME: {FF0000}%s {FFFFFF}Have Changed The Time ID: {56A4E4}%d", AccountData[playerid][pAdminname], time);
    Servers(playerid, "You Have Changed The Time To ID : %d.", time);

    SetWorldTime(time);
    WorldTime = time;
    foreach(new ii : Player)
    {
        SetPlayerTime(ii, time, 0);
    }
    return 1;
}

CMD:weather(playerid, params[])
{
    new weatherid;

    if(AccountData[playerid][pAdmin] < 8)
        return PermissionError(playerid);

    if(sscanf(params, "d", weatherid))
        return Usage(playerid, "/weather [weather ID]");

    SetWeather(weatherid);
    WorldWeather = weatherid;
    foreach(new ii : Player)
    {
        SetPlayerWeather(ii, weatherid);
    }
    SetGVarInt("g_Weather", weatherid);
    SendClientMessageToAllEx(COLOR_RCONBLUE,"{add8e6}WEATHER: {FF0000}%s {FFFFFF}Have Changed The Weather ID: {56A4E4}%d", AccountData[playerid][pAdminname], weatherid);
    Servers(playerid, "You Have Changed The Weather To ID: %d.", weatherid);
    return 1;
}

CMD:setint(playerid, params[])
{
    if(pData[playerid][pAdmin] < 1)
            return PermissionError(playerid);

    new otherid, intid;
    if(sscanf(params, "ui", otherid, intid))
    {
        Usage(playerid, "/setint <ID> <INT ID>");
        return true;
    }

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player Is Not Online Ingame");

    SetPlayerInterior(otherid, intid);
    SendCustomMessage(otherid, "INT" ,""RED_E"%s "YELLOW_E"Have Changed Your Int To "SBLUE_E"%d", pData[playerid][pAdminname], intid);
    SendCustomMessage(playerid, "INT" ,""YELLOW_E"You've Changed Int "RED_E"%s "YELLOW_E"to "SBLUE_E"%d", ReturnName(otherid), intid);
    return 1;
}

CMD:gotoco(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 2)
		return PermissionError(playerid);
		
	new Float: pos[3], int;
	if(sscanf(params, "fffd", pos[0], pos[1], pos[2], int)) return Usage(playerid, "/gotoco [x coordinate] [y coordinate] [z coordinate] [interior]");

	Servers(playerid, "Anda telah terteleportasi ke kordinat tersebut.");
	SetPlayerPos(playerid, pos[0], pos[1], pos[2]);
	SetPlayerInterior(playerid, int);
	return 1;
}

CMD:cd(playerid)
{
	if(AccountData[playerid][pAdmin] < 2)
        return PermissionError(playerid);
		
	if(Count != -1) return Error(playerid, "There is already a countdown in progress, wait for it to end!");

	Count = 6;
	countTimer = SetTimer("pCountDown", 1000, 1);

	foreach(new ii : Player)
	{
		showCD[ii] = 1;
	}
	SendClientMessageToAllEx(COLOR_RED, "[SERVER] "LB_E"Admin %s has started a global countdown!", AccountData[playerid][pAdminname]);
	return 1;
}

//---------------[ Admin Level 3 ]------------
CMD:oban(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 3)
	    return PermissionError(playerid);

	new player[24], datez, reason[50];
	if(sscanf(params, "s[24]D(0)s[50]", player, datez, reason))
	{
	    Usage(playerid, "/oban <ban name> <time in days (0 for permanent ban)> <reason>");
	    Info(playerid, "Will ban a player while he is offline. If time isn't specified it will be a perm ban.");
	    return true;
	}
	if(strlen(reason) > 50) return Error(playerid, "Reason must be shorter than 50 characters.");

	foreach(new ii : Player)
	{
		new PlayerName[24];
		GetPlayerName(ii, PlayerName, MAX_PLAYER_NAME);

	    if(strfind(PlayerName, player, true) != -1)
		{
			Error(playerid, "Player is online, you can use /ban on him.");
	  		return true;
	  	}
	}

	new query[128];

	mysql_format(g_SQL, query, sizeof(query), "SELECT ip FROM players WHERE username='%e'", player);
	mysql_tquery(g_SQL, query, "OnOBanQueryData", "issi", playerid, player, reason, datez);
	return true;
}

CMD:unbanucp(playerid, params[])
{
	new ucp[32], reason[64];

	if(AccountData[playerid][pAdmin] < 1)
	    return Error(playerid, "You don't have permission to use this command.");

	if (sscanf(params, "s[32]s[64]", ucp, reason))
	    return Usage(playerid, "/unbanucp [ucp name] [reason]");

	SendClientMessageToAllEx(COLOR_LIGHTRED, "AdmCmd: UCP %s has been unbanned by %s", ucp, AccountData[playerid][pAdminname]);
	SendClientMessageToAllEx(COLOR_LIGHTRED, "Reason: %s", reason);

	new query[500];
	mysql_format(g_SQL, query, sizeof(query),"UPDATE `playerucp` SET `banned` = 0 WHERE `UCP` = '%s'", ucp);
	mysql_query(g_SQL, query);
	return 1;
}

CMD:banucp(playerid, params[])
{
	new userid, reason[64];

	if(AccountData[playerid][pAdmin] < 1)
	    return Error(playerid, "You don't have permission to use this command.");

	if (sscanf(params, "us[64]", userid, reason))
	    return Usage(playerid, "/banucp [playerid/name] [reason]");

    if (userid == INVALID_PLAYER_ID)
	    return Error(playerid, "You have specified an invalid player.");

	SendClientMessageToAllEx(COLOR_LIGHTRED, "AdmCmd: UCP %s has been banned by %s", AccountData[userid][pUCP], AccountData[playerid][pAdminname]);
	SendClientMessageToAllEx(COLOR_LIGHTRED, "Reason: %s", reason);

	new query[500];
	mysql_format(g_SQL, query, sizeof(query),"UPDATE `playerucp` SET `banned` = 1, `banreason` = '%s', `bannedby` = '%s' WHERE `UCP` = '%s'", reason, AccountData[playerid][pAdminname], AccountData[userid][pUCP]);
	mysql_query(g_SQL, query);

	new str[256];
	format(str, sizeof(str),"{FFFFFF}Your UCP has been Banned from this server\n{FF0000}Reason: {FFFFFF}%s\n{FF0000}Banned By: {FFFFFF}%s\n{FFFFFF}For Unbanned please visit our forum at {FF0000}https://discord.gg/cssVGGRTXd", reason, AccountData[playerid][pAdminname]);
	ShowPlayerDialog(userid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "{FFFFFF}Banned Alert - UCP Ban", str, "Close", "");

	KickEx(userid);
	return 1;
}

CMD:unbanip(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
	    return PermissionError(playerid);

	new IP[32];
	if(sscanf(params, "s[32]", IP))
	    return Usage(playerid, "/unbanip [IP]");

	new string[520];
	format(string, sizeof(string), "DELETE FROM banip WHERE IP = '%s'", IP);
	mysql_tquery(g_SQL, string);

	SendClientMessageToAllEx(COLOR_LIGHTRED, "AdmCmd: IP %s has been unbanned from banned list", IP);
	return 1;
}

CMD:banip(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
	    return PermissionError(playerid);

	new IP[32], reason[32];
	if(sscanf(params, "s[32]s[32]", IP, reason))
		return Usage(playerid, "/banip [ip] [reason]");

	new string[520];
	mysql_format(g_SQL, string, sizeof(string), "INSERT INTO banip (IP) VALUES('%s')", IP);
	mysql_tquery(g_SQL, string);

	SendClientMessageToAllEx(COLOR_LIGHTRED, "AdmCmd: IP %s has been banned from the server", IP);
	SendClientMessageToAllEx(COLOR_LIGHTRED, "Reason: %s", reason);

	foreach(new i : Player)
	{
	    if (!strcmp(ReturnIP(i), IP, true))
	    {
			KickEx(i);
		}
	}
	return 1;
}

CMD:reloadweap(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 3)
        return PermissionError(playerid);
	new otherid;
    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/reloadweps [playerid/PartOfName]");

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

    SetWeapons(otherid);
    Servers(playerid, "You have reload %s's weapons.", AccountData[otherid][pName]);
    Servers(otherid, "Admin %s have reload your weapons.", AccountData[playerid][pAdminname]);
    return 1;
}

CMD:resetweap(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 3)
        return PermissionError(playerid);
	new otherid;
    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/resetweps [playerid/PartOfName]");

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

    ResetWeapons(otherid);
    Servers(playerid, "You have reset %s's weapons.", AccountData[otherid][pName]);
    Servers(otherid, "Admin %s have reset your weapons.", AccountData[playerid][pAdminname]);
    new dc[10000];
    format(dc, sizeof(dc),  "```[AdmCmd] %s reset %s's weapons.```", AccountData[playerid][pAdminname], AccountData[otherid][pName]);
    SendDiscordMessage(10, dc);  
    return 1;
}

CMD:setlevel(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 3)
        return PermissionError(playerid);
	
	new jumlah, otherid;
	if(sscanf(params, "ud", otherid, jumlah))
        return Usage(playerid, "/setlevel [playerid id/name] <jumlah>");
	
	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");
		
	AccountData[otherid][pLevel] = jumlah;
	SetPlayerScore(otherid, jumlah);
	SendStaffMessage(COLOR_RED, "%s telah men set jumlah level player %s", AccountData[playerid][pAdminname], AccountData[otherid][pName]);
	Servers(otherid, "Admin %s telah men set level anda", AccountData[playerid][pAdminname]);
    new dc[10000];
    format(dc, sizeof(dc),  "```[AdmCmd] %s telah men set jumlah level player %s.```", AccountData[playerid][pAdminname], AccountData[otherid][pName]);
    SendDiscordMessage(10, dc);  
	return 1;
}

CMD:saveall(playerid, params[])
{
    if(pData[playerid][pAdmin] < 1)
        return PermissionError(playerid);
    
    foreach(new i : Player)
    {
        if(AccountData[i][pSpawned])
        {
            UpdatePlayerData(i);
        }
    }
    SendClientMessageToAllEx(-1, "{C6E2FF}[AdmCmd]{FF0000} %s {C6E2FF}Telah membackup semua data pemain online ke Nexus Database", AccountData[playerid][pAdminname]);
    return 1;
}

CMD:healall(playerid, params[])
{
    if (AccountData[playerid][pAdmin] < 7)
	    return PermissionError(playerid);
	foreach(new i : Player)
	{
		SetHealth(i, 100);
	}
	SendClientMessageToAllEx(COLOR_IVORY, "{C6E2FF}[AdmCmd] {FF0000}%s {C6E2FF}Telah memberi darah ke semua player dikota", AccountData[playerid][pAdminname]);
	return 1;
}

CMD:sethbeall(playerid, params[])
{
	if(pData[playerid][pAdmin] < 6)
        return PermissionError(playerid);

    new mstr[512];
	format(mstr, sizeof(mstr), "ADMIN | %s: {ffffff}telah menetapkan 100 jumlah hbe bagi semua player online.", pData[playerid][pAdminname]);
    foreach(new i : Player)
	{
		pData[i][pHunger] = 100;
		pData[i][pEnergy] = 100;
	    SendClientMessage(i, COLOR_RED, mstr);
	}
	return 1;
}

CMD:setgender(playerid, params[])
{
	if(pData[playerid][pAdmin] < 6)
        return PermissionError(playerid);
	
	new jumlah, otherid, string[128];
	if(sscanf(params, "ud", otherid, jumlah))
        return Usage(playerid, "/setgender [playerid id/name] [gender] (1.Pria 2.Wanita)");
	
	if(jumlah < 1 || jumlah > 2)
		return Error(playerid, "Gender only type 1 or 2");

	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");
    {
		if(jumlah == 1)
	    {
	    	string = "Pria";
	    }
	    else
	    {
	    	string = "Wanita";
	    }
	    pData[otherid][pGender] = jumlah;
		SendStaffMessage(COLOR_RED, "%s telah men set gender player %s menjadi %s", pData[playerid][pAdminname], pData[otherid][pName], string);
		Servers(otherid, "Admin %s telah men set gender anda menjadi %s", pData[playerid][pAdminname], string);
	}
    return 1;
}

CMD:sethbe(playerid, params[])
{
	if(pData[playerid][pAdmin] < 5)
        return PermissionError(playerid);
	
	new jumlah, otherid;
	if(sscanf(params, "ud", otherid, jumlah))
        return SyntaxMsg(playerid, "/sethbe [playerid id/name] <jumlah>");
	
	if(!IsPlayerConnected(otherid))
        return ErrorMsg(playerid, "Player belum masuk!");
		
	pData[otherid][pHunger] = jumlah;
	pData[otherid][pEnergy] = jumlah;
	
	pData[otherid][pSick] = 0;
	SetPlayerDrunkLevel(playerid, 0);
	SendStaffMessage(COLOR_RED, "%s Has Change Player's HBE %s", pData[playerid][pAdminname], pData[otherid][pName]);
	Servers(otherid, "Admin %s Has Change Player's HBE You", pData[playerid][pAdminname]);
	return 1;
}

//----------------------------[ Admin Level 4 ]---------------
CMD:setname(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 4)
		return PermissionError(playerid);
	new otherid, tmp[20];
	if(sscanf(params, "is[20]", otherid, tmp))
	{
	   	Usage(playerid, "/setname <ID/Name> <newname>");
	    return 1;
	}
	if(!IsPlayerConnected(otherid)) return Error(playerid, "Player belum masuk!");
	if(AccountData[otherid][IsLoggedIn] == false)	return Error(playerid, "That player is not logged in.");
	
	if(strlen(tmp) < 4) return Error(playerid, "New name can't be shorter than 4 characters!");
	if(strlen(tmp) > 20) return Error(playerid, "New name can't be longer than 20 characters!");

	if(!IsValidName(tmp)) return Error(playerid, "Name contains invalid characters, please doublecheck!");
	new query[248];
	mysql_format(g_SQL, query, sizeof(query), "SELECT username FROM players WHERE username='%s'", tmp);
	mysql_tquery(g_SQL, query, "SetName", "iis", otherid, playerid, tmp);
	return 1;
}


// SetName Callback
function SetName(otherplayer, playerid, nname[])
{
	if(!cache_num_rows())
	{
		new oldname[24], newname[24], query[248];
		GetPlayerName(otherplayer, oldname, sizeof(oldname));
		
		mysql_format(g_SQL, query, sizeof(query), "UPDATE players SET username='%s' WHERE UCP=%s", nname, AccountData[otherplayer][pUCP]);
		mysql_tquery(g_SQL, query);
		
		Servers(otherplayer, "Admin %s telah mengganti nickname anda menjadi (%s)", AccountData[playerid][pAdminname], nname);
		Info(otherplayer, "Pastikan anda mengingat dan mengganti nickname anda pada saat login kembali!");
		SendStaffMessage(COLOR_RED, "Admin %s telah mengganti nickname player %s(%d) menjadi %s", AccountData[playerid][pAdminname], oldname, otherplayer, nname);
		
		SetPlayerName(otherplayer, nname);
		GetPlayerName(otherplayer, newname, sizeof(newname));
		AccountData[otherplayer][pName] = newname;
		// // House
		// foreach(new h : Houses)
		// {
		// 	if(!strcmp(hData[h][hOwner], oldname, true))
   		// 	{
   		// 	    // Has House
   		// 	    format(hData[h][hOwner], 24, "%s", newname);
        //   		mysql_format(g_SQL, query, sizeof(query), "UPDATE houses SET owner='%s' WHERE ID=%d", newname, h);
		// 		mysql_tquery(g_SQL, query);
		// 		House_Refresh(h);
		// 		House_Save(h);
		// 	}
		// }
		// Bisnis
		foreach(new b : Bisnis)
		{
			if(!strcmp(bData[b][bOwner], oldname, true))
   			{
   			    // Has Business
   			    format(bData[b][bOwner], 24, "%s", newname);
          		mysql_format(g_SQL, query, sizeof(query), "UPDATE bisnis SET owner='%s' WHERE ID=%d", newname, b);
				mysql_tquery(g_SQL, query);
				Bisnis_Refresh(b);
				Bisnis_Save(b);
			}
		}
		if(AccountData[otherplayer][pOnBuyToys] == true)
		{
			mysql_format(g_SQL, query, sizeof(query), "UPDATE toys SET Owner='%s' WHERE Owner='%s'", newname, oldname);
			mysql_tquery(g_SQL, query);
		}
		/*// Update Family
		if(pGroupRank[otherplayer] == 6)
		{
			format(query, sizeof(query), "UPDATE groups SET gFounder='%s' WHERE gFounder='%s'", newname, oldname);
			MySQL_updateQuery(query);
		}*/
	}
	else
	{
	    // Name Exists
		Error(playerid, "The name "DARK_E"'%s' "WHITE_E"already exists in the database, please use a different name!", nname);
	}
    return 1;
}

function ChangeName(playerid, nname[])
{
	if(!cache_num_rows())
	{
		if(AccountData[playerid][pGold] < 500) return Error(playerid, "Not enough gold!");
		AccountData[playerid][pGold] -= 500;
		
		new oldname[24], newname[24], query[248];
		GetPlayerName(playerid, oldname, sizeof(oldname));
		
		mysql_format(g_SQL, query, sizeof(query), "UPDATE players SET username='%s' WHERE UCP=%s", nname, AccountData[playerid][pUCP]);
		mysql_tquery(g_SQL, query);
		
		Servers(playerid, "Anda telah mengganti nickname anda menjadi (%s)", nname);
		Info(playerid, "Pastikan anda mengingat dan mengganti nickname anda pada saat login kembali!");
		SendStaffMessage(COLOR_RED, "Player %s(%d) telah mengganti nickname menjadi %s(%d)", oldname, playerid, nname, playerid);
		
		SetPlayerName(playerid, nname);
		GetPlayerName(playerid, newname, sizeof(newname));
		AccountData[playerid][pName] = newname;
		// // House
		// foreach(new h : Houses)
		// {
		// 	if(!strcmp(hData[h][hOwner], oldname, true))
   		// 	{
   		// 	    // Has House
   		// 	    format(hData[h][hOwner], 24, "%s", newname);
        //   		mysql_format(g_SQL, query, sizeof(query), "UPDATE houses SET owner='%s' WHERE ID=%d", newname, h);
		// 		mysql_tquery(g_SQL, query);
		// 		House_Refresh(h);
		// 		House_Save(h);
		// 	}
		// }
		// Bisnis
		foreach(new b : Bisnis)
		{
			if(!strcmp(bData[b][bOwner], oldname, true))
   			{
   			    // Has Business
   			    format(bData[b][bOwner], 24, "%s", newname);
          		mysql_format(g_SQL, query, sizeof(query), "UPDATE bisnis SET owner='%s' WHERE ID=%d", newname, b);
				mysql_tquery(g_SQL, query);
				Bisnis_Refresh(b);
				Bisnis_Save(b);
			}
		}
		if(AccountData[playerid][pOnBuyToys] == true)
		{
			mysql_format(g_SQL, query, sizeof(query), "UPDATE toys SET Owner='%s' WHERE Owner='%s'", newname, oldname);
			mysql_tquery(g_SQL, query);
		}
		/*// Update Family
		if(pGroupRank[otherplayer] == 6)
		{
			format(query, sizeof(query), "UPDATE groups SET gFounder='%s' WHERE gFounder='%s'", newname, oldname);
			MySQL_updateQuery(query);
		}*/
	}
	else
	{
	    // Name Exists
		Error(playerid, "The name "DARK_E"'%s' "WHITE_E"already exists in the database, please use a different name!", nname);
		return 1;
	}
    return 1;
}


CMD:giveweap(playerid, params[])
{
    static
        weaponid,
        ammo;
		
	new otherid;
    if(AccountData[playerid][pAdmin] < 4)
        return PermissionError(playerid);

    if(sscanf(params, "udI(250)", otherid, weaponid, ammo))
        return Usage(playerid, "/givewep [playerid/PartOfName] [weaponid] [ammo]");

    if(otherid == INVALID_PLAYER_ID)
        return Error(playerid, "You cannot give weapons to disconnected players.");

    if(weaponid <= 0 || weaponid > 46 || (weaponid >= 19 && weaponid <= 21))
        return Error(playerid, "You have specified an invalid weapon.");

    GiveWeaponToPlayer(otherid, weaponid, ammo);
    Servers(playerid, "You have give %s a %s with %d ammo.", AccountData[otherid][pName], ReturnWeaponName(weaponid), ammo);
    SendAdminMessage(COLOR_RED, "%s have given %s with %s ammo %d", AccountData[playerid][pAdminname], AccountData[otherid][pName], ReturnWeaponName(weaponid), ammo);
    return 1;
}

CMD:setfaction(playerid, params[])
{
	new fid, rank, otherid, tmp[64];
    if(AccountData[playerid][pAdmin] < 4)
        return PermissionError(playerid);

    if(sscanf(params, "udd", otherid, fid, rank))
        return Usage(playerid, "/setfaction [playerid/PartOfName] [1.SAPD, 2.SAGS, 3.SAMD, 4.SANEW 5.LOUNGE 6.MAXIM 7.MEKANIK] [rank 1-12]");

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");
	
	if(AccountData[otherid][pFamily] != -1)
		return Error(playerid, "Player tersebut sudah bergabung family");

    if(fid < 0 || fid > 8)
        return Error(playerid, "You have specified an invalid faction ID 0 - 4.");
		
	if(rank < 1 || rank > 12)
        return Error(playerid, "You have specified an invalid rank 1 - 6.");

	if(fid == 0)
	{
		AccountData[otherid][pFaction] = 0;
		AccountData[otherid][pFactionRank] = 0;
		Servers(playerid, "You have removed %s's from faction.", AccountData[otherid][pName]);
		Servers(otherid, "%s has removed your faction.", AccountData[playerid][pName]);
		SendAdminMessage(COLOR_RED, "%s set faction %s ke %d with rank %d", AccountData[playerid][pAdminname], pData[otherid][pName], fid, rank);
	}
	else
	{
		AccountData[otherid][pFaction] = fid;
		AccountData[otherid][pFactionRank] = rank;
		Servers(playerid, "You have set %s's faction ID %d with rank %d.", AccountData[otherid][pName], fid, rank);
		Servers(otherid, "%s has set your faction ID to %d with rank %d.", AccountData[playerid][pName], fid, rank);
		SendAdminMessage(COLOR_RED, "%s set faction %s ke %d with rank %d", AccountData[playerid][pAdminname], pData[otherid][pName], fid, rank);
	}
	
	format(tmp, sizeof(tmp), "%d(%d rank)", fid, rank);
	StaffCommandLog("SETFACTION", playerid, otherid, tmp);
    return 1;
}

CMD:setleader(playerid, params[])
{
	new fid, otherid, tmp[64];
    if(AccountData[playerid][pAdmin] < 4)
        return PermissionError(playerid);

    if(sscanf(params, "ud", otherid, fid))
        return Usage(playerid, "/setleader [playerid/PartOfName] [0.None, 1.SAPD, 2.SAGS, 3.SAMD, 4.SANEW, 5.LOUNGE 6.MAXIM 7.MEKANIK]");

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

    if(fid < 0 || fid > 8)
        return Error(playerid, "You have specified an invalid faction ID 0 - 5.");

	if(fid == 0)
	{
		AccountData[otherid][pFaction] = 0;
		AccountData[otherid][pFactionLead] = 0;
		AccountData[otherid][pFactionRank] = 0;
		Servers(playerid, "You have removed %s's from faction leader.", AccountData[otherid][pName]);
		Servers(otherid, "%s has removed your faction leader.", AccountData[playerid][pName]);
		SendAdminMessage(COLOR_RED, "%s set faction %s ke %d", AccountData[playerid][pAdminname], pData[otherid][pName], fid);
	}
	else
	{
		AccountData[otherid][pFaction] = fid;
		AccountData[otherid][pFactionLead] = fid;
		AccountData[otherid][pFactionRank] = 13;
		Servers(playerid, "You have set %s's faction ID %d with leader.", AccountData[otherid][pName], fid);
		Servers(otherid, "%s has set your faction ID to %d with leader.", AccountData[playerid][pName], fid);
		SendAdminMessage(COLOR_RED, "%s set faction %s ke %d", AccountData[playerid][pAdminname], pData[otherid][pName], fid);
	}
	
	format(tmp, sizeof(tmp), "%d", fid);
	StaffCommandLog("SETLEADER", playerid, otherid, tmp);
    return 1;
}

CMD:takemoney(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 5)
		return PermissionError(playerid);
		
	new money, otherid;
	if(sscanf(params, "ud", otherid, money))
	{
	    Usage(playerid, "/takemoney <ID/Name>");
	    return true;
	}

	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

	Inventory_Set(otherid, "Money", 1212, 4500);
	SendClientMessageToAllEx(COLOR_RED, "Server: {ffff00}Admin %s(%i) has taken away money "RED_E"%s {ffff00}from 4500", AccountData[playerid][pAdminname], FormatMoney(money), AccountData[otherid][pName]);
	return true;

	#if defined DISCORD
		DCC_SendChannelMessage(DCC_Channel:DCC_FindChannelById("1276226906655555624"), sprintf("[%s] %s has taken away money "RED_E"%s {ffff00}from 4500. ", GetServerTimeString(), AccountData[playerid][pAdminname], AccountData[otherid][pName]));
	#endif
}


CMD:setfam(playerid, params[])
{
	new famid, otherid;
    if(pData[playerid][pAdmin] < 5)
        return PermissionError(playerid);

    if(sscanf(params, "ud", otherid, famid))
        return Usage(playerid, "/setfam [playerid/PartOfName] [-1 = untuk reset]");

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player not connected!");

	if(famid == 0)
	{
		pData[otherid][pFamily] = 0;
		//pData[otherid][fLeader] = 0;
		pData[otherid][pFamilyRank] = 0;
		Servers(playerid, "You have removed %s's from family.", pData[otherid][pName]);
		Servers(otherid, "%s has removed your family stats.", pData[playerid][pName]);
		SendAdminMessage(COLOR_RED, "%s set family %s ke %d", AccountData[playerid][pAdminname], pData[otherid][pName], famid);
	}
	else
	{
		pData[otherid][pFamily] = famid;
		pData[otherid][pFamilyRank] = 6;
		Servers(playerid, "You have set %s's family ID %d with Member.", pData[otherid][pName], famid);
		Servers(otherid, "%s has set your family ID to %d with Member.", pData[playerid][pName], famid);
		SendAdminMessage(COLOR_RED, "%s set family %s ke %d", AccountData[playerid][pAdminname], pData[otherid][pName], famid);
	}
    return 1;
}

CMD:v(playerid, params[])
{
    static
        model[32],
        color1,
        color2;

    if(AccountData[playerid][pAdmin] < 4)
        return PermissionError(playerid);

    if(sscanf(params, "s[32]I(0)I(0)", model, color1, color2))
        return Usage(playerid, "/v [model id/name] <color 1> <color 2>");

    if((model[0] = GetVehicleModelByName(model)) == 0)
        return Error(playerid, "Invalid model ID.");

    static
        Float:x,
        Float:y,
        Float:z,
        Float:a,
        vehicleid;

    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, a);

    vehicleid = CreateVehicle(model[0], x, y, z, a, color1, color2, 0);
    AdminVehicle{vehicleid} = true;

    if(GetPlayerInterior(playerid) != 0)
        LinkVehicleToInterior(vehicleid, GetPlayerInterior(playerid));

    if(GetPlayerVirtualWorld(playerid) != 0)
        SetVehicleVirtualWorld(vehicleid, GetPlayerVirtualWorld(playerid));

    // if(IsABoat(vehicleid) || IsAPlane(vehicleid) || IsAHelicopter(vehicleid))
    //     PutPlayerInVehicle(playerid, vehicleid, 0);

    SetVehicleNumberPlate(vehicleid, "DPR-ADMIN");
    SetVehicleFuel(vehicleid, 100);
 	AddVehicleComponent(vehicleid, 1010);
    AddVehicleComponent(vehicleid, 1082);     
    PutPlayerInVehicle(playerid, vehicleid, 0);
	SendStaffMessage(COLOR_LRED, "%s {C6E2FF}spawns vehicle {FF0000}%s{C6E2FF} with color {FF0000}(%d, %d)", AccountData[playerid][pAdminname], GetVehicleModelName(model[0]), color1, color2);
    return 1;
}

CMD:dv(playerid, params[])
{
	new vehicleid = GetPlayerVehicleID(playerid);

    if(AccountData[playerid][pAdmin] < 2)
	{
	    return Error(playerid, "You don't have permission to use this command!");
	}
	if(AdminVehicle{vehicleid})
	{
	    DestroyVehicle(vehicleid);
	    AdminVehicle{vehicleid} = false;
	    return Servers(playerid, "Kendaraan admin dihancurkan.");
	}

	for(new i = 1; i < MAX_VEHICLES; i ++)
	{
	    if(AdminVehicle{i})
	    {
	        DestroyVehicle(i);
	        AdminVehicle{i} = false;
		}
	}

	SendStaffMessage(COLOR_LRED, "%s Destroy all vehicles spawned by Admin.", AccountData[playerid][pAdminname]);
	return 1;
}


CMD:agl(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 2)
        return PermissionError(playerid);
	
	new otherid;
	if(sscanf(params, "u", otherid))
        return Usage(playerid, "/agl [playerid id/name]");
	
	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");
		
	SendStaffMessage(COLOR_RED, "%s telah memberi sim kepada player %s", AccountData[playerid][pAdminname], AccountData[otherid][pName]);
	Servers(otherid, "Admin %s telah memberi sim anda", AccountData[playerid][pAdminname]);
	return 1;
}
//-----------------------------[ Admin Level 5 ]------------------
CMD:settwittername(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
		return PermissionError(playerid);
	
	new aname[128], otherid, query[128], string[63];
	if(sscanf(params, "us[128]", otherid, aname))
	{
	    Usage(playerid, "/settwittername <ID/Name> <Twitter name>");
	    return true;
	}
	
	format(string, sizeof(string), "%s", aname);
	AccountData[otherid][pRegTwitter] = 1;
	mysql_format(g_SQL, query, sizeof(query), "SELECT twittername FROM players WHERE twittername='%s'", aname);
	mysql_tquery(g_SQL, query, "a_ChangeTwitterName", "iis", otherid, playerid, aname);
	return 1;
}

CMD:setadminname(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 5)
		return PermissionError(playerid);
	
	new aname[128], otherid, query[128];
	if(sscanf(params, "us[128]", otherid, aname))
	{
	    Usage(playerid, "/setadminname <ID/Name> <admin name>");
	    return true;
	}
	
	mysql_format(g_SQL, query, sizeof(query), "SELECT adminname FROM players WHERE adminname='%s'", aname);
	mysql_tquery(g_SQL, query, "a_ChangeAdminName", "iis", otherid, playerid, aname);
	return 1;
}

CMD:setbankmoney(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 5)
		return PermissionError(playerid);
		
	new money, otherid, tmp[64];
	if(sscanf(params, "ud", otherid, money))
	{
	    Usage(playerid, "/setbankmoney <ID/Name> <money>");
	    return true;
	}

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");
	
	AccountData[playerid][pBankMoney] = money;
	
	Servers(playerid, "Kamu telah mengset uang rekening banki %s(%d) menjadi %s!", AccountData[otherid][pName], otherid, FormatMoney(money));
	Servers(otherid, "Admin %s telah mengset uang rekening bank anda menjadi %s!",AccountData[playerid][pAdminname], FormatMoney(money));
	
	format(tmp, sizeof(tmp), "%d", money);
	StaffCommandLog("SETBANKMONEY", playerid, otherid, tmp);

    new dc[10000];
    format(dc, sizeof(dc),  "```[AdmCmd] %s telah mengset uang rekening banki %s(%d) menjadi %s.```", AccountData[playerid][pAdminname], AccountData[otherid][pName], otherid, FormatMoney(money));
    SendDiscordMessage(10, dc);  
	return 1;
}

CMD:givebankmoney(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 5)
		return PermissionError(playerid);
		
	new money, otherid, tmp[64];
	if(sscanf(params, "ud", otherid, money))
	{
	    Usage(playerid, "/givebankmoney <ID/Name> <money>");
	    return true;
	}

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");
	
	AccountData[playerid][pBankMoney] += money;
	
	Servers(playerid, "Kamu telah memberikan uang rekening bank %s(%d) dengan jumlah %s!", AccountData[otherid][pName], otherid, FormatMoney(money));
	Servers(otherid, "Admin %s telah memberikan uang rekening bank kepada anda dengan jumlah %s!", AccountData[playerid][pAdminname], FormatMoney(money));
	
	format(tmp, sizeof(tmp), "%d", money);
	StaffCommandLog("GIVEBANKMONEY", playerid, otherid, tmp);

    new dc[10000];
    format(dc, sizeof(dc),  "```[AdmCmd] %s telah memberikan uang rekening bank %s(%d) dengan jumlah %s.```", AccountData[playerid][pAdminname], AccountData[otherid][pName], otherid, FormatMoney(money));
    SendDiscordMessage(10, dc);  
	return 1;
}

CMD:setvw(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 1)
        return PermissionError(playerid);
	
	new jumlah, otherid;
	if(sscanf(params, "ud", otherid, jumlah))
        return Usage(playerid, "/setvw [playerid id/name] <virtual world>");
	
	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");
		
	SetPlayerVirtualWorld(otherid, jumlah);
	Servers(otherid, "Admin %s telah men set Virtual World anda", AccountData[playerid][pAdminname]);
	return 1;
}

CMD:explode(playerid, params[])
{
    if(AccountData[playerid][pAdmin] < 5)
        return PermissionError(playerid);
	new Float:POS[3], otherid, giveplayer[24];
	if(sscanf(params, "u", otherid))
	{
		Usage(playerid, "/explode <ID/Name>");
		return true;
	}

	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

	GetPlayerName(otherid, giveplayer, sizeof(giveplayer));

	Servers(playerid, "You have exploded %s(%i).", giveplayer, otherid);
	GetPlayerPos(otherid, POS[0], POS[1], POS[2]);
	CreateExplosion(POS[0], POS[1], POS[2], 7, 5.0);
	return true;
}

//--------------------------[ Admin Level 6 ]-------------------
CMD:setadminlevel(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 6)
		return PermissionError(playerid);
	
	new alevel, otherid, tmp[64];
	if(sscanf(params, "ud", otherid, alevel))
	{
	    Usage(playerid, "/setadminlevel <ID/Name> <level 0 - 4>");
	    return true;
	}
	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");
	if(alevel > 6)
		return Error(playerid, "Level can't be higher than 6!");
	if(alevel < 0)
		return Error(playerid, "Level can't be lower than 0!");
	
	if(AccountData[otherid][IsLoggedIn] == false)
	{
		Error(playerid, "Player %s(%i) isn't logged in!", AccountData[otherid][pName], otherid);
		return true;
	}
	AccountData[otherid][pAdmin] = alevel;
	Servers(playerid, "You has set admin level %s(%d) to level %d", AccountData[otherid][pName], otherid, alevel);
	Servers(otherid, "%s(%d) has set your admin level to %d", AccountData[otherid][pName], playerid, alevel);
	
	format(tmp, sizeof(tmp), "%d", alevel);
	StaffCommandLog("SETADMINLEVEL", playerid, otherid, tmp);

    new dc[10000];
    format(dc, sizeof(dc),  "```[AdmCmd] %s set admin level %s(%d) to level %d.```", AccountData[playerid][pAdminname], AccountData[otherid][pName], otherid, alevel);
    SendDiscordMessage(10, dc);      
	return 1;
}

CMD:setadmin(playerid, params[])
{
	if(pData[playerid][pAdmin] < 10)
		return PermissionError(playerid);
	
	new alevel, otherid, tmp[64];
	if(sscanf(params, "ud", otherid, alevel))
	{
	    SyntaxMsg(playerid, "/setadminlevel <ID/Name> <level 6 - 9>");
	    return true;
	}
	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");
	if(alevel > 9)
		return Error(playerid, "Level can't be higher than 9!");
	if(alevel < 6)
		return Error(playerid, "Level can't be lower than 0!");
	
	if(pData[otherid][IsLoggedIn] == false)
	{
		Error(playerid, "Player %s(%i) isn't logged in!", pData[otherid][pName], otherid);
		return true;
	}
	pData[otherid][pAdmin] = alevel;
	Servers(playerid, "You has set admin level %s(%d) to level %d", pData[otherid][pName], otherid, alevel);
	Servers(otherid, "%s(%d) has set your admin level to %d", pData[otherid][pName], playerid, alevel);
	
	format(tmp, sizeof(tmp), "%d", alevel);
	StaffCommandLog("SETADMINLEVEL", playerid, otherid, tmp);

    new dc[10000];
    format(dc, sizeof(dc),  "```[AdmCmd] %s set admin level %s(%d) to level %d.```", AccountData[playerid][pAdminname], AccountData[otherid][pName], otherid, alevel);
    SendDiscordMessage(10, dc);    
	return 1;
}
CMD:setadminlvl(playerid, params[])
{
	if(pData[playerid][pAdmin] < 11)
		return PermissionError(playerid);
	
	new alevel, otherid, tmp[64];
	if(sscanf(params, "ud", otherid, alevel))
	{
	    SyntaxMsg(playerid, "/setadminlevel <ID/Name> <level 0 - 10>");
	    return true;
	}
	if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");
	if(alevel > 10)
		return Error(playerid, "Level can't be higher than 10!");
	if(alevel < 0)
		return Error(playerid, "Level can't be lower than 0!");
	
	if(pData[otherid][IsLoggedIn] == false)
	{
		Error(playerid, "Player %s(%i) isn't logged in!", pData[otherid][pName], otherid);
		return true;
	}
	pData[otherid][pAdmin] = alevel;
	Servers(playerid, "You has set admin level %s(%d) to level %d", pData[otherid][pName], otherid, alevel);
	Servers(otherid, "%s(%d) has set your admin level to %d", pData[otherid][pName], playerid, alevel);
	
	format(tmp, sizeof(tmp), "%d", alevel);
	StaffCommandLog("SETADMINLEVEL", playerid, otherid, tmp);

    new dc[10000];
    format(dc, sizeof(dc),  "```[AdmCmd] %s set admin level %s(%d) to level %d.```", AccountData[playerid][pAdminname], AccountData[otherid][pName], otherid, alevel);
    SendDiscordMessage(10, dc);    
	return 1;
}

CMD:offsetadmin(playerid, params[])
{
	if(pData[playerid][pAdmin] < 10)
		return PermissionError(playerid);

	new username[MAX_PLAYER_NAME];
    if(sscanf(params, "s[24]", username))
        return Usage(playerid, "/offsetadmin [PartOfName]");
		
	if(IsPlayerOnline(username))
		return Error(playerid, "Player tersebut online.");

	new query[200];	
	mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM `players` WHERE `username`='%s'", username);
	mysql_tquery(g_SQL, query, "AdminKickOffline", "is", playerid, username);	
	return 1;
}

forward AdminKickOffline(playerid, username[]);
public AdminKickOffline(playerid, username[])
{
	new rows = cache_num_rows(), adm, id;
	
	cache_get_value_name_int(0, "admin", adm);
	cache_get_value_name_int(0, "reg_id", id);
	if(rows > 0)
	{
		new query[128];
		mysql_format(g_SQL, query, sizeof(query), "UPDATE players SET admin=0 WHERE reg_id=%d", id);
		mysql_tquery(g_SQL, query);
	
		Info(playerid, "Kamu berhasil kick %s dari admin", username);
	}
	else
	{
		Error(playerid, "Nama tersebut tidak ada admin Nexus");
	}
	return 1;
}

CMD:setprice(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 6)
        return PermissionError(playerid);
		
	new name[64], string[128];
	if(sscanf(params, "s[64]S()[128]", name, string))
    {
        Usage(playerid, "/setprice [name] [price]");
        SendClientMessage(playerid, COLOR_YELLOW, "[NAMES]:{FFFFFF} [MaterialPrice], [LumberPrice], [ComponentPrice], [MetalPrice], [GasOilPrice], [CoalPrice], [ProductPrice]");
		SendClientMessage(playerid, COLOR_YELLOW, "[NAMES]:{FFFFFF} [FoodPrice], [FishPrice], [GsPrice] [ObatPrice]");
        return 1;
    }
	if(!strcmp(name, "materialprice", true))
    {
		new price;
        if(sscanf(string, "d", price))
            return Usage(playerid, "/setprice [materialprice] [price]");

        if(price < 0 || price > 5000)
            return Error(playerid, "Kamu harus menspesifi setidaknya dari 0 sampai 5000.");

        MaterialPrice = price;
		Server_Save();
        SendAdminMessage(COLOR_RED, "%s set material price to %s.", AccountData[playerid][pAdminname], FormatMoney(price));
    }
	else if(!strcmp(name, "lumberprice", true))
    {
		new price;
        if(sscanf(string, "d", price))
            return Usage(playerid, "/setprice [lumberprice] [price]");

        if(price < 0 || price > 5000)
            return Error(playerid, "Kamu harus menspesifi setidaknya dari 0 sampai 5000.");

        LumberPrice = price;
		Server_Save();
        SendAdminMessage(COLOR_RED, "%s set lumber price to %s.", AccountData[playerid][pAdminname], FormatMoney(price));
    }
	else if(!strcmp(name, "componentprice", true))
    {
		new price;
        if(sscanf(string, "d", price))
            return Usage(playerid, "/setprice [componentprice] [price]");

        if(price < 0 || price > 5000)
            return Error(playerid, "Kamu harus menspesifi setidaknya dari 0 sampai 5000.");

        ComponentPrice = price;
		Server_Save();
        SendAdminMessage(COLOR_RED, "%s set component price to %s.", AccountData[playerid][pAdminname], FormatMoney(price));
    }
	else if(!strcmp(name, "metalprice", true))
    {
		new price;
        if(sscanf(string, "d", price))
            return Usage(playerid, "/setprice [metalprice] [price]");

        if(price < 0 || price > 5000)
            return Error(playerid, "Kamu harus menspesifi setidaknya dari 0 sampai 5000.");

        MetalPrice = price;
		Server_Save();
        SendAdminMessage(COLOR_RED, "%s set metal price to %s.", AccountData[playerid][pAdminname], FormatMoney(price));
    }
	else if(!strcmp(name, "gasoilprice", true))
    {
		new price;
        if(sscanf(string, "d", price))
            return Usage(playerid, "/setprice [gasoilprice] [price]");

        if(price < 0 || price > 5000)
            return Error(playerid, "Kamu harus menspesifi setidaknya dari 0 sampai 5000.");

        GasOilPrice = price;
		Server_Save();
        SendAdminMessage(COLOR_RED, "%s set gasoil price to %s.", AccountData[playerid][pAdminname], FormatMoney(price));
    }
	else if(!strcmp(name, "coalprice", true))
    {
		new price;
        if(sscanf(string, "d", price))
            return Usage(playerid, "/setprice [coalprice] [price]");

        if(price < 0 || price > 5000)
            return Error(playerid, "Kamu harus menspesifi setidaknya dari 0 sampai 5000.");

        CoalPrice = price;
		Server_Save();
        SendAdminMessage(COLOR_RED, "%s set coal price to %s.", AccountData[playerid][pAdminname], FormatMoney(price));
    }
	else if(!strcmp(name, "productprice", true))
    {
		new price;
        if(sscanf(string, "d", price))
            return Usage(playerid, "/setprice [productprice] [price]");

        if(price < 0 || price > 5000)
            return Error(playerid, "Kamu harus menspesifi setidaknya dari 0 sampai 5000.");

        ProductPrice = price;
		Server_Save();
        SendAdminMessage(COLOR_RED, "%s set product price to %s.", AccountData[playerid][pAdminname], FormatMoney(price));
    }
	else if(!strcmp(name, "medicineprice", true))
    {
		new price;
        if(sscanf(string, "d", price))
            return Usage(playerid, "/setprice [medicineprice] [price]");

        if(price < 0 || price > 5000)
            return Error(playerid, "Kamu harus menspesifi setidaknya dari 0 sampai 5000.");

        MedicinePrice = price;
		Server_Save();
        SendAdminMessage(COLOR_RED, "%s set medicine price to %s.", AccountData[playerid][pAdminname], FormatMoney(price));
    }
	else if(!strcmp(name, "medkitprice", true))
    {
		new price;
        if(sscanf(string, "d", price))
            return Usage(playerid, "/setprice [medkitprice] [price]");

        if(price < 0 || price > 5000)
            return Error(playerid, "Kamu harus menspesifi setidaknya dari 0 sampai 5000.");

        MedkitPrice = price;
		Server_Save();
        SendAdminMessage(COLOR_RED, "%s set medkit price to %s.", AccountData[playerid][pAdminname], FormatMoney(price));
    }
	else if(!strcmp(name, "foodprice", true))
    {
		new price;
        if(sscanf(string, "d", price))
            return Usage(playerid, "/setprice [foodprice] [price]");

        if(price < 0 || price > 5000)
            return Error(playerid, "Kamu harus menspesifi setidaknya dari 0 sampai 5000.");

        FoodPrice = price;
		Server_Save();
        SendAdminMessage(COLOR_RED, "%s set food price to %s.", AccountData[playerid][pAdminname], FormatMoney(price));
    }
	else if(!strcmp(name, "fishprice", true))
    {
		new price;
        if(sscanf(string, "d", price))
            return Usage(playerid, "/setprice [fishprice] [price]");

        if(price < 0 || price > 5000)
            return Error(playerid, "Kamu harus menspesifi setidaknya dari 0 sampai 5000.");

        FishPrice = price;
		Server_Save();
        SendAdminMessage(COLOR_RED, "%s set fish price to %s.", AccountData[playerid][pAdminname], FormatMoney(price));
    }
	else if(!strcmp(name, "gsprice", true))
    {
		new price;
        if(sscanf(string, "d", price))
            return Usage(playerid, "/setprice [gsprice] [price]");

        if(price < 0 || price > 5000)
            return Error(playerid, "Kamu harus menspesifi setidaknya dari 0 sampai 5000.");

        GStationPrice = price;
		foreach(new gsid : GStation)
		{
			if(Iter_Contains(GStation, gsid))
			{
				GStation_Save(gsid);
				GStation_Refresh(gsid);
			}
		}
		Server_Save();
        SendAdminMessage(COLOR_RED, "%s set gs price to %s.", AccountData[playerid][pAdminname], FormatMoney(price));
    }
    else if(!strcmp(name, "obatprice", true))
    {
		new price;
        if(sscanf(string, "d", price))
            return Usage(playerid, "/setprice [obatprice] [price]");

        if(price < 0 || price > 5000)
            return Error(playerid, "Kamu harus menspesifi setidaknya dari 0 sampai 5000.");

        ObatPrice = price;
		Server_Save();
        SendAdminMessage(COLOR_RED, "%s set obat price to %s.", AccountData[playerid][pAdminname], FormatMoney(price));
    }
	return 1;
}

CMD:setstock(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 6)
        return PermissionError(playerid);
		
	new name[64], string[128];
	if(sscanf(params, "s[64]S()[128]", name, string))
    {
        Usage(playerid, "/setstock [name] [stock]");
        SendClientMessage(playerid, COLOR_YELLOW, "[NAMES]:{FFFFFF} [material], [component], [product], [gasoil] [food] [obat]");
        return 1;
    }
	if(!strcmp(name, "material", true))
    {
		new stok;
        if(sscanf(string, "d", stok))
            return Usage(playerid, "/setstok [material] [stok]");

        if(stok < 0 || stok > 5000)
            return Error(playerid, "Kamu harus menspesifi setidaknya dari 0 sampai 5000.");

        Material = stok;
		Server_Save();
        SendAdminMessage(COLOR_RED, "%s set material to %d.", AccountData[playerid][pAdminname], stok);
    }
	else if(!strcmp(name, "component", true))
    {
		new stok;
        if(sscanf(string, "d", stok))
            return Usage(playerid, "/setstok [component] [stok]");

        if(stok < 0 || stok > 5000)
            return Error(playerid, "Kamu harus menspesifi setidaknya dari 0 sampai 5000.");

        Component = stok;
		Server_Save();
        SendAdminMessage(COLOR_RED, "%s set component to %d.", AccountData[playerid][pAdminname], stok);
    }
	else if(!strcmp(name, "product", true))
    {
		new stok;
        if(sscanf(string, "d", stok))
            return Usage(playerid, "/setstok [product] [stok]");

        if(stok < 0 || stok > 5000)
            return Error(playerid, "Kamu harus menspesifi setidaknya dari 0 sampai 5000.");

        Product = stok;
		Server_Save();
        SendAdminMessage(COLOR_RED, "%s set product to %d.", AccountData[playerid][pAdminname], stok);
    }
	else if(!strcmp(name, "gasoil", true))
    {
		new stok;
        if(sscanf(string, "d", stok))
            return Usage(playerid, "/setstok [gasoil] [stok]");

        if(stok < 0 || stok > 5000)
            return Error(playerid, "Kamu harus menspesifi setidaknya dari 0 sampai 5000.");

        GasOil = stok;
		Server_Save();
        SendAdminMessage(COLOR_RED, "%s set gasoil to %d.", AccountData[playerid][pAdminname], stok);
    }
	else if(!strcmp(name, "apotek", true))
    {
		new stok;
        if(sscanf(string, "d", stok))
            return Usage(playerid, "/setstok [apotek] [stok]");

        if(stok < 0 || stok > 5000)
            return Error(playerid, "Kamu harus menspesifi setidaknya dari 0 sampai 5000.");

        Apotek = stok;
		Server_Save();
        SendAdminMessage(COLOR_RED, "%s set apotek stok to %d.", AccountData[playerid][pAdminname], stok);
    }
	else if(!strcmp(name, "food", true))
    {
		new stok;
        if(sscanf(string, "d", stok))
            return Usage(playerid, "/setstok [food] [stok]");

        if(stok < 0 || stok > 5000)
            return Error(playerid, "Kamu harus menspesifi setidaknya dari 0 sampai 5000.");

        Food = stok;
		Server_Save();
        SendAdminMessage(COLOR_RED, "%s set food stok to %d.", AccountData[playerid][pAdminname], stok);
    }
    else if(!strcmp(name, "obat", true))
    {
		new stok;
        if(sscanf(string, "d", stok))
            return Usage(playerid, "/setstok [obat] [stok]");

        if(stok < 0 || stok > 5000)
            return Error(playerid, "Kamu harus menspesifi setidaknya dari 0 sampai 5000.");

        ObatMyr = stok;
		Server_Save();
        SendAdminMessage(COLOR_RED, "%s set obat stok to %d.", AccountData[playerid][pAdminname], stok);
    }
	return 1;
}

CMD:kickall(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 9)
		return PermissionError(playerid);
		

	foreach(new pid : Player)
	{
		if(pid != playerid)
		{
			UpdateWeapons(pid);
			UpdatePlayerData(pid);
            PlayerTextDrawSetString(pid, KickPlayerRules[pid][20], "Sorry, server will be maintenance and your data have been saved.");
            PlayerTextDrawSetString(pid, KickPlayerRules[pid][19], sprintf("Your Kick (Admin %s)", AccountData[playerid][pAdminname]));
            forex(i, 24)
            {
                PlayerTextDrawShow(pid, KickPlayerRules[pid][i]);
            }
            SelectTextDraw(pid, COLOR_BLUE);
            KickEx(pid, 500);
		}
	}
	return 1;
}

CMD:setpassword(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 6)
		return PermissionError(playerid);

	new cname[21], query[128], pass[65], tmp[64];
	if(sscanf(params, "s[21]s[20]", cname, pass))
	{
	    Usage(playerid, "/setpassword <name> <new password>");
	    Info(playerid, "Make sure you enter the players name and not ID!");
	   	return 1;
	}

	mysql_format(g_SQL, query, sizeof(query), "SELECT password FROM playerucp WHERE UCP='%s'", cname);
	mysql_tquery(g_SQL, query, "ChangePlayerPassword", "iss", playerid, cname, pass);
	
	format(tmp, sizeof(tmp), "%s", pass);
	StaffCommandLog("SETPASSWORD", playerid, INVALID_PLAYER_ID, tmp);
	return 1;
}

// SetPassword Callback
function ChangePlayerPassword(admin, cPlayer[], newpass[])
{
	if(cache_num_rows() > 0)
	{
		new query[512], pass[65], salt[16];
		Servers(admin, "Password for %s has been set to \"%s\"", cPlayer, newpass);
		
		for (new i = 0; i < 16; i++) salt[i] = random(94) + 33;
		SHA256_PassHash(newpass, salt, pass, 65);

		mysql_format(g_SQL, query, sizeof(query), "UPDATE playerucp SET password='%s', salt='%e' WHERE UCP='%s'", pass, salt, cPlayer);
		mysql_tquery(g_SQL, query);
	}
	else
	{
	    // Name Exists
		Error(admin, "The name"DARK_E"'%s' "WHITE_E"doesn't exist in the database!", cPlayer);
	}
    return 1;
}


CMD:playsong(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 5)
		return PermissionError(playerid);

	new songname[128], tmp[512], Float:x, Float:y, Float:z;
	if (sscanf(params, "s[128]", songname))
	{
		Usage(playerid, "/playsong <link>");
		return 1;
	}
	
	GetPlayerPos(playerid, x, y, z);
	format(tmp, sizeof(tmp), "%s", songname);
	foreach(new ii : Player)
	{
		if(IsPlayerInRangeOfPoint(ii, 35.0, x, y, z))
		{
			PlayAudioStreamForPlayer(ii, tmp);
			Servers(ii, "/stopsong, /togsong");
		}
	}
	return 1;
}

CMD:playnearsong(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 5)
		return PermissionError(playerid);

	new songname[128], tmp[512], Float:x, Float:y, Float:z;
	if (sscanf(params, "s[128]", songname))
	{
		Usage(playerid, "/playnearsong <link>");
		return 1;
	}
	
	GetPlayerPos(playerid, x, y, z);
	format(tmp, sizeof(tmp), "%s", songname);
	foreach(new ii : Player)
	{
		if(IsPlayerInRangeOfPoint(ii, 35.0, x, y, z))
		{
			PlayAudioStreamForPlayer(ii, tmp, x, y, z, 35.0, 1);
			Servers(ii, "/stopsong, /togsong");
		}
	}
	return 1;
}

CMD:stopsong(playerid)
{
	StopAudioStreamForPlayer(playerid);
	Servers(playerid, "Song stop!");
	return 1;
}

CMD:ptp(playerid, params[])
{
    static
        userid,
            targetid;

    if(pData[playerid][pAdmin] < 1)
     		return PermissionError(playerid);

    if(sscanf(params, "uu", userid, targetid))
        return Usage(playerid, "/ptp [playerid/PartOfName] to [playerid/PartOfName]");

    if(!IsPlayerConnected(userid))
        return Error(playerid, "Player 1 belum masuk!");

    if(!IsPlayerConnected(targetid))
        return Error(playerid, "Player 2 belum masuk!");

    SendPlayerToPlayer(userid, targetid);

    Servers(targetid, "TELE: {ff0000}%s {ffffff}have been {ffff00}teleported {ff0000}%s {ffffff}to you!", pData[playerid][pAdminname], ReturnName(userid));
    Servers(userid, "TELE: {ff0000}%s {ffffff}have been {ffff00}teleported {ff0000}You {ffffff}to {ff0000}%s", pData[playerid][pAdminname], ReturnName(targetid));
    Servers(playerid, "TELE: {ffffff}You have been teleported {ff0000}%s {ffffff}to {ff0000}%s", ReturnName(userid), ReturnName(targetid));
    return 1;
}

CMD:p2p(playerid, params[])
{
    static
        type[24],
		otherid;

    if(pData[playerid][pAdmin] < 1)
     		return PermissionError(playerid);

    if(sscanf(params, "us[32]", otherid, type))
    {
        Usage(playerid, "/p2p [player] [name]");
        Info(playerid, "[NAMES]:{FFFFFF} ls, lv, sf, ooczone, ansurasi, gotozone");
        return 1;
    }

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Player belum masuk!");

	if(!strcmp(type,"ls"))
	{
        if(GetPlayerState(otherid) == PLAYER_STATE_DRIVER)
		{
            SetVehiclePos(GetPlayerVehicleID(otherid),1482.0356,-1724.5726,13.5469);
        }
        else
		{
            SetPlayerPosition(otherid,1482.0356,-1724.5726,13.5469,750);
        }
        SetPlayerFacingAngle(otherid,179.4088);
        SetPlayerInterior(otherid, 0);
        SetPlayerVirtualWorld(otherid, 0);
		Servers(playerid, "Player %s telah berhasil di teleport", pData[otherid][pName]);
		Servers(otherid, "Admin %s telah mengirim anda ke teleport spawn", pData[playerid][pAdminname]);
		pData[otherid][pInDoor] = -1;
		pData[otherid][pInHouse] = -1;
		pData[otherid][pInBiz] = -1;
    }
    else if(!strcmp(type,"sf"))
	{
        if(GetPlayerState(otherid) == PLAYER_STATE_DRIVER)
		{
            SetVehiclePos(GetPlayerVehicleID(otherid),-1425.8307,-292.4445,14.1484);
        }
        else
		{
            SetPlayerPosition(otherid,-1425.8307,-292.4445,14.1484,750);
        }
        SetPlayerFacingAngle(otherid,179.4088);
        SetPlayerInterior(otherid, 0);
        SetPlayerVirtualWorld(otherid, 0);
		Servers(playerid, "Player %s telah berhasil di teleport", pData[otherid][pName]);
		Servers(otherid, "Admin %s telah mengirim anda ke teleport spawn", pData[playerid][pAdminname]);
		pData[otherid][pInDoor] = -1;
		pData[otherid][pInHouse] = -1;
		pData[otherid][pInBiz] = -1;
    }
    else if(!strcmp(type,"lv"))
	{
        if(GetPlayerState(otherid) == PLAYER_STATE_DRIVER)
		{
            SetVehiclePos(GetPlayerVehicleID(otherid),1686.0118,1448.9471,10.7695);
        }
        else
		{
            SetPlayerPosition(otherid,1686.0118,1448.9471,10.7695,750);
        }
        SetPlayerFacingAngle(otherid,179.4088);
        SetPlayerInterior(otherid, 0);
        SetPlayerVirtualWorld(otherid, 0);
		Servers(playerid, "Player %s telah berhasil di teleport", pData[otherid][pName]);
		Servers(otherid, "Admin %s telah mengirim anda ke teleport spawn", pData[playerid][pAdminname]);
		pData[otherid][pInDoor] = -1;
		pData[otherid][pInHouse] = -1;
		pData[otherid][pInBiz] = -1;
    }
    else if(!strcmp(type,"ansurasi"))
	{
        if(GetPlayerState(otherid) == PLAYER_STATE_DRIVER)
		{
            SetVehiclePos(GetPlayerVehicleID(otherid),41.3690,1191.2408,19.0078);
        }
        else
		{
            SetPlayerPosition(otherid,41.3690,1191.2408,19.0078,750);
        }
        SetPlayerFacingAngle(otherid,0.8036);
        SetPlayerInterior(otherid, 0);
        SetPlayerVirtualWorld(otherid, 0);
		Servers(playerid, "Player %s telah berhasil di teleport", pData[otherid][pName]);
		Servers(otherid, "Admin %s telah mengirim anda ke teleport spawn", pData[playerid][pAdminname]);
		pData[otherid][pInDoor] = -1;
		pData[otherid][pInHouse] = -1;
		pData[otherid][pInBiz] = -1;
    }    
    else if(!strcmp(type,"ooczone"))
	{
        if(GetPlayerState(otherid) == PLAYER_STATE_DRIVER)
		        return Error(playerid, "Pemain tersebut sedang menggunakan kendaraan");

		SetPlayerPosition(otherid, -1424.0437,931.5101,1036.4027,750);
		SetPlayerFacingAngle(otherid,356.8044);
		SetPlayerInterior(otherid, 15);
		SetPlayerVirtualWorld(otherid, 0);
		Servers(playerid, "Player %s telah berhasil di teleport", pData[otherid][pName]);
	    Servers(otherid, "Admin %s telah mengirim anda ke teleport spawn", pData[playerid][pAdminname]);
		pData[otherid][pInDoor] = 1;
	    pData[otherid][pInHouse] = -1;
		pData[otherid][pInBiz] = -1;
    }
    else if(!strcmp(type,"gotozone"))
	{
        if(GetPlayerState(otherid) == PLAYER_STATE_DRIVER)
		        return Error(playerid, "Pemain tersebut sedang menggunakan kendaraan");

		SetPlayerPosition(otherid, -1424.0437,931.5101,1036.4027,750);
		SetPlayerFacingAngle(otherid, 356.8044);
		SetPlayerInterior(otherid, 0);
		SetPlayerVirtualWorld(otherid, 0);
		Servers(playerid, "Player %s telah berhasil di teleport", pData[otherid][pName]);
	    Servers(otherid, "Admin %s telah mengirim anda ke teleport spawn", pData[playerid][pAdminname]);
		pData[otherid][pInDoor] = 1;
	    pData[otherid][pInHouse] = -1;
		pData[otherid][pInBiz] = -1;
    }    
    return 1;
}

CMD:gotols(playerid, params[])
{
    if(pData[playerid][pAdmin] < 1)
 		return PermissionError(playerid);

	SetPlayerPosition(playerid, 1537.6621,-1339.3654,329.7357,750);
	SetPlayerFacingAngle(playerid, 18.1884);	
	SetPlayerInterior(playerid, 0);
	SetPlayerVirtualWorld(playerid, 0);
	pData[playerid][pInDoor] = 1;
    pData[playerid][pInHouse] = -1;
	pData[playerid][pInBiz] = -1;
	return 1;
}

CMD:gotolv(playerid, params[])
{
    if(pData[playerid][pAdmin] < 1)
 		return PermissionError(playerid);

	SetPlayerPosition(playerid, 1959.2971,1906.4957,130.9375,750);
	SetPlayerFacingAngle(playerid, 148.9051);	
	SetPlayerInterior(playerid, 0);
	SetPlayerVirtualWorld(playerid, 0);
	pData[playerid][pInDoor] = 1;
    pData[playerid][pInHouse] = -1;
	pData[playerid][pInBiz] = -1;
	return 1;
}

CMD:gotosf(playerid, params[])
{
    if(pData[playerid][pAdmin] < 1)
 		return PermissionError(playerid);

	SetPlayerPosition(playerid, -1823.5437,541.9819,234.8874,750);
	SetPlayerFacingAngle(playerid, 121.0420);	
	SetPlayerInterior(playerid, 0);
	SetPlayerVirtualWorld(playerid, 0);
	pData[playerid][pInDoor] = 1;
    pData[playerid][pInHouse] = -1;
	pData[playerid][pInBiz] = -1;
	return 1;
}

CMD:god(playerid, params[])
{
	if(pData[playerid][pAdmin] < 8)
        return PermissionError(playerid);

	SetHealth(playerid, 99999999);
	SetArmour(playerid, 99999999);
	SendAdminMessage(COLOR_RED, "%s use mode god", AccountData[playerid][pAdminname]);
	return 1;
}


CMD:reviveall(playerid, params[], help)
{
    if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "Kamu belum login.");
    if(pData[playerid][pAdmin] < 2) return PermissionError(playerid);
    if  (!AccountData[playerid][pAdminDuty])
        return ErrorMsg(playerid, "Tidak bisa menggunakan perintah admin saat tidak bertugas");
    new count;
    foreach(new i : Player)
    {
        if(AccountData[i][pInjured] && AccountData[i][pSpawned])
        {
            AccountData[i][pInjured] = false;
            AccountData[i][pDead] = false;
            TogglePlayerControllable(i, true);
            AccountData[i][pInjuredTime] = 0;
            AccountData[i][pSick] = 0;

            SetHealth(i, 100);

            ShowInjuredTextDraw(i, false);
            ClearAnimations(i, true);

            count++;
        }
    }
    SendClientMessageToAllEx(-1, "{C6E2FF}[AdmCmd] "RED"%s"LIGHTBLUE" has revive %d people.", pData[playerid][pAdminname], count);
    return 1;
}

CMD:afkick(playerid, params[])
{
	if(pData[playerid][pAdmin] < 5)
		return PermissionError(playerid);

	new otherid;
    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/afkick [playerid/PartOfName]");
		
	if(!IsPlayerConnected(otherid))
		return Error(playerid, "Invalid ID.");
	
	if(otherid == playerid)
		return Error(playerid, "Invalid ID.");

	pData[otherid][pFamily] = -1;
	pData[otherid][pFamilyRank] = 0;
	Servers(playerid, "Anda telah mengeluarkan %s dari Family.", pData[otherid][pName]);
	Servers(otherid, "Administrator {A60000}%s {FFFFFF}telah mengeluarkan anda dari Family.", pData[playerid][pAdminname]);
	return 1;
}
 