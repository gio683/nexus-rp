ptask AFKCheck[1000](playerid)
{
	if((!AccountData[playerid][IsLoggedIn]) || AccountData[playerid][pKicked])
        return 0;

	if(AccountData[playerid][pInFish])
		return 0;

	new
	    Float:x,
	    Float:y,
	    Float:z,
	    Float:cx,
	    Float:cy,
	    Float:cz;

	GetPlayerPos(playerid, x, y, z);
	GetPlayerCameraPos(playerid, cx, cy, cz);

	if(AccountData[playerid][pAFKPos][0] == x && AccountData[playerid][pAFKPos][1] == y && AccountData[playerid][pAFKPos][2] == z && AccountData[playerid][pAFKPos][3] == cx && AccountData[playerid][pAFKPos][4] == cy && AccountData[playerid][pAFKPos][5] == cz)
	{
		AccountData[playerid][pAFKTime]++;

	    if(!AccountData[playerid][pAFK] && AccountData[playerid][pAFKTime] >= 180)
	    {
			InfoMsg(playerid, sprintf("You are now in ~y~Away from Keyboard~w~ mode."));
		    AccountData[playerid][pAFK] = 1;
		    SetPlayerColor(playerid, COLOR_GREY);
		}
	}
	else
	{
		if(AccountData[playerid][pAFK])
		{
		    if(AccountData[playerid][pAFKTime] < 120)
		    {
		    	InfoMsg(playerid, sprintf("You are no longer in ~y~Away from Keyboard ~w~after %d seconds.", AccountData[playerid][pAFKTime]));
			}
			else
			{
			    InfoMsg(playerid, sprintf("You are no longer in ~y~Away from Keyboard ~w~after %d minutes.", AccountData[playerid][pAFKTime] / 60));
			}
			AccountData[playerid][pAFK] = 0;
			TogglePlayerControllable(playerid, true);
		}

		AccountData[playerid][pAFKTime] = 0;
	}

	pData[playerid][pAFKPos][0] = x;
	pData[playerid][pAFKPos][1] = y;
	pData[playerid][pAFKPos][2] = z;
	pData[playerid][pAFKPos][3] = cx;
	pData[playerid][pAFKPos][4] = cy;
	pData[playerid][pAFKPos][5] = cz;
	return 1;
}

// AFK SYSTEM
CMD:afk(playerid, params[]) {
    if (!IsPlayerConnected(playerid))
        return Error(playerid, "You are not logged in!");

    if (!pData[playerid][pAFK])
        return Error(playerid, "You're not in AFK Mode");

    if (pData[playerid][pAFK]) {
        TogglePlayerControllable(playerid, 1);
        if (pData[playerid][pOnDuty]) SetFactionColor(playerid);
        else SetPlayerColor(playerid, COLOR_WHITE);
        pData[playerid][pAFK] = 0;
        SendCustomMessage(playerid, "AFK", "You are now no longer in AFK Mode.");
    }
    return 1;
}

// CMD:listafk(playerid, params[])
// {
//     new string[500], afkTime[24];
//     format(string, sizeof(string), "Name\tType\tTime\n");
//     foreach(new i : Player)
//     {
//         if (pData[i][pPaused]) {
//             FormatTimeleft((GetPlayerPausedTime(i)/1000), afkTime);
//             format(string, sizeof(string), "%s%s\tPaused\t%s\n", string, ReturnName2(i), afkTime);
//         }
//     }
//     Dialog_Show(playerid, DisplayOnly, DIALOG_STYLE_TABLIST_HEADERS, "Afk List", string, "Close", "");
//     return 1;
// }

CMD:isafk(playerid, params[])
{
	new targetid;
	if(sscanf(params, "u", targetid))
		return SyntaxMsg(playerid, "/isafk [playerid/PartOfName]");

	if(targetid == INVALID_PLAYER_ID)
		return ErrorMsg(playerid, "Invalid player specified!");

	SendClientMessageEx(playerid, COLOR_LBLUE, sprintf("AFK-INFO: {FFFFFF}Player {00FFFF}%s {FFFFFF}is %s", GetName(targetid), (pData[targetid][pAFK]) ? ("{FFFFFF}AFK") : ("{FF0000}not {FFFFFF}AFK")));
	return 1;
}
