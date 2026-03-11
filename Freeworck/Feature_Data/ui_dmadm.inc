#include <YSI\y_hooks>

new PlayerText: DMADM[MAX_PLAYERS][5];

stock LoadDmTD(playerid)
{
    DMADM[playerid][0] = CreatePlayerTextDraw(playerid, 15.000, 118.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, DMADM[playerid][0], 125.000, 42.000);
    PlayerTextDrawAlignment(playerid, DMADM[playerid][0], 1);
    PlayerTextDrawColor(playerid, DMADM[playerid][0], 7650303);
    PlayerTextDrawSetShadow(playerid, DMADM[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, DMADM[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, DMADM[playerid][0], 255);
    PlayerTextDrawFont(playerid, DMADM[playerid][0], 4);
    PlayerTextDrawSetProportional(playerid, DMADM[playerid][0], 1);

    DMADM[playerid][1] = CreatePlayerTextDraw(playerid, 20.000, 129.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, DMADM[playerid][1], 15.000, 19.000);
    PlayerTextDrawAlignment(playerid, DMADM[playerid][1], 1);
    PlayerTextDrawColor(playerid, DMADM[playerid][1], 255);
    PlayerTextDrawSetShadow(playerid, DMADM[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, DMADM[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, DMADM[playerid][1], 255);
    PlayerTextDrawFont(playerid, DMADM[playerid][1], 4);
    PlayerTextDrawSetProportional(playerid, DMADM[playerid][1], 1);

    DMADM[playerid][2] = CreatePlayerTextDraw(playerid, 26.000, 132.000, "i");
    PlayerTextDrawLetterSize(playerid, DMADM[playerid][2], 0.280, 1.299);
    PlayerTextDrawAlignment(playerid, DMADM[playerid][2], 1);
    PlayerTextDrawColor(playerid, DMADM[playerid][2], 7650303);
    PlayerTextDrawSetShadow(playerid, DMADM[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, DMADM[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, DMADM[playerid][2], 150);
    PlayerTextDrawFont(playerid, DMADM[playerid][2], 1);
    PlayerTextDrawSetProportional(playerid, DMADM[playerid][2], 1);

    DMADM[playerid][3] = CreatePlayerTextDraw(playerid, 36.000, 124.000, "DM form admin eternals:");
    PlayerTextDrawLetterSize(playerid, DMADM[playerid][3], 0.200, 0.999);
    PlayerTextDrawAlignment(playerid, DMADM[playerid][3], 1);
    PlayerTextDrawColor(playerid, DMADM[playerid][3], 255);
    PlayerTextDrawSetShadow(playerid, DMADM[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, DMADM[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, DMADM[playerid][3], 150);
    PlayerTextDrawFont(playerid, DMADM[playerid][3], 1);
    PlayerTextDrawSetProportional(playerid, DMADM[playerid][3], 1);

    DMADM[playerid][4] = CreatePlayerTextDraw(playerid, 36.000, 135.000, "Mari sini kumpul bre, butuh backupan dataang yah kojtaal aswu");
    PlayerTextDrawLetterSize(playerid, DMADM[playerid][4], 0.149, 0.999);
    PlayerTextDrawTextSize(playerid, DMADM[playerid][4], 149.000, 17.000);
    PlayerTextDrawAlignment(playerid, DMADM[playerid][4], 1);
    PlayerTextDrawColor(playerid, DMADM[playerid][4], 255);
    PlayerTextDrawSetShadow(playerid, DMADM[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, DMADM[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, DMADM[playerid][4], 150);
    PlayerTextDrawFont(playerid, DMADM[playerid][4], 1);
    PlayerTextDrawSetProportional(playerid, DMADM[playerid][4], 1);
    return 1;
}

hook OnPlayerConnect(playerid)
{
    LoadDmTD(playerid);
    return 1;
}

CMD:pm(playerid, params[])
{
	static
		userid,
	    teks[64];

    if(pData[userid][pTogPM] && pData[playerid][pAdmin] < 1)
        return ErrorMsg(playerid, "That player has disabled private messaging.");

	if (sscanf(params, "us[64]", userid, teks))
		return SyntaxMsg(playerid, "/pm [playerid/PartOfName] [text]");

	if (userid == INVALID_PLAYER_ID)
	    return ErrorMsg(playerid, "You have specified an invalid player.");

    PlayerPlaySound(userid, 1085, 0.0, 0.0, 0.0);

    forex(i, 5) 
    {
        PlayerTextDrawShow(userid, DMADM[userid][i]);
        PlayerTextDrawSetString(userid, DMADM[userid][3], sprintf("DM from Player %s:", pData[playerid][pName]));
        PlayerTextDrawSetString(userid, DMADM[userid][4], sprintf("%s", teks));
    }
    SetTimerEx("hideadm", 5000, 0, "i", userid);
    return 1;
}

CMD:apm(playerid, params[])
{
    static
        userid,
        teks[64];
        
    if (pData[playerid][pAdmin] < 2)
        return ErrorMsg(playerid, "You don't have permission to use this command.");

    if (sscanf(params, "us[64]", userid, teks))
        return SyntaxMsg(playerid, "/apm [playerid/PartOfName] [text]");

    if (userid == INVALID_PLAYER_ID)
        return ErrorMsg(playerid, "You have specified an invalid player.");

    PlayerPlaySound(userid, 1085, 0.0, 0.0, 0.0);

    forex(i, 5) 
    {
        PlayerTextDrawShow(userid, DMADM[userid][i]);
        PlayerTextDrawSetString(userid, DMADM[userid][3], sprintf("DM from Admin %s:", pData[playerid][pAdminname]));
        PlayerTextDrawSetString(userid, DMADM[userid][4], sprintf("%s", teks));
    }
    SetTimerEx("hideadm", 5000, 0, "i", userid);
    return 1;
}


Function:hideadm(playerid)
{
    forex(i, 5) 
    {
        PlayerTextDrawHide(playerid, DMADM[playerid][i]);
    }    
    return 1;
}