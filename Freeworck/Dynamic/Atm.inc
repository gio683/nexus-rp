#include <YSI_Coding\y_hooks>
#define MAX_ATM 50

enum    E_ATM
{
	// loaded from db
	Float: atmX,
	Float: atmY,
	Float: atmZ,
	Float: atmRX,
	Float: atmRY,
	Float: atmRZ,
	atmInt,
	atmWorld,
	AtmStatus,
	// temp
	atmObjID,
	Text3D: atmLabel,
	STREAMER_TAG_AREA:atmArea
}

new AtmData[MAX_ATM][E_ATM],
	Iterator:ATMS<MAX_ATM>;
	
GetClosestATM(playerid, Float: range = 3.0)
{
	new id = -1, Float: dist = range, Float: tempdist;
	foreach(new i : ATMS)
	{
	    tempdist = GetPlayerDistanceFromPoint(playerid, AtmData[i][atmX], AtmData[i][atmY], AtmData[i][atmZ]);

	    if(tempdist > range) continue;
		if(tempdist <= dist && GetPlayerInterior(playerid) == AtmData[i][atmInt] && GetPlayerVirtualWorld(playerid) == AtmData[i][atmWorld])
		{
			dist = tempdist;
			id = i;
		}
	}
	return id;
}

function LoadATM()
{
	new rows;
	cache_get_row_count(rows);
	if(rows)
  	{
 		new id, i = 0;
		while(i < rows)
		{
		    cache_get_value_name_int(i, "id", id);
			cache_get_value_name_float(i, "posx", AtmData[id][atmX]);
			cache_get_value_name_float(i, "posy", AtmData[id][atmY]);
			cache_get_value_name_float(i, "posz", AtmData[id][atmZ]);
			cache_get_value_name_float(i, "posrx", AtmData[id][atmRX]);
			cache_get_value_name_float(i, "posry", AtmData[id][atmRY]);
			cache_get_value_name_float(i, "posrz", AtmData[id][atmRZ]);
			cache_get_value_name_int(i, "interior", AtmData[id][atmInt]);
			cache_get_value_name_int(i, "world", AtmData[id][atmWorld]);
			cache_get_value_name_int(i, "status", AtmData[id][AtmStatus]);
			AtmData[id][atmObjID] = CreateDynamicObject(11688, AtmData[id][atmX], AtmData[id][atmY], AtmData[id][atmZ], AtmData[id][atmRX], AtmData[id][atmRY], AtmData[id][atmRZ], AtmData[id][atmWorld], AtmData[id][atmInt], -1, 50.0, 50.0);
		    SetDynamicObjectMaterial(AtmData[id][atmObjID], 0, 7650, "vgnusedcar", "lightgreen2_32", 0x00000000);
		    SetDynamicObjectMaterial(AtmData[id][atmObjID], 1, 7650, "vgnusedcar", "lightgreen2_32", 0x00000000);
		    SetDynamicObjectMaterial(AtmData[id][atmObjID], 3, 6060, "shops2_law", "atmflat", 0x00000000);
			AtmData[id][atmArea] = CreateDynamicCircle(AtmData[id][atmX], AtmData[id][atmY], 2.0, AtmData[id][atmWorld], AtmData[id][atmInt], -1);

			Iter_Add(ATMS, id);
	    	i++;
		}
		printf("[Dynamic ATM] %d Loaded", i);
	}
}

Atm_Save(id)
{
	new cQuery[512];
	format(cQuery, sizeof(cQuery), "UPDATE atms SET posx='%f', posy='%f', posz='%f', posrx='%f', posry='%f', posrz='%f', interior='%d', world='%d', status='%d' WHERE id='%d'",
	AtmData[id][atmX],
	AtmData[id][atmY],
	AtmData[id][atmZ],
	AtmData[id][atmRX],
	AtmData[id][atmRY],
	AtmData[id][atmRZ],
	AtmData[id][atmInt],
	AtmData[id][atmWorld],
	AtmData[id][AtmStatus],
	id
	);
	return mysql_tquery(g_SQL, cQuery);
}

Atm_BeingEdited(id)
{
	if(!Iter_Contains(ATMS, id)) return 0;
	foreach(new i : Player) if(AccountData[i][EditingATMID] == id) return 1;
	return 0;
}

CMD:createatm(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 5)
		return PermissionError(playerid);
		
	new id = Iter_Free(ATMS), query[512];
	if(id == -1) return Error(playerid, "Can't add any more ATM.");
 	new Float: x, Float: y, Float: z;
 	GetPlayerPos(playerid, x, y, z);
 	/*GetPlayerFacingAngle(playerid, a);
 	x += (3.0 * floatsin(-a, degrees));
	y += (3.0 * floatcos(-a, degrees));
	z -= 1.0;*/
	
	AtmData[id][atmX] = x;
	AtmData[id][atmY] = y;
	AtmData[id][atmZ] = z;
	AtmData[id][atmRX] = AtmData[id][atmRY] = AtmData[id][atmRZ] = 0.0;
	AtmData[id][atmInt] = GetPlayerInterior(playerid);
	AtmData[id][atmWorld] = GetPlayerVirtualWorld(playerid);
	AtmData[id][AtmStatus] = 0;
	
	AtmData[id][atmObjID] = CreateDynamicObject(11688, AtmData[id][atmX], AtmData[id][atmY], AtmData[id][atmZ], AtmData[id][atmRX], AtmData[id][atmRY], AtmData[id][atmRZ], AtmData[id][atmWorld], AtmData[id][atmInt], -1, 50.0, 50.0);
    SetDynamicObjectMaterial(AtmData[id][atmObjID], 0, 7650, "vgnusedcar", "lightgreen2_32", 0x00000000);
    SetDynamicObjectMaterial(AtmData[id][atmObjID], 1, 7650, "vgnusedcar", "lightgreen2_32", 0x00000000);
    SetDynamicObjectMaterial(AtmData[id][atmObjID], 3, 6060, "shops2_law", "atmflat", 0x00000000);	
	AtmData[id][atmArea] = CreateDynamicCircle(AtmData[id][atmX], AtmData[id][atmY], 2.0, AtmData[id][atmWorld], AtmData[id][atmInt], -1);
	Iter_Add(ATMS, id);
	
	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO atms SET id='%d', posx='%f', posy='%f', posz='%f', posrx='%f', posry='%f', posrz='%f', interior='%d', world='%d'", id, AtmData[id][atmX], AtmData[id][atmY], AtmData[id][atmZ], AtmData[id][atmRX], AtmData[id][atmRY], AtmData[id][atmRZ], GetPlayerInterior(playerid), GetPlayerVirtualWorld(playerid), AtmData[id][AtmStatus]);
	mysql_tquery(g_SQL, query, "OnAtmCreated", "ii", playerid, id);
	return 1;
}

function OnAtmCreated(playerid, id)
{
	Atm_Save(id);
	Servers(playerid, "You has created ATM id: %d.", id);
	return 1;
}

CMD:editatm(playerid, params[])
{
    if(pData[playerid][pAdmin] < 5)
		return PermissionError(playerid);
	
	if(pData[playerid][EditingATMID] != -1) return ErrorMsg(playerid, "You're already editing.");

	new id, type[24], query[512], string[128];
    if(sscanf(params, "ds[24]S()[128]", id, type, string))
    {
        Usage(playerid, "/editatm [id] [name]");
        SendClientMessage(playerid, COLOR_YELLOW, "[NAMES]:{FFFFFF} position, delete, status");
        return 1;
    }
	if(!Iter_Contains(ATMS, id)) return Error(playerid, "Invalid ID.");


	if(!strcmp(type, "position", true))
	{
		if(!IsPlayerInRangeOfPoint(playerid, 30.0, AtmData[id][atmX], AtmData[id][atmY], AtmData[id][atmZ])) return Error(playerid, "You're not near the atm you want to edit.");
		pData[playerid][EditingATMID] = id;
		EditDynamicObject(playerid, AtmData[id][atmObjID]);
	}
	else if(!strcmp(type, "status", true))
	{
		new statusid;
		if(sscanf(string, "d", statusid))
			return Usage(playerid, "/editatm [id] [statusid] (0. Good || 1. Not Good)");

		if(statusid < 0 || statusid > 1)
			return Error(playerid, "status id only 0 or 1");

		AtmData[id][AtmStatus] = statusid;

		Atm_Save(id);

		SendAdminMessage(COLOR_RED, "%s has adjusted atm status ID: %d to %d.", pData[playerid][pAdminname], id, statusid);
	}
	else if(!strcmp(type, "delete", true))
	{
		if(Atm_BeingEdited(id)) return ErrorMsg(playerid, "Can't remove specified atm because its being edited.");
		DestroyDynamicObject(AtmData[id][atmObjID]);
		DestroyDynamic3DTextLabel(AtmData[id][atmLabel]);
		DestroyDynamicArea(AtmData[id][atmArea]);
		
		AtmData[id][atmX] = AtmData[id][atmY] = AtmData[id][atmZ] = AtmData[id][atmRX] = AtmData[id][atmRY] = AtmData[id][atmRZ] = 0.0;
		AtmData[id][atmInt] = AtmData[id][atmWorld] = 0;
		AtmData[id][atmObjID] = -1;
		AtmData[id][atmLabel] = Text3D: -1;
		Iter_Remove(ATMS, id);
		
		mysql_format(g_SQL, query, sizeof(query), "DELETE FROM atms WHERE id=%d", id);
		mysql_tquery(g_SQL, query);
		Servers(playerid, "Menghapus ID Atm %d.", id);
		// new str[150];
		// format(str,sizeof(str),"[Atm]: %s menghapus atm id %d!", GetRPName(playerid), id);
		// LogServer("Admin", str);
	}		
	return 1;
}

CMD:gotoatm(playerid, params[])
{
	new id;
	if(AccountData[playerid][pAdmin] < 3)
        return PermissionError(playerid);
		
	if(sscanf(params, "d", id))
		return Usage(playerid, "/gotoatm [id]");
	if(!Iter_Contains(ATMS, id)) return Error(playerid, "ATM ID tidak ada.");
	
	SetPlayerPosition(playerid, AtmData[id][atmX], AtmData[id][atmY], AtmData[id][atmZ], 2.0);
    SetPlayerInterior(playerid, AtmData[id][atmInt]);
    SetPlayerVirtualWorld(playerid, AtmData[id][atmWorld]);
	Servers(playerid, "Teleport ke ID ATM %d", id);
	return 1;
}

CMD:atmdaysamp(playerid, params[])
{
	if(AccountData[playerid][IsLoggedIn] == false) return Error(playerid, "Kamu harus login!");
	if(AccountData[playerid][pInjured] >= 1) return Error(playerid, "Kamu tidak bisa melakukan ini!");
	new id = -1;
	id = GetClosestATM(playerid);
	
	if(id > -1)
	{
		HideAllHbe(playerid);
		SetTimerEx("ShowAtm", 300, false, "dd", playerid); 
	}
	return 1;
}

Function:ShowAtm(playerid)
{
	for(new i = 0; i < 88; i++)
	{
		PlayerTextDrawShow(playerid, ATMGrand[playerid][i]);
	}
	SelectTextDraw(playerid, COLOR_BLUE); 
    return 1;
}

hook OnPlayerEnterDynArea(playerid, STREAMER_TAG_AREA:areaid)
{
	if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{
		foreach(new id : ATMS)
		{		
			if(IsPlayerInDynamicArea(playerid, AtmData[id][atmArea]))
			{
				if(areaid == AtmData[id][atmArea])
				{
					YDaySamp(playerid, "Membuka ATM", 5);
				}
			}
		}	
	}	
	return 1;
}

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
	if(PRESSED(KEY_WALK) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{
		foreach(new id : ATMS)
		{
	        if(IsPlayerInRangeOfPoint(playerid, 2.0, AtmData[id][atmX], AtmData[id][atmY], AtmData[id][atmZ]))
	        {
	        	if(AccountData[playerid][pBankRek] == 0) return Error(playerid, "Anda Tidak Memiliki Kartu Kredit");
	            callcmd::atmdaysamp(playerid, "");
	        }
	    }    
    }	
	return 1;
}