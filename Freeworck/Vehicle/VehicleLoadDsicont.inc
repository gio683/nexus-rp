#include <YSI_Coding\y_hooks>

hook OnPlayerDisconnect(playerid, reason)
{
	//atm rob
	KillTimer(pTimerHacking[playerid]);
	pTimerHacking[playerid] = -1;	
	//SetPlayerName(playerid, pData[playerid][pUCP]);
	if(IsPlayerInAnyVehicle(playerid))
	{
        RemovePlayerFromVehicle(playerid);
    }

	if(GetPVarType(playerid, "PlacedBB"))
    {
        DestroyDynamicObject(GetPVarInt(playerid, "PlacedBB"));
        DestroyDynamic3DTextLabel(STREAMER_TAG_3D_TEXT_LABEL:GetPVarInt(playerid, "BBLabel"));
        if(GetPVarType(playerid, "BBArea"))
        {
            foreach(new i : Player)
            {
                if(IsPlayerInDynamicArea(i, GetPVarInt(playerid, "BBArea")))
                {
                    StopAudioStreamForPlayer(i);
                    SendClientMessage(i, COLOR_PURPLE, " The boombox creator has disconnected from the server.");
                }
            }
        }
    }

	foreach (new i : Player)
	{
		if(IsPlayerConnected(i))
		{
			if(AccountData[i][pTogIDW])
			{
				if(NameTag[i][playerid] == PlayerText3D:-1) DeletePlayer3DTextLabel(i, NameTag[i][playerid]), NameTag[i][playerid] = PlayerText3D:-1;
			}
		}
	}		

	foreach(new i : Player)
    {
		NameTag[playerid][i] = PlayerText3D:-1;
    }

	if(pData[playerid][pOnDrag] != INVALID_PLAYER_ID) {
		InfoMsg(pData[playerid][pOnDrag], "Player yang mengangkatmu keluar dari server.");
		StopDragging(pData[playerid][pOnDrag]);
	}

	ResetNameTags(playerid);
	g_MysqlRaceCheck[playerid]++;
	takingselfie[playerid] = 0;
	Seatbelt{playerid} = 0;
    Helmet[playerid] = 0;
	ToggleCall[playerid] = 0;
	DetikCall[playerid] = 0;
	MenitCall[playerid] = 0;
	JamCall[playerid] = 0;

	//weapon
	HoldWeapon(playerid, 0);
	UpdateWeapons(playerid);
	
	// Reset While Take Bus sidejob
	if(IsPlayerWorkInBus(playerid)) {
		DisablePlayerRaceCheckpoint(playerid);
	}

	// Harvest Plant Farmer
	if(AccountData[playerid][pHarvest] != -1) {
		PlantData[AccountData[playerid][pHarvest]][PlantHarvest] = 0;
	}

	if(pData[playerid][IsLoggedIn] == true)
	{
	    new daysamp[444];
	    mysql_format(g_SQL, daysamp, sizeof(daysamp), "SELECT * FROM `playerdc` WHERE `name` = '%s' LIMIT 1", pData[playerid][pName]);
	    mysql_tquery(g_SQL, daysamp, "CekPlayerKeluarKota", "i", playerid);

		UpdatePlayerData(playerid);
		RemovePlayerVehicle(playerid);
		
		// Clothing
		MySQL_SavePlayerToys(playerid);

		KillTazerTimer(playerid);
		if(IsValidVehicle(pData[playerid][pTrailer]))
			DestroyVehicle(pData[playerid][pTrailer]);

		pData[playerid][pTrailer] = INVALID_VEHICLE_ID;
	}
	
	if(IsValidDynamic3DTextLabel(pData[playerid][pAdoTag]))
            DestroyDynamic3DTextLabel(pData[playerid][pAdoTag]);

    if(IsValidDynamic3DTextLabel(pData[playerid][pBTag]))
            DestroyDynamic3DTextLabel(pData[playerid][pBTag]);
			
	if(IsValidDynamicObject(pData[playerid][pFlare]))
            DestroyDynamicObject(pData[playerid][pFlare]);
    
    if(pData[playerid][pMaskOn] == 1)
            DestroyDynamic3DTextLabel(pData[playerid][pMaskLabel]);

	if(IsValidDynamic3DTextLabel(AccountData[playerid][pAdminTag]))
		DestroyDynamic3DTextLabel(AccountData[playerid][pAdminTag]);

    pData[playerid][pAdoActive] = false;
	
	for (new id = 0; id != MAX_DAMAGE; id++) if(DamageData[playerid][id][damageExists]) {
    	Damage_Save(playerid, id);
	}

	if (pData[playerid][LoginTimer])
	{
		KillTimer(pData[playerid][LoginTimer]);
		pData[playerid][LoginTimer] = 0;
	}

	pData[playerid][IsLoggedIn] = false;
	
	new Float:x, Float:y, Float:z;
	GetPlayerPos(playerid, x, y, z);

	new reasontext[526], strings[500];
	switch(reason)
	{
	    case 0: reasontext = "FC/Timeout/ Crash";
	    case 1: reasontext = "Disconnected";
	    case 2: reasontext = "Kicked/ Banned";
	}

	foreach(new ii : Player)
	{
		if(pData[ii][pSpec] == playerid)
		{
			pData[pData[ii][pSpec]][playerSpectated]--;
			PlayerSpectatePlayer(ii, INVALID_PLAYER_ID);
			PlayerSpectateVehicle(ii, INVALID_VEHICLE_ID);

			SetSpawnInfo(ii, 0, pData[ii][pSkin], pData[ii][pPosX], pData[ii][pPosY], pData[ii][pPosZ], pData[ii][pPosA], 0, 0, 0, 0, 0, 0);
			TogglePlayerSpectating(ii, false);
			pData[ii][pSpec] = -1;
			HideSpec(ii);
		}		
		if(IsPlayerInRangeOfPoint(ii, 40.0, x, y, z))
		{
			switch(reason)
			{
				case 0:
				{
					SendClientMessageEx(ii, COLOR_RED, "Player Left Game{90EE90} %s {7fffd4}(FC/Crash/Timeout)", pData[playerid][pName]);
				}
				case 1:
				{
					SendClientMessageEx(ii, COLOR_RED, "Player Left Game{90EE90} %s {7fffd4}(Disconnected)", pData[playerid][pName]);
				}
				case 2:
				{
					SendClientMessageEx(ii, COLOR_RED, "Player Left Game{90EE90} %s {7fffd4}(Kick/Banned)", pData[playerid][pName]);
				}
			}
		}
	}
	format(strings, sizeof(strings), "Player Left Game\n"RED_E"ID: %d %s (%s) | Reason: %s", playerid, pData[playerid][pName], pData[playerid][pUCP], reasontext);
	TagKeluar[playerid] = CreateDynamic3DTextLabel(strings, 0xC6E2FFFF, x, y, z, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1); // Text Jika Player Disconnect
 	SetTimerEx("WaktuKeluar", 10000, false, "d", playerid);	
	return 1;
}
