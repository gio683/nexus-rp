#include <YSI_Coding\y_hooks>

Function:Rent_Load()
{
	new rows = cache_num_rows(), id;
 	if(rows)
  	{
		for(new i; i < rows; i++)
		{
            cache_get_value_name_int(i, "rID", id);
		    cache_get_value_name_float(i, "rX", rentData[id][rX]);
		    cache_get_value_name_float(i, "rY", rentData[id][rY]);
		    cache_get_value_name_float(i, "rZ", rentData[id][rZ]);
		    
		    cache_get_value_name_float(i, "rRX", rentData[id][rRX]);
		    cache_get_value_name_float(i, "rRY", rentData[id][rRY]);
		    cache_get_value_name_float(i, "rRZ", rentData[id][rRZ]);
            cache_get_value_name_float(i, "rRA", rentData[id][rRA]);
            cache_get_value_name_int(i, "rType", rentData[id][rType]);	

			Iter_Add(Rents, id);
			Rent_Refresh(id);
		}
	}
	printf("[Dynamic Rental] %d Loaded.", rows);
	return 1;
}

stock Rent_Save(id)
{
	new
	    query[512];

	format(query, sizeof(query), "UPDATE `rentplayer` SET `rX` = '%f', `rY` = '%f', `rZ` = '%f', `rRX` = '%f', `rRY` = '%f', `rRZ` = '%f', `rRA` = '%f', `rType` = '%d' WHERE `rID` = '%d'",
		rentData[id][rX],
        rentData[id][rY],
        rentData[id][rZ],
        rentData[id][rRX],
        rentData[id][rRY],
        rentData[id][rRZ],
        rentData[id][rRA],
        rentData[id][rType],
        id
	);
	return mysql_tquery(g_SQL, query);
}

stock Rent_Refresh(id)
{
	if(id != -1)
	{
        if(IsValidDynamicObject(rentData[id][rPickup]))
            DestroyDynamicObject(rentData[id][rPickup]);

		rentData[id][rPickup] = CreateDynamicObject(19329, rentData[id][rX], rentData[id][rY], rentData[id][rZ] - 0.4, 0.000000, 0.000000, 0.000000, -1, 0, -1, 50.00, 50.00); 
		SetDynamicObjectMaterialText(rentData[id][rPickup], 0, "Tekan [ALT] Rental Garage", 130, "Arial", 36, 1, 0xFFFFFFFF, 0x00000000, 1);

	}
}

function RentCreate(id)
{
	Rent_Save(id);
	Rent_Refresh(id);
	return 1;
}

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
	if(PRESSED(KEY_WALK) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{
		foreach(new id : Rents)
		{
			if(IsPlayerInRangeOfPoint(playerid, 3.5, rentData[id][rX], rentData[id][rY], rentData[id][rZ]))
			{
				return callcmd::rentveh(playerid, "");
			}	
		}
	}	
	if(PRESSED(KEY_CROUCH) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		foreach(new id : Rents)
		{
			if(IsPlayerInRangeOfPoint(playerid, 3.5, rentData[id][rX], rentData[id][rY], rentData[id][rZ]))
			{
				callcmd::unrentveh(playerid, "");	
			}	
		}
	}		
	return 1;
}
