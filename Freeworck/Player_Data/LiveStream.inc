CMD:setstreamer(playerid, params[])
{
     if(pData[playerid][pAdmin] < 6)
            return ErrorMsg(playerid, "You don't have use permission");

     new targetid, option;
     if(sscanf(params,"ui", targetid, option)) return SyntaxMsg(playerid, "/setstreamer [player targetid or name] [0 = none 1 = streamer]");
     if(!IsPlayerConnected(targetid)) return ErrorMsg(playerid, "There is player not connect");
     Servers(targetid, "Your streamer. by %s", pData[playerid][pAdminname]);
     SendStaffMessage(COLOR_RED, "Admin %s streamer player name %s", pData[playerid][pAdminname], pData[targetid][pName]);
     pData[targetid][pLiveSteam] = option;
     return 1;
}

CMD:livemode(playerid, params[])
{
    if(!pData[playerid][pLiveSteam])
        return Error(playerid, "You not join steamer!");

    new liveteks[256];

    if(sscanf(params, "s[256]", liveteks))
        return SendClientMessage(playerid, -1, "{C6E2FF}SYNTAX:{FFFFFF} /livemode [live text]"), SendClientMessage(playerid, -1, "INFO: Your live text will visible at {FFFF00}'/livestream'{FFFFFF} command");

    if(strfind(liveteks, "", true) != -1)
        return Error(playerid, "Please enter the valid live text!");

    format(pData[playerid][pLiveText], 256, liveteks);
    new string[256];
    format(string, sizeof(string), "{C6E2FF}INFO:{FFFFFF} You has set your live text to "YELLOW_E"%s", liveteks);
    SendClientMessage(playerid, -1, string);
    return 1;
}

CMD:livestream(playerid, params[])
{
    foreach(new i : Player)
    {
        new count = 0;
        if(pData[i][pLiveText])
        {
            count++;
        }
        if(count)
        {
        new string[256];
	    format(string, sizeof(string), "{C6E2FF}[ID:%d] {FFFFFF}%s : {FFFF00}%s", i, ReturnName2(i), pData[i][pLiveText]);
        SendClientMessage(playerid, -1, string);
        }
    }
    return 1;
}