
stock ShowDiplay(playerid, title[], desk[], time)
{
	new validtime = time*1000;

	if (AccountData[playerid][Notify])
	{
	    KillTimer(AccountData[playerid][CallNotify]);
	}
	PlayerTextDrawSetString(playerid, InfoDisplay[playerid][3], title);
	PlayerTextDrawSetString(playerid, InfoDisplay[playerid][4], desk);
	forex(i, 5)
	{
		PlayerTextDrawShow(playerid, InfoDisplay[playerid][i]);
	}	

    // PlayerPlaySound(playerid, 5203, 0.0, 0.0, 0.0);
	AccountData[playerid][Notify] = true;
	AccountData[playerid][CallNotify] = SetTimerEx("HideDisplayMessage", validtime, false, "d", playerid);
	return 1;
}

function HideDisplayMessage(playerid)
{
	if (!AccountData[playerid][Notify])
	    return 0;

	AccountData[playerid][Notify] = false;
	return HideDisplay(playerid);
}

stock HideDisplay(playerid)
{
	forex(i, 5)
	{
		PlayerTextDrawHide(playerid, InfoDisplay[playerid][i]);
	}	
	return 1;
}
