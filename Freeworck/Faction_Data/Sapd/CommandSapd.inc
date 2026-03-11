//CMD SAPD
CMD:setdivisi(playerid, params[])
{
    if(pData[playerid][pFaction] != 1)
        return Error(playerid, "You must be a officer officer.");
    if(pData[playerid][pFactionRank] < 11)
        return Error(playerid, "You must be high rank!");

    new targetid, option;
    if(sscanf(params,"ui", targetid, option)) return Usage(playerid, "/setdivisi [player targetid or name] [0 = none 1 = Metrapolitan 2 = SWAT 3 = Air Support Unit 4 = GCLU]");
    if(!IsPlayerConnected(targetid)) return Error(playerid, "There is player not connect");
    Info(playerid, "Kamu telah di set Menjadi Anggota %s", GetDivisi(playerid));
    pData[targetid][pDivisi] = option;

    return 1;
}

CMD:undercover(playerid, params[])
{
    if(pData[playerid][pFaction] != 1)
        return Error(playerid, "You must be a officer officer.");

    if(pData[playerid][pFactionRank] < 3)
        return Error(playerid, "You are do not have authorized");

    if(pData[playerid][pDivisi] == 3)
    {
        switch (pData[playerid][pGender])
        {
            case 1: ShowPlayerSelectionMenu(playerid, MODEL_SELECTION_SAPDWar, "Police Uniform War:", sapdwar, sizeof(sapdwar));
            case 2: ShowPlayerSelectionMenu(playerid, MODEL_SELECTION_SAPDFemale, "Police Uniform:", sapdfemale, sizeof(sapdfemale));
        }
    }    
    return 1;
}

CMD:take(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pFaction] != 1)
        return Error(playerid, "You must be a sapd officer.");
    if(pData[playerid][pFactionRank] < 1)
        return Error(playerid, "You must be 1 rank level!");
    if(IsPlayerConnected(playerid))
    {
        new name[24], otherid;
        if(sscanf(params, "us[24]", otherid, name))
        {
            Usage(playerid, "/revoke [playerid] [name]");
            Info(playerid, "Names: kanabis, Marijuana, material, Lockpick, Kevlar, Vest, Redmoney, gold, weapon");
            return 1;
        }
        if(otherid == INVALID_PLAYER_ID || otherid == playerid || !NearPlayer(playerid, otherid, 3.0))
            return Error(playerid, "Invalid playerid!");

        if(strcmp(name,"kanabis",true) == 0)
        {
            if(Inventory_Count(otherid, "Kanabis") < 1)
                return Error(playerid, "Players don't have Kanabis");

            Inventory_Remove(otherid, "Kanabis", 999);
            SendClientMessageEx(playerid, COLOR_ARWIN, "TAKE: "WHITE_E"You managed to take all the kanabis belonging to %s", ReturnName2(otherid));
            SendClientMessageEx(otherid, COLOR_ARWIN, "TAKE: "WHITE_E"%s managed to take all your kanabis", ReturnName2(playerid));
        }
        else if(strcmp(name,"Marijuana",true) == 0)
        {
            if(Inventory_Count(otherid, "Marijuana") < 1)
                return Error(playerid, "Players don't have Marijuana");

            Inventory_Remove(otherid, "Marijuana", 999);
            SendClientMessageEx(playerid, COLOR_ARWIN, "TAKE: "WHITE_E"You managed to take all the marijuana belonging to %s", ReturnName2(otherid));
            SendClientMessageEx(otherid, COLOR_ARWIN, "TAKE: "WHITE_E"%s managed to take all your marijuana", ReturnName2(playerid));
        }
        else if(strcmp(name,"material",true) == 0)
        {
            if(Inventory_Count(otherid, "Material") < 1)
                return Error(playerid, "Players don't have material");

            Inventory_Remove(otherid, "Material", 99999);
            SendClientMessageEx(playerid, COLOR_ARWIN, "TAKE: "WHITE_E"You managed to take all the material belonging to %s", ReturnName2(otherid));
            SendClientMessageEx(otherid, COLOR_ARWIN, "TAKE: "WHITE_E"%s managed to take all your material", ReturnName2(playerid));
        }
        else if(strcmp(name,"Lockpick",true) == 0)
        {
            if(Inventory_Count(otherid, "Lockpick") < 1)
                return Error(playerid, "Players don't have Lockpick");

            Inventory_Remove(otherid, "Lockpick", 999);
            SendClientMessageEx(playerid, COLOR_ARWIN, "TAKE: "WHITE_E"You managed to take all the Lockpick belonging to %s", ReturnName2(otherid));
            SendClientMessageEx(otherid, COLOR_ARWIN, "TAKE: "WHITE_E"%s managed to take all your Lockpick", ReturnName2(playerid));
        }
        else if(strcmp(name,"Redmoney",true) == 0)
        {
            if(GetDirtyMoney(otherid) < 1)
                return Error(playerid, "Players don't have RedMoney");

            Inventory_Set(playerid, "Dirty Money", 1212, 0);
            SendClientMessageEx(playerid, COLOR_ARWIN, "TAKE: "WHITE_E"You managed to take all the RedMoney belonging to %s", ReturnName2(otherid));
            SendClientMessageEx(otherid, COLOR_ARWIN, "TAKE: "WHITE_E"%s managed to take all your RedMoney", ReturnName2(playerid));
        }        
        else if(strcmp(name,"Kevlar",true) == 0)
        {
            if(Inventory_Count(otherid, "Kevlar") < 1)
                return Error(playerid, "Players don't have Kevlar");

            Inventory_Remove(otherid, "Kevlar", 999);
            SendClientMessageEx(playerid, COLOR_ARWIN, "TAKE: "WHITE_E"You managed to take all the Kevlar belonging to %s", ReturnName2(otherid));
            SendClientMessageEx(otherid, COLOR_ARWIN, "TAKE: "WHITE_E"%s managed to take all your Kevlar", ReturnName2(playerid));
        }
        else if(strcmp(name,"Vest",true) == 0)
        {
            if(Inventory_Count(otherid, "Vest") < 1)
                return Error(playerid, "Players don't have Vest");

            Inventory_Remove(otherid, "Vest", 999);
            SendClientMessageEx(playerid, COLOR_ARWIN, "TAKE: "WHITE_E"You managed to take all the Vest belonging to %s", ReturnName2(otherid));
            SendClientMessageEx(otherid, COLOR_ARWIN, "TAKE: "WHITE_E"%s managed to take all your Vest", ReturnName2(playerid));
        }                        
        else if(strcmp(name,"Vest",true) == 0)
        {
            if(Inventory_Count(otherid, "Gold") < 1)
                return Error(playerid, "Players don't have Gold");

            Inventory_Remove(otherid, "Gold", 999);
            SendClientMessageEx(playerid, COLOR_ARWIN, "TAKE: "WHITE_E"You managed to take all the Vest belonging to %s", ReturnName2(otherid));
            SendClientMessageEx(otherid, COLOR_ARWIN, "TAKE: "WHITE_E"%s managed to take all your Vest", ReturnName2(playerid));
        }  
        else if(strcmp(name,"weapon",true) == 0)
        {
            ResetPlayerWeapons(otherid);
            SendClientMessageEx(playerid, COLOR_ARWIN, "TAKE: "WHITE_E"You take %s's weapon", ReturnName2(otherid));
            SendClientMessageEx(otherid, COLOR_ARWIN, "TAKE: "WHITE_E"%s picks up your weapon", ReturnName2(playerid));
        }
    }
    return 1;
}


CMD:createlic(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(!pData[playerid][pOnDuty])
        return Error(playerid, "You must on duty to give license.");

    if(pData[playerid][pFaction] != 1)
        return Error(playerid, "Kamu harus menjadi police officer.");

    if(IsPlayerConnected(playerid)) 
    {
        new name[24], otherid;
        if(sscanf(params, "us[24]d", otherid, name))
        {
            Usage(playerid, "/createlic [playerid] [name]");
            Info(playerid, "Names: drive, weapon, Boat, Trucker, AirPort, Skck");
            InfoMsg(playerid, "Names: drive, weapon, Boat, Trucker, AirPort, Skck");
            return 1;
        }
        if(otherid == INVALID_PLAYER_ID || otherid == playerid || !NearPlayer(playerid, otherid, 3.0))
            return Error(playerid, "Invalid playerid!");
            
        if(strcmp(name,"drive",true) == 0) 
        {

            if(pData[otherid][pDriveLic] == 1)
                return ErrorMsg(playerid, "Player tersebut sudah memiliki Drive license");

            pData[otherid][pDriveLic] = 1;
            pData[otherid][pDriveLicTime] = gettime() + (15 * 86400);           
            Info(playerid, "Kamu berhasil memberikan %s Driving license dengan masa berlaku 15 hari", ReturnName(otherid));
            Info(otherid, "%s telah memberikanmu Driving license dengan masa berlaku 15 hari", ReturnName(playerid));
            ApplyAnimation(playerid, "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0);
            ApplyAnimation(otherid, "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0);
            Server_AddMoney(350);
            SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Memberikan Surat Driving Kepada %s", ReturnName(playerid), ReturnName(otherid));         
        }
        else if(strcmp(name,"weapon",true) == 0) 
        {
            
            if(pData[otherid][pWeaponLic] == 1)
                return ErrorMsg(playerid, "Player tersebut sudah memiliki weapon license");

            pData[otherid][pWeaponLic] = 1;
            pData[otherid][pWeaponLicTime] = gettime() + (15 * 86400);
            Info(playerid, "Kamu berhasil memberikan %s weapon license dengan masa berlaku 15 hari", ReturnName(otherid));
            Info(otherid, "%s telah memberikanmu weapon license dengan masa berlaku 15 hari", ReturnName(playerid));
            ApplyAnimation(playerid, "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0);
            ApplyAnimation(otherid, "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0);
            Server_AddMoney(4000);
            SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Memberikan Surat Senjata Kepada %s", ReturnName(playerid), ReturnName(otherid));         
        }
        else if(strcmp(name,"Boat",true) == 0) 
        {
            
            if(pData[otherid][pBoatLic] == 1)
                return ErrorMsg(playerid, "Player tersebut sudah memiliki Boat license");

            pData[otherid][pBoatLic] = 1;
            pData[otherid][pBoatLicTime] = gettime() + (15 * 86400);
            Info(playerid, "Kamu berhasil memberikan %s Boat license dengan masa berlaku 15 hari", ReturnName(otherid));
            Info(otherid, "%s telah memberikanmu Boat license dengan masa berlaku 15 hari", ReturnName(playerid));
            ApplyAnimation(playerid, "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0);
            ApplyAnimation(otherid, "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0);
            Server_AddMoney(4000);
            SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Memberikan Surat Boat Kepada %s", ReturnName(playerid), ReturnName(otherid));            
        }   
        else if(strcmp(name,"Trucker",true) == 0) 
        {
            
            if(pData[otherid][pTruckerLic] == 1)
                return ErrorMsg(playerid, "Player tersebut sudah memiliki Trucker license");

            pData[otherid][pTruckerLic] = 1;
            pData[otherid][pTruckerLicTime] = gettime() + (15 * 86400);
            Info(playerid, "Kamu berhasil memberikan %s Trucker license dengan masa berlaku 15 hari", ReturnName(otherid));
            Info(otherid, "%s telah memberikanmu Trucker license dengan masa berlaku 15 hari", ReturnName(playerid));
            ApplyAnimation(playerid, "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0);
            ApplyAnimation(otherid, "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0);
            Server_AddMoney(4000);
            SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Memberikan Surat Trucker Kepada %s", ReturnName(playerid), ReturnName(otherid));         
        }   
        else if(strcmp(name,"AirPort",true) == 0) 
        {
            
            if(pData[otherid][pFlyLic] == 1)
                return ErrorMsg(playerid, "Player tersebut sudah memiliki AirPort license");

            pData[otherid][pFlyLic] = 1;
            pData[otherid][pFlyLicTime] = gettime() + (15 * 86400);
            Info(playerid, "Kamu berhasil memberikan %s AirPort license dengan masa berlaku 15 hari", ReturnName(otherid));
            Info(otherid, "%s telah memberikanmu AirPort license dengan masa berlaku 15 hari", ReturnName(playerid));
            ApplyAnimation(playerid, "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0);
            ApplyAnimation(otherid, "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0);
            Server_AddMoney(4000);
            SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Memberikan Surat AirPort Kepada %s", ReturnName(playerid), ReturnName(otherid));         
        }
        else if(strcmp(name,"Skck",true) == 0) 
        {
            
            if(pData[otherid][pSkckLic] == 1)
                return ErrorMsg(playerid, "Player tersebut sudah memiliki Skck license");

            pData[otherid][pSkckLic] = 1;
            pData[otherid][pSkckTime] = gettime() + (15 * 86400);
            Info(playerid, "Kamu berhasil memberikan %s Skck license dengan masa berlaku 15 hari", ReturnName(otherid));
            Info(otherid, "%s telah memberikanmu Skck license dengan masa berlaku 15 hari", ReturnName(playerid));
            ApplyAnimation(playerid, "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0);
            ApplyAnimation(otherid, "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0);
            Server_AddMoney(4000);
            SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Memberikan Surat Skck Kepada %s", ReturnName(playerid), ReturnName(otherid));            
        }                                           
    }   
    return 1;
}

CMD:revoke(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(!pData[playerid][pOnDuty])
        return Error(playerid, "You must on duty to give license.");

    if(pData[playerid][pFaction] != 1)
        return Error(playerid, "Kamu harus menjadi police officer.");

    if(IsPlayerConnected(playerid)) 
    {
        new name[24], otherid;
        if(sscanf(params, "us[24]d", otherid, name))
        {
            SyntaxMsg(playerid, "/revoke [playerid] [name]");
            Usage(playerid, "/revoke [playerid] [name]");
            Info(playerid, "Names: drive, weapon, Boat, Trucker, AirPort");
            InfoMsg(playerid, "Names: drive, weapon, Boat, Trucker, AirPort");
            return 1;
        }
        if(otherid == INVALID_PLAYER_ID || otherid == playerid || !NearPlayer(playerid, otherid, 3.0))
            return Error(playerid, "Invalid playerid!");
            
        if(strcmp(name,"drive",true) == 0) 
        {

            if(pData[otherid][pDriveLic] == 0)
                return ErrorMsg(playerid, "Player tersebut tidak memiliki Drive license");

            pData[otherid][pDriveLic] = 0;
            pData[otherid][pDriveLicTime] = 0;          
            Info(playerid, "Kamu berhasil menarik drive license milik %s", ReturnName(otherid));
            Info(otherid, "%s telah menarik drive license milikmu", ReturnName(playerid));
            SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah menarik Surat Driving Kepada %s", ReturnName(playerid), ReturnName(otherid));          
        }
        else if(strcmp(name,"weapon",true) == 0) 
        {
            
            if(pData[otherid][pWeaponLic] == 0)
                return Error(playerid, "Player tersebut tidak memiliki weapon license");

            pData[otherid][pWeaponLic] = 0;
            pData[otherid][pWeaponLicTime] = 0;
            Info(playerid, "Kamu berhasil menarik weapon license milik %s", ReturnName(otherid));
            Info(otherid, "%s telah menarik weapon license milikmu", ReturnName(playerid));
            SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah menarik Surat Senjata Kepada %s", ReturnName(playerid), ReturnName(otherid));          
        }
        else if(strcmp(name,"Boat",true) == 0) 
        {
            
            if(pData[otherid][pBoatLic] == 0)
                return Error(playerid, "Player tersebut tidak memiliki Boat license");

            pData[otherid][pBoatLic] = 0;
            pData[otherid][pBoatLicTime] = 0;
            Info(playerid, "Kamu berhasil menarik Boat license milik %s", ReturnName(otherid));
            Info(otherid, "%s telah menarik Boat license milikmu", ReturnName(playerid));
            SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah menarik Surat Boat Kepada %s", ReturnName(playerid), ReturnName(otherid));         
        }   
        else if(strcmp(name,"Trucker",true) == 0) 
        {
            
            if(pData[otherid][pTruckerLic] == 0)
                return Error(playerid, "Player tersebut tidak memiliki Trucker license");

            pData[otherid][pTruckerLic] = 0;
            pData[otherid][pTruckerLicTime] = 0;
            Info(playerid, "Kamu berhasil menarik Trucker license milik %s", ReturnName(otherid));
            Info(otherid, "%s telah menarik Trucker license milikmu", ReturnName(playerid));
            SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah menarik Surat Trucker Kepada %s", ReturnName(playerid), ReturnName(otherid));          
        }
        else if(strcmp(name,"AirPort",true) == 0) 
        {
            
            if(pData[otherid][pFlyLic] == 0)
                return Error(playerid, "Player tersebut tidak memiliki AirPort license");

            pData[otherid][pFlyLic] = 0;
            pData[otherid][pFlyLicTime] = 0;
            Info(playerid, "Kamu berhasil menarik AirPort license milik %s", ReturnName(otherid));
            Info(otherid, "%s telah menarik AirPort license milikmu", ReturnName(playerid));
            SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah menarik Surat AirPort Kepada %s", ReturnName(playerid), ReturnName(otherid));          
        }
        else if(strcmp(name,"Skck",true) == 0) 
        {
            
            if(pData[otherid][pSkckLic] == 0)
                return Error(playerid, "Player tersebut tidak memiliki Skck license");

            pData[otherid][pSkckLic] = 0;
            pData[otherid][pSkckTime] = 0;
            Info(playerid, "Kamu berhasil menarik Skck license milik %s", ReturnName(otherid));
            Info(otherid, "%s telah menarik Skck license milikmu", ReturnName(playerid));
            SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah menarik Surat Skck Kepada %s", ReturnName(playerid), ReturnName(otherid));         
        }                                       
    }   
    return 1;
}

alias:detain("undetain")
CMD:detain(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    new vehicleid = GetNearestVehicleToPlayer(playerid, 3.0, false), otherid;

    if(pData[playerid][pFaction] != 1)
        return Error(playerid, "You must be a SAPD.");
    
    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/detain [playerid/PartOfName]");

    if(otherid == INVALID_PLAYER_ID)
        return Error(playerid, "That player is disconnected.");

    if(otherid == playerid)
        return Error(playerid, "You cannot detained yourself.");

    if(!NearPlayer(playerid, otherid, 5.0))
        return Error(playerid, "You must be near this player.");

    if(!pData[otherid][pCuffed])
        return Error(playerid, "The player is not cuffed at the moment.");

    if(vehicleid == INVALID_VEHICLE_ID)
        return Error(playerid, "You are not near any vehicle.");

    if(GetVehicleMaxSeats(vehicleid) < 2)
        return Error(playerid, "You can't detain that player in this vehicle.");

    if(IsPlayerInVehicle(otherid, vehicleid))
    {
        TogglePlayerControllable(otherid, 1);

        RemoveFromVehicle(otherid);
        SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "%s opens the door and pulls %s out the vehicle.", ReturnName2(playerid), ReturnName2(otherid));
    }
    else
    {
        new seatid = GetAvailableSeat(vehicleid, 2);

        if(seatid == -1)
            return Error(playerid, "There are no more seats remaining.");

        TogglePlayerControllable(otherid, 0);

        //StopDragging(otherid);
        PutPlayerInVehicle(otherid, vehicleid, seatid);

        SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "%s opens the door and places %s into the vehicle.", ReturnName2(playerid), ReturnName2(otherid));
        ShowDiplay(otherid, "Bisnis UnLocked", sprintf("You've been ~r~detained~w~ by %s!", ReturnName2(playerid)), 4);
    }
    return 1;
}

CMD:cuff(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pFaction] == 1 || pData[playerid][pFaction] == 2)
    {
        if(!pData[playerid][pOnDuty])
            return Error(playerid, "You must on duty SAPD to use cuff.");
        
        new otherid;
        if(sscanf(params, "u", otherid))
            return Usage(playerid, "/cuff [playerid/PartOfName]");

        if(otherid == INVALID_PLAYER_ID)
            return Error(playerid, "That player is disconnected.");

        if(otherid == playerid)
            return Error(playerid, "You cannot handcuff yourself.");

        if(!NearPlayer(playerid, otherid, 5.0))
            return Error(playerid, "You must be near this player.");

        if(GetPlayerState(otherid) != PLAYER_STATE_ONFOOT)
            return Error(playerid, "The player must be onfoot before you can cuff them.");

        if(pData[otherid][pCuffed])
            return Error(playerid, "The player is already cuffed at the moment.");

        pData[otherid][pCuffed] = 1;
        SetPlayerSpecialAction(otherid, SPECIAL_ACTION_CUFFED);
        SetPlayerAttachedObject(otherid, 3, 19418, 0.000000, -0.011, 0.028, -0.022, -15.600012, -33.699977, -81.700035, 0.891999, 1.00, 1.168);

        new mstr[128];
        format(mstr, sizeof(mstr), "You've been ~r~cuffed~w~ by %s.", ReturnName2(playerid));
        InfoTD_MSG(otherid, 3500, mstr);
        

        SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s tightens a pair of handcuffs on %s's wrists.", ReturnName2(playerid), ReturnName2(otherid));
    }
    else
    {
        return Error(playerid, "You Are Not A SAPD.");
    }
    return 1;
}

CMD:uncuff(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pFaction] == 1 || pData[playerid][pFaction] == 2)
    {
    
        if(!pData[playerid][pOnDuty])
            return Error(playerid, "You must on duty SAPD to use cuff.");
        
        new otherid;
        if(sscanf(params, "u", otherid))
            return Usage(playerid, "/uncuff [playerid/PartOfName]");

        if(otherid == INVALID_PLAYER_ID)
            return Error(playerid, "That player is disconnected.");

        if(otherid == playerid)
            return Error(playerid, "You cannot uncuff yourself.");

        if(!NearPlayer(playerid, otherid, 5.0))
            return Error(playerid, "You must be near this player.");

        if(!pData[otherid][pCuffed])
            return Error(playerid, "The player is not cuffed at the moment.");

        static
            string[64];

        pData[otherid][pCuffed] = 0;
        SetPlayerSpecialAction(otherid, SPECIAL_ACTION_NONE);
        RemovePlayerAttachedObject(otherid, 3);
        
        format(string, sizeof(string), "You've been ~g~uncuffed~w~ by %s.", ReturnName2(playerid));
        InfoTD_MSG(otherid, 3500, string);

        SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s loosens the pair of handcuffs on %s's wrists.", ReturnName2(playerid), ReturnName2(otherid));
    }
    else
    {
        return Error(playerid, "You Are Not A SAPD.");
    }
    return 1;
}

CMD:sm(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    new MendungUpdate[500], countpd, countmd;

    new 
        begalstr[64],
        ladangstr[64],
        carstealstr[64],
        warungstr[64],
        perangstr[64];

    foreach(new i : Player) if(pData[i][pFaction] == 1)
    {
        countpd++;
    }

    foreach(new i : Player) if(pData[i][pFaction] == 3)
    {
        countmd++;
    }

    if(countpd > 3  && countpd < 5 && countmd > 1 && countmd < 3)
    {
        format(begalstr, sizeof(begalstr), "{00FF00}Cerah");
        format(ladangstr, sizeof(ladangstr), "{00FF00}Cerah");
        format(carstealstr, sizeof(carstealstr), "{00FF00}Cerah");
        format(warungstr, sizeof(warungstr), "{00FF00}Cerah");
    }
    else
    {
        format(begalstr, sizeof(begalstr), "Mendung");
        format(ladangstr, sizeof(ladangstr), "Mendung");
        format(carstealstr, sizeof(carstealstr), "Mendung");
        format(warungstr, sizeof(warungstr), "Mendung");
    }

    if(countpd > 5 && countmd > 3)
    {
        format(begalstr, sizeof(begalstr), "{00FF00}Cerah");
        format(ladangstr, sizeof(ladangstr), "{00FF00}Cerah");
        format(carstealstr, sizeof(carstealstr), "{00FF00}Cerah");
        format(warungstr, sizeof(warungstr), "{00FF00}Cerah");
        format(perangstr, sizeof(perangstr), "{00FF00}Cerah");
    }
    else
    {
        format(perangstr, sizeof(perangstr), "Mendung");
    }


    format(MendungUpdate, sizeof(MendungUpdate), "{FFFFFF}Roleplay Activities\t{FFFFFF}Requirements\t{FFFFFF}Status\n\
    {FFFFFF}Thieve/Pickpocket/Scam\t1 Police & 1 EMS\t%s\n\
    {BABABA}Farming/Crafting/Money Laundering\t2 Police & 1 EMS\t%s\n\
    {FFFFFF}Carsteal\t4 Police & 2 EMS\t%s\n\
    {BABABA}Stall Robbery\t4 Police & 2 EMS\t%s\n\
    {FFFFFF}War\t5 Police & 3 EMS\t%s\n\
    ", begalstr, ladangstr, carstealstr, warungstr, perangstr
    );

    ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "ModernCity Roleplay{FFFFFF} - Cloudy Status", MendungUpdate, "Close", "");   
    return 1;
}
CMD:team(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pFaction] != 1)
        return Error(playerid, "Kamu harus menjadi police officer.");
    if(pData[playerid][pFactionRank] < 1)
        return Error(playerid, "Kamu harus memiliki peringkat tertinggi!");
        
    new duty[16], lstr[1024];
    format(lstr, sizeof(lstr), "Name\tRank\tStatus\tDuty Time\n");
    foreach(new i: Player)
    {
        if(pData[i][pFaction] == 1)
        {
            switch(pData[i][pOnDuty])
            {
                case 0:
                {
                    duty = "Off Duty";
                }
                case 1:
                {
                    duty = ""BLUE_E"On Duty";
                }
            }
            format(lstr, sizeof(lstr), "%s%s(%d)\t%s(%d)\t%s\t%d detik", lstr, pData[i][pName], i, GetFactionRank(i), pData[i][pFactionRank], duty, pData[i][pOnDutyTime]);
            format(lstr, sizeof(lstr), "%s\n", lstr);
        }
    }
    format(lstr, sizeof(lstr), "%s\n", lstr);
    ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "SAPD Online", lstr, "Close", "");
    return 1;
}

CMD:flare(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pFaction] != 1)
        return Error(playerid, "Kamu harus menjadi police officer.");
        
    new Float:x, Float:y, Float:z, Float:a;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, a);
    
    if(IsValidDynamicObject(pData[playerid][pFlare]))
        DestroyDynamicObject(pData[playerid][pFlare]);
        
    pData[playerid][pFlare] = CreateDynamicObject(18728, x, y, z-2.8, 0, 0, a-90);
    Info(playerid, "Flare: request backup is actived! /destroyflare to delete flare.");
    SendFactionMessage(1, COLOR_RADIO, "[FLARE] "WHITE_E"Officer %s has request a backup in near (%s).", ReturnName(playerid), GetLocation(x, y, z));
    SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s deployed a flare on the ground.", ReturnName(playerid));
    return 1;
}

CMD:destroyflare(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pFaction] != 1)
        return Error(playerid, "Kamu harus menjadi police officer.");
        
    if(IsValidDynamicObject(pData[playerid][pFlare]))
        DestroyDynamicObject(pData[playerid][pFlare]);
    Info(playerid, "Your flare is deleted.");
    return 1;
}

// alias:detain("undetain")
// CMD:detain(playerid, params[])
// {
//     new vehicleid = GetNearestVehicleToPlayer(playerid, 3.0, false), otherid;

//     if(pData[playerid][pFaction] != 1)
//         return Error(playerid, "Kamu harus menjadi police officer.");
    
//     if(sscanf(params, "u", otherid))
//         return Usage(playerid, "/detain [playerid/PartOfName]");

//     if(otherid == INVALID_PLAYER_ID)
//         return Error(playerid, "That player is disconnected.");

//     if(otherid == playerid)
//         return Error(playerid, "You cannot detained yourself.");

//     if(!NearPlayer(playerid, otherid, 5.0))
//         return Error(playerid, "You must be near this player.");

//     if(!pData[otherid][pCuffed])
//         return Error(playerid, "The player is not cuffed at the moment.");

//     if(vehicleid == INVALID_VEHICLE_ID)
//         return Error(playerid, "You are not near any vehicle.");

//     if(GetVehicleMaxSeats(vehicleid) < 2)
//         return Error(playerid, "You can't detain that player in this vehicle.");

//     if(IsPlayerInVehicle(otherid, vehicleid))
//     {
//         TogglePlayerControllable(otherid, 1);

//         RemoveFromVehicle(otherid);
//         SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s opens the door and pulls %s out the vehicle.", ReturnName(playerid), ReturnName(otherid));
//     }
//     else
//     {
//         new seatid = GetAvailableSeat(vehicleid, 2);

//         if(seatid == -1)
//             return Error(playerid, "There are no more seats remaining.");

//         new
//             string[64];

//         format(string, sizeof(string), "You've been ~r~detained~w~ by %s.", ReturnName(playerid));
//         TogglePlayerControllable(otherid, 0);

//         //StopDragging(otherid);
//         PutPlayerInVehicle(otherid, vehicleid, seatid);

//         SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s opens the door and places %s into the vehicle.", ReturnName(playerid), ReturnName(otherid));
//         InfoTD_MSG(otherid, 3500, string);
//     }
//     return 1;
// }

// CMD:cuff(playerid, params[])
// {
//     if(pData[playerid][pFaction] == 1 || pData[playerid][pFaction] == 2)
//     {
//         if(!pData[playerid][pOnDuty])
//             return Error(playerid, "You must on duty to use cuff.");
        
//         new otherid;
//         if(sscanf(params, "u", otherid))
//             return Usage(playerid, "/cuff [playerid/PartOfName]");

//         if(otherid == INVALID_PLAYER_ID)
//             return Error(playerid, "That player is disconnected.");

//         if(otherid == playerid)
//             return Error(playerid, "You cannot handcuff yourself.");

//         if(!NearPlayer(playerid, otherid, 5.0))
//             return Error(playerid, "You must be near this player.");

//         if(GetPlayerState(otherid) != PLAYER_STATE_ONFOOT)
//             return Error(playerid, "The player must be onfoot before you can cuff them.");

//         if(pData[otherid][pCuffed])
//             return Error(playerid, "The player is already cuffed at the moment.");

//         pData[otherid][pCuffed] = 1;
//         SetPlayerSpecialAction(otherid, SPECIAL_ACTION_CUFFED);
        
//         new mstr[128];
//         format(mstr, sizeof(mstr), "You've been ~r~cuffed~w~ by %s.", ReturnName(playerid));
//         InfoTD_MSG(otherid, 3500, mstr);

//         SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s tightens a pair of handcuffs on %s's wrists.", ReturnName(playerid), ReturnName(otherid));
//     }
//     else
//     {
//         return Error(playerid, "You not police/gov.");
//     }
//     return 1;
// }

// CMD:uncuff(playerid, params[])
// {
//     if(pData[playerid][pFaction] == 1 || pData[playerid][pFaction] == 2)
//     {
    
//         if(!pData[playerid][pOnDuty])
//             return Error(playerid, "You must on duty to use cuff.");
        
//         new otherid;
//         if(sscanf(params, "u", otherid))
//             return Usage(playerid, "/uncuff [playerid/PartOfName]");

//         if(otherid == INVALID_PLAYER_ID)
//             return Error(playerid, "That player is disconnected.");

//         if(otherid == playerid)
//             return Error(playerid, "You cannot uncuff yourself.");

//         if(!NearPlayer(playerid, otherid, 5.0))
//             return Error(playerid, "You must be near this player.");

//         if(!pData[otherid][pCuffed])
//             return Error(playerid, "The player is not cuffed at the moment.");

//         static
//             string[64];

//         pData[otherid][pCuffed] = 0;
//         SetPlayerSpecialAction(otherid, SPECIAL_ACTION_NONE);

//         format(string, sizeof(string), "You've been ~g~uncuffed~w~ by %s.", ReturnName(playerid));
//         InfoTD_MSG(otherid, 3500, string);

//         SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s loosens the pair of handcuffs on %s's wrists.", ReturnName(playerid), ReturnName(otherid));
//     }
//     else
//     {
//         return Error(playerid, "You not police/gov.");
//     }
//     return 1;
// }

CMD:release(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pFaction] != 1)
        return Error(playerid, "Kamu harus menjadi police officer.");
    
    if(!IsPlayerInRangeOfPoint(playerid, 3.0, 1-695.18,750.94,836.99))
        return Error(playerid, "You must be near an arrest point.");

    new otherid;
    if(sscanf(params, "u", otherid))
    {
        Usage(playerid, "/release <ID/Name>");
        return true;
    }

    if(otherid == INVALID_PLAYER_ID)
        return Error(playerid, "Player tersebut belum masuk!");
    
    if(otherid == playerid)
        return Error(playerid, "You cant release yourself!");

    if(pData[otherid][pArrest] == 0)
        return Error(playerid, "The player isn't in arrest!");

    pData[otherid][pArrest] = 0;
    pData[otherid][pArrestTime] = 0;
    SetPlayerInterior(otherid, 0);
    SetPlayerVirtualWorld(otherid, 0);
    SetPlayerPositionEx(otherid, -1785.0458,877.2826,26.5942,148.6967, 2000);
    SetPlayerSpecialAction(otherid, SPECIAL_ACTION_NONE);

    SendFactionMessage(1, COLOR_BLUE, ""BLUE_E"RELEASE: "RED_E"%s "YELLOW_E"Has Been Release By "SBLUE_E"%s", ReturnName2(otherid), ReturnName2(playerid));
    return true;
}


CMD:arrest(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    static
        denda[52],
        totalcash[52],
        cellid,
        time,
        otherid,
        reason[128];

    if(pData[playerid][pFaction] != 1)
        return Error(playerid, "Kamu harus menjadi police officer.");
        
    if(!IsPlayerInRangeOfPoint(playerid, 3.0, -695.18,750.94,836.99))
        return Error(playerid, "You must be near an arrest point.");

    if(sscanf(params, "udds[52]s[128]", otherid, cellid, time, denda, reason))
        return Usage(playerid, "/arrest [playerid/PartOfName] [cell id] [minutes] [fine] [reason]");

    if(otherid == INVALID_PLAYER_ID || !NearPlayer(playerid, otherid, 5.0))
        return Error(playerid, "The player is disconnected or not near you.");

    if(time < 1 || time > 120)
        return Error(playerid, "The specified time can't be below 1 or above 120.");
        
    if(cellid < 1 || cellid > 4)
        return Error(playerid, "The specified cell id can't be below 1 or above 4.");

    format(totalcash, sizeof(totalcash), "%d00", strval(denda));
    TakeMoney(otherid, strval(totalcash));
    pData[otherid][pArrest] = cellid;
    pData[otherid][pArrestTime] = time * 60;
    
    SetPlayerArrest(otherid, cellid);

    new query[512];
    mysql_format(g_SQL, query, sizeof(query), "INSERT INTO arrestrecord(owner, reason, issued, date, fine) VALUES ('%d', '%s', '%s', CURRENT_TIMESTAMP(), '%d')", pData[otherid][pID], reason, ReturnName(playerid), strval(totalcash));
    mysql_tquery(g_SQL, query);
    SendFactionMessage(1, COLOR_BLUE, ""BLUE_E"ARREST: "RED_E"%s "YELLOW_E"Has Been Arrested By "SBLUE_E"%s", ReturnName2(otherid), ReturnName2(playerid));
    return 1;
}

CMD:getloc(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pFaction] != 1)
        return Error(playerid, "Kamu harus menjadi police officer.");

    new otherid;
    if(sscanf(params, "u", otherid))
    {
        Usage(playerid, "/getloc <ID/Name>");
        return true;
    }

    if(pData[playerid][pSuspectTimer] > 1)
        return Error(playerid, "Anad harus menunggu %d detik untuk melanjutkan GetLoc",pData[playerid][pSuspectTimer]);

    if(otherid == INVALID_PLAYER_ID)
        return Error(playerid, "Player tersebut belum masuk!");
    
    if(otherid == playerid)
        return Error(playerid, "You cant getloc yourself!");

    if(pData[otherid][pPhone] == 0) return Error(playerid, "Player tersebut belum memiliki Ponsel");
    if(pData[otherid][pUsePhone] == 0) return Error(playerid, "Tidak dapat mendeteksi lokasi, Ponsel tersebut yang dituju sedang Offline");

    new zone[MAX_ZONE_NAME];
    GetPlayer3DZone(otherid, zone, sizeof(zone));
    new Float:sX, Float:sY, Float:sZ;
    GetPlayerPos(otherid, sX, sY, sZ);
    SetPlayerCheckpoint(playerid, sX, sY, sZ, 5.0);
    pData[playerid][pSuspectTimer] = 120;
    Info(playerid, "Target Nama : %s", pData[otherid][pName]);
    Info(playerid, "Target Akun Twitter : %s", pData[otherid][pTwittername]);
    Info(playerid, "Lokasi : %s", zone);
    Info(playerid, "Nomer Telepon : %d", pData[otherid][pPhone]);
    return 1;
}

CMD:setsiren(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pFaction] != 1) return Error(playerid, "Kamu harus menjadi police officer.");
    new vehid = GetPlayerVehicleID(playerid), newstate;
    if(sscanf(params, "i", newstate)) return Usage(playerid, "/setsiren [state (0 - remove/1 - install)]");
    if(vehid == 0) return Error(playerid, "You have to be in vehicle.");
    if(!IsEngineVehicle(vehid))
            return Error(playerid, "Kamu tidak berada didalam kendaraan.");

    if(newstate == 0)
        UninstallVehicleSiren(vehid);

    else
        InstallVehicleSiren(vehid);

    Info(playerid, "You have set vehicle's siren state.");
    SetVehicleToRespawn(vehid);
    return 1;
}

CMD:ticket(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pFaction] != 1)
            return Error(playerid, "Kamu harus menjadi sapd officer.");
    
    new vehid, ticket;
    if(sscanf(params, "dd", vehid, ticket))
        return Usage(playerid, "/ticket [vehid] [ammount] | /checkveh - for find vehid");
    
    if(vehid == INVALID_VEHICLE_ID || !IsValidVehicle(vehid))
        return Error(playerid, "Invalid id");
    
    if(ticket < 0 || ticket > 500)
        return Error(playerid, "Ammount max of ticket is $1 - $500!");
    
    new nearid = GetNearestVehicleToPlayer(playerid, 5.0, false);
    
    foreach(new ii : PVehicles)
    {
        if(vehid == pvData[ii][cVeh])
        {
            if(vehid == nearid)
            {
                if(pvData[ii][cTicket] >= 2000)
                    return Error(playerid, "Kendaraan ini sudah mempunyai terlalu banyak ticket!");
                    
                pvData[ii][cTicket] += ticket;
                Info(playerid, "Anda telah menilang kendaraan %s(id: %d) dengan denda sejumlah "RED_E"%s", GetVehicleName(vehid), vehid, FormatMoney(ticket));
                return 1;
            }
            else return Error(playerid, "Anda harus berada dekat dengan kendaraan tersebut!");
        }
    }
    return 1;
}

CMD:checkveh(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pFaction] != 1)
        if(pData[playerid][pAdmin] < 1)
            return Error(playerid, "Kamu harus menjadi sapd officer.");
        
    static carid = -1;
    new vehicleid = GetNearestVehicleToPlayer(playerid, 3.0, false);

    if(vehicleid == INVALID_VEHICLE_ID || !IsValidVehicle(vehicleid))
        return Error(playerid, "You not in near any vehicles.");
    
    if((carid = Vehicle_Nearest(playerid)) != -1)
    {
        new query[128];
        mysql_format(g_SQL, query, sizeof(query), "SELECT username FROM players WHERE reg_id='%d'", pvData[carid][cOwner]);
        mysql_query(g_SQL, query);
        new rows = cache_num_rows();
        if(rows) 
        {
            new owner[32];
            cache_get_value_index(0, 0, owner);
            
            if(strcmp(pvData[carid][cPlate], "NoHave"))
            {
                Info(playerid, "ID: %d | Model: %s | Owner: %s | Plate: %s | Plate Time: %s", vehicleid, GetVehicleName(vehicleid), owner, pvData[carid][cPlate], ConvertTimestamp(Timestamp:pvData[carid][cPlateTime]));
            }
            else
            {
                Info(playerid, "ID: %d | Model: %s | Owner: %s | Plate: None | Plate Time: None", vehicleid, GetVehicleName(vehicleid), owner);
            }
        }
        else
        {
            Error(playerid, "This vehicle no owned found!");
            return 1;
        }
    }
    else
    {
        Error(playerid, "You are not in near owned private vehicle.");
        return 1;
    }   
    return 1;
}

// CMD:takemarijuana(playerid, params[])
// {
//     if(pData[playerid][pFaction] != 1)
//         return Error(playerid, "Kamu harus menjadi sapd officer.");
//     if(pData[playerid][pFactionRank] < 1)
//         return Error(playerid, "You must be 1 rank level!");

//     new otherid;
//     if(sscanf(params, "u", otherid))
//     {
//         Usage(playerid, "/takemarijuana <ID/Name> | Melenyapkan Marijuana");
//         return true;
//     }

//     if(!IsPlayerConnected(otherid) || otherid == INVALID_PLAYER_ID)
//         return Error(playerid, "Player tersebut belum masuk!");

//     if(!NearPlayer(playerid, otherid, 4.0))
//         return Error(playerid, "The specified player is disconnected or not near you.");
        
//     pData[otherid][pMarijuana] = 0;
//     Info(playerid, "Anda telah mengambil semua marijuana milik %s.", ReturnName(otherid));
//     Info(otherid, "Officer %s telah mengambil semua marijuana milik anda", ReturnName(playerid));
//     return 1;
// }

// CMD:takedl(playerid, params[])
// {
//     if(pData[playerid][pFaction] != 1)
//         return Error(playerid, "Kamu harus menjadi sapd officer.");
//     if(pData[playerid][pFactionRank] < 2)
//         return Error(playerid, "You must be 2 rank level!");

//     new otherid;
//     if(sscanf(params, "u", otherid))
//     {
//         Usage(playerid, "/takedl <ID/Name> | Tilang Driving License(SIM)");
//         return true;
//     }

//     if(!IsPlayerConnected(otherid) || otherid == INVALID_PLAYER_ID)
//         return Error(playerid, "Player tersebut belum masuk!");

//     if(!NearPlayer(playerid, otherid, 4.0))
//         return Error(playerid, "The specified player is disconnected or not near you.");
        
//     pData[otherid][pDriveLic] = 0;
//     pData[otherid][pDriveLicTime] = 0;
//     Info(playerid, "Anda telah menilang Driving License milik %s.", ReturnName(otherid));
//     Info(otherid, "Officer %s telah menilang Driving License milik anda", ReturnName(playerid));
//     return 1;
// }