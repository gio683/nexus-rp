stock Garbage_Create(playerid, type)
{
	for (new i = 0; i != MAX_GARBAGE_BINS; i ++) if (!GarbageData[i][garbageExists])
	{
	    switch (type) {
	        case 1: GarbageData[i][garbageModel] = 1236;
	        case 2: GarbageData[i][garbageModel] = 1300;
	    }
	    GarbageData[i][garbageExists] = true;
	    GarbageData[i][garbageCapacity] = 0;

	    GetPlayerPos(playerid, GarbageData[i][garbagePos][0], GarbageData[i][garbagePos][1], GarbageData[i][garbagePos][2]);
	    GetPlayerFacingAngle(playerid, GarbageData[i][garbagePos][3]);

		switch (type) {
		    case 1: {
		    	GarbageData[i][garbagePos][0] = GarbageData[i][garbagePos][0] + (1.8 * floatsin(-GarbageData[i][garbagePos][3], degrees));
			    GarbageData[i][garbagePos][1] = GarbageData[i][garbagePos][1] + (1.8 * floatcos(-GarbageData[i][garbagePos][3], degrees));
			}
			case 2: {
		    	GarbageData[i][garbagePos][0] = GarbageData[i][garbagePos][0] + (1.0 * floatsin(-GarbageData[i][garbagePos][3], degrees));
			    GarbageData[i][garbagePos][1] = GarbageData[i][garbagePos][1] + (1.0 * floatcos(-GarbageData[i][garbagePos][3], degrees));
			}
		}
		GarbageData[i][garbageInterior] = GetPlayerInterior(playerid);
		GarbageData[i][garbageWorld] = GetPlayerVirtualWorld(playerid);

		Garbage_Refresh(i);
		mysql_tquery(g_SQL, "INSERT INTO `garbage` (`garbageCapacity`) VALUES(0)", "OnGarbageCreated", "d", i);
		return i;
	}
	return -1;
}

stock Garbage_Delete(garbageid)
{
	if (garbageid != -1 && GarbageData[garbageid][garbageExists])
	{
	    new
	        string[64];

		format(string, sizeof(string), "DELETE FROM `garbage` WHERE `garbageID` = '%d'", GarbageData[garbageid][garbageID]);
		mysql_tquery(g_SQL, string);

        if (IsValidDynamic3DTextLabel(GarbageData[garbageid][garbageText3D]))
	        DestroyDynamic3DTextLabel(GarbageData[garbageid][garbageText3D]);

		if (IsValidDynamicObject(GarbageData[garbageid][garbageObject]))
		    DestroyDynamicObject(GarbageData[garbageid][garbageObject]);

		GarbageData[garbageid][garbageText3D] = Text3D:INVALID_STREAMER_ID;
	    GarbageData[garbageid][garbageExists] = false;
	    GarbageData[garbageid][garbageCapacity] = 0;
	    GarbageData[garbageid][garbageID] = 0;
	}
	return 1;
}

Garbage_Nearest(playerid)
{
    for (new i = 0; i != MAX_GARBAGE_BINS; i ++) if (GarbageData[i][garbageExists] && IsPlayerInRangeOfPoint(playerid, 3.0, GarbageData[i][garbagePos][0], GarbageData[i][garbagePos][1], GarbageData[i][garbagePos][2]))
	{
		if (GetPlayerInterior(playerid) == GarbageData[i][garbageInterior] && GetPlayerVirtualWorld(playerid) == GarbageData[i][garbageWorld])
			return i;
	}
	return -1;
}

stock Garbage_Refresh(garbageid)
{
	if (garbageid != -1 && GarbageData[garbageid][garbageExists])
	{
	    if (IsValidDynamic3DTextLabel(GarbageData[garbageid][garbageText3D]))
	        DestroyDynamic3DTextLabel(GarbageData[garbageid][garbageText3D]);

		if (IsValidDynamicObject(GarbageData[garbageid][garbageObject]))
		    DestroyDynamicObject(GarbageData[garbageid][garbageObject]);

		new
			string[400];

		format(string, sizeof(string), ""WHITE"[%d, Trash Capacity: "LIGHT_BLUE"%d/100"WHITE"]\n\n"LIGHT_GREEN"[ALT]"WHITE" Memungut Sampah.", garbageid, GarbageData[garbageid][garbageCapacity]);

		GarbageData[garbageid][garbageText3D] = CreateDynamic3DTextLabel(string, COLOR_CLIENT, GarbageData[garbageid][garbagePos][0], GarbageData[garbageid][garbagePos][1], GarbageData[garbageid][garbagePos][2] + 1.0, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, GarbageData[garbageid][garbageWorld], GarbageData[garbageid][garbageInterior]);
		GarbageData[garbageid][garbageObject] = CreateDynamicObject(GarbageData[garbageid][garbageModel], GarbageData[garbageid][garbagePos][0], GarbageData[garbageid][garbagePos][1], (GarbageData[garbageid][garbageModel] == 1236) ? (GarbageData[garbageid][garbagePos][2] - 0.4) : (GarbageData[garbageid][garbagePos][2] - 0.6), 0.0, 0.0, GarbageData[garbageid][garbagePos][3], GarbageData[garbageid][garbageWorld], GarbageData[garbageid][garbageInterior]);
	}
	return 1;
}

stock Garbage_Save(garbageid)
{
	new
	    query[300];

	format(query, sizeof(query), "UPDATE `garbage` SET `garbageModel` = '%d', `garbageCapacity` = '%d', `garbageX` = '%.4f', `garbageY` = '%.4f', `garbageZ` = '%.4f', `garbageA` = '%.4f', `garbageInterior` = '%d', `garbageWorld` = '%d' WHERE `garbageID` = '%d'",
        GarbageData[garbageid][garbageModel],
        GarbageData[garbageid][garbageCapacity],
        GarbageData[garbageid][garbagePos][0],
        GarbageData[garbageid][garbagePos][1],
        GarbageData[garbageid][garbagePos][2],
        GarbageData[garbageid][garbagePos][3],
        GarbageData[garbageid][garbageInterior],
        GarbageData[garbageid][garbageWorld],
        GarbageData[garbageid][garbageID]
	);
	return mysql_tquery(g_SQL, query);
}

GetClosestGarbage(playerid)
{
	new
	    Float:fDistance[2] = {99999.0, 0.0},
	    iIndex = -1
	;
	for (new i = 0; i < MAX_GARBAGE_BINS; i ++) if (GarbageData[i][garbageExists] && GarbageData[i][garbageCapacity] > 0 && GetPlayerInterior(playerid) == GarbageData[i][garbageInterior] && GetPlayerVirtualWorld(playerid) == GarbageData[i][garbageWorld])
	{
		fDistance[1] = GetPlayerDistanceFromPoint(playerid, GarbageData[i][garbagePos][0], GarbageData[i][garbagePos][1], GarbageData[i][garbagePos][2]);

		if (fDistance[1] < fDistance[0])
		{
		    fDistance[0] = fDistance[1];
		    iIndex = i;
		}
	}
	return iIndex;
}

Function:Garbage_Load()
{
   	new rows = cache_num_rows();
	if(rows)
	{
	    forex(i, rows)
	    {
            GarbageData[i][garbageExists] = true;
            cache_get_value_name_int(i, "garbageID", GarbageData[i][garbageID]);
            cache_get_value_name_int(i, "garbageModel", GarbageData[i][garbageModel]);
            cache_get_value_name_int(i, "garbageCapacity", GarbageData[i][garbageCapacity]);
            cache_get_value_float(i, "garbageX", GarbageData[i][garbagePos][0]);
            cache_get_value_float(i, "garbageY", GarbageData[i][garbagePos][1]);
            cache_get_value_float(i, "garbageZ", GarbageData[i][garbagePos][2]);
            cache_get_value_float(i, "garbageA", GarbageData[i][garbagePos][3]);
            cache_get_value_name_int(i, "garbageInterior", GarbageData[i][garbageInterior]);
            cache_get_value_name_int(i, "garbageWorld", GarbageData[i][garbageWorld]);
            Garbage_Refresh(i);
            printf("[Dynamic Trash] %d Loaded", i);
        }
	}
	return 1;
}

Function:OnGarbageCreated(garbageid)
{
	if (garbageid == -1 || !GarbageData[garbageid][garbageExists])
	    return 0;

	GarbageData[garbageid][garbageID] = cache_insert_id();
	Garbage_Save(garbageid);

	return 1;
}

CMD:creategarbage(playerid, params[], help)
{
	static
	    id = -1,
		type;

    if (CheckAdmin(playerid, 8))
	    return ErrorMsg(playerid, "Kamu tidak memiliki izin untuk menggunakan perintah ini.");

	if (sscanf(params, "d", type))
	{
	    Usage(playerid, "/creategarbage [type] "WHITE" 1: Dumpster | 2: Sampah Can");
		return 1;
	}
	if (type < 1 || type > 2)
	    return ErrorMsg(playerid, "The specified type can't be below 1 or above 2.");

	id = Garbage_Create(playerid, type);

	if (id == -1)
	    return ErrorMsg(playerid, "The server has reached the limit for garbage bins.");

	SuccesMsg(playerid, "You have ~y~successfully~w~ created garbage bin ID: %d.", id);
	return 1;
}

CMD:deletegarbage(playerid, params[], help)
{
	static id = 0;

    if (CheckAdmin(playerid, 8))
	    return ErrorMsg(playerid, "Kamu tidak memiliki izin untuk menggunakan perintah ini.");

	if (sscanf(params, "d", id))
	    return Usage(playerid, "/destroygarbage [garbage id]");

	if ((id < 0 || id >= MAX_GARBAGE_BINS) || !GarbageData[id][garbageExists])
	    return ErrorMsg(playerid, "You have specified an invalid garbage ID.");

	Garbage_Delete(id);
	SuccesMsg(playerid, "You have ~y~successfully~w~ destroyed garbage bin ID: %d.", id);
	return 1;
}

Function:GarbageSampah(playerid, value)
{
	new id = Garbage_Nearest(playerid);
	if(GarbageData[id][garbageCapacity] < 2)
	{
		InfoMsg(playerid, "Tempat sampah kosong");
	}
	else
	{
        Inventory_Add(playerid, "Botol Bekas", 1486, RandomEx(1, 2));
        Inventory_Add(playerid, "Plastic", 1264, 1);

        if(id != -1)
        {
            GarbageData[id][garbageCapacity] -= 2;

            if(GarbageData[id][garbageCapacity] == -1)
            {
                GarbageData[id][garbageCapacity] = 0;
            }
            Garbage_Save(id);

            if(IsValidDynamic3DTextLabel(GarbageData[id][garbageText3D]))
            {
                UpdateDynamic3DTextLabelText(GarbageData[id][garbageText3D], COLOR_CLIENT, sprintf(""WHITE"[%d, Trash Capacity: "LIGHT_BLUE"%d/100"WHITE"]\n\n"LIGHT_GREEN"[ALT]"WHITE" Memungut Sampah.", id, GarbageData[id][garbageCapacity]));
            }
        }
	}
    return 1;
}