stock Stone_Create(playerid)
{
	static index;

	if ((index = Iter_Free(Stones)) != -1)
	{
		Iter_Add(Stones, index);

        StoneData[index][stoneModel] = 3930;
	    StoneData[index][stoneExists] = true;
	    StoneData[index][stoneCapacity] = 3;

	    GetPlayerPos(playerid, StoneData[index][stonePos][0], StoneData[index][stonePos][1], StoneData[index][stonePos][2]);
	    GetPlayerFacingAngle(playerid, StoneData[index][stonePos][3]);

		StoneData[index][stoneInterior] = GetPlayerInterior(playerid);
		StoneData[index][stoneWorld] = GetPlayerVirtualWorld(playerid);

		Stone_Refresh(index);
		mysql_tquery(g_SQL, "INSERT INTO `stone` (`stoneCapacity`) VALUES(0)", "OnStoneCreated", "d", index);
		return index;
	}
	return -1;
}

stock Stone_Delete(stoneid)
{
	if (stoneid != -1 && StoneData[stoneid][stoneExists])
	{
	    new
	        string[64];

		format(string, sizeof(string), "DELETE FROM `stone` WHERE `stoneID` = '%d'", StoneData[stoneid][stoneID]);
		mysql_tquery(g_SQL, string);

        if (IsValidDynamic3DTextLabel(StoneData[stoneid][stoneText3D]))
	        DestroyDynamic3DTextLabel(StoneData[stoneid][stoneText3D]);

		if (IsValidDynamicObject(StoneData[stoneid][stoneObject]))
		    DestroyDynamicObject(StoneData[stoneid][stoneObject]);

		Iter_Remove(Stones, stoneid);
		StoneData[stoneid][stoneText3D] = Text3D:INVALID_STREAMER_ID;
	    StoneData[stoneid][stoneExists] = false;
	    StoneData[stoneid][stoneCapacity] = 0;
	    StoneData[stoneid][stoneID] = 0;
	}
	return 1;
}

Stone_Nearest(playerid)
{
    foreach(new i : Stones) if (StoneData[i][stoneExists] && IsPlayerInRangeOfPoint(playerid, 3.0, StoneData[i][stonePos][0], StoneData[i][stonePos][1], StoneData[i][stonePos][2]))
	{
		if (GetPlayerInterior(playerid) == StoneData[i][stoneInterior] && GetPlayerVirtualWorld(playerid) == StoneData[i][stoneWorld])
			return i;
	}
	return -1;
}

stock Stone_Refresh(stoneid)
{
	if (stoneid != -1 && StoneData[stoneid][stoneExists])
	{
	    if (IsValidDynamic3DTextLabel(StoneData[stoneid][stoneText3D]))
	        DestroyDynamic3DTextLabel(StoneData[stoneid][stoneText3D]);

		if (IsValidDynamicObject(StoneData[stoneid][stoneObject]))
		    DestroyDynamicObject(StoneData[stoneid][stoneObject]);

		new string[512];
		format(string,sizeof(string),"{BABABA}Tekan "LG_E" ALT {BABABA}Break Rocks");
		StoneData[stoneid][stoneText3D] = CreateDynamic3DTextLabel(string, COLOR_WHITE, StoneData[stoneid][stonePos][0], StoneData[stoneid][stonePos][1], StoneData[stoneid][stonePos][2], 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, StoneData[stoneid][stoneWorld], StoneData[stoneid][stoneInterior]);
		StoneData[stoneid][stoneObject] = CreateDynamicObject(StoneData[stoneid][stoneModel], StoneData[stoneid][stonePos][0], StoneData[stoneid][stonePos][1], StoneData[stoneid][stonePos][2] - 1.0, 0.000, 5.000, 0.000, StoneData[stoneid][stoneWorld], StoneData[stoneid][stoneInterior]);

		if(IsValidDynamicArea(StoneData[stoneid][stoneArea]))
		{
			Streamer_SetFloatData(STREAMER_TYPE_AREA, StoneData[stoneid][stoneArea], E_STREAMER_X, StoneData[stoneid][stonePos][0]);
			Streamer_SetFloatData(STREAMER_TYPE_AREA, StoneData[stoneid][stoneArea], E_STREAMER_Y, StoneData[stoneid][stonePos][1]);
			Streamer_SetFloatData(STREAMER_TYPE_AREA, StoneData[stoneid][stoneArea], E_STREAMER_MIN_Z, StoneData[stoneid][stonePos][2] - 1.0);
			Streamer_SetFloatData(STREAMER_TYPE_AREA, StoneData[stoneid][stoneArea], E_STREAMER_MAX_Z, StoneData[stoneid][stonePos][2] + 3.0);

			Streamer_SetIntData(STREAMER_TYPE_AREA, StoneData[stoneid][stoneArea], E_STREAMER_INTERIOR_ID, StoneData[stoneid][stoneInterior]);
		}
		else
		{			
			StoneData[stoneid][stoneArea] = CreateDynamicCylinder(StoneData[stoneid][stonePos][0], StoneData[stoneid][stonePos][1], StoneData[stoneid][stonePos][2] - 1.0, StoneData[stoneid][stonePos][2] + 3.0, 1.0, StoneData[stoneid][stoneWorld], StoneData[stoneid][stoneInterior]);

			new streamer_info[2];

			streamer_info[0] = STONE_AREA_INDEX;
			streamer_info[1] = stoneid;
			Streamer_SetArrayData(STREAMER_TYPE_AREA, StoneData[stoneid][stoneArea], E_STREAMER_EXTRA_ID, streamer_info);
		}
	}
	return 1;
}

stock Stone_Save(stoneid)
{
	new
	    query[300];

	format(query, sizeof(query), "UPDATE `stone` SET `stoneModel` = '%d', `stoneCapacity` = '%d', `stoneX` = '%.4f', `stoneY` = '%.4f', `stoneZ` = '%.4f', `stoneA` = '%.4f', `stoneInterior` = '%d', `stoneWorld` = '%d' WHERE `stoneID` = '%d'",
        StoneData[stoneid][stoneModel],
        StoneData[stoneid][stoneCapacity],
        StoneData[stoneid][stonePos][0],
        StoneData[stoneid][stonePos][1],
        StoneData[stoneid][stonePos][2],
        StoneData[stoneid][stonePos][3],
        StoneData[stoneid][stoneInterior],
        StoneData[stoneid][stoneWorld],
        StoneData[stoneid][stoneID]
	);
	return mysql_tquery(g_SQL, query);
}

/*GetClosestStone(playerid)
{
	new
	    Float:fDistance[2] = {99999.0, 0.0},
	    iIndex = -1
	;
	for (new i = 0; i < MAX_STONES_BINS; i ++) if (StoneData[i][stoneExists] && GetPlayerInterior(playerid) == StoneData[i][stoneInterior] && GetPlayerVirtualWorld(playerid) == StoneData[i][stoneWorld])
	{
		fDistance[1] = GetPlayerDistanceFromPoint(playerid, StoneData[i][stonePos][0], StoneData[i][stonePos][1], StoneData[i][stonePos][2]);

		if (fDistance[1] < fDistance[0])
		{
		    fDistance[0] = fDistance[1];
		    iIndex = i;
		}
	}
	return iIndex;
}*/

Function:Stone_Load()
{
   	new rows = cache_num_rows();
	if(rows)
	{
	    forex(i, rows)
	    {
			Iter_Add(Stones, i);
            StoneData[i][stoneExists] = true;
            cache_get_value_name_int(i, "stoneID", StoneData[i][stoneID]);
            cache_get_value_name_int(i, "stoneModel", StoneData[i][stoneModel]);
            cache_get_value_name_int(i, "stoneCapacity", StoneData[i][stoneCapacity]);
            cache_get_value_float(i, "stoneX", StoneData[i][stonePos][0]);
            cache_get_value_float(i, "stoneY", StoneData[i][stonePos][1]);
            cache_get_value_float(i, "stoneZ", StoneData[i][stonePos][2]);
            cache_get_value_float(i, "stoneA", StoneData[i][stonePos][3]);
            cache_get_value_name_int(i, "stoneInterior", StoneData[i][stoneInterior]);
            cache_get_value_name_int(i, "stoneWorld", StoneData[i][stoneWorld]);
            Stone_Refresh(i);
        }
	}
	printf("[Dynamic Stone]: %d loaded.", rows);
	return 1;
}

Function:OnStoneCreated(stoneid)
{
	if (stoneid == -1 || !StoneData[stoneid][stoneExists])
	    return 0;

	StoneData[stoneid][stoneID] = cache_insert_id();
	Stone_Save(stoneid);

	return 1;
}