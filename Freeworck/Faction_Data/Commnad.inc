//-----------[ Faction Commands ]------------
CMD:factionhelp(playerid)
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pFaction] == 1)
    {
        new str[10500];
        strcat(str, "Command\tExplanation\n/r\t-> Radio IC SAPD\n/ro\t-> Radio OOC SAPD\n/d\t-> Radio IC Departement\n/od\t-> Radio OOC Departement\n/m\t-> Megaphone SAPD\n/invite\t-> Invite Player To Member SAPD\n/uninvite\t-> Kick Player From Member SAPD\n/offuninvite\t-> Kick Player Offline From Member SAPD\n/setrank\t-> Set Rank Member SAPD\n/pteam\t-> View Member SAPD Active On City\n/tazer\t-> Weapon For Freeze Suspect\n/arrest\t-> Arrest Suspect To CELL\n/release\t-> Release Suspect From CELL\n/farrest\t-> Arrest Suspect To BIG CELL\n/frelease\t-> Release Suspect From BIG CELL\n/ticket\t-> Give Ticket To Player\n/flare\t-> As a Member SAPD Sign\n/destroyflare\t-> As Unsigned Member SAPD\n/setdivisi\t-> Set Division Member SAPD\n/spike\t-> As A Vehicle Tire Spike\n/destroyspike\t-> As A Vehicle Untire Spike\n/mdc\t-> As Viewing Information Citizen And Tracking\n/rb\t-> For Road Cover\n/createlicense\t-> Give license To Citizen\n/revoke\t-> Taking License From Citizen\n/emergencys\t-> For Checking Emergency Telephone Lines\n/su\t-> For Given Warn To Suspect\n/setunit\t-> Providing Information Plate Vehicle SAPD In\n/setunit off\t-> Providing Information UnPlate Vehicle SAPD In\n/take\t-> Take Items Ilegal Suspect\n/factionhelp\t-> Check Command Faction\n/efv\t-> Modification Vehicle");
        ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "{2c3e50}Nexus{FFFFFF} - "BLUE_E"San Andreas Police Departement", str, "Close", "");
    }
    else if(pData[playerid][pFaction] == 2)
    {
        new str[3500];
        // strcat(str, ""LB_E"SAGS: /locker /or (/r)adio /od /d(epartement) (/gov)ernment (/m)egaphone /invite /uninvite /setrank\n");
        // strcat(str, ""WHITE_E"SAGS: /sagsonline /(un)cuff\n");
        strcat(str, ""RED_E"This Faction is Still Under Development\n");
        ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - "RED_E"San Andreas Goverment", str, "Close", "");
    }
    else if(pData[playerid][pFaction] == 3)
    {
        new str[10500];
        strcat(str, "Command\tExplanation\n/r\t-> Radio IC SAFD\n/ro\t-> Radio OOC SAFD\n/d\t-> Radio IC Departement\n/od\t-> Radio OOC Departement\n/rescue\t-> Revive Player\n/treatment\t-> Giving Blood to Patients\n/surgery\t-> Healing Patient Wounds\n/m\t-> Megaphone SAFD\n/invite\t-> Invite Player To Member SAFD\n/uninvite\t-> Kick Player From Member SAFD\n/offuninvite\t-> Kick Player Offline From Member SAFD\n/setrank\t-> Set Rank Member SAFD\n/fteam\t-> View Member SAFD Active On City\n/loadinjured\t-> Putting the Patient in the Car\n/dropinjured\t-> Getting the Patient Out of the Car\n/ems\t-> Sebagai Accept Respon\n/findems\t-> Sebagai Mengambil Respon\n/givelic\t-> Give License To Player\n/emergencys\t-> Check Emergency Telephone Lines\n/blskit\t->Revive Player If No SAFD\n/factionhelp\t-> Check Command Faction");
        ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "{2c3e50}Nexus{FFFFFF} - "TOMATO_E"San Andreas Fire Departement", str, "Close", "");
    }
    else if(pData[playerid][pFaction] == 4)
    {
        new str[3500];
        // strcat(str, ""ORANGE_E"SANA: /locker /or (/r)adio /od /d(epartement) (/gov)ernment (/m)egaphone /invite /uninvite /setrank\n");
        // strcat(str, ""WHITE_E"SANA: /sanaonline /broadcast /bc /live /inviteguest /removeguest\n");
        strcat(str, ""RED_E"This Faction is Still Under Development\n");
        ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - "RED_E"San Andreas News", str, "Close", "");
    }
    else if(pData[playerid][pFaction] == 5)
    {
        new str[10500];
        strcat(str, "Command\tExplanation\n/r\t-> Radio IC Lounge\n/or\t-> Radio OOC Lounge\n/invite\t-> Invite Player To Member Lounge\n/uninvite\t-> Kick Player From Member Lounge\n/offuninvite\t-> Kick Player Offline From Member Lounge\n/setrank\t-> Set Rank Member Lounge\n/lteam\t-> View Member Lounge Active On City\n/m\t-> Megaphone Lounge\n/factionhelp\t-> Check Command Faction");
        ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "{2c3e50}Nexus{FFFFFF} - "ORANGE_E2"Lounge", str, "Close", "");

    }
    else if(pData[playerid][pFaction] == 6)
    {
        new str[3500];
        strcat(str, ""RED_E"This Faction is Still Under Development\n");
        ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - "RED_E"TAXI", str, "Close", "");
    }
    else if(pData[playerid][pFaction] == 7)
    {
        new str[10500];
        strcat(str, "Command\tExplanation\n/r\t-> Radio IC Mechanic\n/ro\t-> Radio OOC Mechanic\n/invite\t-> Invite Player To Member Mechanic\n/uninvite\t-> Kick Player From Member Mechanic\n/offuninvite\t-> Kick Player Offline From Member Mechanic\n/setrank\t-> Set Rank Member Mechanic\n/service\t-> Modification Vehicle\n/m\t-> Megaphone Mechanic\n/factionhelp\t-> Check Command Faction");
        ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "{2c3e50}Nexus{FFFFFF} - "ORANGE_E"Mechanic", str, "Close", "");
    }
    else if(pData[playerid][pFamily] != -1)
    {
        new str[10500];
        strcat(str, "Command\tExplanation\n/finfo\t-> View Information You Family\n/finvite\t-> Invite Player To Member Family\n/funinvite\t-> Kick Player From Member Family\n/foffkick\t-> Kick Player Offline From Member Family\n/fsetrank\t-> Set Rank Member Family\n/f\t-> Chat OOC Family\n/fsafe\t-> Opened Storage Family\n/factionhelp\t-> Checking Command Family\n/clist\t-> Checking Goods Selling");
        ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "D{2c3e50}Nexus{FFFFFF} - "YELLOW_E"Family", str, "Close", "");
    }
    else
    {
        Error(playerid, "You Don't Join a Faction/Family Anywhere");
    }
    return 1;
}

CMD:setbadge(playerid, params[])
{
    if(pData[playerid][pFaction] == 0)
        return Error(playerid, "You must in faction member to use this command");

    if(pData[playerid][pFactionRank] < 11)
        return Error(playerid, "You must faction level 11 - 13!");

    static
        userid,
        badge;

    if(sscanf(params, "ud", userid, badge)) return Usage(playerid, "/setbadge [playerid] [badge id]");
    if(AccountData[userid][pFaction] != AccountData[playerid][pFaction]) return Error(playerid, "This player is'nt in your faction.");

    AccountData[userid][pBadge] = badge;
    SendCustomMessage(userid, "BADGE", "%s have set your badge to %s. %d", ReturnName(playerid), GetFactionRank(userid), badge);
    SendCustomMessage(playerid, "BADGE", "You have set badge for %s to %s. %03d", ReturnName(userid), GetFactionRank(userid), badge);
    return 1;
}

// CMD:showbadge(playerid, params[])
// {
//     static
//         userid;

//     if(pData[playerid][pFaction] == 0)
//         return Error(playerid, "You must in faction member to use this command");

//     if(sscanf(params, "u", userid))
//         return Usage(playerid, "/showbadge [playerid]");

//     if(userid == INVALID_PLAYER_ID || !IsPlayerNearPlayer(playerid, userid, 5.0))
//         return Error(playerid, "That player is disconnected or not near you.");

//     new fac[24];
//     if(AccountData[playerid][pFaction] == 1)
//     {
//         fac = "Police";
//     }
//     else if(AccountData[playerid][pFaction] == 2)
//     {
//         fac = "Pemerintahan";
//     }
//     else if(AccountData[playerid][pFaction] == 3)
//     {
//         fac = "Medical";
//     }
//     else if(AccountData[playerid][pFaction] == 4)
//     {
//         fac = "News";
//     }
//     else if(AccountData[playerid][pFaction] == 5)
//     {
//         fac = "Lounge";
//     }
//     else if(AccountData[playerid][pFaction] == 6)
//     {
//         fac = "Maxim";
//     }
//     else if(AccountData[playerid][pFaction] == 7)
//     {
//         fac = "Mechanic";
//     }
//     else
//     {
//         fac = "Citizen";
//     }

//     SendClientMessageEx(userid, COLOR_WHITE,"Official badge of %s", fac);
//     SendClientMessageEx(userid, COLOR_SYSTEM, "Full Name: "COLOR_GREEN"%s.", ReturnName(playerid));
//     SendClientMessageEx(userid, COLOR_SYSTEM, "Badge Number: "COLOR_GREEN"%03d.", pData[playerid][pBadge]);
//     SendClientMessageEx(userid, COLOR_SYSTEM, "Rank: "COLOR_GREEN"%s.", GetFactionRank(playerid));
//     SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s showing his badge.", ReturnName(userid));
//     return 1;
// }

CMD:or(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    new text[128];

    if(pData[playerid][pFaction] == 0)
        return Error(playerid, "You must in faction member to use this command");

    if(sscanf(params,"s[128]",text))
        return Usage(playerid, "/or(OOC radio) [text]");

    if(strval(text) > 128)
        return Error(playerid,"Text too long.");

    if(pData[playerid][pFaction] == 1) {
        SendFactionMessage(1, COLOR_RADIO, "* (( %s: %s ))", GetRPName(playerid), text);
        //format(mstr, sizeof(mstr), "[<RADIO>]\n* %s *", text);
        //SetPlayerChatBubble(playerid, mstr, COLOR_RADIO, 10.0, 3000);
    }
    else if(pData[playerid][pFaction] == 2) {
        SendFactionMessage(2, COLOR_RADIO, "* (( %s: %s ))", GetRPName(playerid), text);
        //format(mstr, sizeof(mstr), "[<RADIO>]\n* %s *", text);
        //SetPlayerChatBubble(playerid, mstr, COLOR_RADIO, 10.0, 3000);
    }
    else if(pData[playerid][pFaction] == 3) {
        SendFactionMessage(3, COLOR_RADIO, "* (( %s: %s ))", GetRPName(playerid), text);
        //format(mstr, sizeof(mstr), "[<RADIO>]\n* %s *", text);
        //SetPlayerChatBubble(playerid, mstr, COLOR_RADIO, 10.0, 3000);
    }
    else if(pData[playerid][pFaction] == 4) {
        SendFactionMessage(4, COLOR_RADIO, "* (( %s: %s ))", GetRPName(playerid), text);
        //format(mstr, sizeof(mstr), "[<RADIO>]\n* %s *", text);
        //SetPlayerChatBubble(playerid, mstr, COLOR_RADIO, 10.0, 3000);
    }
    else if(pData[playerid][pFaction] == 5) {
        SendFactionMessage(5, COLOR_RADIO, "* (( %s: %s ))", GetRPName(playerid), text);
        //format(mstr, sizeof(mstr), "[<RADIO>]\n* %s *", text);
        //SetPlayerChatBubble(playerid, mstr, COLOR_RADIO, 10.0, 3000);
    }
    else if(pData[playerid][pFaction] == 6) {
        SendFactionMessage(6, COLOR_RADIO, "* (( %s: %s ))", GetRPName(playerid), text);
        //format(mstr, sizeof(mstr), "[<RADIO>]\n* %s *", text);
        //SetPlayerChatBubble(playerid, mstr, COLOR_RADIO, 10.0, 3000);
    }
    else if(pData[playerid][pFaction] == 7) {
        SendFactionMessage(7, COLOR_RADIO, "* (( %s: %s ))", GetRPName(playerid), text);
        //format(mstr, sizeof(mstr), "[<RADIO>]\n* %s *", text);
        //SetPlayerChatBubble(playerid, mstr, COLOR_RADIO, 10.0, 3000);
    }
    else
            return Error(playerid, "You are'nt in any faction");
    return 1;
}

// CMD:r(playerid, params[])
// {
//     new text[128], mstr[212];

    // if(pData[playerid][pInjured] == 1)
    //     return Error(playerid, "You injured at the moment.");

    // if(pData[playerid][pFaction] == 0)
    //     return Error(playerid, "You must in faction member to use this command");

//     if(sscanf(params,"s[128]",text))
//         return Usage(playerid, "/r(adio) [text]");

//     if(strval(text) > 128)
//         return Error(playerid,"Text too long.");

//     if(pData[playerid][pTogWT] == 1)
//         return Error(playerid, "Your radio is turned off!");

//     if(pData[playerid][pFaction] == 1) {
//         SendFactionMessage(1, COLOR_RADIO, "{4169E1}[RADIO] %s %s: %s", GetFactionRank(playerid), ReturnName2(playerid), text);
//         format(mstr, sizeof(mstr), "RADIO\n* %s *", text);
//         SetPlayerChatBubble(playerid, mstr, COLOR_BLUE, 10.0, 3000);
//     }
//     else if(pData[playerid][pFaction] == 2) {
//         SendFactionMessage(2, COLOR_RADIO, "{4169E1}[RADIO] %s %s: %s", GetFactionRank(playerid), ReturnName2(playerid), text);
//         format(mstr, sizeof(mstr), "RADIO\n* %s *", text);
//         SetPlayerChatBubble(playerid, mstr, COLOR_PINK, 10.0, 3000);
//     }
//     else if(pData[playerid][pFaction] == 3) {
//         SendFactionMessage(3, COLOR_RADIO, "{4169E1}[RADIO] %s %s: %s", GetFactionRank(playerid), ReturnName2(playerid), text);
//         format(mstr, sizeof(mstr), "RADIO\n* %s *", text);
//         SetPlayerChatBubble(playerid, mstr, COLOR_PINK, 10.0, 3000);
//     }
//     else if(pData[playerid][pFaction] == 4) {
//         SendFactionMessage(4, COLOR_RADIO, "{4169E1[RADIO] %s %s: %s", GetFactionRank(playerid), ReturnName2(playerid), text);
//         format(mstr, sizeof(mstr), "RADIO\n* %s *", text);
//         SetPlayerChatBubble(playerid, mstr, COLOR_ORANGE, 10.0, 3000);
//     }
//     else if(pData[playerid][pFaction] == 5) {
//         SendFactionMessage(5, COLOR_RADIO, "{4169E1[RADIO] %s %s: %s", GetFactionRank(playerid), ReturnName2(playerid), text);
//         format(mstr, sizeof(mstr), "RADIO\n* %s *", text);
//         SetPlayerChatBubble(playerid, mstr, COLOR_ORANGE, 10.0, 3000);
//     }
//     else if(pData[playerid][pFaction] == 6) {
//         SendFactionMessage(6, COLOR_RADIO, "{4169E1[RADIO] %s %s: %s", GetFactionRank(playerid), ReturnName2(playerid), text);
//         format(mstr, sizeof(mstr), "RADIO\n* %s *", text);
//         SetPlayerChatBubble(playerid, mstr, COLOR_ORANGE, 10.0, 3000);
//     }
//     else if(pData[playerid][pFaction] == 7) {
//         SendFactionMessage(7, COLOR_RADIO, "{4169E1[RADIO] %s %s: %s", GetFactionRank(playerid), ReturnName2(playerid), text);
//         format(mstr, sizeof(mstr), "RADIO\n* %s *", text);
//         SetPlayerChatBubble(playerid, mstr, COLOR_ORANGE, 10.0, 3000);
//     }
//     else
//         return Error(playerid, "You are'nt in any faction");
//     return 1;
// }

CMD:od(playerid, params[])
{
    new text[128];

    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pFaction] == 0)
        return Error(playerid, "You must in faction member to use this command");

    if(sscanf(params,"s[128]",text))
        return Usage(playerid, "/od(OOC departement) [text]");

    if(strval(text) > 128)
        return Error(playerid,"Text too long.");

    for(new fid = 1; fid < 5; fid++)
    {
        if(pData[playerid][pFaction] == 1) {
            SendFactionMessage(fid, 0xFFD7004A, "{4169E1}(( {FFD700}%s: %s {4169E1}))", ReturnName(playerid), text);
            //format(mstr, sizeof(mstr), "[<DEPARTEMENT>]\n* %s *", text);
            //SetPlayerChatBubble(playerid, mstr, 0xFFD7004A, 10.0, 3000);
        }
        else if(pData[playerid][pFaction] == 2) {
            SendFactionMessage(fid, 0xFFD7004A, "{(( %s: %s ))", ReturnName(playerid), text);
            //format(mstr, sizeof(mstr), "[<DEPARTEMENT>]\n* %s *", text);
            //SetPlayerChatBubble(playerid, mstr, 0xFFD7004A, 10.0, 3000);
        }
        else if(pData[playerid][pFaction] == 3) {
            SendFactionMessage(fid, 0xFFD7004A, "{FA8072}(( {FFD700}%s: %s {FA8072}))", ReturnName(playerid), text);
            //format(mstr, sizeof(mstr), "[<DEPARTEMENT>]\n* %s *", text);
            //SetPlayerChatBubble(playerid, mstr, 0xFFD7004A, 10.0, 3000);
        }
        else if(pData[playerid][pFaction] == 4) {
            SendFactionMessage(fid, 0xFFD7004A, "{DB881A}(( {FFD700}%s: %s {DB881A}))", ReturnName(playerid), text);
            //format(mstr, sizeof(mstr), "[<DEPARTEMENT>]\n* %s *", text);
            //SetPlayerChatBubble(playerid, mstr, 0xFFD7004A, 10.0, 3000);
        }
        else
                return Error(playerid, "You are'nt in any faction");
    }
    return 1;
}

CMD:d(playerid, params[])
{
    new text[128];

    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pFaction] == 0)
        return Error(playerid, "You Must In Faction Member To Use This Command");

    if(sscanf(params,"s[128]",text))
        return Usage(playerid, "/d(epartement) [text]");

    if(strval(text) > 128)
        return Error(playerid,"Text Too Long");

    for(new fid = 1; fid < 5; fid++)
    {
        if(pData[playerid][pFaction] == 1)
        {
            SendFactionMessage(fid, COLOR_DEPARTMENT, "{4169E1}[PD] %s %s{FFD700}: %s", GetFactionRank(playerid), ReturnName2(playerid), text);
        }
        else if(pData[playerid][pFaction] == 2)
        {
            SendFactionMessage(fid, COLOR_DEPARTMENT, "{FFD700}[SG] %s %s{FFFFFF}: %s", GetFactionRank(playerid),  ReturnName2(playerid), text);
        }
        else if(pData[playerid][pFaction] == 3)
        {
            SendFactionMessage(fid, COLOR_DEPARTMENT, "{FA8072}[FD] %s %s{FFD700}: %s", GetFactionRank(playerid),  ReturnName2(playerid), text);
        }
        else if(pData[playerid][pFaction] == 4)
        {
            SendFactionMessage(fid, COLOR_DEPARTMENT, "{DB881A}[SA] %s %s{FFD700}: %s", GetFactionRank(playerid),  ReturnName2(playerid), text);
        }
        else
                return Error(playerid, "You Are'nt In Any Faction");
    }
    return 1;
}

// CMD:r(playerid, params[])
// {
//     new text[128];

//     if(pData[playerid][pInjured] == 1)
//         return Error(playerid, "You injured at the moment.");

//     if(pData[playerid][pFaction] == 0)
//         return Error(playerid, "You must in faction member to use this command");

//     if(sscanf(params,"s[128]",text))
//         return Usage(playerid, "/r(adio) [text]");

//     if(pData[playerid][pTogWT] == 1)
//         return Error(playerid, "Your radio is turned off!");

//     if(strval(text) > 128)
//         return Usage(playerid,"Text too long.!.");

//     SendFactionMessage(pData[playerid][pFaction], COLOR_RADIO, "[RADIO] %s %s: %s %s", GetFactionRank(playerid), ReturnName2(playerid), FormatRadio(playerid, text));
//     return 1;
// }

CMD:m(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pFaction] <= 0)
        return Error(playerid, "You are not faction!");

    if(pData[playerid][pOnDuty] <= 0)
        return Error(playerid, "Kamu harus On duty untuk menggunakan megaphone!");

    if(isnull(params)) return Usage(playerid, "/m(egaphone) [text]");

    if(strlen(params) > 64)
    {
        SendNearbyMessage(playerid, 60.0, COLOR_YELLOW, "[MEGAPHONE] %s : %.64s", ReturnName2(playerid), params);
        SendNearbyMessage(playerid, 60.0, COLOR_YELLOW, "...%s", params[64]);
    }
    else
    {
        SendNearbyMessage(playerid, 60.0, COLOR_YELLOW, "[MEGAPHONE] %s : %s", ReturnName2(playerid), params);
    }
    return 1;
}

CMD:setrank(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    new rank, otherid;
    if(pData[playerid][pFactionLead] == 0 && pData[playerid][pFactionRank] > 13)
        return Error(playerid, "You must faction leader!");

    if(sscanf(params, "ud", otherid, rank))
        return Usage(playerid, "/setrank [playerid/PartOfName] [rank 1-12]");

    if(otherid == INVALID_PLAYER_ID)
        return Error(playerid, "Invalid ID.");

    if(otherid == playerid)
        return Error(playerid, "Invalid ID.");

    if(pData[otherid][pFaction] != pData[playerid][pFaction])
        return Error(playerid, "This player is not in your devision!");

    if(rank < 1 || rank > 12)
        return Error(playerid, "rank must 1 - 12 only");

    pData[otherid][pFactionRank] = rank;
    Servers(playerid, "You has set %s faction rank to level %d", pData[otherid][pName], rank);
    Servers(otherid, "%s has set your faction rank to level %d", GetRPName(playerid), rank);
    return 1;
}

CMD:uninvite(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pFaction] <= 0)
        return Error(playerid, "You are not faction!");

    if(pData[playerid][pFactionRank] < 5)
        return Error(playerid, "You must faction level 5 - 6!");

    if(!pData[playerid][pOnDuty])
        return Error(playerid, "You must on duty!.");
    new otherid;
    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/uninvite [playerid/PartOfName]");

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Invalid ID.");

    if(otherid == playerid)
        return Error(playerid, "Invalid ID.");

    if(pData[otherid][pFactionRank] > pData[playerid][pFactionRank])
        return Error(playerid, "You cant kick him.");

    pData[otherid][pFactionRank] = 0;
    pData[otherid][pFaction] = 0;
    pData[otherid][pOnDutyTime] = 0;
    Servers(playerid, "Anda telah mengeluarkan %s dari faction.", pData[otherid][pName]);
    Servers(otherid, "%s telah mengkick anda dari faction.", GetRPName(playerid));
    return 1;
}

CMD:invite(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pFaction] <= 0)
        return Error(playerid, "You are not faction!");

    if(pData[playerid][pFactionRank] < 5)
        return Error(playerid, "You must faction level 5 - 6!");

    if(!pData[playerid][pOnDuty])
        return Error(playerid, "You must on duty!.");
    new otherid;
    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/invite [playerid/PartOfName]");

    if(!IsPlayerConnected(otherid))
        return Error(playerid, "Invalid ID.");

    if(otherid == playerid)
        return Error(playerid, "Invalid ID.");

    if(!NearPlayer(playerid, otherid, 5.0))
        return Error(playerid, "You must be near this player.");

    if(pData[otherid][pFamily] != -1)
        return Error(playerid, "Player tersebut sudah bergabung family");

    if(pData[otherid][pFaction] != 0)
        return Error(playerid, "Player tersebut sudah bergabung faction!");


    pData[otherid][pFacInvite] = pData[playerid][pFaction];
    pData[otherid][pFacOffer] = playerid;
    Servers(playerid, "Anda telah menginvite %s untuk menjadi faction.", pData[otherid][pName]);
    Servers(otherid, "%s telah menginvite anda untuk menjadi faction. Type: /accept faction or /deny faction!", GetRPName(playerid));
    return 1;
}

forward DutyHour(playerid);
public DutyHour(playerid)
{
    if(pData[playerid][pOnDuty] < 1)
        return KillTimer(DutyTimer);

    pData[playerid][pDutyHour] += 1;
    if(pData[playerid][pDutyHour] == 3600)
    {
        if(pData[playerid][pFaction] == 1)
        {
            AddPlayerSalary(playerid, "Duty(SAPD)", 150);
            pData[playerid][pDutyHour] = 0;
            Servers(playerid, "Anda telah Duty selama 1 Jam dan Anda mendapatkan Pending Salary anda");
        }
        else if(pData[playerid][pFaction] == 2)
        {
            AddPlayerSalary(playerid, "Duty(SAGS)", 150);
            pData[playerid][pDutyHour] = 0;
            Servers(playerid, "Anda telah Duty selama 1 Jam dan Anda mendapatkan Pending Salary anda");
        }
        else if(pData[playerid][pFaction] == 3)
        {
            AddPlayerSalary(playerid, "Duty(SAMD)", 150);
            pData[playerid][pDutyHour] = 0;
            Servers(playerid, "Anda telah Duty selama 1 Jam dan Anda mendapatkan Pending Salary anda");
        }
        else if(pData[playerid][pFaction] == 4)
        {
            AddPlayerSalary(playerid, "Duty(SANEWS)", 150);
            pData[playerid][pDutyHour] = 0;
            Servers(playerid, "Anda telah Duty selama 1 Jam dan Anda mendapatkan Pending Salary anda");
        }
        else if(pData[playerid][pFaction] == 5)
        {
            AddPlayerSalary(playerid, "Duty(LOUNGE)", 150);
            pData[playerid][pDutyHour] = 0;
            Servers(playerid, "Anda telah Duty selama 1 Jam dan Anda mendapatkan Pending Salary anda");
        }
        else if(pData[playerid][pFaction] == 6)
        {
            AddPlayerSalary(playerid, "Duty(MAXIM)", 150);
            pData[playerid][pDutyHour] = 0;
            Servers(playerid, "Anda telah Duty selama 1 Jam dan Anda mendapatkan Pending Salary anda");
        }
        else if(pData[playerid][pFaction] == 7)
        {
            AddPlayerSalary(playerid, "Duty(MEKANIK)", 150);
            pData[playerid][pDutyHour] = 0;
            Servers(playerid, "Anda telah Duty selama 1 Jam dan Anda mendapatkan Pending Salary anda");
        }
    }
    return 1;
}

CMD:showlicensecard(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pDriveLic] == 0) return ErrorMsg(playerid, "Anda tidak memiliki Driving License/SIM!");

    new strings[256];
    format(strings, sizeof(strings), "%s", GetPlayerAccent(playerid)); // TANGGAL LAHIR
    PlayerTextDrawSetString(playerid, SIMAVAKIN[playerid][19], strings);

    new sext[40];
    if(pData[playerid][pGender] == 1) { sext = "Male"; } else { sext = "Female"; }

    format(strings, sizeof(strings), "%s", sext); // GENDER KTP
    PlayerTextDrawSetString(playerid, SIMAVAKIN[playerid][21], strings);

    format(strings, sizeof(strings), "A");
    PlayerTextDrawSetString(playerid,  SIMAVAKIN[playerid][12], strings);

    // Set name player
    format(strings, sizeof(strings), sprintf("%s", GetRPName(playerid)));
    PlayerTextDrawSetString(playerid, SIMAVAKIN[playerid][17], strings);

    // Set birtdate
    format(strings, sizeof(strings), "%s", pData[playerid][pAge]);
    PlayerTextDrawSetString(playerid, SIMAVAKIN[playerid][24], strings);

    // Set Expired
    format(strings, sizeof(strings), "%s", ConvertTimestamp(Timestamp:pData[playerid][pDriveLicTime]));
    PlayerTextDrawSetString(playerid, SIMAVAKIN[playerid][23], strings);

    for(new txd; txd < 25; txd++)
    {
        PlayerTextDrawShow(playerid, SIMAVAKIN[playerid][txd]);
    }
    SetTimerEx("notifitemsktp", 6000, false, "i", playerid);
    return 1;
}

CMD:showlicenseb(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pTruckerLic] == 0) return ErrorMsg(playerid, "Anda tidak memiliki B License/SIM!");

    new strings[256];
    format(strings, sizeof(strings), "%s", GetPlayerAccent(playerid)); // TANGGAL LAHIR
    PlayerTextDrawSetString(playerid, SIMAVAKIN[playerid][19], strings);

    new sext[40];
    if(pData[playerid][pGender] == 1) { sext = "Male"; } else { sext = "Female"; }

    format(strings, sizeof(strings), "%s", sext); // GENDER KTP
    PlayerTextDrawSetString(playerid, SIMAVAKIN[playerid][21], strings);

    format(strings, sizeof(strings), "B");
    PlayerTextDrawSetString(playerid,  SIMAVAKIN[playerid][12], strings);

    // Set name player
    format(strings, sizeof(strings), sprintf("%s", GetRPName(playerid)));
    PlayerTextDrawSetString(playerid, SIMAVAKIN[playerid][17], strings);

    // Set birtdate
    format(strings, sizeof(strings), "%s", pData[playerid][pAge]);
    PlayerTextDrawSetString(playerid, SIMAVAKIN[playerid][24], strings);

    // Set Expired
    format(strings, sizeof(strings), "%s", ConvertTimestamp(Timestamp:pData[playerid][pTruckerLicTime]));
    PlayerTextDrawSetString(playerid, SIMAVAKIN[playerid][23], strings);

    for(new txd; txd < 25; txd++)
    {
        PlayerTextDrawShow(playerid, SIMAVAKIN[playerid][txd]);
    }
    SetTimerEx("notifitemsktp", 6000, false, "i", playerid);
    return 1;
}

CMD:showlicensec(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pBoatLic] == 0) return ErrorMsg(playerid, "Anda tidak memiliki C License/SIM!");

    new strings[256];
    format(strings, sizeof(strings), "%s", GetPlayerAccent(playerid)); // TANGGAL LAHIR
    PlayerTextDrawSetString(playerid, SIMAVAKIN[playerid][19], strings);

    new sext[40];
    if(pData[playerid][pGender] == 1) { sext = "Male"; } else { sext = "Female"; }

    format(strings, sizeof(strings), "%s", sext); // GENDER KTP
    PlayerTextDrawSetString(playerid, SIMAVAKIN[playerid][21], strings);

    format(strings, sizeof(strings), "C");
    PlayerTextDrawSetString(playerid,  SIMAVAKIN[playerid][12], strings);

    // Set name player
    format(strings, sizeof(strings), sprintf("%s", GetRPName(playerid)));
    PlayerTextDrawSetString(playerid, SIMAVAKIN[playerid][17], strings);

    // Set birtdate
    format(strings, sizeof(strings), "%s", pData[playerid][pAge]);
    PlayerTextDrawSetString(playerid, SIMAVAKIN[playerid][24], strings);

    // Set Expired
    format(strings, sizeof(strings), "%s", ConvertTimestamp(Timestamp:pData[playerid][pBoatLicTime]));
    PlayerTextDrawSetString(playerid, SIMAVAKIN[playerid][23], strings);

    for(new txd; txd < 25; txd++)
    {
        PlayerTextDrawShow(playerid, SIMAVAKIN[playerid][txd]);
    }
    SetTimerEx("notifitemsktp", 6000, false, "i", playerid);
    return 1;
}

CMD:showlicensed(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pFlyLic] == 0) return ErrorMsg(playerid, "Anda tidak memiliki D License/SIM!");

    new strings[256];
    format(strings, sizeof(strings), "%s", GetPlayerAccent(playerid)); // TANGGAL LAHIR
    PlayerTextDrawSetString(playerid, SIMAVAKIN[playerid][19], strings);

    new sext[40];
    if(pData[playerid][pGender] == 1) { sext = "Male"; } else { sext = "Female"; }

    format(strings, sizeof(strings), "%s", sext); // GENDER KTP
    PlayerTextDrawSetString(playerid, SIMAVAKIN[playerid][21], strings);


    format(strings, sizeof(strings), "D");
    PlayerTextDrawSetString(playerid,  SIMAVAKIN[playerid][12], strings);

    // Set name player
    format(strings, sizeof(strings), sprintf("%s", GetRPName(playerid)));
    PlayerTextDrawSetString(playerid, SIMAVAKIN[playerid][17], strings);

    // Set birtdate
    format(strings, sizeof(strings), "%s", pData[playerid][pAge]);
    PlayerTextDrawSetString(playerid, SIMAVAKIN[playerid][24], strings);

    // Set Expired
    format(strings, sizeof(strings), "%s", ConvertTimestamp(Timestamp:pData[playerid][pFlyLicTime]));
    PlayerTextDrawSetString(playerid, SIMAVAKIN[playerid][23], strings);

    for(new txd; txd < 25; txd++)
    {
        PlayerTextDrawShow(playerid, SIMAVAKIN[playerid][txd]);
    }
    SetTimerEx("notifitemsktp", 6000, false, "i", playerid);
    return 1;
}

CMD:givedrivedaysamp(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    new strings[640];
    new otherid = Player_Near(playerid);
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    if(IsPlayerInRangeOfPoint(otherid, 3, Float:x, Float:y, Float:z))
    {
        if(pData[playerid][pDriveLic] == 0) return ErrorMsg(playerid, "Anda tidak memiliki Driving License/SIM!");
        {
            format(strings, sizeof(strings), "%s", GetPlayerAccent(playerid)); // TANGGAL LAHIR
            PlayerTextDrawSetString(otherid, SIMAVAKIN[playerid][19], strings);

            new sext[40];
            if(pData[playerid][pGender] == 1) { sext = "Male"; } else { sext = "Female"; }

            format(strings, sizeof(strings), "%s", sext); // GENDER KTP
            PlayerTextDrawSetString(otherid, SIMAVAKIN[playerid][21], strings);


            format(strings, sizeof(strings), "A");
            PlayerTextDrawSetString(otherid,  SIMAVAKIN[playerid][12], strings);

            // Set name player
            format(strings, sizeof(strings), sprintf("%s", GetRPName(playerid)));
            PlayerTextDrawSetString(otherid, SIMAVAKIN[playerid][17], strings);

            // Set birtdate
            format(strings, sizeof(strings), "%s", pData[playerid][pAge]);
            PlayerTextDrawSetString(otherid, SIMAVAKIN[playerid][24], strings);

            // Set Expired
            format(strings, sizeof(strings), "%s", ConvertTimestamp(Timestamp:pData[playerid][pDriveLicTime]));
            PlayerTextDrawSetString(otherid, SIMAVAKIN[playerid][23], strings);

            for(new txd; txd < 25; txd++)
            {
                PlayerTextDrawShow(otherid, SIMAVAKIN[playerid][txd]);
            }
        }
    }
    SetTimerEx("notifitemsktp", 6000, false, "i", otherid);
    return 1;
}

CMD:givedriveb(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    new strings[640];
    new otherid = Player_Near(playerid);
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    if(IsPlayerInRangeOfPoint(otherid, 3, Float:x, Float:y, Float:z))
    {
        if(pData[playerid][pTruckerLic] == 0) return ErrorMsg(playerid, "Anda tidak memiliki B License/SIM!");
        {
            format(strings, sizeof(strings), "%s", GetPlayerAccent(playerid)); // TANGGAL LAHIR
            PlayerTextDrawSetString(otherid, SIMAVAKIN[playerid][19], strings);

            new sext[40];
            if(pData[playerid][pGender] == 1) { sext = "Male"; } else { sext = "Female"; }

            format(strings, sizeof(strings), "%s", sext); // GENDER KTP
            PlayerTextDrawSetString(otherid, SIMAVAKIN[playerid][21], strings);


            format(strings, sizeof(strings), "B");
            PlayerTextDrawSetString(otherid,  SIMAVAKIN[playerid][12], strings);

            // Set name player
            format(strings, sizeof(strings), sprintf("%s", GetRPName(playerid)));
            PlayerTextDrawSetString(otherid, SIMAVAKIN[playerid][17], strings);

            // Set birtdate
            format(strings, sizeof(strings), "%s", pData[playerid][pAge]);
            PlayerTextDrawSetString(otherid, SIMAVAKIN[playerid][24], strings);

            // Set Expired
            format(strings, sizeof(strings), "%s", ConvertTimestamp(Timestamp:pData[playerid][pTruckerLicTime]));
            PlayerTextDrawSetString(otherid, SIMAVAKIN[playerid][23], strings);

            for(new txd; txd < 25; txd++)
            {
                PlayerTextDrawShow(otherid, SIMAVAKIN[playerid][txd]);
            }
        }
    }
    SetTimerEx("notifitemsktp", 6000, false, "i", otherid);
    return 1;
}

CMD:givedrivec(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    new strings[640];
    new otherid = Player_Near(playerid);
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    if(IsPlayerInRangeOfPoint(otherid, 3, Float:x, Float:y, Float:z))
    {
        if(pData[playerid][pBoatLic] == 0) return ErrorMsg(playerid, "Anda tidak memiliki C License/SIM!");
        {
            format(strings, sizeof(strings), "%s", GetPlayerAccent(playerid)); // TANGGAL LAHIR
            PlayerTextDrawSetString(otherid, SIMAVAKIN[playerid][19], strings);

            new sext[40];
            if(pData[playerid][pGender] == 1) { sext = "Male"; } else { sext = "Female"; }

            format(strings, sizeof(strings), "%s", sext); // GENDER KTP
            PlayerTextDrawSetString(otherid, SIMAVAKIN[playerid][21], strings);


            format(strings, sizeof(strings), "C");
            PlayerTextDrawSetString(otherid,  SIMAVAKIN[playerid][12], strings);

            // Set name player
            format(strings, sizeof(strings), sprintf("%s", GetRPName(playerid)));
            PlayerTextDrawSetString(otherid, SIMAVAKIN[playerid][17], strings);

            // Set birtdate
            format(strings, sizeof(strings), "%s", pData[playerid][pAge]);
            PlayerTextDrawSetString(otherid, SIMAVAKIN[playerid][24], strings);

            // Set Expired
            format(strings, sizeof(strings), "%s", ConvertTimestamp(Timestamp:pData[playerid][pBoatLicTime]));
            PlayerTextDrawSetString(otherid, SIMAVAKIN[playerid][23], strings);

            for(new txd; txd < 25; txd++)
            {
                PlayerTextDrawShow(otherid, SIMAVAKIN[playerid][txd]);
            }
        }
    }
    SetTimerEx("notifitemsktp", 6000, false, "i", otherid);
    return 1;
}

CMD:givedrived(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    new strings[640];
    new otherid = Player_Near(playerid);
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    if(IsPlayerInRangeOfPoint(otherid, 3, Float:x, Float:y, Float:z))
    {
        if(pData[playerid][pFlyLic] == 0) return ErrorMsg(playerid, "Anda tidak memiliki D License/SIM!");
        {

            format(strings, sizeof(strings), "%s", GetPlayerAccent(playerid)); // TANGGAL LAHIR
            PlayerTextDrawSetString(otherid, SIMAVAKIN[playerid][19], strings);


            new sext[40];
            if(pData[playerid][pGender] == 1) { sext = "Male"; } else { sext = "Female"; }

            format(strings, sizeof(strings), "%s", sext); // GENDER KTP
            PlayerTextDrawSetString(otherid, SIMAVAKIN[playerid][21], strings);


            format(strings, sizeof(strings), "D");
            PlayerTextDrawSetString(otherid,  SIMAVAKIN[playerid][12], strings);

            // Set name player
            format(strings, sizeof(strings), sprintf("%s", GetRPName(playerid)));
            PlayerTextDrawSetString(otherid, SIMAVAKIN[playerid][17], strings);

            // Set birtdate
            format(strings, sizeof(strings), "%s", pData[playerid][pAge]);
            PlayerTextDrawSetString(otherid, SIMAVAKIN[playerid][24], strings);

            // Set Expired
            format(strings, sizeof(strings), "%s", ConvertTimestamp(Timestamp:pData[playerid][pFlyLicTime]));
            PlayerTextDrawSetString(otherid, SIMAVAKIN[playerid][23], strings);

            for(new txd; txd < 25; txd++)
            {
                PlayerTextDrawShow(otherid, SIMAVAKIN[playerid][txd]);
            }
        }
    }
    SetTimerEx("notifitemsktp", 6000, false, "i", otherid);
    return 1;
}

CMD:sksday(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pSksLic] == 0) return ErrorMsg(playerid, "Anda tidak memiliki surat keterangan sehat");

    new string[1000];
    format(string, sizeof(string), ""YELLOW_E"======SURAT KETERANGAN SEHAT======\n"WHITE_E"Nama : %s\nTanggal lahir : %s\nBerat Badan : %s\nTinggi Badan : %s\n\nMenerangkan bahwa:\n{DB881A}Orang ini dinyatakan sehat maupun mental dan fisik\n\n"WHITE_E"KETERANGAN & TANDA TANGAN\nBahwa Surat ini di Menyatakan sah dari mata Negara dan hukum \nMasa Berlaku %s", GetRPName(playerid), pData[playerid][pAge], pData[playerid][pBerat], pData[playerid][pTinggi], ConvertTimestamp(Timestamp:pData[playerid][pSksLicTime]));
    ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""SBLUE_E"Nexus -"WHITE_E" Keterangan Sehat", string, "Close","");
    return 1;
}

CMD:givesksday(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    new strings[1000];
    new otherid = Player_Near(playerid);
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    if(IsPlayerInRangeOfPoint(otherid, 3, Float:x, Float:y, Float:z))
    {
        if(pData[playerid][pSksLic] == 0) return ErrorMsg(playerid, "Anda tidak memiliki surat keterangan sehat");
        {
            format(strings, sizeof(strings), ""YELLOW_E"======SURAT KETERANGAN SEHAT======\n"WHITE_E"Nama : %s\nTanggal lahir : %s\nBerat Badan : %s\nTinggi Badan : %s\n\nMenerangkan bahwa:\n{DB881A}Orang ini dinyatakan sehat maupun mental dan fisik\n\n"WHITE_E"KETERANGAN & TANDA TANGAN\nBahwa Surat ini di Menyatakan sah dari mata Negara dan hukum \nMasa Berlaku %s", GetRPName(playerid), pData[playerid][pAge], pData[playerid][pBerat], pData[playerid][pTinggi], ConvertTimestamp(Timestamp:pData[playerid][pSksLicTime]));
            ShowPlayerDialog(otherid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""SBLUE_E"Nexus -"WHITE_E" Keterangan Sehat", strings, "Close","");
        }
    }
    return 1;
}


CMD:skckday(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You Injured At The Moment");
    if(pData[playerid][pSkckLic] == 0) return ErrorMsg(playerid, "You Don't Have Certificate of Good Conduct");

    new string[1000];
    format(string, sizeof(string), ""SBLUE_E"====== Certificate of Good Conduct ======\n"WHITE_E"Name : %s\nDate Of Birth : %s\nWeight : %s\nHeight : %s\n\nExplain That:\n{FF00FF}With This Letter You Are Officially Clean From Crime Record\n\n"WHITE_E"DESCRIPTION & SIGNATURE\nThat This Letter Is Declared Valid From The Eyes Of The State And The Law\n\nValidity Period %s", GetRPName(playerid), pData[playerid][pAge], pData[playerid][pBerat], pData[playerid][pTinggi], ConvertTimestamp(Timestamp:pData[playerid][pSkckLic]));
    ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} -"BLUE_E" Certificate of Good Conduct", string, "Close","");
    return 1;
}

CMD:giveskckday(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    new strings[1000];
    new otherid = Player_Near(playerid);
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    if(IsPlayerInRangeOfPoint(otherid, 3, Float:x, Float:y, Float:z))
    {
        if(pData[playerid][pSkckLic] == 0) return ErrorMsg(playerid, "You Don't Have Certificate of Good Conduct");
        {
            format(strings, sizeof(strings), ""SBLUE_E"====== Certificate of Good Conduct ======\n"WHITE_E"Name : %s\nDate Of Birth : %s\nWeight : %s\nHeight : %s\n\nExplain That:\n{FF00FF}With This Letter You Are Officially Clean From Crime Record\n\n"WHITE_E"DESCRIPTION & SIGNATURE\nThat This Letter Is Declared Valid From The Eyes Of The State And The Law\n\nValidity Period %s", GetRPName(playerid), pData[playerid][pAge], pData[playerid][pBerat], pData[playerid][pTinggi], ConvertTimestamp(Timestamp:pData[playerid][pSkckLic]));
            ShowPlayerDialog(otherid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} -"BLUE_E" Certificate of Good Conduct", strings, "Close","");
        }
    }
    return 1;
}

CMD:ktpdaysamp(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pIDCard] == 0) return Error(playerid, "Anda tidak memiliki id card!");
    {
        new strings[640];
        for(new idx; idx < 22; idx++)
        {
            PlayerTextDrawShow(playerid, KTPAVRPBARU[playerid][idx]);
        }

        format(strings, sizeof(strings), "%s", pData[playerid][pAge]); // UMUR FOTO
        PlayerTextDrawSetString(playerid, KTPAVRPBARU[playerid][19], strings);

        format(strings, sizeof(strings), sprintf("%s", GetRPName(playerid))); // NAMA KTP
        PlayerTextDrawSetString(playerid, KTPAVRPBARU[playerid][12], strings);

        new sext[40];
        if(pData[playerid][pGender] == 1) { sext = "Male"; } else { sext = "Female"; }

        format(strings, sizeof(strings), "%s", sext); // GENDER KTP
        PlayerTextDrawSetString(playerid, KTPAVRPBARU[playerid][20], strings);

        format(strings, sizeof(strings), "%s", GetPlayerAccent(playerid)); // TANGGAL LAHIR
        PlayerTextDrawSetString(playerid, KTPAVRPBARU[playerid][18], strings);

        format(strings, sizeof(strings), "%s", pData[playerid][pTinggi]); // TANGGAL LAHIR
        PlayerTextDrawSetString(playerid, KTPAVRPBARU[playerid][21], strings);

        SetTimerEx("notifitemsktp", 7000, false, "i", playerid);
    }

    return 1;
}



CMD:givektpdaysamp(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    new strings[640];
    new otherid = Player_Near(playerid);
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    if(IsPlayerInRangeOfPoint(otherid, 3, Float:x, Float:y, Float:z))
    {
        if(pData[playerid][pIDCard] == 0) return Error(playerid, "Anda tidak memiliki id card!");
        {
            for(new idx; idx < 25; idx++)
            {
                PlayerTextDrawShow(otherid, KTPAVRPBARU[playerid][idx]);
            }
            format(strings, sizeof(strings), "%s", pData[playerid][pAge]); // UMUR FOTO
            PlayerTextDrawSetString(otherid, KTPAVRPBARU[playerid][19], strings);

            format(strings, sizeof(strings), sprintf("%s", GetRPName(playerid))); // NAMA KTP
            PlayerTextDrawSetString(otherid, KTPAVRPBARU[playerid][12], strings);

            format(strings, sizeof(strings), "%s", pData[playerid][pTinggi]); // TANGGAL LAHIR
            PlayerTextDrawSetString(otherid, KTPAVRPBARU[playerid][21], strings);

            new sext[40];
            if(pData[playerid][pGender] == 1) { sext = "Male"; } else { sext = "Female"; }

            format(strings, sizeof(strings), "%s", sext); // GENDER KTP
            PlayerTextDrawSetString(otherid, KTPAVRPBARU[playerid][20], strings);

            format(strings, sizeof(strings), "%s", GetPlayerAccent(playerid)); // TANGGAL LAHIR
            PlayerTextDrawSetString(otherid, KTPAVRPBARU[playerid][18], strings);
        }
    }
    SetTimerEx("notifitemsktp", 6000, false, "i", otherid);
    return 1;
}

CMD:bpjsday(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    new strings[640];
    new otherid = Player_Near(playerid);
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    if(IsPlayerInRangeOfPoint(otherid, 3, Float:x, Float:y, Float:z))
    {
        if(pData[playerid][pBpjs] == 0) return Error(playerid, "Anda tidak memiliki bpjs card!");
        {
            for(new idx; idx < 20; idx++)
            {
                PlayerTextDrawShow(otherid, BPJSAVRP[playerid][idx]);
            }
            format(strings, sizeof(strings), "%s", pData[playerid][pAge]); // UMUR FOTO
            PlayerTextDrawSetString(otherid, BPJSAVRP[playerid][15], strings);

            format(strings, sizeof(strings), sprintf("%s", GetRPName(playerid))); // NAMA KTP
            PlayerTextDrawSetString(otherid, BPJSAVRP[playerid][12], strings);

            format(strings, sizeof(strings), "Valid : %s.", ConvertTimestamp(Timestamp:pData[playerid][pBpjsTime]));// MASA AKTIF
            PlayerTextDrawSetString(otherid, BPJSAVRP[playerid][16], strings);

            format(strings, sizeof(strings), "Address : %s", GetPlayerAccent(playerid)); // TANGGAL LAHIR
            PlayerTextDrawSetString(otherid, BPJSAVRP[playerid][13], strings);
        }
    }
    SetTimerEx("notifitemsktp", 6000, false, "i", otherid);
    return 1;
}

CMD:bpjslihat(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    new strings[640];

    if(pData[playerid][pBpjs] == 0) return Error(playerid, "Anda tidak memiliki bpjs card!");
    {
        for(new idx; idx < 20; idx++)
        {
            PlayerTextDrawShow(playerid, BPJSAVRP[playerid][idx]);
        }
        format(strings, sizeof(strings), "%s", pData[playerid][pAge]); // UMUR FOTO
        PlayerTextDrawSetString(playerid, BPJSAVRP[playerid][15], strings);

        format(strings, sizeof(strings), sprintf("%s", GetRPName(playerid))); // NAMA KTP
        PlayerTextDrawSetString(playerid, BPJSAVRP[playerid][12], strings);

        format(strings, sizeof(strings), "Valid : %s", ConvertTimestamp(Timestamp:pData[playerid][pBpjsTime])); // MASA AKTIF
        PlayerTextDrawSetString(playerid, BPJSAVRP[playerid][16], strings);

        format(strings, sizeof(strings), "Address : %s", GetPlayerAccent(playerid)); // TANGGAL LAHIR
        PlayerTextDrawSetString(playerid, BPJSAVRP[playerid][13], strings);
    }
    SetTimerEx("notifitemsktp", 6000, false, "i", playerid);
    return 1;
}

// CMD:flist(playerid, params[], help)
// {
//     if (!PlayerData[playerid][pLogged]) return ErrorMsg(playerid, "Kamu belum login.");

//     new string[2040], type[32];
//     strcat(string, "(ID) Name\tType\tOnline/Duty\n");
//     for (new i = 0; i != MAX_FACTIONS; i ++) if(FactionData[i][factionExists])
//     {

//         if(FactionData[i][factionType] != FACTION_COMMUNITY && FactionData[i][factionType] != FACTION_GANG)
//         {
//             switch(FactionData[i][factionType])
//             {
//                 case FACTION_POLICE: type="POLICE";
//                 case FACTION_GOV: type="PEMERINTAH";
//                 case FACTION_MEDIC: type="MEDIC";
//                 case FACTION_PEDAGANG: type="PEDAGANG";
//                 case FACTION_MECHANIC: type="MEKANIK";
//                 case FACTION_TRANSPORT: type="TRANSPORT";
//                 case FACTION_GANG: type="FAMILY";
//             }
//             format(string, sizeof(string), "%s"WHITE"(%d) {%06x}%s\t"WHITE"%s\t"WHITE"%d/%d\n", string, i, FactionData[i][factionColor] >>> 8, FactionData[i][factionName], type,FactionMember_GetCount(i),FactionMember_GetCount(i, 1));
//         }
//     }
//     Dialog_Show(playerid, ShowOnly, DIALOG_STYLE_TABLIST_HEADERS, ""YELLOW""SERVER_NAME""WHITE" - Factions List", string, "Close", "");
//     return 1;
// }
CMD:flist(playerid, params[])
{
    new sapdOnDuty = 0;
    new govOnline = 0;
    new samdOnDuty = 0;
    new sanaOnline = 0;
    new pdgOnline = 0;
    new maximOnline = 0;
    new mechOnline = 0;

    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (IsPlayerConnected(i))
        {
            if (pData[i][pFaction] == 1 && pData[i][pOnDuty]) // Faction ID untuk SAPD
            {
                sapdOnDuty++;
            }
            else if (pData[i][pFaction] == 2 && pData[i][pOnDuty])
            {
            	govOnline++;
            }
            else if (pData[i][pFaction] == 3 && pData[i][pOnDuty]) // Faction ID untuk SAMD
            {
                samdOnDuty++;
            }
            else if (pData[i][pFaction] == 4 && pData[i][pOnDuty])
            {
            	sanaOnline++;
            }
            else if (pData[i][pFaction] == 5 && pData[i][pOnDuty])
            {
            	pdgOnline++;
            }
            else if (pData[i][pFaction] == 6 && pData[i][pOnDuty])
            {
                maximOnline++;
            }
            else if (pData[i][pFaction] == 7 && pData[i][pOnDuty])
            {
                mechOnline++;
            }
        }
    }

    new str[500], info[500];
    format(str, sizeof(str), "{FFFFFF}Faction\t{00FF00}Online & Duty\n{0066FF}POLISI\t{FFFFFF}%d\n{FF8686}MEDIS\t{FFFFFF}%d\n{5C8459}PEMERINTAH\t{FFFFFF}%d\n{FFFF00}REPORTER\t{FFFFFF}%d\n{FF8900}PEDAGANG\t{FFFFFF}%d\n{FF5000}MAXIM\t{FFFFFF}%d\n{BABABA}MEKANIK\t{FFFFFF}%d", sapdOnDuty, samdOnDuty, govOnline, sanaOnline, pdgOnline, maximOnline, mechOnline);
    strcat(info, str);
    ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "Faction Online", info, "Tutup", "");
    return 1;
}

CMD:gov(playerid, params[])
{
	if(pData[playerid][pFaction] <= 0)
		return Error(playerid, "You are not faction!");

	if(pData[playerid][pFaction] == 1)
	{
		new lstr[1024];
		format(lstr, sizeof(lstr), "{0066FF}POLISI : %s {FFFFFF}: %s", pData[playerid][pName], params);
		SendClientMessageToAll(-1, lstr);
	}
	else if(pData[playerid][pFaction] == 2)
	{
		new lstr[1024];
		format(lstr, sizeof(lstr), "{5C8459}PEMERINTAH : %s {FFFFFF}: %s", pData[playerid][pName], params);
		SendClientMessageToAll(-1, lstr);
	}
	else if(pData[playerid][pFaction] == 3)
	{
		new lstr[1024];
		format(lstr, sizeof(lstr), "{FF8686}MEDIS : %s {FFFFFF}: %s", pData[playerid][pName], params);
		SendClientMessageToAll(-1, lstr);
	}
	else if(pData[playerid][pFaction] == 4)
	{
		new lstr[1024];
		format(lstr, sizeof(lstr), "{FFFF00}REPORTER : %s {FFFFFF}: %s", pData[playerid][pName], params);
		SendClientMessageToAll(-1, lstr);
	}
	else if(pData[playerid][pFaction] == 5)
	{
		new lstr[1024];
		format(lstr, sizeof(lstr), "{FF8900}PEDAGANG : %s {FFFFFF}: %s", pData[playerid][pName], params);
		SendClientMessageToAll(-1, lstr);
	}
	else if(pData[playerid][pFaction] == 6)
	{
		new lstr[1024];
		format(lstr, sizeof(lstr), "{FF5000}MAXIM : %s {FFFFFF}: %s", pData[playerid][pName], params);
		SendClientMessageToAll(-1, lstr);
	}
	else if(pData[playerid][pFaction] == 7)
	{
		new lstr[1024];
		format(lstr, sizeof(lstr), "{BABABA}MEKANIK : %s {FFFFFF}: %s", pData[playerid][pName], params);
		SendClientMessageToAll(-1, lstr);
	}
	return 1;
}