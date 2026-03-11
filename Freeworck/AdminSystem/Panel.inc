
stock DisplayServerPanel(playerid)
{
	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "Kamu belum login.");

    if(pData[playerid][pAdmin] < 8)
        return PermissionError(playerid);

    if(g_ServerLocked)
        Dialog_Show(playerid, ServerPanel, DIALOG_STYLE_LIST, ""YELLOW_E""SERVER_NAME""WHITE_E" - Server Panel", "Unlock Server\nSet Hostname\nServer Info", "Select", "Cancel");

    else Dialog_Show(playerid, ServerPanel, DIALOG_STYLE_LIST, ""YELLOW_E""SERVER_NAME""WHITE_E" - Server Panel", "Lock Server\nSet Hostname\nServer Info", "Select", "Cancel");
	return 1;
}

CMD:panel(playerid, params[], help)
{
	DisplayServerPanel(playerid);
    return 1;
}

Dialog:ServerPanel(playerid, response, listitem, inputtext[])
{
    if(pData[playerid][pAdmin] < 8)
        return 0;

    if(response)
    {
        switch (listitem)
        {
            case 0:
            {
                if(g_ServerLocked)
                {
                    g_ServerLocked = false;

                    SendRconCommand("password 0");
                    SendAdminMessage(COLOR_RED,"%s"LIGHTBLUE" has unlocked the server.", pData[playerid][pAdminname]);
                }
                else Dialog_Show(playerid, LockServer, DIALOG_STYLE_INPUT, ""YELLOW_E""SERVER_NAME""WHITE_E" - Lock Server", "Please enter the specified password below to lock the server with:", "Lock", "Back");
            }
            case 1: Dialog_Show(playerid, SetHostname, DIALOG_STYLE_INPUT, ""YELLOW_E""SERVER_NAME""WHITE_E" - Set Hostname", "Please enter the new server hostname below:", "Submit", "Back");
            case 2: Dialog_Show(playerid, ShowOnly, DIALOG_STYLE_TABLIST_HEADERS, ""YELLOW_E""SERVER_NAME""WHITE_E" - Server Information", "Category\tValue\nDynamic Object:\t%d\nVehicle's Count:\t%d", "Close", "", Streamer_CountItems(STREAMER_TYPE_OBJECT), MAX_VEHICLES);
        }
    }
    return 1;
}

Dialog:LockServer(playerid, response, listitem, inputtext[])
{
    if(pData[playerid][pAdmin] < 8)
        return 0;

    if(response)
    {
        if(isnull(inputtext) || !strcmp(inputtext, "0"))
            return Dialog_Show(playerid, LockServer, DIALOG_STYLE_INPUT, ""YELLOW_E""SERVER_NAME""WHITE_E" - Lock Server", "Please enter the specified password below to lock the server with:", "Lock", "Back");

        if(strlen(inputtext) > 32)
            return Dialog_Show(playerid, LockServer, DIALOG_STYLE_INPUT, ""YELLOW_E""SERVER_NAME""WHITE_E" - Lock Server", "Error: Please type a password shorter than 32 characters.\n\nPlease enter the specified password below to lock the server with:", "Lock", "Back");

        static
            str[48];

        format(str, sizeof(str), "password %s", inputtext);
        g_ServerLocked = true;

        SendRconCommand(str);
        SendAdminMessage(COLOR_RED,"%s"LIGHTBLUE" has locked the server (password: %s).", pData[playerid][pAdminname], inputtext);
    }
    else DisplayServerPanel(playerid);
    return 1;
}

Dialog:SetHostname(playerid, response, listitem, inputtext[])
{
    if(pData[playerid][pAdmin] < 8)
        return 0;

    if(response)
    {
        if(isnull(inputtext))
            return Dialog_Show(playerid, SetHostname, DIALOG_STYLE_INPUT, ""YELLOW_E""SERVER_NAME""WHITE_E" - Set Hostname", "Please enter the new server hostname below:", "Submit", "Back");

        static
            str[128];

        format(str, sizeof(str), "hostname %s", inputtext);

        SendRconCommand(str);
        SendAdminMessage(COLOR_RED,"%s"LIGHTBLUE" has set the hostname to \"%s\".", pData[playerid][pAdminname], inputtext);
    }
    else DisplayServerPanel(playerid);
    return 1;
}