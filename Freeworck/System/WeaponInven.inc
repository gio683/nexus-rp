stock GetWeapon(playerid)
{
	new weaponid = GetPlayerWeapon(playerid);

	if (1 <= weaponid <= 46 && AccountData[playerid][pGuns][g_aWeaponSlots[weaponid]] == weaponid)
 		return weaponid;

	return 0;
}

stock UpdateWeapons(playerid)
{
	forex(i, 13) if (AccountData[playerid][pGuns][i])
    {
		if ((i == 2))
		    continue;

        GetPlayerWeaponData(playerid, i, AccountData[playerid][pGuns][i], AccountData[playerid][pAmmo][i]);

        if (AccountData[playerid][pGuns][i] != 0 && !AccountData[playerid][pAmmo][i])
		{
            AccountData[playerid][pGuns][i] = 0;
		}
	}
	return 1;
}


stock PlayerHasWeapon(playerid, weaponid)
{
	new
	    weapon,
	    ammo;

	forex(i, 13) if (AccountData[playerid][pGuns][i] == weaponid) {
	    GetPlayerWeaponData(playerid, i, weapon, ammo);

	    if (weapon == weaponid && ammo > 0) return 1;
	}
	return 0;
}


stock SetWeapons(playerid)
{
	ResetPlayerWeapons(playerid);

	forex(i, 13) if (AccountData[playerid][pGuns][i] > 0)
	{
	    GivePlayerWeapon(playerid, AccountData[playerid][pGuns][i], AccountData[playerid][pAmmo][i]);
	}
	return 1;
}

stock ResetWeapons(playerid)
{
	ResetPlayerWeapons(playerid);

	forex(i, 13)
	{
		AccountData[playerid][pGuns][i] = 0;
		AccountData[playerid][pAmmo][i] = 0;
	}
	return 1;
}

stock ResetWeapon(playerid, weaponid)
{
	ResetPlayerWeapons(playerid);
	
	forex(i, 13)
	{
	    if (AccountData[playerid][pGuns][i] != weaponid)
		{
	        GivePlayerWeapon(playerid, AccountData[playerid][pGuns][i], AccountData[playerid][pAmmo][i]);
		}
        else 
		{
            pData[playerid][pGuns][i] = 0;
            pData[playerid][pAmmo][i] = 0;
        }	
    }
    return 1;
}

stock GiveWeaponToPlayer(playerid, weaponid, ammo = 100)
{
	if (weaponid < 0 || weaponid > 46)
	    return 0;

	AccountData[playerid][pGuns][g_aWeaponSlots[weaponid]] = weaponid;
	AccountData[playerid][pAmmo][g_aWeaponSlots[weaponid]] = ammo;
	return GivePlayerWeapon(playerid, weaponid, ammo);
}