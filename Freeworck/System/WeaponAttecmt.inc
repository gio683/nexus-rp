
enum weaponSettings
{
    Float:Position[6],
    Bone,
    Hidden
}
new WeaponSettings[MAX_PLAYERS][34][weaponSettings], WeaponTick[MAX_PLAYERS], EditingWeapon[MAX_PLAYERS];

Function:OnWeaponsLoaded(playerid)
{
    new rows, weaponid, index;
   
    cache_get_row_count(rows);
   
    for (new i; i < rows; i++)
    {
        cache_get_value_name_int(i, "WeaponID", weaponid);
        index = weaponid - 22;
       
        cache_get_value_name_float(i, "PosX", WeaponSettings[playerid][index][Position][0]);
        cache_get_value_name_float(i, "PosY", WeaponSettings[playerid][index][Position][1]);
        cache_get_value_name_float(i, "PosZ", WeaponSettings[playerid][index][Position][2]);
       
        cache_get_value_name_float(i, "RotX", WeaponSettings[playerid][index][Position][3]);
        cache_get_value_name_float(i, "RotY", WeaponSettings[playerid][index][Position][4]);
        cache_get_value_name_float(i, "RotZ", WeaponSettings[playerid][index][Position][5]);
       
        cache_get_value_name_int(i, "Bone", WeaponSettings[playerid][index][Bone]);
        cache_get_value_name_int(i, "Hidden", WeaponSettings[playerid][index][Hidden]);
    }
}

IsWeaponWearable(weaponid)
    return (weaponid >= 2 && weaponid <= 31);

IsWeaponHideable(weaponid)
    return (weaponid >= 22 && weaponid <= 24 || weaponid == 28 || weaponid == 32);

GetWeaponObjectSlot(weaponid)
{
    new objectslot;

    switch (weaponid)
    {
        case 2..15: objectslot = 4;
        case 22..24: objectslot = 5;
        case 25..27: objectslot = 6;
        case 28, 29, 32: objectslot = 7;
        case 30, 31: objectslot = 8;
    }
    return objectslot;
}

PlayerHasWeaponAttachment(playerid, weaponid)
{
    new weapon, ammo;

    for (new i; i < 30; i++)
    {
        GetPlayerWeaponData(playerid, i, weapon, ammo);
        if (weapon == weaponid) return 1;
    }
    return 0;
}

GetWeaponModel(weaponid) //Will only return the model of wearable weapons (22-38)
{
    new model;

    switch(weaponid)
    {
        case 2..8: model = 331 + weaponid;
		case 9..15: model = 332 + weaponid;
        case 22..29: model = 324 + weaponid;
        case 30: model = 355;
        case 31: model = 356;
        case 32: model = 372;
    }
    return model;
}

Dialog:DIALOG_EDITBONE(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new weaponid = EditingWeapon[playerid], weaponname[18], string[150];

		GetWeaponName(weaponid, weaponname, sizeof(weaponname));
		WeaponSettings[playerid][weaponid - 2][Bone] = listitem + 1;

		InfoMsg(playerid, sprintf("You have successfully changed bone for %s attachment.", weaponname));
		mysql_format(g_SQL, string, sizeof(string), "INSERT INTO weaponsettings (Owner, WeaponID, Bone) VALUES ('%d', %d, %d) ON DUPLICATE KEY UPDATE Bone = VALUES(Bone)", AccountData[playerid][pID], weaponid, listitem + 1);
		mysql_tquery(g_SQL, string);
	}
	EditingWeapon[playerid] = 0;
    return 1;
}

Dialog:DIALOG_HIDEGUN(playerid, response, listitem, inputtext[])
{
	new weaponid = GetWeapon(playerid), index = weaponid - 2;
	if(response)
	{
		if(!weaponid)
			return ErrorMsg(playerid, "You are not holding any weapon.");

		if (EditingWeapon[playerid] != 0)
			return ErrorMsg(playerid, "You are already editing a weapon attachment");

		if (!IsWeaponWearable(weaponid))
			return ErrorMsg(playerid, "You can't edit this weapon attachment!");

		if(listitem == 0)
		{
			if (WeaponSettings[playerid][weaponid - 2][Hidden])
				return ErrorMsg(playerid, "This weapon is still Hidden! you must unhide this weapon.");

			EditingWeapon[playerid] = weaponid;
			SetPlayerArmedWeapon(playerid, WEAPON_FIST);
			SetPlayerAttachedObject(playerid, GetWeaponObjectSlot(weaponid), GetWeaponModel(weaponid), WeaponSettings[playerid][index][Bone], WeaponSettings[playerid][index][Position][0], WeaponSettings[playerid][index][Position][1], WeaponSettings[playerid][index][Position][2], WeaponSettings[playerid][index][Position][3], WeaponSettings[playerid][index][Position][4], WeaponSettings[playerid][index][Position][5], 1.0, 1.0, 1.0);
			EditAttachedObject(playerid, GetWeaponObjectSlot(weaponid));
		}
		if(listitem == 1)
		{
			Dialog_Show(playerid, DIALOG_EDITBONE, DIALOG_STYLE_LIST, ""YELLOW""SERVER_NAME""WHITE" - Bone", "Spine\nHead\nLeft upper arm\nRight upper arm\nLeft hand\nRight hand\nLeft thigh\nRight thigh\nLeft foot\nRight foot\nRight calf\nLeft calf\nLeft forearm\nRight forearm\nLeft shoulder\nRight shoulder\nNeck\nJaw", "Choose", "Cancel");
			EditingWeapon[playerid] = weaponid;
		}
		if(listitem == 2)
		{
			if (!IsWeaponHideable(weaponid))
				return ErrorMsg(playerid, "You can't hide this weapon!");

			new weaponname[18], string[150];
			GetWeaponName(weaponid, weaponname, sizeof(weaponname));
			if (WeaponSettings[playerid][index][Hidden])
			{
				SendCustomMessage(playerid, "Weapon", "{FFFFFF}You have {00FF00}unhide {FFFFFF}attachment for weapon {FFFF00}%s", weaponname);
				WeaponSettings[playerid][index][Hidden] = false;
			}
			else
			{
				if (IsPlayerAttachedObjectSlotUsed(playerid, GetWeaponObjectSlot(weaponid)))
					RemovePlayerAttachedObject(playerid, GetWeaponObjectSlot(weaponid));

				SendCustomMessage(playerid, "Weapon", "{FFFFFF}You have {FF0000}hide {FFFFFF}attachment for weapon {FFFF00}%s", weaponname);
				WeaponSettings[playerid][index][Hidden] = true;
			}
			mysql_format(g_SQL, string, sizeof(string), "INSERT INTO weaponsettings (Owner, WeaponID, Hidden) VALUES ('%d', %d, %d) ON DUPLICATE KEY UPDATE Hidden = VALUES(Hidden)", AccountData[playerid][pID], weaponid, WeaponSettings[playerid][index][Hidden]);
			mysql_tquery(g_SQL, string);
		}
	}
    return 1;
}

CMD:hidegun(playerid, params[], help)
{
    new weaponid = GetWeapon(playerid);
	if(!weaponid)
		return ErrorMsg(playerid, "You are not holding any weapon.");

	if (EditingWeapon[playerid] != 0)
		return ErrorMsg(playerid, "You are already editing a weapon attachment");

	if (!IsWeaponWearable(weaponid))
		return ErrorMsg(playerid, "You can't edit this weapon attachment!");

	Dialog_Show(playerid, DIALOG_HIDEGUN, DIALOG_STYLE_LIST, ""YELLOW""SERVER_NAME""WHITE" - %s Weapon Attachment", ReturnWeaponName(weaponid), "Edit Attachment Position\nEdit Attachment Bone\nHide Weapon Attachment\nDrop Weapon", "Select", "Close");
    return 1;
}

//Weapon Attach System
CMD:weapon(playerid, params[])
{
	new weaponid = GetPlayerWeaponEx(playerid);
	new ammo = GetPlayerAmmoEx(playerid);
	
	new name[20], give[128];
	if(sscanf(params, "s[20]S()[128]", name, give))
		return Usage(playerid, "/weapon [give/drop/pickup/pos/bone/hide]");

	if(!strcmp(name, "pos", true))
	{
		if (!weaponid)
			return Error(playerid, "You are not holding a weapon.");

		if (!IsWeaponWearable(weaponid))
			return Error(playerid, "This weapon cannot be edited.");
		
		if (EditingWeapon[playerid])
			return Error(playerid, "You are already editing a weapon.");

		if (WeaponSettings[playerid][weaponid - 22][Hidden])
			return Error(playerid, "You cannot adjust a hidden weapon.");

		new index = weaponid - 22;
		   
		SetPlayerArmedWeapon(playerid, 0);
	   
		SetPlayerAttachedObject(playerid, GetWeaponObjectSlot(weaponid), GetWeaponModel(weaponid), WeaponSettings[playerid][index][Bone], WeaponSettings[playerid][index][Position][0], WeaponSettings[playerid][index][Position][1], WeaponSettings[playerid][index][Position][2], WeaponSettings[playerid][index][Position][3], WeaponSettings[playerid][index][Position][4], WeaponSettings[playerid][index][Position][5], 1.0, 1.0, 1.0);
		EditAttachedObject(playerid, GetWeaponObjectSlot(weaponid));
	   
		EditingWeapon[playerid] = weaponid;
	}
	else if (!strcmp(name, "bone", true))
	{
		if (!weaponid)
			return Error(playerid, "You are not holding a weapon.");

		if (!IsWeaponWearable(weaponid))
			return Error(playerid, "This weapon cannot be edited.");
			
		if (EditingWeapon[playerid])
			return Error(playerid, "You are already editing a weapon.");

		ShowPlayerDialog(playerid, DIALOG_EDITBONE, DIALOG_STYLE_LIST, "Bone", "Spine\nHead\nLeft upper arm\nRight upper arm\nLeft hand\nRight hand\nLeft thigh\nRight thigh\nLeft foot\nRight foot\nRight calf\nLeft calf\nLeft forearm\nRight forearm\nLeft shoulder\nRight shoulder\nNeck\nJaw", "Choose", "Cancel");
		EditingWeapon[playerid] = weaponid;
	}
	else if (!strcmp(name, "hide", true))
	{
		if (!weaponid)
			return Error(playerid, "You are not holding a weapon.");

		if (!IsWeaponWearable(weaponid))
			return Error(playerid, "This weapon cannot be edited.");
			
		if (EditingWeapon[playerid])
			return Error(playerid, "You cannot hide a weapon while you are editing it.");

		if (!IsWeaponHideable(weaponid))
			return Error(playerid, "This weapon cannot be hidden.");

		new index = weaponid - 22, weaponname[18], string[150];

		GetWeaponName(weaponid, weaponname, sizeof(weaponname));
	   
		if (WeaponSettings[playerid][index][Hidden])
		{
			format(string, sizeof(string), "You have set your %s to show.", weaponname);
			WeaponSettings[playerid][index][Hidden] = false;
		}
		else
		{
			if (IsPlayerAttachedObjectSlotUsed(playerid, GetWeaponObjectSlot(weaponid)))
				RemovePlayerAttachedObject(playerid, GetWeaponObjectSlot(weaponid));

			format(string, sizeof(string), "You have set your %s not to show.", weaponname);
			WeaponSettings[playerid][index][Hidden] = true;
		}
		SendClientMessage(playerid, -1, string);
	   
		mysql_format(g_SQL, string, sizeof(string), "INSERT INTO weaponsettings (Owner, WeaponID, Hidden) VALUES ('%d', %d, %d) ON DUPLICATE KEY UPDATE Hidden = VALUES(Hidden)", pData[playerid][pID], weaponid, WeaponSettings[playerid][index][Hidden]);
		mysql_tquery(g_SQL, string);
	}
	else if(!strcmp(name, "give", true))
	{
		if (!weaponid)
			return Error(playerid, "You are not holding a weapon.");

		new otherid;	
		if(sscanf(give, "u", otherid))
			return Usage(playerid, "/weapon [give] [playerid]");
			
		if(otherid == INVALID_PLAYER_ID || otherid == playerid || !NearPlayer(playerid, otherid, 5.0))
			return Error(playerid, "You must in near target player.");
		
		if(PlayerHasWeapon(otherid, weaponid))
			return Error(playerid, "Player yang dituju sudah memiliki senjata tersebut");

		if(pData[otherid][pLevel] < 3)
			return Error(playerid, "Player tersebut masih dibawah level 3");

		ResetWeapon(playerid, weaponid);
		Info(playerid, "Anda telah memberikan weapon %s kepada %s.", ReturnWeaponName(weaponid) , ReturnName(otherid));
		Info(otherid, "%s telah memberikan weapon %s kepada anda.", ReturnName(playerid), ReturnWeaponName(weaponid));
		GivePlayerWeaponEx(otherid, weaponid, ammo);
	}
	else if(!strcmp(name, "drop", true))
	{
		if (!weaponid)
			return Error(playerid, "You are not holding a weapon.");
			
		static
			Float:x,
			Float:y,
			Float:z,
			Float:angle;

		GetPlayerPos(playerid, x, y, z);
		GetPlayerFacingAngle(playerid, angle);

		x += 1 * floatsin(-angle, degrees);
		y += 1 * floatcos(-angle, degrees);

		DropWeapon(pData[playerid][pName], GetWeaponModel(weaponid), weaponid, GetPlayerAmmoEx(playerid), x, y, z - 1, GetPlayerInterior(playerid), GetPlayerVirtualWorld(playerid));
		ResetWeapon(playerid, weaponid);

		ApplyAnimation(playerid, "BOMBER", "BOM_Plant", 4.1, 0, 0, 0, 0, 0, 1);
		SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s takes out a %s and drops it on the floor.", ReturnName(playerid), ReturnWeaponName(weaponid));
	}
	else if(!strcmp(name, "pickup", true))
	{
		new wid = NearWeapon(playerid);
		if(wid != -1)
        {
			PickupWeapon(playerid, wid);
			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s has picked up a %s.", ReturnName(playerid), ReturnWeaponName(DropWeap[wid][WeaponID]));
			ApplyAnimation(playerid, "BOMBER", "BOM_Plant", 4.1, 0, 0, 0, 0, 0, 1);
		}
	}
	else Error(playerid, "You have specified an invalid option.");
	return 1;
}