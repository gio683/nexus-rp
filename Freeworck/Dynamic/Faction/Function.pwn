stock ResetFaction(playerid)
{
    AccountData[playerid][pFaction] = -1;
    AccountData[playerid][pFactionID] = -1;
    AccountData[playerid][pFactionRank] = 0;
    AccountData[playerid][pOnDuty] = false;
    //SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
}

Faction_ReturnName(playerid)
{
    new
		factionid = AccountData[playerid][pFaction],
		name[32] = "None";

 	if (factionid == -1)
	    return name;

	format(name, 32, FactionData[factionid][factionName]);
	return name;
}

Faction_GetRank(playerid)
{
    new
		factionid = AccountData[playerid][pFaction],
		rank[32] = "None";

 	if (factionid == -1)
	    return rank;

	format(rank, 32, FactionRanks[factionid][AccountData[playerid][pFactionRank] - 1]);
	return rank;
}

Function:Faction_Load()
{
	static
		str[32];

	new rows = cache_num_rows();
	if(rows)
	{
	    forex(i, rows)
	    {
            FactionData[i][factionExists] = true;
            cache_get_value_name_int(i, "factionID", FactionData[i][factionID]);

            cache_get_value_name(i, "factionName", FactionData[i][factionName]);

            cache_get_value_name_int(i, "factionColor", FactionData[i][factionColor]);
            cache_get_value_name_int(i, "factionType", FactionData[i][factionType]);
			cache_get_value_name_int(i, "factionModel", FactionData[i][factionModel]);
            cache_get_value_name_int(i, "factionranks", FactionData[i][factionRanks]);
			cache_get_value_name_int(i, "factionCash", FactionData[i][factionCash]);

            cache_get_value_name_float(i, "factionLockerX", FactionData[i][factionLockerPos][0]);
            cache_get_value_name_float(i, "factionLockerY", FactionData[i][factionLockerPos][1]);
            cache_get_value_name_float(i, "factionLockerZ", FactionData[i][factionLockerPos][2]);

            cache_get_value_name_int(i, "factionLockerInt", FactionData[i][factionLockerInt]);
            cache_get_value_name_int(i, "factionLockerWorld", FactionData[i][factionLockerWorld]);

            //Spawning
            cache_get_value_name_float(i, "SpawnX", FactionData[i][SpawnX]);
            cache_get_value_name_float(i, "SpawnY", FactionData[i][SpawnY]);
            cache_get_value_name_float(i, "SpawnZ", FactionData[i][SpawnZ]);
            cache_get_value_name_int(i, "SpawnInterior", FactionData[i][SpawnInterior]);
            cache_get_value_name_int(i, "SpawnVW", FactionData[i][SpawnVW]);

            for (new j = 0; j < 8; j ++) {
                format(str, sizeof(str), "factionSkin%d", j + 1);

                cache_get_value_name_int(i, str, FactionData[i][factionSkins][j]);
            }
            for (new j = 0; j < 15; j ++) {
                format(str, sizeof(str), "factionrank%d", j + 1);

                cache_get_value_name(i, str, FactionRanks[i][j]);
            }
            Faction_Refresh(i);
			new bstr[350];
			format(bstr, sizeof(bstr), "SELECT * FROM `factionstorage` WHERE `ID` = '%d' ORDER BY `itemID` DESC LIMIT 15 ;", FactionData[i][factionID]);
			mysql_pquery(g_SQL, bstr, "OnLoadFactionStorage", "d", FactionData[i][factionID]);

			//Loaded faction vehicle
        	mysql_pquery(g_SQL, sprintf("SELECT * FROM `vehicle` WHERE `vehOwner`='0' AND `vehFaction` = '%d' ORDER BY `vehID` DESC", FactionData[i][factionID]), "Vehicle_Load", "");
        }
    }

	printf("[Dynamic Faction]: %d loaded.", rows);
	return 1;
}

stock IsNearFactionLocker(playerid)
{
	new factionid = AccountData[playerid][pFaction];

	if (factionid == -1)
	    return 0;

	if (IsPlayerInRangeOfPoint(playerid, 3.0, FactionData[factionid][factionLockerPos][0], FactionData[factionid][factionLockerPos][1], FactionData[factionid][factionLockerPos][2]) && GetPlayerInterior(playerid) == FactionData[factionid][factionLockerInt] && GetPlayerVirtualWorld(playerid) == FactionData[factionid][factionLockerWorld])
	    return 1;

	return 0;
}

stock GetFactionByID(sqlid)
{
	for (new i = 0; i != MAX_FACTIONS; i ++) if (FactionData[i][factionExists] && FactionData[i][factionID] == sqlid)
	    return i;

	return -1;
}

Faction_GetName(playerid)
{
    new
        factionid = AccountData[playerid][pFaction],
        name[32] = "None";

    if(factionid == -1)
        return name;

    format(name, 32, FactionData[factionid][factionName]);
    return name;
}

SetFaction(playerid, id)
{
	if (id != -1 && FactionData[id][factionExists])
	{
		AccountData[playerid][pFaction] = id;
		AccountData[playerid][pFactionID] = FactionData[id][factionID];
	}
	return 1;
}

stock RemoveAlpha(color) {
    return (color & ~0xFF);
}

SetFactionColor(playerid)
{
	new factionid = AccountData[playerid][pFaction];

	if (factionid != -1)
		return SetPlayerColor(playerid, RemoveAlpha(FactionData[factionid][factionColor]));

	return 0;
}

Faction_Update(factionid)
{
	if (factionid != -1 || FactionData[factionid][factionExists])
	{
	    foreach (new i : Player) if (AccountData[i][pFaction] == factionid)
		{
			SetFactionColor(i);
		}
	}
	return 1;
}

Faction_Refresh(factionid)
{
	if (factionid != -1 && FactionData[factionid][factionExists])
	{
	    if (FactionData[factionid][factionLockerPos][0] != 0.0 && FactionData[factionid][factionLockerPos][1] != 0.0 && FactionData[factionid][factionLockerPos][2] != 0.0)
	    {
			if (IsValidDynamic3DTextLabel(FactionData[factionid][factionLabel]))
			    DestroyDynamic3DTextLabel(FactionData[factionid][factionLabel]);

			
			if(FactionData[factionid][factionType] != FACTION_POLICE && FactionData[factionid][factionType] != FACTION_MEDIC && FactionData[factionid][factionType] != FACTION_PEDAGANG)
			{
				FactionData[factionid][factionLabel] = CreateDynamic3DTextLabel(sprintf(""WHITE"[Y] - Locker "YELLOW_E"(%s)", FactionData[factionid][factionName]), COLOR_RADIO, FactionData[factionid][factionLockerPos][0], FactionData[factionid][factionLockerPos][1], FactionData[factionid][factionLockerPos][2], 20.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, FactionData[factionid][factionLockerWorld], FactionData[factionid][factionLockerInt]);
			}
		}
	}
	return 1;
}

Faction_Save(factionid)
{
	static
	    query[1548];

	format(query, sizeof(query), "UPDATE `factions` SET `factionName` = '%s', `factionColor` = '%d', `factionCash` = '%d', `factionType` = '%d', `factionModel` = '%d', `factionRanks` = '%d', `factionLockerX` = '%.4f', `factionLockerY` = '%.4f', `factionLockerZ` = '%.4f', `factionLockerInt` = '%d', `factionLockerWorld` = '%d', `SpawnX` = '%f', `SpawnY` = '%f', `SpawnZ` = '%f', `SpawnInterior` = '%d', `SpawnVW` = '%d'",
		FactionData[factionid][factionName],
		FactionData[factionid][factionColor],
		FactionData[factionid][factionCash],
		FactionData[factionid][factionType],
		FactionData[factionid][factionModel],
		FactionData[factionid][factionRanks],
		FactionData[factionid][factionLockerPos][0],
		FactionData[factionid][factionLockerPos][1],
		FactionData[factionid][factionLockerPos][2],
		FactionData[factionid][factionLockerInt],
		FactionData[factionid][factionLockerWorld],

		FactionData[factionid][SpawnX],
		FactionData[factionid][SpawnY],
		FactionData[factionid][SpawnZ],
		FactionData[factionid][SpawnInterior],
		FactionData[factionid][SpawnVW]
	);
	for (new i = 0; i < 10; i ++)
	{
	    if (i < 8)
			format(query, sizeof(query), "%s, `factionSkin%d` = '%d'", query, i + 1, FactionData[factionid][factionSkins][i]);

	}
	format(query, sizeof(query), "%s WHERE `factionID` = '%d'",
		query,
		FactionData[factionid][factionID]
	);
	return mysql_tquery(g_SQL, query);
}

stock Faction_SaveRanks(factionid)
{
	static
	    query[768];

	format(query, sizeof(query), "UPDATE `factions` SET `factionrank1` = '%s', `factionrank2` = '%s', `factionrank3` = '%s', `factionrank4` = '%s', `factionrank5` = '%s', `factionrank6` = '%s', `factionrank7` = '%s', `factionrank8` = '%s', `factionrank9` = '%s', `factionrank10` = '%s', `factionrank11` = '%s', `factionrank12` = '%s', `factionrank13` = '%s', `factionrank14` = '%s', `factionrank15` = '%s' WHERE `factionID` = '%d'",
	    FactionRanks[factionid][0],
	    FactionRanks[factionid][1],
	    FactionRanks[factionid][2],
	    FactionRanks[factionid][3],
	    FactionRanks[factionid][4],
	    FactionRanks[factionid][5],
	    FactionRanks[factionid][6],
	    FactionRanks[factionid][7],
	    FactionRanks[factionid][8],
	    FactionRanks[factionid][9],
	    FactionRanks[factionid][10],
	    FactionRanks[factionid][11],
	    FactionRanks[factionid][12],
	    FactionRanks[factionid][13],
	    FactionRanks[factionid][14],
	    FactionData[factionid][factionID]
	);
	return mysql_tquery(g_SQL, query);
}

Faction_Delete(factionid)
{
	if (factionid != -1 && FactionData[factionid][factionExists])
	{
	    new
	        string[64];

		format(string, sizeof(string), "DELETE FROM `factions` WHERE `factionID` = '%d'", FactionData[factionid][factionID]);
		mysql_tquery(g_SQL, string);

		format(string, sizeof(string), "UPDATE `players` SET `faction` = '-1' WHERE `faction` = '%d'", FactionData[factionid][factionID]);
		mysql_tquery(g_SQL, string);

		foreach (new i : Player)
		{
			if (AccountData[i][pFaction] == factionid) {
		    	AccountData[i][pFaction] = -1;
		    	AccountData[i][pFactionID] = -1;
		    	AccountData[i][pFactionRank] = -1;
			}
			if (AccountData[i][pFactionEdit] == factionid) {
			    AccountData[i][pFactionEdit] = -1;
			}
		}
		if (IsValidDynamic3DTextLabel(FactionData[factionid][factionLabel]))
  			DestroyDynamic3DTextLabel(FactionData[factionid][factionLabel]);

		FactionData[factionid][factionLabel] = Text3D:INVALID_STREAMER_ID;
	    FactionData[factionid][factionExists] = false;
	    FactionData[factionid][factionType] = 0;
		FactionData[factionid][factionModel] = 0;
	    FactionData[factionid][factionID] = 0;
	}
	return 1;
}

stock GetFactionType(playerid)
{
	if (AccountData[playerid][pFaction] == -1)
	    return 0;

	return (FactionData[AccountData[playerid][pFaction]][factionType]);
}

GetFactionSQLID(playerid)
{
    if(AccountData[playerid][pFaction] == -1)
        return 0;

    return (FactionData[AccountData[playerid][pFaction]][factionID]);
}

stock GetFactionModel(playerid)
{
	if (AccountData[playerid][pFaction] == -1)
	    return 0;

	return (FactionData[AccountData[playerid][pFaction]][factionModel]);
}

Faction_ShowRanks(playerid, factionid)
{
    if (factionid != -1 && FactionData[factionid][factionExists])
	{
		static
		    string[640];

		string[0] = 0;

		for (new i = 0; i < FactionData[factionid][factionRanks]; i ++)
		    format(string, sizeof(string), "%sRank %d: %s\n", string, i + 1, FactionRanks[factionid][i]);

		AccountData[playerid][pFactionEdit] = factionid;
		Dialog_Show(playerid, EditRanks, DIALOG_STYLE_LIST, FactionData[factionid][factionName], string, "Change", "Cancel");
	}
	return 1;
}

Faction_Create(name[], type)
{
	for (new i = 0; i != MAX_FACTIONS; i ++) if (!FactionData[i][factionExists])
	{
	    format(FactionData[i][factionName], 32, name);

        FactionData[i][factionExists] = true;
        FactionData[i][factionColor] = 0xFFFFFF00;
        FactionData[i][factionType] = type;
        FactionData[i][factionRanks] = 5;
		FactionData[i][factionCash] = 0;

        FactionData[i][factionLockerPos][0] = 0.0;
        FactionData[i][factionLockerPos][1] = 0.0;
        FactionData[i][factionLockerPos][2] = 0.0;
        FactionData[i][factionLockerInt] = 0;
        FactionData[i][factionLockerWorld] = 0;

        for (new j = 0; j < 8; j ++) {
            FactionData[i][factionSkins][j] = 0;
        }
	    for (new j = 0; j < 15; j ++) {
			format(FactionRanks[i][j], 32, "Rank %d", j + 1);
	    }
	    mysql_tquery(g_SQL, "INSERT INTO `factions` (`factionType`) VALUES(0)", "OnFactionCreated", "d", i);
	    return i;
	}
	return -1;
}

Function:OnFactionCreated(factionid)
{
	if (factionid == -1 || !FactionData[factionid][factionExists])
	    return 0;

	FactionData[factionid][factionID] = cache_insert_id();

	Faction_Save(factionid);
	Faction_SaveRanks(factionid);

	return 1;
}

Dialog:EditRanks(playerid, response, listitem, inputtext[])
{
	if (response)
	{
	    if (!FactionData[AccountData[playerid][pFactionEdit]][factionExists])
			return 0;

		AccountData[playerid][pSelectedSlot] = listitem;
		Dialog_Show(playerid, SetRankName, DIALOG_STYLE_INPUT, ""LIGHTBLUE"ModernCity"WHITE" - Set Rank", "Rank: %s (%d)\n\nPlease enter a new name for this rank below:", "Submit", "Back", FactionRanks[AccountData[playerid][pFactionEdit]][AccountData[playerid][pSelectedSlot]], AccountData[playerid][pSelectedSlot] + 1);
	}
	return 1;
}

Dialog:SetRankName(playerid, response, listitem, inputtext[])
{
	if (response)
	{
	    if (isnull(inputtext))
			return Dialog_Show(playerid, SetRankName, DIALOG_STYLE_INPUT, ""LIGHTBLUE"ModernCity"WHITE" - Set Rank", "Rank: %s (%d)\n\nPlease enter a new name for this rank below:", "Submit", "Back", FactionRanks[AccountData[playerid][pFactionEdit]][AccountData[playerid][pSelectedSlot]], AccountData[playerid][pSelectedSlot] + 1);

	    if (strlen(inputtext) > 32)
	        return Dialog_Show(playerid, SetRankName, DIALOG_STYLE_INPUT, ""LIGHTBLUE"ModernCity"WHITE" - Set Rank", "Error: The rank can't exceed 32 characters.\n\nRank: %s (%d)\n\nPlease enter a new name for this rank below:", "Submit", "Back", FactionRanks[AccountData[playerid][pFactionEdit]][AccountData[playerid][pSelectedSlot]], AccountData[playerid][pSelectedSlot] + 1);

		format(FactionRanks[AccountData[playerid][pFactionEdit]][AccountData[playerid][pSelectedSlot]], 32, inputtext);
		Faction_SaveRanks(AccountData[playerid][pFactionEdit]);

		Faction_ShowRanks(playerid, AccountData[playerid][pFactionEdit]);
		InfoMsg(playerid, sprintf("You have assigned the rank name %d to \"%s\".", AccountData[playerid][pSelectedSlot] + 1, inputtext));
	}
	else Faction_ShowRanks(playerid, AccountData[playerid][pFactionEdit]);
	return 1;
}

Dialog:Locker(playerid, response, listitem, inputtext[])
{
	new factionid = AccountData[playerid][pFaction];

	if (factionid == -1 || !IsNearFactionLocker(playerid))
		return 0;

	if (response)
	{
	    static
	        skins[8],
	        string[512];

		string[0] = 0;
        switch (listitem)
        {
            case 0:
            {
                if (!AccountData[playerid][pOnDuty])
                {
                    AccountData[playerid][pOnDuty] = true;
                    if(FactionData[factionid][factionType] == FACTION_POLICE || FactionData[factionid][factionType] == FACTION_MEDIC)
					{
						SetArmour(playerid, 100);
					}
					if(AccountData[playerid][pFacSkin] != 0)
					{
						SetPlayerSkin(playerid, AccountData[playerid][pFacSkin]);
					}
                    SetFactionColor(playerid);
                    SendActionMessage(playerid, sprintf("Log in and start working."));
                }
                else
                {
                    AccountData[playerid][pOnDuty] = false;

                    if(FactionData[factionid][factionType] == FACTION_POLICE || FactionData[factionid][factionType] == FACTION_MEDIC)
					{
						SetArmour(playerid, 0);
					}
					
                    SetPlayerColor(playerid, COLOR_WHITE);
                    SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
                    SendActionMessage(playerid, sprintf("Sign in and stop working."));
                }
			}
			case 1:
			{
			    SetArmour(playerid, 100.0);
			    SendActionMessage(playerid, sprintf("Reaches into the locker and takes out a vest."));
			}
			case 2:
			{
				for (new i = 0; i < sizeof(skins); i ++)
				    skins[i] = (FactionData[factionid][factionSkins][i]) ? (FactionData[factionid][factionSkins][i]) : (19300);

				ShowModelSelectionMenu(playerid, "FACTION SKINS", MODEL_SELECTION_FACTION_SKIN, skins, sizeof(skins));	
			}
			case 3:
			{
				if (AccountData[playerid][pFactionRank] < FactionData[AccountData[playerid][pFaction]][factionRanks] - 2)
    				return ErrorMsg(playerid, "You must be at least rank %d.", FactionData[AccountData[playerid][pFaction]][factionRanks] - 2);

				AccountData[playerid][pStorageSelect] = 3;
			    //Faction_ShowStorage(playerid, FactionData[factionid][factionID], factionid);
			}
			case 4:
			{
				if (AccountData[playerid][pFactionRank] < FactionData[AccountData[playerid][pFaction]][factionRanks] - 1)
    				return ErrorMsg(playerid, "You must be at least rank %d.", FactionData[AccountData[playerid][pFaction]][factionRanks] - 1);

				ShowFactionManage(playerid);
			}
		}
	}
	return 1;
}

Dialog:TAKE_FACTION_CASH(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	if(isnull(inputtext)) return 1;
	new factionid = AccountData[playerid][pFaction];
	if(FactionData[factionid][factionCash] < strval(inputtext)) return ErrorMsg(playerid, "The amount of money in the locker is not enough");

	FactionData[factionid][factionCash] -= strval(inputtext);
	Faction_Save(factionid);
	GiveMoney(playerid, strval(inputtext), "Take money from the locker (UPIDER FACTION)");
	return 1;
}

Dialog:STORE_FACTION_CASH(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	if(isnull(inputtext)) return 1;
	new factionid = AccountData[playerid][pFaction];
	if(GetMoney(playerid) < strval(inputtext)) return ErrorMsg(playerid, "The amount of money in my pocket is not that much");

	FactionData[factionid][factionCash] += strval(inputtext);
	Faction_Save(factionid);
	GiveMoney(playerid, strval(inputtext), "Putting money from the locker (LEADING FACTION)");
	return 1;
}

Dialog:POLICE_STORAGE(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;

	new factionid = AccountData[playerid][pFaction];

	switch(listitem)
	{
		case 0:
		{
			AccountData[playerid][pStorageSelect] = 3;
			//Faction_ShowStorage(playerid, FactionData[factionid][factionID], factionid);
		}
		case 1:
		{
			Dialog_Show(playerid, DIALOG_POLICE_WEAPON, DIALOG_STYLE_TABLIST_HEADERS, ""LIGHTBLUE"ModernCity"WHITE" - Police Equitment", "Spraycan\nNite Stick\nDeagle\nShoutgun\nMP5\nM4\nSniper", "Select", "Close");
		}
	}
	return 1;
}

Dialog:DIALOG_POLICE_WEAPON(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch (listitem) 
		{
			case 0:
			{
				GivePlayerWeaponEx(playerid, 41, 200);
				SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Take Equipment In The Form Of %s.", ReturnName(playerid), ReturnWeaponName(41));
			}
			case 1:
			{
				GivePlayerWeaponEx(playerid, 3, 200);
				SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Take Equipment In The Form Of %s.", ReturnName(playerid), ReturnWeaponName(3));
			}
			case 2:
			{
				GivePlayerWeaponEx(playerid, 24, 200);
				SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Take Equipment In The Form Of %s.", ReturnName(playerid), ReturnWeaponName(24));
			}
			case 3:
			{
				GivePlayerWeaponEx(playerid, 25, 200);
				SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Take Equipment In The Form Of %s.", ReturnName(playerid), ReturnWeaponName(25));
			}
			case 4:
			{
				if(pData[playerid][pFactionRank] < 5)
					return Error(playerid, "You Do Not Have Access To Take This Equitment.");
				GivePlayerWeaponEx(playerid, 29, 200);
				SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Take Equipment In The Form Of %s.", ReturnName(playerid), ReturnWeaponName(29));
			}
			case 5:
			{
				if(pData[playerid][pFactionRank] < 10)
					return Error(playerid, "You Do Not Have Access To Take This Equitment.");
				GivePlayerWeaponEx(playerid, 31, 200);
				SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Take Equipment In The Form Of %s.", ReturnName(playerid), ReturnWeaponName(31));
			}
			case 6:
			{
				if(pData[playerid][pFactionRank] < 12)
					return Error(playerid, "You Do Not Have Access To Take This Equitment.");
				GivePlayerWeaponEx(playerid, 34, 200);
				SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Take Equipment In The Form Of %s.", ReturnName(playerid), ReturnWeaponName(34));
			}
		}
	}
	return 1;
}
stock ShowFactionManage(playerid)
{
	if (AccountData[playerid][pFactionRank] < FactionData[AccountData[playerid][pFaction]][factionRanks] - 1)
	    return ErrorMsg(playerid, "You must be at least rank %d.", FactionData[AccountData[playerid][pFaction]][factionRanks] - 1);

	Dialog_Show(playerid, FACTION_MANAGE, DIALOG_STYLE_LIST, ""LIGHTBLUE"ModernCity"WHITE" - Faction Manage", "Invite New Member\nRetired Member\nDeposit Money\nWithdraw Money", "Select", "Close");
	return 1;
}
Dialog:FACTION_MANAGE(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	new factionid = AccountData[playerid][pFaction];

	switch(listitem)
	{
		case 0:
		{
			new Float:x,
				Float:y,
				Float:z,
				nearhim[855],
				count;

			GetPlayerPos(playerid, x, y, z);

			//foreach(new i : Player) if(AccountData[i][IsLoggedIn] && i != userid && IsPlayerInRangeOfPoint(i, range, x, y, z)) {
			foreach(new i : Player) if(AccountData[i][IsLoggedIn] && i != playerid && IsPlayerInRangeOfPoint(i, 2.0, x, y, z)) {
				if(count % 2 == 0) strcat(nearhim, sprintf(""WHITE"Pocket - "YELLOW_E"%s (%d)\n", ReturnName(i), i));
				else strcat(nearhim, sprintf(""GREY_E"Pocket - "YELLOW_E"%s (%d)\n", ReturnName(i), i));
				count ++;
			}
			if(count > 0) Dialog_Show(playerid, INVITE_FACTION_ID, DIALOG_STYLE_LIST, ""LIGHTBLUE"ModernCity"WHITE" - Invite Member ID", sprintf("%s", nearhim), "Pilih", "Batal");
			else ErrorMsg(playerid, "There is no one around you");
		}
		case 1:
		{
			new Float:x,
				Float:y,
				Float:z,
				nearhim[855],
				count;

			GetPlayerPos(playerid, x, y, z);

			//foreach(new i : Player) if(AccountData[i][IsLoggedIn] && i != userid && IsPlayerInRangeOfPoint(i, range, x, y, z)) {
			foreach(new i : Player) if(AccountData[i][IsLoggedIn] && i != playerid && IsPlayerInRangeOfPoint(i, 2.0, x, y, z)) {
				if(count % 2 == 0) strcat(nearhim, sprintf(""WHITE"Pocket - "YELLOW_E"%s (%d)\n", ReturnName(i), i));
				else strcat(nearhim, sprintf(""GREY_E"Pocket - "YELLOW_E"%s (%d)\n", ReturnName(i), i));
				count ++;
			}
			if(count > 0) Dialog_Show(playerid, INVITE_DEMOTE_ID, DIALOG_STYLE_LIST, ""LIGHTBLUE"ModernCity"WHITE" - Retired Member ID", sprintf("%s", nearhim), "Pilih", "Batal");
			else ErrorMsg(playerid, "There is no one around you");
		}
		case 2:
		{
			if (AccountData[playerid][pFactionRank] < FactionData[AccountData[playerid][pFaction]][factionRanks] - 1)
	    		return ErrorMsg(playerid, "You must be at least rank %d.", FactionData[AccountData[playerid][pFaction]][factionRanks] - 1);

			Dialog_Show(playerid, STORE_FACTION_CASH, DIALOG_STYLE_INPUT, sprintf("Money Safe (%s)", FactionData[factionid][factionName]), sprintf("Total Uang Faction: "LIGHTGREEN"$%d"WHITE"\n\nMasukan jumlah uang yang ingin Kamu simpan:", FactionData[factionid][factionCash]), "Pilih", "Kembali");
		}
		case 3:
		{
			if (AccountData[playerid][pFactionRank] < FactionData[AccountData[playerid][pFaction]][factionRanks] - 1)
	    		return ErrorMsg(playerid, "You must be at least rank %d.", FactionData[AccountData[playerid][pFaction]][factionRanks] - 1);

			Dialog_Show(playerid, TAKE_FACTION_CASH, DIALOG_STYLE_INPUT, sprintf("Money Safe (%s)", FactionData[factionid][factionName]), sprintf("Total Uang Faction: "LIGHTGREEN"$%d"WHITE"\n\nMasukan jumlah uang yang ingin Kamu ambil:", FactionData[factionid][factionCash]), "Pilih", "Kembali");
		}
	}
	return 1;
}

Dialog:INVITE_FACTION_ID(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;

	if(!response) return 1;
	new count = 0;

    new Float:x,
        Float:y,
        Float:z;
	
	GetPlayerPos(playerid, x, y, z);

	foreach(new i : Player)
	{
		if(AccountData[i][IsLoggedIn] && IsPlayerInRangeOfPoint(i, 2.0, x, y, z) && i != playerid && count++== listitem)
		{
			factioninvite(playerid, i);
    	}
	}
	return 1;
}

Dialog:DEMOTE_FACTION_ID(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;

	if(!response) return 1;
	new count = 0;

    new Float:x,
        Float:y,
        Float:z;
	
	GetPlayerPos(playerid, x, y, z);

	foreach(new i : Player)
	{
		if(AccountData[i][IsLoggedIn] && IsPlayerInRangeOfPoint(i, 2.0, x, y, z) && i != playerid && count++== listitem)
		{
			factionremove(playerid, i);
    	}
	}
	return 1;
}

stock ShowFactionLocker(playerid)
{
	new factionid = AccountData[playerid][pFaction];

 	if (factionid == -1)
	    return ErrorMsg(playerid, "Kamu harus menjadi anggota faksi.");

 	if (FactionData[factionid][factionType] != FACTION_GANG)
		Dialog_Show(playerid, Locker, DIALOG_STYLE_LIST, ""LIGHTBLUE"ModernCity"WHITE" - Faction Locker", "Bertugas/Berhenti\nVest\nGanti Baju\nBerangkas Barang\nMenu Petinggi", "Select", "Cancel");

	else
	{
		if(GetFactionModel(playerid) == FACTION_MODEL_BIKER)
		{
			Dialog_Show(playerid, Locker, DIALOG_STYLE_LIST, ""LIGHTBLUE"ModernCity"WHITE" - Faction Locker", "Menu Petinggi\nGanti Baju\nBerangkas\nCrafting Lockpick (50: Material | 700: Dirty Money)", "Select", "Cancel");
		}
		else if(GetFactionModel(playerid) == FACTION_MODEL_GANG)
		{
			Dialog_Show(playerid, Locker, DIALOG_STYLE_LIST, ""LIGHTBLUE"ModernCity"WHITE" - Faction Locker", "Menu Petinggi\nGanti Baju\nBerangkas\nCrafting Hacking Tool (60: Material | 800: Dirty Money)", "Select", "Cancel");
		}
		else
		{
			Dialog_Show(playerid, Locker, DIALOG_STYLE_LIST, ""LIGHTBLUE"ModernCity"WHITE" - Faction Locker", "Menu Petinggi\nGanti Baju\nBerangkas", "Select", "Cancel");
		}
	}
	return 1;
}

Dialog:FactionLocker(playerid, response, listitem, inputtext[])
{
	if (AccountData[playerid][pFactionEdit] == -1)
	    return 0;

	if (response)
	{
	    switch (listitem)
	    {
	        case 0:
	        {
			    static
			        Float:x,
			        Float:y,
			        Float:z;

				GetPlayerPos(playerid, x, y, z);

				FactionData[AccountData[playerid][pFactionEdit]][factionLockerPos][0] = x;
				FactionData[AccountData[playerid][pFactionEdit]][factionLockerPos][1] = y;
				FactionData[AccountData[playerid][pFactionEdit]][factionLockerPos][2] = z;

				FactionData[AccountData[playerid][pFactionEdit]][factionLockerInt] = GetPlayerInterior(playerid);
				FactionData[AccountData[playerid][pFactionEdit]][factionLockerWorld] = GetPlayerVirtualWorld(playerid);

				Faction_Refresh(AccountData[playerid][pFactionEdit]);
				Faction_Save(AccountData[playerid][pFactionEdit]);
				InfoMsg(playerid, sprintf("Kamu telah menyesuaikan posisi loker faction ID: %d.", AccountData[playerid][pFactionEdit]));
			}
		}
	}
	return 1;
}




Dialog:FactionSkin(playerid, response, listitem, inputtext[])
{
	if (AccountData[playerid][pFactionEdit] == -1)
	    return 0;

	if (response)
	{
	    static
	        skins[310];

		switch (listitem)
		{
		    case 0:
		    {
		        Dialog_Show(playerid, FactionModel, DIALOG_STYLE_INPUT, ""LIGHTBLUE"ModernCity"WHITE" - Add by Model ID", "Please enter the model ID of the skin below (0-310):", "Add", "Cancel");
		    }

			case 1:
			{
			    for (new i = 0; i < sizeof(skins); i ++)
			        skins[i] = i + 1;

				ShowModelSelectionMenu(playerid, "Add Uniform", MODEL_SELECTION_ADD_SKIN, skins, sizeof(skins), -16.0, 0.0, -55.0);
			}
			case 2:
			{
			    FactionData[AccountData[playerid][pFactionEdit]][factionSkins][AccountData[playerid][pSelectedSlot]] = 0;

			    Faction_Save(AccountData[playerid][pFactionEdit]);
			    InfoMsg(playerid, sprintf("You have removed the skin ID in slot %d.", AccountData[playerid][pSelectedSlot] + 1));
			}
		}
	}
	return 1;
}

Dialog:FactionModel(playerid, response, listitem, inputtext[])
{
	if (AccountData[playerid][pFactionEdit] == -1)
	    return 0;

	if (response)
	{
	    new skin = strval(inputtext);

	    if (isnull(inputtext))
	        return Dialog_Show(playerid, FactionModel, DIALOG_STYLE_INPUT, ""LIGHTBLUE"ModernCity"WHITE" - Add by Model ID", "Please enter the model ID of the skin below (0-299):", "Add", "Cancel");

		if (skin < 0 || skin > 299)
		    return Dialog_Show(playerid, FactionModel, DIALOG_STYLE_INPUT, ""LIGHTBLUE"ModernCity"WHITE" - Add by Model ID", "Error: The skin ID can't be below 0 or above 299.\n\nPlease enter the model ID of the skin below (0-299):", "Add", "Cancel");

        FactionData[AccountData[playerid][pFactionEdit]][factionSkins][AccountData[playerid][pSelectedSlot]] = skin;
		Faction_Save(AccountData[playerid][pFactionEdit]);

		if (skin) {
		    InfoMsg(playerid, sprintf("You have set the skin ID in slot %d to %d.", AccountData[playerid][pSelectedSlot] + 1, skin));
		}
		else {
		    InfoMsg(playerid, sprintf("You have removed the skin ID in the slot %d.", AccountData[playerid][pSelectedSlot] + 1));
		}
	}
	return 1;
}

CMD:online(playerid, params[])
{
	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "You are not logged in yet.");
	new factionid = AccountData[playerid][pFaction];

 	if (factionid == -1)
	    return ErrorMsg(playerid, "You are not in any faction.");

	SendClientMessage(playerid, COLOR_SERVER, "Online Members:");

	foreach (new i : Player) if (AccountData[i][pFaction] == factionid) {
		SendClientMessageEx(playerid, COLOR_WHITE, "[ID: %d] %s - %s (%d)", i, ReturnName(i, 0), Faction_GetRank(i), AccountData[i][pFactionRank]);
	}
	return 1;
}

CMD:members(playerid, params[])
{
	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "You are not logged in yet.");
	new faction;
	if(sscanf(params, "i", faction))
	{
		if(AccountData[playerid][pFaction] == -1) return ErrorMsg(playerid, "You are not in a faction.");

		MemberBrowsing[playerid] = AccountData[playerid][pFaction];
		MemberListIndex[playerid] = 0;

		mysql_tquery(g_SQL, sprintf("SELECT Online, username, factionrank, LoginDate FROM players WHERE faction = %i ORDER BY factionrank DESC LIMIT 20 OFFSET %i", AccountData[playerid][pFaction], MemberListIndex[playerid] * 20), "DisplayFactionMemberList", "dd", playerid, MemberListIndex[playerid]);
		return 1;
	}

	if(CheckAdmin(playerid, 2)) return PermissionError(playerid);
	if(faction == 0) return ErrorMsg(playerid, "Faction cannot be 0. Please see /fids for a valid faction.");

	MemberBrowsing[playerid] = faction;
	MemberListIndex[playerid] = 0;
	new string[150];
	mysql_format(g_SQL, string, sizeof(string), "SELECT Online, username, factionrank, LoginDate FROM players WHERE faction = %i ORDER BY factionrank DESC LIMIT 20 OFFSET %i", faction, MemberListIndex[playerid] * 20);
	mysql_tquery(g_SQL, string, "DisplayFactionMemberList", "dd", playerid, MemberListIndex[playerid]);
	return 1;
}

stock GetfactionrankName(factionid, rankid)
{
	new
		rank[32] = "None";

 	if (factionid == -1)
	    return rank;
	
	if(rankid < 1)
		return rank;

	format(rank, 32, FactionRanks[factionid][rankid - 1]);
	return rank;
}

Function:DisplayFactionMemberList(playerid, pageindex)
{
	new onlineCount = 0, totalMembers = 0, string[2000];

	totalMembers = cache_num_rows();

	if(totalMembers == 0)
	{
		ErrorMsg(playerid,"No members found.");
		return true;
	}

	new MemberName[MAX_PLAYER_NAME], MemberRank, MemberOnline, MemberLogin, col[24];

	strcat(string, "Name\tRank\tStatus\tLast Login\n");
	for(new i, x = cache_num_rows(); i < x; i++)
	{
		cache_get_value_name(i, "username", MemberName);
		cache_get_value_name_int(i, "factionrank", MemberRank);
		cache_get_value_name_int(i, "Online", MemberOnline);
		cache_get_value_name_int(i, "LoginDate", MemberLogin);

		if(MemberOnline == 1)
		{
			format(col, sizeof(col), "({FFFF00}Online");
			onlineCount++;
		}
		else format(col, sizeof(col), "({FF0000}Offline");

		new sub[200];
		format(sub, sizeof(sub), "%s\t"WHITE"(Rank %i: %s)\t%s"WHITE")\t"YELLOW_E"%s\n", MemberName, MemberRank, GetfactionrankName(MemberBrowsing[playerid], MemberRank), col, ConvertTimestamp(Timestamp:MemberLogin));
		strcat(string, sub);
	}

	if(MemberListIndex[playerid] > 0) strcat(string, "{FFD700}< Previous page");
	if(totalMembers >= 20) strcat(string, "\n{FFD700}> Next page");

	mysql_tquery(g_SQL, sprintf("SELECT reg_id FROM players WHERE faction = %i", MemberBrowsing[playerid]), "GetTotalFactionMemberCount", "isi", playerid, string, onlineCount);
	return true;
}

Function:GetTotalFactionMemberCount(playerid, str[], onlineCount)
{
	new header[300];
	format(header,128,"Members of %s "WHITE"(%i/%i Online)", FactionData[MemberBrowsing[playerid]][factionName], onlineCount, cache_num_rows());
	Dialog_Show(playerid, FactionMemberList, DIALOG_STYLE_TABLIST_HEADERS, header, str, "Manage", "Close");
	return true;
}

Dialog:FactionMemberList(playerid, response, listitem, inputtext[])
{
	if(!response) return true;

	if(strcmp("> Next Page", inputtext, true) == 0)
	{
		MemberListIndex[playerid] ++;
		new string[150];
		
		mysql_format(g_SQL, string, sizeof(string), "SELECT Online, username, factionrank, LoginDate FROM players WHERE faction = %i ORDER BY factionrank DESC LIMIT 20 OFFSET %i", MemberBrowsing[playerid], MemberListIndex[playerid] * 20);
		mysql_tquery(g_SQL, string, "DisplayFactionMemberList", "dd", playerid, MemberListIndex[playerid]);
	}
	else if(strcmp("< Previous Page", inputtext, true) == 0)
	{
		MemberListIndex[playerid] --;
		new string[150];
		
		mysql_format(g_SQL, string, sizeof(string), "SELECT Online, username, factionrank, LoginDate FROM players WHERE faction = %i ORDER BY factionrank DESC LIMIT 20 OFFSET %i", MemberBrowsing[playerid], MemberListIndex[playerid] * 20);
		mysql_tquery(g_SQL, string, "DisplayFactionMemberList", "dd", playerid, MemberListIndex[playerid]);
	}
	else
	{
		if (AccountData[playerid][pFactionRank] < FactionData[MemberBrowsing[playerid]][FactionRanks] - 1)
	    	return ErrorMsg(playerid, "You must be at least rank %d.", FactionData[MemberBrowsing[playerid]][FactionRanks] - 1);

		new playername[MAX_PLAYER_NAME], str[400];
		//strmid(playername, inputtext, 0, strfind(inputtext, " "));

		format(playername, MAX_PLAYER_NAME, inputtext);
		MemberNameForAction[playerid] = playername;
		format(str, sizeof(str), ""WHITE"Perform Action on {009FFB}%s", playername);
		Dialog_Show(playerid, FactionMemberListActions, DIALOG_STYLE_LIST, str, "{00FF00}Promote\n{FFA900}Demote\n{FF0000}Fire", "Select", "Cancel");
	}
	return true;
}

Dialog:FactionMemberListActions(playerid, response, listitem, inputtext[])
{
	if(response == 1)
	{
		if(listitem == 0) promote(playerid, MemberNameForAction[playerid]);
		else if(listitem == 1) demote(playerid, MemberNameForAction[playerid]);
		else if(listitem == 2) fire(playerid, MemberNameForAction[playerid]);

		MemberNameForAction[playerid][0] = EOS;
		mysql_tquery(g_SQL, sprintf("SELECT Online, username, factionrank, LoginDate FROM players WHERE faction = %i ORDER BY factionrank DESC LIMIT 20 OFFSET %i", MemberBrowsing[playerid], MemberListIndex[playerid] * 20), "DisplayFactionMemberList", "dd", playerid, MemberListIndex[playerid]);
	}
	else
	{
		mysql_tquery(g_SQL, sprintf("SELECT Online, username, factionrank, LoginDate FROM players WHERE faction = %i ORDER BY factionrank DESC LIMIT 20 OFFSET %i", MemberBrowsing[playerid], MemberListIndex[playerid] * 20), "DisplayFactionMemberList", "dd", playerid, MemberListIndex[playerid]);
	}
	return true;
}

stock demote(playerid, params[])
{
	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "You are not logged in yet.");
	if(AccountData[playerid][pFaction] == -1) return ErrorMsg(playerid, "You are not in a faction.");
	if(AccountData[playerid][pFactionRank] < FactionData[AccountData[playerid][pFaction]][FactionRanks] - 1) return ErrorMsg(playerid, "You are not ranked high enough.");

	if(strmatch(params, ReturnName(playerid))) return ErrorMsg(playerid, "You can't promote yourself.");
	foreach(new p: Player)
	{
		if(strmatch(params, ReturnName(p)))
		{
			if(IsPlayerConnected(p) && AccountData[p][IsLoggedIn] && AccountData[p][pID] != AccountData[playerid][pID])
			{
				if(AccountData[p][pFaction] != AccountData[playerid][pFaction]) return ErrorMsg(playerid, "You cannot promote someone who is not in your faction.");
				if(AccountData[p][pFactionRank] >= AccountData[playerid][pFactionRank]) return ErrorMsg(playerid, "You cannot promote someone who has a higher or equal ranking than you.");
				if(AccountData[p][pFactionRank] == 1) return ErrorMsg(playerid, "They were already the lowest ranking possible.");

				AccountData[p][pFactionRank] --;
				MySQLUpdateInt(AccountData[p][pID], "factionrank", AccountData[p][pFactionRank], "players");

				SendClientMessageEx(p,X11_LIGHT_SKY_BLUE_1,sprintf(""WHITE"["LIGHT_BLUE"Faction"WHITE"] %s %s "WHITE"has demote you! You are now rank "LIGHT_BLUE"%i(%s).", GetfactionrankName(AccountData[playerid][pFaction], AccountData[playerid][pFactionRank]), ReturnName(playerid), AccountData[p][pFactionRank], GetfactionrankName(AccountData[p][pFaction], AccountData[p][pFactionRank])));
				SendClientMessageEx(playerid,X11_LIGHT_SKY_BLUE_1,sprintf("[Faction]:"WHITE" You have demote "YELLOW_E"%s"WHITE" They are now rank "LIGHT_BLUE"%i(%s)", ReturnName(p), AccountData[p][pFactionRank] ,GetfactionrankName(AccountData[playerid][pFaction], AccountData[p][pFactionRank])));
				return 1;
			}
			else return ErrorMsg(playerid, "The player is not connected or logged in, try again.");
		}
	}
	mysql_tquery(g_SQL, sprintf("SELECT reg_id, faction, factionrank, username FROM players WHERE username = '%s' LIMIT 1", params), "DemoteF", "d", playerid);
	return 1;
}

Function:DemoteF(playerid)
{
	if(!cache_num_rows()) return ErrorMsg(playerid, "Name Not Found in Database, Please Use FirstName_LastName When Searching.");

	new currentFaction, currentRank, actualName[50], sqlid;
	cache_get_value_name_int(0, "reg_id", sqlid);
	cache_get_value_name_int(0, "faction", currentFaction);
	cache_get_value_name_int(0, "factionrank", currentRank);
	cache_get_value_name(0, "username", actualName);

	if(AccountData[playerid][pFaction] != currentFaction) return ErrorMsg(playerid, "They are not in the same faction as you.");
	if(currentRank == 1) return ErrorMsg(playerid, "Mereka sudah peringkat terendah.");
	if(currentRank + 1 > AccountData[playerid][pFactionRank]) return ErrorMsg(playerid, "You cannot promote higher than your current rank.");

	currentRank --;
	MySQLUpdateInt(sqlid, "factionrank", currentRank, "players");

	SendClientMessageEx(playerid,COLOR_LIGHTBLUE,"[Faction] "WHITE"You have demoted "YELLOW_E"%s"WHITE" They are now rank "LIGHT_BLUE"%i (%s)", actualName, currentRank, GetfactionrankName(AccountData[playerid][pFaction], currentRank));
	return 1;
}


stock promote(playerid, params[])
{
	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "You are not logged in yet.");
	if(AccountData[playerid][pFaction] == -1) return ErrorMsg(playerid, "You are not in a faction.");
	if(AccountData[playerid][pFactionRank] < FactionData[AccountData[playerid][pFaction]][FactionRanks] - 1) return ErrorMsg(playerid, "You are not ranked high enough.");

	if(strmatch(params, ReturnName(playerid))) return ErrorMsg(playerid, "You can't promote yourself.");
	foreach(new p: Player)
	{
		if(strmatch(params, ReturnName(p)))
		{
			if(IsPlayerConnected(p) && AccountData[p][IsLoggedIn] && AccountData[p][pID] != AccountData[playerid][pID])
			{
				if(AccountData[p][pFaction] != AccountData[playerid][pFaction]) return ErrorMsg(playerid, "You cannot promote someone who is not in your faction.");
				if(AccountData[p][pFactionRank] >= AccountData[playerid][pFactionRank]) return ErrorMsg(playerid, "You cannot promote someone who has a higher or equal ranking than you.");
				if(AccountData[p][pFactionRank] >= FactionData[AccountData[playerid][pFaction]][FactionRanks]) return ErrorMsg(playerid, "They are already the highest ranking possible.");

				AccountData[p][pFactionRank] ++;
				MySQLUpdateInt(AccountData[p][pID], "factionrank", AccountData[p][pFactionRank], "players");

				SendClientMessageEx(p,X11_LIGHT_SKY_BLUE_1,sprintf(""WHITE"["LIGHT_BLUE"Faction"WHITE"] %s %s"WHITE" has promoted you! You are now rank "LIGHT_BLUE"%i(%s).", GetfactionrankName(AccountData[playerid][pFaction], AccountData[playerid][pFactionRank]), ReturnName(playerid), AccountData[p][pFactionRank], GetfactionrankName(AccountData[p][pFaction], AccountData[p][pFactionRank])));
				SendClientMessageEx(playerid,X11_LIGHT_SKY_BLUE_1,sprintf("[Faction]:"WHITE" You have promoted "YELLOW_E"%s"WHITE" They are now rank "LIGHT_BLUE"%i(%s)", ReturnName(p), AccountData[p][pFactionRank] ,GetfactionrankName(AccountData[playerid][pFaction], AccountData[p][pFactionRank])));
				return 1;
			}
			else return ErrorMsg(playerid, "The player is not connected or logged in, try again.");
		}
	}
	mysql_tquery(g_SQL, sprintf("SELECT reg_id, faction, factionrank, username FROM players WHERE username = '%s' LIMIT 1", params), "PromoteF", "d", playerid);
	return 1;
}

Function:PromoteF(playerid)
{
	if(!cache_num_rows()) return ErrorMsg(playerid, "Name Not Found in Database, Please Use FirstName_LastName When Searching.");

	new currentFaction, currentRank, actualName[50], sqlid;
	cache_get_value_name_int(0, "reg_id", sqlid);
	cache_get_value_name_int(0, "faction", currentFaction);
	cache_get_value_name_int(0, "factionrank", currentRank);
	cache_get_value_name(0, "username", actualName);

	if(AccountData[playerid][pFaction] != currentFaction) return ErrorMsg(playerid, "They are not in the same faction as you.");
	if(currentRank >= FactionData[currentFaction][FactionRanks]) return ErrorMsg(playerid, "Mereka sudah menjadi peringkat tertinggi.");
	if(currentRank + 1 > AccountData[playerid][pFactionRank]) return ErrorMsg(playerid, "You cannot promote higher than your current rank.");

	currentRank ++;
	MySQLUpdateInt(sqlid, "factionrank", currentRank, "players");

	SendClientMessageEx(playerid,COLOR_LIGHTBLUE,"[Faction] "WHITE"You have promoted "LIGHT_BLUE"%s"WHITE" They are now rank "LIGHT_BLUE"%i (%s)", actualName, currentRank, GetfactionrankName(AccountData[playerid][pFaction], currentRank));
	return 1;
}

stock FirePlayer(sqlid, toggle)
{
	new query[500];

	if(toggle == 1) //player is online
	{
		new playa = -1;
		foreach(new i : Player)
		{
			if(sqlid == AccountData[i][pID])
			{
				playa = i;
			}
		}
		mysql_format(g_SQL, query, sizeof(query), "UPDATE players SET faction = -1, factionrank = 0 WHERE reg_id = %i", AccountData[playa][pID]);
	}
	else mysql_format(g_SQL, query, sizeof(query), "UPDATE players SET faction = -1, factionrank = 0 WHERE reg_id = %i", sqlid);

	//set variables on db
	mysql_tquery(g_SQL, query);

	/*/remove faction masks from account
	mysql_format(conn, mquery, sizeof(mquery), "DELETE FROM toys WHERE tPlayer = %i AND FactionMask = 1", sqlid);
	mysql_pquery(conn, mquery);

	//delete any faction weapons that originated from the account
	mysql_format(conn, mquery, sizeof(mquery), "DELETE FROM weapons WHERE WeaponOrigin = 3 AND OwnerSQLID = %i", sqlid);
	mysql_pquery(conn, mquery);*/

	return 1;
}

CMD:ofire(playerid, params[])
{
	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "You are not logged in yet.");

	if (CheckAdmin(playerid, 5))
	    return PermissionError(playerid);

	if(AccountData[playerid][pFaction] == -1) return ErrorMsg(playerid, "You are not in a faction.");
	//if(AccountData[playerid][pFactionRank] < FactionData[AccountData[playerid][pFaction]][FactionRanks] - 1) return ErrorMsg(playerid, "You are not a high enough rank.");
	new fullname[MAX_PLAYER_NAME];
	if(sscanf(params, "s[24]", fullname)) return ErrorMsg(playerid, "Usage: /fire [Full_Name] *Harap dicatat bahwa ini memindai database, bukan dalam game*");

	new sqlid = MySQLCheckAccount(fullname, playerid);
	if(sqlid == 0) return ErrorMsg(playerid, "Nama tidak ditemukan.Harap sertakan nama depan, nama belakang dan garis bawah.");
	if(sqlid == AccountData[playerid][pID]) return ErrorMsg(playerid, "Nama tidak bisa menjadi akun Kamu.");
	new playa = -1;

	foreach(new i: Player) if(strcmp(ReturnName(i), fullname, true) == 0) playa = i;

	if(playa != -1 && IsPlayerConnected(playa))
	{
		if(AccountData[playerid][pFaction] != AccountData[playa][pFaction]) return ErrorMsg(playerid, "They are not in the same faction as you.");


		AccountData[playa][pFaction] = -1;
		AccountData[playa][pFactionRank] = -1;

		SetArmour(playa, 0.0);

		SendClientMessageEx(playerid,X11_LIGHT_SKY_BLUE_1,"[Faction]:"WHITE" You have fired %s!", ReturnName(playa));
		SendClientMessageEx(playa, X11_LIGHT_SKY_BLUE_1,""WHITE"["LIGHT_BLUE"Faction"WHITE"] %s %s"WHITE" has fired you! You are now a civilian.", GetfactionrankName(AccountData[playerid][pFaction], AccountData[playerid][pFactionRank]), ReturnName(playerid));
		FirePlayer(sqlid, 1);
	}
	else
	{
		mysql_tquery(g_SQL, sprintf("SELECT faction, factionrank, username FROM `players` WHERE reg_id = %i", sqlid), "OFire", "dd", playerid, sqlid);
	}
	return 1;
}

Function:OFire(playerid, sqlid)
{
	new faction, frank, name[MAX_PLAYER_NAME];
	if(!cache_num_rows()) return ErrorMsg(playerid, "That player doesn't exist in the database.");

	cache_get_value_name_int(0, "faction", faction);
	cache_get_value_name_int(0, "factionrank", frank);
	cache_get_value_name(0, "username", name);

	if(faction != AccountData[playerid][pFaction]) return ErrorMsg(playerid, "Pemain itu tidak berada dalam faksi yang sama dengan Kamu.");
	//if(frank >= AccountData[playerid][pFactionRank]) return ErrorMsg(playerid, "Kamu tidak dapat memecat anggota faksi yang setara atau lebih tinggi.");

	SendClientMessageEx(playerid,X11_LIGHT_SKY_BLUE_1,"[Faction]"WHITE" You have successfully fired %s.", name);
	FirePlayer(sqlid, 0);
	return 1;
}


stock fire(playerid, params[])
{
	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "You are not logged in yet.");
	
	if(AccountData[playerid][pFaction] == -1) return ErrorMsg(playerid, "You are not in a faction.");
	if(AccountData[playerid][pFactionRank] < FactionData[AccountData[playerid][pFaction]][FactionRanks] - 1) return ErrorMsg(playerid, "You are not a high enough rank.");
	new fullname[MAX_PLAYER_NAME];
	if(sscanf(params, "s[24]", fullname)) return ErrorMsg(playerid, "Usage: /fire [Full_Name] *Harap dicatat bahwa ini memindai database, bukan dalam game*");

	new sqlid = MySQLCheckAccount(fullname, playerid);
	if(sqlid == 0) return ErrorMsg(playerid, "Nama tidak ditemukan.Harap sertakan nama depan, nama belakang dan garis bawah.");
	if(sqlid == AccountData[playerid][pID]) return ErrorMsg(playerid, "Nama tidak bisa menjadi akun Kamu.");
	new playa = -1;

	foreach(new i: Player) if(strcmp(ReturnName(i), fullname, true) == 0) playa = i;

	if(playa != -1 && IsPlayerConnected(playa))

		if(AccountData[playerid][pFaction] != AccountData[playa][pFaction]) return ErrorMsg(playerid, "They are not in the same faction as you.");
		if(CheckAdmin(playerid, 8))
		{
			if(AccountData[playerid][pFactionRank] < AccountData[playa][pFactionRank]) return ErrorMsg(playerid, "Kamu tidak dapat memecat seseorang dengan peringkat yang lebih tinggi dari Kamu.");
		}

		AccountData[playa][pFaction] = -1;
		AccountData[playa][pFactionRank] = -1;

		SetArmour(playa, 0.0);

		SendClientMessageEx(playerid,X11_LIGHT_SKY_BLUE_1,"[Faction]:"WHITE" You have fired %s!", ReturnName(playa));
		SendClientMessageEx(playa, X11_LIGHT_SKY_BLUE_1,""WHITE"["LIGHT_BLUE"Faction"WHITE"] %s %s"WHITE" has fired you! You are now a civilian.", GetfactionrankName(AccountData[playerid][pFaction], AccountData[playerid][pFactionRank]), ReturnName(playerid));
		FirePlayer(sqlid, 1);
	}
	else
	{
		mysql_tquery(g_SQL, sprintf("SELECT faction, factionrank, username FROM `players` WHERE reg_id = %i", sqlid), "Fire", "dd", playerid, sqlid);
	}
	return 1;
}

Function:Fire(playerid, sqlid)
{
	new faction, frank, name[MAX_PLAYER_NAME];
	if(!cache_num_rows()) return ErrorMsg(playerid, "That player doesn't exist in the database.");

	cache_get_value_name_int(0, "faction", faction);
	cache_get_value_name_int(0, "factionrank", frank);
	cache_get_value_name(0, "username", name);

	if(faction != AccountData[playerid][pFaction]) return ErrorMsg(playerid, "Pemain itu tidak berada dalam faksi yang sama dengan Kamu.");
	if(frank >= AccountData[playerid][pFactionRank]) return ErrorMsg(playerid, "Kamu tidak dapat memecat anggota faksi yang setara atau lebih tinggi.");

	SendClientMessageEx(playerid,X11_LIGHT_SKY_BLUE_1,"[Faction]"WHITE" You have successfully fired %s.", name);
	FirePlayer(sqlid, 0);
	return 1;
}
