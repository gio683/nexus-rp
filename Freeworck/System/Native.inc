
//----------[ Native Login Register]----------
/*AssignAccountData(playerid)
{
	new aname[128], email[128], age[128], ip[128], regdate[50], lastlogin[50];

	cache_get_value_int(0, "id", pData[playerid][pID]);
	cache_get_value(0, "adminname", aname);
	format(pData[playerid][pAdminname], 128, "%s", aname);
	cache_get_value(0, "ip", ip);
	format(pData[playerid][pIP], 128, "%s", ip);
	cache_get_value(0, "email", email);
	format(pData[playerid][pEmail], 128, "%s", email);
	cache_get_value_int(0, "admin", pData[playerid][pAdmin]);
	cache_get_value_int(0, "helper", pData[playerid][pHelper]);
	cache_get_value_int(0, "level", pData[playerid][pLevel]);
	cache_get_value_int(0, "levelup", pData[playerid][pLevelUp]);
	cache_get_value_int(0, "vip", pData[playerid][pVip]);
	cache_get_value_int(0, "vip_time", pData[playerid][pVipTime]);
	cache_get_value_int(0, "gold", pData[playerid][pGold]);
	cache_get_value(0, "reg_date", regdate);
	format(pData[playerid][pRegDate], 128, "%s", regdate);
	cache_get_value(0, "last_login", lastlogin);
	format(pData[playerid][pLastLogin], 128, "%s", lastlogin);
	cache_get_value_int(0, "money", pData[playerid][pMoney]);
	cache_get_value_int(0, "bmoney", pData[playerid][pBankMoney]);
	cache_get_value_int(0, "brek", pData[playerid][pBankRek]);
	cache_get_value_int(0, "phone", pData[playerid][pPhone]);
	cache_get_value_int(0, "phonecredit", pData[playerid][pPhoneCredit]);
	cache_get_value_int(0, "phonebook", pData[playerid][pPhoneBook]);
	cache_get_value_int(0, "hours", pData[playerid][pHours]);
	cache_get_value_int(0, "minutes", pData[playerid][pMinutes]);
	cache_get_value_int(0, "seconds", pData[playerid][pSeconds]);
	cache_get_value_int(0, "paycheck", pData[playerid][pPaycheck]);
	cache_get_value_int(0, "skin", pData[playerid][pSkin]);
	cache_get_value_int(0, "facskin", pData[playerid][pFacSkin]);
	cache_get_value_int(0, "gender", pData[playerid][pGender]);
	cache_get_value(0, "age", age);
	format(pData[playerid][pAge], 128, "%s", age);
	cache_get_value_int(0, "indoor", pData[playerid][pInDoor]);
	cache_get_value_int(0, "inhouse", pData[playerid][pInHouse]);
	cache_get_value_int(0, "inbiz", pData[playerid][pInBiz]);
	cache_get_value_float(0, "posx", pData[playerid][pPosX]);
	cache_get_value_float(0, "posy", pData[playerid][pPosY]);
	cache_get_value_float(0, "posz", pData[playerid][pPosZ]);
	cache_get_value_float(0, "posa", pData[playerid][pPosA]);
	cache_get_value_int(0, "interior", pData[playerid][pInt]);
	cache_get_value_int(0, "world", pData[playerid][pWorld]);
	cache_get_value_float(0, "health", pData[playerid][pHealth]);
	cache_get_value_float(0, "armour", pData[playerid][pArmour]);
	cache_get_value_int(0, "hunger", pData[playerid][pHunger]);
	cache_get_value_int(0, "bladder", pData[playerid][pBladder]);
	cache_get_value_int(0, "energy", pData[playerid][pEnergy]);
	cache_get_value_int(0, "sick", pData[playerid][pSick]);
	cache_get_value_int(0, "hospital", pData[playerid][pHospital]);
	cache_get_value_int(0, "injured", pData[playerid][pInjured]);
	cache_get_value_int(0, "duty", pData[playerid][pOnDuty]);
	cache_get_value_int(0, "dutytime", pData[playerid][pOnDutyTime]);
	cache_get_value_int(0, "faction", pData[playerid][pFaction]);
	cache_get_value_int(0, "factionrank", pData[playerid][pFactionRank]);
	cache_get_value_int(0, "factionlead", pData[playerid][pFactionLead]);
	cache_get_value_int(0, "family", pData[playerid][pFamily]);
	cache_get_value_int(0, "familyrank", pData[playerid][pFamilyRank]);
	cache_get_value_int(0, "jail", pData[playerid][pJail]);
	cache_get_value_int(0, "arrest", pData[playerid][pArrest]);
	cache_get_value_int(0, "arrest_time", pData[playerid][pArrestTime]);
	cache_get_value_int(0, "warn", pData[playerid][pWarn]);
	cache_get_value_int(0, "job", pData[playerid][pJob]);
	cache_get_value_int(0, "job2", pData[playerid][pJob2]);
	cache_get_value_int(0, "jobtime", pData[playerid][pJobTime]);
	cache_get_value_int(0, "exitjob", pData[playerid][pExitJob]);
	cache_get_value_int(0, "taxitime", pData[playerid][pTaxiTime]);
	cache_get_value_int(0, "medicine", pData[playerid][pMedicine]);
	cache_get_value_int(0, "medkit", pData[playerid][pMedkit]);
	cache_get_value_int(0, "mask", pData[playerid][pMask]);
	cache_get_value_int(0, "helmet", pData[playerid][pHelmet]);
	cache_get_value_int(0, "snack", pData[playerid][pSnack]);
	cache_get_value_int(0, "sprunk", pData[playerid][pSprunk]);
	cache_get_value_int(0, "gas", pData[playerid][pGas]);
	cache_get_value_int(0, "bandage", pData[playerid][pBandage]);
	cache_get_value_int(0, "gps", pData[playerid][pGPS]);
	cache_get_value_int(0, "material", pData[playerid][pMaterial]);
	cache_get_value_int(0, "component", pData[playerid][pComponent]);
	cache_get_value_int(0, "fishtool", pData[playerid][pFishTool]);
	cache_get_value_int(0, "fish", pData[playerid][pFish]);
	cache_get_value_int(0, "worm", pData[playerid][pWorm]);
	cache_get_value_int(0, "idcard", pData[playerid][pIDCard]);
	cache_get_value_int(0, "idcard_time", pData[playerid][pIDCardTime]);
	cache_get_value_int(0, "drivelic", pData[playerid][pDriveLic]);
	cache_get_value_int(0, "drivelic_time", pData[playerid][pDriveLicTime]);

	cache_get_value_int(0, "Gun1", pData[playerid][pGuns][0]);
	cache_get_value_int(0, "Gun2", pData[playerid][pGuns][1]);
	cache_get_value_int(0, "Gun3", pData[playerid][pGuns][2]);
	cache_get_value_int(0, "Gun4", pData[playerid][pGuns][3]);
	cache_get_value_int(0, "Gun5", pData[playerid][pGuns][4]);
	cache_get_value_int(0, "Gun6", pData[playerid][pGuns][5]);
	cache_get_value_int(0, "Gun7", pData[playerid][pGuns][6]);
	cache_get_value_int(0, "Gun8", pData[playerid][pGuns][7]);
	cache_get_value_int(0, "Gun9", pData[playerid][pGuns][8]);
	cache_get_value_int(0, "Gun10", pData[playerid][pGuns][9]);
	cache_get_value_int(0, "Gun11", pData[playerid][pGuns][10]);
	cache_get_value_int(0, "Gun12", pData[playerid][pGuns][11]);
	cache_get_value_int(0, "Gun13", pData[playerid][pGuns][12]);

	cache_get_value_int(0, "Ammo1", pData[playerid][pAmmo][0]);
	cache_get_value_int(0, "Ammo2", pData[playerid][pAmmo][1]);
	cache_get_value_int(0, "Ammo3", pData[playerid][pAmmo][2]);
	cache_get_value_int(0, "Ammo4", pData[playerid][pAmmo][3]);
	cache_get_value_int(0, "Ammo5", pData[playerid][pAmmo][4]);
	cache_get_value_int(0, "Ammo6", pData[playerid][pAmmo][5]);
	cache_get_value_int(0, "Ammo7", pData[playerid][pAmmo][6]);
	cache_get_value_int(0, "Ammo8", pData[playerid][pAmmo][7]);
	cache_get_value_int(0, "Ammo9", pData[playerid][pAmmo][8]);
	cache_get_value_int(0, "Ammo10", pData[playerid][pAmmo][9]);
	cache_get_value_int(0, "Ammo11", pData[playerid][pAmmo][10]);
	cache_get_value_int(0, "Ammo12", pData[playerid][pAmmo][11]);
	cache_get_value_int(0, "Ammo13", pData[playerid][pAmmo][12]);

	for (new i; i < 17; i++)
	{
		WeaponSettings[playerid][i][Position][0] = -0.116;
		WeaponSettings[playerid][i][Position][1] = 0.189;
		WeaponSettings[playerid][i][Position][2] = 0.088;
		WeaponSettings[playerid][i][Position][3] = 0.0;
		WeaponSettings[playerid][i][Position][4] = 44.5;
		WeaponSettings[playerid][i][Position][5] = 0.0;
		WeaponSettings[playerid][i][Bone] = 1;
		WeaponSettings[playerid][i][Hidden] = false;
	}
	WeaponTick[playerid] = 0;
	EditingWeapon[playerid] = 0;
	new string[128];
	mysql_format(g_SQL, string, sizeof(string), "SELECT * FROM weaponsettings WHERE Owner = '%d'", pData[playerid][pID]);
	mysql_tquery(g_SQL, string, "OnWeaponsLoaded", "d", playerid);

	MySQL_LoadPlayerToys(playerid);
	LoadPlayerVehicle(playerid);
	return 1;
}*/

UpdatePlayerData(playerid)
{
	if(pData[playerid][IsLoggedIn] == false) return 0;
	if(IsPlayerInAnyVehicle(playerid))
	{
		if(IsATruck(GetPlayerVehicleID(playerid)))
		{
			RemovePlayerFromVehicle(playerid);
			GetPlayerPos(playerid, pData[playerid][pPosX], pData[playerid][pPosY], pData[playerid][pPosZ]);
			pData[playerid][pPosZ] = pData[playerid][pPosZ]+0.4;
		}
		else
		{
			GetPlayerPos(playerid, pData[playerid][pPosX], pData[playerid][pPosY], pData[playerid][pPosZ]);
		}
    }
	else
	{
		GetPlayerPos(playerid, pData[playerid][pPosX], pData[playerid][pPosY], pData[playerid][pPosZ]);
	}
	GetPlayerFacingAngle(playerid, pData[playerid][pPosA]);
	SetHealth(playerid, pData[playerid][pHealth]);
	SetArmour(playerid, pData[playerid][pArmour]);
	//UpdateWeapons(playerid);

	new cQuery[3048], PlayerIP[16];
	GetPlayerIp(playerid, PlayerIP, sizeof(PlayerIP));

	mysql_format(g_SQL, cQuery, sizeof(cQuery), "UPDATE `players` SET ");
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Gun1` = '%d', ", cQuery, pData[playerid][pGuns][0]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Gun2` = '%d', ", cQuery, pData[playerid][pGuns][1]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Gun3` = '%d', ", cQuery, pData[playerid][pGuns][2]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Gun4` = '%d', ", cQuery, pData[playerid][pGuns][3]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Gun5` = '%d', ", cQuery, pData[playerid][pGuns][4]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Gun6` = '%d', ", cQuery, pData[playerid][pGuns][5]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Gun7` = '%d', ", cQuery, pData[playerid][pGuns][6]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Gun8` = '%d', ", cQuery, pData[playerid][pGuns][7]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Gun9` = '%d', ", cQuery, pData[playerid][pGuns][8]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Gun10` = '%d', ", cQuery, pData[playerid][pGuns][9]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Gun11` = '%d', ", cQuery, pData[playerid][pGuns][10]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Gun12` = '%d', ", cQuery, pData[playerid][pGuns][11]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Gun13` = '%d', ", cQuery, pData[playerid][pGuns][12]);

	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Ammo1` = '%d', ", cQuery, pData[playerid][pAmmo][0]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Ammo2` = '%d', ", cQuery, pData[playerid][pAmmo][1]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Ammo3` = '%d', ", cQuery, pData[playerid][pAmmo][2]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Ammo4` = '%d', ", cQuery, pData[playerid][pAmmo][3]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Ammo5` = '%d', ", cQuery, pData[playerid][pAmmo][4]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Ammo6` = '%d', ", cQuery, pData[playerid][pAmmo][5]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Ammo7` = '%d', ", cQuery, pData[playerid][pAmmo][6]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Ammo8` = '%d', ", cQuery, pData[playerid][pAmmo][7]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Ammo9` = '%d', ", cQuery, pData[playerid][pAmmo][8]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Ammo10` = '%d', ", cQuery, pData[playerid][pAmmo][9]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Ammo11` = '%d', ", cQuery, pData[playerid][pAmmo][10]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Ammo12` = '%d', ", cQuery, pData[playerid][pAmmo][11]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Ammo13` = '%d', ", cQuery, pData[playerid][pAmmo][12]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`HoldWeapon` = '%d', ", cQuery, pData[playerid][pHoldWeapon]);

	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`username` = '%e', ", cQuery, pData[playerid][pName]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`adminname` = '%e', ", cQuery, pData[playerid][pAdminname]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`twittername` = '%e', ", cQuery, pData[playerid][pTwittername]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`ip` = '%s', ", cQuery, PlayerIP);
	//mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`email` = '%s', ", cQuery, pData[playerid][pEmail]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`admin` = '%d', ", cQuery, pData[playerid][pAdmin]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`helper` = '%d', ", cQuery, pData[playerid][pHelper]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`level` = '%d', ", cQuery, pData[playerid][pLevel]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`levelup` = '%d', ", cQuery, pData[playerid][pLevelUp]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`vip` = '%d', ", cQuery, pData[playerid][pVip]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`vip_time` = '%d', ", cQuery, pData[playerid][pVipTime]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`gold` = '%d', ", cQuery, pData[playerid][pGold]);
	// mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`money` = '%d', ", cQuery, pData[playerid][pMoney]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`bmoney` = '%d', ", cQuery, pData[playerid][pBankMoney]);
	// mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`redmoney` = '%d', ", cQuery, pData[playerid][pRedMoney]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`brek` = '%d', ", cQuery, pData[playerid][pBankRek]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`phone` = '%d', ", cQuery, pData[playerid][pPhone]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`phonecredit` = '%d', ", cQuery, pData[playerid][pPhoneCredit]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`phonebook` = '%d', ", cQuery, pData[playerid][pPhoneBook]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`hours` = '%d', ", cQuery, pData[playerid][pHours]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`minutes` = '%d', ", cQuery, pData[playerid][pMinutes]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`seconds` = '%d', ", cQuery, pData[playerid][pSeconds]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`paycheck` = '%d', ", cQuery, pData[playerid][pPaycheck]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`skin` = '%d', ", cQuery, pData[playerid][pSkin]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`facskin` = '%d', ", cQuery, pData[playerid][pFacSkin]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`gender` = '%d', ", cQuery, pData[playerid][pGender]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`age` = '%s', ", cQuery, pData[playerid][pAge]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`indoor` = '%d', ", cQuery, pData[playerid][pInDoor]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`inhouse` = '%d', ", cQuery, pData[playerid][pInHouse]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`inbiz` = '%d', ", cQuery, pData[playerid][pInBiz]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`posx` = '%f', ", cQuery, pData[playerid][pPosX]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`posy` = '%f', ", cQuery, pData[playerid][pPosY]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`posz` = '%f', ", cQuery, pData[playerid][pPosZ]+0.3);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`posa` = '%f', ", cQuery, pData[playerid][pPosA]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`interior` = '%d', ", cQuery, GetPlayerInterior(playerid));
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`world` = '%d', ", cQuery, GetPlayerVirtualWorld(playerid));

	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`health` = '%f', ", cQuery, pData[playerid][pHealth]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`armour` = '%f', ", cQuery, pData[playerid][pArmour]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`hunger` = '%d', ", cQuery, pData[playerid][pHunger]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`bladder` = '%d', ", cQuery, pData[playerid][pBladder]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`energy` = '%d', ", cQuery, pData[playerid][pEnergy]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`sick` = '%d', ", cQuery, pData[playerid][pSick]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`injured` = '%d', ", cQuery, pData[playerid][pInjured]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`InjuredTime` = '%d', ", cQuery, pData[playerid][pInjuredTime]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`duty` = '%d', ", cQuery, pData[playerid][pOnDuty]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`dutytime` = '%d', ", cQuery, pData[playerid][pOnDutyTime]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`faction` = '%d', ", cQuery, pData[playerid][pFaction]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`factionrank` = '%d', ", cQuery, pData[playerid][pFactionRank]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`FactionID` = '%d', ", cQuery, pData[playerid][pFactionID]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`factionlead` = '%d', ", cQuery, pData[playerid][pFactionLead]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`family` = '%d', ", cQuery, pData[playerid][pFamily]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`familyrank` = '%d', ", cQuery, pData[playerid][pFamilyRank]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`jail` = '%d', ", cQuery, pData[playerid][pJail]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`jail_time` = '%d', ", cQuery, pData[playerid][pJailTime]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`arrest` = '%d', ", cQuery, pData[playerid][pArrest]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`arrest_time` = '%d', ", cQuery, pData[playerid][pArrestTime]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`warn` = '%d', ", cQuery, pData[playerid][pWarn]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`job` = '%d', ", cQuery, pData[playerid][pJob]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`job2` = '%d', ", cQuery, pData[playerid][pJob2]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`jobtime` = '%d', ", cQuery, pData[playerid][pJobTime]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`sidejobtime` = '%d', ", cQuery, pData[playerid][pSideJobTime]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`exitjob` = '%d', ", cQuery, pData[playerid][pExitJob]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`taxitime` = '%d', ", cQuery, pData[playerid][pTaxiTime]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`mask` = '%d', ", cQuery, pData[playerid][pMask]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`helmet` = '%d', ", cQuery, pData[playerid][pHelmet]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`price1` = '%d', ", cQuery, pData[playerid][pPrice1]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`price2` = '%d', ", cQuery, pData[playerid][pPrice2]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`price3` = '%d', ", cQuery, pData[playerid][pPrice3]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`price4` = '%d', ", cQuery, pData[playerid][pPrice4]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`fishtool` = '%d', ", cQuery, pData[playerid][pFishTool]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`fish` = '%d', ", cQuery, pData[playerid][pFish]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`worm` = '%d', ", cQuery, pData[playerid][pWorm]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`idcard` = '%d', ", cQuery, pData[playerid][pIDCard]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`idcard_time` = '%d', ", cQuery, pData[playerid][pIDCardTime]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`drivelic` = '%d', ", cQuery, pData[playerid][pDriveLic]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`drivelic_time` = '%d', ", cQuery, pData[playerid][pDriveLicTime]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`hbemode` = '%d', ", cQuery, pData[playerid][pHBEMode]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`togpm` = '%d', ", cQuery, pData[playerid][pTogPM]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toglog` = '%d', ", cQuery, pData[playerid][pTogLog]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`togads` = '%d', ", cQuery, pData[playerid][pTogAds]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`togwt` = '%d', ", cQuery, pData[playerid][pTogWT]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`boost` = '%d', ", cQuery, pData[playerid][pBooster]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`boosttime` = '%d', ", cQuery, pData[playerid][pBoostTime]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`kepala` = '%d', ", cQuery, pData[playerid][pHead]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`perut` = '%d', ", cQuery, pData[playerid][pPerut]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`tangankanan` = '%d', ", cQuery, pData[playerid][pRHand]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`tangankiri` = '%d', ", cQuery, pData[playerid][pLHand]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`kakikanan` = '%d', ", cQuery, pData[playerid][pRFoot]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`kakikiri` = '%d', ", cQuery, pData[playerid][pLFoot]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`boombox` = '%d', ", cQuery, pData[playerid][pBoombox]);

	//lic
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`trucker` = '%d', ", cQuery, pData[playerid][pTruckerLic]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`trucker_lic` = '%d', ", cQuery, pData[playerid][pTruckerLicTime]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`sks` = '%d', ", cQuery, pData[playerid][pSksLic]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`sks_lic` = '%d', ", cQuery, pData[playerid][pSksLicTime]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`skck` = '%d', ", cQuery, pData[playerid][pSkckLic]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`skck_lic` = '%d', ", cQuery, pData[playerid][pSkckTime]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`airport` = '%d', ", cQuery, pData[playerid][pFlyLic]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`airport_lic` = '%d', ", cQuery, pData[playerid][pFlyLicTime]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`boat` = '%d', ", cQuery, pData[playerid][pBoatLic]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`boat_lic` = '%d', ", cQuery, pData[playerid][pBoatLicTime]);

	//Loadlunar
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`askpoint` = '%d', ", cQuery, pData[playerid][pAskPoint]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Suspected` = '%d', ", cQuery, pData[playerid][pSuspect]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`GetLocTimer` = '%d', ", cQuery, pData[playerid][pSuspectTimer]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`PhoneStatus` = '%d', ", cQuery, pData[playerid][pUsePhone]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`KurirDone` = '%d', ", cQuery, pData[playerid][pKurirEnd]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Kuota` = '%d', ", cQuery, pData[playerid][pKuota]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`WaktuDuty` = '%d', ", cQuery, pData[playerid][pDutyHour]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`RobDelay` = '%d', ", cQuery, pData[playerid][pRobTime]);

	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`tinggi` = '%d', ", cQuery, pData[playerid][pTinggi]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`berat` = '%d', ", cQuery, pData[playerid][pBerat]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`accent` = '%d', ", cQuery, pData[playerid][pAccent1]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`divisi` = '%d', ", cQuery, pData[playerid][pDivisi]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Warehouse` = '%d', ", cQuery, pData[playerid][pWarehouse]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`WarehouseTime` = '%d', ", cQuery, pData[playerid][pWarehouseTime]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery),  "%s`House` = '%d', ", cQuery, pData[playerid][pHouse]);

	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`rentveh` = '%d', ", cQuery, pData[playerid][pRents]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`fightstyle` = '%d', ", cQuery, pData[playerid][FightStyle]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`adminpoint` = '%d', ", cQuery, pData[playerid][pReportPoint]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`steamer` = '%d', ", cQuery, pData[playerid][pLiveSteam]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`Badge` = '%d', ", cQuery, pData[playerid][pBadge]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`diborgol` = '%d', ", cQuery, pData[playerid][pCuffed]);

	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`adminvisi` = '%d', ", cQuery, pData[playerid][pAdminDiv]);

	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`bpjs` = '%d', ", cQuery, pData[playerid][pBpjs]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`bpjs_lic` = '%d', ", cQuery, pData[playerid][pBpjsTime]);

	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`radiusobject` = '%d', ", cQuery, pData[playerid][ConfigObject]);

	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`GYMMember` = '%d|%d', ", cQuery, pData[playerid][pGYMMember], pData[playerid][pGYMMemberTime]);

	//bus
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`BusLevel` = '%f', ", cQuery, pData[playerid][pBusLevel]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`BusDelay` = '%f', ", cQuery, pData[playerid][pBusDelay]);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`BusStats` = '%d', ", cQuery, pData[playerid][pBusStats]);

	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`fps` = '%d', ", cQuery, pData[playerid][pFPSDisplay]);

	mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`last_login` = CURRENT_TIMESTAMP() WHERE `reg_id` = '%d'", cQuery, pData[playerid][pID]);
	mysql_tquery(g_SQL, cQuery);

	MySQL_SavePlayerToys(playerid);
	return 1;
}

ResetVariables(playerid)
{
	static const empty_player[E_PLAYERS];
	pData[playerid] = empty_player;

	pData[playerid][Pilkada] = 0;
	pData[playerid][pInDoor] = -1;
	pData[playerid][pInHouse] = -1;
	pData[playerid][pInBiz] = -1;
	pData[playerid][pFamily] = -1;
	pData[playerid][IsLoggedIn] = false;
	pData[playerid][pOnBuyToys] = false;
	EditClothing[playerid] = false;
	pData[playerid][pHealth] = 100.0;
	pData[playerid][pArmour] = 0.0;
	pData[playerid][pMaskID] = random(90000) + 10000;
	pData[playerid][pSpec] = -1;
	pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
	pData[playerid][pTarget] = INVALID_PLAYER_ID;

//	pData[playerid][pTransferName] = "None";
	pData[playerid][pFlareActive] = false;
	pData[playerid][pAdoActive] = false;
	pData[playerid][pNewsGuest] = INVALID_PLAYER_ID;
	pData[playerid][pFindEms] = INVALID_PLAYER_ID;
	Mobile[playerid] = INVALID_PLAYER_ID;
	pData[playerid][pCall] = INVALID_PLAYER_ID;
	pData[playerid][pKiller] = INVALID_PLAYER_ID;
	RecentAnim[playerid] = false;
	reportDelay[playerid] = 0;
	askDelay[playerid] = 0;

    AccountData[playerid][pInjuredTime] = 1200;
    AccountData[playerid][pInjured] = false;
	AccountData[playerid][pDead] = false;
	AccountData[playerid][pProgress] = 0;
	AccountData[playerid][pJetpack] = 0;

	AccountData[playerid][pHoldWeapon] = 0;
	AccountData[playerid][pUsedMagazine] = 0;

	pData[playerid][pOnDrag] = INVALID_PLAYER_ID;
    pData[playerid][pDraggedBy] = INVALID_PLAYER_ID;

	//farmer
    AccountData[playerid][pHarvest] = -1;

	pData[playerid][EditingPhone] = -1;
	EditingnsbID[playerid] = -1;
	pData[playerid][EditingSPEEDCAM] = -1;
	pData[playerid][EditingATMID] = -1;

	pData[playerid][gEditID] = -1;

	pData[playerid][pChainshaw] = 0;

	pData[playerid][pFill] = -1;

	pData[playerid][pMission] = -1;
	pData[playerid][pHauling] = -1;

	pData[playerid][pFacInvite] = -1;
	pData[playerid][pFacOffer] = -1;
	pData[playerid][pFamInvite] = -1;
	pData[playerid][pFamOffer] = -1;

	pData[playerid][pHBEMode] = 1;
	pData[playerid][pTargetid] = -1;

	pData[playerid][pModifing] = false;

	pData[playerid][pTargetVehicle] = -1;

	pData[playerid][pLoc] = -1;
	SetPVarInt(playerid, "GiveUptime", 0);

	pData[playerid][pMemberRob] = 0;
    pData[playerid][pRobMember] = 0;
    pData[playerid][pRobLeader] = 0;

	ResetVariableTazer(playerid);

	pData[playerid][pCar] = -1;

	//Rental
	pData[playerid][pRents] = -1;

	//edit
	pData[playerid][pEditRoadblock] = -1;
	editing_object[playerid] = INVALID_STREAMER_ID;
	pData[playerid][pSelectedSlot] = -1;

	//Modshop
	pvEdit[playerid] = 0;
	pvEditID[playerid] = 0;
	pvehEditID[playerid] = -1;

	//AntiCheat
	pData[playerid][pJetpack] = 0;
	pData[playerid][pLastUpdate] = 0;
	// pData[playerid][pArmorTime] = 0;
	// pData[playerid][pACTime] = 0;

	//Container
	pData[playerid][pSedangContainer] = 0;
	for(new a; a <= 6; a++)
	{
		DialogHauling[a] = false;
		DialogSaya[playerid][a] = false;
	}
	DestroyDynamicObject(TrailerContainer[GetPlayerVehicleID(playerid)]);
}

KickEx(playerid, time = 500)
{
	SetTimerEx("_KickPlayerDelayed", time, false, "i", playerid);
	return 1;
}

IsValidRoleplayName(const name[]) {
    if(!name[0] || strfind(name, "_") == -1)
        return 0;

    else for (new i = 0, len = strlen(name); i != len; i ++) {
    if((i == 0) && (name[i] < 'A' || name[i] > 'Z'))
            return 0;

        else if((i != 0 && i < len  && name[i] == '_') && (name[i + 1] < 'A' || name[i + 1] > 'Z'))
            return 0;

        else if((name[i] < 'A' || name[i] > 'Z') && (name[i] < 'a' || name[i] > 'z') && name[i] != '_' && name[i] != '.')
            return 0;
    }
    return 1;
}

IsValidName(const name[])
{
	new len = strlen(name);

	for(new ch = 0; ch != len; ch++)
	{
		switch(name[ch])
		{
			case 'A' .. 'Z', 'a' .. 'z', '0' .. '9', ']', '[', '(', ')', '_', '.': continue;
			default: return false;
		}
	}
	return true;
}

IsValidPassword(const name[])
{
	new len = strlen(name);

	for(new ch = 0; ch != len; ch++)
	{
		switch(name[ch])
		{
			case 'A' .. 'Z', 'a' .. 'z', '0' .. '9', ']', '[', '(', ')', '_', '.', '@', '#': continue;
			default: return false;
		}
	}
	return true;
}

IsValidNameUCP(const name[])
{
	new len = strlen(name);

	for(new ch = 0; ch != len; ch++)
	{
		switch(name[ch])
		{
			case 'A' .. 'Z', 'a' .. 'z', '0' .. '9': continue;
			default: return false;
		}
	}
	return true;
}

SetVehicleSirenState(vehicleid, newstate)
{
	//for(new i = 1, z = sizeof standart_vehicle; i < z; i++) if(standart_vehicle[i][vSpawnDelay] == 0) standart_vehicle[i][vSpawnDelay] = 600;
	// In case of invalid vehicleid
	if(vehicleid < 0 || vehicleid > MAX_VEHICLES - 1) return 0;

	// In case of invalid state value. SIREN_STATE_ON is treated as INVALID, because
	// there is no possibility to turn the siren on yet.
	if(newstate != SIREN_STATE_OFF && newstate != SIREN_STATE_NOT_INSTALLED) return 0;

	// If current siren state is the same as a new one
	if(GetVehicleParamsSirenState(vehicleid) == newstate) return 0;

	// Get info about vehicle
	new Float:x,Float:y,Float:z,Float:a, // to store position
		modelid = GetVehicleModel(vehicleid); // vehicle's modelid
	GetVehiclePos(vehicleid, x,y,z);
	GetVehicleZAngle(vehicleid, a);

	// If vehicle is "destroyable"
	if(DestroyVehicle(vehicleid))
	{
		if(IsSAPDCar(vehicleid))
		{
			// Re-create a static vehicle
			CreateVehicle(modelid, x,y,z,a,
				0, 1,
				120000,
				newstate == SIREN_STATE_NOT_INSTALLED ? 0 : 1
			);
		}
		else
		{
			// Re-create a vehicle
			CreateVehicle(modelid, x,y,z,a,
				0, 1,
				120000,
				newstate == SIREN_STATE_NOT_INSTALLED ? 0 : 1
			);
		}
		return 1;
	}
	return 0;
}

GetFacName(type)
{
    static
        str[24];

    switch (type)
    {
        case 1: str = "San Andreas Police";
        case 2: str = "San Andreas Goverment";
		case 3: str = "San Andreas Medic";
		case 4: str = "San Andreas News";
		case 5: str = "San Andreas Lounge";
		case 6: str = "San Andreas Maxim";
		case 7: str = "San Andreas Mechanic";
        default: str = "None";
    }
    return str;
}

GetVipName(type)
{
    static
        str[24];

    switch (type)
    {
        case 1: str = "Reguler";
        case 2: str = "Silver";
		case 3: str = "Platinum";
		case 4: str = "Gold Vip";
		case 5: str = "Diamond Vip";
		case 6: str = "Master Vip";
        default: str = "None";
    }
    return str;
}

GetBoost(type)
{
    static
        str[24];

    switch (type)
    {
        case 1: str = "Active";
        default: str = "None";
    }
    return str;
}

/*SetupPlayerTable()
{
	mysql_tquery(g_SQL, "CREATE TABLE IF NOT EXISTS `players` (`id` int(11) NOT NULL AUTO_INCREMENT,`username` varchar(24) NOT NULL,`password` char(64) NOT NULL,`salt` char(16) NOT NULL,`kills` mediumint(8) NOT NULL DEFAULT '0',`deaths` mediumint(8) NOT NULL DEFAULT '0',`x` float NOT NULL DEFAULT '0',`y` float NOT NULL DEFAULT '0',`z` float NOT NULL DEFAULT '0',`angle` float NOT NULL DEFAULT '0',`interior` tinyint(3) NOT NULL DEFAULT '0', PRIMARY KEY (`id`), UNIQUE KEY `username` (`username`))");
	return 1;
}*/

//----------[ Anti-Cheat Native ]------
stock GetServerTimeString()
{
	new AmPm[3], TimeStr[16], mn, hr, sec;
	gettime(hr, mn, sec);

	if(hr >= 0 && hr <= 11) AmPm = "AM";
	else if(hr >= 12 && hr <= 23) AmPm = "PM";

	format(TimeStr,sizeof(TimeStr),"%02d:%02d:%02d %s", hr, mn, sec, AmPm);
	return TimeStr;
}

//Anti Money Hack
stock GiveMoney(playerid, amount, reason[] = "unknown")
{
	Inventory_Add(playerid, "Money", 1212, amount);

	#if defined DISCORD
		DCC_SendChannelMessage(DCC_Channel:DCC_FindChannelById("1276226906655555624"), sprintf("[%s] Uang %s bertambah sebesar $%i. (T: $%i) (R: %s). ", GetServerTimeString(), ReturnName(playerid), amount, GetMoney(playerid), reason));
	#endif
    return 1;
}

stock TakeMoney(playerid, amount, reason[] = "unknown")
{
	Inventory_Remove(playerid, "Money", amount);

	#if defined DISCORD
		DCC_SendChannelMessage(DCC_Channel:DCC_FindChannelById("1276226906655555624"), sprintf("[%s] Uang %s berkurang sebesar $%i. (T: $%i) (R: %s). ~", GetServerTimeString(), ReturnName(playerid), amount, GetMoney(playerid), reason));
	#endif
	return 1;
}

//Anti Health and Armour Hack
stock SetArmour(playerid, Float:armour)
{
	if (IsPlayerInEvent(playerid))
    	return 1;

	AccountData[playerid][pACTime] = gettime() + 5;
	AccountData[playerid][pArmorTime] = gettime() + 5;
    AccountData[playerid][pArmour] = armour;

    if(AccountData[playerid][pArmour] > 100.0)
        AccountData[playerid][pArmour] = 100.0;

    else if(AccountData[playerid][pArmour] <= 0.0)
        AccountData[playerid][pArmour] = 0.0;

	if(AccountData[playerid][pArmour] > 0.0)
	{
		SetPlayerAttachedObject(playerid, 9, 19515, 1, 0.091999, 0.036000, 0.011000, 0.0, 0.0, 0.0,
			1.00, 1.115, 1.00, 0xFF1B1C1B);
	}
	else if(AccountData[playerid][pArmour] < 1.0)
	{
		RemovePlayerAttachedObject(playerid, 9);
	}

    SetPlayerArmour(playerid, AccountData[playerid][pArmour]);
    return 1;
}

stock SetHealth(playerid, Float:health)
{
	if (IsPlayerInEvent(playerid))
    	return 1;

	new Float:max_health;

	if(AccountData[playerid][pFaction] == 1) max_health = 150.0;
	else max_health = 100.0;
    AccountData[playerid][pHealth] = health;

	if(health <= 10) SetPlayerWeaponSkill(playerid, NORMAL_SKILL);
	else if(health >= 11.0 && health <= 30.0) SetPlayerWeaponSkill(playerid, MEDIUM_SKILL);
	else SetPlayerWeaponSkill(playerid, FULL_SKILL);

    if(AccountData[playerid][pHealth] > max_health)
    {
       	AccountData[playerid][pHealth] = max_health;
        SetPlayerHealth(playerid, max_health);
    }
    else if(AccountData[playerid][pHealth] <= 5.0)
    {
		/*if(!PlayerData[playerid][pDead] && PlayerData[playerid][pInjured])
		{
			SetPlayerHospital(playerid);
		}
		else
		{*/
		AccountData[playerid][pHealth] = 1.0;
		SetPlayerHealth(playerid, 1.0);

		if(!AccountData[playerid][pInjured]) SetPlayerInjured(playerid, INVALID_PLAYER_ID, WEAPON_COLLISION);
		//}
    }

    SetPlayerHealth(playerid, AccountData[playerid][pHealth]);
    return 1;
}
Float:GetHealth(playerid)
{
    return AccountData[playerid][pHealth];
}
Float:GetArmour(playerid)
{
    return AccountData[playerid][pArmour];
}

IsAHaulTruck(vehicleid)
{
	switch(GetVehicleModel(vehicleid))
	{
	    case 515, 514, 403, 498, 499, 609: return 1;
	    default: return 0;
	}

	return 0;
}

ReturnWeaponName(weaponid)
{
    new weapon[22];
    switch(weaponid)
    {
        case 0: weapon = "Fist";
        case 18: weapon = "Molotov Cocktail";
        case 44: weapon = "Night Vision Goggles";
        case 45: weapon = "Thermal Goggles";
        case 54: weapon = "Fall";
        default: GetWeaponName(weaponid, weapon, sizeof(weapon));
    }
    return weapon;
}

//----------[ Admin Native ]----------
GetStaffRank(playerid)
{
	new name[40];
	if(pData[playerid][pAdmin] == 1)
	{
		name = ""DARK_E"The Helper";
	}
	else if(pData[playerid][pAdmin] == 2)
	{
		name = ""DARK_E"Volunteer";
	}
	else if(pData[playerid][pAdmin] == 3)
	{
		name = ""DARK_E"Helper";
	}
	else if(pData[playerid][pAdmin] == 4)
	{
		name = ""DARK_E"Staff";
	}
	else if(pData[playerid][pAdmin] == 5)
	{
		name = ""DARK_E"Administrator";
	}
	else if(pData[playerid][pAdmin] == 6)
	{
		name = ""DARK_E"High Admin";
	}
	else if(pData[playerid][pAdmin] == 7)
	{
		name = ""DARK_E"Head Admin";
	}
	else if(pData[playerid][pAdmin] == 8)
	{
		name = ""SBLUE_E"Management";
	}
	else if(pData[playerid][pAdmin] == 9)
	{
		name = ""SBLUE_E"Co Owner";
	}
	else if(pData[playerid][pAdmin] == 10)
	{
		name = ""SBLUE_E"Owner";
	}
	else
	{
		name = "None";
	}
	return name;
}

stock GetAdminDivision(val)
{
	new dstring[28];

	switch(val)
	{
		case 1:
		{
			dstring = "Whitelist";
		}
		case 2:
		{
			dstring = "Secret Admin";
		}
		case 3:
		{
			dstring = "Request & Report";
		}
		case 4:
		{
			dstring = "Mapper";
		}
		case 5:
		{
			dstring = "Developer";
		}
		default:
		{
			dstring = "Basic Admin";
		}
	}
	return dstring;
}

SendStaffMessage(color, const str[], {Float,_}:...)
{
    static
        args,
        start,
        end,
        string[144]
    ;
    #emit LOAD.S.pri 8
    #emit STOR.pri args

    if(args > 8)
    {
        #emit ADDR.pri str
        #emit STOR.pri start

        for (end = start + (args - 8); end > start; end -= 4)
        {
            #emit LREF.pri end
            #emit PUSH.pri
        }
        #emit PUSH.S str
        #emit PUSH.C 144
        #emit PUSH.C string

        #emit LOAD.S.pri 8
        #emit ADD.C 4
        #emit PUSH.pri

        #emit SYSREQ.C format
        #emit LCTRL 5
        #emit SCTRL 4

        foreach (new i : Player)
        {
            if(pData[i][pAdmin] >= 1 || pData[i][pHelper] >= 1)
			{
                SendClientMessageEx(i, color, "{B22222}AdmCmd: %s", string);
            }
        }
        return 1;
    }
    foreach (new i : Player)
    {
        if(pData[i][pAdmin] >= 1 || pData[i][pHelper] >= 1)
		{
            SendClientMessageEx(i, color, "{B22222}AdmCmd: %s", string);
        }
    }
    return 1;
}

SendAdminMessage(color, const str[], {Float,_}:...)
{
    static
        args,
        start,
        end,
        string[144]
    ;
    #emit LOAD.S.pri 8
    #emit STOR.pri args

    if(args > 8)
    {
        #emit ADDR.pri str
        #emit STOR.pri start

        for (end = start + (args - 8); end > start; end -= 4)
        {
            #emit LREF.pri end
            #emit PUSH.pri
        }
        #emit PUSH.S str
        #emit PUSH.C 144
        #emit PUSH.C string

        #emit LOAD.S.pri 8
        #emit ADD.C 4
        #emit PUSH.pri

        #emit SYSREQ.C format
        #emit LCTRL 5
        #emit SCTRL 4

        foreach (new i : Player)
        {
            if(pData[i][pAdmin] >= 1 /*&& !pData[i][pDisableAdmin]*/) {
				SendClientMessage(i, color, string);
            }
        }
        return 1;
    }
    foreach (new i : Player)
    {
        if(pData[i][pAdmin] >= 1 /*&& !pData[i][pDisableAdmin]*/) {
			SendClientMessage(i, color, string);
        }
    }
    return 1;
}

stock SendAdminDutyMessage(color, const str[], {Float,_}:...)
{
	static
	    args,
	    start,
	    end,
	    string[144]
	;
	#emit LOAD.S.pri 8
	#emit STOR.pri args

	if (args > 8)
	{
		#emit ADDR.pri str
		#emit STOR.pri start

	    for (end = start + (args - 8); end > start; end -= 4)
		{
	        #emit LREF.pri end
	        #emit PUSH.pri
		}
		#emit PUSH.S str
		#emit PUSH.C 144
		#emit PUSH.C string

		#emit LOAD.S.pri 8
		#emit ADD.C 4
		#emit PUSH.pri

		#emit SYSREQ.C format
		#emit LCTRL 5
		#emit SCTRL 4

        foreach (new i : Player) if(AccountData[i][pSpawned] && AccountData[i][pAdminDuty])
		{
			if (AccountData[i][pAdmin] >= 1)
			{
  				SendClientMessage(i, color, string);
			}
		}
		return 1;
	}
	foreach (new i : Player) if(AccountData[i][pSpawned])
	{
		if (AccountData[i][pAdmin] >= 1 && AccountData[i][pAdminDuty])
		{
			SendClientMessage(i, color, str);
		}
	}
	return 1;
}

SendAnticheat(color, const str[], {Float,_}:...)
{
    static
        args,
        start,
        end,
        string[144]
    ;
    #emit LOAD.S.pri 8
    #emit STOR.pri args

    if(args > 8)
    {
        #emit ADDR.pri str
        #emit STOR.pri start

        for (end = start + (args - 8); end > start; end -= 4)
        {
            #emit LREF.pri end
            #emit PUSH.pri
        }
        #emit PUSH.S str
        #emit PUSH.C 144
        #emit PUSH.C string

        #emit LOAD.S.pri 8
        #emit ADD.C 4
        #emit PUSH.pri

        #emit SYSREQ.C format
        #emit LCTRL 5
        #emit SCTRL 4

        foreach (new i : Player)
        {
            if(pData[i][pAdmin] >= 1 || pData[i][pHelper] >= 1) {
                SendClientMessageEx(i, color, "[ANTICHEAT] "YELLOW_E"%s", string);
            }
        }
        return 1;
    }
    foreach (new i : Player)
    {
        if(pData[i][pAdmin] >= 1 || pData[i][pHelper] >= 1) {
            SendClientMessageEx(i, color, "[ANTICHEAT] "YELLOW_E"%s", string);
        }
    }
    return 1;
}

StaffCommandLog(const command[], adminid, player = INVALID_PLAYER_ID, logstr[] = '*')
{
	// Set the logging message to be correct
	new logStrEscaped[128], query[512];
	if(logstr[0] == '*')
		logStrEscaped = "*", printf("AdminCommandLog: logstr detected as unnecessary, logStrEscaped = '%s' (must be '*')", logStrEscaped);
	else
		mysql_escape_string(logstr, logStrEscaped), printf("AdminCommandLog: logstr detected necessary, escaped from '%s' to '%s'", logstr, logStrEscaped);

	if(player != INVALID_PLAYER_ID)
	{
		// The action involves a player, get their name
		mysql_format(g_SQL, query, sizeof(query), "INSERT INTO logstaff (command,admin,adminid,player,playerid,str,time) VALUES('%s','%s(%s)',%d,'%s',%d,'%s',UNIX_TIMESTAMP())", command, pData[adminid][pName], pData[adminid][pAdminname], pData[adminid][pID], pData[player][pName], pData[player][pID], logStrEscaped);
	}
	else
	{
		mysql_format(g_SQL, query, sizeof(query), "INSERT INTO logstaff (command,admin,adminid,str,time) VALUES('%s','%s(%s)',%d,'%s',UNIX_TIMESTAMP())", command, pData[adminid][pName], pData[adminid][pAdminname], pData[adminid][pID], logStrEscaped);
	}

	// Send the query!
	mysql_tquery(g_SQL, query);
	return 1;
}

//----------[ VIP Native ]----------
GetVipRank(playerid)
{
	new name[40];
	if(pData[playerid][pVip] == 1)
	{
		name = ""GREEN_E"Basic";
	}
	else if(pData[playerid][pVip] == 2)
	{
		name = ""GREEN_E"Advanced";
	}
	else if(pData[playerid][pVip] == 3)
	{
		name = ""GREEN_E"Professional";
	}
	else if(pData[playerid][pVip] == 4)
	{
		name = ""GREEN_E"Lifetime";
	}
	else
	{
		name = "None";
	}
	return name;
}


//----------[ Faction Native ]----------
stock RemoveAlpha(color) {
    return (color & ~0xFF);
}

SetFactionColor(playerid)
{
    new factionid = pData[playerid][pFaction];

    if(factionid == 1)
	{
		SetPlayerColor(playerid, COLOR_BLUE);
	}
	else if(factionid == 2)
	{
		SetPlayerColor(playerid, COLOR_LBLUE);
	}
	else if(factionid == 3)
	{
		SetPlayerColor(playerid, COLOR_PINK2);
	}
	else if(factionid == 4)
	{
		SetPlayerColor(playerid, COLOR_ORANGE2);
	}
	else if(factionid == 5)
	{
		SetPlayerColor(playerid, COLOR_ORANGE);
	}
	else if(factionid == 7)
	{
		SetPlayerColor(playerid, COLOR_IVORY);
	}
	else
	{
		SetPlayerColor(playerid, COLOR_WHITE);
	}
	return 1;
}

GetFactionRank(playerid)
{
	new rank[256];
	if(pData[playerid][pFaction] == 1)
	{
        if(pData[playerid][pFactionRank] == 1)
        {
            rank = "ABRIPTU";
        }
        else if(pData[playerid][pFactionRank] == 2)
        {
            rank = "ABRIPPOL";
        }
        else if(pData[playerid][pFactionRank] == 3)
        {
            rank = "BRIPDA";
        }
        else if(pData[playerid][pFactionRank] == 4)
        {
            rank = "BRIPTU";
        }
        else if(pData[playerid][pFactionRank] == 5)
        {
            rank = "AIPDA";
        }
        else if(pData[playerid][pFactionRank] == 6)
        {
            rank = "AIPTU";
        }
        else if(pData[playerid][pFactionRank] == 7)
        {
            rank = "IPDA";
        }
        else if(pData[playerid][pFactionRank] == 8)
        {
            rank = "IPTU";
        }
        else if(pData[playerid][pFactionRank] == 9)
        {
            rank = "AKP";
        }
        else if(pData[playerid][pFactionRank] == 10)
        {
            rank = "AKBP";
        }
        else if(pData[playerid][pFactionRank] == 11)
        {
            rank = "BRIGJEN";
        }
        else if(pData[playerid][pFactionRank] == 12)
        {
            rank = "KOMJEN";
        }
        else if(pData[playerid][pFactionRank] == 13)
        {
            rank = "JENDRAL";
        }
        else
        {
            rank = "Citezen";
		}
	}
  	if(pData[playerid][pFaction] == 2)
	{
		if(pData[playerid][pFactionRank] == 1)
        {
            rank = "Driver";
        }
        else if(pData[playerid][pFactionRank] == 2)
        {
            rank = "Bodyguard";
        }
        else if(pData[playerid][pFactionRank] == 3)
        {
            rank = "Secretary";
        }
        else if(pData[playerid][pFactionRank] == 4)
        {
            rank = "Licensor";
        }
        else if(pData[playerid][pFactionRank] == 5)
        {
            rank = "Treasurer";
        }
        else if(pData[playerid][pFactionRank] == 6)
        {
            rank = "Lawyer";
        }
        else if(pData[playerid][pFactionRank] == 7)
        {
            rank = "Minister of Law";
        }
        else if(pData[playerid][pFactionRank] == 8)
        {
            rank = "Minister of Religion";
        }
        else if(pData[playerid][pFactionRank] == 9)
        {
            rank = "Governor's Staff";
        }
        else if(pData[playerid][pFactionRank] == 10)
        {
            rank = "Secretary Regional";
        }
        else if(pData[playerid][pFactionRank] == 11)
        {
            rank = "Regional People's Representative";
        }
        else if(pData[playerid][pFactionRank] == 12)
        {
            rank = "Deputy Governor";
        }
        else if(pData[playerid][pFactionRank] == 13)
        {
            rank = "Governor";
        }
		else
		{
			rank = "Citezen";
		}
	}
	if(pData[playerid][pFaction] == 3)
	{
		if(pData[playerid][pFactionRank] == 1)
        {
            rank = "Magang";
        }
        else if(pData[playerid][pFactionRank] == 2)
        {
            rank = "Senior Resident";
        }
        else if(pData[playerid][pFactionRank] == 3)
        {
            rank = "Fellow";
        }
        else if(pData[playerid][pFactionRank] == 4)
        {
            rank = "Attending Physician";
        }
        else if(pData[playerid][pFactionRank] == 5)
        {
            rank = "Doktor";
        }
        else if(pData[playerid][pFactionRank] == 6)
        {
            rank = "Medical Director";
        }
        else if(pData[playerid][pFactionRank] == 7)
        {
            rank = "Executive Assistant";
        }
        else if(pData[playerid][pFactionRank] == 8)
        {
            rank = "Hospital Executive";
        }
        else if(pData[playerid][pFactionRank] == 9)
        {
            rank = "Division Chief";
        }
        else if(pData[playerid][pFactionRank] == 10)
        {
            rank = "Assistant Chief of Medical";
        }
        else if(pData[playerid][pFactionRank] == 11)
        {
            rank = "Deputy Chief of Medical";
        }
        else if(pData[playerid][pFactionRank] == 12)
        {
            rank = "Chief of Medical";
        }
        else if(pData[playerid][pFactionRank] == 13)
        {
            rank = "Commissioner";
        }
        else
        {
            rank = "Citezen";
		}
	}
  	if(pData[playerid][pFaction] == 4)
	{
		if(pData[playerid][pFactionRank] == 1)
        {
            rank = "Intership";
        }
        else if(pData[playerid][pFactionRank] == 2)
        {
            rank = "Staff";
        }
        else if(pData[playerid][pFactionRank] == 3)
        {
            rank = "Senior Staff";
        }
        else if(pData[playerid][pFactionRank] == 4)
        {
            rank = "Supervisor I";
        }
        else if(pData[playerid][pFactionRank] == 5)
        {
            rank = "Supervisor II";
        }
        else if(pData[playerid][pFactionRank] == 6)
        {
            rank = "Head of Radio";
        }
        else if(pData[playerid][pFactionRank] == 7)
        {
            rank = "Head of OS";
        }
        else if(pData[playerid][pFactionRank] == 8)
        {
            rank = "Manager";
        }
        else if(pData[playerid][pFactionRank] == 9)
        {
            rank = "Chief of SAN";
        }
        else if(pData[playerid][pFactionRank] == 10)
        {
            rank = "Vice CEO";
        }
        else if(pData[playerid][pFactionRank] == 11)
        {
            rank = "Chief Executive Officer";
        }
        else if(pData[playerid][pFactionRank] == 12)
        {
            rank = "Vice Commissioner";
        }
        else if(pData[playerid][pFactionRank] == 13)
        {
            rank = "Commissioner";
        }
        else
        {
            rank = "Citezen";
		}
	}
	if(pData[playerid][pFaction] == 5)
	{
		if(pData[playerid][pFactionRank] == 1)
        {
            rank = "Intership";
        }
        else if(pData[playerid][pFactionRank] == 2)
        {
            rank = "Staff";
        }
        else if(pData[playerid][pFactionRank] == 3)
        {
            rank = "Senior Staff";
        }
        else if(pData[playerid][pFactionRank] == 4)
        {
            rank = "Supervisor I";
        }
        else if(pData[playerid][pFactionRank] == 5)
        {
            rank = "Supervisor II";
        }
        else if(pData[playerid][pFactionRank] == 6)
        {
            rank = "Head of Radio";
        }
        else if(pData[playerid][pFactionRank] == 7)
        {
            rank = "Head of OS";
        }
        else if(pData[playerid][pFactionRank] == 8)
        {
            rank = "Asistan Chief";
        }
        else if(pData[playerid][pFactionRank] == 9)
        {
            rank = "Chief of SAN";
        }
        else if(pData[playerid][pFactionRank] == 10)
        {
            rank = "Vice CEO";
        }
        else if(pData[playerid][pFactionRank] == 11)
        {
            rank = "Chief Executive Officer";
        }
        else if(pData[playerid][pFactionRank] == 12)
        {
            rank = "Asisten Manager";
        }
        else if(pData[playerid][pFactionRank] == 13)
        {
            rank = "Manager";
        }
        else
        {
            rank = "Citezen";
		}
	}
  	if(pData[playerid][pFaction] == 7)
	{
		if(pData[playerid][pFactionRank] == 1)
        {
            rank = "Intership";
        }
        else if(pData[playerid][pFactionRank] == 2)
        {
            rank = "magang";
        }
        else if(pData[playerid][pFactionRank] == 3)
        {
            rank = "junior";
        }
        else if(pData[playerid][pFactionRank] == 4)
        {
            rank = "junior staff";
        }
        else if(pData[playerid][pFactionRank] == 5)
        {
            rank = "senior";
        }
        else if(pData[playerid][pFactionRank] == 6)
        {
            rank = "senior staff";
        }
        else if(pData[playerid][pFactionRank] == 7)
        {
            rank = "Staff";
        }
        else if(pData[playerid][pFactionRank] == 8)
        {
            rank = "staff senior";
        }
        else if(pData[playerid][pFactionRank] == 9)
        {
            rank = "head mechanic";
        }
        else if(pData[playerid][pFactionRank] == 10)
        {
            rank = "service cordinator";
        }
        else if(pData[playerid][pFactionRank] == 11)
        {
            rank = "assisten manager";
        }
        else if(pData[playerid][pFactionRank] == 12)
        {
            rank = "manager";
        }
        else if(pData[playerid][pFactionRank] == 13)
        {
            rank = "Ceo Mechanic";
        }
        else
        {
            rank = "Citezen";
		}
	}
	return rank;
}

SetPlayerArrest(playerid, cellid)
{
	if(cellid == 1)
	{
		SetPlayerPositionEx(playerid, -682.31,734.60,836.99,265.26, 2000);
	}
	else if(cellid == 2)
	{
		SetPlayerPositionEx(playerid, -682.50,729.63,836.99,270.39, 2000);
	}
	else if(cellid == 3)
	{
		SetPlayerPositionEx(playerid, -682.94,724.97,836.99,273.09, 2000);
	}
	else if(cellid == 4)
	{
		SetPlayerPositionEx(playerid, -682.61,719.95,836.99,286.88, 2000);
	}
	SetPlayerVirtualWorld(playerid, 0);
	SetPlayerInterior(playerid, 1);
	ShowPlayerDialog(playerid, -1, DIALOG_STYLE_LIST, "Close", "Close", "Close", "Close");
	SetPlayerWantedLevel(playerid, 0);
	PlayerPlaySound(playerid, 1186, 0, 0, 0);
    ResetPlayerWeapons(playerid);
    SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
}

SendFactionMessage(factionid, color, const str[], {Float,_}:...)
{
    static
        args,
        start,
        end,
        string[144]
    ;
    #emit LOAD.S.pri 8
    #emit STOR.pri args

    if(args > 12)
    {
        #emit ADDR.pri str
        #emit STOR.pri start

        for (end = start + (args - 12); end > start; end -= 4)
        {
            #emit LREF.pri end
            #emit PUSH.pri
        }
        #emit PUSH.S str
        #emit PUSH.C 144
        #emit PUSH.C string
        #emit PUSH.C args

        #emit SYSREQ.C format
        #emit LCTRL 5
        #emit SCTRL 4

        foreach (new i : Player) if(pData[i][pFaction] == factionid /*&& !pData[i][pDisableFaction]*/) {
                SendClientMessage(i, color, string);
        }
        return 1;
    }
    foreach (new i : Player) if(pData[i][pFaction] == factionid /*&& !pData[i][pDisableFaction]*/) {
        SendClientMessage(i, color, str);
    }
    return 1;
}

FormatRadio(playerid, text[])
{
    new replace[128];
    format(replace, sizeof(replace), text);

    strreplace(replace, "@", sprintf("%d", AccountData[playerid][pBadge]));
    strreplace(replace, "~", sprintf("%s", AccountData[playerid][pUnit]));
    return replace;
}

//----------[ Family Native]----------
GetFamilyRank(playerid)
{
	new rank[24];
	if(pData[playerid][pFamily] != -1)
	{
		if(pData[playerid][pFamilyRank] == 1)
		{
			rank = "Outsider(1)";
		}
		else if(pData[playerid][pFamilyRank] == 2)
		{
			rank = "Associate(2)";
		}
		else if(pData[playerid][pFamilyRank] == 3)
		{
			rank = "Soldier(3)";
		}
		else if(pData[playerid][pFamilyRank] == 4)
		{
			rank = "Advisor(4)";
		}
		else if(pData[playerid][pFamilyRank] == 5)
		{
			rank = "UnderBoss(5)";
		}
		else if(pData[playerid][pFamilyRank] == 6)
		{
			rank = "GodFather(6)";
		}
		else
		{
			rank = "None";
		}
	}
	else
	{
		rank = "None";
	}
	return rank;
}

SendFamilyMessage(familyid, color, const str[], {Float,_}:...)
{
    static
        args,
        start,
        end,
        string[144]
    ;
    #emit LOAD.S.pri 8
    #emit STOR.pri args

    if(args > 12)
    {
        #emit ADDR.pri str
        #emit STOR.pri start

        for (end = start + (args - 12); end > start; end -= 4)
        {
            #emit LREF.pri end
            #emit PUSH.pri
        }
        #emit PUSH.S str
        #emit PUSH.C 144
        #emit PUSH.C string
        #emit PUSH.C args

        #emit SYSREQ.C format
        #emit LCTRL 5
        #emit SCTRL 4

        foreach (new i : Player) if(pData[i][pFamily] == familyid /*&& !pData[i][pDisableFaction]*/) {
                SendClientMessage(i, color, string);
        }
        return 1;
    }
    foreach (new i : Player) if(pData[i][pFamily] == familyid /*&& !pData[i][pDisableFaction]*/) {
        SendClientMessage(i, color, str);
    }
    return 1;
}

//----------[ Job Native ]----------
GetJobName(type)
{
    static
        str[24];

    switch (type)
    {
        case 1: str = "Taxi Driver";
        case 2: str = "Mechanic";
		case 3: str = "Lumber Jack";
		case 4: str = "Trucker";
		case 5: str = "Miner";
		case 6: str = "Production";
		case 7: str = "Farmer";
		case 8: str = "Kurir";
		case 12: str = "Smuggler";
        default: str = "Freelane";
    }
    return str;
}

IsAtJob(playerid)
{
	if(pData[playerid][pCP] == 1 || pData[playerid][pCP] == 3 || pData[playerid][pCP] == 4 || pData[playerid][pCP] == 5 || pData[playerid][pCP] == 10 || pData[playerid][pCP] == 12
		|| pData[playerid][pCP] == 6 || pData[playerid][pCP] == 7 || pData[playerid][pCP] == 8 || pData[playerid][pSideJob] > 0)
		return 1;

	return 0;
}

//-----------[ Player Native ]----------
GetID(const name[])
{
	foreach(new i : Player)
	{
		if(!strcmp(name, pData[i][pName]))
			return i;
	}
	return -1;
}



DisplayStats(playerid, p2)
{
	new gstr[1024], header[512], scoremath = ((pData[p2][pLevel])*8), fac[24], fid = pData[p2][pFamily];
	header = "";
	gstr = "";

	if(pData[p2][pFaction] == 1)
	{
		fac = "Police Nexus";
	}
	else if(pData[p2][pFaction] == 2)
	{
		fac = "Pemerintahan Nexus";
	}
	else if(pData[p2][pFaction] == 3)
	{
		fac = "Medical Nexus";
	}
	else if(pData[p2][pFaction] == 4)
	{
		fac = "News Nexus";
	}
	else if(pData[p2][pFaction] == 5)
	{
		fac = "Lounge Nexus";
	}
	else if(pData[p2][pFaction] == 6)
	{
		fac = "Maxim Nexus";
	}
	else if(pData[p2][pFaction] == 7)
	{
		fac = "Mechanic Nexus";
	}
	else
	{
		fac = "Freelane";
	}

	new pstatus[36];
	if(pData[p2][pUsePhone] == 1)
	{
		format(pstatus, 36, "{7fff00}Online{ffffff}");
	}
	else
	{
		format(pstatus, 36, "{ff0000}Offline{ffffff}");
	}

	new atext[512];

	new boost = pData[playerid][pBooster];
	if(boost == 1)
	{
		atext = "{7fff00}Yes";
	}
	else
	{
		atext = "{ff0000}No";
	}

	new fname[128];
	if(fid != -1)
	{
		format(fname, 128, fData[fid][fName]);
	}
	else
	{
		format(fname, 128, "N/A");
	}
	new meme[500];
	if(pData[p2][pVip] == 1)
	{
		meme = "{7fff00}Aktif";
	}
	else if(pData[p2][pVip] == 2)
	{
		meme = "{7fff00}Aktif";
	}
	else if(pData[p2][pVip] == 3)
	{
		meme = "{7fff00}Aktif";
	}
	else if(pData[p2][pVip] == 4)
	{
		meme = "{7fff00}Aktif";
	}
	else
	{
		meme = ""RED_E"Habis";
	}
	new jembut[40];
	if(pData[p2][pLevel] > 1)
	{
		jembut = "Warga Baru";
	}
	if(pData[p2][pLevel] > 2)
	{
		jembut = "Starty I";
	}
	if(pData[p2][pLevel] > 3)
	{
		jembut = "Starty II";
	}
	if(pData[p2][pLevel] > 4)
	{
		jembut = "Midly I";
	}
	if(pData[p2][pLevel] > 5)
	{
		jembut = "Midly II";
	}
	if(pData[p2][pLevel] > 6)
	{
		jembut = "Nowee I";
	}
	if(pData[p2][pLevel] > 7)
	{
		jembut = "Nowee II";
	}
	if(pData[p2][pLevel] > 8)
	{
		jembut = "Naudie I";
	}
	if(pData[p2][pLevel] > 9)
	{
		jembut = "Naudie II";
	}
	if(pData[p2][pLevel] > 10)
	{
		jembut = "Goodie I";
	}
	if(pData[p2][pLevel] > 15)
	{
		jembut = "Goodie II";
	}
	if(pData[p2][pLevel] > 16)
	{
		jembut = "Calmy I";
	}
	if(pData[p2][pLevel] > 17)
	{
		jembut = "Calmy II";
	}
	if(pData[p2][pLevel] > 18)
	{
		jembut = "Rainy I";
	}
	if(pData[p2][pLevel] > 19)
	{
		jembut = "Rainy II";
	}
	if(pData[p2][pLevel] > 20)
	{
		jembut = "Weedy I";
	}
	if(pData[p2][pLevel] > 21)
	{
		jembut = "Weedy II";
	}
	if(pData[p2][pLevel] > 22)
	{
		jembut = "Masty I";
	}
	if(pData[p2][pLevel] > 23)
	{
		jembut = "Masty II";
	}
	if(pData[p2][pLevel] > 24)
	{
		jembut = "Xeny I";
	}
	if(pData[p2][pLevel] > 25)
	{
		jembut = "Xeny II";
	}
	if(pData[p2][pLevel] > 26)
	{
		jembut = "Loyee I";
	}
	if(pData[p2][pLevel] > 27)
	{
		jembut = "Loyee II";
	}
	if(pData[p2][pLevel] > 28)
	{
		jembut = "Wasy I";
	}
	if(pData[p2][pLevel] > 29)
	{
		jembut = "Wasy II";
	}
	if(pData[p2][pLevel] > 30)
	{
		jembut = "Maestry I";
	}
	if(pData[p2][pLevel] > 31)
	{
		jembut = "Maestry II";
	}
	if(pData[p2][pLevel] > 32)
	{
		jembut = "Cloudie I";
	}
	if(pData[p2][pLevel] > 33)
	{
		jembut = "Cloudie II";
	}
	if(pData[p2][pLevel] > 34)
	{
		jembut = "Middie I";
	}
	if(pData[p2][pLevel] > 35)
	{
		jembut = "Middie II";
	}
	if(pData[p2][pLevel] > 36)
	{
		jembut = "Lancy I";
	}
	if(pData[p2][pLevel] > 37)
	{
		jembut = "Lancy II";
	}
	if(pData[p2][pLevel] > 38)
	{
		jembut = "Soddy I";
	}
	if(pData[p2][pLevel] > 39)
	{
		jembut = "Soddy II";
	}
	if(pData[p2][pLevel] > 40)
	{
		jembut = "Epsy I";
	}
	if(pData[p2][pLevel] > 41)
	{
		jembut = "Epsy II";
	}
	if(pData[p2][pLevel] > 42)
	{
		jembut = "Flirdie I";
	}
	if(pData[p2][pLevel] > 43)
	{
		jembut = "Flirdie II";
	}
	if(pData[p2][pLevel] > 44)
	{
		jembut = "Geny I";
	}
	if(pData[p2][pLevel] > 45)
	{
		jembut = "Geny II";
	}
	if(pData[p2][pLevel] > 46)
	{
		jembut = "Byutee I";
	}
	if(pData[p2][pLevel] > 47)
	{
		jembut = "Byutee II";
	}
	if(pData[p2][pLevel] > 48)
	{
		jembut = "Hexy I";
	}
	if(pData[p2][pLevel] > 49)
	{
		jembut = "Hexy II";
	}
	if(pData[p2][pLevel] > 50)
	{
		jembut = "Fillie I";
	}
	if(pData[p2][pLevel] > 51)
	{
		jembut = "Fillie II";
	}
	if(pData[p2][pLevel] > 52)
	{
		jembut = "Catty I";
	}
	if(pData[p2][pLevel] > 53)
	{
		jembut = "Catty II";
	}
	if(pData[p2][pLevel] > 54)
	{
		jembut = "Legendary I";
	}
	if(pData[p2][pLevel] > 55)
	{
		jembut = "Legendary II";
	}
	new string[4500];
	new mstr[1512];
	format(mstr, sizeof(mstr), "Nexus {ffffff}- %s(%d) - (%s)", pData[p2][pName], p2, pData[p2][pUCP]);
    format(string, sizeof(string), "Kategori\t\t\t\t- Detail\nCharacter ID\t\t\t\t: %d\nNama UCP\t\t\t\t: %s\nNama Lengkap\t\t\t\t: %s\nTanggal Lahir\t\t\t\t: %s\nJenis Kelamin\t\t\t\t: %s\nTinggi Badan\t\t\t\t: %s cm\nBerat Badan\t\t\t\t: %s kg\nNegara Asal\t\t\t\t: %s"WHITE_E"\nPekerjaan\t\t\t\t: %s\n\nPekerjaan Kedua\t\t\t\t: %s\nFaction\t\t\t\t: %s\nFaction Rank\t\t\t\t: %s\nDivisi\t\t\t\t: %s\nFamily\t\t\t\t: %s\nFamily Rank\t\t\t\t: %s\nUang Kotor\t\t\t\t: {FF0000}%s\n{ffffff}Uang Saku\t\t\t\t: "LG_E"%s\n{ffffff}Uang Rekening Bank\t\t\t\t: "LG_E"%s\n{ffffff}Nomor Handphone\t\t\t\t: %d\n{ffffff}Darah Merah\t\t\t\t: %.1f\n{ffffff}Darah Putih\t\t\t\t: %.1f\n{ffffff}Lapar\t\t\t\t: %.1i\n{ffffff}Haus\t\t\t\t: %.1i\n{ffffff}Stress\t\t\t\t: %.1i\n{ffffff}Total Warning\t\t\t\t: {FFFF00}%d/20\n{ffffff}Level\t\t\t\t: %d - %s\nXP\t\t\t\t: %d/%d\nAdmin Level\t\t\t\t: %s\nVIP Level\t\t\t\t: %s\nMasa Berlaku VIP\t\t\t\t: %s\nSkin ID\t\t\t\t: %d\nWorld ID\t\t\t\t: %d\nInterior ID\t\t\t\t: %d\nLast Login\t\t\t\t: %s\nTanggal Pembuatan Karakter\t\t\t\t: %s\nPlaying\t\t\t\t: %s",
    pData[p2][pID],
	pData[p2][pUCP],
	pData[p2][pName],
	pData[p2][pAge],
	(pData[p2][pGender] == 2) ? ("Female") : ("Male"),
	pData[p2][pTinggi],
	pData[p2][pBerat],
	GetPlayerAccent(p2),
	GetJobName(pData[p2][pJob]),
	GetJobName(pData[p2][pJob2]),
	fac,
	GetFactionRank(p2),
	GetDivisi(p2),
	fname,
	GetFamilyRank(p2),
	FormatMoney(GetDirtyMoney(p2)),
	FormatMoney(GetMoney(p2)),
	FormatMoney(pData[p2][pBankMoney]),
	pData[p2][pPhone],
	pData[p2][pHealth],
	pData[p2][pArmour],
	pData[p2][pHunger],
	pData[p2][pEnergy],
	pData[p2][pBladder],
	pData[p2][pWarn],
	pData[p2][pLevel],
	jembut,
	pData[p2][pLevelUp],
	scoremath,
	GetStaffRank(p2),
	GetVipRank(p2),
	meme,
	pData[p2][pSkin],
 	GetPlayerVirtualWorld(p2),
 	GetPlayerInterior(p2),
 	pData[playerid][pLastLogin],
 	pData[playerid][pRegDate],
 	IsPlayerAndroid(playerid) ? ("Mobile") : ("Desktop")
    );
   	ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, mstr, string, "Tutup", "");
	return 1;
}

IsKeyJustDown(key, newkeys, oldkeys)
{
	if((newkeys & key) && !(oldkeys & key)) return 1;
	return 0;
}

//----------[ Banneds Native ]---------
Ban_GetLongIP(const ip[])
{
  	new len = strlen(ip);
	if (!(len > 0 && len < 17))
	{
    	return 0;
	}

	new count;
	new pos;
	new dest[3];
	new val[4];
	for (new i; i < len; i++)
	{
		if (ip[i] == '.' || i == len)
		{
			strmid(dest, ip, pos, i);
			pos = (i + 1);

		    val[count] = strval(dest);
		    if (!(0 <= val[count] <= 255))
		    {
		        return 0;
			}

			count++;
			if (count > 3)
			{
				return 0;
			}
		}
	}

	if (count != 3)
	{
	    return 0;
	}
	return ((val[0] * 16777216) + (val[1] * 65536) + (val[2] * 256) + (val[3]));
}

ReturnDate(timestamp)
{
	new year, month, day, hour, minute, second;
	TimestampToDate(timestamp, year, month, day, hour, minute, second, 7);

	static monthname[15];
	switch (month)
	{
	    case 1: monthname = "January";
	    case 2: monthname = "February";
	    case 3: monthname = "March";
	    case 4: monthname = "April";
	    case 5: monthname = "May";
	    case 6: monthname = "June";
	    case 7: monthname = "July";
	    case 8: monthname = "August";
	    case 9: monthname = "September";
	    case 10: monthname = "October";
	    case 11: monthname = "November";
	    case 12: monthname = "December";
	}

	new date[30];
	format(date, sizeof (date), "%d %s, %d - %d:%d:%d", day, monthname, year, hour, minute, second);
	return date;
}

stock GetElapsedTime(time, &hours, &minutes, &seconds)
{
	hours = 0;
	minutes = 0;
	seconds = 0;

	if (time >= 3600)
	{
		hours = (time / 3600);
		time -= (hours * 3600);
	}
	while (time >= 60)
	{
	    minutes++;
	    time -= 60;
	}
	return (seconds = time);
}

ReturnTimelapse(start, till)
{
    new ret[32];
	new second = till - start;

	const
		MINUTE = 60,
		HOUR = 60 * MINUTE,
		DAY = 24 * HOUR,
		MONTH = 30 * DAY;

	if (second == 1)
		format(ret, sizeof(ret), "a second");
	if (second < (1 * MINUTE))
		format(ret, sizeof(ret), "%i seconds", second);
	else if (second < (2 * MINUTE))
		format(ret, sizeof(ret), "a minute");
	else if (second < (45 * MINUTE))
		format(ret, sizeof(ret), "%i minutes", (second / MINUTE));
	else if (second < (90 * MINUTE))
		format(ret, sizeof(ret), "an hour");
	else if (second < (24 * HOUR))
		format(ret, sizeof(ret), "%i hours", (second / HOUR));
	else if (second < (48 * HOUR))
		format(ret, sizeof(ret), "a day");
	else if (second < (30 * DAY))
		format(ret, sizeof(ret), "%i days", (second / DAY));
	else if (second < (12 * MONTH))
    {
		new month = floatround(second / DAY / 30);
      	if (month <= 1)
			format(ret, sizeof(ret), "a month");
      	else
			format(ret, sizeof(ret), "%i months", month);
	}
    else
    {
      	new year = floatround(second / DAY / 365);
      	if (year <= 1)
			format(ret, sizeof(ret), "a year");
      	else
			format(ret, sizeof(ret), "%i years", year);
	}
	return ret;
}

/*GetElapsedTime(time, &jam, &menit, &detik)
{
    jam = 0;
    menit = 0;
    detik = 0;

    if(time >= 3600) //jika lebih dari 1 jam (3600 = 1 jam)
    {
        jam = (time / 3600); //pembagian waktu per jam di bagi time/3600
        time -= (jam * 3600); //pengurangan di time , ex 2 jam terpakai maka di kalikan 2 * 3600 = time-7200
    }
    while (time >= 60) //hitungan menit.
    {
        menit++; //hitungan menit bertambah selama time masih bervalue 60.
        time -= 60; // waktu berkurang per menit hitungan 60 sec dari time.
    }
    return (detik = time);
}*/

BanPlayerMSG(playerid, adminid, reason[], bool:serverBan = false)
{
	new mstr[248], lstr[512], hours, minutes, seconds, years, months, days;
	mstr = "";
    for(new i = 0; i < 7; i++) SendClientMessage(playerid, -1, " ");
    gettime(hours, minutes, seconds);
	getdate(years, months, days);
	SendClientMessage(playerid, COLOR_RED, "YOU HAVE BEEN BANNED!");
	if(serverBan == false)
 	{
		format(mstr, sizeof(mstr), ""RED_E"Server: "GREY_E"Admin: %s(%i)", pData[adminid][pAdminname], adminid);
	}
	else SendClientMessage(playerid, COLOR_GREY, ""RED_E"Server: "GREY_E"Admin: Server Ban");
	SendClientMessage(playerid, COLOR_GREY, mstr);
	format(mstr, sizeof(mstr), ""RED_E"Server: "GREY_E"Reason: %s", reason);
	SendClientMessage(playerid, COLOR_GREY, mstr);
	format(mstr, sizeof(mstr), ""RED_E"Server: "GREY_E"The time is %02d:%02d (%02d/%02d/%d)", hours, minutes, months, days, years);
	SendClientMessage(playerid, COLOR_GREY, mstr);
	SendClientMessage(playerid, COLOR_GREY, ""RED_E"Server: "GREY_E"Go to nfs-server.pe.hu/forums to appeal your ban. Include a screenshot of your ban.");
	GameTextForPlayer(playerid, "~r~~h~Banned!", 4000, 5);

	format(lstr, sizeof(lstr), ""RED_E"You have been banned!\n\n"LB2_E"Ban Info:\n"RED_E"Name: "GREY2_E"%s\n"RED_E"IP: "GREY2_E"%s\n"RED_E"Admin: "GREY2_E"%s\n"RED_E"Ban Reason: "GREY2_E"%s\n"RED_E"Ban Date: "GREY2_E"%02d:%02d (%02d/%02d/%d)\n\n"WHITE_E"Feel that you were wrongfully banned? Appeal at nfs-server.pe.hu/forums", pData[playerid][pName], pData[playerid][pIP], pData[adminid][pAdminname], reason, hours, minutes, months, days, years);
	ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""RED_E"BANNED", lstr, "Exit", "");
}

//----------[ Vehicle Native ]---------
IsVehicleEmpty(vehicleid)
{
        for(new i=0; i<MAX_PLAYERS; i++)
        {
                if(IsPlayerInVehicle(i, vehicleid)) return 0;
        }
        return 1;
}

IsABoat(vehicleid)
{
    switch (GetVehicleModel(vehicleid)) {
        case 430, 446, 452, 453, 454, 472, 473, 484, 493, 595: return 1;
    }
    return 0;
}

IsABike(vehicleid)
{
    switch (GetVehicleModel(vehicleid)) {
        case 448, 461..463, 468, 521..523, 581, 586, 481, 509, 510: return 1;
    }
    return 0;
}

IsAPlane(vehicleid)
{
    switch (GetVehicleModel(vehicleid)) {
        case 460, 464, 476, 511, 512, 513, 519, 520, 553, 577, 592, 593: return 1;
    }
    return 0;
}

IsAHelicopter(vehicleid)
{
    switch (GetVehicleModel(vehicleid)) {
        case 417, 425, 447, 465, 469, 487, 488, 497, 501, 548, 563: return 1;
    }
    return 0;
}

IsATowTruck(vehicleid)
{
	if(GetVehicleModel(vehicleid) == 485 || GetVehicleModel(vehicleid) == 525 || GetVehicleModel(vehicleid) == 583 || GetVehicleModel(vehicleid) == 574)
	{
		return 1;
	}
	return 0;
}

IsATruck(vehicleid)
{
	switch(GetVehicleModel(vehicleid))
	{
	    case 414, 455, 456, 498, 499, 609: return 1;
	    default: return 0;
	}

	return 0;
}

IsAPickup(vehicleid)
{
    switch (GetVehicleModel(vehicleid)) {
        case 478, 422, 543, 554: return 1;
    }
    return 0;
}

GetVehicleNameByVehicle(vehicleid)
{
    new
        model = GetVehicleModel(vehicleid),
        name[32] = "None";

    if(model < 400 || model > 611)
        return name;

    format(name, sizeof(name), g_arrVehicleNames[model - 400]);
    return name;
}

IsEngineVehicle(vehicleid)
{
    static const g_aEngineStatus[] = {
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1,
        1, 0, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 0, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1,
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 0, 0, 1, 1, 0, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 0, 0
    };
    new modelid = GetVehicleModel(vehicleid);

    if(modelid < 400 || modelid > 611)
        return 0;

    return (g_aEngineStatus[modelid - 400]);
}

GetVehicleMaxSeats(vehicleid)
{
    static const g_arrMaxSeats[] = {
        4, 2, 2, 2, 4, 4, 1, 2, 2, 4, 2, 2, 2, 4, 2, 2, 4, 2, 4, 2, 4, 4, 2, 2, 2, 1, 4, 4, 4, 2,
        1, 7, 1, 2, 2, 0, 2, 7, 4, 2, 4, 1, 2, 2, 2, 4, 1, 2, 1, 0, 0, 2, 1, 1, 1, 2, 2, 2, 4, 4,
        2, 2, 2, 2, 1, 1, 4, 4, 2, 2, 4, 2, 1, 1, 2, 2, 1, 2, 2, 4, 2, 1, 4, 3, 1, 1, 1, 4, 2, 2,
        4, 2, 4, 1, 2, 2, 2, 4, 4, 2, 2, 1, 2, 2, 2, 2, 2, 4, 2, 1, 1, 2, 1, 1, 2, 2, 4, 2, 2, 1,
        1, 2, 2, 2, 2, 2, 2, 2, 2, 4, 1, 1, 1, 2, 2, 2, 2, 7, 7, 1, 4, 2, 2, 2, 2, 2, 4, 4, 2, 2,
        4, 4, 2, 1, 2, 2, 2, 2, 2, 2, 4, 4, 2, 2, 1, 2, 4, 4, 1, 0, 0, 1, 1, 2, 1, 2, 2, 1, 2, 4,
        4, 2, 4, 1, 0, 4, 2, 2, 2, 2, 0, 0, 7, 2, 2, 1, 4, 4, 4, 2, 2, 2, 2, 2, 4, 2, 0, 0, 0, 4,
        0, 0
    };
    new
        model = GetVehicleModel(vehicleid);

    if(400 <= model <= 611)
        return g_arrMaxSeats[model - 400];

    return 0;
}

RemoveFromVehicle(playerid)
{
    if(IsPlayerInAnyVehicle(playerid))
    {
        static
        Float:fX,
        Float:fY,
        Float:fZ;

        GetPlayerPos(playerid, fX, fY, fZ);
        SetPlayerPos(playerid, fX, fY, fZ + 1.5);
    }
    return 1;
}

GetAvailableSeat(vehicleid, start = 1)
{
    new seats = GetVehicleMaxSeats(vehicleid);

    for (new i = start; i < seats; i ++) if(!IsVehicleSeatUsed(vehicleid, i)) {
        return i;
    }
    return -1;
}

IsVehicleSeatUsed(vehicleid, seat)
{
    foreach (new i : Player) if(IsPlayerInVehicle(i, vehicleid) && GetPlayerVehicleSeat(i) == seat) {
        return 1;
    }
    return 0;
}

//----------[ Other Native]----------

Uptime()
{
	new uptime[40];
	switch(up_days)
	{
	    case 0:
	    {
			if(up_hours)
			{
				if(up_minutes)
					format(uptime, sizeof(uptime), "%d hour%s and %d minute%s", up_hours, (up_hours != 1 ?("s") : ("")), up_minutes, (up_minutes != 1 ? ("s") : ("")));
				else
					format(uptime, sizeof(uptime), "%d hour%s", up_hours, (up_hours != 1 ? ("s") : ("")));
			}
			else
			{
				if(up_minutes)
					format(uptime, sizeof(uptime), "%d minute%s and %d second%s", up_minutes, (up_minutes != 1 ? ("s") : ("")), up_seconds, (up_seconds != 1 ? ("s") : ("")));
				else
					format(uptime, sizeof(uptime), "%d seconds", up_seconds);
			}
		}
		case 1:
		{
			switch(up_hours)
			{
				case 0: uptime = "24 hours";
				case 1: uptime = "one day and 1 hour";
				default: format(uptime, sizeof(uptime), "one day and %d hours", up_hours);
			}
		}
		default:
		{
			switch(up_hours)
			{
				case 0: format(uptime, sizeof(uptime), "%d days", up_days);
				case 1: format(uptime, sizeof(uptime), "%d days and 1 hour", up_days);
				default: format(uptime, sizeof(uptime), "%d days and %d hours", up_days, up_hours);
			}
		}
	}
	return uptime;
}

/*
IsSRV(carid)
{
	for(new v = 0; v < sizeof(SRV); v++) {
	    if(carid == SRV[v]) return 1;
	}
	return 0;
}

IsVSRV(carid)
{
	for(new v = 0; v < sizeof(VSRV); v++) {
	    if(carid == VSRV[v]) return 1;
	}
	return 0;
}*/

/*GetVipVehicleCost(carid)
{
	if(carid == 522) return 30; //NRG
	if(carid == 411) return 45; //Infernus
	if(carid == 451) return 35; //Turismo
	if(carid == 415) return 30; //Cheetah
	if(carid == 402) return 30; //Buffalo
	if(carid == 541) return 30; //Bullet
	if(carid == 429) return 30; //Benshe
	if(carid == 506) return 35; //SuperGT
	if(carid == 494) return 35; //nascar
	if(carid == 502) return 35; //nascar
	if(carid == 503) return 35; //nascar
	if(carid == 409) return 30; //Stretch
	if(carid == 477) return 30; //ZR-350

	return -1;
}

GetVehicleCost(carid)
{
    if(carid == 481) return 80;  //bmx
	if(carid == 509) return 50; //bike
	if(carid == 510) return 100; //mt bike
	if(carid == 463) return 9000; //freeway harley
	if(carid == 521) return 10500; //fcr 900
	if(carid == 461) return 8000; //pcj 600
	if(carid == 581) return 5000; //bf
	if(carid == 468) return 6800; //sancehz
	if(carid == 586) return 8500; //wayfare
	if(carid == 462) return 3000; //faggio

	if(carid == 400) return 20500; //Landstalker
	if(carid == 412) return 22300; //Voodoo
	if(carid == 419) return 13500; //Esperanto
	if(carid == 426) return 17500; //Premier
	if(carid == 436) return 18000; //Stallion
	if(carid == 466) return 18000; //Glendale
	if(carid == 467) return 17500; //Oceanic
	if(carid == 474) return 25000; //Hermes
	if(carid == 475) return 55000; //Sabre
	if(carid == 480) return 32000; //Comet
	if(carid == 603) return 58000; //Phoenix
	if(carid == 421) return 11500; //Wasington
	if(carid == 602) return 32000; //Alpha
	if(carid == 424) return 15000; //Bf Injection
	if(carid == 492) return 12000; //Greenwood
	if(carid == 545) return 50000; //huster
	if(carid == 470) return 12000; //Patriot
	if(carid == 489) return 12000; //Rancher
	if(carid == 405) return 16200; //Sentinel
	if(carid == 445) return 10000; //Admiral
	if(carid == 579) return 28000; //Huntley
	if(carid == 507) return 18000; //Elegant

	if(carid == 483) return 35000; //Camper
	if(carid == 534) return 30000; //Remington
	if(carid == 535) return 38000; //Slamvan
	if(carid == 536) return 20000; //Blade
	if(carid == 567) return 27000; //Savanna
	if(carid == 562) return 72000; //Elegy
	if(carid == 559) return 65000; //Jester
	if(carid == 558) return 65000; //Uranus
	if(carid == 560) return 78000; //Sultan
	if(carid == 561) return 58800; //Stratum
	if(carid == 565) return 37000; //Flash
	if(carid == 575) return 17500; //Broadway
	if(carid == 576) return 26500; //Tornado

	if(carid == 522) return 10000; //NRG
	if(carid == 411) return 80000; //Infernus
	if(carid == 451) return 75000; //Turismo
	if(carid == 415) return 50000; //Cheetah
	if(carid == 402) return 36500; //Buffalo
	if(carid == 541) return 75000; //Bullet
	if(carid == 429) return 40000; //Benshe
	if(carid == 506) return 75000; //SuperGT
	if(carid == 494) return 75000; //nascar
	if(carid == 502) return 75000; //nascar
	if(carid == 503) return 75000; //nascar
	if(carid == 409) return 50000; //Stretch
	if(carid == 477) return 70000; //ZR-350

	if(carid == 420) return 7000; //Taxi
	if(carid == 438) return 6000; //Cabbie
	if(carid == 403) return 9000; //Linerunner
	if(carid == 413) return 8000; //Phony
	if(carid == 414) return 8000; //Mule
	if(carid == 422) return 10000; //Bobcat
	if(carid == 440) return 8000; //Rumpo
	if(carid == 455) return 8000; //Flatbead
	if(carid == 456) return 9000; //Yankee
	if(carid == 478) return 7000; //Walton
	if(carid == 482) return 6850; //Burrito
	if(carid == 498) return 8000; //Boxville
	if(carid == 499) return 8000; //Benson
	if(carid == 514) return 19000; //Tanker
	if(carid == 515) return 19000; //Roadtrain
	if(carid == 524) return 19000; //Cement Truck
	if(carid == 525) return 9000; //Towtruck
	if(carid == 543) return 7500; //Sadler
	if(carid == 552) return 8000; //Utility Van
	if(carid == 554) return 18800; //Yosemite
	if(carid == 578) return 19000; //DFT-30
	if(carid == 609) return 8000; //Boxville
	if(carid == 423) return 5000; //Mr Whoopee/Ice cream
	if(carid == 588) return 5000; //Hotdog
 	return -1;
}*/

GetVipVehicleCost(carid)
{
	//Ini Kendaraan saat beli pakai GOLD

	//Category Kendaraan Dealer
	if(carid == 445) return 1000; //Admiral
	if(carid == 496) return 1000; //Blista compact
	if(carid == 401) return 1000; //Bravura
	if(carid == 518) return 1000; //Buccaneer
	if(carid == 527) return 1000; //Cadrona
	if(carid == 483) return 1000; //Camper
	if(carid == 542) return 1000; //Clover
	if(carid == 589) return 1000; //Club
	if(carid == 507) return 1000; //Elegant
	if(carid == 540) return 1000; //Vincent
	if(carid == 585) return 1000; //Emperor
	if(carid == 419) return 1000; //Esperanto
	if(carid == 526) return 1000; //Fortune
	if(carid == 466) return 1000; //Glendale
	if(carid == 492) return 1000; //Greenwood
	if(carid == 474) return 1000; //Hermes
	if(carid == 546) return 1000; //Intruder
	if(carid == 517) return 1000; //Majestic
	if(carid == 410) return 1000; //Manana
	if(carid == 551) return 1000; //Merit
	if(carid == 516) return 1000; //Nebula
	if(carid == 467) return 1000; //Oceanic
	if(carid == 404) return 1000; //Perenniel
	if(carid == 600) return 1000; //Picador
	if(carid == 426) return 1000; //Premier
	if(carid == 436) return 1000; //Previon
	if(carid == 547) return 1000; //Primo
	if(carid == 405) return 1000; //Sentinel
	if(carid == 458) return 1000; //Solair
	if(carid == 439) return 1000; //Stallion
	if(carid == 550) return 1000; //Sunrise
	if(carid == 549) return 1000; //Tampa
	if(carid == 491) return 1000; //Virgo
	if(carid == 421) return 1000; //Washington
	if(carid == 529) return 1000; //Williard

	//Category Kendaraan Limitid
	if(carid == 602) return 1400; //Alpha
	if(carid == 429) return 1400; //Banshee
	if(carid == 562) return 1400; //Elegy
	if(carid == 587) return 1400; //Euros
	if(carid == 565) return 1400; //Flash
	if(carid == 559) return 1400; //Jester
	if(carid == 534) return 1400; //Remington
	if(carid == 535) return 1400; //Slamvan
	if(carid == 561) return 1400; //Stratum
	if(carid == 506) return 1400; //Super GT
	if(carid == 560) return 1400; //Sultan
	if(carid == 558) return 1400; //Uranus
	if(carid == 555) return 1400; //Windsor
	if(carid == 477) return 1400; //Zr-350
	if(carid == 545) return 1400; //HUstler
	if(carid == 475) return 1400; //Sabre
	if(carid == 480) return 1400; //Comet
	if(carid == 580) return 1400; //Staffrod

	//Category Kendaraan Non Dealer
	if(carid == 434) return 1800; //Hotknife
	if(carid == 502) return 1800; //Hotring Racer
	if(carid == 495) return 1800; //Sandking
	if(carid == 451) return 1800; //Turismo
	if(carid == 470) return 1800; //Patriot
	if(carid == 424) return 1800; //BF Injection
	if(carid == 522) return 1800; //Nrg
	if(carid == 411) return 1800; //Infernus
	if(carid == 541) return 1800; //Bullet
	if(carid == 504) return 1800; //Bloodring Banger
	if(carid == 603) return 1800; //Phoenix
	if(carid == 415) return 1800; //Cheetah
	if(carid == 402) return 1800; //Buffalo
	if(carid == 508) return 1800; //Journey
	if(carid == 457) return 1800; //Caddy
	if(carid == 471) return 1800; //Quad

	return -1;
}

GetVehicleCost(carid)
{
	//Ini Kendaraan saat beli pakai uang IC

	//Category Kendaraan Bike
	if(carid == 481) return 100;  //Bmx
	if(carid == 509) return 50; //Bike
	if(carid == 510) return 150; //Mt bike
	if(carid == 463) return 9000; //Freeway harley
	if(carid == 521) return 10500; //Fcr 900
	if(carid == 461) return 8000; //Pcj 600
	if(carid == 581) return 5000; //Bf
	if(carid == 468) return 6800; //Sancehz
	if(carid == 586) return 8500; //Wayfare
	if(carid == 462) return 3000; //Faggio

	//Category Kendaraan Cars
	if(carid == 445) return 10000; //Admiral
	if(carid == 496) return 20000; //Blista Compact
	if(carid == 401) return 15000; //Bravura
	if(carid == 518) return 14000; //Buccaneer
	if(carid == 527) return 13000; //Cadrona
	if(carid == 483) return 18000; //Camper
	if(carid == 542) return 13000; //Clover
	if(carid == 589) return 23000; //Club
	if(carid == 507) return 21000; //Elegant
	if(carid == 540) return 17000; //Vincent
	if(carid == 585) return 12000; //Emperor
	if(carid == 419) return 14000; //Esperanto
	if(carid == 526) return 23000; //Fortune
	if(carid == 466) return 15000; //Glendale
	if(carid == 492) return 16000; //Greenwood
	if(carid == 474) return 24000; //Hermes
	if(carid == 546) return 12000; //Intruder
	if(carid == 517) return 12000; //Majestic
	if(carid == 410) return 14000; //Manana
	if(carid == 551) return 16000; //Merit
	if(carid == 516) return 15000; //Nebula
	if(carid == 467) return 17000; //Oceanic
	if(carid == 404) return 10000; //Perenniel
	if(carid == 600) return 8000; //Picador
	if(carid == 426) return 18000; //Premier
	if(carid == 436) return 14000; //Previon
	if(carid == 547) return 12000; //Primo
	if(carid == 405) return 16000; //Sentinel
	if(carid == 458) return 23000; //Solair
	if(carid == 439) return 18000; //Stallion
	if(carid == 550) return 25000; //Sunrise
	if(carid == 566) return 13000; //Tahoma
	if(carid == 549) return 17000; //Tampa
	if(carid == 491) return 19000; //Virgo
	if(carid == 412) return 23000; //Voodoo
	if(carid == 421) return 21000; //Washington
	if(carid == 529) return 14000; //Willard
	if(carid == 555) return 44000; //Windsor
	if(carid == 580) return 43000; //Stafford
	if(carid == 475) return 50000; //Sabre
	if(carid == 545) return 55000; //Hustler

	//Category Kendaraan Lowriders
	if(carid == 536) return 23000; //Blade
	if(carid == 575) return 20000; //Broadway
	if(carid == 533) return 19000; //Feltzer
	if(carid == 534) return 36000; //Remington
	if(carid == 567) return 30000; //Savanna
	if(carid == 535) return 40000; //Slamvan
	if(carid == 576) return 27000; //Tornado
	if(carid == 566) return 13000; //Tahoma
	if(carid == 412) return 23000; //Voodoo

	//Category Kendaraan SUVS Cars
	if(carid == 579) return 28000; //Huntley
	if(carid == 400) return 22000; //Landstalker
	if(carid == 500) return 25000; //Mesa
	if(carid == 489) return 33000; //Rancher
	if(carid == 479) return 20000; //Regina
	if(carid == 482) return 19000; //Burrito
	if(carid == 418) return 15000; //Moonbeam
	if(carid == 413) return 17000; //Pony
	//if(carid == 554) return 18000; //Yosemite

	//Category Kendaraan Sports
	if(carid == 602) return 44000; //Alpha
	if(carid == 429) return 53000; //Banshee
	if(carid == 562) return 80000; //Elegy
	if(carid == 587) return 47000; //Euros
	if(carid == 565) return 51000; //Flash
	if(carid == 559) return 70000; //Jester
	if(carid == 561) return 62000; //Stratum
	if(carid == 560) return 85000; //Sultan
	if(carid == 506) return 75000; //Super GT
	if(carid == 558) return 70000; //Uranus
	if(carid == 477) return 70000; //Zr-350
	if(carid == 480) return 55000; //Comet

	//Category Kendaraan Non Dealer
	if(carid == 434) return 50000; //Hotknife
	if(carid == 502) return 50000; //Hotring Racer
	if(carid == 495) return 50000; //Sandking
	if(carid == 451) return 50000; //Turismo
	if(carid == 470) return 50000; //Patriot
	if(carid == 424) return 50000; //BF Injection
	if(carid == 522) return 50000; //Nrg
	if(carid == 411) return 50000; //Infernus
	if(carid == 541) return 50000; //Bullet
	if(carid == 504) return 50000; //Bloodring Banger
	if(carid == 603) return 50000; //Phoenix
	if(carid == 415) return 50000; //Cheetah
	if(carid == 402) return 50000; //Buffalo
	if(carid == 508) return 50000; //Journey
	if(carid == 457) return 50000; //Caddy
	if(carid == 471) return 50000; //Quad

	//Category Kendaraan Job
	if(carid == 420) return 7000; //Taxi
	if(carid == 438) return 6000; //Cabbie
	if(carid == 403) return 9000; //Linerunner
	if(carid == 414) return 8000; //Mule
	if(carid == 422) return 10000; //Bobcat
	if(carid == 440) return 8000; //Rumpo
	if(carid == 455) return 8000; //Flatbead
	if(carid == 456) return 9000; //Yankee
	if(carid == 478) return 7000; //Walton
	if(carid == 498) return 8000; //Boxville
	if(carid == 499) return 8000; //Benson
	if(carid == 514) return 19000; //Tanker
	if(carid == 515) return 19000; //Roadtrain
	if(carid == 524) return 19000; //Cement Truck
	if(carid == 525) return 9000; //Towtruck
	if(carid == 543) return 7500; //Sadler
	if(carid == 552) return 8000; //Utility Van
	if(carid == 554) return 18800; //Yosemite
	if(carid == 578) return 19000; //DFT-30
	if(carid == 609) return 8000; //Boxville
	if(carid == 423) return 5000; //Mr Whoopee/Ice cream
	if(carid == 588) return 8000; //Hotdog
 	return -1;
}

//Text and Chat
ColouredText(text[])
{
    new
        pos = -1,
        string[144]
    ;
    strmid(string, text, 0, 128, (sizeof(string) - 16));

    while((pos = strfind(string, "#", true, (pos + 1))) != -1)
    {
        new
            i = (pos + 1),
            hexCount
        ;
        for( ; ((string[i] != 0) && (hexCount < 6)); ++i, ++hexCount)
        {
            if(!(('a' <= string[i] <= 'f') || ('A' <= string[i] <= 'F') || ('0' <= string[i] <= '9')))
            {
                    break;
            }
        }
        if((hexCount == 6) && !(hexCount < 6))
        {
            string[pos] = '{';
            strins(string, "}", i);
        }
    }
    return string;
}

FixText(text[])
{
    new len = strlen(text);
    if(len > 1)
    {
        for (new i = 0; i < len; i++)
        {
            if(text[i] == 92)
            {
                if(text[i+1] == 'n')
                {
                    text[i] = '\n';
                    for (new j = i+1; j < len; j++) text[j] = text[j+1], text[j+1] = 0;
                    continue;
                }
                if(text[i+1] == 't')
                {
                    text[i] = '\t';
                    for (new j = i+1; j < len-1; j++) text[j] = text[j+1], text[j+1] = 0;
                    continue;
                }
                if(text[i+1] == 92)
                {
                    text[i] = 92;
                    for (new j = i+1; j < len-1; j++) text[j] = text[j+1], text[j+1] = 0;
                }
            }
        }
    }
    return 1;
}

SendClientMessageEx(playerid, color, const text[], {Float, _}:...)
{
    static
        args,
            str[144];

    if((args = numargs()) == 3)
    {
            SendClientMessage(playerid, color, text);
    }
    else
    {
        while (--args >= 3)
        {
            #emit LCTRL 5
            #emit LOAD.alt args
            #emit SHL.C.alt 2
            #emit ADD.C 12
            #emit ADD
            #emit LOAD.I
            #emit PUSH.pri
        }
        #emit PUSH.S text
        #emit PUSH.C 144
        #emit PUSH.C str
        #emit PUSH.S 8
        #emit SYSREQ.C format
        #emit LCTRL 5
        #emit SCTRL 4

        SendClientMessage(playerid, color, str);

        #emit RETN
    }
    return 1;
}

SendClientMessageToAllEx(color, const text[], {Float, _}:...)
{
    static
        args,
            str[144];

    if((args = numargs()) == 2)
    {
            SendClientMessageToAll(color, text);
    }
    else
    {
        while (--args >= 2)
        {
            #emit LCTRL 5
            #emit LOAD.alt args
            #emit SHL.C.alt 2
            #emit ADD.C 12
            #emit ADD
            #emit LOAD.I
            #emit PUSH.pri
        }
        #emit PUSH.S text
        #emit PUSH.C 144
        #emit PUSH.C str
        #emit LOAD.S.pri 8
        #emit ADD.C 4
        #emit PUSH.pri
        #emit SYSREQ.C format
        #emit LCTRL 5
        #emit SCTRL 4

        SendClientMessageToAll(color, str);

        #emit RETN
    }
    return 1;
}

SendNearbyMessage(playerid, Float:radius, color, const str[], {Float,_}:...)
{
    static
        args,
        start,
        end,
        string[144]
    ;
    #emit LOAD.S.pri 8
    #emit STOR.pri args

    if(args > 16)
    {
        #emit ADDR.pri str
        #emit STOR.pri start

        for (end = start + (args - 16); end > start; end -= 4)
        {
            #emit LREF.pri end
            #emit PUSH.pri
        }
        #emit PUSH.S str
        #emit PUSH.C 144
        #emit PUSH.C string

        #emit LOAD.S.pri 8
        #emit CONST.alt 4
        #emit SUB
        #emit PUSH.pri

        #emit SYSREQ.C format
        #emit LCTRL 5
        #emit SCTRL 4

        foreach (new i : Player)
        {
            if(NearPlayer(i, playerid, radius)) {
                SendClientMessage(i, color, string);
            }
        }
        return 1;
    }
    foreach (new i : Player)
    {
        if(NearPlayer(i, playerid, radius)) {
            SendClientMessage(i, color, str);
        }
    }
    return 1;
}

SetPlayerPosition(playerid, Float:X, Float:Y, Float:Z, Float:a, inter = 0)
{
    SetPlayerInterior(playerid, inter);
    SetPlayerPos(playerid, X, Y, Z);
	SetPlayerFacingAngle(playerid, a);
	SetCameraBehindPlayer(playerid);
	//SetPlayerWorldBounds(playerid, 20000, -20000, 20000, -20000);
}

SetVehiclePosition(playerid, vehicleid, Float:X, Float:Y, Float:Z, Float:a, inter = 0)
{
    LinkVehicleToInterior(vehicleid, inter);
    SetVehiclePos(vehicleid, X, Y, Z);
	SetVehicleZAngle(playerid, a);
	SetCameraBehindPlayer(playerid);
	//SetPlayerWorldBounds(playerid, 20000, -20000, 20000, -20000);
}

SetPlayerPositionEx(playerid, Float:x, Float:y, Float:z, Float:a, time = 2000)
{
    if(pData[playerid][pFreeze])
    {
        KillTimer(pData[playerid][pFreezeTimer]);
        pData[playerid][pFreeze] = 0;
        TogglePlayerControllable(playerid, 1);
    }
    SetCameraBehindPlayer(playerid);
    TogglePlayerControllable(playerid, 0);
    pData[playerid][pFreeze] = 1;
    SetPlayerPos(playerid, x, y, z + 0.5);
	SetPlayerFacingAngle(playerid, a);
	pData[playerid][pFreezeTimer] = SetTimerEx("SetPlayerToUnfreeze", time, false, "iffff", playerid, x, y, z, a);
}

SetVehiclePositionEx(playerid, vehicleid, Float:x, Float:y, Float:z, Float:a, time = 2000)
{
    if(pData[playerid][pFreeze])
    {
        KillTimer(pData[playerid][pFreezeTimer]);
        pData[playerid][pFreeze] = 0;
        TogglePlayerControllable(playerid, 1);
    }
    SetCameraBehindPlayer(playerid);
    TogglePlayerControllable(playerid, 0);
    pData[playerid][pFreeze] = 1;
    SetVehiclePos(vehicleid, x, y, z + 0.4);
	SetVehicleZAngle(vehicleid, a);
	pData[playerid][pFreezeTimer] = SetTimerEx("SetVehicleToUnfreeze", time, false, "iiffff", playerid, vehicleid, x, y, z, a);
}

SendPlayerToPlayer(playerid, targetid)
{
    new
        Float:x,
        Float:y,
        Float:z;

	if(pData[targetid][pSpawned] == 0 || pData[playerid][pSpawned] == 0)
	{
		Error(playerid, "Player/Target sedang tidak spawn!");
		return 1;
	}
	if(pData[playerid][pJail] > 0 || pData[targetid][pJail] > 0)
		return Error(playerid, "Player/Target sedang di jail");

	if(pData[playerid][pArrest] > 0 || pData[targetid][pArrest] > 0)
		return Error(playerid, "Player/Target sedang di arrest");

    GetPlayerPos(targetid, x, y, z);

    if(IsPlayerInAnyVehicle(playerid))
    {
        SetVehiclePos(GetPlayerVehicleID(playerid), x, y + 2, z);
        LinkVehicleToInterior(GetPlayerVehicleID(playerid), GetPlayerInterior(targetid));
    }
    else
    {
        SetPlayerPosition(playerid, x + 1, y, z, 750);
    }
    SetPlayerInterior(playerid, GetPlayerInterior(targetid));
    SetPlayerVirtualWorld(playerid, GetPlayerVirtualWorld(targetid));

    pData[playerid][pInHouse] = pData[targetid][pInHouse];
    pData[playerid][pInBiz] = pData[targetid][pInBiz];
    pData[playerid][pInDoor] = pData[targetid][pInDoor];
    return 1;
}

ProxDetector(Float: f_Radius, playerid, string[],col1,col2,col3,col4,col5)
{
		new
			Float: f_playerPos[3];

		GetPlayerPos(playerid, f_playerPos[0], f_playerPos[1], f_playerPos[2]);
		foreach(new i : Player)
		{
			if(!pData[i][pSPY])
			{
				if(GetPlayerVirtualWorld(i) == GetPlayerVirtualWorld(playerid))
				{
					if(IsPlayerInRangeOfPoint(i, f_Radius / 16, f_playerPos[0], f_playerPos[1], f_playerPos[2])) {
						SendClientMessage(i, col1, string);
					}
					else if(IsPlayerInRangeOfPoint(i, f_Radius / 8, f_playerPos[0], f_playerPos[1], f_playerPos[2])) {
						SendClientMessage(i, col2, string);
					}
					else if(IsPlayerInRangeOfPoint(i, f_Radius / 4, f_playerPos[0], f_playerPos[1], f_playerPos[2])) {
						SendClientMessage(i, col3, string);
					}
					else if(IsPlayerInRangeOfPoint(i, f_Radius / 2, f_playerPos[0], f_playerPos[1], f_playerPos[2])) {
						SendClientMessage(i, col4, string);
					}
					else if(IsPlayerInRangeOfPoint(i, f_Radius, f_playerPos[0], f_playerPos[1], f_playerPos[2])) {
						SendClientMessage(i, col5, string);
					}
				}
			}
			else SendClientMessage(i, col1, string);
		}
		return 1;
}

NearPlayer(playerid, targetid, Float:radius)
{
    static
        Float:fX,
        Float:fY,
        Float:fZ;

    GetPlayerPos(targetid, fX, fY, fZ);

    return (GetPlayerInterior(playerid) == GetPlayerInterior(targetid) && GetPlayerVirtualWorld(playerid) == GetPlayerVirtualWorld(targetid)) && IsPlayerInRangeOfPoint(playerid, radius, fX, fY, fZ);
}

GetLocation(Float:fX, Float:fY, Float:fZ)
{
    enum e_ZoneData
    {
            e_ZoneName[32 char],
        Float:e_ZoneArea[6]
    };
    static const g_arrZoneData[][e_ZoneData] =
    {
        {!"The Big Ear",                {-410.00, 1403.30, -3.00, -137.90, 1681.20, 200.00}},
        {!"Aldea Malvada",                {-1372.10, 2498.50, 0.00, -1277.50, 2615.30, 200.00}},
        {!"Angel Pine",                   {-2324.90, -2584.20, -6.10, -1964.20, -2212.10, 200.00}},
        {!"Arco del Oeste",               {-901.10, 2221.80, 0.00, -592.00, 2571.90, 200.00}},
        {!"Avispa Country Club",          {-2646.40, -355.40, 0.00, -2270.00, -222.50, 200.00}},
        {!"Avispa Country Club",          {-2831.80, -430.20, -6.10, -2646.40, -222.50, 200.00}},
        {!"Avispa Country Club",          {-2361.50, -417.10, 0.00, -2270.00, -355.40, 200.00}},
        {!"Avispa Country Club",          {-2667.80, -302.10, -28.80, -2646.40, -262.30, 71.10}},
        {!"Avispa Country Club",          {-2470.00, -355.40, 0.00, -2270.00, -318.40, 46.10}},
        {!"Avispa Country Club",          {-2550.00, -355.40, 0.00, -2470.00, -318.40, 39.70}},
        {!"Back o Beyond",                {-1166.90, -2641.10, 0.00, -321.70, -1856.00, 200.00}},
        {!"Battery Point",                {-2741.00, 1268.40, -4.50, -2533.00, 1490.40, 200.00}},
        {!"Bayside",                      {-2741.00, 2175.10, 0.00, -2353.10, 2722.70, 200.00}},
        {!"Bayside Marina",               {-2353.10, 2275.70, 0.00, -2153.10, 2475.70, 200.00}},
        {!"Beacon Hill",                  {-399.60, -1075.50, -1.40, -319.00, -977.50, 198.50}},
        {!"Blackfield",                   {964.30, 1203.20, -89.00, 1197.30, 1403.20, 110.90}},
        {!"Blackfield",                   {964.30, 1403.20, -89.00, 1197.30, 1726.20, 110.90}},
        {!"Blackfield Chapel",            {1375.60, 596.30, -89.00, 1558.00, 823.20, 110.90}},
        {!"Blackfield Chapel",            {1325.60, 596.30, -89.00, 1375.60, 795.00, 110.90}},
        {!"Blackfield Intersection",      {1197.30, 1044.60, -89.00, 1277.00, 1163.30, 110.90}},
        {!"Blackfield Intersection",      {1166.50, 795.00, -89.00, 1375.60, 1044.60, 110.90}},
        {!"Blackfield Intersection",      {1277.00, 1044.60, -89.00, 1315.30, 1087.60, 110.90}},
        {!"Blackfield Intersection",      {1375.60, 823.20, -89.00, 1457.30, 919.40, 110.90}},
        {!"Blueberry",                    {104.50, -220.10, 2.30, 349.60, 152.20, 200.00}},
        {!"Blueberry",                    {19.60, -404.10, 3.80, 349.60, -220.10, 200.00}},
        {!"Blueberry Acres",              {-319.60, -220.10, 0.00, 104.50, 293.30, 200.00}},
        {!"Caligula's Palace",            {2087.30, 1543.20, -89.00, 2437.30, 1703.20, 110.90}},
        {!"Caligula's Palace",            {2137.40, 1703.20, -89.00, 2437.30, 1783.20, 110.90}},
        {!"Calton Heights",               {-2274.10, 744.10, -6.10, -1982.30, 1358.90, 200.00}},
        {!"Chinatown",                    {-2274.10, 578.30, -7.60, -2078.60, 744.10, 200.00}},
        {!"City Hall",                    {-2867.80, 277.40, -9.10, -2593.40, 458.40, 200.00}},
        {!"Come-A-Lot",                   {2087.30, 943.20, -89.00, 2623.10, 1203.20, 110.90}},
        {!"Commerce",                     {1323.90, -1842.20, -89.00, 1701.90, -1722.20, 110.90}},
        {!"Commerce",                     {1323.90, -1722.20, -89.00, 1440.90, -1577.50, 110.90}},
        {!"Commerce",                     {1370.80, -1577.50, -89.00, 1463.90, -1384.90, 110.90}},
        {!"Commerce",                     {1463.90, -1577.50, -89.00, 1667.90, -1430.80, 110.90}},
        {!"Commerce",                     {1583.50, -1722.20, -89.00, 1758.90, -1577.50, 110.90}},
        {!"Commerce",                     {1667.90, -1577.50, -89.00, 1812.60, -1430.80, 110.90}},
        {!"Conference Center",            {1046.10, -1804.20, -89.00, 1323.90, -1722.20, 110.90}},
        {!"Conference Center",            {1073.20, -1842.20, -89.00, 1323.90, -1804.20, 110.90}},
        {!"Cranberry Station",            {-2007.80, 56.30, 0.00, -1922.00, 224.70, 100.00}},
        {!"Creek",                        {2749.90, 1937.20, -89.00, 2921.60, 2669.70, 110.90}},
        {!"Dillimore",                    {580.70, -674.80, -9.50, 861.00, -404.70, 200.00}},
        {!"Doherty",                      {-2270.00, -324.10, -0.00, -1794.90, -222.50, 200.00}},
        {!"Doherty",                      {-2173.00, -222.50, -0.00, -1794.90, 265.20, 200.00}},
        {!"Downtown",                     {-1982.30, 744.10, -6.10, -1871.70, 1274.20, 200.00}},
        {!"Downtown",                     {-1871.70, 1176.40, -4.50, -1620.30, 1274.20, 200.00}},
        {!"Downtown",                     {-1700.00, 744.20, -6.10, -1580.00, 1176.50, 200.00}},
        {!"Downtown",                     {-1580.00, 744.20, -6.10, -1499.80, 1025.90, 200.00}},
        {!"Downtown",                     {-2078.60, 578.30, -7.60, -1499.80, 744.20, 200.00}},
        {!"Downtown",                     {-1993.20, 265.20, -9.10, -1794.90, 578.30, 200.00}},
        {!"Downtown Los Santos",          {1463.90, -1430.80, -89.00, 1724.70, -1290.80, 110.90}},
        {!"Downtown Los Santos",          {1724.70, -1430.80, -89.00, 1812.60, -1250.90, 110.90}},
        {!"Downtown Los Santos",          {1463.90, -1290.80, -89.00, 1724.70, -1150.80, 110.90}},
        {!"Downtown Los Santos",          {1370.80, -1384.90, -89.00, 1463.90, -1170.80, 110.90}},
        {!"Downtown Los Santos",          {1724.70, -1250.90, -89.00, 1812.60, -1150.80, 110.90}},
        {!"Downtown Los Santos",          {1370.80, -1170.80, -89.00, 1463.90, -1130.80, 110.90}},
        {!"Downtown Los Santos",          {1378.30, -1130.80, -89.00, 1463.90, -1026.30, 110.90}},
        {!"Downtown Los Santos",          {1391.00, -1026.30, -89.00, 1463.90, -926.90, 110.90}},
        {!"Downtown Los Santos",          {1507.50, -1385.20, 110.90, 1582.50, -1325.30, 335.90}},
        {!"East Beach",                   {2632.80, -1852.80, -89.00, 2959.30, -1668.10, 110.90}},
        {!"East Beach",                   {2632.80, -1668.10, -89.00, 2747.70, -1393.40, 110.90}},
        {!"East Beach",                   {2747.70, -1668.10, -89.00, 2959.30, -1498.60, 110.90}},
        {!"East Beach",                   {2747.70, -1498.60, -89.00, 2959.30, -1120.00, 110.90}},
        {!"East Los Santos",              {2421.00, -1628.50, -89.00, 2632.80, -1454.30, 110.90}},
        {!"East Los Santos",              {2222.50, -1628.50, -89.00, 2421.00, -1494.00, 110.90}},
        {!"East Los Santos",              {2266.20, -1494.00, -89.00, 2381.60, -1372.00, 110.90}},
        {!"East Los Santos",              {2381.60, -1494.00, -89.00, 2421.00, -1454.30, 110.90}},
        {!"East Los Santos",              {2281.40, -1372.00, -89.00, 2381.60, -1135.00, 110.90}},
        {!"East Los Santos",              {2381.60, -1454.30, -89.00, 2462.10, -1135.00, 110.90}},
        {!"East Los Santos",              {2462.10, -1454.30, -89.00, 2581.70, -1135.00, 110.90}},
        {!"Easter Basin",                 {-1794.90, 249.90, -9.10, -1242.90, 578.30, 200.00}},
        {!"Easter Basin",                 {-1794.90, -50.00, -0.00, -1499.80, 249.90, 200.00}},
        {!"Easter Bay Airport",           {-1499.80, -50.00, -0.00, -1242.90, 249.90, 200.00}},
        {!"Easter Bay Airport",           {-1794.90, -730.10, -3.00, -1213.90, -50.00, 200.00}},
        {!"Easter Bay Airport",           {-1213.90, -730.10, 0.00, -1132.80, -50.00, 200.00}},
        {!"Easter Bay Airport",           {-1242.90, -50.00, 0.00, -1213.90, 578.30, 200.00}},
        {!"Easter Bay Airport",           {-1213.90, -50.00, -4.50, -947.90, 578.30, 200.00}},
        {!"Easter Bay Airport",           {-1315.40, -405.30, 15.40, -1264.40, -209.50, 25.40}},
        {!"Easter Bay Airport",           {-1354.30, -287.30, 15.40, -1315.40, -209.50, 25.40}},
        {!"Easter Bay Airport",           {-1490.30, -209.50, 15.40, -1264.40, -148.30, 25.40}},
        {!"Easter Bay Chemicals",         {-1132.80, -768.00, 0.00, -956.40, -578.10, 200.00}},
        {!"Easter Bay Chemicals",         {-1132.80, -787.30, 0.00, -956.40, -768.00, 200.00}},
        {!"El Castillo del Diablo",       {-464.50, 2217.60, 0.00, -208.50, 2580.30, 200.00}},
        {!"El Castillo del Diablo",       {-208.50, 2123.00, -7.60, 114.00, 2337.10, 200.00}},
        {!"El Castillo del Diablo",       {-208.50, 2337.10, 0.00, 8.40, 2487.10, 200.00}},
        {!"El Corona",                    {1812.60, -2179.20, -89.00, 1970.60, -1852.80, 110.90}},
        {!"El Corona",                    {1692.60, -2179.20, -89.00, 1812.60, -1842.20, 110.90}},
        {!"El Quebrados",                 {-1645.20, 2498.50, 0.00, -1372.10, 2777.80, 200.00}},
        {!"Esplanade East",               {-1620.30, 1176.50, -4.50, -1580.00, 1274.20, 200.00}},
        {!"Esplanade East",               {-1580.00, 1025.90, -6.10, -1499.80, 1274.20, 200.00}},
        {!"Esplanade East",               {-1499.80, 578.30, -79.60, -1339.80, 1274.20, 20.30}},
        {!"Esplanade North",              {-2533.00, 1358.90, -4.50, -1996.60, 1501.20, 200.00}},
        {!"Esplanade North",              {-1996.60, 1358.90, -4.50, -1524.20, 1592.50, 200.00}},
        {!"Esplanade North",              {-1982.30, 1274.20, -4.50, -1524.20, 1358.90, 200.00}},
        {!"Fallen Tree",                  {-792.20, -698.50, -5.30, -452.40, -380.00, 200.00}},
        {!"Fallow Bridge",                {434.30, 366.50, 0.00, 603.00, 555.60, 200.00}},
        {!"Fern Ridge",                   {508.10, -139.20, 0.00, 1306.60, 119.50, 200.00}},
        {!"Financial",                    {-1871.70, 744.10, -6.10, -1701.30, 1176.40, 300.00}},
        {!"Fisher's Lagoon",              {1916.90, -233.30, -100.00, 2131.70, 13.80, 200.00}},
        {!"Flint Intersection",           {-187.70, -1596.70, -89.00, 17.00, -1276.60, 110.90}},
        {!"Flint Range",                  {-594.10, -1648.50, 0.00, -187.70, -1276.60, 200.00}},
        {!"Fort Carson",                  {-376.20, 826.30, -3.00, 123.70, 1220.40, 200.00}},
        {!"Foster Valley",                {-2270.00, -430.20, -0.00, -2178.60, -324.10, 200.00}},
        {!"Foster Valley",                {-2178.60, -599.80, -0.00, -1794.90, -324.10, 200.00}},
        {!"Foster Valley",                {-2178.60, -1115.50, 0.00, -1794.90, -599.80, 200.00}},
        {!"Foster Valley",                {-2178.60, -1250.90, 0.00, -1794.90, -1115.50, 200.00}},
        {!"Frederick Bridge",             {2759.20, 296.50, 0.00, 2774.20, 594.70, 200.00}},
        {!"Gant Bridge",                  {-2741.40, 1659.60, -6.10, -2616.40, 2175.10, 200.00}},
        {!"Gant Bridge",                  {-2741.00, 1490.40, -6.10, -2616.40, 1659.60, 200.00}},
        {!"Ganton",                       {2222.50, -1852.80, -89.00, 2632.80, -1722.30, 110.90}},
        {!"Ganton",                       {2222.50, -1722.30, -89.00, 2632.80, -1628.50, 110.90}},
        {!"Garcia",                       {-2411.20, -222.50, -0.00, -2173.00, 265.20, 200.00}},
        {!"Garcia",                       {-2395.10, -222.50, -5.30, -2354.00, -204.70, 200.00}},
        {!"Garver Bridge",                {-1339.80, 828.10, -89.00, -1213.90, 1057.00, 110.90}},
        {!"Garver Bridge",                {-1213.90, 950.00, -89.00, -1087.90, 1178.90, 110.90}},
        {!"Garver Bridge",                {-1499.80, 696.40, -179.60, -1339.80, 925.30, 20.30}},
        {!"Glen Park",                    {1812.60, -1449.60, -89.00, 1996.90, -1350.70, 110.90}},
        {!"Glen Park",                    {1812.60, -1100.80, -89.00, 1994.30, -973.30, 110.90}},
        {!"Glen Park",                    {1812.60, -1350.70, -89.00, 2056.80, -1100.80, 110.90}},
        {!"Green Palms",                  {176.50, 1305.40, -3.00, 338.60, 1520.70, 200.00}},
        {!"Greenglass College",           {964.30, 1044.60, -89.00, 1197.30, 1203.20, 110.90}},
        {!"Greenglass College",           {964.30, 930.80, -89.00, 1166.50, 1044.60, 110.90}},
        {!"Hampton Barns",                {603.00, 264.30, 0.00, 761.90, 366.50, 200.00}},
        {!"Hankypanky Point",             {2576.90, 62.10, 0.00, 2759.20, 385.50, 200.00}},
        {!"Harry Gold Parkway",           {1777.30, 863.20, -89.00, 1817.30, 2342.80, 110.90}},
        {!"Hashbury",                     {-2593.40, -222.50, -0.00, -2411.20, 54.70, 200.00}},
        {!"Hilltop Farm",                 {967.30, -450.30, -3.00, 1176.70, -217.90, 200.00}},
        {!"Hunter Quarry",                {337.20, 710.80, -115.20, 860.50, 1031.70, 203.70}},
        {!"Idlewood",                     {1812.60, -1852.80, -89.00, 1971.60, -1742.30, 110.90}},
        {!"Idlewood",                     {1812.60, -1742.30, -89.00, 1951.60, -1602.30, 110.90}},
        {!"Idlewood",                     {1951.60, -1742.30, -89.00, 2124.60, -1602.30, 110.90}},
        {!"Idlewood",                     {1812.60, -1602.30, -89.00, 2124.60, -1449.60, 110.90}},
        {!"Idlewood",                     {2124.60, -1742.30, -89.00, 2222.50, -1494.00, 110.90}},
        {!"Idlewood",                     {1971.60, -1852.80, -89.00, 2222.50, -1742.30, 110.90}},
        {!"Jefferson",                    {1996.90, -1449.60, -89.00, 2056.80, -1350.70, 110.90}},
        {!"Jefferson",                    {2124.60, -1494.00, -89.00, 2266.20, -1449.60, 110.90}},
        {!"Jefferson",                    {2056.80, -1372.00, -89.00, 2281.40, -1210.70, 110.90}},
        {!"Jefferson",                    {2056.80, -1210.70, -89.00, 2185.30, -1126.30, 110.90}},
        {!"Jefferson",                    {2185.30, -1210.70, -89.00, 2281.40, -1154.50, 110.90}},
        {!"Jefferson",                    {2056.80, -1449.60, -89.00, 2266.20, -1372.00, 110.90}},
        {!"Julius Thruway East",          {2623.10, 943.20, -89.00, 2749.90, 1055.90, 110.90}},
        {!"Julius Thruway East",          {2685.10, 1055.90, -89.00, 2749.90, 2626.50, 110.90}},
        {!"Julius Thruway East",          {2536.40, 2442.50, -89.00, 2685.10, 2542.50, 110.90}},
        {!"Julius Thruway East",          {2625.10, 2202.70, -89.00, 2685.10, 2442.50, 110.90}},
        {!"Julius Thruway North",         {2498.20, 2542.50, -89.00, 2685.10, 2626.50, 110.90}},
        {!"Julius Thruway North",         {2237.40, 2542.50, -89.00, 2498.20, 2663.10, 110.90}},
        {!"Julius Thruway North",         {2121.40, 2508.20, -89.00, 2237.40, 2663.10, 110.90}},
        {!"Julius Thruway North",         {1938.80, 2508.20, -89.00, 2121.40, 2624.20, 110.90}},
        {!"Julius Thruway North",         {1534.50, 2433.20, -89.00, 1848.40, 2583.20, 110.90}},
        {!"Julius Thruway North",         {1848.40, 2478.40, -89.00, 1938.80, 2553.40, 110.90}},
        {!"Julius Thruway North",         {1704.50, 2342.80, -89.00, 1848.40, 2433.20, 110.90}},
        {!"Julius Thruway North",         {1377.30, 2433.20, -89.00, 1534.50, 2507.20, 110.90}},
        {!"Julius Thruway South",         {1457.30, 823.20, -89.00, 2377.30, 863.20, 110.90}},
        {!"Julius Thruway South",         {2377.30, 788.80, -89.00, 2537.30, 897.90, 110.90}},
        {!"Julius Thruway West",          {1197.30, 1163.30, -89.00, 1236.60, 2243.20, 110.90}},
        {!"Julius Thruway West",          {1236.60, 2142.80, -89.00, 1297.40, 2243.20, 110.90}},
        {!"Juniper Hill",                 {-2533.00, 578.30, -7.60, -2274.10, 968.30, 200.00}},
        {!"Juniper Hollow",               {-2533.00, 968.30, -6.10, -2274.10, 1358.90, 200.00}},
        {!"K.A.C.C. Military Fuels",      {2498.20, 2626.50, -89.00, 2749.90, 2861.50, 110.90}},
        {!"Kincaid Bridge",               {-1339.80, 599.20, -89.00, -1213.90, 828.10, 110.90}},
        {!"Kincaid Bridge",               {-1213.90, 721.10, -89.00, -1087.90, 950.00, 110.90}},
        {!"Kincaid Bridge",               {-1087.90, 855.30, -89.00, -961.90, 986.20, 110.90}},
        {!"King's",                       {-2329.30, 458.40, -7.60, -1993.20, 578.30, 200.00}},
        {!"King's",                       {-2411.20, 265.20, -9.10, -1993.20, 373.50, 200.00}},
        {!"King's",                       {-2253.50, 373.50, -9.10, -1993.20, 458.40, 200.00}},
        {!"LVA Freight Depot",            {1457.30, 863.20, -89.00, 1777.40, 1143.20, 110.90}},
        {!"LVA Freight Depot",            {1375.60, 919.40, -89.00, 1457.30, 1203.20, 110.90}},
        {!"LVA Freight Depot",            {1277.00, 1087.60, -89.00, 1375.60, 1203.20, 110.90}},
        {!"LVA Freight Depot",            {1315.30, 1044.60, -89.00, 1375.60, 1087.60, 110.90}},
        {!"LVA Freight Depot",            {1236.60, 1163.40, -89.00, 1277.00, 1203.20, 110.90}},
        {!"Las Barrancas",                {-926.10, 1398.70, -3.00, -719.20, 1634.60, 200.00}},
        {!"Las Brujas",                   {-365.10, 2123.00, -3.00, -208.50, 2217.60, 200.00}},
        {!"Las Colinas",                  {1994.30, -1100.80, -89.00, 2056.80, -920.80, 110.90}},
        {!"Las Colinas",                  {2056.80, -1126.30, -89.00, 2126.80, -920.80, 110.90}},
        {!"Las Colinas",                  {2185.30, -1154.50, -89.00, 2281.40, -934.40, 110.90}},
        {!"Las Colinas",                  {2126.80, -1126.30, -89.00, 2185.30, -934.40, 110.90}},
        {!"Las Colinas",                  {2747.70, -1120.00, -89.00, 2959.30, -945.00, 110.90}},
        {!"Las Colinas",                  {2632.70, -1135.00, -89.00, 2747.70, -945.00, 110.90}},
        {!"Las Colinas",                  {2281.40, -1135.00, -89.00, 2632.70, -945.00, 110.90}},
        {!"Las Payasadas",                {-354.30, 2580.30, 2.00, -133.60, 2816.80, 200.00}},
        {!"Las Venturas Airport",         {1236.60, 1203.20, -89.00, 1457.30, 1883.10, 110.90}},
        {!"Las Venturas Airport",         {1457.30, 1203.20, -89.00, 1777.30, 1883.10, 110.90}},
        {!"Las Venturas Airport",         {1457.30, 1143.20, -89.00, 1777.40, 1203.20, 110.90}},
        {!"Las Venturas Airport",         {1515.80, 1586.40, -12.50, 1729.90, 1714.50, 87.50}},
        {!"Last Dime Motel",              {1823.00, 596.30, -89.00, 1997.20, 823.20, 110.90}},
        {!"Leafy Hollow",                 {-1166.90, -1856.00, 0.00, -815.60, -1602.00, 200.00}},
        {!"Liberty City",                 {-1000.00, 400.00, 1300.00, -700.00, 600.00, 1400.00}},
        {!"Lil' Probe Inn",               {-90.20, 1286.80, -3.00, 153.80, 1554.10, 200.00}},
        {!"Linden Side",                  {2749.90, 943.20, -89.00, 2923.30, 1198.90, 110.90}},
        {!"Linden Station",               {2749.90, 1198.90, -89.00, 2923.30, 1548.90, 110.90}},
        {!"Linden Station",               {2811.20, 1229.50, -39.50, 2861.20, 1407.50, 60.40}},
        {!"Little Mexico",                {1701.90, -1842.20, -89.00, 1812.60, -1722.20, 110.90}},
        {!"Little Mexico",                {1758.90, -1722.20, -89.00, 1812.60, -1577.50, 110.90}},
        {!"Los Flores",                   {2581.70, -1454.30, -89.00, 2632.80, -1393.40, 110.90}},
        {!"Los Flores",                   {2581.70, -1393.40, -89.00, 2747.70, -1135.00, 110.90}},
        {!"Los Santos International",     {1249.60, -2394.30, -89.00, 1852.00, -2179.20, 110.90}},
        {!"Los Santos International",     {1852.00, -2394.30, -89.00, 2089.00, -2179.20, 110.90}},
        {!"Los Santos International",     {1382.70, -2730.80, -89.00, 2201.80, -2394.30, 110.90}},
        {!"Los Santos International",     {1974.60, -2394.30, -39.00, 2089.00, -2256.50, 60.90}},
        {!"Los Santos International",     {1400.90, -2669.20, -39.00, 2189.80, -2597.20, 60.90}},
        {!"Los Santos International",     {2051.60, -2597.20, -39.00, 2152.40, -2394.30, 60.90}},
        {!"Marina",                       {647.70, -1804.20, -89.00, 851.40, -1577.50, 110.90}},
        {!"Marina",                       {647.70, -1577.50, -89.00, 807.90, -1416.20, 110.90}},
        {!"Marina",                       {807.90, -1577.50, -89.00, 926.90, -1416.20, 110.90}},
        {!"Market",                       {787.40, -1416.20, -89.00, 1072.60, -1310.20, 110.90}},
        {!"Market",                       {952.60, -1310.20, -89.00, 1072.60, -1130.80, 110.90}},
        {!"Market",                       {1072.60, -1416.20, -89.00, 1370.80, -1130.80, 110.90}},
        {!"Market",                       {926.90, -1577.50, -89.00, 1370.80, -1416.20, 110.90}},
        {!"Market Station",               {787.40, -1410.90, -34.10, 866.00, -1310.20, 65.80}},
        {!"Martin Bridge",                {-222.10, 293.30, 0.00, -122.10, 476.40, 200.00}},
        {!"Missionary Hill",              {-2994.40, -811.20, 0.00, -2178.60, -430.20, 200.00}},
        {!"Montgomery",                   {1119.50, 119.50, -3.00, 1451.40, 493.30, 200.00}},
        {!"Montgomery",                   {1451.40, 347.40, -6.10, 1582.40, 420.80, 200.00}},
        {!"Montgomery Intersection",      {1546.60, 208.10, 0.00, 1745.80, 347.40, 200.00}},
        {!"Montgomery Intersection",      {1582.40, 347.40, 0.00, 1664.60, 401.70, 200.00}},
        {!"Mulholland",                   {1414.00, -768.00, -89.00, 1667.60, -452.40, 110.90}},
        {!"Mulholland",                   {1281.10, -452.40, -89.00, 1641.10, -290.90, 110.90}},
        {!"Mulholland",                   {1269.10, -768.00, -89.00, 1414.00, -452.40, 110.90}},
        {!"Mulholland",                   {1357.00, -926.90, -89.00, 1463.90, -768.00, 110.90}},
        {!"Mulholland",                   {1318.10, -910.10, -89.00, 1357.00, -768.00, 110.90}},
        {!"Mulholland",                   {1169.10, -910.10, -89.00, 1318.10, -768.00, 110.90}},
        {!"Mulholland",                   {768.60, -954.60, -89.00, 952.60, -860.60, 110.90}},
        {!"Mulholland",                   {687.80, -860.60, -89.00, 911.80, -768.00, 110.90}},
        {!"Mulholland",                   {737.50, -768.00, -89.00, 1142.20, -674.80, 110.90}},
        {!"Mulholland",                   {1096.40, -910.10, -89.00, 1169.10, -768.00, 110.90}},
        {!"Mulholland",                   {952.60, -937.10, -89.00, 1096.40, -860.60, 110.90}},
        {!"Mulholland",                   {911.80, -860.60, -89.00, 1096.40, -768.00, 110.90}},
        {!"Mulholland",                   {861.00, -674.80, -89.00, 1156.50, -600.80, 110.90}},
        {!"Mulholland Intersection",      {1463.90, -1150.80, -89.00, 1812.60, -768.00, 110.90}},
        {!"North Rock",                   {2285.30, -768.00, 0.00, 2770.50, -269.70, 200.00}},
        {!"Ocean Docks",                  {2373.70, -2697.00, -89.00, 2809.20, -2330.40, 110.90}},
        {!"Ocean Docks",                  {2201.80, -2418.30, -89.00, 2324.00, -2095.00, 110.90}},
        {!"Ocean Docks",                  {2324.00, -2302.30, -89.00, 2703.50, -2145.10, 110.90}},
        {!"Ocean Docks",                  {2089.00, -2394.30, -89.00, 2201.80, -2235.80, 110.90}},
        {!"Ocean Docks",                  {2201.80, -2730.80, -89.00, 2324.00, -2418.30, 110.90}},
        {!"Ocean Docks",                  {2703.50, -2302.30, -89.00, 2959.30, -2126.90, 110.90}},
        {!"Ocean Docks",                  {2324.00, -2145.10, -89.00, 2703.50, -2059.20, 110.90}},
        {!"Ocean Flats",                  {-2994.40, 277.40, -9.10, -2867.80, 458.40, 200.00}},
        {!"Ocean Flats",                  {-2994.40, -222.50, -0.00, -2593.40, 277.40, 200.00}},
        {!"Ocean Flats",                  {-2994.40, -430.20, -0.00, -2831.80, -222.50, 200.00}},
        {!"Octane Springs",               {338.60, 1228.50, 0.00, 664.30, 1655.00, 200.00}},
        {!"Old Venturas Strip",           {2162.30, 2012.10, -89.00, 2685.10, 2202.70, 110.90}},
        {!"Palisades",                    {-2994.40, 458.40, -6.10, -2741.00, 1339.60, 200.00}},
        {!"Palomino Creek",               {2160.20, -149.00, 0.00, 2576.90, 228.30, 200.00}},
        {!"Paradiso",                     {-2741.00, 793.40, -6.10, -2533.00, 1268.40, 200.00}},
        {!"Pershing Square",              {1440.90, -1722.20, -89.00, 1583.50, -1577.50, 110.90}},
        {!"Pilgrim",                      {2437.30, 1383.20, -89.00, 2624.40, 1783.20, 110.90}},
        {!"Pilgrim",                      {2624.40, 1383.20, -89.00, 2685.10, 1783.20, 110.90}},
        {!"Pilson Intersection",          {1098.30, 2243.20, -89.00, 1377.30, 2507.20, 110.90}},
        {!"Pirates in Men's Pants",       {1817.30, 1469.20, -89.00, 2027.40, 1703.20, 110.90}},
        {!"Playa del Seville",            {2703.50, -2126.90, -89.00, 2959.30, -1852.80, 110.90}},
        {!"Prickle Pine",                 {1534.50, 2583.20, -89.00, 1848.40, 2863.20, 110.90}},
        {!"Prickle Pine",                 {1117.40, 2507.20, -89.00, 1534.50, 2723.20, 110.90}},
        {!"Prickle Pine",                 {1848.40, 2553.40, -89.00, 1938.80, 2863.20, 110.90}},
        {!"Prickle Pine",                 {1938.80, 2624.20, -89.00, 2121.40, 2861.50, 110.90}},
        {!"Queens",                       {-2533.00, 458.40, 0.00, -2329.30, 578.30, 200.00}},
        {!"Queens",                       {-2593.40, 54.70, 0.00, -2411.20, 458.40, 200.00}},
        {!"Queens",                       {-2411.20, 373.50, 0.00, -2253.50, 458.40, 200.00}},
        {!"Randolph Industrial Estate",   {1558.00, 596.30, -89.00, 1823.00, 823.20, 110.90}},
        {!"Redsands East",                {1817.30, 2011.80, -89.00, 2106.70, 2202.70, 110.90}},
        {!"Redsands East",                {1817.30, 2202.70, -89.00, 2011.90, 2342.80, 110.90}},
        {!"Redsands East",                {1848.40, 2342.80, -89.00, 2011.90, 2478.40, 110.90}},
        {!"Redsands West",                {1236.60, 1883.10, -89.00, 1777.30, 2142.80, 110.90}},
        {!"Redsands West",                {1297.40, 2142.80, -89.00, 1777.30, 2243.20, 110.90}},
        {!"Redsands West",                {1377.30, 2243.20, -89.00, 1704.50, 2433.20, 110.90}},
        {!"Redsands West",                {1704.50, 2243.20, -89.00, 1777.30, 2342.80, 110.90}},
        {!"Regular Tom",                  {-405.70, 1712.80, -3.00, -276.70, 1892.70, 200.00}},
        {!"Richman",                      {647.50, -1118.20, -89.00, 787.40, -954.60, 110.90}},
        {!"Richman",                      {647.50, -954.60, -89.00, 768.60, -860.60, 110.90}},
        {!"Richman",                      {225.10, -1369.60, -89.00, 334.50, -1292.00, 110.90}},
        {!"Richman",                      {225.10, -1292.00, -89.00, 466.20, -1235.00, 110.90}},
        {!"Richman",                      {72.60, -1404.90, -89.00, 225.10, -1235.00, 110.90}},
        {!"Richman",                      {72.60, -1235.00, -89.00, 321.30, -1008.10, 110.90}},
        {!"Richman",                      {321.30, -1235.00, -89.00, 647.50, -1044.00, 110.90}},
        {!"Richman",                      {321.30, -1044.00, -89.00, 647.50, -860.60, 110.90}},
        {!"Richman",                      {321.30, -860.60, -89.00, 687.80, -768.00, 110.90}},
        {!"Richman",                      {321.30, -768.00, -89.00, 700.70, -674.80, 110.90}},
        {!"Robada Intersection",          {-1119.00, 1178.90, -89.00, -862.00, 1351.40, 110.90}},
        {!"Roca Escalante",               {2237.40, 2202.70, -89.00, 2536.40, 2542.50, 110.90}},
        {!"Roca Escalante",               {2536.40, 2202.70, -89.00, 2625.10, 2442.50, 110.90}},
        {!"Rockshore East",               {2537.30, 676.50, -89.00, 2902.30, 943.20, 110.90}},
        {!"Rockshore West",               {1997.20, 596.30, -89.00, 2377.30, 823.20, 110.90}},
        {!"Rockshore West",               {2377.30, 596.30, -89.00, 2537.30, 788.80, 110.90}},
        {!"Rodeo",                        {72.60, -1684.60, -89.00, 225.10, -1544.10, 110.90}},
        {!"Rodeo",                        {72.60, -1544.10, -89.00, 225.10, -1404.90, 110.90}},
        {!"Rodeo",                        {225.10, -1684.60, -89.00, 312.80, -1501.90, 110.90}},
        {!"Rodeo",                        {225.10, -1501.90, -89.00, 334.50, -1369.60, 110.90}},
        {!"Rodeo",                        {334.50, -1501.90, -89.00, 422.60, -1406.00, 110.90}},
        {!"Rodeo",                        {312.80, -1684.60, -89.00, 422.60, -1501.90, 110.90}},
        {!"Rodeo",                        {422.60, -1684.60, -89.00, 558.00, -1570.20, 110.90}},
        {!"Rodeo",                        {558.00, -1684.60, -89.00, 647.50, -1384.90, 110.90}},
        {!"Rodeo",                        {466.20, -1570.20, -89.00, 558.00, -1385.00, 110.90}},
        {!"Rodeo",                        {422.60, -1570.20, -89.00, 466.20, -1406.00, 110.90}},
        {!"Rodeo",                        {466.20, -1385.00, -89.00, 647.50, -1235.00, 110.90}},
        {!"Rodeo",                        {334.50, -1406.00, -89.00, 466.20, -1292.00, 110.90}},
        {!"Royal Casino",                 {2087.30, 1383.20, -89.00, 2437.30, 1543.20, 110.90}},
        {!"San Andreas Sound",            {2450.30, 385.50, -100.00, 2759.20, 562.30, 200.00}},
        {!"Santa Flora",                  {-2741.00, 458.40, -7.60, -2533.00, 793.40, 200.00}},
        {!"Santa Maria Beach",            {342.60, -2173.20, -89.00, 647.70, -1684.60, 110.90}},
        {!"Santa Maria Beach",            {72.60, -2173.20, -89.00, 342.60, -1684.60, 110.90}},
        {!"Shady Cabin",                  {-1632.80, -2263.40, -3.00, -1601.30, -2231.70, 200.00}},
        {!"Shady Creeks",                 {-1820.60, -2643.60, -8.00, -1226.70, -1771.60, 200.00}},
        {!"Shady Creeks",                 {-2030.10, -2174.80, -6.10, -1820.60, -1771.60, 200.00}},
        {!"Sobell Rail Yards",            {2749.90, 1548.90, -89.00, 2923.30, 1937.20, 110.90}},
        {!"Spinybed",                     {2121.40, 2663.10, -89.00, 2498.20, 2861.50, 110.90}},
        {!"Starfish Casino",              {2437.30, 1783.20, -89.00, 2685.10, 2012.10, 110.90}},
        {!"Starfish Casino",              {2437.30, 1858.10, -39.00, 2495.00, 1970.80, 60.90}},
        {!"Starfish Casino",              {2162.30, 1883.20, -89.00, 2437.30, 2012.10, 110.90}},
        {!"Temple",                       {1252.30, -1130.80, -89.00, 1378.30, -1026.30, 110.90}},
        {!"Temple",                       {1252.30, -1026.30, -89.00, 1391.00, -926.90, 110.90}},
        {!"Temple",                       {1252.30, -926.90, -89.00, 1357.00, -910.10, 110.90}},
        {!"Temple",                       {952.60, -1130.80, -89.00, 1096.40, -937.10, 110.90}},
        {!"Temple",                       {1096.40, -1130.80, -89.00, 1252.30, -1026.30, 110.90}},
        {!"Temple",                       {1096.40, -1026.30, -89.00, 1252.30, -910.10, 110.90}},
        {!"The Camel's Toe",              {2087.30, 1203.20, -89.00, 2640.40, 1383.20, 110.90}},
        {!"The Clown's Pocket",           {2162.30, 1783.20, -89.00, 2437.30, 1883.20, 110.90}},
        {!"The Emerald Isle",             {2011.90, 2202.70, -89.00, 2237.40, 2508.20, 110.90}},
        {!"The Farm",                     {-1209.60, -1317.10, 114.90, -908.10, -787.30, 251.90}},
        {!"The Four Dragons Casino",      {1817.30, 863.20, -89.00, 2027.30, 1083.20, 110.90}},
        {!"The High Roller",              {1817.30, 1283.20, -89.00, 2027.30, 1469.20, 110.90}},
        {!"The Mako Span",                {1664.60, 401.70, 0.00, 1785.10, 567.20, 200.00}},
        {!"The Panopticon",               {-947.90, -304.30, -1.10, -319.60, 327.00, 200.00}},
        {!"The Pink Swan",                {1817.30, 1083.20, -89.00, 2027.30, 1283.20, 110.90}},
        {!"The Sherman Dam",              {-968.70, 1929.40, -3.00, -481.10, 2155.20, 200.00}},
        {!"The Strip",                    {2027.40, 863.20, -89.00, 2087.30, 1703.20, 110.90}},
        {!"The Strip",                    {2106.70, 1863.20, -89.00, 2162.30, 2202.70, 110.90}},
        {!"The Strip",                    {2027.40, 1783.20, -89.00, 2162.30, 1863.20, 110.90}},
        {!"The Strip",                    {2027.40, 1703.20, -89.00, 2137.40, 1783.20, 110.90}},
        {!"The Visage",                   {1817.30, 1863.20, -89.00, 2106.70, 2011.80, 110.90}},
        {!"The Visage",                   {1817.30, 1703.20, -89.00, 2027.40, 1863.20, 110.90}},
        {!"Unity Station",                {1692.60, -1971.80, -20.40, 1812.60, -1932.80, 79.50}},
        {!"Valle Ocultado",               {-936.60, 2611.40, 2.00, -715.90, 2847.90, 200.00}},
        {!"Verdant Bluffs",               {930.20, -2488.40, -89.00, 1249.60, -2006.70, 110.90}},
        {!"Verdant Bluffs",               {1073.20, -2006.70, -89.00, 1249.60, -1842.20, 110.90}},
        {!"Verdant Bluffs",               {1249.60, -2179.20, -89.00, 1692.60, -1842.20, 110.90}},
        {!"Verdant Meadows",              {37.00, 2337.10, -3.00, 435.90, 2677.90, 200.00}},
        {!"Verona Beach",                 {647.70, -2173.20, -89.00, 930.20, -1804.20, 110.90}},
        {!"Verona Beach",                 {930.20, -2006.70, -89.00, 1073.20, -1804.20, 110.90}},
        {!"Verona Beach",                 {851.40, -1804.20, -89.00, 1046.10, -1577.50, 110.90}},
        {!"Verona Beach",                 {1161.50, -1722.20, -89.00, 1323.90, -1577.50, 110.90}},
        {!"Verona Beach",                 {1046.10, -1722.20, -89.00, 1161.50, -1577.50, 110.90}},
        {!"Vinewood",                     {787.40, -1310.20, -89.00, 952.60, -1130.80, 110.90}},
        {!"Vinewood",                     {787.40, -1130.80, -89.00, 952.60, -954.60, 110.90}},
        {!"Vinewood",                     {647.50, -1227.20, -89.00, 787.40, -1118.20, 110.90}},
        {!"Vinewood",                     {647.70, -1416.20, -89.00, 787.40, -1227.20, 110.90}},
        {!"Whitewood Estates",            {883.30, 1726.20, -89.00, 1098.30, 2507.20, 110.90}},
        {!"Whitewood Estates",            {1098.30, 1726.20, -89.00, 1197.30, 2243.20, 110.90}},
        {!"Willowfield",                  {1970.60, -2179.20, -89.00, 2089.00, -1852.80, 110.90}},
        {!"Willowfield",                  {2089.00, -2235.80, -89.00, 2201.80, -1989.90, 110.90}},
        {!"Willowfield",                  {2089.00, -1989.90, -89.00, 2324.00, -1852.80, 110.90}},
        {!"Willowfield",                  {2201.80, -2095.00, -89.00, 2324.00, -1989.90, 110.90}},
        {!"Willowfield",                  {2541.70, -1941.40, -89.00, 2703.50, -1852.80, 110.90}},
        {!"Willowfield",                  {2324.00, -2059.20, -89.00, 2541.70, -1852.80, 110.90}},
        {!"Willowfield",                  {2541.70, -2059.20, -89.00, 2703.50, -1941.40, 110.90}},
        {!"Yellow Bell Station",          {1377.40, 2600.40, -21.90, 1492.40, 2687.30, 78.00}},
        {!"Los Santos",                   {44.60, -2892.90, -242.90, 2997.00, -768.00, 900.00}},
        {!"Las Venturas",                 {869.40, 596.30, -242.90, 2997.00, 2993.80, 900.00}},
        {!"Bone County",                  {-480.50, 596.30, -242.90, 869.40, 2993.80, 900.00}},
        {!"Tierra Robada",                {-2997.40, 1659.60, -242.90, -480.50, 2993.80, 900.00}},
        {!"Tierra Robada",                {-1213.90, 596.30, -242.90, -480.50, 1659.60, 900.00}},
        {!"San Fierro",                   {-2997.40, -1115.50, -242.90, -1213.90, 1659.60, 900.00}},
        {!"Red County",                   {-1213.90, -768.00, -242.90, 2997.00, 596.30, 900.00}},
        {!"Flint County",                 {-1213.90, -2892.90, -242.90, 44.60, -768.00, 900.00}},
        {!"Whetstone",                    {-2997.40, -2892.90, -242.90, -1213.90, -1115.50, 900.00}}
    };
    new
        name[32] = "San Andreas";

    for (new i = 0; i != sizeof(g_arrZoneData); i ++) if((fX >= g_arrZoneData[i][e_ZoneArea][0] && fX <= g_arrZoneData[i][e_ZoneArea][3]) && (fY >= g_arrZoneData[i][e_ZoneArea][1] && fY <= g_arrZoneData[i][e_ZoneArea][4]) && (fZ >= g_arrZoneData[i][e_ZoneArea][2] && fZ <= g_arrZoneData[i][e_ZoneArea][5])) {
        strunpack(name, g_arrZoneData[i][e_ZoneName]);

        break;
    }
    return name;
}

ReturnName(playerid)
{
    static
        name[MAX_PLAYER_NAME + 1];

    GetPlayerName(playerid, name, sizeof(name));
    if(pData[playerid][pMaskOn] == 1 && pData[playerid][pAdminDuty] == 0)
        format(name, sizeof(name), "Mask_#%d", pData[playerid][pMaskID]);

    return name;
}

ReturnName2(playerid)
{
    static
        name[MAX_PLAYER_NAME + 1];

    GetPlayerName(playerid, name, sizeof(name));
	for (new i = 0, len = strlen(name); i < len; i ++) {
			if(name[i] == '_') name[i] = ' ';
	}
    return name;
}

//Format Money
FormatMoney(cCash)
{
    new szStr[18], dollar[40];
    format(szStr, sizeof(szStr), "%i", cCash);

    for(new iLen = strlen(szStr) - 3; iLen > 0; iLen -= 3)
    {
        strins(szStr, ",", iLen);
    }
	format(dollar, sizeof(dollar), "%s", szStr);
    return dollar;
}

RandomEx(min, max)
{
    return random(max - min) + min;
}

IsNumeric(const str[])
{
    for (new i = 0, l = strlen(str); i != l; i ++)
    {
        if(i == 0 && str[0] == '-')
            continue;

        else if(str[i] < '0' || str[i] > '9')
            return 0;
    }
    return 1;
}

//Date and Time
GetMonth(bulan)
{
    static
        month[12];

    switch (bulan) {
        case 1: month = "January";
        case 2: month = "February";
        case 3: month = "March";
        case 4: month = "April";
        case 5: month = "May";
        case 6: month = "June";
        case 7: month = "July";
        case 8: month = "August";
        case 9: month = "September";
        case 10: month = "October";
        case 11: month = "November";
        case 12: month = "December";
    }
    return month;
}

ReturnTime()
{
    static
        date[6],
        string[72];

    getdate(date[2], date[1], date[0]);
    gettime(date[3], date[4], date[5]);

    format(string, sizeof(string), "%02d %s %d, %02d:%02d:%02d", date[0],GetMonth(date[1]), date[2], date[3], date[4], date[5]);
    return string;
}

GetName(playerid)
{
    new name[ 64 ];
    GetPlayerName(playerid, name, sizeof( name ));
    return name;
}

LoadingObject(playerid)
{
	ShowDiplay(playerid, "Load Map", "In object rendering", 3);
    TogglePlayerControllable(playerid, 0);
    SetTimerEx("DelayUnfreeze", 3000, 0, "i", playerid);
}

Function:DelayUnfreeze(playerid)
{
    TogglePlayerControllable(playerid, 1);
}

StopStream(playerid)
{
	DeletePVar(playerid, "pAudioStream");
    StopAudioStreamForPlayer(playerid);
}

PlayStream(playerid, url[], Float:posX = 0.0, Float:posY = 0.0, Float:posZ = 0.0, Float:distance = 50.0, usepos = 0)
{
	if(GetPVarType(playerid, "pAudioStream")) StopAudioStreamForPlayer(playerid);
	else SetPVarInt(playerid, "pAudioStream", 1);
    PlayAudioStreamForPlayer(playerid, url, posX, posY, posZ, distance, usepos);
}

PickUpBoombox(playerid)
{
    foreach(new i : Player)
	{
 		if(IsPlayerInDynamicArea(i, GetPVarInt(playerid, "BBArea")))
   		{
     		StopStream(i);
		}
	}
	DeletePVar(playerid, "BBArea");
	DestroyDynamicObject(GetPVarInt(playerid, "PlacedBB"));
	DestroyDynamic3DTextLabel(Text3D:GetPVarInt(playerid, "BBLabel"));
	DeletePVar(playerid, "PlacedBB"); DeletePVar(playerid, "BBLabel");
 	DeletePVar(playerid, "BBX"); DeletePVar(playerid, "BBY"); DeletePVar(playerid, "BBZ");
	DeletePVar(playerid, "BBInt");
	DeletePVar(playerid, "BBVW");
	DeletePVar(playerid, "BBStation");
	return 1;
}

HideModshopTD(playerid)
{
	for(new i; i < 7; i++)
	{
	    PlayerTextDrawHide(playerid, MODTD[playerid][i]);
	}
	PlayerTextDrawHide(playerid, PLUSX[playerid]);
	PlayerTextDrawHide(playerid, MINX[playerid]);
	PlayerTextDrawHide(playerid, PLUSY[playerid]);
	PlayerTextDrawHide(playerid, MINY[playerid]);
	PlayerTextDrawHide(playerid, PLUSZ[playerid]);
	PlayerTextDrawHide(playerid, MINZ[playerid]);
	PlayerTextDrawHide(playerid, PLUSRX[playerid]);
	PlayerTextDrawHide(playerid, MINRX[playerid]);
	PlayerTextDrawHide(playerid, PLUSRY[playerid]);
	PlayerTextDrawHide(playerid, MINRY[playerid]);
	PlayerTextDrawHide(playerid, PLUSRZ[playerid]);
	PlayerTextDrawHide(playerid, MINRZ[playerid]);
	PlayerTextDrawHide(playerid, MODFINISH[playerid]);
	CancelSelectTextDraw(playerid);
	pData[playerid][pModifing] = false;
	return 1;
}

ShowModshopTD(playerid)
{
	for(new i; i < 7; i++)
	{
	    PlayerTextDrawShow(playerid, MODTD[playerid][i]);
	}
	PlayerTextDrawShow(playerid, PLUSX[playerid]);
	PlayerTextDrawShow(playerid, MINX[playerid]);
	PlayerTextDrawShow(playerid, PLUSY[playerid]);
	PlayerTextDrawShow(playerid, MINY[playerid]);
	PlayerTextDrawShow(playerid, PLUSZ[playerid]);
	PlayerTextDrawShow(playerid, MINZ[playerid]);
	PlayerTextDrawShow(playerid, PLUSRX[playerid]);
	PlayerTextDrawShow(playerid, MINRX[playerid]);
	PlayerTextDrawShow(playerid, PLUSRY[playerid]);
	PlayerTextDrawShow(playerid, MINRY[playerid]);
	PlayerTextDrawShow(playerid, PLUSRZ[playerid]);
	PlayerTextDrawShow(playerid, MINRZ[playerid]);
	PlayerTextDrawShow(playerid, MODFINISH[playerid]);
	SelectTextDraw(playerid, COLOR_YELLOW);
	pData[playerid][pModifing] = true;
	return 1;
}

UpdatePlayerStreamer(playerid)
{
	new Float:pos[3];
	GetPlayerPos(playerid, pos[0], pos[1], pos[2]);
	foreach(new i : Player)
	{
	    if(IsPlayerInRangeOfPoint(i, 20.0, pos[0], pos[1], pos[2]))
	    {
	        Streamer_Update(i);
		}
	}
	return 1;
}

Convert(number)
{
	new sting[100];
	new hours = 0, mins = 0, secs = 0;
	hours = floatround(number / 3600);
	mins = floatround((number / 60) - (hours * 60));
	secs = floatround(number - ((hours * 3600) + (mins * 60)));
	if(hours > 0) format(sting, 100, "%d:%02dm", hours, mins);
	else format(sting, 100, "%d:%02d", mins, secs);
	return sting;
}

ShowPersonalData(playerid, targetid)
{
	new str[3500], lic[59], truck[59], boat[59], aairpot[59], skck[59], veh[800];

	if(pData[targetid][pDriveLic] == 1)
	{
		lic = ""YELLOW_E"Passed"WHITE_E"";
	}
	else
	{
		lic = ""RED_E"Not Passed"WHITE_E"";
	}

	if(pData[targetid][pTruckerLic] == 1)
	{
		truck = ""YELLOW_E"Passed"WHITE_E"";
	}
	else
	{
		truck = ""RED_E"Not Passed"WHITE_E"";
	}

	if(pData[targetid][pBoatLic] == 1)
	{
		boat = ""YELLOW_E"Passed"WHITE_E"";
	}
	else
	{
		boat = ""RED_E"Not Passed"WHITE_E"";
	}

	if(pData[targetid][pFlyLic] == 1)
	{
		aairpot = ""YELLOW_E"Passed"WHITE_E"";
	}
	else
	{
		aairpot = ""RED_E"Not Passed"WHITE_E"";
	}

	if(pData[targetid][pSkckLic] == 1)
	{
		skck = ""YELLOW_E"Passed"WHITE_E"";
	}
	else
	{
		skck = ""RED_E"Not Passed"WHITE_E"";
	}

	foreach(new i : PVehicles)
	{
		if(pvData[i][cOwner] == pData[targetid][pID])
		{
			if(strcmp(pvData[i][cPlate], "NoHave"))
			{
				format(veh, sizeof(veh), "%s%s - %s\n", veh, GetVehicleModelName(pvData[i][cModel]), pvData[i][cPlate]);
			}
			else
			{
				format(veh, sizeof(veh), "%s%s - NoHave\n", veh, GetVehicleModelName(pvData[i][cModel]));
			}
		}
	}

	format
	(
		str, sizeof(str),
		""GREEN_E"(A) Personal Information"WHITE_E"\n"\
		"Name: "YELLOW_E"%s"WHITE_E"\n"\
		"Phone Number: "YELLOW_E"%d"WHITE_E"\n\n"\
		""GREEN_E"(B) Registered Job"WHITE_E"\n"\
		"1st Job: "YELLOW_E"%s"WHITE_E"\n"\
		"2nd Job: "YELLOW_E"%s"WHITE_E"\n\n"\
		""GREEN_E"(C) License"WHITE_E"\n"\
		"Driving License A: %s\n\n"\
		"Driving License B: %s\n\n"\
		"Driving License C: %s\n\n"\
		"Driving License D: %s\n\n"\
		"SKCK: %s\n\n"\
		""GREEN_E"(D) Registered Vehicle"WHITE_E"\n"\
		"%s\n",
		pData[targetid][pName], pData[targetid][pPhone], GetJobName(pData[targetid][pJob]), GetJobName(pData[targetid][pJob2]),
		lic, truck, boat, aairpot, skck, veh
	);

	ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "User Summary", str, "Close", "");
    /*PlayerTextDrawSetPreviewModel(playerid, SKINTD_0[playerid], pData[targetid][pSkin]);
    PlayerTextDrawSetPreviewModel(playerid, SKINTD_1[playerid], pData[targetid][pSkin]);

	CreateMDC(playerid);

	new str[312], sext[40];

	if(pData[targetid][pGender] == 1) { sext = "Male"; } else { sext = "Female"; }

	format(str, sizeof(str), "%s", pData[targetid][pName]);
	PlayerTextDrawSetString(playerid, NAMETD[playerid], str);

	format(str, sizeof(str), "%s", pData[targetid][pAge]);
	PlayerTextDrawSetString(playerid, AGETD[playerid], str);

	format(str, sizeof(str), "%s", sext);
	PlayerTextDrawSetString(playerid, ORIGINTD[playerid], str);

	format(str, sizeof(str), "%d30012020", pData[targetid][pID]);
	PlayerTextDrawSetString(playerid, IDTD[playerid], str);*/
	return 1;
}

/*CreateMDC(playerid)
{
	for (new i = 0; i < 10; i ++)
	{
	    PlayerTextDrawShow(playerid, MDCTD[playerid][i]);
	}
	PlayerTextDrawShow(playerid, SKINTD_0[playerid]);
	PlayerTextDrawShow(playerid, SKINTD_1[playerid]);
	PlayerTextDrawShow(playerid, AGETD[playerid]);
	PlayerTextDrawShow(playerid, NAMETD[playerid]);
	PlayerTextDrawShow(playerid, IDTD[playerid]);
	PlayerTextDrawShow(playerid, EXITTD[playerid]);
	PlayerTextDrawShow(playerid, ORIGINTD[playerid]);
	SelectTextDraw(playerid, COLOR_YELLOW);
	return 1;
}*/

DestroyMDC(playerid)
{
	for (new i = 0; i < 10; i ++)
	{
	    PlayerTextDrawHide(playerid, MDCTD[playerid][i]);
	}
	PlayerTextDrawHide(playerid, SKINTD_0[playerid]);
	PlayerTextDrawHide(playerid, SKINTD_1[playerid]);
	PlayerTextDrawHide(playerid, AGETD[playerid]);
	// PlayerTextDrawHide(playerid, NAMETD[playerid]);
	PlayerTextDrawHide(playerid, IDTD[playerid]);
	PlayerTextDrawHide(playerid, EXITTD[playerid]);
	PlayerTextDrawHide(playerid, ORIGINTD[playerid]);
	CancelSelectTextDraw(playerid);
	return 1;
}

GetRPName(playerid)
{
	new
		name[MAX_PLAYER_NAME];

	GetPlayerName(playerid, name, sizeof(name));

	for(new i = 0, l = strlen(name); i < l; i ++)
	{
	    if(name[i] == '_')
	    {
	        name[i] = ' ';
		}
	}

	return name;
}

GetPlayerAccent(playerid)
{
	new accent[26];
	switch(pData[playerid][pAccent1])
	{
		case 0: accent = "United States Of America";
		case 1: accent = "Singapore";
		case 2: accent = "Indonesia";
		case 3: accent = "Afganistan";
		case 4: accent = "Albania";
		case 5: accent = "Pakistan";
		case 6: accent = "Phillpines";
		case 7: accent = "Russian";
		case 8: accent = "Qatar";
		case 9: accent = "Spanish";
		case 10: accent = "Argentina";
		case 11: accent = "Arabic";
		case 12: accent = "Australia";
		case 13: accent = "Bangladesh";
		case 14: accent = "Brazil";
		case 15: accent = "Bulgaria";
		case 16: accent = "Canada";
		case 17: accent = "China";
		case 18: accent = "Colombia";
		case 19: accent = "Congo";
		case 20: accent = "Denmark";
		case 21: accent = "Italian";
		case 22: accent = "Germany";
		case 23: accent = "HongKong";
		case 24: accent = "India";
		case 25: accent = "Iran";
		case 26: accent = "Iraq";
		case 27: accent = "Jamaica";
		case 28: accent = "Japan";
		case 29: accent = "Korea";
		case 30: accent = "Mexico";
	}
	return accent;
}

stock FormatNumber(number, prefix[] = "")
{
    static
        value[32],
        length;

    format(value, sizeof(value), "%d", (number < 0) ? (-number) : (number));

    if ((length = strlen(value)) > 3)
    {
        for (new i = length, l = 0; --i >= 0; l ++) {
            if ((l > 0) && (l % 3 == 0)) strins(value, ",", i + 1);
        }
    }
    if (prefix[0] != 0)
        strins(value, prefix, 0);

    if (number < 0)
        strins(value, "-", 0);

    return value;
}

// GetVehicleNumberPlate(vehicleid, dest[], len = sizeof(dest)) {
//     new id = -1;
//     if ((id = Vehicle_GetID(vehicleid)) != -1) {
//         format(dest,len,"DP-%s-RP",pvData[id][cPlate]);
//     } else format(dest,len,"STATIC");
// }

GetVehicleDirection(vehicleid, dest[], len = sizeof(dest)) {
    new Float:angle;
    GetVehicleZAngle(vehicleid, angle);

    static const directionName[][] = {
        "North",
        "NE",
        "East",
        "SE",
        "South",
        "SW",
        "West",
        "NW"
    };

    new angleConvert = floatround(angle), index = (((angleConvert %= 360) < 0 ? angleConvert + 360 : angleConvert) / 45) % 8;
    format(dest, len, "%s", directionName[index]);
    return 1;
}

FlipVehicle(vehicleid)
{
    new
        Float:fAngle;

    GetVehicleZAngle(vehicleid, fAngle);

    SetVehicleZAngle(vehicleid, fAngle);
    SetVehicleVelocity(vehicleid, 0.0, 0.0, 0.0);
}

GetFightStyleName(playerid)
{
	new accent[212];
	switch(pData[playerid][FightStyle])
	{
		case 0: accent = "Fight Style Normal";
		case 4: accent = "Fight Style Normal";
		case 5: accent = "Fight Style Boxing";
		case 6: accent = "Fight Style Kunfu";
		case 7: accent = "Fight Style Kneehead";
		case 15: accent = "Fight Style Grabkick";
		case 16: accent = "Fight Style Elbow";
	}
	return accent;
}

ReplaceString(text[])
{
    new replace[128];
    format(replace, sizeof(replace), text);

    strreplace(replace, "(e)", "\n");
    strreplace(replace, "(n)", "\n");
    strreplace(replace, "(b)", "{0049FF}");
    strreplace(replace, "(bl)", "{000000}");
    strreplace(replace, "(w)", "{FFFFFF}");
    strreplace(replace, "(r)", "{FF3333}");
    strreplace(replace, "(g)", "{37DB45}");
	strreplace(replace, "(gr)", "{BABABA}");
	strreplace(replace, "(p)", "{FFB6C1}");
    strreplace(replace, "(y)", "{F3FF02}");
	strreplace(replace, "(o)", "{DB881A}");
	strreplace(replace, "(a)", "{00FFFF}");
    return replace;
}

new const FontNames[][] = {
    "Arial",
    "Calibri",
    "Comic Sans MS",
    "Georgia",
    "Times New Roman",
    "Consolas",
    "Constantia",
    "Corbel",
    "Courier New",
    "Impact",
    "Lucida Console",
    "Palatino Linotype",
    "Tahoma",
    "Trebuchet MS",
    "Verdana",
    "Custom Font"
};

stock experieddate( timestamp, _form=0 )
{
    /*
        date( 1247182451 )  will print >> 09.07.2009-23:34:11
        date( 1247182451, 1) will print >> 09/07/2009, 23:34:11
        date( 1247182451, 2) will print >> July 09, 2009, 23:34:11
        date( 1247182451, 3) will print >> 9 Jul 2009, 23:34
    */
    new year=1970, day=0, month=0, hourt=0, mins=0, sec=0;

    new days_of_month[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    new names_of_month[12][10] = {"January","February","March","April","May","June","July","August","September","October","November","December"};
    new returnstring[500];

    while(timestamp>31622400){
        timestamp -= 31536000;
        if ( ((year % 4 == 0) && (year % 100 != 0)) || (year % 400 == 0) ) timestamp -= 86400;
        year++;
    }

    if ( ((year % 4 == 0) && (year % 100 != 0)) || (year % 400 == 0) )
        days_of_month[1] = 29;
    else
        days_of_month[1] = 28;


    while(timestamp>86400){
        timestamp -= 86400, day++;
        if(day==days_of_month[month]) day=0, month++;
    }

    while(timestamp>60){
        timestamp -= 60, mins++;
        if( mins == 60) mins=0, hourt++;
    }

    sec=timestamp;

    switch( _form ){
        case 1: format(returnstring, 500, ""WHITE_E"["GREEN_E"Valid until %02d/%02d/%d"WHITE_E"]", day+1, month+1, year);
        case 2: format(returnstring, 500, ""WHITE_E"["ORANGE_E"Expired"WHITE_E"]", day+1, month+1, year);
        case 3: format(returnstring, 500, "%02d/%02d/%d", day+1, month+1, year);
		case 4: format(returnstring, 500, "%s %02d, %d", names_of_month[month],day+1,year);
        default: format(returnstring, 500, "%02d.%02d.%d-%02d:%02d:%02d", day+1, month+1, year, hourt, mins, sec);
    }

    return returnstring;
}

stock MySQLUpdateInt(sqlid, sqlvalname[], sqlupdateint, table[])
{
	new query[800];
	mysql_format(g_SQL, query, sizeof(query), "UPDATE %s SET %s = %i WHERE reg_id = %d", table, sqlvalname, sqlupdateint, sqlid);
	mysql_tquery(g_SQL, query);
	return 1;
}

stock GetSQLName(id)
{
	new returnSQLName[MAX_PLAYER_NAME] = "Unknown", mquery[500];

	mysql_format(g_SQL, mquery, sizeof(mquery), "SELECT username FROM players WHERE reg_id = %d LIMIT 1", id);
	new Cache:result = mysql_query(g_SQL, mquery);

	if(cache_num_rows() > 0) cache_get_value_name(0, "username", returnSQLName);
	cache_delete(result);
	return returnSQLName;
}

SQL_ReturnEscaped(const string[])
{
    new
        entry[256];

    mysql_escape_string(string, entry, sizeof(entry));
    return entry;
}


SQL_IsLogged(playerid) {
    return (IsPlayerConnected(playerid) && AccountData[playerid][IsLoggedIn]);
}

Function:HandSup(playerid)
{
	SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
    ClearAnimations(playerid);
    return 1;
}

stock strmatch(const String1[], const String2[])
{
	if((strcmp(String1, String2, true, strlen(String2)) == 0) && (strlen(String2) == strlen(String1))) return 1;
	else return false;
}

stock GetMonthName(Month)
{
	new month[12];

	switch(Month)
	{
        case 1: month = "January";
        case 2: month = "February";
        case 3: month = "March";
        case 4: month = "April";
        case 5: month = "May";
        case 6: month = "June";
        case 7: month = "July";
        case 8: month = "August";
        case 9: month = "September";
        case 10: month = "October";
        case 11: month = "November";
        case 12: month = "December";
	}

	return month;
}


stock SetPlayerInjured(playerid, killerid = INVALID_PLAYER_ID, weaponid = 0)
{
	if(AccountData[playerid][pInjured])
		return 0;

	foreach(new i : Player) if(AccountData[i][pAdmin] > 0)
	{
		SendDeathMessageToPlayer(i, killerid, playerid, weaponid);
	}

	GetPlayerPos(playerid, pData[playerid][pPosX], pData[playerid][pPosY], pData[playerid][pPosZ]);

	if (IsPlayerInAnyVehicle(playerid))
 		SetPlayerPos(playerid, pData[playerid][pPosX], pData[playerid][pPosY], pData[playerid][pPosZ]);

	AccountData[playerid][pInt] = GetPlayerInterior(playerid);
	AccountData[playerid][pWorld] = GetPlayerVirtualWorld(playerid);

	AccountData[playerid][pInjured] = true;
	SetHealth(playerid, 100);
	AccountData[playerid][pInjuredTime] = 1200;
	ShowInjuredTextDraw(playerid, true);

	if(IsPlayerInAnyVehicle(playerid))
    {
        new Float:x, Float:y, Float:z, vehicleid = GetPlayerVehicleID(playerid);
        if(IsABike(vehicleid))
        {
            GetPlayerPos(playerid, x, y, z);
            SetPlayerPos(playerid, x, y, z+0.5);
            ApplyAnimation(playerid, "PED", "CAR_DEAD_LHS",   4.0, false, false, false, true, 0, true);
            ApplyAnimation(playerid, "PED", "CAR_DEAD_LHS",   4.0, false, false, false, true, 0, true);
        }
        else
        {
            ApplyAnimation(playerid, "PED", "CAR_DEAD_LHS",   4.0, false, false, false, true, 0, true);
            ApplyAnimation(playerid, "PED", "CAR_DEAD_LHS",   4.0, false, false, false, true, 0, true);
        }
    }
    else
    {
        ApplyAnimation(playerid, "WUZI", "CS_DEAD_GUY",   4.0, false, false, false, true, 0, true);
        ApplyAnimation(playerid, "WUZI", "CS_DEAD_GUY",   4.0, false, false, false, true, 0, true);
    }
	TogglePlayerControllable(playerid, false);

	return 1;
}

stock ShowInjuredTextDraw(playerid, status = true)
{
	if(status)
	{
	    forex(i, 16)
	    {
	        PlayerTextDrawShow(playerid, DeathScreen[playerid][i]);
	    }
	}
	else
	{
	    forex(i, 16)
	    {
	        PlayerTextDrawHide(playerid, DeathScreen[playerid][i]);
	    }
	}
	return 1;
}

stock IsDoorVehicle(vehicleid)
{
	switch (GetVehicleModel(vehicleid))
	{
		case 400..424, 426..429, 431..440, 442..445, 451, 455, 456, 458, 459, 466, 467, 470, 474, 475:
		    return 1;

		case 477..480, 482, 483, 486, 489, 490..492, 494..496, 498..500, 502..508, 514..518, 524..529, 533..536:
		    return 1;

		case 540..547, 549..552, 554..562, 565..568, 573, 575, 576, 578..580, 582, 585, 587..589, 596..605, 609:
			return 1;
	}
	return 0;
}

stock PlayerPlaySoundEx(playerid, sound)
{
	new
		Float:x,
		Float:y,
		Float:z;

	GetPlayerPos(playerid, x, y, z);

	foreach (new i : Player) if (IsPlayerInRangeOfPoint(i, 20.0, x, y, z)) {
		PlayerPlaySound(i, sound, x, y, z);
	}
	return 1;
}

IsValidHuruf(const name[])
{
	new len = strlen(name);

	for(new ch = 0; ch != len; ch++)
	{
		switch(name[ch])
		{
			case 'A' .. 'Z', 'a' .. 'z': continue;
			default: return false;
		}
	}
	return true;
}

IsValidAngka(const name[])
{
	new len = strlen(name);

	for(new ch = 0; ch != len; ch++)
	{
		switch(name[ch])
		{
			case '0' .. '9': continue;
			default: return false;
		}
	}
	return true;
}

SetPlayerHunger(playerid, Float:value)
{
    AccountData[playerid][pHunger] = value;

    if(AccountData[playerid][pHunger] > 100)
        AccountData[playerid][pHunger] = 100;

    else if(AccountData[playerid][pHunger] < 0)
        AccountData[playerid][pHunger] = 0;
    return 1;
}

SetPlayerThirst(playerid, Float:value)
{
    AccountData[playerid][pEnergy] = value;

    if(AccountData[playerid][pEnergy] > 100)
        AccountData[playerid][pEnergy] = 100;

    else if(AccountData[playerid][pEnergy] < 0)
        AccountData[playerid][pEnergy] = 0;

    return 1;
}

SetPlayerStress(playerid, Float:value)
{
    AccountData[playerid][pBladder] = value;

    if(AccountData[playerid][pBladder] > 100)
        AccountData[playerid][pBladder] = 100;

    else if(AccountData[playerid][pBladder] < 0)
        AccountData[playerid][pBladder] = 0;
    return 1;
}

// stock GetPlayerPacketLoss(playerid, &Float:packetLoss)
// {
//     if(!IsPlayerConnected(playerid))
//     {
//         return 0;
//     }

//     new nstats[400+1], nstats_loss[20], start, end;
//     GetPlayerNetworkStats(playerid, nstats, sizeof (nstats));

//     start = strfind(nstats, "packetloss", true);
//     end = strfind(nstats, "%", true, start);

//     strmid(nstats_loss, nstats, start+12, end, sizeof (nstats_loss));
//     packetLoss = floatstr(nstats_loss);
//     return 1;
// }

stock Carspeed(vehicleid, mode = 1) {
    new Float:Velocity [3];
    GetVehicleVelocity (vehicleid, Velocity [ 0 ] , Velocity [ 1 ] , Velocity [ 2 ] ) ;
    return floatround ( ( ( floatsqroot ( ( ( Velocity [ 0 ] * Velocity [ 0 ] ) + ( Velocity [ 1 ] * Velocity [ 1 ] ) + ( Velocity [ 2 ] * Velocity [ 2 ] ) ) ) * ( !mode ? 105.0 : 170.0 ) ) ) * 1 );
}

stock SetClothingCamera(playerid)
{
	GetPlayerPos(playerid, lX[playerid], lY[playerid], lZ[playerid]);
	GetPlayerFacingAngle(playerid, Degree[playerid]);

	Degree[playerid] += 40.0;
    SelAngle[playerid] = 0.8;

  	static Float: n1X, Float: n1Y;

	n1X = lX[playerid] + Radius * floatcos(Degree[playerid], degrees);
	n1Y = lY[playerid] + Radius * floatsin(Degree[playerid], degrees);

	SetPlayerCameraPos(playerid, n1X, n1Y, lZ[playerid] + Height);
	SetPlayerCameraLookAt(playerid, lX[playerid], lY[playerid], lZ[playerid] + SelAngle[playerid]);
	SetPlayerFacingAngle(playerid, Degree[playerid] - 120);
	TogglePlayerControllable(playerid, 0);
	return 1;
}

stock SetClothingCameraRight(playerid)
{
	GetPlayerPos(playerid,lX[playerid],lY[playerid],lZ[playerid]);
	static Float: n1X, Float: n1Y;
	Degree[playerid] += Speed;
	n1X = lX[playerid] + Radius * floatcos(Degree[playerid], degrees);
	n1Y = lY[playerid] + Radius * floatsin(Degree[playerid], degrees);
	SetPlayerCameraPos(playerid, n1X, n1Y, lZ[playerid] + Height);
	SetPlayerCameraLookAt(playerid, lX[playerid], lY[playerid], lZ[playerid]+ SelAngle[playerid]);
	return 1;
}

stock SetClothingCameraLeft(playerid)
{
	GetPlayerPos(playerid,lX[playerid],lY[playerid],lZ[playerid]);
	static Float: n1X, Float: n1Y;
	Degree[playerid] -= Speed;
	n1X = lX[playerid] + Radius * floatcos(Degree[playerid], degrees);
	n1Y = lY[playerid] + Radius * floatsin(Degree[playerid], degrees);
	SetPlayerCameraPos(playerid, n1X, n1Y, lZ[playerid] + Height);
	SetPlayerCameraLookAt(playerid, lX[playerid], lY[playerid], lZ[playerid]+ SelAngle[playerid]);
}