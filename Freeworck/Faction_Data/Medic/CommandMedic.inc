//CMD MEDIC
CMD:givelic(playerid, params[])
{
    if(!pData[playerid][pOnDuty])
        return Error(playerid, "You must on duty to give license.");

    if(pData[playerid][pFaction] != 3)
        return Error(playerid, "Kamu harus menjadi medical officer.");

    if(pData[playerid][pFactionRank] < 3)
        return Error(playerid,"Hanya rank 3-5 yang bisa menggunakan ini");

    if(IsPlayerConnected(playerid)) 
    {
        new name[24], otherid;
        if(sscanf(params, "us[24]d", otherid, name))
        {
            SyntaxMsg(playerid, "/givesehat [playerid] [name]");
            Usage(playerid, "/givesehat [playerid] [name]");
            Info(playerid, "Names: bpjs, htc");
            return 1;
        }
        if(otherid == INVALID_PLAYER_ID || otherid == playerid || !NearPlayer(playerid, otherid, 3.0))
            return Error(playerid, "Invalid playerid!");
            
        if(strcmp(name,"bpjs",true) == 0) 
        {

            if(pData[otherid][pBpjs] == 1)
                return ErrorMsg(playerid, "Player tersebut sudah memiliki bpjs license");

            pData[otherid][pBpjs] = 1;
            pData[otherid][pBpjsTime] = gettime() + (0);            
            Info(playerid, "Kamu berhasil memberikan %s bpjs license dengan masa berlaku Permanent", ReturnName(otherid));
            Info(otherid, "%s telah memberikanmu bpjs license dengan masa berlaku Permanent", ReturnName(playerid));
            ApplyAnimation(playerid, "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0);
            ApplyAnimation(otherid, "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0);
            Server_AddMoney(350);
            SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Memberikan Surat bpjs Kepada %s", ReturnName(playerid), ReturnName(otherid));            
        }
        else if(strcmp(name,"htc",true) == 0) 
        {
            
            if(pData[otherid][pSksLic] == 1)
                return ErrorMsg(playerid, "Player tersebut sudah memiliki htc license");

            pData[otherid][pSksLic] = 1;
            pData[otherid][pSksLicTime] = gettime() + (15 * 86400);
            Info(playerid, "Kamu berhasil memberikan %s htc license dengan masa berlaku 15 hari", ReturnName(otherid));
            Info(otherid, "%s telah memberikanmu htc license dengan masa berlaku 15 hari", ReturnName(playerid));
            ApplyAnimation(playerid, "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0);
            ApplyAnimation(otherid, "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0);
            Server_AddMoney(4000);
            SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Memberikan Surat sks Kepada %s", ReturnName(playerid));
        }                                               
    }   
    return 1;
}

CMD:loadinjured(playerid, params[])
{
    static
        seatid,
		otherid;

    if(pData[playerid][pFaction] != 3)
        return Error(playerid, "You must be part of a medical faction.");

    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/loadinjured [playerid/PartOfName]");

    if(otherid == INVALID_PLAYER_ID || !NearPlayer(playerid, otherid, 10.0))
        return Error(playerid, "Player tersebut tidak berada didekat mu.");

    if(otherid == playerid)
        return Error(playerid, "You can't load yourself into an ambulance.");

    if(!pData[otherid][pInjured])
        return Error(playerid, "That player is not injured.");
	
	if(!IsPlayerInAnyVehicle(playerid))
	{
	    Error(playerid, "You must be in a Ambulance to load patient!");
	    return true;
	}
		
	new i = GetPlayerVehicleID(playerid);
    if(GetVehicleModel(i) == 416)
    {
        seatid = GetAvailableSeat(i, 2);

        if(seatid == -1)
            return Error(playerid, "There is no room for the patient.");

        ClearAnimations(otherid);
        pData[otherid][pInjured] = 2;

        PutPlayerInVehicle(otherid, i, seatid);
        SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s opens up the ambulance and loads %s on the stretcher.", ReturnName(playerid), ReturnName(otherid));

        TogglePlayerControllable(otherid, 0);
        SetPlayerHealth(otherid, 100.0);
        Info(otherid, "You're injured ~r~now you're on ambulance.");
        return 1;
    }
    else Error(playerid, "You must be in an ambulance.");
    return 1;
}

CMD:dropinjured(playerid, params[])
{

    if(pData[playerid][pFaction] != 3)
        return Error(playerid, "You must be part of a medical faction.");
	new otherid;
    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/dropinjured [playerid/PartOfName]");

    if(otherid == INVALID_PLAYER_ID || !IsPlayerInVehicle(playerid, GetPlayerVehicleID(playerid)))
        return Error(playerid, "Player tersebut tidak berada didekat mu.");

    if(otherid == playerid)
        return Error(playerid, "You can't deliver yourself to the hospital.");

    if(pData[otherid][pInjured] != 2)
        return Error(playerid, "That player is not injured.");

    if(IsPlayerInRangeOfPoint(playerid, 5.0, 1182.6687,-1339.3773,13.6571))
    {
		RemovePlayerFromVehicle(otherid);
		ResetPlayerWeapons(otherid);
        Info(playerid, "You have delivered %s to the hospital.", ReturnName(otherid));
        Info(otherid, "You have recovered at the nearest hospital by officer %s.", ReturnName(playerid));
    }
    else Error(playerid, "You must be near a hospital deliver location.");
    return 1;
}

CMD:fteam(playerid, params[])
{
	if(pData[playerid][pFaction] != 3)
        return Error(playerid, "Kamu harus menjadi samd officer.");
	if(pData[playerid][pFactionRank] < 1)
		return Error(playerid, "Kamu harus memiliki peringkat tertinggi!");
		
	new duty[16], lstr[1024];
	format(lstr, sizeof(lstr), "Name\tRank\tStatus\tDuty Time\n");
	foreach(new i: Player)
	{
		if(pData[i][pFaction] == 3)
		{
			switch(pData[i][pOnDuty])
			{
				case 0:
				{
					duty = "Off Duty";
				}
				case 1:
				{
					duty = ""BLUE_E"On Duty";
				}
			}
			format(lstr, sizeof(lstr), "%s%s(%d)\t%s(%d)\t%s\t%d detik", lstr, pData[i][pName], i, GetFactionRank(i), pData[i][pFactionRank], duty, pData[i][pOnDutyTime]);
			format(lstr, sizeof(lstr), "%s\n", lstr);
		}
	}
	format(lstr, sizeof(lstr), "%s\n", lstr);
	ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "SAMD Online", lstr, "Close", "");
	return 1;
}

CMD:ems(playerid, params[])
{
	if(pData[playerid][pFaction] != 3)
        return Error(playerid, "Kamu harus menjadi samd officer.");
	
	foreach(new ii : Player)
	{
		if(pData[ii][pInjured])
		{
			SendClientMessageEx(playerid, COLOR_PINK2, "EMS Player: "WHITE_E"%s(id: %d)", ReturnName(ii), ii);
		}
	}
	Info(playerid, "/findems [id] to search injured player!");
	return 1;
}

CMD:findems(playerid, params[])
{
	if(pData[playerid][pFaction] != 3)
        return Error(playerid, "Kamu harus menjadi samd officer.");
		
	new otherid;
	if(sscanf(params, "u", otherid))
        return Usage(playerid, "/findems [playerid/PartOfName]");
	
	if(!IsPlayerConnected(otherid)) return Error(playerid, "Player is not connected");
	
	if(otherid == playerid)
        return Error(playerid, "You can't find yourself.");
	
	if(!pData[otherid][pInjured]) return Error(playerid, "You can't find a player that's not injured.");
	
	new Float:x, Float:y, Float:z;
	GetPlayerPos(otherid, x, y, z);
	SetPlayerCheckpoint(playerid, x, y, x, 4.0);
	pData[playerid][pFindEms] = otherid;
	Info(otherid, "SAMD Officer %s sedang menuju ke lokasi anda. harap tunggu!", ReturnName(playerid));
	return 1;
}

CMD:treatment(playerid, params[])
{
    if(pData[playerid][pFaction] != 3)
        return Error(playerid, "You must be a SAFD.");

    if(Inventory_Count(playerid, "Medical") < 1) return Error(playerid, "You need Medical.");      

    new otherid;
    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/treatment [playerid/PartOfName]");

    if(otherid == INVALID_PLAYER_ID || !NearPlayer(playerid, otherid, 5.0))
        return Error(playerid, "That player is disconnected or not near you.");

    if(otherid == playerid)
        return Error(playerid, "You can't treatment yourself.");

    Inventory_Remove(playerid, "Medical", 1);

    SetHealth(otherid, 100);

    SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s has treatment %s with medkit.", ReturnName2(playerid), ReturnName2(otherid));
    SamdInfo(otherid, "Officer %s has treatment your character.", ReturnName2(playerid));
    return 1;
}


CMD:rescue(playerid, params[])
{
    if(pData[playerid][pFaction] != 3)
        return Error(playerid, "You must be a SAFD.");
    
    if(Inventory_Count(playerid, "Medkit") < 1) return Error(playerid, "You Need A Medkit.");
    new otherid;
    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/rescue [playerid/PartOfName]");

    if(otherid == INVALID_PLAYER_ID || !NearPlayer(playerid, otherid, 5.0))
        return Error(playerid, "That player is disconnected or not near you.");

    if(otherid == playerid)
        return Error(playerid, "You Can't Rescue Yourself.");

    if(!pData[otherid][pInjured])
        return Error(playerid, "That Player Is Not Injured.");
    
    Inventory_Remove(playerid, "Medkit", 1);
    
    SetHealth(otherid, 50.0);
    AccountData[otherid][pInjured] = false;
    AccountData[otherid][pDead] = false;
    AccountData[otherid][pInjuredTime] = 0;
    pData[otherid][pSick] = 0;
    ClearAnimations(otherid);
    TogglePlayerControllable(otherid, 1);
    
    SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s Has Rescuered %s With Medkit", ReturnName2(playerid), ReturnName2(otherid));
    SamdInfo(otherid, "Officer %s Has Rescue Your character.", ReturnName2(playerid));
    return 1;
}

// CMD:rescue(playerid, params[])
// {
// 	if(pData[playerid][pFaction] != 3)
//         return Error(playerid, "Kamu harus menjadi samd officer.");
	
// 	if(pData[playerid][pMedkit] < 1) return Error(playerid, "You need medkit.");
// 	new otherid;
// 	if(sscanf(params, "u", otherid))
//         return Usage(playerid, "/rescue [playerid/PartOfName]");

//     if(otherid == INVALID_PLAYER_ID || !NearPlayer(playerid, otherid, 5.0))
//         return Error(playerid, "Player tersebut tidak berada didekat mu.");

//     if(otherid == playerid)
//         return Error(playerid, "You can't rescue yourself.");

//     if(!pData[otherid][pInjured])
//         return Error(playerid, "That player is not injured.");
	
// 	pData[playerid][pMedkit]--;
	
// 	SetHealth(otherid, 50.0);
//     pData[otherid][pInjured] = 0;
// 	pData[otherid][pHospital] = 0;
// 	pData[otherid][pSick] = 0;
//     ClearAnimations(otherid);
	
// 	SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s has rescuered %s with medkit tools.", ReturnName(playerid), ReturnName(otherid));
//     Info(otherid, "Officer %s has rescue your character.", ReturnName(playerid));
// 	return 1;
// }

// CMD:sellobat(playerid, params[])
// {
// 	if(!IsPlayerInRangeOfPoint(playerid, 3.0, 1430.44, 2.16,1000.92)) return Error(playerid, "You're not near in sell places.");

// 	if(pData[playerid][pObat] < 1)
// 		return Error(playerid, "Anda tidak memiliki Obat");

// 	ObatMyr += 1;
// 	pData[playerid][pObat] -= 1;
// 	Servers(playerid, "Anda berhasil menjual 1 Obat anda!");
// 	Server_Save();
// 	return 1;
// }

// CMD:mix(playerid, params[])
// {
// 	if(pData[playerid][pFaction] != 3)
//         return Error(playerid, "Kamu harus menjadi samd officer.");

//     if(IsPlayerInRangeOfPoint(playerid, 2.0, 1430.44, 2.16,1000.92))
//     {
//     	if(pData[playerid][pMedicine] < 4)
//     		return Error(playerid, "Anda harus memiliki 4 Medicine & 1 Marijuana");

//     	if(pData[playerid][pMarijuana] < 1)
//     		return Error(playerid, "Anda harus memiliki 4 Medicine & 1 Marijuana");

//     	TogglePlayerControllable(playerid, 0);
//     	Info(playerid, "Anda sedang memproduksi bahan makanan dengan 40 food!");
//     	ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
//     	pData[playerid][pProducting] = SetTimerEx("CreateObat", 1000, true, "id", playerid, 1);
//     	PlayerTextDrawSetString(playerid, ActiveTD[playerid], "Meracik...");
//     	PlayerTextDrawShow(playerid, ActiveTD[playerid]);
//     	ShowPlayerProgressBar(playerid, pData[playerid][activitybar]);
// 	}
// 	return 1;
// }

// CMD:salve(playerid, params[])
// {
// 	new Float:health;
// 	health = GetPlayerHealth(playerid, health);
// 	if(pData[playerid][pFaction] != 3)
//         return Error(playerid, "Kamu harus menjadi samd officer.");
	
// 	if(pData[playerid][pMedicine] < 1) return Error(playerid, "Kamu butuh Medicine.");
// 	new otherid;
// 	if(sscanf(params, "u", otherid))
//         return Usage(playerid, "/salve [playerid/PartOfName]");

//     if(otherid == INVALID_PLAYER_ID || !NearPlayer(playerid, otherid, 5.0))
//         return Error(playerid, "Player tersebut tidak berada didekat mu.");

//     if(otherid == playerid)
//         return Error(playerid, "Kamu tidak bisa mensalve dirimu sendiri.");

//     if(pData[otherid][pSick] == 0)
//         return Error(playerid, "Player itu tidak sakit.");
	
// 	pData[playerid][pMedicine]--;
	
// 	//SetHealth(otherid, 50.0);
//     //pData[otherid][pInjured] = 0;
// 	//pData[otherid][pHospital] = 0;
// 	SetPlayerHealth(playerid, health+50);
// 	pData[otherid][pHunger] += 20;
// 	pData[otherid][pEnergy] += 20;
// 	pData[otherid][pBladder] += 20;
// 	pData[otherid][pSick] = 0;
// 	pData[otherid][pSickTime] = 0;
//     ClearAnimations(otherid);
// 	SetPlayerDrunkLevel(otherid, 0);
	
// 	SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s has given medicine to %s with the right hand.", ReturnName(playerid), ReturnName(otherid));
//     Info(otherid, "Officer %s has resalve your sick character.", ReturnName(playerid));
// 	return 1;
// }

// CMD:healbone(playerid, params[])
// {
// 	new Float:health;
// 	health = GetPlayerHealth(playerid, health);
// 	if(pData[playerid][pFaction] != 3)
//         return Error(playerid, "Kamu harus menjadi samd officer.");
	
// 	if(pData[playerid][pMedicine] < 1) return Error(playerid, "Kamu butuh Medicine.");
// 	new otherid;
// 	if(sscanf(params, "u", otherid))
//         return Usage(playerid, "/healbone [playerid/PartOfName]");

//     if(otherid == INVALID_PLAYER_ID || !NearPlayer(playerid, otherid, 5.0))
//         return Error(playerid, "Player tersebut tidak berada didekat mu.");

//     if(otherid == playerid)
//         return Error(playerid, "Kamu tidak bisa memperbaiki kesehatan tulang dirimu sendiri.");
	
// 	pData[playerid][pMedicine]--;
	
// 	//SetHealth(otherid, 50.0);
//     //pData[otherid][pInjured] = 0;
// 	//pData[otherid][pHospital] = 0;
// 	SetPlayerHealth(playerid, health+50);
// 	pData[otherid][pHead] += 60;
// 	pData[otherid][pPerut] += 60;
// 	pData[otherid][pRHand] += 60;
// 	pData[otherid][pLHand] += 60;
// 	pData[otherid][pRFoot] += 60;
// 	pData[otherid][pLFoot] += 60;
// 	pData[otherid][pSickTime] = 0;
//     ClearAnimations(otherid);
// 	SetPlayerDrunkLevel(otherid, 0);
	
// 	SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s has given medicine to %s with the right hand.", ReturnName(playerid), ReturnName(otherid));
//     Info(otherid, "Officer %s has resalve your sick character.", ReturnName(playerid));
// 	return 1;
// }

CMD:sanaonline(playerid, params[])
{
	if(pData[playerid][pFaction] != 4)
        return Error(playerid, "Kamu harus menjadi sanew officer.");
	if(pData[playerid][pFactionRank] < 1)
		return Error(playerid, "Kamu harus memiliki peringkat tertinggi!");
		
	new duty[16], lstr[1024];
	format(lstr, sizeof(lstr), "Name\tRank\tStatus\tDuty Time\n");
	foreach(new i: Player)
	{
		if(pData[i][pFaction] == 4)
		{
			switch(pData[i][pOnDuty])
			{
				case 0:
				{
					duty = "Off Duty";
				}
				case 1:
				{
					duty = ""BLUE_E"On Duty";
				}
			}
			format(lstr, sizeof(lstr), "%s%s(%d)\t%s(%d)\t%s\t%d detik", lstr, pData[i][pName], i, GetFactionRank(i), pData[i][pFactionRank], duty, pData[i][pOnDutyTime]);
			format(lstr, sizeof(lstr), "%s\n", lstr);
		}
	}
	format(lstr, sizeof(lstr), "%s\n", lstr);
	ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "SANA Online", lstr, "Close", "");
	return 1;
}

CMD:broadcast(playerid, params[])
{
    if(pData[playerid][pFaction] != 4)
        return Error(playerid, "You must be part of a news faction.");

    //if(!IsSANEWCar(GetPlayerVehicleID(playerid)) || !IsPlayerInRangeOfPoint(playerid, 5, 255.63, 1757.39, 701.09))
    //    return Error(playerid, "You must be inside a news van or chopper or in sanew studio.");

    if(!pData[playerid][pBroadcast])
    {
        pData[playerid][pBroadcast] = true;

        SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s has started a news broadcast.", ReturnName(playerid));
        Servers(playerid, "You have started a news broadcast (use \"/bc [broadcast text]\" to broadcast).");
    }
    else
    {
        pData[playerid][pBroadcast] = false;

        foreach (new i : Player) if(pData[i][pNewsGuest] == playerid) 
		{
            pData[i][pNewsGuest] = INVALID_PLAYER_ID;
        }
        SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s has stopped a news broadcast.", ReturnName(playerid));
        Servers(playerid, "You have stopped the news broadcast.");
    }
    return 1;
}


CMD:bc(playerid, params[])
{
    if(pData[playerid][pFaction] != 4)
        return Error(playerid, "You must be part of a news faction.");

    if(isnull(params))
        return Usage(playerid, "/bc [broadcast text]");

    //if(!IsSANEWCar(GetPlayerVehicleID(playerid)) || !IsPlayerInRangeOfPoint(playerid, 5, 255.63, 1757.39, 701.09))
    //    return Error(playerid, "You must be inside a news van or chopper or in sanew studio.");

    if(!pData[playerid][pBroadcast])
        return Error(playerid, "You must be broadcasting to use this command.");

    if(strlen(params) > 64) {
        foreach (new i : Player) /*if(!pData[i][pDisableBC])*/ {
            SendClientMessageEx(i, COLOR_ORANGE, "[SANA] Reporter %s: %.64s", ReturnName(playerid), params);
            SendClientMessageEx(i, COLOR_ORANGE, "...%s", params[64]);
        }
    }
    else {
        foreach (new i : Player) /*if(!pData[i][pDisableBC])*/ {
            SendClientMessageEx(i, COLOR_ORANGE, "[SANA] Reporter %s: %s", ReturnName(playerid), params);
        }
    }
    return 1;
}    

forward CreateObat(playerid);
public CreateObat(playerid)
{
	if(!IsPlayerConnected(playerid)) return 0;
	if(pData[playerid][pProducting]) return 0;

	if(pData[playerid][pActivityTime] >= 100)
	{
		new bonus = RandomEx(80,100);
		GiveMoney(playerid, bonus);
		TogglePlayerControllable(playerid, 1);
		KillTimer(pData[playerid][pProducting]);
		pData[playerid][pActivityTime] = 0;
		HidePlayerProgressBar(playerid, pData[playerid][activitybar]);
		PlayerTextDrawHide(playerid, ActiveTD[playerid]);
		pData[playerid][pEnergy] -= 3;
		ClearAnimations(playerid);
	}
	else if(pData[playerid][pActivityTime] < 100)
	{
		pData[playerid][pActivityTime] += 5;
		SetPlayerProgressBarValue(playerid, pData[playerid][activitybar], pData[playerid][pActivityTime]);
		ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
	}
	return 1;
}


CMD:teriak(playerid, params[])
{
	if(AccountData[playerid][pEmergencyTime] >= gettime()) return Error(playerid, "Kamu harus menunggu %d menit untuk teriak kembali.", AccountData[playerid][pEmergencyTime] - gettime());
	if(pData[playerid][pInjured] != 1) return 1;
	{
		new Float:x, Float:y, Float:z;
		GetPlayerPos(playerid, x, y, z);
		InfoMsg(playerid, "Info: Sinyal kamu Sudah berasil di sampaikan Silakan Tunggu Ems Datang!");
		SendFactionMessage(3, COLOR_PINK2, "[EMERGENCY DOWN] "WHITE_E"%s [ID: %d] NOMER INI MENGIRIM SINYAL! Ph: ["GREEN_E"%d"WHITE_E"] | Location: %s", ReturnName(playerid), playerid, pData[playerid][pPhone], GetLocation(x, y, z));
		AccountData[playerid][pEmergencyTime] = gettime() + 300;
	}
	return 1;
}