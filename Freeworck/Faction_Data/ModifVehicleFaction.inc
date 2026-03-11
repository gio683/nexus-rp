CMD:efv(playerid, params[])
{
    new vehicleid = GetPlayerVehicleID(playerid);

    foreach(new svid : SVPoint)
    {
        if(Iter_Contains(SVPoint, svid))
        {
            foreach(new vehid : FactionVeh)
            {            
                if(vehicleid == FactionVehicle[vehid][fvVeh])
                {            
                    if(IsPlayerInRangeOfPoint(playerid, 8.0, svData[svid][svPosX], svData[svid][svPosY], svData[svid][svPosZ]))
                    {
                        if(pData[playerid][pFaction] == 1)
                        {
                            Dialog_Show(playerid, DialogVFactionModif, DIALOG_STYLE_LIST, "Vehicle Menu", "Wheels Car\nNitro\nAir Support Unit Onlys", "Service", "Cancel"); 
                        }
                    }
                }
            }        
        }
    }  
    return 1;
}

//1010
Dialog:DialogVFactionModif(playerid, response, listitem, inputtext[])
{
	if (response)
	{
        switch(listitem)
        {
            case 0:
            {
                Dialog_Show(playerid, DialogVFactionWheels, DIALOG_STYLE_LIST, "Wheels", "Offroad\nMega\nWires\nTwist\nGrove\nImport\nAtomic\nAhab\nVirtual\nAccess\nTrance\nShadow\nRimshine\nClassic\nCutter\nSwitch\nDollar", "Confirm", "back");
            }
            case 1:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1010);
                        }
                    }
                }
            }
            case 2:
            {
                if(pData[playerid][pDivisi] == 3)
                {
                    Dialog_Show(playerid, DialogSultanModif, DIALOG_STYLE_LIST, "Modification Sultan", "Spray\nPaint Job\nSpoiler\nExhausts\nFront bumpers\nRear Bumpers", "Confirm", "back");
                }
                else
                {
                    InfoMsg(playerid, "You are not a Air Support Unit organization");
                }    
            }    
        }
    }
    return 1;
}

Dialog:DialogSultanModif(playerid, response, listitem, inputtext[])
{
    if (response)
    {
        switch(listitem)
        {
            case 0:
            {
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    Dialog_Show(playerid, DIALOG_COLORFC, DIALOG_STYLE_INPUT, "Color ID 1", "Enter the color id 1:(0 - 255)", "Next", "Close");
                }
            }
            case 1:
            {
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    Dialog_Show(playerid, DIALOG_PAINTJOBFC, DIALOG_STYLE_INPUT, "Paintjob", "Enter the vehicle paintjob id:(0 - 2 | 3 - Remove paintJob)", "Paintjob", "Close");
                }
            }
            case 2:
            {
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    Dialog_Show(playerid, DIALOG_SPOILERFC,DIALOG_STYLE_LIST,"Spoiler","Wheel Arc. Alien Spoiler\nWheel Arc. X-Flow Spoiler","Choose","back");
                }
            }
            case 3:
            {
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                     Dialog_Show(playerid, DIALOG_EXHAUSTSFC,DIALOG_STYLE_LIST,"Exhausts","Wheel Arc. Alien exhaust\nWheel Arc. X-Flow exhaust","Choose","back");
                }
            }
            case 4:
            {
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    Dialog_Show(playerid, DIALOG_FRONT_BUMPERSFC, DIALOG_STYLE_LIST, "Front bumpers", "Wheel Arc. Alien Bumper\nWheel Arc. X-Flow Bumper", "Confirm", "back");
                }
            }
            case 5:
            {
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    Dialog_Show(playerid, DIALO_REAR_BUMPERSFC, DIALOG_STYLE_LIST, "Rear bumpers", "Wheel Arc. Alien Bumper\nWheel Arc. X-Flow Bumper\nLow co. Chromer Bumper\nLow co. Slamin Bumper", "Confirm", "back");
                }
            }
        }
    }
    return 1;
}

Dialog:DIALO_REAR_BUMPERSFC(playerid, response, listitem, inputtext[])
{
    if (response)
    {
        switch(listitem)
        {
            case 0:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1141);
                        }
                    }
                }
            }
            case 1:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1140);
                        }
                    }
                }
            }  
        }
    }
    return 1;
}

Dialog:DIALOG_FRONT_BUMPERSFC(playerid, response, listitem, inputtext[])
{
    if (response)
    {
        switch(listitem)
        {
            case 0:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1169);
                        }
                    }
                }
            }
            case 1:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1170);
                        }
                    }
                }
            }  
        }
    }
    return 1;
}

Dialog:DIALOG_COLORFC(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        pData[playerid][pMechColor1] = floatround(strval(inputtext));
        
        if(pData[playerid][pMechColor1] < 0 || pData[playerid][pMechColor1] > 255)
            return Dialog_Show(playerid, DIALOG_SERVICE_COLOR, DIALOG_STYLE_INPUT, "Color ID 1", "Enter the color id 1:(0 - 255)", "Next", "Close");
        
        Dialog_Show(playerid, DIALOG_COLOR2FC, DIALOG_STYLE_INPUT, "Color ID 2", "Enter the color id 2:(0 - 255)", "Next", "Close");
    }
    return 1;
}

Dialog:DIALOG_COLOR2FC(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        pData[playerid][pMechColor2] = floatround(strval(inputtext));
        
        if(pData[playerid][pMechColor2] < 0 || pData[playerid][pMechColor2] > 255)
            return Dialog_Show(playerid, DIALOG_COLOR2FC, DIALOG_STYLE_INPUT, "Color ID 2", "Enter the color id 2:(0 - 255)", "Next", "Close");
        
        new vehicleid = GetPlayerVehicleID(playerid);
        foreach(new vehid : FactionVeh)
        {
            if(vehicleid == FactionVehicle[vehid][fvVeh])
            {
                ChangeVehicleColor(FactionVehicle[vehid][fvVeh], pData[playerid][pMechColor1], pData[playerid][pMechColor2]);
            }
        }
    }
    return 1;
}

Dialog:DIALOG_PAINTJOBFC(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        pData[playerid][pMechColor1] = floatround(strval(inputtext));
        
        if(pData[playerid][pMechColor1] < 0 || pData[playerid][pMechColor1] > 3)
            return Dialog_Show(playerid, DIALOG_PAINTJOBFC, DIALOG_STYLE_INPUT, "Paintjob", "Enter the vehicle paintjob id:(0 - 2 | 3 - Remove paintJob)", "Paintjob", "Close");
        
        new vehicleid = GetPlayerVehicleID(playerid);
        foreach(new vehid : FactionVeh)
        {
            if(vehicleid == FactionVehicle[vehid][fvVeh])
            {
                ChangeVehiclePaintjob(FactionVehicle[vehid][fvVeh], pData[playerid][pMechColor1]);
            }
        }  
    }
    return 1;
}

Dialog:DIALOG_SPOILERFC(playerid, response, listitem, inputtext[])
{
    if (response)
    {
        switch(listitem)
        {
            case 0:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1138);
                        }
                    }
                }
            }
            case 1:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1139);
                        }
                    }
                }
            }  
        }
    }
    return 1;
}

Dialog:DIALOG_EXHAUSTSFC(playerid, response, listitem, inputtext[])
{
    if (response)
    {
        switch(listitem)
        {
            case 0:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1028);
                        }
                    }
                }
            }
            case 1:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1029);
                        }
                    }
                }
            }  
        }
    }
    return 1;
}

Dialog:DialogVFactionWheels(playerid, response, listitem, inputtext[])
{
	if (response)
	{
        switch(listitem)
        {
            case 0:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1025);
                        }
                    }
                }
            }
            case 1:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1074);
                        }
                    }
                }
            }
            case 2:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1076);
                        }
                    }
                }
            }
            case 3:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1078);
                        }
                    }
                }
            }
            case 4:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1081);
                        }
                    }
                }
            }
            case 5:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1082);
                        }
                    }
                }
            }
            case 6:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1085);
                        }
                    }
                }
            }
            case 7:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1096);
                        }
                    }
                }
            }
            case 8:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1097);
                        }
                    }
                }
            }
            case 9:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1098);
                        }
                    }
                }
            }
            case 10:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1084);
                        }
                    }
                }
            }
            case 11:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1073);
                        }
                    }
                }
            }
            case 12:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1075);
                        }
                    }
                }
            }
            case 13:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1077);
                        }
                    }
                }
            }
            case 14:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1079);
                        }
                    }
                }
            }
            case 15:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1080);
                        }
                    }
                }
            }
            case 16:
            {
                new vehicleid = GetPlayerVehicleID(playerid);
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    foreach(new vehid : FactionVeh)
                    {
                        if(vehicleid == FactionVehicle[vehid][fvVeh])
                        {
                            AddVehicleComponent(FactionVehicle[vehid][fvVeh], 1083);
                        }
                    }
                }
            }
        }
    }
    return 1;
}
