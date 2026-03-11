stock PersonInVehicles(vehicleid)
{
	foreach(new i : Player)
	{
	    if(IsPlayerInVehicle(i, vehicleid) && GetPlayerState(i) == PLAYER_STATE_DRIVER)
	    {
	        return 1;
		}
		if(vehicleid == pData[i][pTrailer]) 
		{
			if(IsValidVehicle(vehicleid))
				DestroyVehicle(vehicleid);
			pData[i][pTrailer] = 0;
		}
		if(vehicleid == pData[i][pKendaraanKerja]) 
		{
			if(IsValidVehicle(vehicleid))
				DestroyVehicle(vehicleid);
			pData[i][pKendaraanKerja] = 0;
		}											
	    if(AdminVehicle{i})
	    {
	        DestroyVehicle(i);
	        AdminVehicle{i} = false;
		}		
		ResetVehicle(vehicleid);	
	}
	return 0;
}

ptask InsuTimer[1000](playerid)
{
	if(insukeliling == true)
	{
		timerinsu -= 1;
	    new str[256];
	    format(str, sizeof(str), "Semua kendaran Pribadi akan masuk insurasi jika tidak di masuk ke Garasi Kota Dalam %d Menit %02d Detik", (timerinsu / 60) % 60, timerinsu % 60);
	    PlayerTextDrawSetString(playerid, AnsurasiKota[playerid][5], str);		
		if(timerinsu < 0)
		{
			//REMOVE VEHICEL PRIVATE
			foreach(new id : PVehicles)
			{
				if(PersonInVehicles(pvData[id][cVeh])) continue;
				if(pvData[id][cRent] == 0)
				{
					if(pvData[id][cOwner] > 0 && pvData[id][cClaim] == 0 && pvData[id][cPark] == -1)
					{
						pvData[id][cPark] = -1;
						// pvData[id][cParkh] = -1;
						pvData[id][cClaim] = 1;
					}
					if(pvData[id][cVeh] != INVALID_VEHICLE_ID)
						DestroyVehicle(pvData[id][cVeh]), pvData[id][cVeh] = INVALID_VEHICLE_ID;
				}
			}

			//REMOVE TEXTDRAW FROM DISPLAY
			foreach(new b : Player)
			{
				forex(a, 10)
				{
					PlayerTextDrawHide(b, AnsurasiKota[b][a]);
				}
			}
			SendClientMessageToAllEx(ARWIN, "[Asuransi]: Cleaning has been completed, please continue activities");
			insukeliling = false;
			StopAudioStreamForPlayer(playerid);
		}
	}
	return 1;
}

CMD:asuransikeliling(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 2)
	    return PermissionError(playerid);
	
	new seconds;
	if(sscanf(params, "d", seconds))
	    return SyntaxMsg(playerid, "/asuransikeliling [time]");

	if(seconds < 1 || seconds > 120)
		return ErrorMsg(playerid, "Time cannot be less than 20 or more than 120");

	if(insukeliling == true)
		return ErrorMsg(playerid, "Mobile insurance has been turned on, please wait until it finishes!");

	SendClientMessageToAllEx(ARWIN, "[AdmCmd]: "RED_E"%s "YELLOW"has activated mobile insurance in %d seconds.", AccountData[playerid][pAdminname], seconds);
	SendClientMessageToAllEx(ARWIN, "[Insurance]: Please get into your vehicle! Thank you");

	PlayAudioStreamForPlayer(playerid,"http://c.top4top.io/m_35966wut11.mp3");

	new str[256];
	insukeliling = true;
	timerinsu = seconds;
	foreach(new i : Player)
	{
		format(str, sizeof(str), "Semua kendaran Pribadi akan masuk insurasi jika tidak di masuk ke Garasi Kota Dalam %d Menit %02d Detik", (timerinsu / 60) % 60, timerinsu % 60);
		PlayerTextDrawSetString(i, AnsurasiKota[i][5], str);

	    forex(a, 10)
	    {
	        PlayerTextDrawShow(i, AnsurasiKota[i][a]);
	    }
	}
	return 1;
}