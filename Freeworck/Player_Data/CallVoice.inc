CMD:angkattelp(playerid, params[])
{
    if(IsPlayerInRangeOfPoint(playerid, 50, 2184.32, -1023.32, 1018.68))
        return Error(playerid, "Anda tidak dapat melakukan ini jika sedang berada di OOC Zone");

    if(pData[playerid][pCall] != INVALID_PLAYER_ID)
        return Error(playerid, "Anda sudah sedang menelpon seseorang!");
        
    if(pData[playerid][pInjured] != 0)
        return Error(playerid, "You cant do that in this time.");
        
    foreach(new ii : Player)
    {
        if(playerid == pData[ii][pCall])
        {
            pData[ii][pPhoneCredit]--;
            
            pData[playerid][pCall] = ii;
            //SendClientMessageEx(ii, COLOR_YELLOW, "[CELLPHONE] "WHITE_E"phone is connected, type '/hu' to stop!");
            for(new i = 0; i < 56; i++)
            {
                PlayerTextDrawHide(ii, PanggilanMasuk[ii][i]);
            }
            
            for(new i = 0; i < 52; i++)
            {
                PlayerTextDrawShow(ii, SaatTelepon[ii][i]);
            }

            // new tstr[256];
            //
            // format(tstr, sizeof(tstr), "%s", GetContactNameByNumber(ii, pData[playerid][pPhone]));
            // PlayerTextDrawSetString(ii, SaatTelepon[ii][26], tstr);
            CancelSelectTextDraw(ii);
            
            for(new i = 0; i < 52; i++)
            {
                PlayerTextDrawShow(playerid, SaatTelepon[playerid][i]);
            }
            // format(tstr, sizeof(tstr), "%s", GetContactNameByNumber(playerid, pData[ii][pPhone]));
            // PlayerTextDrawSetString(playerid,  SaatTelepon[playerid][26], tstr);
            CancelSelectTextDraw(playerid);
            ToggleCall[playerid] = 1;
            ToggleCall[ii] = 1;
            SetPlayerSpecialAction(playerid, SPECIAL_ACTION_USECELLPHONE);
            SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, "* %s answers their cellphone.", ReturnName(playerid));
            
            DetikCall[playerid] = 0;
            MenitCall[playerid] = 0;
            JamCall[playerid] = 0;
            
            DetikCall[ii] = 0;
            MenitCall[ii] = 0;
            JamCall[ii] = 0;
            
            KillTimer(CallTimer[playerid]);
            KillTimer(CallTimer[ii]);
            
            CallTimer[playerid] = SetTimerEx("TambahDetikCall", 1000, true, "i", playerid);
            CallTimer[ii] = SetTimerEx("TambahDetikCall", 1000, true, "i", ii);
            
            new targetid = pData[playerid][pCall];

            OnPhone[targetid] = SvCreateGStream(0xFFA200FF, "InPhone");

            if (OnPhone[targetid])
            {
                SvAttachListenerToStream(OnPhone[targetid], targetid);
                SvAttachListenerToStream(OnPhone[targetid], playerid);
            }
            if (OnPhone[targetid] && pData[playerid][pCall] != INVALID_PLAYER_ID)
            {
                SvAttachSpeakerToStream(OnPhone[targetid], playerid);
            }

            if(OnPhone[targetid] && pData[targetid][pCall] != INVALID_PLAYER_ID)
            {
                SvAttachSpeakerToStream(OnPhone[targetid], targetid);
            }
        }
    }
    return 1;
}

CMD:offhu(playerid, params[])
{
    if(IsPlayerInRangeOfPoint(playerid, 50, 2184.32, -1023.32, 1018.68))
        return Error(playerid, "Anda tidak dapat melakukan ini jika sedang berada di OOC Zone");

    for(new i = 0; i < 52; i++)
    {
        PlayerTextDrawHide(playerid, SaatTelepon[playerid][i]);
    }
    CancelSelectTextDraw(playerid);
    ToggleCall[playerid] = 0;
    DetikCall[playerid] = 0;
    MenitCall[playerid] = 0;
    JamCall[playerid] = 0;
    pData[playerid][pCall] = INVALID_PLAYER_ID;
    SetPlayerSpecialAction(playerid, SPECIAL_ACTION_STOPUSECELLPHONE);
    return 1;
}

CMD:ofhubatal(playerid, params[])
{
    if(IsPlayerInRangeOfPoint(playerid, 50, 2184.32, -1023.32, 1018.68))
        return Error(playerid, "Anda tidak dapat melakukan ini jika sedang berada di OOC Zone");

    foreach(new ii : Player)
    {
        if(playerid == pData[ii][pCall])
        {
            pData[playerid][pCall] = ii;
            for(new i = 0; i < 52; i++)
            {
                PlayerTextDrawHide(ii, SaatTelepon[ii][i]);
            }            
            pData[ii][pCall] = INVALID_PLAYER_ID;
            SetPlayerSpecialAction(ii, SPECIAL_ACTION_STOPUSECELLPHONE);
            for(new i = 0; i < 52; i++)
            {
                PlayerTextDrawHide(playerid, SaatTelepon[playerid][i]);
            }
            HideCall(playerid);
            HideCall(ii);
            CancelSelectTextDraw(playerid);
            CancelSelectTextDraw(ii);
            ToggleCall[ii] = 0;
            ToggleCall[playerid] = 0;
            DetikCall[playerid] = 0;
            MenitCall[playerid] = 0;
            JamCall[playerid] = 0;
            DetikCall[ii] = 0;
            MenitCall[ii] = 0;
            JamCall[ii] = 0;
            pData[playerid][pCall] = INVALID_PLAYER_ID;
            SetPlayerSpecialAction(playerid, SPECIAL_ACTION_STOPUSECELLPHONE);
            Info(playerid, "Panggilan Dibatalkan");
            Info(ii, "Panggilan Dibatalkan");
        }
    }
    return 1;
}

CMD:ofhu(playerid, params[])
{
    if(IsPlayerInRangeOfPoint(playerid, 50, 2184.32, -1023.32, 1018.68))
        return Error(playerid, "Anda tidak dapat melakukan ini jika sedang berada di OOC Zone");

    foreach(new ii : Player)
    {
        if(playerid == pData[ii][pCall])
        {
            pData[playerid][pCall] = ii;
            for(new i = 0; i < 56; i++)
            {
                PlayerTextDrawHide(ii, PanggilanMasuk[ii][i]);
            }            
            pData[ii][pCall] = INVALID_PLAYER_ID;
            SetPlayerSpecialAction(ii, SPECIAL_ACTION_STOPUSECELLPHONE);
            for(new i = 0; i < 52; i++)
            {
                PlayerTextDrawHide(playerid, SaatTelepon[playerid][i]);
            }
            HideCall(playerid);
            HideCall(ii);                 
            CancelSelectTextDraw(playerid);
            CancelSelectTextDraw(ii);
            ToggleCall[ii] = 0;
            ToggleCall[playerid] = 0;
            DetikCall[playerid] = 0;
            MenitCall[playerid] = 0;
            JamCall[playerid] = 0;
            DetikCall[ii] = 0;
            MenitCall[ii] = 0;
            JamCall[ii] = 0;
            pData[playerid][pCall] = INVALID_PLAYER_ID;
            SetPlayerSpecialAction(playerid, SPECIAL_ACTION_STOPUSECELLPHONE);
            Info(playerid, "Panggilan Ditolak");
            Info(ii, "Panggilan Ditolak");
        }
    }
    return 1;
}

CMD:endcall(playerid, params[])
{
    if(IsPlayerInRangeOfPoint(playerid, 50, 2184.32, -1023.32, 1018.68))
        return Error(playerid, "Anda tidak dapat melakukan ini jika sedang berada di OOC Zone");

    new caller = pData[playerid][pCall];
    if(IsPlayerConnected(caller) && caller != INVALID_PLAYER_ID)
    {
        HideCall(playerid);
        HideCall(caller);        
        pData[caller][pCall] = INVALID_PLAYER_ID;
        SetPlayerSpecialAction(caller, SPECIAL_ACTION_STOPUSECELLPHONE);
        //SendNearbyMessage(caller, 20.0, COLOR_PURPLE, "* %s puts away their cellphone.", ReturnName(caller));
        for(new i = 0; i < 52; i++)
        {
            PlayerTextDrawHide(caller, SaatTelepon[caller][i]);
        }        
        CancelSelectTextDraw(caller);
        ToggleCall[caller] = 0;
        DetikCall[caller] = 0;
        MenitCall[caller] = 0;
        JamCall[caller] = 0;
        
        //SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, "* %s puts away their cellphone.", ReturnName(playerid));
        for(new i = 0; i < 52; i++)
        {
            PlayerTextDrawHide(playerid, SaatTelepon[playerid][i]);
        }
        CancelSelectTextDraw(playerid);
        ToggleCall[playerid] = 0;
        DetikCall[playerid] = 0;
        MenitCall[playerid] = 0;
        JamCall[playerid] = 0;
        pData[playerid][pCall] = INVALID_PLAYER_ID;
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_STOPUSECELLPHONE);

        if (OnPhone[caller] && pData[caller][pCall] != INVALID_PLAYER_ID)
        {
            SvDetachSpeakerFromStream(OnPhone[caller], caller);
        }

        if(OnPhone[caller] && pData[playerid][pCall] != INVALID_PLAYER_ID)
        {
            SvDetachSpeakerFromStream(OnPhone[caller], playerid);
        }

        if(OnPhone[caller])
        {
            SvDetachListenerFromStream(OnPhone[caller], caller);
            SvDetachListenerFromStream(OnPhone[caller], playerid);
            SvDeleteStream(OnPhone[caller]);
            OnPhone[caller] = SV_NULL;
        }

        if (OnPhone[playerid] && pData[caller][pCall] != INVALID_PLAYER_ID)
        {
            SvDetachSpeakerFromStream(OnPhone[playerid], caller);
        }

        if(OnPhone[playerid] && pData[playerid][pCall] != INVALID_PLAYER_ID)
        {
            SvDetachSpeakerFromStream(OnPhone[playerid], playerid);
        }

        if(OnPhone[playerid])
        {
            SvDetachListenerFromStream(OnPhone[playerid], caller);
            SvDetachListenerFromStream(OnPhone[playerid], playerid);
            SvDeleteStream(OnPhone[playerid]);
            OnPhone[playerid] = SV_NULL;
        }
    }
    return 1;
}

CMD:gencallvoice(playerid, params[])
{
    new ph;
    
    if(sscanf(params, "d", ph))
    {
        Usage(playerid, "/call [phone number] 933 - Taxi Call | 911 - SAPD Crime Call | 922 - SAMD Medic Call");
        foreach(new ii : Player)
        {   
            if(pData[ii][pMechDuty] == 1)
            {
                SendClientMessageEx(playerid, COLOR_GREEN, "Mekanik Duty: %s | PH: [%d]", ReturnName(ii), pData[ii][pPhone]);
            }
        }
        return 1;
    }
    if(ph == 911)
    {
        if(pData[playerid][pCallTime] >= gettime())
            return Error(playerid, "You must wait %d seconds before sending another call.", pData[playerid][pCallTime] - gettime());
        
        new Float:x, Float:y, Float:z;
        GetPlayerPos(playerid, x, y, z);
        Info(playerid, "Warning: This number for emergency crime only! please wait for SAPD respon!");
        SendFactionMessage(1, COLOR_BLUE, "[EMERGENCY CALL] "WHITE_E"%s calling the emergency crime! Ph: ["GREEN_E"%d"WHITE_E"] | Location: %s", ReturnName(playerid), pData[playerid][pPhone], GetLocation(x, y, z));
    
        pData[playerid][pCallTime] = gettime() + 60;
    }
    if(ph == 922)
    {
        if(pData[playerid][pCallTime] >= gettime())
            return Error(playerid, "You must wait %d seconds before sending another call.", pData[playerid][pCallTime] - gettime());
        
        new Float:x, Float:y, Float:z;
        GetPlayerPos(playerid, x, y, z);
        Info(playerid, "Warning: This number for emergency medical only! please wait for SAMD respon!");
        SendFactionMessage(3, COLOR_PINK2, "[EMERGENCY CALL] "WHITE_E"%s calling the emergency medical! Ph: ["GREEN_E"%d"WHITE_E"] | Location: %s", ReturnName(playerid), pData[playerid][pPhone], GetLocation(x, y, z));
    
        pData[playerid][pCallTime] = gettime() + 60;
    }
    if(ph == 933)
    {
        if(pData[playerid][pCallTime] >= gettime())
            return Error(playerid, "You must wait %d seconds before sending another call.", pData[playerid][pCallTime] - gettime());
        
        new Float:x, Float:y, Float:z;
        GetPlayerPos(playerid, x, y, z);
        Info(playerid, "Your calling has sent to the taxi driver. please wait for respon!");
        pData[playerid][pCallTime] = gettime() + 60;
        foreach(new tx : Player)
        {
            if(pData[tx][pJob] == 1 || pData[tx][pJob2] == 1)
            {
                SendClientMessageEx(tx, COLOR_YELLOW, "[TAXI CALL] "WHITE_E"%s calling the taxi for order! Ph: ["GREEN_E"%d"WHITE_E"] | Location: %s", ReturnName(playerid), pData[playerid][pPhone], GetLocation(x, y, z));
            }
        }
    }
    
    if(ph == pData[playerid][pPhone])
    {
        HidephoneMatikanAll(playerid);
        
        for(new i = 0; i < 56; i++)
        {
            PlayerTextDrawShow(playerid, PanggilanMasuk[playerid][i]);
        }
        
        SelectTextDraw(playerid, COLOR_LBLUE);
    }
    foreach(new ii : Player)
    {
        if(pData[ii][pPhone] == ph)
        {
            if(pData[ii][IsLoggedIn] == false || !IsPlayerConnected(ii))
            {
                HidephoneMatikanAll(playerid);

                for(new i = 0; i < 56; i++)
                {
                    PlayerTextDrawShow(ii, PanggilanMasuk[ii][i]);
                }
                SelectTextDraw(playerid, COLOR_LBLUE);
                
                new tstr[256];
                format(tstr, sizeof(tstr), "%s", pData[ii][pName]);
                PlayerTextDrawSetString(playerid, SaatTelepon[playerid][26], tstr);
                return 1;
            }

            if(pData[ii][pCall] == INVALID_PLAYER_ID)
            {
                pData[playerid][pCall] = ii;
                
                //SendClientMessageEx(playerid, COLOR_YELLOW, "[CELLPHONE to %d] "WHITE_E"phone begins to ring, please wait for answer!", ph);
                HidephoneMatikanAll(playerid);
                
                for(new i = 0; i < 52; i++)
                {
                    PlayerTextDrawShow(playerid, SaatTelepon[playerid][i]);
                }
                new tstr[256];
                format(tstr, sizeof(tstr), "%s", pData[ii][pName]);
                PlayerTextDrawSetString(playerid, SaatTelepon[playerid][26], tstr);
                SelectTextDraw(playerid, COLOR_LBLUE);
                
                for(new i = 0; i < 56; i++)
                {
                    PlayerTextDrawShow(ii, PanggilanMasuk[ii][i]);
                }
                PlayerTextDrawShow(ii, PanggilanMasuk[ii][26]);
                PlayerTextDrawSetString(ii, PanggilanMasuk[ii][27], "Panggilan...");
                PlayerTextDrawShow(ii, PanggilanMasuk[ii][27]);
                ToggleCall[ii] = 1;
                PlayerPlaySound(playerid, 3600, 0,0,0);
                PlayerPlaySound(ii, 6003, 0,0,0);
                Info(playerid, "gunakan /cursor jika textdraw tidak bisa diklik.");
                Info(ii, "gunakan /cursor jika textdraw tidak bisa diklik.");
                SetPlayerSpecialAction(playerid, SPECIAL_ACTION_USECELLPHONE);
                format(tstr, sizeof(tstr), "%s", pData[playerid][pName]);
                PlayerTextDrawSetString(ii, PanggilanMasuk[ii][26], tstr);
                return 1;
            }
            else
            {
                HidephoneMatikanAll(playerid);
                
                for(new i = 0; i < 52; i++)
                {
                    PlayerTextDrawShow(playerid, SaatTelepon[playerid][i]);
                }
                PlayerTextDrawSetString(playerid, SaatTelepon[playerid][27], "Sibuk...");
                SelectTextDraw(playerid, COLOR_LBLUE);
                new tstr[256];
                format(tstr, sizeof(tstr), "%s", pData[ii][pName]);
                PlayerTextDrawSetString(playerid, SaatTelepon[playerid][26], tstr);
                return 1;
            }
        }
    }
    return 1;
}