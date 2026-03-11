
//----------[ Function Login Register]----------

function OnPlayerDataLoaded(playerid, race_check)
{
	if (race_check != g_MysqlRaceCheck[playerid]) return Kick(playerid);

	cache_get_value_name(0, "password", AccountData[playerid][pPassword], 65);
	cache_get_value_name(0, "salt", AccountData[playerid][pSalt], 17);
	cache_get_value_name(0, "DiscordID", AccountData[playerid][pDiscordID]);
	cache_get_value_name_int(0, "verifycode", AccountData[playerid][pVerifyCode]);

	// OnIntroCamera(playerid);
	new query[248], PlayerIP[16];
	if(cache_num_rows() > 0)
	{
		if(pData[playerid][pPassword] < 1)
		{
			new str[400];
			format(str, sizeof(str), "UCP: {15D4ED}%s\n{ffffff}Please enter the PIN that has been sent by "SERVER_BOT"", pData[playerid][pUCP]);
			ShowPlayerDialog(playerid, DIALOG_VERIFYCODE, DIALOG_STYLE_INPUT, "Nexus - {ffffff}Verify Account", str, "Input", "Batal");
		}
		if(pData[playerid][pPassword] > 10)
		{
			new lstring[512];
			format(lstring, sizeof lstring, "Welcome back to the Nexus server\n{FFFFFF}This UCP has been registered!\nUCP Name: {2c3e50}%s\n{FFFF00}(Please Enter Your Password Below:)", pData[playerid][pUCP]);
			ShowPlayerDialog(playerid, DIALOG_LOGIN, DIALOG_STYLE_PASSWORD, "UCP Login", lstring, "Login", "Keluar");
		}
		//pData[playerid][LoginTimer] = SetTimerEx("OnLoginTimeout", SECONDS_TO_LOGIN * 1000, false, "i", playerid);
	}
	else
	{
	    ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "ERROR", "The character has not at UCP in the database.", "", "Quit");
	    SetTimerEx("KickTimer", 3000, 0, "i", playerid);
	}
	mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM `banneds` WHERE `name` = '%s' OR `ip` = '%s' OR (`longip` != 0 AND (`longip` & %i) = %i) LIMIT 1", pData[playerid][pUCP], pData[playerid][pIP], BAN_MASK, (Ban_GetLongIP(PlayerIP) & BAN_MASK));
	mysql_tquery(g_SQL, query, "CheckBanUCP", "i", playerid);
	return 1;
}

ReturnIP(playerid)
{
	static
	    ip[16];

	GetPlayerIp(playerid, ip, sizeof(ip));
	return ip;
}

function CheckBanUCP(playerid)
{
	if(cache_num_rows() > 0)
	{
		new Reason[40], PlayerName[24], BannedName[24];
	    new banTime_Int, banDate, banIP[16];
		cache_get_value_name(0, "name", BannedName);
		cache_get_value_name(0, "admin", PlayerName);
		cache_get_value_name(0, "reason", Reason);
		cache_get_value_name(0, "ip", banIP);
		cache_get_value_name_int(0, "ban_expire", banTime_Int);
		cache_get_value_name_int(0, "ban_date", banDate);

		new currentTime = gettime();
        if(banTime_Int != 0 && banTime_Int <= currentTime) // Unban the player.
		{
			new query[248];
			mysql_format(g_SQL, query, sizeof(query), "DELETE FROM banneds WHERE name = '%s'", pData[playerid][pUCP]);
			mysql_tquery(g_SQL, query);

			Servers(playerid, "Welcome back to server, its been %s since your ban was lifted.", ConvertTimestamp(Timestamp:banTime_Int));
		}
		else
		{
			foreach(new pid : Player)
			{
				if(pData[pid][pTogLog] == 0)
				{
					SendClientMessageEx(pid, COLOR_RED, "[SERVER]: "GREY2_E"%s(%i) has been auto-kicked for ban evading.", pData[playerid][pUCP], playerid);
				}
			}
			new query[248], PlayerIP[16];
  			mysql_format(g_SQL, query, sizeof query, "UPDATE `banneds` SET `last_activity_timestamp` = '%d' WHERE `name` = '%s'", gettime(), pData[playerid][pUCP]);
			mysql_tquery(g_SQL, query);

			pData[playerid][IsLoggedIn] = false;
			printf("[BANNED INFO]: Ban Getting Called on %s", pData[playerid][pUCP]);
			GetPlayerIp(playerid, PlayerIP, sizeof(PlayerIP));

			InfoTD_MSG(playerid, 5000, "~r~~h~You are banned from this server!");
			//for(new l; l < 20; l++) SendClientMessage(playerid, COLOR_DARK, "\n");
			SendClientMessage(playerid, COLOR_RED, "You are banned from this server!");
			if(banTime_Int == 0)
			{
				new lstr[512];
				format(lstr, sizeof(lstr), "{FF0000}You are banned from this server!\n\n"LB2_E"Ban Info:\n{FF0000}Name UCP: {778899}%s\n{FF0000}IP: {778899}%s\n{FF0000}Admin: {778899}%s\n{FF0000}Ban Date: {778899}%s\n{FF0000}Ban Reason: {778899}%s\n{FF0000}Ban Time: {778899}Permanent\n\n{FFFFFF}Merasa tidak bersalah terkena banned? klarifikasi di https://discord.gg/indolaxrp", BannedName, PlayerIP, PlayerName, ReturnDate(banDate), Reason);
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""RED_E"BANNED", lstr, "Exit", "");
			}
			else
			{
				new lstr[512];
				format(lstr, sizeof(lstr), "{FF0000}You are banned from this server!\n\n"LB2_E"Ban Info:\n{FF0000}Name UCP: {778899}%s\n{FF0000}IP: {778899}%s\n{FF0000}Admin: {778899}%s\n{FF0000}Ban Date: {778899}%s\n{FF0000}Ban Reason: {778899}%s\n\n{FFFFFF}Merasa tidak bersalah terkena banned? klarifikasi di https://discord.gg/indolaxrp", BannedName, PlayerIP, PlayerName, ReturnDate(banDate), Reason);
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""RED_E"BANNED", lstr, "Exit", "");
			}
			KickEx(playerid);
			return 1;
  		}
	}
	return 1;
}

function CheckUCPBan(playerid)
{
	new count = cache_num_rows(), admin[32], reason[64], banned;
	if(count > 0)
	{
	    cache_get_value_name(0, "bannedby", admin);
	    cache_get_value_name(0, "banreason", reason);
	    cache_get_value_name_int(0, "banned", banned);
	    if(banned == 1)
	    {
			new str[256];
			format(str, sizeof(str),"{FFFFFF}Your UCP has been Banned from this server\n{FF0000}Your UCP: {FFFFFF}%s\n{FF0000}Reason: {FFFFFF}%s\n{FF0000}Banned By: {FFFFFF}%s\n{FFFFFF}For Unbanned please visit our forum at {FF0000}https://discord.gg/cssVGGRTXd", pData[playerid][pUCP], reason, admin);
			ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "{FFFFFF}Banned Alert - UCP Ban", str, "Close", "Close");

			KickEx(playerid);
			return 1;
		}
		else
		{
			new query[2000], PlayerIP[200];
			mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM `banneds` WHERE `name` = '%s' OR `ip` = '%s' OR (`longip` != 0 AND (`longip` & %i) = %i) LIMIT 1", pData[playerid][pUCP], pData[playerid][pIP], BAN_MASK, (Ban_GetLongIP(PlayerIP) & BAN_MASK));
			mysql_tquery(g_SQL, query, "CheckBanUCP", "i", playerid);
		}
	}
	else
	{
		new query[2000], PlayerIP[200];
		mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM `banneds` WHERE `name` = '%s' OR `ip` = '%s' OR (`longip` != 0 AND (`longip` & %i) = %i) LIMIT 1", pData[playerid][pUCP], pData[playerid][pIP], BAN_MASK, (Ban_GetLongIP(PlayerIP) & BAN_MASK));
		mysql_tquery(g_SQL, query, "CheckBanUCP", "i", playerid);
	}
	return 1;
}

function CheckCheater(playerid)
{
	new count = cache_num_rows(), ip[32];
	if(count > 0)
	{
	    cache_get_value_name(0, "IP", ip);
	    if(!strcmp(ReturnIP(playerid), ip, true))
	    {
			new string[312];
			format(string, sizeof(string), "{FFFFFF}Your character IP has been banned from the server\n\n{FFFFFF}For unbanned appeals please visit {FFFF00}https://discord.gg/cssVGGRTXd");
			ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "Banned Notification", string, "Oke", "Close");
			KickEx(playerid);
			return 1;
		}
	}
	else
	{
		new zQuery[256];
		mysql_format(g_SQL, zQuery, sizeof(zQuery), "SELECT * FROM `playerucp` WHERE `ucp` = '%e' LIMIT 1", pData[playerid][pUCP]);
		mysql_tquery(g_SQL, zQuery, "CheckUCPBan", "d", playerid);
	}
	return 1;
}

function AssignPlayerData(playerid)
{
	new aname[MAX_PLAYER_NAME], twname[MAX_PLAYER_NAME], email[40], age[128], tng[128], brt[128], ip[128], regdate[50], lastlogin[50], str[412];
	new name[MAX_PLAYER_NAME], ucp[22];

	// if(pData[playerid][pID] < 1)
	// {
	// 	Error(playerid, "Database player not found!");
	// 	KickEx(playerid);
	// 	return 1;
	// }
	cache_get_value_name_int(0, "reg_id", pData[playerid][pID]);
	cache_get_value_name(0, "ucp", ucp);
	format(pData[playerid][pUCP], 22, "%s", ucp);
	cache_get_value_name(0, "username", name);
	format(pData[playerid][pName], MAX_PLAYER_NAME, "%s", name);
	cache_get_value_name(0, "adminname", aname);
	format(pData[playerid][pAdminname], MAX_PLAYER_NAME, "%s", aname);
	cache_get_value_name(0, "twittername", twname);
	format(pData[playerid][pTwittername], MAX_PLAYER_NAME, "%s", twname);
	cache_get_value_name(0, "ip", ip);
	format(pData[playerid][pIP], 128, "%s", ip);
	cache_get_value_name(0, "email", email);
	format(pData[playerid][pEmail], 40, "%s", email);
	cache_get_value_name_int(0, "admin", pData[playerid][pAdmin]);
	cache_get_value_name_int(0, "helper", pData[playerid][pHelper]);
	cache_get_value_name_int(0, "level", pData[playerid][pLevel]);
	cache_get_value_name_int(0, "levelup", pData[playerid][pLevelUp]);
	cache_get_value_name_int(0, "vip", pData[playerid][pVip]);
	cache_get_value_name_int(0, "vip_time", pData[playerid][pVipTime]);
	cache_get_value_name_int(0, "gold", pData[playerid][pGold]);
	cache_get_value_name(0, "reg_date", regdate);
	format(pData[playerid][pRegDate], 128, "%s", regdate);
	cache_get_value_name(0, "last_login", lastlogin);
	format(pData[playerid][pLastLogin], 128, "%s", lastlogin);
	// cache_get_value_name_int(0, "money", pData[playerid][pMoney]);
	// cache_get_value_name_int(0, "redmoney", pData[playerid][pRedMoney]);
	cache_get_value_name_int(0, "bmoney", pData[playerid][pBankMoney]);
	cache_get_value_name_int(0, "brek", pData[playerid][pBankRek]);
	cache_get_value_name_int(0, "phone", pData[playerid][pPhone]);
	cache_get_value_name_int(0, "phonecredit", pData[playerid][pPhoneCredit]);
	cache_get_value_name_int(0, "phonebook", pData[playerid][pPhoneBook]);
	cache_get_value_name_int(0, "hours", pData[playerid][pHours]);
	cache_get_value_name_int(0, "minutes", pData[playerid][pMinutes]);
	cache_get_value_name_int(0, "seconds", pData[playerid][pSeconds]);
	cache_get_value_name_int(0, "paycheck", pData[playerid][pPaycheck]);
	cache_get_value_name_int(0, "skin", pData[playerid][pSkin]);
	cache_get_value_name_int(0, "facskin", pData[playerid][pFacSkin]);
	cache_get_value_name_int(0, "gender", pData[playerid][pGender]);
	cache_get_value_name(0, "age", age);
	format(pData[playerid][pAge], 128, "%s", age);
	cache_get_value_name_int(0, "indoor", pData[playerid][pInDoor]);
	cache_get_value_name_int(0, "inhouse", pData[playerid][pInHouse]);
	cache_get_value_name_int(0, "inbiz", pData[playerid][pInBiz]);
	cache_get_value_name_float(0, "posx", pData[playerid][pPosX]);
	cache_get_value_name_float(0, "posy", pData[playerid][pPosY]);
	cache_get_value_name_float(0, "posz", pData[playerid][pPosZ]);
	cache_get_value_name_float(0, "posa", pData[playerid][pPosA]);
	cache_get_value_name_int(0, "interior", pData[playerid][pInt]);
	cache_get_value_name_int(0, "world", pData[playerid][pWorld]);
	cache_get_value_name_float(0, "health", pData[playerid][pHealth]);
	cache_get_value_name_float(0, "armour", pData[playerid][pArmour]);
	cache_get_value_name_int(0, "hunger", pData[playerid][pHunger]);
	cache_get_value_name_int(0, "bladder", pData[playerid][pBladder]);
	cache_get_value_name_int(0, "energy", pData[playerid][pEnergy]);
	cache_get_value_name_int(0, "sick", pData[playerid][pSick]);
	cache_get_value_name_int(0, "injured", pData[playerid][pInjured]);
	cache_get_value_name_int(0, "InjuredTime", pData[playerid][pInjuredTime]);
	cache_get_value_name_int(0, "duty", pData[playerid][pOnDuty]);
	cache_get_value_name_int(0, "dutytime", pData[playerid][pOnDutyTime]);
	cache_get_value_name_int(0, "faction", pData[playerid][pFaction]);
	cache_get_value_name_int(0, "factionrank", pData[playerid][pFactionRank]);
	cache_get_value_name_int(0, "FactionID", pData[playerid][pFactionID]);
	cache_get_value_name_int(0, "factionlead", pData[playerid][pFactionLead]);
	cache_get_value_name_int(0, "family", pData[playerid][pFamily]);
	cache_get_value_name_int(0, "familyrank", pData[playerid][pFamilyRank]);
	cache_get_value_name_int(0, "jail", pData[playerid][pJail]);
	cache_get_value_name_int(0, "jail_time", pData[playerid][pJailTime]);
	cache_get_value_name_int(0, "arrest", pData[playerid][pArrest]);
	cache_get_value_name_int(0, "arrest_time", pData[playerid][pArrestTime]);
	cache_get_value_name_int(0, "warn", pData[playerid][pWarn]);
	cache_get_value_name_int(0, "job", pData[playerid][pJob]);
	cache_get_value_name_int(0, "job2", pData[playerid][pJob2]);
	cache_get_value_name_int(0, "jobtime", pData[playerid][pJobTime]);
	cache_get_value_name_int(0, "sidejobtime", pData[playerid][pSideJobTime]);
	cache_get_value_name_int(0, "exitjob", pData[playerid][pExitJob]);
	cache_get_value_name_int(0, "taxitime", pData[playerid][pTaxiTime]);
	cache_get_value_name_int(0, "mask", pData[playerid][pMask]);
	cache_get_value_name_int(0, "helmet", pData[playerid][pHelmet]);
	cache_get_value_name_int(0, "price1", pData[playerid][pPrice1]);
	cache_get_value_name_int(0, "price2", pData[playerid][pPrice2]);
	cache_get_value_name_int(0, "price3", pData[playerid][pPrice3]);
	cache_get_value_name_int(0, "price4", pData[playerid][pPrice4]);
	cache_get_value_name_int(0, "fishtool", pData[playerid][pFishTool]);
	cache_get_value_name_int(0, "fish", pData[playerid][pFish]);
	cache_get_value_name_int(0, "idcard", pData[playerid][pIDCard]);
	cache_get_value_name_int(0, "idcard_time", pData[playerid][pIDCardTime]);
	cache_get_value_name_int(0, "drivelic", pData[playerid][pDriveLic]);
	cache_get_value_name_int(0, "drivelic_time", pData[playerid][pDriveLicTime]);
	cache_get_value_name_int(0, "hbemode", pData[playerid][pHBEMode]);
	cache_get_value_name_int(0, "togpm", pData[playerid][pTogPM]);
	cache_get_value_name_int(0, "toglog", pData[playerid][pTogLog]);
	cache_get_value_name_int(0, "togads", pData[playerid][pTogAds]);
	cache_get_value_name_int(0, "togwt", pData[playerid][pTogWT]);
	cache_get_value_name_int(0, "boost", pData[playerid][pBooster]);
	cache_get_value_name_int(0, "boosttime", pData[playerid][pBoostTime]);
	cache_get_value_name_int(0, "kepala", pData[playerid][pHead]);
	cache_get_value_name_int(0, "perut", pData[playerid][pPerut]);
	cache_get_value_name_int(0, "tangankanan", pData[playerid][pRHand]);
	cache_get_value_name_int(0, "tangankiri", pData[playerid][pLHand]);
	cache_get_value_name_int(0, "kakikanan", pData[playerid][pRFoot]);
	cache_get_value_name_int(0, "kakikiri", pData[playerid][pLFoot]);
	cache_get_value_name_int(0, "boombox", pData[playerid][pBoombox]);

	cache_get_value_name_int(0, "Gun1", pData[playerid][pGuns][0]);
	cache_get_value_name_int(0, "Gun2", pData[playerid][pGuns][1]);
	cache_get_value_name_int(0, "Gun3", pData[playerid][pGuns][2]);
	cache_get_value_name_int(0, "Gun4", pData[playerid][pGuns][3]);
	cache_get_value_name_int(0, "Gun5", pData[playerid][pGuns][4]);
	cache_get_value_name_int(0, "Gun6", pData[playerid][pGuns][5]);
	cache_get_value_name_int(0, "Gun7", pData[playerid][pGuns][6]);
	cache_get_value_name_int(0, "Gun8", pData[playerid][pGuns][7]);
	cache_get_value_name_int(0, "Gun9", pData[playerid][pGuns][8]);
	cache_get_value_name_int(0, "Gun10", pData[playerid][pGuns][9]);
	cache_get_value_name_int(0, "Gun11", pData[playerid][pGuns][10]);
	cache_get_value_name_int(0, "Gun12", pData[playerid][pGuns][11]);
	cache_get_value_name_int(0, "Gun13", pData[playerid][pGuns][12]);

	cache_get_value_name_int(0, "Ammo1", pData[playerid][pAmmo][0]);
	cache_get_value_name_int(0, "Ammo2", pData[playerid][pAmmo][1]);
	cache_get_value_name_int(0, "Ammo3", pData[playerid][pAmmo][2]);
	cache_get_value_name_int(0, "Ammo4", pData[playerid][pAmmo][3]);
	cache_get_value_name_int(0, "Ammo5", pData[playerid][pAmmo][4]);
	cache_get_value_name_int(0, "Ammo6", pData[playerid][pAmmo][5]);
	cache_get_value_name_int(0, "Ammo7", pData[playerid][pAmmo][6]);
	cache_get_value_name_int(0, "Ammo8", pData[playerid][pAmmo][7]);
	cache_get_value_name_int(0, "Ammo9", pData[playerid][pAmmo][8]);
	cache_get_value_name_int(0, "Ammo10", pData[playerid][pAmmo][9]);
	cache_get_value_name_int(0, "Ammo11", pData[playerid][pAmmo][10]);
	cache_get_value_name_int(0, "Ammo12", pData[playerid][pAmmo][11]);
	cache_get_value_name_int(0, "Ammo13", pData[playerid][pAmmo][12]);
	cache_get_value_name_int(0, "HoldWeapon", pData[playerid][pHoldWeapon]);

    //lic
    cache_get_value_name_int(0, "trucker", pData[playerid][pTruckerLic]);
    cache_get_value_name_int(0, "trucker_lic", pData[playerid][pTruckerLicTime]);
    cache_get_value_name_int(0, "sks", pData[playerid][pSksLic]);
    cache_get_value_name_int(0, "sks_lic", pData[playerid][pSksLicTime]);
    cache_get_value_name_int(0, "skck", pData[playerid][pSkckLic]);
    cache_get_value_name_int(0, "skck_lic", pData[playerid][pSkckTime]);
    cache_get_value_name_int(0, "airport_lic", pData[playerid][pFlyLicTime]);
    cache_get_value_name_int(0, "airport", pData[playerid][pFlyLic]);
    cache_get_value_name_int(0, "boat", pData[playerid][pBoatLic]);
    cache_get_value_name_int(0, "boat_lic", pData[playerid][pBoatLicTime]);


	cache_get_value_name(0, "tinggi", tng);
	format(pData[playerid][pTinggi], 128, "%s", tng);
	cache_get_value_name(0, "berat", brt);
	format(pData[playerid][pBerat], 128, "%s", brt);
	cache_get_value_name_int(0, "accent", pData[playerid][pAccent1]);
	//Loadlunar
	cache_get_value_name_int(0, "askpoint", pData[playerid][pAskPoint]);
	cache_get_value_name_int(0, "Suspected", pData[playerid][pSuspect]);
	cache_get_value_name_int(0, "GetLocTimer", pData[playerid][pSuspectTimer]);
	cache_get_value_name_int(0, "PhoneStatus", pData[playerid][pUsePhone]);
	cache_get_value_name_int(0, "KurirDone", pData[playerid][pKurirEnd]);
	cache_get_value_name_int(0, "Kuota", pData[playerid][pKuota]);
	cache_get_value_name_int(0, "WaktuDuty", pData[playerid][pDutyHour]);
	cache_get_value_name_int(0, "RobDelay", pData[playerid][pRobTime]);

	cache_get_value_name_int(0, "divisi", pData[playerid][pDivisi]);
	cache_get_value_name_int(0, "Warehouse", pData[playerid][pWarehouse]);
	cache_get_value_name_int(0, "WarehouseTime", pData[playerid][pWarehouseTime]);
	cache_get_value_name_int(0, "House", pData[playerid][pHouse]);
	cache_get_value_name_int(0, "Badge", pData[playerid][pBadge]);

	cache_get_value_name_int(0, "rentveh", pData[playerid][pRents]);
	cache_get_value_name_int(0, "fightstyle", pData[playerid][FightStyle]);
	cache_get_value_name_int(0, "adminpoint", pData[playerid][pReportPoint]);
	cache_get_value_name_int(0, "steamer", pData[playerid][pLiveSteam]);
	cache_get_value_name_int(0, "diborgol", pData[playerid][pCuffed]);

	cache_get_value_name_int(0, "bpjs", pData[playerid][pBpjs]);
	cache_get_value_name_int(0, "bpjs_lic", pData[playerid][pBpjsTime]);

	cache_get_value_name_int(0, "radiusobject", pData[playerid][ConfigObject]);

	cache_get_value_name_int(0, "adminvisi", pData[playerid][pAdminDiv]);

	//bus
	cache_get_value_name_int(0, "BusLevel", pData[playerid][pBusLevel]);
	cache_get_value_name_int(0, "BusDelay", pData[playerid][pBusDelay]);
	cache_get_value_name_int(0, "BusStats", pData[playerid][pBusStats]);

	cache_get_value_name_int(0, "fps", pData[playerid][pFPSDisplay]);

	cache_get_value_name(0, "GYMMember", str);
	sscanf(str, "p<|>dd", pData[playerid][pGYMMember], pData[playerid][pGYMMemberTime]);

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

	SetHealth(playerid, pData[playerid][pHealth]);
	SetArmour(playerid, pData[playerid][pArmour]);

	WeaponTick[playerid] = 0;
	EditingWeapon[playerid] = 0;

	//inventory
	mysql_tquery(g_SQL, sprintf("SELECT * FROM `weaponsettings` WHERE `Owner` = '%d'", AccountData[playerid][pID]), "OnWeaponsLoaded", "d", playerid);
	mysql_tquery(g_SQL, sprintf("SELECT * FROM `inventory` WHERE `ID` = '%d'", AccountData[playerid][pID]), "LoadPlayerItems", "d", playerid);
	mysql_tquery(g_SQL, sprintf("SELECT * FROM `warehouse` WHERE `ID` = '%d'", AccountData[playerid][pID]), "OnLoadWareHouse", "d", playerid);
	mysql_tquery(g_SQL, sprintf("SELECT * FROM `invoices` WHERE `ID` = '%d'", AccountData[playerid][pID]), "LoadPlayerInvoice", "d", playerid);
	mysql_tquery(g_SQL, sprintf("SELECT * FROM `damages` WHERE `ID` = '%d'", AccountData[playerid][pID]), "OnLoadDamage", "d", playerid);
	mysql_tquery(g_SQL, sprintf("SELECT * FROM `phonecontacts` WHERE PhoneNumber = %i LIMIT %i", AccountData[playerid][pPhone], GetMaxContactLimitForPlayer()), "LoadPlayerContacts", "i", playerid);

	new accQuery[256];
	mysql_format(g_SQL, accQuery, sizeof(accQuery), "SELECT * FROM `toys` WHERE `Owner` = '%s'", AccountData[playerid][pName]);
	mysql_query(g_SQL, accQuery, true);
	if(!cache_num_rows())
	{
		MySQL_CreatePlayerToy(playerid);
	}

	new string[256];
	if(pData[playerid][pSpawned] == 1 || pData[playerid][pJail] == 0 || pData[playerid][pArrest] == 0)
	{
	    mysql_format(g_SQL, string, sizeof(string), "SELECT * FROM `playerdc` WHERE `name` = '%s' LIMIT 1", pData[playerid][pName]);
	    mysql_tquery(g_SQL, string, "CekTimerPlayer", "i", playerid);
	}

	if(pData[playerid][pKurirEnd] == 3)
    {
        AddPlayerSalary(playerid, "Job (Kurir)", 400);
        pData[playerid][pKurirEnd] = 0;
    }

	if(insukeliling == true)
	{
	    new str[256];
	    format(str, sizeof(str), "Semua kendaran Pribadi akan masuk insurasi jika tidak di masuk ke Garasi Kota Dalam %d Menit %02d Detik", (timerinsu / 60) % 60, timerinsu % 60);
	    PlayerTextDrawSetString(playerid, AnsurasiKota[playerid][5], str);

	    forex(a, 10)
	    {
	        PlayerTextDrawShow(playerid, AnsurasiKota[playerid][a]);
	    }
	}

	KillTimer(pData[playerid][LoginTimer]);
	pData[playerid][LoginTimer] = 0;
	pData[playerid][IsLoggedIn] = true;
	//pData[playerid][pACTime] = gettime() + 5;



	SetPlayerCameraPos(playerid,-1830.215209,1062.870239,130.812072);
	SetPlayerCameraLookAt(playerid,-1824.267089,1058.661132,130.353057);

	LoadPlayerVehicle(playerid);
	return 1;
}

function CekTimerPlayer(playerid)
{
	if(cache_num_rows() > 0)
	{
		new PlayerName[24];
	    new PlayerTimeInt;
		cache_get_value_name(0, "name", PlayerName);
		cache_get_value_name_int(0, "waktukeluar", PlayerTimeInt);

		SetPlayerInterior(playerid, pData[playerid][pInt]);
		SetPlayerVirtualWorld(playerid, pData[playerid][pWorld]);
		SetSpawnInfo(playerid, NO_TEAM, pData[playerid][pSkin], pData[playerid][pPosX], pData[playerid][pPosY], pData[playerid][pPosZ], pData[playerid][pPosA], 0, 0, 0, 0, 0, 0);
		SpawnPlayer(playerid);

		forex(i, 42) PlayerTextDrawHide(playerid, CroireSpawn[playerid][i]);
        CancelSelectTextDraw(playerid);
		new currentTime = gettime();
        if(PlayerTimeInt != 0 && PlayerTimeInt <= currentTime) // Unban the player.
		{
			new query[248];
			mysql_format(g_SQL, query, sizeof(query), "DELETE FROM playerdc WHERE name = '%s'", pData[playerid][pName]);
			mysql_tquery(g_SQL, query);

            pilihanspawn(playerid);
		}
	}
	else
	{
		pilihanspawn(playerid);
	}
	return 1;
}

function CekPlayerKeluarKota(playerid)
{
	new query[248];
	new waktu;
	waktu = gettime() + (1 * 5000);
	if(cache_num_rows() > 0)
	{
		mysql_format(g_SQL, query, sizeof query, "UPDATE `playerdc` SET `waktukeluar` = '%d' WHERE `name` = '%s'", waktu, pData[playerid][pName]);
		mysql_tquery(g_SQL, query);
	}
	else
	{
		mysql_format(g_SQL, query, sizeof(query), "INSERT INTO playerdc(name, waktukeluar) VALUES ('%s', %d)", pData[playerid][pName], waktu);
		mysql_tquery(g_SQL, query);
	}
	return 1;
}

function CheckNamePlayer(playerid, name[])
{
	new rows = cache_num_rows();
	if(rows > 0)
	{
		ShowPlayerDialog(playerid, DIALOG_MAKE_CHAR, DIALOG_STYLE_INPUT, "Create Character", "ERROR: This name is already used by the other player!\nInsert your new Character Name\n\nExample: Finn_Xanderz, Javier_Cooper etc.", "Create", "Back");
	}
	else
	{
		new characterQuery[178];
		mysql_format(g_SQL, characterQuery, sizeof(characterQuery), "INSERT INTO players ( username, ucp, reg_date ) VALUES ('%s', '%s', CURRENT_TIMESTAMP())", name, GetName(playerid));
		mysql_tquery(g_SQL, characterQuery, "OnPlayerRegister", "d", playerid);

		SetPlayerName(playerid, name);
		pData[playerid][pMasukinNama] = 1;
		format(pData[playerid][pName], MAX_PLAYER_NAME, name);
        new AtmInfo[256];
        format(AtmInfo,1000,"%s", pData[playerid][pName]);
        PlayerTextDrawSetString(playerid, RegisterPixel[playerid][28], AtmInfo);
	}
}

function OnPlayerRegister(playerid)
{
	if(pData[playerid][IsLoggedIn] == true)
		return Error(playerid, "You already logged in!");

	pData[playerid][pID] = cache_insert_id();
	pData[playerid][IsLoggedIn] = true;

	// pData[playerid][pPosX] = DEFAULT_POS_X;
	// pData[playerid][pPosY] = DEFAULT_POS_Y;
	// pData[playerid][pPosZ] = DEFAULT_POS_Z;
	// pData[playerid][pPosA] = DEFAULT_POS_A;
	pData[playerid][pInt] = 0;
	pData[playerid][pWorld] = 0;
	pData[playerid][pGender] = 0;

	format(pData[playerid][pAdminname], MAX_PLAYER_NAME, "None");
	format(pData[playerid][pTwittername], MAX_PLAYER_NAME, "Newbie");
	format(pData[playerid][pEmail], 40, "None");
	pData[playerid][pHealth] = 100.0;
	pData[playerid][pArmour] = 0.0;
	pData[playerid][pLevel] = 1;
	pData[playerid][pHunger] = 100;
	pData[playerid][pBladder] = 0;
	pData[playerid][pFPSDisplay] = 1;
	pData[playerid][pEnergy] = 100;

	pData[playerid][pHead] = 100;
	pData[playerid][pPerut] = 100;
	pData[playerid][pRHand] = 100;
	pData[playerid][pLHand] = 100;
	pData[playerid][pRFoot] = 100;
	pData[playerid][pLFoot] = 100;

	SetPlayerPos(playerid, -1078.3149,660.6628,20.0922+0.1);
	SetPlayerFacingAngle(playerid, 271.3737);
	ApplyAnimation(playerid, "Attractors", "Stepsit_in", 4.0, 0, 0, 0, 1, 0, 1);
	SetPlayerCameraPos(playerid,-1073.770874,658.556457,20.812250);
	SetPlayerCameraLookAt(playerid,-1078.701293,660.316406,20.092241);

	// ShowPlayerDialog(playerid, DIALOG_AGE, DIALOG_STYLE_INPUT, "Date of Birth", "Enter date of birth\n(Date/Month/Year)\nFor example: 04/15/1998", "Enter", "Batal");
	/*new rand = RandomEx(111111, 999999);
	new rek = rand+pData[playerid][pID];
	pData[playerid][pBankRek] = rek;*/

	// new query[128], rand = RandomEx(111111, 999999);
	// new rek = rand+pData[playerid][pID];
	// mysql_format(g_SQL, query, sizeof(query), "SELECT brek FROM players WHERE brek='%d'", rek);
	// mysql_tquery(g_SQL, query, "BankRek", "id", playerid, rek);

	//SetSpawnInfo(playerid, NO_TEAM, 0, pData[playerid][pPosX], pData[playerid][pPosY], pData[playerid][pPosZ], pData[playerid][pPosA], 0, 0, 0, 0, 0, 0);
	// SpawnPlayer(playerid);
	return 1;
}

function BankRek(playerid, brek)
{
	if(cache_num_rows() > 0)
	{
		//Rekening Exist
		new query[128], rand = RandomEx(11111, 99999);
		new rek = rand+pData[playerid][pID];
		mysql_format(g_SQL, query, sizeof(query), "SELECT brek FROM players WHERE brek='%d'", rek);
		mysql_tquery(g_SQL, query, "BankRek", "is", playerid, rek);
		Info(playerid, "Your Bank rekening number is same with someone. We will research new.");
	}
	else
	{
		new query[128];
	    mysql_format(g_SQL, query, sizeof(query), "UPDATE players SET brek='%d' WHERE reg_id=%d", brek, pData[playerid][pID]);
		mysql_tquery(g_SQL, query);
		pData[playerid][pBankRek] = brek;
	}
    return true;
}

function PhoneNumber(playerid, phone)
{
	if(cache_num_rows() > 0)
	{
		//Rekening Exist

		new query[128], rand = RandomEx(1111, 9888);
		new phones = rand+pData[playerid][pID];
		mysql_format(g_SQL, query, sizeof(query), "SELECT phone FROM players WHERE phone='%d'", phones);
		mysql_tquery(g_SQL, query, "PhoneNumber", "is", playerid, phones);
		Info(playerid, "Your Phone number is same with someone. We will research new.");
	}
	else
	{
		new query[128];
	    mysql_format(g_SQL, query, sizeof(query), "UPDATE players SET phone='%d' WHERE reg_id=%d", phone, pData[playerid][pID]);
		mysql_tquery(g_SQL, query);
		pData[playerid][pPhone] = phone;
	}
    return true;
}

function OnLoginTimeout(playerid)
{
	pData[playerid][LoginTimer] = 0;

	ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "Login", "You have been kicked for taking too long to login successfully to your account.", "Okay", "");
	KickEx(playerid);
	return 1;
}


function _KickPlayerDelayed(playerid)
{
	Kick(playerid);
	return 1;
}

function SafeLogin(playerid)
{

	// Main Menu Features.
	SetPlayerVirtualWorld(playerid, 0);

	/*if(!IsValidRoleplayName(pData[playerid][pName]))
    {
        Error(playerid, "Nama tidak sesuai format untuk server mode roleplay.");
        Error(playerid, "Penggunaan nama harus mengikuti format Firstname_Lastname.");
        Error(playerid, "Sebagai contoh, Steven_Dreschler, Nick_Raymond, dll.");
        KickEx(playerid);
    }*/
    return 1;
}

//---------[ Textdraw ]----------

// Info textdraw timer for hiding the textdraw
function InfoTD_MSG(playerid, ms_time, text[])
{
	if(GetPVarInt(playerid, "InfoTDshown") != -1)
	{
	    PlayerTextDrawHide(playerid, InfoTD[playerid]);
	    KillTimer(GetPVarInt(playerid, "InfoTDshown"));
	}

    PlayerTextDrawSetString(playerid, InfoTD[playerid], text);
    PlayerTextDrawShow(playerid, InfoTD[playerid]);
	SetPVarInt(playerid, "InfoTDshown", SetTimerEx("InfoTD_Hide", ms_time, false, "i", playerid));
}

function InfoTD_Hide(playerid)
{
	SetPVarInt(playerid, "InfoTDshown", -1);
	PlayerTextDrawHide(playerid, InfoTD[playerid]);
}

//---------[ Twitter Function ]---------
function a_ChangeTwitterName(otherplayer, playerid, twname[])
{
	if(cache_num_rows() > 0)
	{
		// Name Exists
		Error(playerid, "Akun "DARK_E"'%s' "GREY_E"Telah ada! Harap gunakan yang lain", twname);
	}
	else
	{
		new query[512];
	    format(query, sizeof(query), "UPDATE players SET twittername='%e' WHERE reg_id=%d", twname, pData[otherplayer][pID]);
		mysql_tquery(g_SQL, query);
		format(pData[otherplayer][pTwittername], MAX_PLAYER_NAME, "%s", twname);
		Servers(playerid, "You has set twitter name player %s to %s", pData[otherplayer][pName], twname);
	}
    return true;
}

//---------[Admin Function ]----------

function a_ChangeAdminName(otherplayer, playerid, nname[])
{
	if(cache_num_rows() > 0)
	{
		// Name Exists
		Error(playerid, "Akun "DARK_E"'%s' "GREY_E"Telah ada! Harap gunakan yang lain", nname);
	}
	else
	{
		new query[512];
	    format(query, sizeof(query), "UPDATE players SET adminname='%e' WHERE reg_id=%d", nname, pData[otherplayer][pID]);
		mysql_tquery(g_SQL, query);
		format(pData[otherplayer][pAdminname], MAX_PLAYER_NAME, "%s", nname);
		Servers(playerid, "You has set admin name player %s to %s", pData[otherplayer][pName], nname);
	}
    return true;
}

function LoadStats(playerid, PlayersName[])
{
	if(!cache_num_rows())
	{
		Error(playerid, "Account '%s' does not exist.", PlayersName);
	}
	else
	{
		new email[40], admin, helper, level, levelup, vip, viptime, coin, regdate[40], lastlogin[40], money, bmoney, brek,
			jam, menit, detik, gender, age[40], faction, family, warn, job, job2, int, world;
		cache_get_value_index(0, 0, email);
		cache_get_value_index_int(0, 1, admin);
		cache_get_value_index_int(0, 2, helper);
		cache_get_value_index_int(0, 3, level);
		cache_get_value_index_int(0, 4, levelup);
		cache_get_value_index_int(0, 5, vip);
		cache_get_value_index_int(0, 6, viptime);
		cache_get_value_index_int(0, 7, coin);
		cache_get_value_index(0, 8, regdate);
		cache_get_value_index(0, 9, lastlogin);
		cache_get_value_index_int(0, 10, money);
		cache_get_value_index_int(0, 11, bmoney);
		cache_get_value_index_int(0, 12, brek);
		cache_get_value_index_int(0, 13, jam);
		cache_get_value_index_int(0, 14, menit);
		cache_get_value_index_int(0, 15, detik);
		cache_get_value_index_int(0, 16, gender);
		cache_get_value_index(0, 17, age);
		cache_get_value_index_int(0, 18, faction);
		cache_get_value_index_int(0, 19, family);
		cache_get_value_index_int(0, 20, warn);
		cache_get_value_index_int(0, 21, job);
		cache_get_value_index_int(0, 22, job2);
		cache_get_value_index_int(0, 23, int);
		cache_get_value_index_int(0, 24, world);

		new header[248], scoremath = ((level)*5), fac[24], Cache:checkfamily, gstr[2468], query[128];

		if(faction == 1)
		{
			fac = "San Andreas Police";
		}
		else if(faction == 2)
		{
			fac = "San Andreas Goverment";
		}
		else if(faction == 3)
		{
			fac = "San Andreas Medic";
		}
		else if(faction == 4)
		{
			fac = "San Andreas News";
		}
		else
		{
			fac = "None";
		}

		new name[40];
		if(admin == 1)
		{
			name = ""RED_E"Administrator(1)";
		}
		else if(admin == 2)
		{
			name = ""RED_E"Senior Admin(2)";
		}
		else if(admin == 3)
		{
			name = ""RED_E"Lead Admin(3)";
		}
		else if(admin == 4)
		{
			name = ""RED_E"Head Admin(4)";
		}
		else if(admin== 5)
		{
			name = ""RED_E"Server Owner(5)";
		}
		else if(helper >= 1 && admin == 0)
		{
			name = ""GREEN_E"Helper";
		}
		else
		{
			name = "None";
		}

		new name1[30];
		if(vip == 1)
		{
			name1 = ""LG_E"Regular(1)";
		}
		else if(vip == 2)
		{
			name1 = ""YELLOW_E"Premium(2)";
		}
		else if(vip == 3)
		{
			name1 = ""PURPLE_E"VIP Player(3)";
		}
		else
		{
			name1 = "None";
		}

		format(query, sizeof(query), "SELECT * FROM `familys` WHERE `ID`='%d'", family);
		checkfamily = mysql_query(g_SQL, query);

		new atext[512];

		new boost = pData[playerid][pBooster];
		new boosttime = pData[playerid][pBoostTime];
		if(boost == 1)
		{
			atext = "{7fff00}Yes";
		}
		else
		{
			atext = "{ff0000}No";
		}

		new rows = cache_num_rows(), fname[128];

		if(rows)
		{
			new fam[128];
			cache_get_value_name(0, "name", fam);
			format(fname, 128, fam);
		}
		else
		{
			format(fname, 128, "None");
		}

		format(header,sizeof(header),"Stats:"YELLOW_E"%s"WHITE_E" ("BLUE_E"%s"WHITE_E")", PlayersName, ReturnTime());
		format(gstr,sizeof(gstr),""RED_E"In Character"WHITE_E"\n");
		format(gstr,sizeof(gstr),"%sGender: [%s] | Money: ["GREEN_E"%s"WHITE_E"] | Bank: ["GREEN_E"%s"WHITE_E"] | Rekening Bank: [%d] | Phone Number: [None]\n", gstr,(gender == 2) ? ("Female") : ("Male") , FormatMoney(money), FormatMoney(bmoney), brek);
		format(gstr,sizeof(gstr),"%sBirdthdate: [%s] | Job: [None] | Job2: [None] | Faction: [%s] | Family: [%s]\n\n", gstr, age, fac, fname);
		format(gstr,sizeof(gstr),"%s"RED_E"Out of Character"WHITE_E"\n",gstr);
		format(gstr,sizeof(gstr),"%sLevel score: [%d/%d] | Email: [%s] | Warning:[%d/10] | Last Login: [%s]\n", gstr, levelup, scoremath, email, warn, lastlogin);
		format(gstr,sizeof(gstr),"%sStaff: [%s"WHITE_E"] | Time Played: [%d hour(s) %d minute(s) %02d second(s)] | Gold Coin: [%d]\n", gstr, name, jam, menit, detik, coin);
		if(vip != 0)
		{
			format(gstr,sizeof(gstr),"%sInterior: [%d] | Virtual World: [%d] | Register Date: [%s] | VIP Level: [%s"WHITE_E"] | VIP Time: [%s] | Roleplay Booster: [%s"WHITE_E"] | Boost Time: [%s]", gstr, int, world, regdate, name1, ConvertTimestamp(Timestamp:viptime), boost, ConvertTimestamp(Timestamp:boosttime));
		}
		else
		{
			format(gstr,sizeof(gstr),"%sInterior: [%d] | Virtual World: [%d] | Register Date: [%s] | VIP Level: [%s"WHITE_E"] | VIP Time: [None] | Roleplay Booster: [%s"WHITE_E"] | Boost Time: [%s]", gstr, int, world, regdate, name1, boost, ConvertTimestamp(Timestamp:boosttime));
		}
		ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, header, gstr, "Close", "");

		cache_delete(checkfamily);
	}
	return true;
}

function CheckPlayerIP(playerid, zplayerIP[])
{
	new count = cache_num_rows(), datez, line[248], tstr[64], lstr[128];
	if(count)
	{
		datez = 0;
 		line = "";
 		format(line, sizeof(line), "Names matching IP: %s:\n\n", zplayerIP);
 		for(new i = 0; i != count; i++)
		{
			// Get the name  ache and append it to the dialog content
			cache_get_value_index(i, 0, lstr);
			strcat(line, lstr);
			datez ++;

			if(datez == 5)
				strcat(line, "\n"), datez = 0;
			else
				strcat(line, "\t\t");
		}

		tstr = "{ACB5BA}Aliases for {70CAFA}", strcat(tstr, zplayerIP);
		ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, tstr, line, "Close", "");
	}
	else
 	{
		Error(playerid, "No other accounts from this IP!");
	}
	return 1;
}

function CheckPlayerIP2(playerid, zplayerIP[])
{
	new rows = cache_num_rows(), datez, line[248], tstr[64], lstr[128];
	if(!rows)
	{
		Error(playerid, "No other accounts from this IP!");
	}
	else
 	{
 		datez = 0;
 		line = "";
 		format(line, sizeof(line), "Names matching IP: %s:\n\n", zplayerIP);
 		for(new i = 0; i != rows; i++)
		{
			// Get the name from the cache and append it to the dialog content
			cache_get_value_index(i, 0, lstr);
			strcat(line, lstr);
			datez ++;

			if(datez == 5)
				strcat(line, "\n"), datez = 0;
			else
				strcat(line, "\t\t");
		}

		tstr = "{ACB5BA}Aliases for {70CAFA}", strcat(tstr, zplayerIP);
		ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, tstr, line, "Close", "");
	}
	return 1;
}

stock JailPlayer(playerid)
{
	ShowPlayerDialog(playerid, -1, DIALOG_STYLE_LIST, "Close", "Close", "Close", "Close");
	SetPlayerPositionEx(playerid, -2022.3739,-123.7757,35.6528,181.6351);
	SetPlayerInterior(playerid, 0);
	SetPlayerVirtualWorld(playerid, 100);
	SetPlayerWantedLevel(playerid, 0);
	SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
	//ResetPlayerWeapons(playerid);
	pData[playerid][pInBiz] = -1;
	pData[playerid][pInHouse] = -1;
	pData[playerid][pInDoor] = -1;
	pData[playerid][pCuffed] = 0;
	PlayerPlaySound(playerid, 1186, 0, 0, 0);
	return true;
}

//-----------[ Banneds Function ]----------

function OnOBanQueryData(adminid, NameToBan[], banReason[], banTime)
{
	new mstr[512];
	mstr = "";
	if(!cache_num_rows())
	{
		Error(adminid, "Account '%s' does not exist.", NameToBan);
	}
	else
	{
		new datez, PlayerIP[16];
		cache_get_value_index(0, 0, PlayerIP);
		if(banTime != 0)
	    {
			datez = gettime() + (banTime * 86400);
            Servers(adminid, "You have temp-banned %s (IP: %s) from the server.", NameToBan, PlayerIP);
			SendClientMessageToAllEx(COLOR_RED, "Server: "GREY2_E"Admin %s telah membanned offline player %s selama %d hari. [Reason: %s]", pData[adminid][pAdminname], NameToBan, banTime, banReason);
		}
		else
		{
			Servers(adminid, "You have permanent-banned %s (IP: %s) from the server.", NameToBan, PlayerIP);
			SendClientMessageToAllEx(COLOR_RED, "Server: "GREY2_E"Admin %s telah membanned offline player %s secara permanent. [Reason: %s]", pData[adminid][pAdminname], NameToBan, banReason);
		}
		new query[512];
		mysql_format(g_SQL, query, sizeof(query), "INSERT INTO banneds(name, ip, admin, reason, ban_date, ban_expire) VALUES ('%s', '%s', '%s', '%s', UNIX_TIMESTAMP(), %d)", NameToBan, PlayerIP, pData[adminid][pAdminname], banReason, datez);
		mysql_tquery(g_SQL, query);
	}
	return true;
}


//-------------[ Player Update Function ]----------

function DragUpdate(playerid, targetid)
{
    if(pData[targetid][pDragged] && pData[targetid][pDraggedBy] == playerid)
    {
        static
        Float:fX,
        Float:fY,
        Float:fZ,
        Float:fAngle;

        GetPlayerPos(playerid, fX, fY, fZ);
        GetPlayerFacingAngle(playerid, fAngle);

        fX -= 3.0 * floatsin(-fAngle, degrees);
        fY -= 3.0 * floatcos(-fAngle, degrees);

        SetPlayerPos(targetid, fX, fY, fZ);
        SetPlayerInterior(targetid, GetPlayerInterior(playerid));
        SetPlayerVirtualWorld(targetid, GetPlayerVirtualWorld(playerid));
		//ApplyAnimation(targetid, "PED", "BIKE_fall_off", 4.1, 0, 1, 1, 1, 0, 1);
		ApplyAnimation(targetid,"PED","WALK_civi",4.1,1,1,1,1,1);
    }
    return 1;
}

function UnfreezePee(playerid)
{
    TogglePlayerControllable(playerid, 1);
    pData[playerid][pBladder] = 100;
    ClearAnimations(playerid);
	SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
	return 1;
}

function UnfreezeSleep(playerid)
{
    TogglePlayerControllable(playerid, 1);
    pData[playerid][pEnergy] = 100;
	pData[playerid][pHunger] -= 3;
    ClearAnimations(playerid);
	SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
	InfoTD_MSG(playerid, 3000, "Sleeping Done!");
	return 1;
}

function RefullCar(playerid, vehicleid)
{
	if(!IsPlayerConnected(playerid)) return 0;
	//if(!IsValidVehicle(vehicleid)) return 0;
	if(pData[playerid][pActivity]) return 0;
	if(GetNearestVehicleToPlayer(playerid, 3.8, false) == vehicleid)
    {
		if(pData[playerid][pActivityTime] >= 100 && IsValidVehicle(vehicleid))
		{
			new fuels = GetVehicleFuel(vehicleid);

			SetVehicleFuel(vehicleid, fuels+300);
			InfoTD_MSG(playerid, 8000, "Refulling done!");
			//SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has successfully refulling the vehicle.", ReturnName(playerid));
			KillTimer(pData[playerid][pActivity]);
			pData[playerid][pActivityTime] = 0;
			HidePlayerProgressBar(playerid, pData[playerid][activitybar]);
			PlayerTextDrawHide(playerid, ActiveTD[playerid]);
		}
		else if(pData[playerid][pActivityTime] < 100 && IsValidVehicle(vehicleid))
		{
			pData[playerid][pActivityTime] += 5;
			SetPlayerProgressBarValue(playerid, pData[playerid][activitybar], pData[playerid][pActivityTime]);
		}
		else
		{
			Error(playerid, "Refulling fail! Anda tidak berada didekat kendaraan tersebut!");
			KillTimer(pData[playerid][pActivity]);
			pData[playerid][pActivityTime] = 0;
			HidePlayerProgressBar(playerid, pData[playerid][activitybar]);
			PlayerTextDrawHide(playerid, ActiveTD[playerid]);
		}
	}
	else
	{
		Error(playerid, "Refulling fail! Anda tidak berada didekat kendaraan tersebut!");
		KillTimer(pData[playerid][pActivity]);
		pData[playerid][pActivityTime] = 0;
		HidePlayerProgressBar(playerid, pData[playerid][activitybar]);
		PlayerTextDrawHide(playerid, ActiveTD[playerid]);
		return 1;
	}
	return 1;
}

//Bank
function SearchRek(playerid, rek)
{
	if(!cache_num_rows())
	{
		// Rekening tidak ada
		Error(playerid, "Rekening bank "YELLOW_E"'%d' "WHITE_E"tidak terdaftar!", rek);
		pData[playerid][pTransfer] = 0;

	}
	else
	{
	    // Proceed
		new query[128];
		mysql_format(g_SQL, query, sizeof(query), "SELECT username,brek FROM players WHERE brek='%d'", rek);
		mysql_tquery(g_SQL, query, "SearchRek2", "id", playerid, rek);
	}
}

function SearchRek2(playerid, rek)
{
	if(cache_num_rows())
	{
		new name[128], brek, mstr[128];
		cache_get_value_index(0, 0, name);
		cache_get_value_index_int(0, 1, brek);

		//format(pData[playerid][pTransferName], 128, "%s" name);
		pData[playerid][pTransferName] = name;
		pData[playerid][pTransferRek] = brek;
		format(mstr, sizeof(mstr), ""WHITE_E"No Rek Target: "YELLOW_E"%d\n"WHITE_E"Nama Target: "YELLOW_E"%s\n"WHITE_E"Jumlah: "GREEN_E"%s\n\n"WHITE_E"Anda yakin akan melanjutkan mentransfer?", brek, name, FormatMoney(pData[playerid][pTransfer]));
		ShowPlayerDialog(playerid, DIALOG_BANKCONFIRM, DIALOG_STYLE_MSGBOX, ""LB_E"Bank", mstr, "Transfer", "Cancel");
	}
	return true;
}

//----------[ JOB FUNCTION ]-------------

//Server Timer
function pCountDown()
{
	Count--;
	if(0 >= Count)
	{
		Count = -1;
		KillTimer(countTimer);
		foreach(new ii : Player)
		{
 			if(showCD[ii] == 1)
   			{
   				GameTextForPlayer(ii, "~w~GO~r~!~g~!~b~!", 2500, 6);
   				PlayerPlaySound(ii, 1057, 0, 0, 0);
   				showCD[ii] = 0;
			}
		}
	}
	else
	{
		foreach(new ii : Player)
		{
 			if(showCD[ii] == 1)
   			{
				GameTextForPlayer(ii, CountText[Count-1], 2500, 6);
				PlayerPlaySound(ii, 1056, 0, 0, 0);
   			}
		}
	}
	return 1;
}


//----------[ Other Function ]-----------

function SetPlayerToUnfreeze(playerid, Float:x, Float:y, Float:z, Float:a)
{
    if(!IsPlayerInRangeOfPoint(playerid, 15.0, x, y, z))
        return 0;

    pData[playerid][pFreeze] = 0;
    SetPlayerPos(playerid, x, y, z);
	SetPlayerFacingAngle(playerid, a);
    TogglePlayerControllable(playerid, 1);
    return 1;
}

function SetVehicleToUnfreeze(playerid, vehicleid, Float:x, Float:y, Float:z, Float:a)
{
    if(!IsPlayerInRangeOfPoint(playerid, 15.0, x, y, z))
        return 0;

    pData[playerid][pFreeze] = 0;
    SetVehiclePos(vehicleid, x, y, z);
	SetVehicleZAngle(vehicleid, a);
    TogglePlayerControllable(playerid, 1);
    return 1;
}

function OnLightFlash(vehicleid)
{
    new panels, tires, doors, lights;
    GetVehicleDamageStatus(vehicleid, panels, doors, lights, tires);

    switch(Flash[vehicleid])
    {
       	case 0: UpdateVehicleDamageStatus(vehicleid, panels, doors, 2, tires);

        case 1: UpdateVehicleDamageStatus(vehicleid, panels, doors, 5, tires);

        case 2: UpdateVehicleDamageStatus(vehicleid, panels, doors, 2, tires);

        case 3: UpdateVehicleDamageStatus(vehicleid, panels, doors, 4, tires);

        case 4: UpdateVehicleDamageStatus(vehicleid, panels, doors, 5, tires);

        case 5: UpdateVehicleDamageStatus(vehicleid, panels, doors, 4, tires);
    }
    if(Flash[vehicleid] >=5) Flash[vehicleid] = 0;
    else Flash[vehicleid] ++;
    return 1;
}

function KickTimer(playerid)
{
	KickEx(playerid);
	return 1;
}

stock IsPlayerNearPlayer(playerid, targetid, Float:radius)
{
	static
		Float:fX,
		Float:fY,
		Float:fZ;

	GetPlayerPos(targetid, fX, fY, fZ);

	return (GetPlayerInterior(playerid) == GetPlayerInterior(targetid) && GetPlayerVirtualWorld(playerid) == GetPlayerVirtualWorld(targetid)) && IsPlayerInRangeOfPoint(playerid, radius, fX, fY, fZ);
}

function HIDEXCHAT(playerid)
{
	for(new i = 0; i < 26; i ++)
	{
		TextDrawHideForAll(NotifXHpDay[i]);
		TextDrawHideForAll(NameX);
		TextDrawHideForAll(TextX);
	}
    return 1;
}

GetPlayerNameEx(playerid)
{
	new
		name[MAX_PLAYER_NAME];

	GetPlayerName(playerid, name, sizeof(name));
	return name;
}

IsPlayerOnline(const name[], &id = INVALID_PLAYER_ID)
{
	foreach(new i : Player)
	{
	    if(!strcmp(GetPlayerNameEx(i), name))
	    {
	        id = i;
	        return 1;
		}
	}

	id = INVALID_PLAYER_ID;
	return 0;
}

stock FormatTimeleft(time, dest[], len = sizeof(dest)) {
    static const
		SECONDS_PER_MINUTE = 60,
		SECONDS_PER_HOUR = 3600,
		SECONDS_PER_DAY = 86400,
		SECONDS_PER_MONTH = 2592000;

	new seconds = time;

	if (seconds == 1)
		format(dest, len, "a second");
	else if (seconds < SECONDS_PER_MINUTE)
		format(dest, len, "%i seconds", seconds);
	else if (seconds < (2 * SECONDS_PER_MINUTE))
		format(dest, len, "a minute");
	else if (seconds < (45 * SECONDS_PER_MINUTE))
		format(dest, len, "%i minutes", (seconds / SECONDS_PER_MINUTE));
	else if (seconds < (90 * SECONDS_PER_MINUTE))
		format(dest, len, "an hour");
	else if (seconds < (24 * SECONDS_PER_HOUR))
		format(dest, len, "%i hours", (seconds / SECONDS_PER_HOUR));
	else if (seconds < (48 * SECONDS_PER_HOUR))
		format(dest, len, "a day");
	else if (seconds < (30 * SECONDS_PER_DAY))
		format(dest, len, "%i days", (seconds / SECONDS_PER_DAY));
	else if (seconds < (12 * SECONDS_PER_MONTH)) {
		new months = floatround(seconds / SECONDS_PER_DAY / 30);
      	if (months <= 1)
			format(dest, len, "a month");
      	else
			format(dest, len, "%i months", months);
	}
    else {
      	new years = floatround(seconds / SECONDS_PER_DAY / 365);
      	if (years <= 1)
			format(dest, len, "a year");
      	else
			format(dest, len, "%i years", years);
	}
}

function OnIntroCamera(playerid)
{
	InterpolateCameraPos(playerid, 2608.8567,-2495.1262,66.1117, 621.4464,-973.0934,140.1878, 60000, CAMERA_MOVE);
	return 1;
}


forward notifitemsktp(playerid, otherid);
public notifitemsktp(playerid, otherid)
{
	//KTP
	for(new idx; idx < 22; idx++)
	{
		PlayerTextDrawHide(playerid, KTPAVRPBARU[playerid][idx]);
	}
	for(new idx; idx < 20; idx++)
	{
		PlayerTextDrawHide(playerid, BPJSAVRP[playerid][idx]);
	}
	for(new idx; idx < 25; idx++)
	{
		PlayerTextDrawHide(playerid, SIMAVAKIN[playerid][idx]);
	}
}

stock Player_Near(playerid)
{
	foreach(new otherid : Player) if(IsPlayerConnected(otherid))
	{
		if(otherid == playerid) continue;
	    new Float:x, Float:y, Float:z;
	    GetPlayerPos(playerid, Float:x, Float:y, Float:z);
		if(IsPlayerInRangeOfPoint(otherid, 3, Float:x, Float:y, Float:z))
		{
			return otherid;
		}
	}
	return INVALID_PLAYER_ID;
}

Function:ShowInven(playerid, otherid)
{
	callcmd::i(playerid, "");
}

Function:ShowHanphone(playerid, otherid)
{
	Showphonw(playerid);
}

Function:ShowPanel(playerid, otherid)
{
	ShowRadial(playerid);
}

Function:ShowVehicle(playerid, otherid)
{
	ShowRadialVehicle(playerid);
}



ConvertTimestamp(Timestamp:timestamp, bool:date = true)
{
    new output[256];

    if(date) TimeFormat(timestamp + Timestamp:UTC_07, "%a %d %b %Y, %T", output);
    else TimeFormat(timestamp + Timestamp:UTC_07, "%T", output);

    return output;
}


DisplayNewsMessage(playerid, params[])
{
	new factionid = AccountData[playerid][pFaction];

    if (factionid == -1)
	    return Error(playerid, "Kamu harus menjadi anggota faksi.");

    // if(isnull(params)) return SuccesMsg(playerid, "/news [text]");

	SendClientMessageToAllEx(SetFactionColor(playerid), "[ %s | %s (%s) ]", GetFacName(playerid), ReturnName(playerid), GetFactionRank(playerid));
	SendClientMessageToAllEx(X11_YELLOW, "~> %s", params);
	return 1;
}

stock IsPlayerSpawned(playerid)
{
	if (playerid < 0 || playerid >= MAX_PLAYERS)
	    return 0;

	return (GetPlayerState(playerid) != PLAYER_STATE_SPECTATING && GetPlayerState(playerid) != PLAYER_STATE_NONE && GetPlayerState(playerid) != PLAYER_STATE_WASTED);
}

stock SendActionMessage(playerid, params[])
{
	new flyingtext[164];

	if(strlen(params) > 80)
	{
		SendNearbyMessage(playerid,  20.0, COLOR_PURPLE, "[Action] {DDA0DD}%s", params);
		SendNearbyMessage(playerid,  20.0, COLOR_PURPLE, "[Action] {DDA0DD}%.80s", params[80]);
	}
	else SendNearbyMessage(playerid,  20.0, COLOR_PURPLE, "[Action] {DDA0DD}%s", params);

    format(flyingtext, sizeof(flyingtext), "> %s <", params);
    SetPlayerChatBubble(playerid, flyingtext, COLOR_LIGHTGREEN, 10.0, 7000);
	return 1;
}


SetVehicleRadio(vehicleid, url[])
{
    if(IsValidVehicle(vehicleid) && IsEngineVehicle(vehicleid))
    {
        CoreVehicles[vehicleid][vehRadio] = 1;
        strpack(CoreVehicles[vehicleid][vehURL], url, 128 char);

        foreach (new i : Player)
        {
            if(IsPlayerInVehicle(i, vehicleid))
            {
                pData[i][pRadioVehicleOn] = 1;

                StopAudioStreamForPlayer(i);
				PlayAudioStreamForPlayer(i, url);
				return 1;
            }
        }
    }
    return 1;
}

StopVehicleRadio(vehicleid)
{
    if((IsValidVehicle(vehicleid) && IsEngineVehicle(vehicleid)) && CoreVehicles[vehicleid][vehRadio])
    {
        CoreVehicles[vehicleid][vehRadio] = 0;

        foreach (new i : Player)
        {
            if(IsPlayerInVehicle(i, vehicleid))
            {
                StopAudioStreamForPlayer(i);
                pData[i][pRadioVehicleOn] = 0;
				return 1;
            }
        }
    }
    return 1;
}


stock ShowVehicleRadial(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		new vehicleid;
		if(IsPlayerInAnyVehicle(playerid))
		{
			vehicleid = GetPlayerVehicleID(playerid);
		}
		else
		{
			vehicleid = GetNearestVehicle2(playerid);
		}

		if(vehicleid == INVALID_VEHICLE_ID) return Error(playerid, "Invalid Vehicle ID");

		new toggle[512], string[256], konz[512];
		format(string, sizeof(string), "Vehicle Menus (%s[%d])", GetVehicleModelName(GetVehicleModel(vehicleid)), vehicleid);

		format(toggle, sizeof(toggle), " \t \n");
		strcat(konz, toggle);

		format(toggle, sizeof(toggle), "%s Engine Status\t%s\n",  GetVehicleModelName(GetVehicleModel(vehicleid)), (!GetEngineStatus(vehicleid)) ? ("{FF0000}Turned Off") : ("{00FF00}Turned On"));
		strcat(konz, toggle);

		format(toggle, sizeof(toggle), " \t \n");
		strcat(konz, toggle);

		format(toggle, sizeof(toggle), "Vehicle Hood\t%s\n", (GetHoodStatus(vehicleid) == 0) ? ("{FF0000}Closed") : ("{00FF00}Opened"));
		strcat(konz, toggle);

		new carid = -1;
		if((carid = Vehicle_Nearest(playerid)) != -1)
		{
			format(toggle, sizeof(toggle), "Lock Status\t%s\n", (VehicleData[carid][cLocked]) ? ("{FF0000}Locked") : ("{00FF00}Unlocked"));
			strcat(konz, toggle);
		}
		else
		{
			format(toggle, sizeof(toggle), ""RED_E"Kendaraan Static tidak bisa di kunci\n");
			strcat(konz, toggle);
		}

		format(toggle, sizeof(toggle), "Vehicle Trunk\t%s\n", (!GetTrunkStatus(vehicleid)) ? ("{FF0000}Closed") : ("{00FF00}Opened"));
		strcat(konz, toggle);

		format(toggle, sizeof(toggle), "Font Lights\t%s\n", (!GetLightStatus(vehicleid)) ? ("{FF0000}Disable") : ("{00FF00}Enable"));
		strcat(konz, toggle);

		format(toggle, sizeof(toggle), "Motobike Helmet\t%s\n", (!Helmet[playerid]) ? ("{FF0000}Disable") : ("{00FF00}Enable"));
		strcat(konz, toggle);

		format(toggle, sizeof(toggle), "Car Seatbelt\t%s\n", (!Seatbelt{playerid}) ? ("{FF0000}Disable") : ("{00FF00}Enable"));
		strcat(konz, toggle);

		Dialog_Show(playerid, RadialVehicle, DIALOG_STYLE_TABLIST, string, konz, "Toggle", "Close");
	}
	return 1;
}

StopDragging(playerid)
{
    if(pData[playerid][pDragged])
    {
        pData[pData[playerid][pDraggedBy]][pOnDrag] = INVALID_PLAYER_ID;

        pData[playerid][pDragged] = 0;
        pData[playerid][pDraggedBy] = INVALID_PLAYER_ID;

        TogglePlayerControllable(playerid, 1);

        KillTimer(pData[playerid][pDragTimer]);
		callcmd::astop(playerid, "");
    }
    return 1;
}

stock ShowMessage(playerid, string[], time)//Time in Sec.
{
	new validtime = time*1000;

	PlayerTextDrawSetString(playerid, MSGTD[playerid], string);
	PlayerTextDrawShow(playerid, MSGTD[playerid]);
	SetTimerEx("HideMessage", validtime, false, "d", playerid);
	return 1;
}

Function:HideMessage(playerid)
{
	return PlayerTextDrawHide(playerid, MSGTD[playerid]);
}

IsNearDropItemModel(playerid, model)
{
    new itemid = -1;
    if((itemid = Item_Nearest(playerid)) != -1 && DroppedItems[itemid][droppedModel] == model && IsPlayerInRangeOfPoint(playerid, 2.0, DroppedItems[itemid][droppedPos][0], DroppedItems[itemid][droppedPos][1], DroppedItems[itemid][droppedPos][2]) && GetPlayerInterior(playerid) == DroppedItems[itemid][droppedInt] && GetPlayerVirtualWorld(playerid) == DroppedItems[itemid][droppedWorld])
        return 1;

    return 0;
}

Function:TambahDetikCall(playerid)
{
	DetikCall[playerid] ++;

	if(DetikCall[playerid] == 60)
	{
		DetikCall[playerid] = 0;
		TambahMenitCall(playerid);
	}
}

Function:TambahMenitCall(playerid)
{
	MenitCall[playerid] ++;

	if(MenitCall[playerid] == 60)
	{
		MenitCall[playerid] = 0;
		TambahJamCall(playerid);
	}
}

Function:TambahJamCall(playerid)
{
	JamCall[playerid] ++;

	if(JamCall[playerid] == 24)
	{
		JamCall[playerid] = 0;
	}
}

stock GetTimeStringAndSec()
{
	new TimeStr[300];
	new hour, minute, second;
	gettime(hour, minute, second);
	format(TimeStr,sizeof(TimeStr),"%02d:%02d:%02d", hour, minute, second);
	return TimeStr;
}


stock SetPlayerWeaponSkill(playerid, skill)
{
	switch(skill)
	{
	    case NORMAL_SKILL:
		{
			SetPlayerSkillLevel(playerid, WEAPONSKILL_PISTOL, 0);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_PISTOL_SILENCED, 100);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_DESERT_EAGLE, 100);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_SHOTGUN, 100);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_SAWNOFF_SHOTGUN, 100);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_SPAS12_SHOTGUN, 100);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_MICRO_UZI, 0);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_MP5, 100);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_AK47, 100);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_M4, 100);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_SNIPERRIFLE, 100);
	    }
	    case MEDIUM_SKILL:
		{
			SetPlayerSkillLevel(playerid, WEAPONSKILL_PISTOL, 200);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_PISTOL_SILENCED, 500);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_DESERT_EAGLE, 200);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_SHOTGUN, 200);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_SAWNOFF_SHOTGUN, 200);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_SPAS12_SHOTGUN, 200);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_MICRO_UZI, 50);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_MP5, 250);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_AK47, 200);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_M4, 200);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_SNIPERRIFLE, 300);
	    }
	    case FULL_SKILL:
		{
			SetPlayerSkillLevel(playerid, WEAPONSKILL_PISTOL, 998);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_PISTOL_SILENCED, 999);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_DESERT_EAGLE, 999);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_SHOTGUN, 999);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_SAWNOFF_SHOTGUN, 999);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_SPAS12_SHOTGUN, 999);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_MICRO_UZI, 50);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_MP5, 999);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_AK47, 999);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_M4, 999);
			SetPlayerSkillLevel(playerid, WEAPONSKILL_SNIPERRIFLE, 999);
	    }
	}
}

stock SetPlayerHospital(playerid)
{
	new hours, minutes, seconds;
	GetElapsedTime(AccountData[playerid][pInjuredTime], hours, minutes, seconds);

	if(!AccountData[playerid][pInjured])
		return ErrorMsg(playerid, "You are not injured at the moment.");

	if(AccountData[playerid][pInjuredTime] > 0 && AccountData[playerid][pAdmin] < 7)
		return ErrorMsg(playerid,  sprintf("Kamu harus menunggu %02d menit dan %02d detik untuk accept death!", minutes, seconds));

	TogglePlayerControllable(playerid, true);
	SetPlayerInterior(playerid, 0);
	SetPlayerVirtualWorld(playerid, 0);
	ResetPlayerWeapons(playerid);
	SetPlayerHealth(playerid, 100);
	SetPlayerPos(playerid, 2031.1730,-1408.1243,17.1641);
	SetPlayerFacingAngle(playerid, 158.7608);
	SetCameraBehindPlayer(playerid);
	InfoMsg(playerid, "You have been respawned at Los Santos Hospital and fined $2500");
	TakeMoney(playerid, 500);
	ShowInjuredTextDraw(playerid, false);
	Damage_Reset(playerid);
	AccountData[playerid][pSick] = 0;

	AccountData[playerid][pInjured] = false;
	AccountData[playerid][pDead] = false;
	TogglePlayerControllable(playerid, true);
	ClearAnimations(playerid, true);

	ShowInjuredTextDraw(playerid, false);

	//Damage_Reset(playerid);
	SetCameraBehindPlayer(playerid);
	return 1;
}


stock PutWeaponInventory(playerid)
{
    if (AccountData[playerid][pHoldWeapon] > 0)
    {
        if (AccountData[playerid][pUsedMagazine])
            Inventory_Add(playerid, "Magazine", 2039);

        switch (AccountData[playerid][pHoldWeapon]) {
            case 22: Inventory_Add(playerid, "Colt 45", 346);
            case 23: Inventory_Add(playerid, "Silenced 9mm", 374);
            case 24: Inventory_Add(playerid, "Desert Eagle", 348);
            case 25: Inventory_Add(playerid, "Shotgun", 349);
            case 26: Inventory_Add(playerid, "Sawn-off Shotgun", 350);
            case 28: Inventory_Add(playerid, "Micro SMG", 352);
            case 29: Inventory_Add(playerid, "MP5", 353);
            case 30: Inventory_Add(playerid, "AK-47", 355);
            case 31: Inventory_Add(playerid, "M4", 356);
            case 33: Inventory_Add(playerid, "Rifle", 357);
            case 34: Inventory_Add(playerid, "Sniper", 358);
        }
        HoldWeapon(playerid, 0);
        SuccesMsg(playerid, "Managed to put the ~r~weapon~w~ in the bag.");
        SendActionMessage(playerid, sprintf("Put the weapon back in the bag."));
    }
    else if (PlayerHasWeapon(playerid, 41))
    {
        InfoMsg(playerid, "This weapon cannot be put into inventory");
    }
	return 1;
}

Function:DeathAnimShow(playerid)
{
	ApplyAnimation(playerid, "WUZI", "CS_DEAD_GUY", 4.1, false, false, false, true, 0, true);
	ApplyAnimation(playerid, "WUZI", "CS_DEAD_GUY", 4.1, false, false, false, true, 0, true);
}

Function:mediclocal(playerid)
{
	pData[playerid][pInjured] = 0;
	pData[playerid][pSick] = 0;
	pData[playerid][pHead] = 100;
	pData[playerid][pPerut] = 100;
	pData[playerid][pRHand] = 100;
	pData[playerid][pLHand] = 100;
	pData[playerid][pRFoot] = 100;
	pData[playerid][pLFoot] = 100;
	clearAnimations(playerid);
	ShowInjuredTextDraw(playerid, false);
	SetPlayerHealth(playerid, 100.0);
	TakeMoney(playerid, 500);
}