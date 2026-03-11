stock DisplayPlayerNameTag(playerid)
{
    if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "Kamu belum login.");

    if(!AccountData[playerid][pTogIDW])
    {
        for(new i = 0; i < MAX_PLAYERS; i++)
        {

            if(AccountData[i][pSpawned])
            {
                new name[MAX_PLAYERS + 1];
                new str[400];
                new Float: health, Float: armour;
                GetPlayerHealth(playerid, health), GetPlayerArmour(playerid, armour);

                if(AccountData[i][pMaskOn]) format(name, sizeof(name), "Stranger #%d\nH:["RED_E"%.1f"WHITE_E"] A:["BLUE_E"%.1f"WHITE_E"]", AccountData[i][pMaskID], health, armour);
                else format(name, sizeof(name), "%s", ReturnName(i));

                format(str, sizeof(str), ""WHITE"%s [%d]", name, i);
                if(NameTag[playerid][i] == PlayerText3D:-1) NameTag[playerid][i] = CreatePlayer3DTextLabel(playerid, str, X11_WHITE, 0.0, 0.0, 0.1, 10.0, i, INVALID_VEHICLE_ID, true);
            }
        }
        AccountData[playerid][pTogIDW] = true;
        SendCustomMessage(playerid, "Info", "Name UCP ID telah {00FF00}diaktifkan.");
    }
    else
    {
        for(new i = 0; i < MAX_PLAYERS; i++)
        {
           if(AccountData[i][pSpawned]) if(NameTag[playerid][i] != PlayerText3D:-1) DeletePlayer3DTextLabel(playerid, NameTag[playerid][i]), NameTag[playerid][i] = PlayerText3D:-1;
        }
        AccountData[playerid][pTogIDW] = false;
        SendCustomMessage(playerid, "Info", "Name UCP ID telah {FF0000}dinonaktifkan.");
    }
    return 1;
}

stock ResetNameTags(playerid)
{
    foreach(new i : Player)
    {
        if(IsPlayerConnected(i))
        {
            if(AccountData[i][pTogIDW])
            {
                if(NameTag[i][playerid] != PlayerText3D:-1) DeletePlayer3DTextLabel(i, NameTag[i][playerid]), NameTag[i][playerid] = PlayerText3D:-1;
            }
        }
    }
    // name tag
    if(AccountData[playerid][pTogIDW])
    {
        foreach(new i : Player)
        {
            if(IsPlayerConnected(i))
            {
                if(NameTag[playerid][i] != PlayerText3D:-1) DeletePlayer3DTextLabel(playerid, NameTag[playerid][i]), NameTag[playerid][i] = PlayerText3D:-1;
            }
        }
        AccountData[playerid][pTogIDW] = false;
    }
    return 1;
}

stock UseMask(playerid)
{
    if(AccountData[playerid][pAdminDuty]) return ErrorMsg(playerid, "You are on an admin duty!");
    if(pData[playerid][pMask] <= 0) return ErrorMsg(playerid, "You don't have a mask.");

    new str[50];
    new Float: health, Float: armour;
    GetPlayerHealth(playerid, health), GetPlayerArmour(playerid, armour);

    switch (AccountData[playerid][pMaskOn])
    {
        case 0:
        {
            for(new i = 0; i < MAX_PLAYERS; i++)
            {
                if(IsPlayerConnected(i))
                {
                    if(AccountData[i][pTogIDW])
                    {
                        format(str, sizeof(str), "Stranger #%d\nH:["RED_E"%.1f"WHITE_E"] A:["BLUE_E"%.1f"WHITE_E"]", AccountData[playerid][pMaskID], health, armour);
                        UpdatePlayer3DTextLabelText(i, NameTag[i][playerid], X11_WHITE, str);
                    }
                }
            }
            new str2[50];
            format(str2, sizeof(str2), "Stranger #%d\nH:["RED_E"%.1f"WHITE_E"] A:["BLUE_E"%.1f"WHITE_E"]", AccountData[playerid][pMaskID], health, armour);
            SetPlayerName(playerid, str2);
            AccountData[playerid][pMaskOn] = 1;
        }
        case 1:
        {
            SetPlayerName(playerid, AccountData[playerid][pName]);

            for(new i = 0; i < MAX_PLAYERS; i++)
            {
                if(IsPlayerConnected(i))
                {
                    if(AccountData[i][pTogIDW])
                    {
                        format(str, sizeof(str), " %s (%d)", AccountData[playerid][pName], playerid);
                        UpdatePlayer3DTextLabelText(i, NameTag[i][playerid], -1, str);
                    }
                }
            }
            AccountData[playerid][pMaskOn] = 0;
        }
    }
    return 1;
}


CMD:sid(playerid, params[], help)
{
    DisplayPlayerNameTag(playerid);
    return 1;
}