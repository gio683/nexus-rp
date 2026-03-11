CMD:createfaction(playerid, params[])
{
	static
	    id = -1,
		type,
		name[32];
	
	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "You are not logged in yet.");

    if (CheckAdmin(playerid, 8))
	    return ErrorMsg(playerid, "Kamu tidak memiliki izin untuk menggunakan perintah ini.");

	if (sscanf(params, "ds[32]", type, name))
	{
	    SendSyntaxMessage(playerid, "/createfaction [type] [name]");
	    SendSyntaxMessage(playerid, "TYPE: 1: Police | 2: Medic | 3. Pemerintahan | 4. Transport | 5. Mekanik | 6. Pedagang | 7. Gang");
		return 1;
	}
	if (type < 1 || type > 7)
	    return ErrorMsg(playerid, "Jenis yang ditentukan tidak valid. Types range from 1 to 6.");

	id = Faction_Create(name, type);

	if (id == -1)
	    return ErrorMsg(playerid, "The server has reached the limit for factions.");

	InfoMsg(playerid, sprintf("You have successfully created faction ID: %d.", id));
	return 1;
}

CMD:destroyfaction(playerid, params[])
{
	static
	    id = 0;

	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "You are not logged in yet.");

    if (CheckAdmin(playerid, 8))
	    return ErrorMsg(playerid, "Kamu tidak memiliki izin untuk menggunakan perintah ini.");

	if (sscanf(params, "d", id))
	    return SendSyntaxMessage(playerid, "/destroyfaction [faction id]");

	if ((id < 0 || id >= MAX_FACTIONS) || !FactionData[id][factionExists])
	    return ErrorMsg(playerid, "You have specified an invalid faction ID.");

	Faction_Delete(id);
	InfoMsg(playerid, sprintf("You have successfully destroyed faction ID: %d.", id));
	return 1;
}

CMD:editfaction(playerid, params[])
{
	static
	    id,
	    type[24],
	    string[128];

	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "You are not logged in yet.");

	if (CheckAdmin(playerid, 8))
	    return ErrorMsg(playerid, "Kamu tidak memiliki izin untuk menggunakan perintah ini.");

	if (sscanf(params, "ds[24]S()[128]", id, type, string))
 	{
	 	SendSyntaxMessage(playerid, "/editfaction [id] [name]");
	    SendClientMessageEx(playerid, X11_LIGHTGREY, "[Entity] name, color, type, model, skin, locker, ranks, maxranks");
		return 1;
	}
	if ((id < 0 || id >= MAX_FACTIONS) || !FactionData[id][factionExists])
	    return ErrorMsg(playerid, "You have specified an invalid faction ID.");

    if (!strcmp(type, "name", true))
	{
	    new name[32];

	    if (sscanf(string, "s[32]", name))
	        return SendSyntaxMessage(playerid, "/editfaction [id] [name] [new name]");

	    format(FactionData[id][factionName], 32, name);

	    Faction_Save(id);
		SendAdminMessage(X11_TOMATO,"[AdmCmd]"YELLOW_E" %s has adjusted the name of faction ID: %d to \"%s\".", ReturnName(playerid, 0), id, name);
	}
	else if (!strcmp(type, "maxranks", true))
	{
	    new ranks;

	    if (sscanf(string, "d", ranks))
	        return SendSyntaxMessage(playerid, "/editfaction [id] [maxranks] [maximum ranks]");

		if (ranks < 1 || ranks > 15)
		    return ErrorMsg(playerid, "The specified ranks can't be below 1 or above 15.");

	    FactionData[id][factionRanks] = ranks;

	    Faction_Save(id);
		SendAdminMessage(X11_TOMATO,"[AdmCmd]"YELLOW_E" %s has adjusted the maximum ranks of faction ID: %d to %d.", ReturnName(playerid, 0), id, ranks);
	}
	else if (!strcmp(type, "ranks", true))
	{
	    Faction_ShowRanks(playerid, id);
	}
	else if (!strcmp(type, "color", true))
	{
	    new color;

	    if (sscanf(string, "h", color))
	        return SendSyntaxMessage(playerid, "/editfaction [id] [color] [hex color]");

	    FactionData[id][factionColor] = color;
	    Faction_Update(id);

	    Faction_Save(id);
		SendAdminMessage(X11_TOMATO,"[AdmCmd]"YELLOW_E" %s has adjusted the {%06x}color{FF6347} of faction ID: %d.", ReturnName(playerid, 0), color >>> 8, id);
	}
	else if (!strcmp(type, "type", true))
	{
	    new typeint;

	    if (sscanf(string, "d", typeint))
     	{
		 	SendSyntaxMessage(playerid, "/editfaction [id] [type] [faction type]");
            SendSyntaxMessage(playerid, "TYPE: 1: Police | 2: Medic | 3. Pemerintahan | 4. Transport | 5. Mekanik  | 6. Pedagang | 7. Gang | 8. Community");
            return 1;
		}
		if (typeint < 1 || typeint > 8)
		    return ErrorMsg(playerid, "Jenis yang ditentukan tidak valid. Types range from 1 to 8.");

	    FactionData[id][factionType] = typeint;

	    Faction_Save(id);
		SendAdminMessage(X11_TOMATO,"[AdmCmd]"YELLOW_E" %s has adjusted the type of faction ID: %d to %d.", ReturnName(playerid, 0), id, typeint);
	}
	else if (!strcmp(type, "model", true))
	{
	    new typeint;

	    if (sscanf(string, "d", typeint))
     	{
		 	SendSyntaxMessage(playerid, "/editfaction [id] [model] [faction model]");
            SendSyntaxMessage(playerid, "TYPE: 1: Mafia | 2: Kartel | 3. Street Gang | 4. Biker");
            return 1;
		}
		if (typeint < 1 || typeint > 4)
		    return ErrorMsg(playerid, "Jenis yang ditentukan tidak valid. Types range from 1 to 4.");

	    FactionData[id][factionModel] = typeint;

	    Faction_Save(id);
		SendAdminMessage(X11_TOMATO,"[AdmCmd]"YELLOW_E" %s has adjusted the model of faction ID: %d to %d.", ReturnName(playerid, 0), id, typeint);
	}
	else if (!strcmp(type, "skin", true))
	{
	    static
	        skins[8];


		for (new i = 0; i < sizeof(skins); i ++)
		    skins[i] = (FactionData[id][factionSkins][i]) ? (FactionData[id][factionSkins][i]) : (19300);

	    AccountData[playerid][pFactionEdit] = id;
		ShowModelSelectionMenu(playerid, "FACTION SKINS", MODEL_SELECTION_SKINS, skins, sizeof(skins), -16.0, 0.0, -55.0);
	}
	else if (!strcmp(type, "locker", true))
	{
        AccountData[playerid][pFactionEdit] = id;
		Dialog_Show(playerid, FactionLocker, DIALOG_STYLE_LIST, ""LIGHTBLUE"ModernCity"WHITE" - Faction Locker", "Set Location\nLocker Weapons", "Select", "Cancel");
	}
	return 1;
}

CMD:setleader(playerid, params[])
{
	static
		userid,
		id;

	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "You are not logged in yet.");

    if(AccountData[playerid][pAdmin] < 6)
        return PermissionError(playerid);

	if (sscanf(params, "ud", userid, id))
	    return SendSyntaxMessage(playerid, "/setleader [playerid/name] [faction id] (Use -1 to unset)");

	if (userid == INVALID_PLAYER_ID)
	    return ErrorMsg(playerid, "Kamu telah menentukan pemain yang tidak valid.");

    if ((id < -1 || id >= MAX_FACTIONS) || (id != -1 && !FactionData[id][factionExists]))
	    return ErrorMsg(playerid, "You have specified an invalid faction ID.");

	if (id == -1)
	{
	    ResetFaction(userid);
	    InfoMsg(playerid, sprintf("You have removed %s's faction leadership.", ReturnName(userid, 0)));
    	InfoMsg(userid, sprintf("%s has removed your faction leadership.", ReturnName(playerid, 0)));
	}
	else
	{
		SetFaction(userid, id);
		AccountData[userid][pFactionRank] = FactionData[id][factionRanks];
		

		InfoMsg(playerid, sprintf("You have made %s the leader of \"%s\".", ReturnName(userid, 0), FactionData[id][factionName]));
    	InfoMsg(userid, sprintf("%s has made you the leader of \"%s\".", ReturnName(playerid, 0), FactionData[id][factionName]));
	}
    return 1;
}

CMD:asetfaction(playerid, params[])
{
	static
		userid,
		id;

	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "You are not logged in yet.");

    if(AccountData[playerid][pAdmin] < 6)
    return PermissionError(playerid);

	if (sscanf(params, "ud", userid, id))
	    return SendSyntaxMessage(playerid, "/asetfaction [playerid/name] [faction id] (Use -1 to unset)");

	if (userid == INVALID_PLAYER_ID)
	    return ErrorMsg(playerid, "Kamu telah menentukan pemain yang tidak valid.");

    if ((id < -1 || id >= MAX_FACTIONS) || (id != -1 && !FactionData[id][factionExists]))
	    return ErrorMsg(playerid, "You have specified an invalid faction ID.");

	if (id == -1)
	{
	    ResetFaction(userid);

	    InfoMsg(playerid, sprintf("You have removed %s from their faction.", ReturnName(userid, 0)));
    	InfoMsg(userid, sprintf("%s has removed you from your faction.", ReturnName(playerid, 0)));
	}
	else
	{
		SetFaction(userid, id);

		if (!AccountData[userid][pFactionRank])
	    	AccountData[userid][pFactionRank] = 1;
		
		InfoMsg(playerid, sprintf("You have set %s's faction to \"%s\".", ReturnName(userid, 0), FactionData[id][factionName]));
    	InfoMsg(userid, sprintf("%s has set your faction to \"%s\".", ReturnName(playerid, 0), FactionData[id][factionName]));
	}
    return 1;
}

CMD:asetrank(playerid, params[])
{
	static
		userid,
		rank,
		factionid;

	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "You are not logged in yet.");

    if(AccountData[playerid][pAdmin] < 6)
    return PermissionError(playerid);

	if (sscanf(params, "ud", userid, rank))
	    return SendSyntaxMessage(playerid, "/asetrank [playerid/name] [rank id]");

	if (userid == INVALID_PLAYER_ID)
	    return ErrorMsg(playerid, "Kamu telah menentukan pemain yang tidak valid.");

	if ((factionid = AccountData[userid][pFaction]) == -1)
	    return ErrorMsg(playerid, "That player is not a member of any faction.");

    if (rank < 1 || rank > FactionData[factionid][factionRanks])
        return ErrorMsg(playerid, "Invalid rank. Ranks for this faction range from 1 to %d.", FactionData[factionid][factionRanks]);

	AccountData[userid][pFactionRank] = rank;

	InfoMsg(playerid, sprintf("You have set %s's faction rank to %d.", ReturnName(userid, 0), rank));
    InfoMsg(userid, sprintf("%s has set your faction rank to %d.", ReturnName(playerid, 0), rank));

    return 1;
}


/*CMD:fquit(playerid, params[])
{
	if (AccountData[playerid][pFaction] == -1)
	    return ErrorMsg(playerid, "You must be a faction member.");

	if (GetFactionType(playerid) == FACTION_POLICE)
	{
	    SetPlayerArmour(playerid, 0);
	    ResetWeapons(playerid);
	}
	InfoMsg(playerid, sprintf("You have quit the \"%s\" faction (rank %d).", Faction_ReturnName(playerid), AccountData[playerid][pFactionRank]));
    ResetFaction(playerid);

    return 1;
}*/

stock factioninvite(playerid, userid)
{
	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "You are not logged in yet.");

	if (AccountData[playerid][pFaction] == -1)
	    return ErrorMsg(playerid, "You must be a faction member.");

	if (AccountData[playerid][pFactionRank] < FactionData[AccountData[playerid][pFaction]][factionRanks] - 1)
	    return ErrorMsg(playerid, "Kamu harus setidaknya rank %d.", FactionData[AccountData[playerid][pFaction]][factionRanks] - 1);

	if (userid == INVALID_PLAYER_ID)
	    return ErrorMsg(playerid, "That player is disconnected.");

	if (AccountData[userid][pFaction] == AccountData[playerid][pFaction])
	    return ErrorMsg(playerid, "That player is already part of your faction.");

    if (AccountData[userid][pFaction] != -1)
	    return ErrorMsg(playerid, "That player is already part of another faction.");

	AccountData[userid][pFactionOffer] = playerid;
    AccountData[userid][pFactionOffered] = AccountData[playerid][pFaction];

    SendCustomMessage(playerid, "Faction", "You have requested %s to join \"%s\".", ReturnName(userid, 0), Faction_ReturnName(playerid));
    SendCustomMessage(userid, "Faction", "%s has offered you to join \"%s\" (type \"/apv faction\").", ReturnName(playerid, 0), Faction_ReturnName(playerid));

	return 1;
}

stock factionremove(playerid, userid)
{
	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "You are not logged in yet.");

	if (AccountData[playerid][pFaction] == -1)
	    return ErrorMsg(playerid, "You must be a faction member.");

	if (AccountData[playerid][pFactionRank] < FactionData[AccountData[playerid][pFaction]][factionRanks] - 1)
	    return ErrorMsg(playerid, "Kamu harus setidaknya rank %d.", FactionData[AccountData[playerid][pFaction]][factionRanks] - 1);

	if (userid == INVALID_PLAYER_ID)
	    return ErrorMsg(playerid, "That player is disconnected.");

	if (AccountData[userid][pFaction] != AccountData[playerid][pFaction])
	    return ErrorMsg(playerid, "That player is not part of your faction.");

    InfoMsg(playerid, sprintf("You have removed %s from \"%s\".", ReturnName(userid, 0), Faction_ReturnName(playerid)));
    InfoMsg(userid, sprintf("%s has removed you from the \"%s\" faction.", ReturnName(playerid, 0), Faction_ReturnName(playerid)));

    ResetFaction(userid);
	return 1;
}

CMD:frank(playerid, params[])
{
    new
	    userid,
		rankid;

	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "You are not logged in yet.");

	if (AccountData[playerid][pFaction] == -1)
	    return ErrorMsg(playerid, "You must be a faction member.");

	if (AccountData[playerid][pFactionRank] < FactionData[AccountData[playerid][pFaction]][factionRanks] - 1)
	    return ErrorMsg(playerid, "Kamu harus setidaknya rank %d.", FactionData[AccountData[playerid][pFaction]][factionRanks] - 1);

	if (sscanf(params, "ud", userid, rankid))
	    return SendSyntaxMessage(playerid, "/frank [playerid/name] [rank (1-%d)]", FactionData[AccountData[playerid][pFaction]][factionRanks]);

	if (userid == INVALID_PLAYER_ID)
	    return ErrorMsg(playerid, "That player is disconnected.");

	if (userid == playerid)
	    return ErrorMsg(playerid, "You cannot set your own rank.");

	if (AccountData[userid][pFaction] != AccountData[playerid][pFaction])
	    return ErrorMsg(playerid, "That player is not part of your faction.");

	if (rankid < 0 || rankid > FactionData[AccountData[playerid][pFaction]][factionRanks])
	    return ErrorMsg(playerid, "Invalid rank specified. Ranks range from 1 to %d.", FactionData[AccountData[playerid][pFaction]][factionRanks]);

	AccountData[userid][pFactionRank] = rankid;

    InfoMsg(playerid, sprintf("You have promoted %s to %s (%d).", ReturnName(userid, 0), Faction_GetRank(userid), rankid));
    InfoMsg(userid, sprintf("%s has promoted you to %s (%d).", ReturnName(playerid, 0), Faction_GetRank(userid), rankid));

	return 1;
}

// CMD:spawnpoint(playerid, params[])
// {
// 	new point;
// 	if(sscanf(params, "i", point)) return ErrorMsg(playerid, "/spawnpoint [0-2] (0 = Airport, 1 = Faction, 2 = Last logged)");
// 	if(point == 0)
// 	{
// 	    SendClientMessage(playerid, X11_GREY, "You've changed your spawn point to airport.");
// 		AccountData[playerid][pSpawnPoint] = 0;
// 		return 1;
// 	}
// 	if(point == 1)
// 	{
// 	    if(AccountData[playerid][pFactionID] == -1)
// 	    {
// 	        ErrorMsg(playerid, "You're not apart of a faction.");
// 	        return 1;
// 		}
// 		SendClientMessage(playerid, X11_GREY, "You've changed your spawn to faction.");
// 		AccountData[playerid][pSpawnPoint] = 1;
// 		return 1;
// 	}
// 	if(point == 2)
// 	{
// 	    SendClientMessage(playerid, X11_GREY, "You've changed your spawn to your last logged off.");
// 		AccountData[playerid][pSpawnPoint] = 2;
// 		return 1;
// 	}
// 	return 1;
// }
CMD:fspawn(playerid, params[])
{
	new faction = AccountData[playerid][pFactionID];

	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "You are not logged in yet.");

	if (AccountData[playerid][pFaction] == -1)
	    return ErrorMsg(playerid, "You must be a faction leader.");

	if (AccountData[playerid][pFactionRank] < FactionData[AccountData[playerid][pFaction]][factionRanks] - 1)
	    return ErrorMsg(playerid, "Kamu harus setidaknya rank %d.", FactionData[AccountData[playerid][pFaction]][factionRanks] - 1);
		
	new Float:X, Float:Y, Float:Z;
	GetPlayerPos(playerid, X, Y, Z);
	FactionData[faction][SpawnX] = X;
	FactionData[faction][SpawnY] = Y;
	FactionData[faction][SpawnZ] = Z;
	FactionData[faction][SpawnInterior] = GetPlayerInterior(playerid);
	FactionData[faction][SpawnVW] = GetPlayerVirtualWorld(playerid);
	Faction_Save(faction);
	return 1;
}

stock FactionDutyCount(type)
{
	new count;
	foreach(new i : Player)
	{
		if(GetFactionType(i) == type && AccountData[i][pOnDuty])
		{
			count ++;
		}
	}
	return count;
}

FactionMember_GetCount(factionid, type = 0)
{
    new
        count = 0;

    foreach(new i : Player) if(AccountData[i][pFaction] == factionid)
    {
        if(!type)
            count++;
        else if(type && AccountData[i][pOnDuty])
            count++;
    }
    return count;
}

stock GetMendung()
{
	new str[300];
	if(FactionDutyCount(FACTION_POLICE) > 3 && FactionDutyCount(FACTION_MEDIC) > 2) str = ""YELLOW_E"Bright";
	else str = ""RED"Overcast";
	return str;
}
CMD:flist(playerid, params[])
{
	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "You are not logged in yet.");
	
    new string[2040], type[32];
    strcat(string, "(ID) Name\tType\tOnline/Duty\n");
    for (new i = 0; i != MAX_FACTIONS; i ++) if(FactionData[i][factionExists]) {

		case FACTION_POLICE: type="LSPD";
		case FACTION_MEDIC: type="SAMD";
		case FACTION_PEDAGANG: type="LOUNGE";
		case FACTION_MECHANIC: type="MEKANIK";
		// case FACTION_GOV: type="PEMERINTAH";
		format(string, sizeof(string), "%s"WHITE"(%d) {%06x}%s\t"WHITE"%s\t"WHITE"%d/%d\n", string, i, FactionData[i][factionColor] >>> 8, FactionData[i][factionName], type,FactionMember_GetCount(i),FactionMember_GetCount(i, 1));
}
    Dialog_Show(playerid, ShowOnly, DIALOG_STYLE_TABLIST_HEADERS, ""LIGHTBLUE"ModernCity"WHITE" - Factions List", string, "Close", "");
    return 1;
}