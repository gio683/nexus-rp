stock YDaySamp(playerid, string[], time)//Time in Sec.
{
	new validtime = time*1000;

	if (AccountData[playerid][Kontol])
	{
	    KillTimer(AccountData[playerid][Memek]);
	}
	PlayerTextDrawSetString(playerid, YBYDAYSAMP[playerid][18], string);
	forex(i, 19)
	{
		PlayerTextDrawShow(playerid, YBYDAYSAMP[playerid][i]);
	}	
    PlayerPlaySound(playerid, 1057 , 0.0, 0.0, 0.0);
	AccountData[playerid][Kontol] = true;
	AccountData[playerid][Memek] = SetTimerEx("HideMessageAje", validtime, false, "d", playerid);
	return 1;
}

function HideMessageAje(playerid)
{
	if (!AccountData[playerid][Kontol])
	    return 0;

	AccountData[playerid][Kontol] = false;
	return HideSemua(playerid);
}

stock HideSemua(playerid)
{
	forex(i, 19)
	{
		PlayerTextDrawHide(playerid, YBYDAYSAMP[playerid][i]);
	}			
	return 1;
}
