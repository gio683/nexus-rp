#include <YSI_Coding\y_hooks>
#define MAX_SVPOINT 50

enum E_SVPOINT
{
	svType,
	Float:svPosX,
	Float:svPosY,
	Float:svPosZ,
	Float:svPosA,
	svVw,
	svInt,
	//Temp
	STREAMER_TAG_OBJECT:svPickup,
	Text3D:svLabel
}

new svData[MAX_SVPOINT][E_SVPOINT],
Iterator:SVPoint<MAX_SVPOINT>;

Svpoint_Save(svid)
{
	new cQuery[1024];
	format(cQuery, sizeof(cQuery), "UPDATE faction_vehpoint SET type = '%d', posx = '%f', posy = '%f', posz = '%f', posa = '%f', world = '%d', interior = '%d' WHERE id = '%d'",
	svData[svid][svType],
	svData[svid][svPosX],
	svData[svid][svPosY],
	svData[svid][svPosZ],
	svData[svid][svPosA],
	svData[svid][svVw],
	svData[svid][svInt],
	svid
	);
	return mysql_tquery(g_SQL, cQuery);
}

Svpoint_Refresh(svid)
{
	if(svid != -1)
	{
		if(IsValidDynamicObject(svData[svid][svPickup]))
			DestroyDynamicObject(svData[svid][svPickup]);

		if(IsValidDynamic3DTextLabel(svData[svid][svLabel]))
			DestroyDynamic3DTextLabel(svData[svid][svLabel]);

		svData[svid][svPickup] = CreateDynamicObject(1316, svData[svid][svPosX], svData[svid][svPosY], svData[svid][svPosZ] - 0.4, 0.000000, 0.000000, 0.000000, svData[svid][svVw], svData[svid][svInt], -1, 50.00, 50.00); 		
		new tstr[128];
		format(tstr, sizeof(tstr), "%sTekan "LG_E"'ALT' %sFaction Garage", WHITE_E, WHITE_E);
		svData[svid][svLabel] = CreateDynamic3DTextLabel(tstr, COLOR_WHITE, svData[svid][svPosX], svData[svid][svPosY], svData[svid][svPosZ] + 0.2, 5.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, svData[svid][svVw], svData[svid][svInt]);
	}
	return 1;
}


function LoadSvpoint(playerid)
{
	static svid;

	new rows = cache_num_rows();
	if(rows)
	{
		for(new i = 0; i < rows; i++)
		{
			cache_get_value_name_int(i, "id", svid);
			cache_get_value_name_int(i, "type", svData[svid][svType]);
			cache_get_value_name_float(i, "posx", svData[svid][svPosX]);
			cache_get_value_name_float(i, "posy", svData[svid][svPosY]);
			cache_get_value_name_float(i, "posz", svData[svid][svPosZ]);
			cache_get_value_name_float(i, "posa", svData[svid][svPosA]);
			cache_get_value_name_int(i, "world", svData[svid][svVw]);
			cache_get_value_name_int(i, "interior", svData[svid][svInt]);

			Svpoint_Refresh(svid);
			Iter_Add(SVPoint, svid);
		}
		printf("[Dynamic Faction Vehicle] Jumlah total garasi faction yang dimuat %d.", rows);
	}
}

CMD:addsvpoint(playerid, params[])
{
    if(pData[playerid][pAdmin] < 9)
        return PermissionError(playerid);

	new svid = Iter_Free(SVPoint), type;
	if(sscanf(params, "d", type))
	{
		Usage(playerid, "/addsvpoint [entity] (1.Police, 2.Pemerintah, 3.Medis, 4.Reporter 5.Pedagang 6.Ojek 7.Mekanik)");
		return 1;
	}
	if(type <= 0 || type >= 7)
		return ErrorMsg(playerid, "Type only 1-7");

	if(svid >= MAX_SVPOINT)
		return ErrorMsg(playerid, "Jumlah svpoint dikota sudah terlalu penuh!");

	new Float:x, Float:y, Float:z, Float:a;
	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, a);

	svData[svid][svType] = type;

	svData[svid][svPosX] = x;
	svData[svid][svPosY] = y;
	svData[svid][svPosZ] = z;
	svData[svid][svPosA] = a;

	svData[svid][svVw] = GetPlayerVirtualWorld(playerid);
	svData[svid][svInt] = GetPlayerInterior(playerid);

	Svpoint_Refresh(svid);
	Iter_Add(SVPoint, svid);

	new query[512];
	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO faction_vehpoint SET id = '%d', type = '%d'", svid, svData[svid][svType]);
	mysql_tquery(g_SQL, query, "OnSvpointCreated", "d", svid);

    SendStaffMessage(COLOR_RED, sprintf("Staff %s has created faction spawnveh point id : %d", pData[playerid][pAdminname], svid));
	return 1;
}

CMD:factioninfo(playerid, params[])
{
	if(pData[playerid][pAdmin] < 5)
	    return InfoMsg(playerid, "Anda tidak berwenang untuk menggunakan perintah ini.");
	
    // SHOW GARKOT INFO
    for(new idx = 0; idx < MAX_SVPOINT; idx++)
    {
	    if(IsPlayerInRangeOfPoint(playerid, 3.0, svData[idx][svPosX], svData[idx][svPosY], svData[idx][svPosZ]))
	    {	
			InfoMsg(playerid, "Garasi Faction ID: %d", idx);
	        return 1;
	    }
	}
	return 1;
}

function OnSvpointCreated(svid)
{
	Svpoint_Save(svid);
	return 1;
}

CMD:deletesvpoint(playerid, params[])
{
    if(pData[playerid][pAdmin] < 5)
        return PermissionError(playerid);

	new svid;
	if(sscanf(params, "d", svid))
		return InfoMsg(playerid, "/deletesvpoint [svid]");

	if(!Iter_Contains(SVPoint, svid))
		return ErrorMsg(playerid, "Invalid spawn vehicle point ID!");

	if(IsValidDynamicObject(svData[svid][svPickup]))
		DestroyDynamicObject(svData[svid][svPickup]);

	if(IsValidDynamic3DTextLabel(svData[svid][svLabel]))
		DestroyDynamic3DTextLabel(svData[svid][svLabel]);

	svData[svid][svPosX] = 0.0;
	svData[svid][svPosY] = 0.0;
	svData[svid][svPosZ] = 0.0;
	svData[svid][svPosA] = 0.0;

	Iter_Remove(SVPoint, svid);

	new query[512];
	mysql_format(g_SQL, query, sizeof(query), "DELETE FROM faction_vehpoint WHERE id = '%d'", svid);
	mysql_tquery(g_SQL, query);

    SendStaffMessage(COLOR_RED, "Staff %s has deleted faction spawnveh point id : %d", pData[playerid][pAdminname], svid);
	return 1;
}

CMD:gotosvpoint(playerid, params[])
{
    if(pData[playerid][pAdmin] < 3)
        return PermissionError(playerid);

    new svid;
    if(sscanf(params, "d", svid))
        return InfoMsg(playerid, "/gotosvpoint [svid]");

    if(!Iter_Contains(SVPoint, svid))
        return ErrorMsg(playerid, "Invalid Sv Point ID!");

    SetPlayerPos(playerid, svData[svid][svPosX], svData[svid][svPosY], svData[svid][svPosZ]);
    SetPlayerVirtualWorld(playerid, svData[svid][svVw]);
    SetPlayerInterior(playerid, svData[svid][svInt]);

    Info(playerid, "Kamu telah diteleport menuju Sv Point ID: %d", svid);
    return 1;
}

Svpoint_Listmenu(playerid, svid)
{
	if(svid <= -1)
        return 0;

    static
    	str[1512];

   	switch(svData[svid][svType])
    {
    	case 1: //SAPD
    	{
    		format(str, sizeof(str), "{FFFF00}Name Model Vehicles{FFFF00}\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s",
				GetVehicleModelName(596),
    			GetVehicleModelName(597),
				GetVehicleModelName(523),
    			GetVehicleModelName(599),
    			GetVehicleModelName(601),
    			GetVehicleModelName(427),
    			GetVehicleModelName(528),
    			GetVehicleModelName(451),
    			GetVehicleModelName(560),
				GetVehicleModelName(525),
				GetVehicleModelName(468),
				GetVehicleModelName(521),
				GetVehicleModelName(522),
				GetVehicleModelName(497)
    			);
    		ShowPlayerDialog(playerid, SVPOINT_SAPD, DIALOG_STYLE_TABLIST_HEADERS, "{7fffd4}Nexus{FFFFFF} - {004BFF}Unit SAPD{004BFF}", str, "Select", "Close");
    	}
    	case 2: //SAGS
    	{
    		format(str, sizeof(str), "Model\n%s\n%s\n%s\n%s\n%s\n%s",
    			GetVehicleModelName(405),
    			GetVehicleModelName(409),
    			GetVehicleModelName(411),
    			GetVehicleModelName(521),
    			GetVehicleModelName(437),
    			GetVehicleModelName(487)
    			);
    		ShowPlayerDialog(playerid, SVPOINT_SAGS, DIALOG_STYLE_TABLIST_HEADERS, "Nexus Kendaraan Pemerintah", str, "Select", "Close");
	    }
	    case 3: //SAMD
	    {
	    	format(str, sizeof(str), "{FFFF00}Name Model Vehicles{FFFF00}\n%s\n%s\n%s\n%s\n%s\n%s\n%s",
	    		GetVehicleModelName(407),
    			GetVehicleModelName(544),
    			GetVehicleModelName(416),
    			GetVehicleModelName(442),
    			GetVehicleModelName(426),
    			GetVehicleModelName(586),
    			GetVehicleModelName(563)
    			);
	    	ShowPlayerDialog(playerid, SVPOINT_SAMD, DIALOG_STYLE_TABLIST_HEADERS, "{7fffd4}Nexus{FFFFFF} - {FFB6C1}Unit SAFD{FFB6C1}", str, "Select", "Close");
	    }
	    case 4: //SANEW
	    {
	    	format(str, sizeof(str), "Model\n%s\n%s\n%s\n%s\n%s\n%s",
    			GetVehicleModelName(582),
    			GetVehicleModelName(418),
    			GetVehicleModelName(413),
    			GetVehicleModelName(405),
    			GetVehicleModelName(461),
    			GetVehicleModelName(488)
    			);
	    	ShowPlayerDialog(playerid, SVPOINT_SANEWS, DIALOG_STYLE_TABLIST_HEADERS, "Nexus Kendaraan Berita", str, "Select", "Close");
	    }
	    case 5: //PEDAGANG
	    {
	    	format(str, sizeof(str), "{FFFF00}Name Model Vehicles{FFFF00}\n%s\n%s",
    			GetVehicleModelName(588),
    			GetVehicleModelName(423)
    			);
	    	ShowPlayerDialog(playerid, SVPOINT_SACF, DIALOG_STYLE_TABLIST_HEADERS, "{7fffd4}{FFFFFF} - {FF5000}}Unit Lounge{FF5000}", str, "Select", "Close");
	    }
		case 6: //GOJEK
	    {
	    	format(str, sizeof(str), "{FFFF00}Name Model Vehicles{FFFF00}\n%s\n%s\n%s",
    			GetVehicleModelName(438),
    			GetVehicleModelName(420),
				GetVehicleModelName(579)
    			);
	    	ShowPlayerDialog(playerid, SVPOINT_GOJEK, DIALOG_STYLE_TABLIST_HEADERS, "Nexus Kendaraan Maxim", str, "Select", "Close");
	    }
		case 7: //MEKANIK
	    {
	    	format(str, sizeof(str), "{FFFF00}Name Model Vehicles{FFFF00}\n%s\n%s",
    			GetVehicleModelName(525),
    			GetVehicleModelName(468)
    			);
	    	ShowPlayerDialog(playerid, SVPOINT_BENGKEL, DIALOG_STYLE_TABLIST_HEADERS, "{7fffd4}Nexus{FFFFFF} - {DB881A}Unit Mechanic{DB881A}", str, "Select", "Close");
	    }
    }
	return 1;
}

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
	if(PRESSED(KEY_WALK) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{
		foreach(new id : SVPoint)
		{
			if(IsPlayerInRangeOfPoint(playerid, 5.5, svData[id][svPosX], svData[id][svPosY], svData[id][svPosZ]))
			{
				return callcmd::fspawnveh(playerid, "");
			}	
		}
	}	
	if(PRESSED(KEY_CROUCH) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		foreach(new id : SVPoint)
		{
			if(IsPlayerInRangeOfPoint(playerid, 5.5, svData[id][svPosX], svData[id][svPosY], svData[id][svPosZ]))
			{
				callcmd::fdespawnveh(playerid, "");	
			}	
		}
	}		
	return 1;
}


IsSAPDCar(carid)
{
    for(new i = 0; i < MAX_FACTIONVEH; i++)
    {
        if(Iter_Contains(FactionVeh, i))
        {
            if(carid == FactionVehicle[i][fvVeh])
            {
                if(FactionVehicle[i][fvFaction] == 1)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}

IsSAGSCar(carid)
{
    for(new i = 0; i < MAX_FACTIONVEH; i++)
    {
        if(Iter_Contains(FactionVeh, i))
        {
            if(carid == FactionVehicle[i][fvVeh])
            {
                if(FactionVehicle[i][fvFaction] == 2)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}

IsSAMDCar(carid)
{
    for(new i = 0; i < MAX_FACTIONVEH; i++)
    {
        if(Iter_Contains(FactionVeh, i))
        {
            if(carid == FactionVehicle[i][fvVeh])
            {
                if(FactionVehicle[i][fvFaction] == 3)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}

function VehicleDespawned(i)
{
	SetVehicleZAngle(FactionVehicle[i][fvVeh], FactionVehicle[i][fvPosA]);
	SetVehiclePos(FactionVehicle[i][fvVeh], FactionVehicle[i][fvPosX], FactionVehicle[i][fvPosY], FactionVehicle[i][fvPosZ]);
	SetVehicleVirtualWorld(FactionVehicle[i][fvVeh], 0);
	return 1;
}

IsSANACar(carid)
{
    for(new i = 0; i < MAX_FACTIONVEH; i++)
    {
        if(Iter_Contains(FactionVeh, i))
        {
            if(carid == FactionVehicle[i][fvVeh])
            {
                if(FactionVehicle[i][fvFaction] == 4)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}
IsOjekCar(carid)
{
    for(new i = 0; i < MAX_FACTIONVEH; i++)
    {
        if(Iter_Contains(FactionVeh, i))
        {
            if(carid == FactionVehicle[i][fvVeh])
            {
                if(FactionVehicle[i][fvFaction] == 6)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}
IsPedagangCar(carid)
{
    for(new i = 0; i < MAX_FACTIONVEH; i++)
    {
        if(Iter_Contains(FactionVeh, i))
        {
            if(carid == FactionVehicle[i][fvVeh])
            {
                if(FactionVehicle[i][fvFaction] == 5)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}
IsBengkelCar(carid)
{
    for(new i = 0; i < MAX_FACTIONVEH; i++)
    {
        if(Iter_Contains(FactionVeh, i))
        {
            if(carid == FactionVehicle[i][fvVeh])
            {
                if(FactionVehicle[i][fvFaction] == 7)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}

CMD:fspawnveh(playerid, params[])
{
    foreach(new svid : SVPoint)
    {
        if(Iter_Contains(SVPoint, svid))
        {
            if(IsPlayerInRangeOfPoint(playerid, 3.5, svData[svid][svPosX], svData[svid][svPosY], svData[svid][svPosZ]))
            {
                if(pData[playerid][pFaction] != svData[svid][svType])
                    return ErrorMsg(playerid, "Kamu bukan anggota fraksi ini!");

                pData[playerid][pGetSVPOINTID] = svid;
                Svpoint_Listmenu(playerid, svid);
            }
        }
    }
    return 1;
}

Function:ParkVehicleFaction(fvid, svid)
{
    if(IsValidVehicle(FactionVehicle[fvid][fvVeh]))
        DestroyVehicle(FactionVehicle[fvid][fvVeh]);

    FactionVehicle[fvid][fvVeh] = 0;
    FactionVehicle[fvid][fvFaction] = 0; 
    Iter_Remove(FactionVeh, fvid);

  	new panels, doors, lights, tires;

	if(IsValidDynamicObject(CoreVehicles[fvid][vehSirenObject]))
		DestroyDynamicObject(CoreVehicles[fvid][vehSirenObject]);

    CoreVehicles[fvid][vehSirenObject] = INVALID_STREAMER_ID;

	KillTimer(FlashTime[fvid]);

	GetVehicleDamageStatus(fvid, panels, doors, lights, tires);
    UpdateVehicleDamageStatus(fvid, panels, doors, 0, tires);	
} 


CMD:fdespawnveh(playerid, params[])
{
    new vehicleid = GetPlayerVehicleID(playerid);
    foreach(new svid : SVPoint)
    { 	
        if(IsPlayerInRangeOfPoint(playerid, 5.5, svData[svid][svPosX], svData[svid][svPosY], svData[svid][svPosZ]))
        {
			if(pData[playerid][pFaction] != svData[svid][svType])
			    return ErrorMsg(playerid, "Kamu bukan anggota fraksi ini!"); 
			 
            if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
			    return ErrorMsg(playerid, "Kamu harus mengendarai kendaraan fraksi");  

    	    pData[playerid][pGetSVPOINTID] = svid; 
			
            foreach(new fvid : FactionVeh)
            {
                if(vehicleid == FactionVehicle[fvid][fvVeh])
                {
                    if(FactionVehicle[fvid][fvFaction] != svData[svid][svType]) return ErrorMsg(playerid, "Kendaraan tersebut bukan berasal dari spawn point ini!");
                    InfoMsg(playerid, "Kamu telah memasukan kendaraan %s kedalam garasi", GetVehicleName(FactionVehicle[fvid][fvVeh]));
					SetTimerEx("ParkVehicleFaction", 2000, false, "dd", fvid, svid);
                    return 1;
                }
            }
        }
    }
    return 1;
}