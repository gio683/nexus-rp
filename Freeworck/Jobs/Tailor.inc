CMD:benganjykol(playerid, params[])
{
    if(pData[playerid][pDutyTailor] == 0) return ErrorMsg(playerid, "You haven't taken the job from Sir. Andres!");
    if(AccountData[playerid][pHunger] < 15 || AccountData[playerid][pEnergy] < 15 || AccountData[playerid][pBladder] > 85) return ErrorMsg(playerid, "Kamu terlalu lelah untuk melakukan pekerjaan saat ini");
    if(AccountData[playerid][pProgress] == 0)
    {
        Dialog_Show(playerid, DialogPenjahit, DIALOG_STYLE_TABLIST_HEADERS, ""LIGHTBLUE"Nexus"WHITE" - Tailor", "Jenis\tDibutuhkan\tHasil\n1 Thread\t5 Wool\t1 Thread\n1 Cloth\t2 Thread\t1 Cloth\nJahit Clothes\t10 Thread + 3 Cloth\tClothes", "Pilih", "Keluar");
    }    
    return 1;
}

Function:GiveThread(playerid)
{
    Inventory_Remove(playerid, "Wool", 5);
    Inventory_Add(playerid, "Thread", 2384, 1);
    return 1;
}

Function:GiveCloth(playerid)
{
    Inventory_Remove(playerid, "Thread", 2);
    Inventory_Add(playerid, "Kain", 1642, 1);
    return 1;
}

Function:GiveClothes(playerid)
{
    AccountData[playerid][pBladder] += RandomEx(1, 2);
    
    Inventory_Remove(playerid, "Thread", 10);
    Inventory_Remove(playerid, "Kain", 3);
    Inventory_Add(playerid, "Pakaian", 2399, 1);
    return 1;
}

Dialog:DialogPenjahit(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;

    switch(listitem)
    {
        case 0: 
        {
            if(Inventory_Count(playerid, "Wool") < 5) return ErrorMsg(playerid, "Wool di inventory kamu tidak mencukupi untuk mengolah menjadi benang");
            if(AccountData[playerid][pProgress] == 0)
            {
                ShowProgressbar(playerid, "Sewing Thread", 6);

                SetTimerEx("GiveThread", 6000, false, "dd", playerid);

                ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 1, 0, 0, 0, 0, 1);
            }
        }
        case 1:
        {
            if(Inventory_Count(playerid, "Thread") < 2) return ErrorMsg(playerid, "Thread di inventory kamu tidak mencukupi untuk mengolah menjadi Thread");
            if(AccountData[playerid][pProgress] == 0)
            {
                ShowProgressbar(playerid, "Sewing Fabric", 8);

                SetTimerEx("GiveCloth", 8000, false, "dd", playerid);

                ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 1, 0, 0, 0, 0, 1);
            }
        }
        case 2:
        {
            if(Inventory_Count(playerid, "Thread") < 10) return ErrorMsg(playerid, "Thread di inventory kamu tidak mencukupi untuk mengolah menjadi pakaian");
            if(Inventory_Count(playerid, "Kain") < 3) return ErrorMsg(playerid, "Kain di inventory kamu tidak mencukupi untuk mengolah menjadi pakaian");
            if(AccountData[playerid][pProgress] == 0)
            {
                ShowProgressbar(playerid, "Sewing Clothes", 10);

                SetTimerEx("GiveClothes", 10000, false, "dd", playerid);

                ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 1, 0, 0, 0, 0, 1);
            }
        }
    }
    return 1;
}