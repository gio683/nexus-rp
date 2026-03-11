#include <YSI\y_hooks>
CreateCheckPointNambang()
{
    new str[150];
    format(str, sizeof(str), ""LG_E"ALT {ffffff}Meleburkan Stone");
    CreateDynamic3DTextLabel(str, COLOR_WHITE,1390.0831,-19.1311,1000.9615, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
    format(str, sizeof(str), ""LG_E"ALT {ffffff}Meleburkan Stone");
    CreateDynamic3DTextLabel(str, COLOR_WHITE, 1398.2627,-19.3555,1000.9615, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
    format(str, sizeof(str), ""LG_E"ALT {ffffff}Meleburkan Stone");
    CreateDynamic3DTextLabel(str, COLOR_WHITE, 1406.4912,-19.1462,1000.9615, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
}

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
    if(PRESSED(KEY_WALK) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        if(AccountData[playerid][pHunger] < 10 || AccountData[playerid][pEnergy] < 5) return ErrorMsg(playerid, "You're too tired to do any work right now");
        foreach(new i : Stones) if(IsPlayerInRangeOfPoint(playerid, 3.0, StoneData[i][stonePos][0], StoneData[i][stonePos][1], StoneData[i][stonePos][2]))
        {
            new stoneid = -1;
            if((stoneid = Stone_Nearest(playerid)) != -1)
            {
                if(pData[playerid][pDutyMiner] == 0) return ErrorMsg(playerid, "You haven't taken the job from Mr. Drem Joh!");
                if(pData[playerid][pProgress] == 0)
                {
                    AccountData[playerid][pJobTemp] = stoneid;

                    ApplyAnimation(playerid, "BASEBALL", "null", 4.1, 1, 0, 0, 0, 0, 1);
                    ApplyAnimation(playerid, "BASEBALL", "BAT_4", 4.1, 1, 0, 0, 0, 0, 1);
                            
                    SetPlayerAttachedObject(playerid, 3, 18634, 6, 0.078222, 0.000000, 0.110844, 298.897308, 264.126861, 193.350555, 1.000000, 1.000000, 1.000000); 

                    ShowProgressbar(playerid, "Mine", 12);
                    SetTimerEx("miner1", 12000, false, "dd", playerid); 
                }    
            }
        }
        else if(IsPlayerInRangeOfPoint(playerid, 15, 170.1507,640.1053,-0.0524))
        {
            return callcmd::cucibatuday(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 1, 1390.0831,-19.1311,1000.9615))
        {
            return callcmd::peleburanbatuday(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 1, 1398.2627,-19.3555,1000.9615))
        {
            return callcmd::peleburanbatuday(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 1, 1406.4912,-19.1462,1000.9615))
        {
            return callcmd::peleburanbatuday(playerid, "");
        }     
    }
    return 1;
}

CMD:cucibatuday(playerid, params[])
{
    if(pData[playerid][pProgress] == 0)
    {
        if(Inventory_Count(playerid, "Washing Stone") == 200) return ErrorMsg(playerid, "Kamu tidak ambil Washing Stone lagi (Max:200)");
        if(Inventory_Count(playerid, "Stone") < 5) return ErrorMsg(playerid, "Kamu tidak memiliki Stone (Min:5)");
        ShowProgressbar(playerid, "Mencuci Stone", 4);
        ApplyAnimation(playerid,"INT_HOUSE","wash_up", 4.1, 1, 1, 1, 1, 0, 1);
        SetTimerEx("miner2", 4000, false, "dd", playerid); 
    }    
    return 1;
}

CMD:peleburanbatuday(playerid, params[])
{
    if(pData[playerid][pProgress] == 0)
    {
        if(pData[playerid][pDutyMiner] == 0) return ErrorMsg(playerid, "You haven't taken the job from Mr. Drem Joh!");
        if(Inventory_Count(playerid, "Washing Stone") < 1)   return ErrorMsg(playerid, "Kamu tidak memiliki Washing Stone!"); 
        ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 1, 1, 1, 1, 0, 1);
        ShowProgressbar(playerid, "Washing Stone", 6);
        SetTimerEx("miner3", 6000, false, "dd", playerid); 
    }    
    return 1;
}


Function:miner1(playerid)
{
    Inventory_Add(playerid, "Stone", 905, RandomEx(1,5));
    return 1;
}

Function:miner2(playerid)
{
    Inventory_Add(playerid, "Washing Stone", 2936, 5);
    Inventory_Remove(playerid, "Stone", 5);
    return 1;
}

Function:miner3(playerid)
{              
    Inventory_Remove(playerid, "Washing Stone", 2);
    new rand = RandomEx(1,7);
    if(rand == 1)
    { 
        Inventory_Add(playerid, "Emas", 2936, 2);  
        pData[playerid][pBladder] += RandomEx(1,5);       
    }
    else if(rand == 2)
    {
        Inventory_Add(playerid, "Tembaga", 11748);    
    }
    else if(rand == 3)
    {
        Inventory_Add(playerid, "Besi", 1519, 5);            
    }
    else if(rand == 4)
    {              
        Inventory_Add(playerid, "Berlian", 2936, 1);
        pData[playerid][pBladder] += RandomEx(1,5);
        pData[playerid][pHunger] -= 1;
        pData[playerid][pEnergy] -= 1;
        
    }
    else if(rand == 5)
    {
        InfoMsg(playerid, "Stone Hancur");
        pData[playerid][pBladder] += RandomEx(1,5);
    }
    else if(rand == 6)
    {            
        Inventory_Add(playerid, "Tembaga", 11748);    
    }
    else if(rand == 7)
    {           
        Inventory_Add(playerid, "Besi", 1519, 5); 
    }               
    return 1;
}