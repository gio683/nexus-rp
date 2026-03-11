#include <YSI\y_hooks>

//announcement system
new PlayerText: ANNOUNCEMENT[MAX_PLAYERS][7];

stock LoadAnnouncementTD(playerid)
{
    ANNOUNCEMENT[playerid][0] = CreatePlayerTextDraw(playerid, 231.000, 59.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, ANNOUNCEMENT[playerid][0], 180.000, 48.000);
    PlayerTextDrawAlignment(playerid, ANNOUNCEMENT[playerid][0], 1);
    PlayerTextDrawColor(playerid, ANNOUNCEMENT[playerid][0], -191362561);
    PlayerTextDrawSetShadow(playerid, ANNOUNCEMENT[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, ANNOUNCEMENT[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, ANNOUNCEMENT[playerid][0], 255);
    PlayerTextDrawFont(playerid, ANNOUNCEMENT[playerid][0], 4);
    PlayerTextDrawSetProportional(playerid, ANNOUNCEMENT[playerid][0], 1);

    ANNOUNCEMENT[playerid][1] = CreatePlayerTextDraw(playerid, 258.000, 67.000, "Server Announcement by Admin:");
    PlayerTextDrawLetterSize(playerid, ANNOUNCEMENT[playerid][1], 0.230, 1.098);
    PlayerTextDrawAlignment(playerid, ANNOUNCEMENT[playerid][1], 1);
    PlayerTextDrawColor(playerid, ANNOUNCEMENT[playerid][1], -1);
    PlayerTextDrawSetShadow(playerid, ANNOUNCEMENT[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, ANNOUNCEMENT[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, ANNOUNCEMENT[playerid][1], 150);
    PlayerTextDrawFont(playerid, ANNOUNCEMENT[playerid][1], 1);
    PlayerTextDrawSetProportional(playerid, ANNOUNCEMENT[playerid][1], 1);

    ANNOUNCEMENT[playerid][2] = CreatePlayerTextDraw(playerid, 258.000, 79.000, "KONTLTOLDO AJIM DWAKDAW WDWAD DAWDAWDAAS W");
    PlayerTextDrawLetterSize(playerid, ANNOUNCEMENT[playerid][2], 0.179, 1.098);
    PlayerTextDrawTextSize(playerid, ANNOUNCEMENT[playerid][2], 392.000, 15.000);
    PlayerTextDrawAlignment(playerid, ANNOUNCEMENT[playerid][2], 1);
    PlayerTextDrawColor(playerid, ANNOUNCEMENT[playerid][2], -1);
    PlayerTextDrawSetShadow(playerid, ANNOUNCEMENT[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, ANNOUNCEMENT[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, ANNOUNCEMENT[playerid][2], 150);
    PlayerTextDrawFont(playerid, ANNOUNCEMENT[playerid][2], 1);
    PlayerTextDrawSetProportional(playerid, ANNOUNCEMENT[playerid][2], 1);

    ANNOUNCEMENT[playerid][3] = CreatePlayerTextDraw(playerid, 236.000, 67.000, "/");
    PlayerTextDrawLetterSize(playerid, ANNOUNCEMENT[playerid][3], 0.658, 3.098);
    PlayerTextDrawAlignment(playerid, ANNOUNCEMENT[playerid][3], 1);
    PlayerTextDrawColor(playerid, ANNOUNCEMENT[playerid][3], -1);
    PlayerTextDrawSetShadow(playerid, ANNOUNCEMENT[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, ANNOUNCEMENT[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, ANNOUNCEMENT[playerid][3], 150);
    PlayerTextDrawFont(playerid, ANNOUNCEMENT[playerid][3], 2);
    PlayerTextDrawSetProportional(playerid, ANNOUNCEMENT[playerid][3], 1);

    ANNOUNCEMENT[playerid][4] = CreatePlayerTextDraw(playerid, 243.000, 67.000, "\\");
    PlayerTextDrawLetterSize(playerid, ANNOUNCEMENT[playerid][4], 0.658, 3.098);
    PlayerTextDrawAlignment(playerid, ANNOUNCEMENT[playerid][4], 1);
    PlayerTextDrawColor(playerid, ANNOUNCEMENT[playerid][4], -1);
    PlayerTextDrawSetShadow(playerid, ANNOUNCEMENT[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, ANNOUNCEMENT[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, ANNOUNCEMENT[playerid][4], 150);
    PlayerTextDrawFont(playerid, ANNOUNCEMENT[playerid][4], 2);
    PlayerTextDrawSetProportional(playerid, ANNOUNCEMENT[playerid][4], 1);

    ANNOUNCEMENT[playerid][5] = CreatePlayerTextDraw(playerid, 236.000, 83.000, "-");
    PlayerTextDrawLetterSize(playerid, ANNOUNCEMENT[playerid][5], 1.610, 1.598);
    PlayerTextDrawTextSize(playerid, ANNOUNCEMENT[playerid][5], 0.000, -62.000);
    PlayerTextDrawAlignment(playerid, ANNOUNCEMENT[playerid][5], 1);
    PlayerTextDrawColor(playerid, ANNOUNCEMENT[playerid][5], -1);
    PlayerTextDrawSetShadow(playerid, ANNOUNCEMENT[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, ANNOUNCEMENT[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, ANNOUNCEMENT[playerid][5], 150);
    PlayerTextDrawFont(playerid, ANNOUNCEMENT[playerid][5], 2);
    PlayerTextDrawSetProportional(playerid, ANNOUNCEMENT[playerid][5], 1);

    ANNOUNCEMENT[playerid][6] = CreatePlayerTextDraw(playerid, 244.000, 78.000, "!");
    PlayerTextDrawLetterSize(playerid, ANNOUNCEMENT[playerid][6], 0.230, 1.399);
    PlayerTextDrawTextSize(playerid, ANNOUNCEMENT[playerid][6], 0.000, -62.000);
    PlayerTextDrawAlignment(playerid, ANNOUNCEMENT[playerid][6], 1);
    PlayerTextDrawColor(playerid, ANNOUNCEMENT[playerid][6], -1);
    PlayerTextDrawSetShadow(playerid, ANNOUNCEMENT[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, ANNOUNCEMENT[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, ANNOUNCEMENT[playerid][6], 150);
    PlayerTextDrawFont(playerid, ANNOUNCEMENT[playerid][6], 2);
    PlayerTextDrawSetProportional(playerid, ANNOUNCEMENT[playerid][6], 1);

}

hook OnPlayerConnect(playerid)
{
    LoadAnnouncementTD(playerid);
    return 1;
}

Function:hideann()
{
	foreach(new i : Player)
	{
		for(new  ii = 0; ii < 7; ii ++)
		{
			PlayerTextDrawHide(i, ANNOUNCEMENT[i][ii]);
		}
	}
	return 1;
}

CMD:ann(playerid, params[])
{
	if(pData[playerid][pAdmin] < 1)
		return PermissionError(playerid);

    new teks[250], str[128];
    if(sscanf(params, "s[250]", teks))
    {
        Usage(playerid, "/ann [teks]");
        return 1;
    }		
	format(str, 128, "%s", teks);
	for(new ii = 0; ii < 7; ii ++)
	{
		for(new i = 0; i < MAX_PLAYERS; i++)
		{
			PlayerTextDrawShow(i, ANNOUNCEMENT[i][ii]);
			PlayerTextDrawSetString(i, ANNOUNCEMENT[i][2], str);	
            PlayerTextDrawSetString(i, ANNOUNCEMENT[i][1], "Server Announcement by %s:", pData[playerid][pAdminname]);    
			SetTimerEx("hideann", 5000, false, "dd", i);	
		}
	}		
	return 1;
}