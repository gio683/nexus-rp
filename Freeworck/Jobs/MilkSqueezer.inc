CMD:olahsusujan(playerid, params[])
{
    if(pData[playerid][pDutyMilk] == 0) return ErrorMsg(playerid, "You haven't taken the job from Mr. Adam!");
    if(Inventory_Count(playerid, "Milk") < 1)   return Error(playerid, "Kamu tidak memiliki Milk!"); 
    if(AccountData[playerid][pHunger] < 15 || AccountData[playerid][pEnergy] < 15) return ErrorMsg(playerid, "Kamu terlalu lelah untuk melakukan pekerjaan saat ini");
    if(IsPlayerInRangeOfPoint(playerid, 2.0, -341.7007,-1051.7642,59.2433))
    {
        if(pData[playerid][pProgress] == 0)
        {        
            Inventory_Close(playerid);
            ShowProgressbar(playerid, "Milk Proccesing", 8);
            SetTimerEx("GivePlayerBottleMilk", 8000, false, "dd", playerid);
            ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 1, 0, 0, 0, 0, 1);
        }    
    }     
    return 1;
}

CMD:perasusujand(playerid, params[])
{
    if(pData[playerid][pDutyMilk] == 0) return ErrorMsg(playerid, "You haven't taken the job from Mr. Adam!");
    if(Inventory_Count(playerid, "Botol Bekas") < 1)   return Error(playerid, "Kamu tidak memiliki Botol Bekas!"); 
    if(AccountData[playerid][pHunger] < 15 || AccountData[playerid][pEnergy] < 15) return ErrorMsg(playerid, "Kamu terlalu lelah untuk melakukan pekerjaan saat ini");
    if(pData[playerid][pProgress] == 0)
    {
        ShowProgressbar(playerid, "Expressing Milk", 6);
        SetTimerEx("GiveMilk", 6000, false, "dd", playerid); 
        ApplyAnimation(playerid, "BOMBER", "BOM_Plant", 4.1, 1, 1, 1, 0, 0, 1);  
    }        
    return 1;
}


Function:GiveMilk(playerid)
{
    Inventory_Remove(playerid, "Botol Bekas", 1);
    Inventory_Add(playerid, "Milk", 19570, 1);
    AccountData[playerid][pBladder] += RandomEx(1, 2);
    return 1;
}

Function:GivePlayerBottleMilk(playerid)
{
    Inventory_Remove(playerid, "Milk", 1);
    Inventory_Add(playerid, "Canned Milk", 19570, 1);
    return 1;
}