GetWeaponsModel(weaponid) {
    new const g_aWeaponModels[] = {
		0, 331, 333, 334, 335, 336, 337, 338, 339, 341, 321, 322, 323, 324,
		325, 326, 342, 343, 344, 0, 0, 0, 346, 347, 348, 349, 350, 351, 352,
		353, 355, 356, 372, 357, 358, 359, 360, 361, 362, 363, 364, 365, 366,
		367, 368, 368, 371
    };
    if (1 <= weaponid <= 46)
        return g_aWeaponModels[weaponid];

	return 0;
}

stock PlayReloadAnimation(playerid, weaponid)
{
	switch (weaponid)
	{
	    case 22: ApplyAnimation(playerid, "COLT45", "colt45_reload", 4.0, 0, 0, 0, 0, 0);
		case 23: ApplyAnimation(playerid, "SILENCED", "Silence_reload", 4.0, 0, 0, 0, 0, 0);
		case 24: ApplyAnimation(playerid, "PYTHON", "python_reload", 4.0, 0, 0, 0, 0, 0);
		case 25, 27: ApplyAnimation(playerid, "BUDDY", "buddy_reload", 4.0, 0, 0, 0, 0, 0);
		case 26: ApplyAnimation(playerid, "Sawn-off Shotgun", "sawnoff_reload", 4.0, 0, 0, 0, 0, 0);
		case 29..31, 33, 34: ApplyAnimation(playerid, "RIFLE", "rifle_load", 4.0, 0, 0, 0, 0, 0);
		case 28, 32: ApplyAnimation(playerid, "TEC", "tec_reload", 4.0, 0, 0, 0, 0, 0);
	}
	return 1;
}
stock EquipWeapon(playerid, weapon[])
{
	if (IsPlayerInAnyVehicle(playerid))
	    return ErrorMsg(playerid, "Kamu harus keluar dari kendaraan terlebih dahulu.");

		if (AccountData[playerid][pLevel] < 2)
	    	return ErrorMsg(playerid, "Kamu harus mencapai level 2 agar bisa menggunakan senjata");

	if (!strcmp(weapon, "Colt 45", true))
	{
	    if (!Inventory_HasItem(playerid, "Colt 45"))
	        return ErrorMsg(playerid, "Kamu tidak memiliki senjata ini.");

	    if (PlayerHasWeapon(playerid, 22))
	        return ErrorMsg(playerid, "Kamu sudah memiliki senjata ini.");

		if (AccountData[playerid][pHoldWeapon] > 0)
		    return ErrorMsg(playerid, "You're already holding a weapon (press 'H' to put it away).");

		Inventory_Remove(playerid, "Colt 45");
		Inventory_Close(playerid);

		HoldWeapon(playerid, 22);

	    SendActionMessage(playerid, "Takes out an empty Colt 45 and holds it.");
        SendCustomMessage(playerid, "Weapon", "Succesfuly equip"YELLOW" Colt 45 "WHITE"from inventory");
	    SendCustomMessage(playerid, "Weapon", "Press [ "GREEN"H"WHITE" ] to put the gun away. You must attach a magazine to use Press [ "GREEN"F"WHITE" ] it.");
	}
	else if (!strcmp(weapon, "Desert Eagle", true))
	{

	    if (!Inventory_HasItem(playerid, "Desert Eagle"))
	        return ErrorMsg(playerid, "Kamu tidak memiliki senjata ini.");

	    if (PlayerHasWeapon(playerid, 24))
	        return ErrorMsg(playerid, "Kamu sudah memiliki senjata ini.");

	    if (PlayerHasWeapon(playerid, 24))
	        return ErrorMsg(playerid, "Kamu sudah memiliki senjata ini.");

		if (AccountData[playerid][pHoldWeapon] > 0)
		    return ErrorMsg(playerid, "You're already holding a weapon (press 'H' to put it away).");

		Inventory_Remove(playerid, "Desert Eagle");
		Inventory_Close(playerid);

		HoldWeapon(playerid, 24);

	    SendActionMessage(playerid, "Takes out an empty Desert Eagle and holds it.");
        SendCustomMessage(playerid, "Weapon", "Succesfuly equip"YELLOW" Desert Eagle "WHITE"from inventory");
	    SendCustomMessage(playerid, "Weapon", "Press [ "GREEN"H"WHITE" ] to put the gun away. You must attach a magazine to use Press [ "GREEN"F"WHITE" ] it.");
	}
	else if (!strcmp(weapon, "Shotgun", true))
	{

	    if (!Inventory_HasItem(playerid, "Shotgun"))
	        return ErrorMsg(playerid, "Kamu tidak memiliki senjata ini.");

	    if (PlayerHasWeapon(playerid, 25))
	        return ErrorMsg(playerid, "Kamu sudah memiliki senjata ini.");

		if (AccountData[playerid][pHoldWeapon] > 0)
		    return ErrorMsg(playerid, "You're already holding a weapon (press 'H' to put it away).");

		Inventory_Remove(playerid, "Shotgun");
		Inventory_Close(playerid);

		HoldWeapon(playerid, 25);

	    SendActionMessage(playerid, "Takes out an empty Shotgun and holds it.");
        SendCustomMessage(playerid, "Weapon", "Succesfuly equip"YELLOW" Shotgun "WHITE"from inventory");
	    SendCustomMessage(playerid, "Weapon", "Press [ "GREEN"H"WHITE" ] to put the gun away. You must attach a magazine to use Press [ "GREEN"F"WHITE" ] it.");
	}
	else if (!strcmp(weapon, "Sawn-off Shotgun", true))
	{

	    if (!Inventory_HasItem(playerid, "Sawn-off Shotgun"))
	        return ErrorMsg(playerid, "Kamu tidak memiliki senjata ini.");

	    if (PlayerHasWeapon(playerid, 26))
	        return ErrorMsg(playerid, "Kamu sudah memiliki senjata ini.");

		if (AccountData[playerid][pHoldWeapon] > 0)
		    return ErrorMsg(playerid, "You're already holding a weapon (press 'H' to put it away).");

		Inventory_Remove(playerid, "Sawn-off Shotgun");
		Inventory_Close(playerid);

		HoldWeapon(playerid, 26);

	    SendActionMessage(playerid, "Takes out an empty Sawn-off Shotgun and holds it.");
        SendCustomMessage(playerid, "Weapon", "Succesfuly equip"YELLOW" Sawn-off Shotgun "WHITE"from inventory");
	    SendCustomMessage(playerid, "Weapon", "Press [ "GREEN"H"WHITE" ] to put the gun away. You must attach a magazine to use Press [ "GREEN"F"WHITE" ] it.");
	}
	else if (!strcmp(weapon, "Micro SMG", true))
	{

	    if (!Inventory_HasItem(playerid, "Micro SMG"))
	        return ErrorMsg(playerid, "Kamu tidak memiliki senjata ini.");

	    if (PlayerHasWeapon(playerid, 28))
	        return ErrorMsg(playerid, "Kamu sudah memiliki senjata ini.");

		if (AccountData[playerid][pHoldWeapon] > 0)
		    return ErrorMsg(playerid, "You're already holding a weapon (press 'H' to put it away).");

		Inventory_Remove(playerid, "Micro SMG");
		Inventory_Close(playerid);

		HoldWeapon(playerid, 28);

	    SendActionMessage(playerid, "Takes out an empty Micro SMG and holds it.");
        SendCustomMessage(playerid, "Weapon", "Succesfuly equip"YELLOW" Micro SMG "WHITE"from inventory");
	    SendCustomMessage(playerid, "Weapon", "Press [ "GREEN"H"WHITE" ] to put the gun away. You must attach a magazine to use Press [ "GREEN"F"WHITE" ] it.");
	}
	else if (!strcmp(weapon, "MP5", true))
	{

	    if (!Inventory_HasItem(playerid, "MP5"))
	        return ErrorMsg(playerid, "Kamu tidak memiliki senjata ini.");

	    if (PlayerHasWeapon(playerid, 29))
	        return ErrorMsg(playerid, "Kamu sudah memiliki senjata ini.");

		if (AccountData[playerid][pHoldWeapon] > 0)
		    return ErrorMsg(playerid, "You're already holding a weapon (press 'H' to put it away).");

		Inventory_Remove(playerid, "MP5");
		Inventory_Close(playerid);

		HoldWeapon(playerid, 29);

	    SendActionMessage(playerid, "Takes out an empty MP5 and holds it.");
        SendCustomMessage(playerid, "Weapon", "Succesfuly equip"YELLOW" MP5 "WHITE"from inventory");
	    SendCustomMessage(playerid, "Weapon", "Press [ "GREEN"H"WHITE" ] to put the gun away. You must attach a magazine to use Press [ "GREEN"F"WHITE" ] it.");
	}
	else if (!strcmp(weapon, "AK-47", true))
	{

	    if (!Inventory_HasItem(playerid, "AK-47"))
	        return ErrorMsg(playerid, "Kamu tidak memiliki senjata ini.");

	    if (PlayerHasWeapon(playerid, 30))
	        return ErrorMsg(playerid, "Kamu sudah memiliki senjata ini.");

		if (AccountData[playerid][pHoldWeapon] > 0)
		    return ErrorMsg(playerid, "You're already holding a weapon (press 'H' to put it away).");

		Inventory_Remove(playerid, "AK-47");
		Inventory_Close(playerid);

		HoldWeapon(playerid, 30);

	    SendActionMessage(playerid, "Takes out an empty AK-47 and holds it.");
        SendCustomMessage(playerid, "Weapon", "Succesfuly equip"YELLOW" AK-47 "WHITE"from inventory");
	    SendCustomMessage(playerid, "Weapon", "Press [ "GREEN"H"WHITE" ] to put the gun away. You must attach a magazine to use Press [ "GREEN"F"WHITE" ] it.");
	}
	else if (!strcmp(weapon, "M4", true))
	{

	    if (!Inventory_HasItem(playerid, "M4"))
	        return ErrorMsg(playerid, "Kamu tidak memiliki senjata ini.");

	    if (PlayerHasWeapon(playerid, 31))
	        return ErrorMsg(playerid, "Kamu sudah memiliki senjata ini.");

		if (AccountData[playerid][pHoldWeapon] > 0)
		    return ErrorMsg(playerid, "You're already holding a weapon (press 'H' to put it away).");

		Inventory_Remove(playerid, "M4");
		Inventory_Close(playerid);

		HoldWeapon(playerid, 31);

	    SendActionMessage(playerid, "Takes out an empty M4 and holds it.");
        SendCustomMessage(playerid, "Weapon", "Succesfuly equip"YELLOW" M4 "WHITE"from inventory");
	    SendCustomMessage(playerid, "Weapon", "Press [ "GREEN"H"WHITE" ] to put the gun away. You must attach a magazine to use Press [ "GREEN"F"WHITE" ] it.");
	}
	else if (!strcmp(weapon, "Rifle", true))
	{

	    if (!Inventory_HasItem(playerid, "Rifle"))
	        return ErrorMsg(playerid, "Kamu tidak memiliki senjata ini.");

	    if (PlayerHasWeapon(playerid, 33))
	        return ErrorMsg(playerid, "Kamu sudah memiliki senjata ini.");

		if (AccountData[playerid][pHoldWeapon] > 0)
		    return ErrorMsg(playerid, "You're already holding a weapon (press 'H' to put it away).");

		Inventory_Remove(playerid, "Rifle");
		Inventory_Close(playerid);

		HoldWeapon(playerid, 33);

	    SendActionMessage(playerid, "Takes out an empty Rifle and holds it.");
        SendCustomMessage(playerid, "Weapon", "Succesfuly equip"YELLOW" Rifle "WHITE"from inventory");
	    SendCustomMessage(playerid, "Weapon", "Press [ "GREEN"H"WHITE" ] to put the gun away. You must attach a magazine to use Press [ "GREEN"F"WHITE" ] it.");
	}
	else if (!strcmp(weapon, "Sniper", true))
	{

	    if (!Inventory_HasItem(playerid, "Sniper"))
	        return ErrorMsg(playerid, "Kamu tidak memiliki senjata ini.");

	    if (PlayerHasWeapon(playerid, 34))
	        return ErrorMsg(playerid, "Kamu sudah memiliki senjata ini.");

		if (AccountData[playerid][pHoldWeapon] > 0)
		    return ErrorMsg(playerid, "You're already holding a weapon (press 'H' to put it away).");

		Inventory_Remove(playerid, "Sniper");
		Inventory_Close(playerid);

		HoldWeapon(playerid, 34);

	    SendActionMessage(playerid, "Takes out an empty Sniper and holds it.");
        SendCustomMessage(playerid, "Weapon", "Succesfuly equip"YELLOW" Sniper "WHITE"from inventory");
	    SendCustomMessage(playerid, "Weapon", "Press [ "GREEN"H"WHITE" ] to put the gun away. You must attach a magazine to use Press [ "GREEN"F"WHITE" ] it.");
	}
	else if(!strcmp(weapon, "Silenced 9mm", true))
	{

	    if (!Inventory_HasItem(playerid, "Silenced 9mm"))
	        return ErrorMsg(playerid, "Kamu tidak memiliki senjata ini.");

	    if (PlayerHasWeapon(playerid, 23))
	        return ErrorMsg(playerid, "Kamu sudah memiliki senjata ini.");

		if (AccountData[playerid][pHoldWeapon] > 0)
		    return ErrorMsg(playerid, "You're already holding a weapon (press 'H' to put it away).");

		Inventory_Remove(playerid, "Silenced 9mm");
		Inventory_Close(playerid);

		HoldWeapon(playerid, 23);

	    SendActionMessage(playerid, "Takes out an empty Sniper and holds it.");
        SendCustomMessage(playerid, "Weapon", "Succesfuly equip"YELLOW" Sniper "WHITE"from inventory");
	    SendCustomMessage(playerid, "Weapon", "Press [ "GREEN"H"WHITE" ] to put the gun away. You must attach a magazine to use Press [ "GREEN"F"WHITE" ] it.");
	}
	return 1;
}

stock HoldWeapon(playerid, weaponid)
{
	RemovePlayerAttachedObject(playerid, 9);

	AccountData[playerid][pHoldWeapon] = weaponid;
    AccountData[playerid][pUsedMagazine] = 0;

	if (weaponid != 0)
	{
		SetPlayerAttachedObject(playerid, 9, GetWeaponsModel(weaponid), 6);
  		SetPlayerArmedWeapon(playerid, WEAPON_FIST);
	}
	return 1;
}

stock GetWeaponCount(playerid)
{
	new
		count,
	    weapon,
	    ammo;

	for (new i = 0; i < 12; i ++)
	{
	    GetPlayerWeaponData(playerid, i, weapon, ammo);

	    if (weapon > 0 && ammo > 0) count++;
	}
	return count;
}

IsWeaponModel(model) {
    new const g_aWeaponModels[] = {
        0, 331, 333, 334, 335, 336, 337, 338, 339, 341, 321, 322, 323, 324,
        325, 326, 342, 343, 344, 0, 0, 0, 346, 347, 348, 349, 350, 351, 352,
        353, 355, 356, 372, 357, 358, 359, 360, 361, 362, 363, 364, 365, 366,
        367, 368, 368, 371
    };
    for (new i = 0; i < sizeof(g_aWeaponModels); i ++) if(g_aWeaponModels[i] == model) {
        return 1;
    }
    return 0;
}

//DROP WEAPON
#define MAX_DROP_WEAPON 5000
enum droppedweapons {
    WeapID,
    WeapPlayer[24],
	WeapModel,
	WeaponID,
	WeapAmmo,
    Float:WeapPos[3],
	WeapInt,
	WeapWorld,
    WeapObject
};
new DropWeap[MAX_DROP_WEAPON][droppedweapons];

DropWeapon(player[], model, weaponid = 0, ammo = 0, Float:x, Float:y, Float:z, interior, world)
{
    for (new i = 0; i != MAX_DROP_WEAPON; i ++) if(!DropWeap[i][WeapModel])
    {
        format(DropWeap[i][WeapPlayer], 24, player);

        DropWeap[i][WeapModel] = model;
        DropWeap[i][WeaponID] = weaponid;
        DropWeap[i][WeapAmmo] = ammo;
        DropWeap[i][WeapPos][0] = x;
        DropWeap[i][WeapPos][1] = y;
        DropWeap[i][WeapPos][2] = z;

        DropWeap[i][WeapInt] = interior;
        DropWeap[i][WeapWorld] = world;

        if(IsWeaponModel(model)) 
		{
            DropWeap[i][WeapObject] = CreateDynamicObject(model, x, y, z, 93.7, 120.0, 120.0, world, interior);
        } 
		else 
		{
            DropWeap[i][WeapObject] = CreateDynamicObject(model, x, y, z, 0.0, 0.0, 0.0, world, interior);
        }
        return i;
    }
    return -1;
}

DeleteWeapon(itemid)
{
    if(itemid != -1 && DropWeap[itemid][WeapModel])
    {
        DropWeap[itemid][WeapModel] = 0;
        DropWeap[itemid][WeapPos][0] = 0.0;
        DropWeap[itemid][WeapPos][1] = 0.0;
        DropWeap[itemid][WeapPos][2] = 0.0;
        DropWeap[itemid][WeapInt] = 0;
        DropWeap[itemid][WeapWorld] = 0;

        DestroyDynamicObject(DropWeap[itemid][WeapObject]);
    }
    return 1;
}

PickupWeapon(playerid, itemid)
{
    if(itemid != -1 && DropWeap[itemid][WeapModel])
    {
        GivePlayerWeaponEx(playerid, DropWeap[itemid][WeaponID], DropWeap[itemid][WeapAmmo]);
		Servers(playerid, "Anda telah mengambil senjata %s", ReturnWeaponName(DropWeap[itemid][WeaponID]));
        DeleteWeapon(itemid);
    }
    return 1;
}

NearWeapon(playerid)
{
    for (new i = 0; i != MAX_DROP_WEAPON; i ++) if(DropWeap[i][WeapModel] && IsPlayerInRangeOfPoint(playerid, 1.5, DropWeap[i][WeapPos][0], DropWeap[i][WeapPos][1], DropWeap[i][WeapPos][2]))
    {
        if(GetPlayerInterior(playerid) == DropWeap[i][WeapInt] && GetPlayerVirtualWorld(playerid) == DropWeap[i][WeapWorld])
        return i;
    }
    return -1;
}

GivePlayerWeaponEx(playerid, weaponid, ammo)
{
    if(weaponid < 0 || weaponid > 46)
        return 0;

    AccountData[playerid][pGuns][g_aWeaponSlots[weaponid]] = weaponid;
    AccountData[playerid][pAmmo][g_aWeaponSlots[weaponid]] += ammo;

    return GivePlayerWeapon(playerid, weaponid, ammo);
}

GetPlayerWeaponEx(playerid)
{
    new weaponid = GetPlayerWeapon(playerid);

    if(1 <= weaponid <= 46 && AccountData[playerid][pGuns][g_aWeaponSlots[weaponid]] == weaponid)
        return weaponid;

    return 0;
}

GetPlayerAmmoEx(playerid)
{
	new weaponid = GetPlayerWeapon(playerid);
	new ammo = AccountData[playerid][pAmmo][g_aWeaponSlots[weaponid]];
	if(1 <= weaponid <= 46 && AccountData[playerid][pGuns][g_aWeaponSlots[weaponid]] == weaponid)
	{
		if(AccountData[playerid][pGuns][g_aWeaponSlots[weaponid]] != 0 && AccountData[playerid][pAmmo][g_aWeaponSlots[weaponid]] > 0)
		{
			return ammo;
		}
	}
	return 0;
}

CMD:usemag(playerid, params[])
{
    new weaponid = AccountData[playerid][pHoldWeapon];

    if (!weaponid)
        return ErrorMsg(playerid, "You are not holding any empty weapon.");

    if(Inventory_HasItem(playerid, "Magazine"))
        return ErrorMsg(playerid, "You don't have any weapon Magazine.");

    if (AccountData[playerid][pUsedMagazine])
        return ErrorMsg(playerid, "You have already used a Magazine on this weapon.");

    AccountData[playerid][pUsedMagazine] = 1;
    Inventory_Remove(playerid, "Magazine");
    Inventory_Close(playerid);

    switch (weaponid)
    {
        case 22:
        {
            HoldWeapon(playerid, 0);
            PlayerPlaySoundEx(playerid, 36401);

            //Inventory_Remove(playerid, "Colt 45", 60);
            PlayReloadAnimation(playerid, weaponid);

            GiveWeaponToPlayer(playerid, weaponid, 60);

        }
        case 23:
        {
            HoldWeapon(playerid, 0);
            PlayerPlaySoundEx(playerid, 36401);

            //Inventory_Remove(playerid, "Colt 45", 60);
            PlayReloadAnimation(playerid, weaponid);

            GiveWeaponToPlayer(playerid, weaponid, 60);

        }
        case 24:
        {
            HoldWeapon(playerid, 0);
            PlayerPlaySoundEx(playerid, 36401);

            //Inventory_Remove(playerid, "Desert Eagle");
            PlayReloadAnimation(playerid, weaponid);

            GiveWeaponToPlayer(playerid, weaponid, 65);

        }
        case 25:
        {
            HoldWeapon(playerid, 0);
            PlayerPlaySoundEx(playerid, 36401);

            //Inventory_Remove(playerid, "Shotgun");
            PlayReloadAnimation(playerid, weaponid);

            GiveWeaponToPlayer(playerid, weaponid, 30);

        }
		case 26:
        {
            HoldWeapon(playerid, 0);
            PlayerPlaySoundEx(playerid, 36401);

            //Inventory_Remove(playerid, "Sawn-off Shotgun");
            PlayReloadAnimation(playerid, weaponid);

            GiveWeaponToPlayer(playerid, weaponid, 60);

        }
        case 28:
        {
            HoldWeapon(playerid, 0);
            PlayerPlaySoundEx(playerid, 36401);

            //Inventory_Remove(playerid, "Micro SMG");
            PlayReloadAnimation(playerid, weaponid);

            GiveWeaponToPlayer(playerid, weaponid, 50);

        }
        case 29:
        {
            HoldWeapon(playerid, 0);
            PlayerPlaySoundEx(playerid, 36401);

            //Inventory_Remove(playerid, "MP5");
            PlayReloadAnimation(playerid, weaponid);

            GiveWeaponToPlayer(playerid, weaponid, 60);

        }
        case 30:
        {
            HoldWeapon(playerid, 0);
            PlayerPlaySoundEx(playerid, 36401);

            //Inventory_Remove(playerid, "AK-47");
            PlayReloadAnimation(playerid, weaponid);

            GiveWeaponToPlayer(playerid, weaponid, 60);

        }
        case 31:
        {
            HoldWeapon(playerid, 0);
            PlayerPlaySoundEx(playerid, 36401);

            //Inventory_Remove(playerid, "M4");
            PlayReloadAnimation(playerid, weaponid);

            GiveWeaponToPlayer(playerid, weaponid, 60);

        }
        case 33:
        {
            HoldWeapon(playerid, 0);
            PlayerPlaySoundEx(playerid, 36401);

            //Inventory_Remove(playerid, "Rifle");
            PlayReloadAnimation(playerid, weaponid);

            GiveWeaponToPlayer(playerid, weaponid, 25);

        }
        case 34:
        {
            HoldWeapon(playerid, 0);
            PlayerPlaySoundEx(playerid, 36401);

            //Inventory_Remove(playerid, "Sniper");
            PlayReloadAnimation(playerid, weaponid);

            GiveWeaponToPlayer(playerid, weaponid, 25);

        }
        default:
            return ErrorMsg(playerid, "You can't attach a Magazine to this weapon.");
    }
    return 1;
}