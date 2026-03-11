/* Anti-Chenhax -Adriann */
#include <YSI_Coding\y_hooks>

// native gpci(playerid, serial[], len);
new gAllowChenHax = 1;

// ReturnCI(playerid)
// {
//     new szSerial[41];
//     gpci(playerid, szSerial, sizeof(szSerial));
//     return szSerial;
// }

hook OnPlayerConnect(playerid)
{
	if(!gAllowChenHax && IsPlayerChenHaxUser(playerid) && AccountData[playerid][pAdmin] < 2)
	{
		SendAdminMessage(COLOR_RED, "AdmCmd: %s was kicked by %s, reason: CHEN-H4X", ReturnName(playerid, 0), SERVER_BOT);
		SendClientMessage(playerid, COLOR_YELLOW, "You have been detected using the CHEN-H4X APK, you have been kicked from the server.");

		KickEx(playerid);
		return 1;
	}
    // printf("%s GCPI %s", ReturnName(playerid, 0), ReturnCI(playerid));
    return 1;
}

IsPlayerChenHaxUser(playerid)
{
	new samp_version[24];
	GetPlayerVersion(playerid, samp_version, sizeof(samp_version));
	// gpci(playerid, szSerial, sizeof(szSerial));

    // if(!strcmp(szSerial, "5638413348335738345A4536524D4A524539334B", true))
	// {
	// 	return 1;
	// }
	if(!(!strcmp("0.3.7", samp_version, false) || !strcmp("0.3.7-R1", samp_version, false) || !strcmp("0.3.7-R2", samp_version, false) || !strcmp("0.3.7-R3", samp_version, false) ||
		 !strcmp("0.3.7-R4", samp_version, false) || !strcmp("0.3.DL-R1", samp_version, false)) || isnull(samp_version))
	{
		return 1;
	}
	return 0;
}

CMD:togchenhax(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 7)
		return SendClientMessage(playerid, COLOR_SYNTAX, "You are not authorized to use this command.");

	gAllowChenHax = !gAllowChenHax;

	if(!gAllowChenHax)
	{
		foreach(new i : Player)
		{
			if(IsPlayerChenHaxUser(i))
			{
				KickEx(i);
				SendClientMessage(i, COLOR_YELLOW, "You have been kicked for using the CHEN-H4X APK.");
			}
		}
		SendAdminMessage(COLOR_RED, "AdmCmd: All chen h4x user was kicked by the server by %s.", SERVER_BOT);
	}

	SendAdminMessage(COLOR_RED, "AdmCmd: %s has %s CHEN-H4X users in the server.", ReturnName(playerid, 0), gAllowChenHax ? ("allowed") : ("not allowed"));
	return 1;
}

CMD:listchenhax(playerid, params[])
{
	if(AccountData[playerid][pAdmin] < 7) return SendClientMessage(playerid, COLOR_SYNTAX, "You are not authorized to use this command.");

    new string[MAX_PLAYER_NAME * 100], title[80], count = 0, name[MAX_PLAYER_NAME+1];
    strcat(string, "ID\tName\tPlatform\tIs Admin");
    if(IsPlayerChenHaxUser(playerid))
    {
		count++;
	    GetPlayerName(playerid, name, sizeof(name));
	    format(string, sizeof(string), "%s\n%d\t%s\t%s\t%s", string, playerid, name, IsPlayerAndroid(playerid) ? ("Android") : ("Desktop/PC"), AccountData[playerid][pAdmin] ? ("Admin") : ("Player"));
	}
	foreach (new i : Player)
    {
        if(IsPlayerChenHaxUser(i) && IsPlayerConnected(i) && i != playerid)
        {
            count++;
            GetPlayerName(i, name, sizeof(name));
            format(string, sizeof(string), "%s\n%d\t%s\t%s\t%s", string, i, name, IsPlayerAndroid(i) ? ("Android") : ("Desktop/PC"), AccountData[i][pAdmin] ? ("Admin") : ("Player"));
        }
    }
    format(title, sizeof(title), "GP:RP | CHEN-H4X USER: %d", count);
    ShowPlayerDialog(playerid, 0, DIALOG_STYLE_TABLIST_HEADERS, title, string, "Closed", "");
	return 1;
}