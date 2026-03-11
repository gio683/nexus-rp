//----------[ Dynamic Locker System ]-----------
#include <YSI_Coding\y_hooks>
#define MAX_LOCKERS	10

enum lockerinfo
{
	lType,
	Float:lPosX,
	Float:lPosY,
	Float:lPosZ,
	lInt,
	Text3D:lLabel,
	lPickup
};

new lData[MAX_LOCKERS][lockerinfo],
	Iterator: Lockers<MAX_LOCKERS>;
	
Locker_Refresh(lid)
{
    if(lid != -1)
    {
        if(IsValidDynamic3DTextLabel(lData[lid][lLabel]))
            DestroyDynamic3DTextLabel(lData[lid][lLabel]);

        if(IsValidDynamicObject(lData[lid][lPickup]))
            DestroyDynamicObject(lData[lid][lPickup]);

        static
        string[255];
		
		new type[128];
		if(lData[lid][lType] == 1)
		{
			type= "San Andreas Police Departement";
		}
		else if(lData[lid][lType] == 2)
		{
			type= "San Andreas Goverment Service";
		}
		else if(lData[lid][lType] == 3)
		{
			type= "San Andreas Fire Departement";
		}
		else if(lData[lid][lType] == 4)
		{
			type= "San Andreas News Agency";
		}
		else if(lData[lid][lType] == 5)
		{
			type= "Lounge";
		}	
		else if(lData[lid][lType] == 6)
		{
			type= "Maxim";
		}
		else if(lData[lid][lType] == 7)
		{
			type= "Mechanic";
		}					
		else if(lData[lid][lType] == 8)
		{
			type= "Vip";
		}
		else
		{
			type= "Unknown";
		}

		format(string, sizeof(string), "[ID: %d]\n"WHITE_E"Type: "YELLOW_E"%s\n"WHITE_E"{BABABA}Tekan "LG_E" ALT {BABABA}Open locker", lid, type);
		lData[lid][lPickup] = CreateDynamicObject(1316, lData[lid][lPosX], lData[lid][lPosY], lData[lid][lPosZ] - 1.0, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00);
		SetDynamicObjectMaterial(lData[lid][lPickup], 0, 18871, "matcolours", "red", 0xFF66FF99);
		lData[lid][lLabel] = CreateDynamic3DTextLabel(string, COLOR_LBLUE, lData[lid][lPosX], lData[lid][lPosY], lData[lid][lPosZ]+0.5, 2.5);
	}
    return 1;
}

function LoadLockers()
{
    static lid;
	
	new rows = cache_num_rows();
 	if(rows)
  	{
		for(new i; i < rows; i++)
		{
			cache_get_value_name_int(i, "id", lid);
			cache_get_value_name_int(i, "type", lData[lid][lType]);
			cache_get_value_name_float(i, "posx", lData[lid][lPosX]);
			cache_get_value_name_float(i, "posy", lData[lid][lPosY]);
			cache_get_value_name_float(i, "posz", lData[lid][lPosZ]);
			cache_get_value_name_int(i, "interior", lData[lid][lInt]);
			Locker_Refresh(lid);
			Iter_Add(Lockers, lid);
		}
		printf("[Dynamic Locker Faction] Number of Loaded: %d.", rows);
	}
}
	
Locker_Save(lid)
{
	new cQuery[512];
	format(cQuery, sizeof(cQuery), "UPDATE lockers SET type='%d', posx='%f', posy='%f', posz='%f', interior='%d' WHERE id='%d'",
	lData[lid][lType],
	lData[lid][lPosX],
	lData[lid][lPosY],
	lData[lid][lPosZ],
	lData[lid][lInt],
	lid
	);
	return mysql_tquery(g_SQL, cQuery);
}

stock GetFactionType(playerid)
{
	if (AccountData[playerid][pFaction] == -1)
	    return 0;

	return (lData[AccountData[playerid][pFaction]][lType]);
}

//Dynamic Locker System
CMD:createlocker(playerid, params[])
{
	if(pData[playerid][pAdmin] < 4)
		return PermissionError(playerid);
	
	new lid = Iter_Free(Lockers), query[128];
	if(lid == -1) return Error(playerid, "You cant create more locker!");
	new type;
	if(sscanf(params, "d", type)) return Usage(playerid, "/createlocker [type, 1.SAPD 2.SAGS 3.SAMD 4.SANA 5.LOUNGE 6.MAXIM 7.MEKANIK 8.VIP Locker]");
	
	if(type < 1 || type > 8) return Error(playerid, "Invalid type.");
	
	GetPlayerPos(playerid, lData[lid][lPosX], lData[lid][lPosY], lData[lid][lPosZ]);
	lData[lid][lInt] = GetPlayerInterior(playerid);
	lData[lid][lType] = type;
    Locker_Refresh(lid);
	Iter_Add(Lockers, lid);

	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO lockers SET id='%d', type='%d', posx='%f', posy='%f', posz='%f'", lid, lData[lid][lType], lData[lid][lPosX], lData[lid][lPosY], lData[lid][lPosZ]);
	mysql_tquery(g_SQL, query, "OnLockerCreated", "i", lid);
	return 1;
}

function OnLockerCreated(lid)
{
	Locker_Save(lid);
	return 1;
}

CMD:gotolocker(playerid, params[])
{
	new lid;
	if(pData[playerid][pAdmin] < 2)
        return PermissionError(playerid);
		
	if(sscanf(params, "d", lid))
		return Usage(playerid, "/gotolocker [id]");
	if(!Iter_Contains(Lockers, lid)) return Error(playerid, "The locker you specified ID of doesn't exist.");
	SetPlayerPosition(playerid, lData[lid][lPosX], lData[lid][lPosY], lData[lid][lPosZ], 2.0);
    SetPlayerInterior(playerid, lData[lid][lInt]);
    SetPlayerVirtualWorld(playerid, 0);
	Servers(playerid, "You has teleport to locker id %d", lid);
	return 1;
}

CMD:editlocker(playerid, params[])
{
    static
        lid,
        type[24],
        string[128];

    if(pData[playerid][pAdmin] < 4)
        return PermissionError(playerid);

    if(sscanf(params, "ds[24]S()[128]", lid, type, string))
    {
        Usage(playerid, "/editlocker [id] [name]");
        SendClientMessage(playerid, COLOR_YELLOW, "[NAMES]:{FFFFFF} location, type, delete");
        return 1;
    }
    if((lid < 0 || lid >= MAX_LOCKERS))
        return Error(playerid, "You have specified an invalid ID.");
	if(!Iter_Contains(Lockers, lid)) return Error(playerid, "The doors you specified ID of doesn't exist.");

    if(!strcmp(type, "location", true))
    {
		GetPlayerPos(playerid, lData[lid][lPosX], lData[lid][lPosY], lData[lid][lPosZ]);
		lData[lid][lInt] = GetPlayerInterior(playerid);
        Locker_Save(lid);
		Locker_Refresh(lid);

        SendAdminMessage(COLOR_RED, "%s has adjusted the location of locker ID: %d.", pData[playerid][pAdminname], lid);
    }
    else if(!strcmp(type, "type", true))
    {
        new tipe;

        if(sscanf(string, "d", tipe))
            return Usage(playerid, "/editlocker [id] [type] [type, 1.SAPD 2.SAGS 3.SAMD 4.SANA 5.LOUNGE 6.MAXIM 7.MEKANIK 8.VIP Locker]");

        if(tipe < 1 || tipe > 8)
            return Error(playerid, "You must specify at least 1 - 5.");

        lData[lid][lType] = tipe;
        Locker_Save(lid);
		Locker_Refresh(lid);

        SendAdminMessage(COLOR_RED, "%s has set locker ID: %d to type id faction %d.", pData[playerid][pAdminname], lid, tipe);
    }
    else if(!strcmp(type, "delete", true))
    {
		new query[128];
		DestroyDynamic3DTextLabel(lData[lid][lLabel]);
		DestroyDynamicObject(lData[lid][lPickup]);
		lData[lid][lPosX] = 0;
		lData[lid][lPosY] = 0;
		lData[lid][lPosZ] = 0;
		lData[lid][lInt] = 0;
		lData[lid][lLabel] = Text3D: INVALID_3DTEXT_ID;
		lData[lid][lPickup] = -1;
		Iter_Remove(Lockers, lid);
		mysql_format(g_SQL, query, sizeof(query), "DELETE FROM lockers WHERE id=%d", lid);
		mysql_tquery(g_SQL, query);
        SendAdminMessage(COLOR_RED, "%s has delete locker ID: %d.", pData[playerid][pAdminname], lid);
    }
    return 1;
}

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
    if(PRESSED(KEY_WALK) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
		foreach(new lid : Lockers)
		{
			if(IsPlayerInRangeOfPoint(playerid, 2.5, lData[lid][lPosX], lData[lid][lPosY], lData[lid][lPosZ]))
			{
				if(pData[playerid][pVip] > 0 && lData[lid][lType] == 8)
				{
					ShowPlayerDialog(playerid, DIALOG_LOCKERVIP, DIALOG_STYLE_LIST, "VIP Locker", "{FFFFFF}Health\nWeapons\nClothing\nVip Toys", "Select", "Close");
				}
				else if(pData[playerid][pFaction] == 1 && pData[playerid][pFaction] == lData[lid][lType])
				{
					ShowPlayerDialog(playerid, DIALOG_LOCKERSAPD, DIALOG_STYLE_LIST, "{004BFF}San Andreas Police Departement Locker", "{FFFFFF}On/Off Duty\nRefill Health & Armour\nUniform\nWeapon", "Select", "Close");
				}
				else if(pData[playerid][pFaction] == 2 && pData[playerid][pFaction] == lData[lid][lType])
				{
					ShowPlayerDialog(playerid, DIALOG_LOCKERSAGS, DIALOG_STYLE_LIST, "SAGS Lockers", "{FFFFFF}On/Off Duty\nHealth\nArmour\nWeapons\nUniform", "Select", "Close");
				}
				else if(pData[playerid][pFaction] == 3 && pData[playerid][pFaction] == lData[lid][lType])
				{
					ShowPlayerDialog(playerid, DIALOG_LOCKERSAMD, DIALOG_STYLE_LIST, "{FF9EAA}Fire Locker", "On/Off Duty\nHealth\nChange Uniform", "Select", "Close");
				}
				else if(pData[playerid][pFaction] == 4 && pData[playerid][pFaction] == lData[lid][lType])
				{
					ShowPlayerDialog(playerid, DIALOG_LOCKERSANEW, DIALOG_STYLE_LIST, "SANA Lockers", "{FFFFFF}On/Off Duty\nHealth\nArmour\nWeapons\nUniform", "Select", "Close");
				}
				else if(pData[playerid][pFaction] == 5 && pData[playerid][pFaction] == lData[lid][lType])
				{
					Dialog_Show(playerid, DIALOG_LOCKERLOUNGE, DIALOG_STYLE_LIST, "{FF5000}Lounge Locker", "{FFFFFF}On/Off Duty\nUniform", "Select", "Close");
				}
				else if(pData[playerid][pFaction] == 6 && pData[playerid][pFaction] == lData[lid][lType])
				{
					Dialog_Show(playerid, DIALOG_LOCKERMAXIM, DIALOG_STYLE_LIST, "MAXIM Lockers", "{FFFFFF}On/Off Duty\nUniform", "Select", "Close");
				}
				else if(pData[playerid][pFaction] == 7 && pData[playerid][pFaction] == lData[lid][lType])
				{
					Dialog_Show(playerid, DIALOG_LOCKERSMEKANIK, DIALOG_STYLE_LIST, "{DB881A}Mechanic Locker", "{FFFFFF}On/Off Duty\nUniform", "Select", "Close");
				}								
				else return Error(playerid, "You Are Not In This Faction Type");
			}
		}
		return 1;
    }
    return 1;
}    	

stock SetFactionSkin(playerid, model)
{
	SetPlayerSkin(playerid, model);
	pData[playerid][pFacSkin] = model;
}


Dialog:DIALOG_LOCKERLOUNGE(playerid, response, listitem, inputtext[])//
{
	if(response)
	{
		switch (listitem) 
		{
			case 0: 
			{
				if(pData[playerid][pOnDuty] == 1)
				{
					pData[playerid][pOnDuty] = 0;
					SetPlayerColor(playerid, COLOR_WHITE);
					SetPlayerSkin(playerid, pData[playerid][pSkin]);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s Put Uniform And Lounge Equipment Back In The Locker.", ReturnName(playerid));
					KillTimer(DutyTimer);
				}
				else
				{
					pData[playerid][pOnDuty] = 1;
					SetFactionColor(playerid);
					if(pData[playerid][pGender] == 1)
					{
						SetPlayerSkin(playerid, 209);
						pData[playerid][pFacSkin] = 209;
					}
					else
					{
						SetPlayerSkin(playerid, 205);
						pData[playerid][pFacSkin] = 205;
					}
					DutyTimer = SetTimerEx("DutyHour", 1000, true, "i", playerid);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s Take The Lounge Uniform From The Locker And Put Them On.", ReturnName(playerid));
				}
			}
			case 1:
			{
				if(pData[playerid][pOnDuty] <= 0)
					return Error(playerid, "You Have To Be On Duty To Pick Up The Uniform");
				
                switch (pData[playerid][pGender])
                {
                    case 1: ShowPlayerSelectionMenu(playerid, MODEL_SELECTION_LOUNGEMALE, "Lounge Uniform:", loungemale, sizeof(loungemale));
                    case 2: ShowPlayerSelectionMenu(playerid, MODEL_SELECTION_LOUNGEFEMALE, "Lounge Uniform:", loungefemale, sizeof(loungefemale));
                }
        	}
		}
	}
	return 1;
}	

Dialog:DIALOG_LOCKERSMEKANIK(playerid, response, listitem, inputtext[])//
{
	if(response)
	{
		switch (listitem) 
		{
			case 0: 
			{
				if(pData[playerid][pOnDuty] == 1)
				{
					pData[playerid][pOnDuty] = 0;
					SetPlayerColor(playerid, COLOR_WHITE);
					SetPlayerSkin(playerid, pData[playerid][pSkin]);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s Put Uniform And Mechanic Equipment Back In The Locker.", ReturnName(playerid));
					KillTimer(DutyTimer);
				}
				else
				{
					pData[playerid][pOnDuty] = 1;
					SetFactionColor(playerid);
					if(pData[playerid][pGender] == 1)
					{
						SetPlayerSkin(playerid, 121);
						pData[playerid][pFacSkin] = 121;
					}
					else
					{
						SetPlayerSkin(playerid, 69);
						pData[playerid][pFacSkin] = 69;
					}
					DutyTimer = SetTimerEx("DutyHour", 1000, true, "i", playerid);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s Take The Mechanic Uniform From The Locker And Put Them On.", ReturnName(playerid));
				}
			}
			case 1:
			{
				if(pData[playerid][pOnDuty] <= 0)
					return Error(playerid, "You Have To Be On Duty To Pick Up The Uniform");
				
                switch (pData[playerid][pGender])
                {
                    case 1: ShowPlayerSelectionMenu(playerid, MODEL_SELECTION_MECHANICMALE, "Mechanic Uniform:", MekanikMale, sizeof(MekanikMale));
                    case 2: ShowPlayerSelectionMenu(playerid, MODEL_SELECTION_MECHANICFEMALE, "Mechanic Uniform:", MekanikFemale, sizeof(MekanikFemale));
                }
            }
		}
	}
	return 1;
}	