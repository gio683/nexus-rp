task onlineTimer[1000]()
{
	//Date and Time Textdraw
	// new datestring[64];
	new hours,
	minutes,
	seconds,
	days,
	months,
	years,
	day,
	month,
	year;
	// new MonthName[12][] =
	// {
	// 	"January", "February", "March", "April", "May", "June",
	// 	"July",	"August", "September", "October", "November", "December"
	// };
	getdate(years, months, days);
 	gettime(hours, minutes);
	// format(datestring, sizeof datestring, "%s%d %s %s%d", ((days < 10) ? ("0") : ("")), days, MonthName[months-1], (years < 10) ? ("0") : (""), years);
	// TextDrawSetString(TextDate, datestring);
	// format(datestring, sizeof datestring, "%s%d:%s%d", (hours < 10) ? ("0") : (""), hours, (minutes < 10) ? ("0") : (""), minutes);
	// TextDrawSetString(ATextTime, datestring);

    /*foreach (new i : Player)
	{
		SetPlayerTime(i, hours, minutes);
		if(AccountData[i][pInDoor] <= -1 || AccountData[i][pInHouse] <= -1 || AccountData[i][pInBiz] <= -1)
        {
			SetPlayerWeather(i, GetGVarInt("g_Weather"));
		}
	}*/
	// Increase server uptime
	up_seconds ++;
	if(up_seconds == 60)
	{
	    up_seconds = 0, up_minutes ++;
	    if(up_minutes == 180)
	    {
	        up_minutes = 0, up_hours ++;
	        if(up_hours == 24) up_hours = 0, up_days ++;
			new tstr[128], rand = RandomEx(0, 20);
			format(tstr, sizeof(tstr), ""BLUE_E"UPTIME: "WHITE_E"The server has been online for %s.", Uptime());
			SendClientMessageToAll(COLOR_WHITE, tstr);
			if(hours > 18)
			{
				SetWorldTime(0);
				WorldTime = 0;
			}
			else
			{
				SetWorldTime(hours);
				WorldTime = hours;
			}
			SetWeather(rand);
			WorldWeather = rand;

			//pasar
			// if(pData[playerid][pFamily] == 1 || pData[playerid][pFamily] == 2 || pData[playerid][pFamily] == 3 || pData[playerid][pFamily] == 4 || pData[playerid][pFamily] == 5 || pData[playerid][pFamily] == 6 || pData[playerid][pFamily] == 7 || pData[playerid][pFamily] == 8 || pData[playerid][pFamily] == 9 || pData[playerid][pFamily] == 10 || pData[playerid][pFamily] == 11 || pData[playerid][pFamily] == 12 || pData[playerid][pFamily] == 13 || pData[playerid][pFamily] == 14 || pData[playerid][pFamily] == 15 || pData[playerid][pFamily] == 16 || pData[playerid][pFamily] == 17 || pData[playerid][pFamily] == 18 || pData[playerid][pFamily] == 19 || pData[playerid][pFamily] == 20)
			// {
			// 	SendClientMessageToAll(-1, "[Black Market]: The market price of illegal goods has changed, use "YELLOW_E"'/cprice' {FFFFFF}to see the current price of new illegal");
			// }

            SendClientMessageToAll(-1, "[Market]: The market price of the item has changed, use "YELLOW_E"'/mprice' {FFFFFF}to see the latest price");
		    new harga_besi = RandomEx(12, 24),
		        harga_emas = RandomEx(14, 27),
		        harga_aluminium = RandomEx(25, 38),
		        harga_tembaga = RandomEx(13, 25),
		        harga_kayu = RandomEx(15, 27),
		        harga_gas = RandomEx(7, 16),
		        harga_karet = RandomEx(8, 16),
		        harga_beras = RandomEx(5, 10),
		        harga_sambal = RandomEx(4, 11),
		        harga_tepung = RandomEx(3, 13),
		        harga_gula = RandomEx(7, 16),
		        harga_ayam = RandomEx(22, 34),
		        harga_pakaian = RandomEx(25, 38),
		        harga_susu = RandomEx(7, 15),
		        harga_baja = RandomEx(33, 48),
		        harga_plastik = RandomEx(2, 6),
		        harga_kaca = RandomEx(12, 24),
		        harga_berlian = RandomEx(700, 800),
		        harga_gold = RandomEx(750, 950),
		        harga_garam = RandomEx(4, 15),
		        harga_essence = RandomEx(33, 50);

		    //pasar di refresh
		    besi = harga_besi;
		    emass = harga_emas;
		    aluminium = harga_aluminium;
		    paketkayu = harga_kayu;
		    gas = harga_gas;
		    karet = harga_karet;
		    beras = harga_beras;
		    sambal = harga_sambal;
		    tepung = harga_tepung;
		    gula = harga_gula;
		    paketayam = harga_ayam;
		    susuolah = harga_susu;
		    pakaian = harga_pakaian;
		    baja = harga_baja;
		    plastik = harga_plastik;
		    kaca = harga_kaca;
		    tembaga = harga_tembaga;
		    berlian = harga_berlian;
		    gold = harga_gold;
		    garam = harga_garam;
		    essence = harga_essence;
			Pasar_Save();

			// Sync Server
			mysql_tquery(g_SQL, "OPTIMIZE TABLE `bisnis`,`houses`,`toys`,`vehicle`");
			//SetTimer("changeWeather", 10000, false);
		}
	}
	return 1;
}

ptask TimeUpdate[1000](playerid)
{
	new String[256],datestring[64],years,months,days,hours,minutes,seconds;
	getdate(years, months, days), gettime(hours, minutes, seconds);

	new MonthName[12][] =
	{
		"January", "February", "March", "April", "May", "June",
		"July",	"August", "September", "October", "November", "December"
	};
	foreach(new ii : Player)
	{
		format(String, sizeof (String), "%s%d:%s%d", (hours < 10) ? ("0") : (""), hours, (minutes < 10) ? ("0") : (""), minutes);
		PlayerTextDrawSetString(playerid, PHONRBAR[playerid][67], String);
		format(String, sizeof (String), "%s%d:%s%d", (hours < 10) ? ("0") : (""), hours, (minutes < 10) ? ("0") : (""), minutes);
		PlayerTextDrawSetString(playerid, StatsPhone[playerid][67], String);
		format(String, sizeof (String), "%s%d:%s%d", (hours < 10) ? ("0") : (""), hours, (minutes < 10) ? ("0") : (""), minutes);
		PlayerTextDrawSetString(playerid, SpotyfHp[playerid][49], String);
		format(String, sizeof (String), "%s%d:%s%d", (hours < 10) ? ("0") : (""), hours, (minutes < 10) ? ("0") : (""), minutes);
		PlayerTextDrawSetString(playerid, MaximHp[playerid][54], String);
		format(String, sizeof (String), "%s%d:%s%d", (hours < 10) ? ("0") : (""), hours, (minutes < 10) ? ("0") : (""), minutes);
		PlayerTextDrawSetString(playerid, BankHp[playerid][48], String);
		format(String, sizeof (String), "%s%d:%s%d", (hours < 10) ? ("0") : (""), hours, (minutes < 10) ? ("0") : (""), minutes);
		PlayerTextDrawSetString(playerid, KontakHp[playerid][40], String);
		format(String, sizeof (String), "%s%d:%s%d", (hours < 10) ? ("0") : (""), hours, (minutes < 10) ? ("0") : (""), minutes);
		PlayerTextDrawSetString(playerid, XHP[playerid][40], String);
		format(String, sizeof (String), "%s%d:%s%d", (hours < 10) ? ("0") : (""), hours, (minutes < 10) ? ("0") : (""), minutes);
		PlayerTextDrawSetString(playerid, MatikanHp[playerid][35], String);

		format(datestring, sizeof (datestring), "%s%d, %s %s%d", ((days < 10) ? ("0") : ("")), days, MonthName[months-1], (years < 10) ? ("0") : (""), years);
		PlayerTextDrawSetString(playerid, MatikanHp[playerid][38], datestring);
	}
	return 1;
}

ptask PlayerDelay[1000](playerid)
{
	if(AccountData[playerid][IsLoggedIn] == false) return 0;
	// Booster Expired Checking
	if(AccountData[playerid][pBooster] > 0)
	{
		if(AccountData[playerid][pBoostTime] != 0 && AccountData[playerid][pBoostTime] <= gettime())
		{
			Info(playerid, "Sorry, Booster Your player has run out! now you are a regular player!");
			AccountData[playerid][pBooster] = 0;
			AccountData[playerid][pBoostTime] = 0;
		}
	}
		//VIP Expired Checking
	if(AccountData[playerid][pVip] > 0)
	{
		if(AccountData[playerid][pVipTime] != 0 && AccountData[playerid][pVipTime] <= gettime())
		{
			Info(playerid, "Sorry, Score VIP Your player has run out! now you are a regular player!");
			AccountData[playerid][pVip] = 0;
			AccountData[playerid][pVipTime] = 0;
		}
	}
		//ID Card Expired Checking
	if(AccountData[playerid][pIDCard] > 0)
	{
		if(AccountData[playerid][pIDCardTime] != 0 && AccountData[playerid][pIDCardTime] <= gettime())
		{
			Info(playerid, "Validity period ID Card If you have finished, please renew again!");
			AccountData[playerid][pIDCard] = 0;
			AccountData[playerid][pIDCardTime] = 0;
		}
	}

	if(AccountData[playerid][pExitJob] != 0 && AccountData[playerid][pExitJob] <= gettime())
	{
		Info(playerid, "Now you can exit from your current job!");
		AccountData[playerid][pExitJob] = 0;
	}
	if(AccountData[playerid][pDriveLic] > 0)
	{
		if(AccountData[playerid][pDriveLicTime] != 0 && AccountData[playerid][pDriveLicTime] <= gettime())
		{
			Info(playerid, "Validity period Driving If you have finished, please renew again!");
			AccountData[playerid][pDriveLic] = 0;
			AccountData[playerid][pDriveLicTime] = 0;
		}
	}
	if(AccountData[playerid][pBoatLic] > 0)
	{
		if(AccountData[playerid][pBoatLicTime] != 0 && AccountData[playerid][pBoatLicTime] <= gettime())
		{
			Info(playerid, "Validity period SIM C If you have finished, please renew again!");
			AccountData[playerid][pBoatLic] = 0;
			AccountData[playerid][pBoatLicTime] = 0;
		}
	}
	if(AccountData[playerid][pFlyLic] > 0)
	{
		if(AccountData[playerid][pFlyLicTime] != 0 && AccountData[playerid][pFlyLicTime] <= gettime())
		{
			Info(playerid, "Validity period SIM D If you have finished, please renew again!");
			AccountData[playerid][pFlyLic] = 0;
			AccountData[playerid][pFlyLicTime] = 0;
		}
	}
	//WEAPON
	if(AccountData[playerid][pWeaponLic] > 0)
	{
		if(AccountData[playerid][pWeaponLicTime] != 0 && AccountData[playerid][pWeaponLicTime] <= gettime())
		{
			Info(playerid, "Validity period License Weapon If you have finished, please renew again!");
			AccountData[playerid][pWeaponLic] = 0;
			AccountData[playerid][pWeaponLicTime] = 0;
		}
	}
	//SKS
	if(AccountData[playerid][pSksLic] > 0)
	{
		if(AccountData[playerid][pSksLicTime] != 0 && AccountData[playerid][pSksLicTime] <= gettime())
		{
			Info(playerid, "Validity period License SKS If you have finished, please renew again!");
			AccountData[playerid][pSksLic] = 0;
			AccountData[playerid][pSksLicTime] = 0;
		}
	}
	//SKCK
	if(AccountData[playerid][pSkckLic] > 0)
	{
		if(AccountData[playerid][pSkckTime] != 0 && AccountData[playerid][pSkckTime] <= gettime())
		{
			Info(playerid, "Validity period License CGC If you have finished, please renew again!");
			AccountData[playerid][pSkckLic] = 0;
			AccountData[playerid][pSkckTime] = 0;
		}
	}
	if(AccountData[playerid][pBoatLic] > 0)
	{
		if(AccountData[playerid][pBoatLicTime] != 0 && AccountData[playerid][pBoatLicTime] <= gettime())
		{
			Info(playerid, "Validity period SIM C If you have finished, please renew again!");
			AccountData[playerid][pBoatLic] = 0;
			AccountData[playerid][pBoatLicTime] = 0;
		}
	}
	if(AccountData[playerid][pFlyLic] > 0)
	{
		if(AccountData[playerid][pFlyLicTime] != 0 && AccountData[playerid][pFlyLicTime] <= gettime())
		{
			Info(playerid, "Validity period SIM D If you have finished, please renew again!");
			AccountData[playerid][pFlyLic] = 0;
			AccountData[playerid][pFlyLicTime] = 0;
		}
	}
	//WEAPON
	if(AccountData[playerid][pWeaponLic] > 0)
	{
		if(AccountData[playerid][pWeaponLicTime] != 0 && AccountData[playerid][pWeaponLicTime] <= gettime())
		{
			Info(playerid, "Validity period License Weapon If you have finished, please renew again!");
			AccountData[playerid][pWeaponLic] = 0;
			AccountData[playerid][pWeaponLicTime] = 0;
		}
	}
	//SKS
	if(AccountData[playerid][pSksLic] > 0)
	{
		if(AccountData[playerid][pSksLicTime] != 0 && AccountData[playerid][pSksLicTime] <= gettime())
		{
			Info(playerid, "Validity period License SKS If you have finished, please renew again!");
			AccountData[playerid][pSksLic] = 0;
			AccountData[playerid][pSksLicTime] = 0;
		}
	}
	//SKCK
	if(AccountData[playerid][pSkckLic] > 0)
	{
		if(AccountData[playerid][pSkckTime] != 0 && AccountData[playerid][pSkckTime] <= gettime())
		{
			Info(playerid, "Validity period License CGC If you have finished, please renew again!");
			AccountData[playerid][pSkckLic] = 0;
			AccountData[playerid][pSkckTime] = 0;
		}
	}

	//Player JobTime Delay
	if(AccountData[playerid][pJobTime] > 0)
	{
		AccountData[playerid][pJobTime]--;
	}
	if(AccountData[playerid][pSideJobTime] > 0)
	{
		AccountData[playerid][pSideJobTime]--;
	}
		// Duty Delay
	if(AccountData[playerid][pDutyHour] > 0)
	{
		AccountData[playerid][pDutyHour]--;
	}
    // Admin Duty Time
    if(AccountData[playerid][pAdmin] > 0 && AccountData[playerid][pAdminDuty])
    {
        AccountData[playerid][pOnDutyTime] ++;
    }
		// Rob Delay
	if(AccountData[playerid][pRobTime] > 0)
	{
		AccountData[playerid][pRobTime]--;
	}
		// Get Loc timer
	if(AccountData[playerid][pSuspectTimer] > 0)
	{
		AccountData[playerid][pSuspectTimer]--;
	}
		// Job Delay
	if (AccountData[playerid][TimerSpeedcam] > 0)
	{
		   AccountData[playerid][TimerSpeedcam]--;
	}


    foreach(new pid : Plants)
    {
        if(PlantData[pid][PlantExist] && PlantData[pid][PlantTime] > 0)
        {
            PlantData[pid][PlantTime] --;
        }
    }

		// Warn Player Check
	if(AccountData[playerid][pWarn] >= 20)
	{
		new ban_time = gettime() + (5 * 86400), query[512], PlayerIP[16], giveplayer[24];
		GetPlayerIp(playerid, PlayerIP, sizeof(PlayerIP));
		GetPlayerName(playerid, giveplayer, sizeof(giveplayer));
		AccountData[playerid][pWarn] = 0;
			//SetPlayerPosition(playerid, 227.46, 110.0, 999.02, 360.0000, 10);
		BanPlayerMSG(playerid, playerid, "20 Total Warning", true);
		SendClientMessageToAllEx(COLOR_RED, "Server: "GREY2_E"Player %s(%d) has been automatically banned permanently from the server. [Reason: 20 Total Warnings]", giveplayer, playerid);

		mysql_format(g_SQL, query, sizeof(query), "INSERT INTO banneds(name, ip, admin, reason, ban_date, ban_expire) VALUES ('%s', '%s', 'Server Ban', '20 Total Warning', %i, %d)", giveplayer, PlayerIP, gettime(), ban_time);
		mysql_tquery(g_SQL, query);
		KickEx(playerid);
	}

    if(AccountData[playerid][pWarehouse] > 0)
    {
        if(AccountData[playerid][pWarehouseTime] != 0 && AccountData[playerid][pWarehouseTime] <= gettime())
        {
            new zquery[400];
            SendCustomMessage(playerid, "Warehouse", ""WHITE"The validity period of the warehouse has expired, all goods in the warehouse will be lost.");
            AccountData[playerid][pWarehouseTime] = 0;
            AccountData[playerid][pWarehouse] = 0;
            for (new ai = 0; ai != MAX_WAREHOUSE_STORAGE; ai ++)
            {
                WareHouse[playerid][ai][cItemExists] = false;
                WareHouse[playerid][ai][cItemModel] = 0;
                WareHouse[playerid][ai][cItemQuantity] = 0;
            }
            format(zquery, 400, "DELETE FROM `warehouse` WHERE `ID` = '%d'", AccountData[playerid][pID]);
	        mysql_tquery(g_SQL, zquery);
        }
    }

    // Report
    if(reportDelay[playerid])
    {
        if(--reportDelay[playerid] == 0)
            InfoMsg(playerid, "You can do '~y~/report~w~' again to report something.");
    }

    if(askDelay[playerid] > 0) {
		askDelay[playerid]--;
	}

	return 1;
}

ptask playerTimer[1000](playerid)
{
    if((!AccountData[playerid][IsLoggedIn]) || AccountData[playerid][pKicked])
        return 0;

	if(!AccountData[playerid][pAFK] || !AccountData[playerid][pAFK])
	{
		AccountData[playerid][pPaycheck] ++;

		AccountData[playerid][pSeconds] ++, AccountData[playerid][pCurrSeconds] ++;
		if(AccountData[playerid][pOnDuty] >= 1)
		{
			AccountData[playerid][pOnDutyTime]++;
		}
		if(AccountData[playerid][pTaxiDuty] >= 1)
		{
			AccountData[playerid][pTaxiTime]++;
		}
		if(AccountData[playerid][pSeconds] == 60)
		{
			new scoremath = ((AccountData[playerid][pLevel])*5);

			AccountData[playerid][pMinutes]++, AccountData[playerid][pCurrMinutes] ++;
			AccountData[playerid][pSeconds] = 0, AccountData[playerid][pCurrSeconds] = 0;

			switch(AccountData[playerid][pMinutes])
			{
				case 20:
				{
					if(AccountData[playerid][pBooster] == 1)
					{
						AddPlayerSalary(playerid, "Bonus Boost ( RP Booster )", 200);
						AccountData[playerid][pLevelUp] += 1;
					}
					Info(playerid, "Jika anda pingsan dan tidak ada medis gunakan {FFFF00}/dokterlokal");
				}
				case 40:
				{
					if(AccountData[playerid][pBooster] == 1)
					{
						AccountData[playerid][pPaycheck] = 3601;
					}
					if(AccountData[playerid][pPaycheck] >= 3600)
					{
						Info(playerid, "Time to pick up the paycheck!");
						Servers(playerid, "{ffff00}please go to the nearest bank or ATM to collect your paycheck.");
						PlayerPlaySound(playerid, 1139, 0.0, 0.0, 0.0);
					}
				}
				case 60:
				{
					if(AccountData[playerid][pPaycheck] >= 3600)
					{
						Info(playerid, "Time to pick up the paycheck!");
						Servers(playerid, "{ffff00}please go to the nearest bank or ATM to collect your paycheck.");
						PlayerPlaySound(playerid, 1139, 0.0, 0.0, 0.0);
					}

					AccountData[playerid][pHours] ++;
					AccountData[playerid][pMinutes] = 0;
					if(AccountData[playerid][pVip] == 0) AccountData[playerid][pLevelUp] += 1;
					if(AccountData[playerid][pVip] == 1) AccountData[playerid][pLevelUp] += 1;
	                if(AccountData[playerid][pVip] == 2) AccountData[playerid][pLevelUp] += 2;
	                if(AccountData[playerid][pVip] == 3) AccountData[playerid][pLevelUp] += 3;
	                if(AccountData[playerid][pVip] == 4) AccountData[playerid][pLevelUp] += 4;

					if(AccountData[playerid][pLevelUp] >= scoremath)
					{
						AccountData[playerid][pLevel] += 1;
						AccountData[playerid][pHours] ++;
						SetPlayerScore(playerid, AccountData[playerid][pLevel]);
						ShowDiplay(playerid, "EXP", sprintf("~g~New level unlocked~n~w~Now you're level ~r~%d", AccountData[playerid][pLevel]), 4);
					}
				}
			}
			if(AccountData[playerid][pCurrMinutes] == 60)
			{
				AccountData[playerid][pCurrMinutes] = 0;
				AccountData[playerid][pCurrHours] ++;
			}
		}
	}
	return 1;
}

task Timers[1000]() {

	new string[180];
	foreach(Player, i) {
		// AdmBot - Kick
		if(GetPlayerState(i) == PLAYER_STATE_DRIVER && !IsAPlane(GetPlayerVehicleID(i)))
		{
			new speed = Carspeed(GetPlayerVehicleID(i));
			if(speed > 400 && AccountData[i][pAdmin] < 1 && !IsPlayerInArea(i, -3000, -2274.5, -1776, -859.5))
			{
				if(GetVehicleModel(i) == 522 && speed < 250)
					continue;

				if(CheckAdmin(i, 1))
				{
					format(string, sizeof(string), "%s(%d) is suspected of using Speed-Hack (vehicle %s, speed %d)", GetName(i), i, g_arrVehicleNames[GetVehicleModel(GetPlayerVehicleID(i))-400], speed);
					if(GetPVarInt(i, "Cover") == 0) SendAdminMessage(COLOR_WARNING, string,1);
				}
			}
		}
	}
	return 1;
}

ptask Player_WeaponScore[1000](playerid)
{
    // Weapon System
    if (GetPlayerWeapon(playerid) > 1 && (AccountData[playerid][pHoldWeapon] > 0))
    {
        SetPlayerArmedWeapon(playerid, WEAPON_FIST);
    }

 	if(AccountData[playerid][pLevel] < 2)
 	{
		if(GetPlayerWeapon(playerid) == 10)//id 25 sama dengan senjata shotgun
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 11)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 12)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 13)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 14)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 15)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 16)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
        if(GetPlayerWeapon(playerid) == 17)//id 38 sama dengan senjata minigun
		{
			ResetPlayerWeapons(playerid);
		   	Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 18)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 19)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 20)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 21)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 22)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 23)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 24)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 25)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 26)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 27)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 28)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 29)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 30)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 32)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 32)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 33)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 34)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 35)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 36)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 37)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 38)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 39)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
		if(GetPlayerWeapon(playerid) == 40)
		{
			ResetPlayerWeapons(playerid);
		    Kick(playerid);
		}
	}
	return 1;
}

ptask PlayerVehicleUpdate[200](playerid)
{
	new vehicleid = GetPlayerVehicleID(playerid);
	if(IsValidVehicle(vehicleid))
	{
		if(!GetEngineStatus(vehicleid) && IsEngineVehicle(vehicleid))
		{
			SwitchVehicleEngine(vehicleid, false);
		}
		if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
		{
			// new Float:fHealth;
			// GetVehicleHealth(vehicleid, fHealth);
			// if(IsValidVehicle(vehicleid) && fHealth <= 250.0)
			// {
			// 	SetValidVehicleHealth(vehicleid, 250.0);
			// 	SwitchVehicleEngine(vehicleid, false);
			// 	ErrorMsg(playerid, "Mesin kendaraan anda rusak, segera perbaiki");
			// }
		}
		if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
		{
			if(AccountData[playerid][pHBEMode] == 1)
			{
			    static Float:fDamage, Float:Vfuel, fFuel, Float:x, Float:y, Float:z, Float:rz, tempstr[32],
			    time[3], hours, minutes, seconds, Float:gigijln;
			    gettime(hours, minutes, seconds);

				fFuel = GetVehicleFuel(vehicleid);
				GetVehicleHealth(vehicleid, fDamage);

				if(fDamage <= 350) fDamage = 0;
				else if(fDamage > 5000) fDamage = 5000;
				
				fFuel = GetVehicleFuel(vehicleid);
				if(fFuel < 0) fFuel = 0;
				else if(fFuel > 1000) fFuel = 1000;
                
				new Float: SpeedBarVeh;
				SpeedBarVeh = GetVehicleSpeed(vehicleid) * 37.0/200;
				PlayerTextDrawTextSize(playerid, SPEDONEWTD[playerid][0], SpeedBarVeh, 7.5);
				PlayerTextDrawShow(playerid, SPEDONEWTD[playerid][0]);

				new Float: FuelBARVeh;
				FuelBARVeh = fFuel * 37.0/1000;
				PlayerTextDrawTextSize(playerid, SPEDONEWTD[playerid][1], FuelBARVeh, 7.5);
				PlayerTextDrawShow(playerid, SPEDONEWTD[playerid][1]);

				new Float: HealthBarVeh;
				HealthBarVeh = fDamage * 37.0/5000;
				PlayerTextDrawTextSize(playerid, SPEDONEWTD[playerid][2], HealthBarVeh, 7.5);
				PlayerTextDrawShow(playerid, SPEDONEWTD[playerid][2]);
                
				new str[64];
				format(str, sizeof(str), "%.0fKMH", GetVehicleSpeed(vehicleid));
				PlayerTextDrawSetString(playerid, SPEDONEWTD[playerid][3], str);

				return 1;
			}
		}
	}
	return 1;
}

ptask InformasiPlayerUpdate[999](playerid)
{
	new string[256], fac[24], Jobs[256];
	if(AccountData[playerid][pFaction] == 1)
	{
		fac = "SAPD";
	}
	else if(AccountData[playerid][pFaction] == 2)
	{
		fac = "SAFD";
	}
	else if(AccountData[playerid][pFaction] == 3)
	{
		fac = "SAMD";
	}
	else if(AccountData[playerid][pFaction] == 4)
	{
		fac = "News";
	}
	else if(AccountData[playerid][pFaction] == 5)
	{
		fac = "Lounge";
	}
	else if(AccountData[playerid][pFaction] == 6)
	{
		fac = "Maxim";
	}
	else if(AccountData[playerid][pFaction] == 7)
	{
		fac = "Mechanic";
	}
	else
	{
		fac = "Citizen";
	}

	if(AccountData[playerid][pDutyMilk] == 1)
	{
		Jobs = "Milk Squeezer";
	}
	else if(AccountData[playerid][pDutyMiner] == 1)
	{
		Jobs = "Miner";
	}
	else if(AccountData[playerid][pDutyTailor] == 1)
	{
		Jobs = "Tailor";
	}
	else if(AccountData[playerid][pDutyBox] == 1)
	{
		Jobs = "Cleaning Service";
	}
	else if(AccountData[playerid][pDutyBus] == 1)
	{
		Jobs = "Bus Driver";
	}
	else if(AccountData[playerid][pDutyPLN] == 1)
	{
		Jobs = "Electrician";
	}
	else if(AccountData[playerid][pDutyMinyak] == 1)
	{
		Jobs = "Oil Man";
	}
	else
	{
		Jobs = "Freelane";
	}

	format(string, sizeof(string), "ID : %d %s - %s", playerid, fac, Jobs);
	PlayerTextDrawSetString(playerid, InformasiPlayer[playerid][5], string);

	if(AccountData[playerid][pFPSDisplay] == 0)
	{
	    forex(i, 5)
		{
			TextDrawHideForPlayer(playerid, SHOWFPS[i]);
		}
	    forex(i, 3)
		{
			PlayerTextDrawHide(playerid,  SHOWFPSDISPLAY[playerid][i]);
		}
	}
	else if(AccountData[playerid][pFPSDisplay] == 1)
	{
	    forex(i, 5)
		{
			TextDrawShowForPlayer(playerid, SHOWFPS[i]);
		}
	    forex(i, 3)
		{
			PlayerTextDrawShow(playerid,  SHOWFPSDISPLAY[playerid][i]);
		}
	}
	new dayfps[256];
    format(dayfps, sizeof(dayfps), "FPS_:_%d", GetPlayerFPS(playerid));
    PlayerTextDrawSetString(playerid, SHOWFPSDISPLAY[playerid][0], dayfps);
    format(dayfps, sizeof(dayfps), "PING_:_%dMS", GetPlayerPing(playerid));
    PlayerTextDrawSetString(playerid, SHOWFPSDISPLAY[playerid][1], dayfps);
    format(dayfps, sizeof(dayfps), sprintf("PL_:_%.2f%", NetStats_PacketLossPercent(playerid)));
    PlayerTextDrawSetString(playerid, SHOWFPSDISPLAY[playerid][2], dayfps);
}

ptask PlayerMinuteUpdate[60000](playerid)
{
    // SideJob Delay
    if(pData[playerid][pBusDelay] > 0)
    {
        pData[playerid][pBusDelay] --;
        if(pData[playerid][pBusDelay] <= 0)
        {
            SendCustomMessage(playerid, "Delay", "Kamu dapat kembali bekerja sebagai pengemudi bus.");
            pData[playerid][pBusDelay] = 0;
        }
    }
    return 1;
}

ptask AntiCheatUpdate[1000](playerid)
{
	//Anti-Cheat Vehicle health hack
	for(new v, j = GetVehiclePoolSize(); v <= j; v++) if(GetVehicleModel(v))
    {
        new Float:health;
        GetVehicleHealth(v, health);
        if( (health > VehicleHealthSecurityData[v]) && VehicleHealthSecurity[v] == false)
        {
			if(GetPlayerVehicleID(playerid) == v)
			{
				new playerState = GetPlayerState(playerid);
				if(playerState == PLAYER_STATE_DRIVER)
				{
					SetValidVehicleHealth(v, VehicleHealthSecurityData[v]);
					SendClientMessageToAllEx(COLOR_RED, "Anti-Cheat: "GREY2_E"%s have been auto kicked for vehicle health hack!", AccountData[playerid][pName]);

					PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "vehicle health hack");
					PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
					forex(i, 24)
					{
						PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
					}
					SelectTextDraw(playerid, COLOR_BLUE);
					TogglePlayerControllable(playerid, 0);
					KickEx(playerid, 500);
				}
			}
        }
        if(VehicleHealthSecurity[v] == true)
        {
            VehicleHealthSecurity[v] = false;
        }
        VehicleHealthSecurityData[v] = health;
    }
	//Anti Armour Hacks
	new Float:A;
	GetPlayerArmour(playerid, A);
	if(A > 101)
	{
		SetArmour(playerid, 0);
		SendClientMessageToAllEx(COLOR_RED, "Anti-Cheat: "GREY2_E"%s(%i) has been auto kicked for armour hacks!", AccountData[playerid][pName], playerid);
		KickEx(playerid);
	}
	//Weapon AC
	if(AccountData[playerid][pSpawned] == 1)
    {
        if(GetPlayerWeapon(playerid) != AccountData[playerid][pWeapon])
        {
            AccountData[playerid][pWeapon] = GetPlayerWeapon(playerid);

            if(AccountData[playerid][pWeapon] >= 1 && AccountData[playerid][pWeapon] <= 45 && AccountData[playerid][pWeapon] != 40 && AccountData[playerid][pWeapon] != 2 && AccountData[playerid][pGuns][g_aWeaponSlots[AccountData[playerid][pWeapon]]] != GetPlayerWeapon(playerid))
            {
                SendAdminMessage(COLOR_RED, "%s(%d) has possibly used weapon hacks (%s), Please to check /spec this player first!", AccountData[playerid][pName], playerid, ReturnWeaponName(AccountData[playerid][pWeapon]));
                SetWeapons(playerid); //Reload old weapons
				SendClientMessageToAllEx(COLOR_RED, "Anti-Cheat: "GREY2_E"%s has possibly used weapon hacks!", AccountData[playerid][pName]);

				PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "vehicle health hack");
				PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
				forex(i, 24)
				{
					PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
				}
				SelectTextDraw(playerid, COLOR_BLUE);
				TogglePlayerControllable(playerid, 0);
				KickEx(playerid, 500);
            }
        }
    }
	//Weapon Atth
	if(NetStats_GetConnectedTime(playerid) - WeaponTick[playerid] >= 250)
	{
		static weaponid, ammo, objectslot, count, index;

		for (new i = 2; i <= 7; i++) //Loop only through the slots that may contain the wearable weapons
		{
			GetPlayerWeaponData(playerid, i, weaponid, ammo);
			index = weaponid - 22;

			if (weaponid && ammo && !WeaponSettings[playerid][index][Hidden] && IsWeaponWearable(weaponid) && EditingWeapon[playerid] != weaponid)
			{
				objectslot = GetWeaponObjectSlot(weaponid);

				if (GetPlayerWeapon(playerid) != weaponid)
					SetPlayerAttachedObject(playerid, objectslot, GetWeaponModel(weaponid), WeaponSettings[playerid][index][Bone], WeaponSettings[playerid][index][Position][0], WeaponSettings[playerid][index][Position][1], WeaponSettings[playerid][index][Position][2], WeaponSettings[playerid][index][Position][3], WeaponSettings[playerid][index][Position][4], WeaponSettings[playerid][index][Position][5], 1.0, 1.0, 1.0);

				else if (IsPlayerAttachedObjectSlotUsed(playerid, objectslot)) RemovePlayerAttachedObject(playerid, objectslot);
			}
		}
		for (new i = 4; i <= 8; i++) if (IsPlayerAttachedObjectSlotUsed(playerid, i))
		{
			count = 0;

			for (new j = 22; j <= 38; j++) if (PlayerHasWeapon(playerid, j) && GetWeaponObjectSlot(j) == i)
				count++;

			if(!count) RemovePlayerAttachedObject(playerid, i);
		}
		WeaponTick[playerid] = NetStats_GetConnectedTime(playerid);
	}
	return 1;
}

ptask AfkSistem[1000](playerid)
{
    // AFK System
    if(AccountData[playerid][pAFK])
	{
        if(AccountData[playerid][pAFKTime] < 120)
        {
            SetPlayerChatBubble(playerid, sprintf(""GREEN"Melamun Cik "WHITE"%d seconds.", AccountData[playerid][pAFKTime]), X11_RED, 10.0, 2000);
        }
        else
        {
            SetPlayerChatBubble(playerid, sprintf(""GREEN"Melamun Cik "WHITE"%d minutes.", AccountData[playerid][pAFKTime]/60), X11_RED, 10.0, 2000);
        }
        if(GetPlayerAnimationIndex(playerid) == 1275 || GetPlayerAnimationIndex(playerid) == 1189)
        {
            new type = random(1);
            switch(type)
            {
                case 0: ApplyAnimation(playerid, "PLAYIDLES", "SHIFT", 4.1, false, false, false, false, 0, false);
                case 1: ApplyAnimation(playerid, "GANGS", "Invite_No", 4.1, false, false, false, false, 0, false);
            }
        }
    }
	return 1;
}

ptask PlayerUpdate[999](playerid)
{
    if(AccountData[playerid][TempatHealing])
    {
        stresstimer[playerid] = SetTimerEx("StressBerkurang", 20000, true, "d", playerid);
    }
    if(AccountData[playerid][pBladder] <= 15)
    {
        AccountData[playerid][TempatHealing] = false;
        KillTimer(stresstimer[playerid]);
    }

	if(AccountData[playerid][pJail] <= 0)
	{
		if(AccountData[playerid][pHunger] > 100)
		{
			AccountData[playerid][pHunger] = 100;
		}
		if(AccountData[playerid][pHunger] < 0)
		{
			AccountData[playerid][pHunger] = 0;
		}
		if(AccountData[playerid][pEnergy] > 100)
		{
			AccountData[playerid][pEnergy] = 100;
		}
		if(AccountData[playerid][pEnergy] < 0)
		{
			AccountData[playerid][pEnergy] = 0;
		}
		if(AccountData[playerid][pBladder] > 100)
		{
			AccountData[playerid][pBladder] = 100;
		}
		if(AccountData[playerid][pBladder] < 0)
		{
			AccountData[playerid][pBladder] = 0;
		}
		if(pData[playerid][pHealth] > 100)
		{
			SetHealth(playerid, 100);
		}
		if(pData[playerid][pHealth] < 0)
		{
			SetHealth(playerid, 0);
		}
		if(pData[playerid][pArmour] > 100)
		{
			SetArmour(playerid, 100);
		}
		if(pData[playerid][pArmour] < 0)
		{
			SetArmour(playerid, 0);
		}
	}

	if(pData[playerid][pArrest] <= 0)
	{
		if(pData[playerid][pHunger] > 100)
		{
			pData[playerid][pHunger] = 100;
		}
		if(pData[playerid][pHunger] < 0)
		{
			pData[playerid][pHunger] = 0;
		}
		if(pData[playerid][pBladder] > 100)
		{
			pData[playerid][pBladder] = 100;
		}
		if(pData[playerid][pBladder] < 0)
		{
			pData[playerid][pBladder] = 0;
		}
		if(pData[playerid][pEnergy] > 100)
		{
			pData[playerid][pEnergy] = 100;
		}
		if(pData[playerid][pEnergy] < 0)
		{
			pData[playerid][pEnergy] = 0;
		}
		if(pData[playerid][pHealth] > 100)
		{
			SetHealth(playerid, 100);
		}
		if(pData[playerid][pHealth] < 0)
		{
			SetHealth(playerid, 0);
		}
		if(pData[playerid][pArmour] > 100)
		{
			SetArmour(playerid, 100);
		}
		if(pData[playerid][pArmour] < 0)
		{
			SetArmour(playerid, 0);
		}
	}

	if(pData[playerid][pAdminDuty] == 1)
	{
		if(pData[playerid][pHealth] > 100)
		{
			SetHealth(playerid, 100);
		}
		if(pData[playerid][pHealth] < 0)
		{
			SetHealth(playerid, 0);
		}
		if(pData[playerid][pArmour] > 100)
		{
			SetArmour(playerid, 100);
		}
		if(pData[playerid][pArmour] < 0)
		{
			SetArmour(playerid, 0);
		}
	}

	if(AccountData[playerid][pInjured] == 0 && AccountData[playerid][pGender] != 0) //Pengurangan Data
	{
		if(++ AccountData[playerid][pHungerTime] >= 150)
        {
        	if(AccountData[playerid][pHunger] > 0)
            {
                AccountData[playerid][pHunger]--;
            }
            else if(AccountData[playerid][pHunger] <= 10)
            {
            	new Float:hp;
                //AccountData[playerid][pHunger]--;
                Info(playerid, "Kamu Sedang Lapar,Segeralah Makan.");
                GetPlayerHealth(playerid, hp);
                SetPlayerDrunkLevel(playerid, 2200);
                SetPlayerHealth(playerid, hp - 3);
            }
            AccountData[playerid][pHungerTime] = 0;
        }
        if(++ AccountData[playerid][pEnergyTime] >= 120)
        {
            if(AccountData[playerid][pEnergy] > 0)
            {
                AccountData[playerid][pEnergy]--;
            }
            else if(AccountData[playerid][pEnergy] <= 15)
            {
                new Float:hp;
				GetPlayerHealth(playerid, hp);
          		Info(playerid, "Kamu Sedang Haus,Segeralah Minum.");
          		SetPlayerHealth(playerid, hp - 2);
          		SetPlayerDrunkLevel(playerid, 2200);
            }
            AccountData[playerid][pEnergyTime] = 0;
        }
        if(++ AccountData[playerid][pBladderTime] >= 150)
        {
            if(AccountData[playerid][pBladder] < 97)
            {
                AccountData[playerid][pBladder]++;
            }
            else if(AccountData[playerid][pBladder] >= 90)
            {
                new Float:hp;
				GetPlayerHealth(playerid, hp);
          		Info(playerid, "Kamu Sedang Stress,Pergi Ketempat Healing atau Minum Pil.");
          		SetPlayerHealth(playerid, hp - 1);
          		SetPlayerDrunkLevel(playerid, 2200);
            }
            AccountData[playerid][pBladderTime] = 0;
        }
	}
	return 1;
}

ptask JailSistemUpdate[1000](playerid)
{
	//Jail Player
	if(AccountData[playerid][pJail] > 0)
	{
		if(AccountData[playerid][pJailTime] > 0)
		{
			AccountData[playerid][pJailTime]--;
			ShowDiplay(playerid, "Jail", sprintf("Kamu memiliki ~b~%d detik~w~ waktu penjara yang tersisa.", AccountData[playerid][pJailTime]), 4);
		}
		else
		{
			AccountData[playerid][pJail] = 0;
			AccountData[playerid][pJailTime] = 0;
			//SpawnPlayer(playerid);
			SetPlayerPositionEx(playerid, 652.8148,-1491.9175,17.1037, 89.69, 2000);
			SetPlayerInterior(playerid, 0);
			SetPlayerVirtualWorld(playerid, 0);
			SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
			SendClientMessageToAllEx(COLOR_RED, ""SERVER_BOT" "GREY2_E" %s(%d) have been un-jailed by the server. (times up)", AccountData[playerid][pName], playerid);
		}
	}
	//Arreset Player
	if(AccountData[playerid][pArrest] > 0)
	{
		if(AccountData[playerid][pArrestTime] > 0)
		{
			AccountData[playerid][pArrestTime]--;
			ShowDiplay(playerid, "Arrest", sprintf("Kamu memiliki ~b~%d detik~w~ waktu penjara yang tersisa.", AccountData[playerid][pArrestTime]), 4);
		}
		else
		{
			AccountData[playerid][pArrest] = 0;
			AccountData[playerid][pArrestTime] = 0;
			//SpawnPlayer(playerid);
			SetPlayerPositionEx(playerid, 652.8148,-1491.9175,17.1037, 89.69, 2000);
			SetPlayerInterior(playerid, 0);
			SetPlayerVirtualWorld(playerid, 0);
			SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
			Info(playerid, "You have been auto release. (times up)");
		}
	}
	return 1;
}

ptask HbeUpdatePlayer[999](playerid)
{
    if(AccountData[playerid][pHBEMode] == 1 || IsPlayerConnected(playerid))
    {
	    if(AccountData[playerid][pShowHbe] == 1)
	    {
		    if(AccountData[playerid][pHunger] > 100) AccountData[playerid][pHunger] = 100;
		    else if(AccountData[playerid][pHunger] < 0) AccountData[playerid][pHunger] = 0;
		    if(AccountData[playerid][pEnergy] > 100) AccountData[playerid][pEnergy] = 100;
		    else if(AccountData[playerid][pEnergy] < 0) AccountData[playerid][pEnergy] = 0;
		    if(AccountData[playerid][pBladder] > 100) AccountData[playerid][pBladder] = 100;
		    else if(AccountData[playerid][pBladder] < 0) AccountData[playerid][pBladder] = 0;

			new Float:bardarah, Float: darah, Float:armor, Float:bararmor, Float:barstress, Float:barthirst, Float:barhunger;
			GetPlayerHealth(playerid, darah);
			GetPlayerArmour(playerid, armor);

			bardarah = darah * 41.0/100;
			PlayerTextDrawTextSize(playerid, HBETAXTD[playerid][0], bardarah, 6.5);
			PlayerTextDrawShow(playerid, HBETAXTD[playerid][0]);

			bararmor = armor * 41.0/100;
			PlayerTextDrawTextSize(playerid, HBETAXTD[playerid][1], bararmor, 6.5);
			PlayerTextDrawShow(playerid, HBETAXTD[playerid][1]);

			barhunger = AccountData[playerid][pHunger] * 8.0/100;
			PlayerTextDrawTextSize(playerid, HBETAXTD[playerid][2], barhunger, 5.0);
			PlayerTextDrawShow(playerid, HBETAXTD[playerid][2]);

			barthirst = AccountData[playerid][pEnergy] * 8.0/100;
			PlayerTextDrawTextSize(playerid, HBETAXTD[playerid][3], barthirst, 5.0);
			PlayerTextDrawShow(playerid, HBETAXTD[playerid][3]);

			barstress = AccountData[playerid][pBladder] * 8.0/100;
			PlayerTextDrawTextSize(playerid, HBETAXTD[playerid][4], barstress, 5.0);
			PlayerTextDrawShow(playerid, HBETAXTD[playerid][4]);
		}
    }
    return 1;
}

ptask UpdateStringPlyer[1000](playerid) {

	new string[560];
	format(string, sizeof(string), "%d", playerid);
	PlayerTextDrawSetString(playerid, StatsPhone[playerid][31], string);

	format(string, sizeof(string), "%d", AccountData[playerid][pPhone]);
	PlayerTextDrawSetString(playerid, StatsPhone[playerid][32], string);
	format(string, sizeof(string), "Your Number : %d", AccountData[playerid][pPhone]);
	PlayerTextDrawSetString(playerid, KontakHp[playerid][37], string);

	format(string, sizeof(string), "%d", AccountData[playerid][pTaxiDuty]);
	PlayerTextDrawSetString(playerid, MaximHp[playerid][52], string);

	format(string, sizeof(string), "$%s", FormatMoney(GetMoney(playerid)));
	PlayerTextDrawSetString(playerid, StatsPhone[playerid][33], string);

	format(string, sizeof (string),"$%s", FormatMoney(AccountData[playerid][pBankMoney]));
	PlayerTextDrawSetString(playerid, StatsPhone[playerid][34], string);
	format(string, sizeof (string),"$%s", FormatMoney(AccountData[playerid][pBankMoney]));
	PlayerTextDrawSetString(playerid, BankHp[playerid][43], string);

	format(string, sizeof(string), "%d", AccountData[playerid][pBankRek]);
	PlayerTextDrawSetString(playerid, StatsPhone[playerid][35], string);
	format(string, sizeof(string), "%d", AccountData[playerid][pBankRek]);
	PlayerTextDrawSetString(playerid, BankHp[playerid][42], string);

	format(string, sizeof(string), "%s", GetJobName(AccountData[playerid][pJob]));
	PlayerTextDrawSetString(playerid, StatsPhone[playerid][37], string);

	format(string, sizeof(string), "%s", GetJobName(AccountData[playerid][pJob2]));
	PlayerTextDrawSetString(playerid, StatsPhone[playerid][38], string);

	format(string, sizeof(string), "Hi, %s", AccountData[playerid][pName]);
	PlayerTextDrawSetString(playerid, BankHp[playerid][46], string);
	format(string, sizeof(string), "Hi, %s", AccountData[playerid][pName]);
	PlayerTextDrawSetString(playerid, MaximHp[playerid][46], string);
	format(string, sizeof(string), "Hi, %s", AccountData[playerid][pName]);
	PlayerTextDrawSetString(playerid, KontakHp[playerid][38], string);
	format(string, sizeof(string), "Hi, %s", AccountData[playerid][pName]);
	PlayerTextDrawSetString(playerid, XHP[playerid][38], string);

	format(string, sizeof(string), "Your Name X : %s", pData[playerid][pTwittername]);
	PlayerTextDrawSetString(playerid, XHP[playerid][37], string);

	format(string, sizeof(string), sprintf("%d", pData[playerid][pInjuredTime]));
	PlayerTextDrawSetString(playerid, DeathScreen[playerid][15], string);

	//Money
	format(string, sizeof(string), "$%s", FormatMoney(GetMoney(playerid)));
	PlayerTextDrawSetString(playerid, MoneyDisplay[playerid][0], string);
	format(string, sizeof (string),"$%s", FormatMoney(AccountData[playerid][pBankMoney]));
	PlayerTextDrawSetString(playerid, MoneyDisplay[playerid][1], string);

	//ATM
	new AtmInfo[560];
	format(AtmInfo, sizeof (AtmInfo),"$%s", FormatMoney(pData[playerid][pBankMoney]));
	PlayerTextDrawSetString(playerid, ATMGrand[playerid][23], AtmInfo);
	format(AtmInfo, sizeof (AtmInfo),"Hello Welcome Back, %s", GetName(playerid));
	PlayerTextDrawSetString(playerid, ATMGrand[playerid][25], AtmInfo);
	format(AtmInfo, sizeof(AtmInfo), "$%s", FormatMoney(GetMoney(playerid)));
	PlayerTextDrawSetString(playerid, ATMGrand[playerid][37], AtmInfo);
	format(AtmInfo, sizeof(AtmInfo), "%d", AccountData[playerid][pBankRek]);
	PlayerTextDrawSetString(playerid, ATMGrand[playerid][24], AtmInfo);

	//Fleeca
	format(AtmInfo, sizeof (AtmInfo),"$%s", FormatMoney(pData[playerid][pBankMoney]));
	PlayerTextDrawSetString(playerid, FleecaBigGrand[playerid][18], AtmInfo);
	format(AtmInfo, sizeof (AtmInfo),"Hello Welcome Back, %s", GetName(playerid));
	PlayerTextDrawSetString(playerid, FleecaBigGrand[playerid][8], AtmInfo);
	format(AtmInfo, sizeof(AtmInfo), "$%s", FormatMoney(GetMoney(playerid)));
	PlayerTextDrawSetString(playerid, FleecaBigGrand[playerid][20], AtmInfo);
	format(AtmInfo, sizeof(AtmInfo), "%d", AccountData[playerid][pBankRek]);
	PlayerTextDrawSetString(playerid, FleecaBigGrand[playerid][19], AtmInfo);

	foreach(new ii : Player)
	{
		if(playerid == pData[ii][pCall])
		{
			new string[256];
			format(string, sizeof(string), "%02d:%02d:%02d", JamCall[ii], MenitCall[ii], DetikCall[ii]);
			PlayerTextDrawSetString(ii, PanggilanMasuk[playerid][27], string);

			format(string, sizeof(string), "%02d:%02d:%02d", JamCall[ii], MenitCall[ii], DetikCall[ii]);
			PlayerTextDrawSetString(ii, SaatTelepon[playerid][27], string);

			format(string, sizeof(string), "%02d:%02d:%02d", JamCall[playerid], MenitCall[playerid], DetikCall[playerid]);
			PlayerTextDrawSetString(playerid, SaatTelepon[playerid][27], string);
		}
	}
	return 1;
}

ptask UpdateBusPlayer[1000](playerid)
{
	// Halte Bus
    if(IsPlayerWorkInBus(playerid) && IsBus(GetPlayerVehicleID(playerid)))
    {
        if(IsPlayerInRaceCheckpoint(playerid))
        {
            if(GetPlayerVehicleID(playerid) == pData[playerid][pKendaraanKerja])
            {
                if(--busCounter[playerid] == 0)
                {
                    SetBusCheckpointRoute(playerid);
                    return 1;
                }
                ShowDiplay(playerid, "Bus Stop", sprintf("~w~Waktu Tunggu: ~b~%02d detik", busCounter[playerid]), 8);
                PlayerPlaySound(playerid, 43000);
            }
        }
    }
    // Job Vehicle
    if(AccountData[playerid][pEnterJobVehicle] > 0)
    {
        AccountData[playerid][pEnterJobVehicle] --;
        new hours, seconds, minutes;
        GetElapsedTime(AccountData[playerid][pEnterJobVehicle], hours, minutes, seconds);
        ShowDiplay(playerid, "Bus Quit Enter", sprintf("~w~Bus_Akan_Respawn_Dalam ~p~%02d: menit %02d: detik", minutes, seconds));
        if(AccountData[playerid][pEnterJobVehicle] == 0)
        {
            if(IsPlayerWorkInBus(playerid))
            {
                InfoMsg(playerid, "Pekerjaan bus telah di batalkan karena kamu tidak masuk ke dalam bus");
                CancelBusProgress(playerid);
            }
            AccountData[playerid][pEnterJobVehicle] = 0;
        }
    }
    return 1;
}