new LoadingHpProgres[MAX_PLAYERS];
new TimerLoadingHp[MAX_PLAYERS];
new LoadingTimer[MAX_PLAYERS][128];

ShowLoadingHpBar(playerid, text[] = "", Times)
{   
    if(pData[playerid][pProgress] > 0) return 1;
    new Float:Value;
    LoadingHpProgres[playerid] = 0;
    Value = LoadingHpProgres[playerid] * 63.0/100;
    new Timer = Times*1000/100;
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][28], Value, 3.0);   
    TimerLoadingHp[playerid] = SetTimerEx("UpdtLoadingHp", Timer, true, "d", playerid);
    pData[playerid][pProgress] = 1;
    return 1;
}

stock UpdateLoadingHp(playerid)
{
    new Float:Value;
    Value = LoadingHpProgres[playerid] * 63.0/100;
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][28], Value, 3.0);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][28]);
    return 1;
}

forward UpdtLoadingHp(playerid);
public UpdtLoadingHp(playerid)
{
    LoadingHpProgres[playerid] += 1;
    UpdateLoadingHp(playerid);
    if(LoadingHpProgres[playerid] >= 100)
    {
        KillTimer(TimerLoadingHp[playerid]);
        LoadingHpProgres[playerid] = 0;
        pData[playerid][pProgress] = 0;
        HideLoadingHp(playerid);
        SetTimerEx(LoadingTimer[playerid], 500, false, "d", playerid);
    }
    return 1;
}

stock HideLoadingHp(playerid)
{
    forex(aa, 29) 
    {
        PlayerTextDrawHide(playerid, LoadingHp[playerid][aa]);
    }
    forex(a, 68) 
    {
        PlayerTextDrawShow(playerid, PHONRBAR[playerid][a]);
    } 
    pData[playerid][pUsePhone] = 1;  
    PlayerPlaySound(playerid, 5203, 0.0, 0.0, 0.0);  
    AccountData[playerid][pProgress] = 0;              
    return 1;
}

// CMD:h(playerid, params[])
// {
//     if(Inventory_Count(playerid, "Phone 15 Max") < 1) return ErrorMsg(playerid, "Anda tidak memiliki Phone 15 Max");
//     if(pData[playerid][pProgress] == 1 || pData[playerid][pInjured] == 1) return ErrorMsg(playerid, "You are doing something, please wait");
//     if(pData[playerid][pArrest] == 1 || pData[playerid][pJail] == 1) return ErrorMsg(playerid, "Anda masih di penjara");
//     if(pData[playerid][pCuffed] == 1) return ErrorMsg(playerid, "Anda sedang di borgol");
//     SetPlayerChatBubble(playerid,"> Membuka Handphone..",COLOR_PURPLE,30.0,10000);
//     PlayerTextDrawShow(playerid, ButtonHidup[playerid]);
//     SelectTextDraw(playerid, COLOR_LBLUE);      
//     if(pData[playerid][pUsePhone] == 0)
//     {       
//         ShowHpMatiLayar(playerid);
//     }        
//     else if(pData[playerid][pUsePhone] == 1)
//     {  
//         forex(a, 68) 
//         {
//             PlayerTextDrawShow(playerid, PHONRBAR[playerid][a]);
//         }
//     }
//     if(IsPlayerInAnyVehicle(playerid))
//     {
//         SetPlayerAttachedObject(playerid, 3, 18866, 6, 0.0795, 0.015, 0.0295, 180.0, 118.8998, 0.0);
//     }
//     else
//     {
//         ApplyAnimation(playerid, "ped", "Jetpack_Idle", 4.1, 1, 1, 1, 1, 1, 1);
//         SetPlayerAttachedObject(playerid, 3, 18866, 5, 0.074999, 0.010998, -0.026000, -125.400001, -49.700000, -38.500000, 1.299999, 1.200000, 1.000000);
//     } 
//     return 1;
// }

CMD:selfie(playerid,params[])
{
    if(takingselfie[playerid] == 0)
    {
        GetPlayerPos(playerid,lX[playerid],lY[playerid],lZ[playerid]);
        static Float: n1X, Float: n1Y;
        if(Degree[playerid] >= 360) Degree[playerid] = 0;
        Degree[playerid] += Speed;
        n1X = lX[playerid] + Radius * floatcos(Degree[playerid], degrees);
        n1Y = lY[playerid] + Radius * floatsin(Degree[playerid], degrees);
        SetPlayerCameraPos(playerid, n1X, n1Y, lZ[playerid] + Height);
        SetPlayerCameraLookAt(playerid, lX[playerid], lY[playerid], lZ[playerid]+1);
        SetPlayerFacingAngle(playerid, Degree[playerid] - 90.0);
        takingselfie[playerid] = 1;
        ApplyAnimation(playerid, "PED", "gang_gunstand", 4.1, 1, 1, 1, 1, 1, 1);
        return 1;
    }
    if(takingselfie[playerid] == 1)
    {
        TogglePlayerControllable(playerid,1);
        SetCameraBehindPlayer(playerid);
        takingselfie[playerid] = 0;
        ApplyAnimation(playerid, "PED", "ATM", 4.1, 0, 1, 1, 0, 1, 1);
        return 1;
    }
    return 1;
}

TitleSpotify(playerid, text[], time)
{
    PlayerTextDrawSetString(playerid, SpotyfHp[playerid][41], text);
    return 1;
}

CreatePhoneDay(playerid)
{
    //NOTIF TELEPON 
    PanggilanMasuk[playerid][0] = CreatePlayerTextDraw(playerid, 573.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][0], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][0], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][0], 16423679);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][0], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][0], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][0], 1);

    PanggilanMasuk[playerid][1] = CreatePlayerTextDraw(playerid, 483.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][1], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][1], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][1], 16423679);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][1], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][1], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][1], 1);

    PanggilanMasuk[playerid][2] = CreatePlayerTextDraw(playerid, 573.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][2], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][2], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][2], 16423679);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][2], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][2], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][2], 1);

    PanggilanMasuk[playerid][3] = CreatePlayerTextDraw(playerid, 483.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][3], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][3], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][3], 16423679);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][3], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][3], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][3], 1);

    PanggilanMasuk[playerid][4] = CreatePlayerTextDraw(playerid, 490.500, 148.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][4], 120.597, 263.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][4], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][4], 16423679);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][4], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][4], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][4], 1);

    PanggilanMasuk[playerid][5] = CreatePlayerTextDraw(playerid, 504.500, 130.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][5], 92.597, 298.500);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][5], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][5], 16423679);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][5], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][5], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][5], 1);

    PanggilanMasuk[playerid][6] = CreatePlayerTextDraw(playerid, 572.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][6], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][6], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][6], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][6], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][6], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][6], 1);

    PanggilanMasuk[playerid][7] = CreatePlayerTextDraw(playerid, 484.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][7], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][7], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][7], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][7], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][7], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][7], 1);

    PanggilanMasuk[playerid][8] = CreatePlayerTextDraw(playerid, 572.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][8], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][8], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][8], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][8], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][8], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][8], 1);

    PanggilanMasuk[playerid][9] = CreatePlayerTextDraw(playerid, 484.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][9], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][9], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][9], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][9], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][9], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][9], 1);

    PanggilanMasuk[playerid][10] = CreatePlayerTextDraw(playerid, 505.500, 131.179, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][10], 90.583, 295.200);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][10], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][10], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][10], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][10], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][10], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][10], 1);

    PanggilanMasuk[playerid][11] = CreatePlayerTextDraw(playerid, 491.500, 149.270, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][11], 118.694, 259.500);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][11], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][11], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][11], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][11], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][11], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][11], 1);

    PanggilanMasuk[playerid][12] = CreatePlayerTextDraw(playerid, 569.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][12], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][12], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][12], 505428735);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][12], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][12], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][12], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][12], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][12], 1);

    PanggilanMasuk[playerid][13] = CreatePlayerTextDraw(playerid, 487.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][13], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][13], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][13], 505428735);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][13], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][13], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][13], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][13], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][13], 1);

    PanggilanMasuk[playerid][14] = CreatePlayerTextDraw(playerid, 508.500, 135.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][14], 82.583, 287.200);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][14], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][14], 505428735);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][14], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][14], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][14], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][14], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][14], 1);

    PanggilanMasuk[playerid][15] = CreatePlayerTextDraw(playerid, 569.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][15], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][15], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][15], 505428735);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][15], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][15], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][15], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][15], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][15], 1);

    PanggilanMasuk[playerid][16] = CreatePlayerTextDraw(playerid, 487.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][16], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][16], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][16], 505428735);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][16], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][16], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][16], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][16], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][16], 1);

    PanggilanMasuk[playerid][17] = CreatePlayerTextDraw(playerid, 494.500, 152.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][17], 112.800, 253.500);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][17], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][17], 505428735);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][17], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][17], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][17], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][17], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][17], 1);

    PanggilanMasuk[playerid][18] = CreatePlayerTextDraw(playerid, 529.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][18], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][18], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][18], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][18], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][18], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][18], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][18], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][18], 1);

    PanggilanMasuk[playerid][19] = CreatePlayerTextDraw(playerid, 562.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][19], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][19], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][19], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][19], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][19], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][19], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][19], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][19], 1);

    PanggilanMasuk[playerid][20] = CreatePlayerTextDraw(playerid, 534.000, 140.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][20], 34.000, 12.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][20], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][20], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][20], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][20], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][20], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][20], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][20], 1);

    PanggilanMasuk[playerid][21] = CreatePlayerTextDraw(playerid, 562.000, 144.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][21], 3.000, 4.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][21], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][21], 1768516095);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][21], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][21], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][21], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][21], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][21], 1);

    PanggilanMasuk[playerid][22] = CreatePlayerTextDraw(playerid, 540.000, 145.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][22], 19.000, 1.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][22], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][22], 1768516095);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][22], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][22], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][22], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][22], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][22], 1);

    PanggilanMasuk[playerid][23] = CreatePlayerTextDraw(playerid, 523.000, 186.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][23], 56.000, 63.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][23], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][23], -808464385);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][23], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][23], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][23], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][23], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][23], 1);

    PanggilanMasuk[playerid][24] = CreatePlayerTextDraw(playerid, 540.000, 195.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][24], 21.000, 26.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][24], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][24], -1);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][24], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][24], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][24], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][24], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][24], 1);

    PanggilanMasuk[playerid][25] = CreatePlayerTextDraw(playerid, 534.000, 215.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][25], 34.000, 26.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][25], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][25], -1);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][25], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][25], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][25], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][25], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][25], 1);

    PanggilanMasuk[playerid][26] = CreatePlayerTextDraw(playerid, 551.000, 167.000, "Si KON");
    PlayerTextDrawLetterSize(playerid, PanggilanMasuk[playerid][26], 0.170, 0.899);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][26], 2);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][26], -1);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][26], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][26], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][26], 150);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][26], 1);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][26], 1);

    PanggilanMasuk[playerid][27] = CreatePlayerTextDraw(playerid, 551.000, 181.000, "00:00:00");
    PlayerTextDrawLetterSize(playerid, PanggilanMasuk[playerid][27], 0.150, 0.799);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][27], 2);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][27], -1);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][27], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][27], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][27], 150);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][27], 1);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][27], 1);

    PanggilanMasuk[playerid][28] = CreatePlayerTextDraw(playerid, 504.000, 262.000, "LD_POOL:ball");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][28], 28.000, 32.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][28], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][28], -1);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][28], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][28], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][28], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][28], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][28], 1);

    PanggilanMasuk[playerid][29] = CreatePlayerTextDraw(playerid, 538.000, 262.000, "LD_POOL:ball");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][29], 28.000, 32.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][29], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][29], -1);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][29], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][29], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][29], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][29], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][29], 1);

    PanggilanMasuk[playerid][30] = CreatePlayerTextDraw(playerid, 571.000, 262.000, "LD_POOL:ball");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][30], 28.000, 32.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][30], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][30], -1);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][30], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][30], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][30], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][30], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][30], 1);

    PanggilanMasuk[playerid][31] = CreatePlayerTextDraw(playerid, 518.000, 298.000, "Speaker");
    PlayerTextDrawLetterSize(playerid, PanggilanMasuk[playerid][31], 0.150, 0.799);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][31], 2);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][31], -1);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][31], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][31], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][31], 150);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][31], 1);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][31], 1);

    PanggilanMasuk[playerid][32] = CreatePlayerTextDraw(playerid, 554.000, 298.000, "Panggilan Video");
    PlayerTextDrawLetterSize(playerid, PanggilanMasuk[playerid][32], 0.150, 0.799);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][32], 2);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][32], -1);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][32], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][32], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][32], 150);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][32], 1);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][32], 1);

    PanggilanMasuk[playerid][33] = CreatePlayerTextDraw(playerid, 586.000, 298.000, "Bisu");
    PlayerTextDrawLetterSize(playerid, PanggilanMasuk[playerid][33], 0.150, 0.799);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][33], 2);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][33], -1);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][33], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][33], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][33], 150);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][33], 1);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][33], 1);

    PanggilanMasuk[playerid][34] = CreatePlayerTextDraw(playerid, 513.000, 276.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][34], 3.000, 5.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][34], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][34], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][34], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][34], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][34], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][34], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][34], 1);

    PanggilanMasuk[playerid][35] = CreatePlayerTextDraw(playerid, 517.000, 268.000, "<");
    PlayerTextDrawLetterSize(playerid, PanggilanMasuk[playerid][35], 0.319, 2.199);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][35], 2);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][35], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][35], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][35], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][35], 150);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][35], 1);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][35], 1);

    PanggilanMasuk[playerid][36] = CreatePlayerTextDraw(playerid, 517.000, 276.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][36], 3.000, 5.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][36], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][36], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][36], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][36], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][36], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][36], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][36], 1);

    PanggilanMasuk[playerid][37] = CreatePlayerTextDraw(playerid, 514.000, 276.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][37], 3.000, 5.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][37], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][37], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][37], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][37], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][37], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][37], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][37], 1);

    PanggilanMasuk[playerid][38] = CreatePlayerTextDraw(playerid, 519.000, 274.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][38], 1.000, 8.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][38], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][38], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][38], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][38], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][38], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][38], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][38], 1);

    PanggilanMasuk[playerid][39] = CreatePlayerTextDraw(playerid, 546.000, 276.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][39], 8.000, 6.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][39], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][39], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][39], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][39], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][39], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][39], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][39], 1);

    PanggilanMasuk[playerid][40] = CreatePlayerTextDraw(playerid, 556.000, 268.000, "<");
    PlayerTextDrawLetterSize(playerid, PanggilanMasuk[playerid][40], 0.319, 2.199);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][40], 2);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][40], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][40], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][40], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][40], 150);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][40], 1);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][40], 1);

    PanggilanMasuk[playerid][41] = CreatePlayerTextDraw(playerid, 555.000, 276.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][41], 3.000, 5.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][41], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][41], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][41], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][41], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][41], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][41], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][41], 1);

    PanggilanMasuk[playerid][42] = CreatePlayerTextDraw(playerid, 558.000, 274.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][42], 1.000, 9.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][42], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][42], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][42], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][42], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][42], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][42], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][42], 1);

    PanggilanMasuk[playerid][43] = CreatePlayerTextDraw(playerid, 583.000, 283.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][43], 6.000, 1.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][43], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][43], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][43], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][43], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][43], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][43], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][43], 1);

    PanggilanMasuk[playerid][44] = CreatePlayerTextDraw(playerid, 585.000, 280.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][44], 2.000, 3.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][44], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][44], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][44], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][44], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][44], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][44], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][44], 1);

    PanggilanMasuk[playerid][45] = CreatePlayerTextDraw(playerid, 580.000, 270.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][45], 12.000, 13.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][45], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][45], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][45], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][45], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][45], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][45], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][45], 1);

    PanggilanMasuk[playerid][46] = CreatePlayerTextDraw(playerid, 581.000, 271.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][46], 10.000, 11.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][46], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][46], -1);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][46], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][46], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][46], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][46], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][46], 1);

    PanggilanMasuk[playerid][47] = CreatePlayerTextDraw(playerid, 585.000, 267.000, "\\");
    PlayerTextDrawLetterSize(playerid, PanggilanMasuk[playerid][47], 0.589, 1.999);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][47], 2);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][47], 255);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][47], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][47], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][47], 150);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][47], 1);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][47], 1);

    PanggilanMasuk[playerid][48] = CreatePlayerTextDraw(playerid, 522.000, 338.000, "LD_POOL:ball");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][48], 28.000, 32.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][48], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][48], -2147483393);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][48], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][48], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][48], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][48], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][48], 0);
    PlayerTextDrawSetSelectable(playerid, PanggilanMasuk[playerid][48], 1);

    PanggilanMasuk[playerid][49] = CreatePlayerTextDraw(playerid, 530.000, 352.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][49], 12.000, 3.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][49], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][49], -1);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][49], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][49], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][49], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][49], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][49], 1);

    PanggilanMasuk[playerid][50] = CreatePlayerTextDraw(playerid, 530.000, 353.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][50], 3.000, 3.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][50], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][50], -1);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][50], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][50], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][50], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][50], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][50], 1);

    PanggilanMasuk[playerid][51] = CreatePlayerTextDraw(playerid, 539.000, 353.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][51], 3.000, 3.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][51], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][51], -1);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][51], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][51], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][51], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][51], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][51], 1);

    PanggilanMasuk[playerid][52] = CreatePlayerTextDraw(playerid, 557.000, 338.000, "LD_POOL:ball");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][52], 28.000, 32.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][52], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][52], 16711935);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][52], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][52], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][52], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][52], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][52], 0);
    PlayerTextDrawSetSelectable(playerid, PanggilanMasuk[playerid][52], 1);

    PanggilanMasuk[playerid][53] = CreatePlayerTextDraw(playerid, 570.000, 342.000, "C");
    PlayerTextDrawLetterSize(playerid, PanggilanMasuk[playerid][53], 0.270, 2.299);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][53], 2);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][53], -1);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][53], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][53], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][53], 150);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][53], 1);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][53], 1);

    PanggilanMasuk[playerid][54] = CreatePlayerTextDraw(playerid, 571.000, 347.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][54], 3.000, 3.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][54], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][54], -1);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][54], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][54], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][54], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][54], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][54], 1);

    PanggilanMasuk[playerid][55] = CreatePlayerTextDraw(playerid, 571.000, 357.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PanggilanMasuk[playerid][55], 3.000, 3.000);
    PlayerTextDrawAlignment(playerid, PanggilanMasuk[playerid][55], 1);
    PlayerTextDrawColor(playerid, PanggilanMasuk[playerid][55], -1);
    PlayerTextDrawSetShadow(playerid, PanggilanMasuk[playerid][55], 0);
    PlayerTextDrawSetOutline(playerid, PanggilanMasuk[playerid][55], 0);
    PlayerTextDrawBackgroundColor(playerid, PanggilanMasuk[playerid][55], 255);
    PlayerTextDrawFont(playerid, PanggilanMasuk[playerid][55], 4);
    PlayerTextDrawSetProportional(playerid, PanggilanMasuk[playerid][55], 1);    

    //TELEPON ORANG
    SaatTelepon[playerid][0] = CreatePlayerTextDraw(playerid, 573.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][0], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][0], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][0], 16423679);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][0], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][0], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][0], 1);

    SaatTelepon[playerid][1] = CreatePlayerTextDraw(playerid, 483.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][1], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][1], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][1], 16423679);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][1], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][1], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][1], 1);

    SaatTelepon[playerid][2] = CreatePlayerTextDraw(playerid, 573.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][2], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][2], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][2], 16423679);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][2], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][2], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][2], 1);

    SaatTelepon[playerid][3] = CreatePlayerTextDraw(playerid, 483.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][3], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][3], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][3], 16423679);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][3], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][3], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][3], 1);

    SaatTelepon[playerid][4] = CreatePlayerTextDraw(playerid, 490.500, 148.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][4], 120.597, 263.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][4], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][4], 16423679);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][4], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][4], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][4], 1);

    SaatTelepon[playerid][5] = CreatePlayerTextDraw(playerid, 504.500, 130.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][5], 92.597, 298.500);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][5], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][5], 16423679);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][5], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][5], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][5], 1);

    SaatTelepon[playerid][6] = CreatePlayerTextDraw(playerid, 572.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][6], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][6], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][6], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][6], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][6], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][6], 1);

    SaatTelepon[playerid][7] = CreatePlayerTextDraw(playerid, 484.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][7], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][7], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][7], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][7], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][7], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][7], 1);

    SaatTelepon[playerid][8] = CreatePlayerTextDraw(playerid, 572.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][8], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][8], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][8], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][8], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][8], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][8], 1);

    SaatTelepon[playerid][9] = CreatePlayerTextDraw(playerid, 484.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][9], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][9], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][9], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][9], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][9], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][9], 1);

    SaatTelepon[playerid][10] = CreatePlayerTextDraw(playerid, 505.500, 131.179, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][10], 90.583, 295.200);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][10], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][10], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][10], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][10], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][10], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][10], 1);

    SaatTelepon[playerid][11] = CreatePlayerTextDraw(playerid, 491.500, 149.270, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][11], 118.694, 259.500);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][11], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][11], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][11], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][11], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][11], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][11], 1);

    SaatTelepon[playerid][12] = CreatePlayerTextDraw(playerid, 569.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][12], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][12], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][12], 505428735);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][12], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][12], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][12], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][12], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][12], 1);

    SaatTelepon[playerid][13] = CreatePlayerTextDraw(playerid, 487.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][13], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][13], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][13], 505428735);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][13], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][13], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][13], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][13], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][13], 1);

    SaatTelepon[playerid][14] = CreatePlayerTextDraw(playerid, 508.500, 135.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][14], 82.583, 287.200);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][14], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][14], 505428735);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][14], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][14], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][14], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][14], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][14], 1);

    SaatTelepon[playerid][15] = CreatePlayerTextDraw(playerid, 569.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][15], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][15], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][15], 505428735);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][15], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][15], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][15], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][15], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][15], 1);

    SaatTelepon[playerid][16] = CreatePlayerTextDraw(playerid, 487.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][16], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][16], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][16], 505428735);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][16], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][16], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][16], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][16], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][16], 1);

    SaatTelepon[playerid][17] = CreatePlayerTextDraw(playerid, 494.500, 152.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][17], 112.800, 253.500);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][17], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][17], 505428735);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][17], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][17], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][17], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][17], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][17], 1);

    SaatTelepon[playerid][18] = CreatePlayerTextDraw(playerid, 529.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][18], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][18], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][18], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][18], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][18], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][18], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][18], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][18], 1);

    SaatTelepon[playerid][19] = CreatePlayerTextDraw(playerid, 562.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][19], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][19], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][19], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][19], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][19], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][19], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][19], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][19], 1);

    SaatTelepon[playerid][20] = CreatePlayerTextDraw(playerid, 534.000, 140.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][20], 34.000, 12.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][20], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][20], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][20], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][20], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][20], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][20], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][20], 1);

    SaatTelepon[playerid][21] = CreatePlayerTextDraw(playerid, 562.000, 144.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][21], 3.000, 4.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][21], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][21], 1768516095);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][21], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][21], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][21], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][21], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][21], 1);

    SaatTelepon[playerid][22] = CreatePlayerTextDraw(playerid, 540.000, 145.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][22], 19.000, 1.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][22], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][22], 1768516095);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][22], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][22], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][22], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][22], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][22], 1);

    SaatTelepon[playerid][23] = CreatePlayerTextDraw(playerid, 523.000, 186.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][23], 56.000, 63.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][23], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][23], -808464385);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][23], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][23], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][23], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][23], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][23], 1);

    SaatTelepon[playerid][24] = CreatePlayerTextDraw(playerid, 540.000, 195.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][24], 21.000, 26.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][24], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][24], -1);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][24], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][24], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][24], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][24], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][24], 1);

    SaatTelepon[playerid][25] = CreatePlayerTextDraw(playerid, 534.000, 215.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][25], 34.000, 26.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][25], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][25], -1);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][25], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][25], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][25], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][25], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][25], 1);

    SaatTelepon[playerid][26] = CreatePlayerTextDraw(playerid, 551.000, 167.000, "Si KON");
    PlayerTextDrawLetterSize(playerid, SaatTelepon[playerid][26], 0.170, 0.899);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][26], 2);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][26], -1);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][26], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][26], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][26], 150);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][26], 1);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][26], 1);

    SaatTelepon[playerid][27] = CreatePlayerTextDraw(playerid, 551.000, 181.000, "00:00:00");
    PlayerTextDrawLetterSize(playerid, SaatTelepon[playerid][27], 0.150, 0.799);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][27], 2);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][27], -1);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][27], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][27], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][27], 150);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][27], 1);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][27], 1);

    SaatTelepon[playerid][28] = CreatePlayerTextDraw(playerid, 504.000, 262.000, "LD_POOL:ball");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][28], 28.000, 32.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][28], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][28], -1);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][28], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][28], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][28], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][28], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][28], 1);

    SaatTelepon[playerid][29] = CreatePlayerTextDraw(playerid, 538.000, 262.000, "LD_POOL:ball");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][29], 28.000, 32.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][29], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][29], -1);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][29], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][29], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][29], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][29], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][29], 1);

    SaatTelepon[playerid][30] = CreatePlayerTextDraw(playerid, 571.000, 262.000, "LD_POOL:ball");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][30], 28.000, 32.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][30], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][30], -1);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][30], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][30], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][30], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][30], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][30], 1);

    SaatTelepon[playerid][31] = CreatePlayerTextDraw(playerid, 518.000, 298.000, "Speaker");
    PlayerTextDrawLetterSize(playerid, SaatTelepon[playerid][31], 0.150, 0.799);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][31], 2);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][31], -1);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][31], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][31], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][31], 150);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][31], 1);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][31], 1);

    SaatTelepon[playerid][32] = CreatePlayerTextDraw(playerid, 554.000, 298.000, "Panggilan Video");
    PlayerTextDrawLetterSize(playerid, SaatTelepon[playerid][32], 0.150, 0.799);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][32], 2);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][32], -1);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][32], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][32], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][32], 150);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][32], 1);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][32], 1);

    SaatTelepon[playerid][33] = CreatePlayerTextDraw(playerid, 586.000, 298.000, "Bisu");
    PlayerTextDrawLetterSize(playerid, SaatTelepon[playerid][33], 0.150, 0.799);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][33], 2);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][33], -1);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][33], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][33], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][33], 150);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][33], 1);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][33], 1);

    SaatTelepon[playerid][34] = CreatePlayerTextDraw(playerid, 513.000, 276.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][34], 3.000, 5.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][34], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][34], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][34], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][34], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][34], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][34], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][34], 1);

    SaatTelepon[playerid][35] = CreatePlayerTextDraw(playerid, 517.000, 268.000, "<");
    PlayerTextDrawLetterSize(playerid, SaatTelepon[playerid][35], 0.319, 2.199);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][35], 2);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][35], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][35], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][35], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][35], 150);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][35], 1);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][35], 1);

    SaatTelepon[playerid][36] = CreatePlayerTextDraw(playerid, 517.000, 276.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][36], 3.000, 5.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][36], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][36], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][36], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][36], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][36], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][36], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][36], 1);

    SaatTelepon[playerid][37] = CreatePlayerTextDraw(playerid, 514.000, 276.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][37], 3.000, 5.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][37], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][37], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][37], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][37], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][37], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][37], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][37], 1);

    SaatTelepon[playerid][38] = CreatePlayerTextDraw(playerid, 519.000, 274.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][38], 1.000, 8.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][38], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][38], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][38], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][38], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][38], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][38], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][38], 1);

    SaatTelepon[playerid][39] = CreatePlayerTextDraw(playerid, 546.000, 276.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][39], 8.000, 6.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][39], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][39], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][39], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][39], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][39], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][39], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][39], 1);

    SaatTelepon[playerid][40] = CreatePlayerTextDraw(playerid, 556.000, 268.000, "<");
    PlayerTextDrawLetterSize(playerid, SaatTelepon[playerid][40], 0.319, 2.199);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][40], 2);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][40], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][40], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][40], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][40], 150);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][40], 1);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][40], 1);

    SaatTelepon[playerid][41] = CreatePlayerTextDraw(playerid, 555.000, 276.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][41], 3.000, 5.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][41], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][41], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][41], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][41], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][41], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][41], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][41], 1);

    SaatTelepon[playerid][42] = CreatePlayerTextDraw(playerid, 558.000, 274.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][42], 1.000, 9.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][42], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][42], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][42], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][42], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][42], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][42], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][42], 1);

    SaatTelepon[playerid][43] = CreatePlayerTextDraw(playerid, 583.000, 283.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][43], 6.000, 1.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][43], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][43], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][43], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][43], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][43], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][43], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][43], 1);

    SaatTelepon[playerid][44] = CreatePlayerTextDraw(playerid, 585.000, 280.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][44], 2.000, 3.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][44], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][44], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][44], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][44], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][44], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][44], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][44], 1);

    SaatTelepon[playerid][45] = CreatePlayerTextDraw(playerid, 580.000, 270.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][45], 12.000, 13.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][45], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][45], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][45], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][45], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][45], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][45], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][45], 1);

    SaatTelepon[playerid][46] = CreatePlayerTextDraw(playerid, 581.000, 271.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][46], 10.000, 11.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][46], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][46], -1);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][46], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][46], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][46], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][46], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][46], 1);

    SaatTelepon[playerid][47] = CreatePlayerTextDraw(playerid, 585.000, 267.000, "\\");
    PlayerTextDrawLetterSize(playerid, SaatTelepon[playerid][47], 0.589, 1.999);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][47], 2);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][47], 255);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][47], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][47], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][47], 150);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][47], 1);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][47], 1);

    SaatTelepon[playerid][48] = CreatePlayerTextDraw(playerid, 540.000, 338.000, "LD_POOL:ball");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][48], 28.000, 32.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][48], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][48], -2147483393);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][48], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][48], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][48], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][48], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][48], 0);
    PlayerTextDrawSetSelectable(playerid, SaatTelepon[playerid][48], 1);

    SaatTelepon[playerid][49] = CreatePlayerTextDraw(playerid, 548.000, 352.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][49], 12.000, 3.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][49], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][49], -1);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][49], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][49], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][49], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][49], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][49], 1);

    SaatTelepon[playerid][50] = CreatePlayerTextDraw(playerid, 548.000, 353.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][50], 3.000, 3.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][50], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][50], -1);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][50], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][50], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][50], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][50], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][50], 1);

    SaatTelepon[playerid][51] = CreatePlayerTextDraw(playerid, 557.000, 353.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, SaatTelepon[playerid][51], 3.000, 3.000);
    PlayerTextDrawAlignment(playerid, SaatTelepon[playerid][51], 1);
    PlayerTextDrawColor(playerid, SaatTelepon[playerid][51], -1);
    PlayerTextDrawSetShadow(playerid, SaatTelepon[playerid][51], 0);
    PlayerTextDrawSetOutline(playerid, SaatTelepon[playerid][51], 0);
    PlayerTextDrawBackgroundColor(playerid, SaatTelepon[playerid][51], 255);
    PlayerTextDrawFont(playerid, SaatTelepon[playerid][51], 4);
    PlayerTextDrawSetProportional(playerid, SaatTelepon[playerid][51], 1);

    //loading HP
    LoadingHp[playerid][0] = CreatePlayerTextDraw(playerid, 573.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][0], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][0], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][0], 16423679);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][0], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][0], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][0], 1);

    LoadingHp[playerid][1] = CreatePlayerTextDraw(playerid, 483.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][1], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][1], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][1], 16423679);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][1], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][1], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][1], 1);

    LoadingHp[playerid][2] = CreatePlayerTextDraw(playerid, 573.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][2], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][2], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][2], 16423679);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][2], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][2], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][2], 1);

    LoadingHp[playerid][3] = CreatePlayerTextDraw(playerid, 483.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][3], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][3], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][3], 16423679);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][3], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][3], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][3], 1);

    LoadingHp[playerid][4] = CreatePlayerTextDraw(playerid, 490.500, 148.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][4], 120.597, 263.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][4], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][4], 16423679);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][4], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][4], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][4], 1);

    LoadingHp[playerid][5] = CreatePlayerTextDraw(playerid, 504.500, 130.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][5], 92.597, 298.500);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][5], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][5], 16423679);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][5], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][5], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][5], 1);

    LoadingHp[playerid][6] = CreatePlayerTextDraw(playerid, 572.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][6], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][6], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][6], 255);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][6], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][6], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][6], 1);

    LoadingHp[playerid][7] = CreatePlayerTextDraw(playerid, 484.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][7], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][7], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][7], 255);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][7], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][7], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][7], 1);

    LoadingHp[playerid][8] = CreatePlayerTextDraw(playerid, 572.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][8], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][8], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][8], 255);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][8], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][8], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][8], 1);

    LoadingHp[playerid][9] = CreatePlayerTextDraw(playerid, 484.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][9], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][9], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][9], 255);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][9], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][9], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][9], 1);

    LoadingHp[playerid][10] = CreatePlayerTextDraw(playerid, 505.500, 131.179, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][10], 90.583, 295.200);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][10], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][10], 255);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][10], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][10], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][10], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][10], 1);

    LoadingHp[playerid][11] = CreatePlayerTextDraw(playerid, 491.500, 149.270, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][11], 118.694, 259.500);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][11], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][11], 255);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][11], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][11], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][11], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][11], 1);

    LoadingHp[playerid][12] = CreatePlayerTextDraw(playerid, 569.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][12], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][12], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][12], 505428735);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][12], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][12], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][12], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][12], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][12], 1);

    LoadingHp[playerid][13] = CreatePlayerTextDraw(playerid, 487.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][13], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][13], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][13], 505428735);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][13], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][13], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][13], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][13], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][13], 1);

    LoadingHp[playerid][14] = CreatePlayerTextDraw(playerid, 508.500, 135.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][14], 82.583, 287.200);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][14], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][14], 505428735);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][14], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][14], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][14], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][14], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][14], 1);

    LoadingHp[playerid][15] = CreatePlayerTextDraw(playerid, 569.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][15], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][15], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][15], 505428735);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][15], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][15], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][15], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][15], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][15], 1);

    LoadingHp[playerid][16] = CreatePlayerTextDraw(playerid, 487.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][16], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][16], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][16], 505428735);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][16], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][16], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][16], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][16], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][16], 1);

    LoadingHp[playerid][17] = CreatePlayerTextDraw(playerid, 494.500, 152.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][17], 112.800, 253.500);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][17], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][17], 505428735);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][17], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][17], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][17], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][17], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][17], 1);

    LoadingHp[playerid][18] = CreatePlayerTextDraw(playerid, 529.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][18], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][18], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][18], 255);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][18], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][18], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][18], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][18], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][18], 1);

    LoadingHp[playerid][19] = CreatePlayerTextDraw(playerid, 562.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][19], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][19], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][19], 255);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][19], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][19], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][19], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][19], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][19], 1);

    LoadingHp[playerid][20] = CreatePlayerTextDraw(playerid, 534.000, 140.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][20], 34.000, 12.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][20], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][20], 255);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][20], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][20], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][20], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][20], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][20], 1);

    LoadingHp[playerid][21] = CreatePlayerTextDraw(playerid, 562.000, 144.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][21], 3.000, 4.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][21], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][21], 1768516095);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][21], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][21], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][21], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][21], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][21], 1);

    LoadingHp[playerid][22] = CreatePlayerTextDraw(playerid, 540.000, 145.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][22], 19.000, 1.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][22], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][22], 1768516095);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][22], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][22], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][22], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][22], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][22], 1);

    LoadingHp[playerid][23] = CreatePlayerTextDraw(playerid, 529.000, 218.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][23], 39.000, 56.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][23], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][23], -1);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][23], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][23], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][23], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][23], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][23], 1);

    LoadingHp[playerid][24] = CreatePlayerTextDraw(playerid, 542.000, 218.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][24], 39.000, 56.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][24], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][24], -1);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][24], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][24], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][24], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][24], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][24], 1);

    LoadingHp[playerid][25] = CreatePlayerTextDraw(playerid, 558.000, 229.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][25], 28.000, 36.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][25], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][25], 505428735);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][25], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][25], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][25], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][25], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][25], 1);

    LoadingHp[playerid][26] = CreatePlayerTextDraw(playerid, 550.000, 208.000, "/");
    PlayerTextDrawLetterSize(playerid, LoadingHp[playerid][26], 0.689, 1.399);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][26], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][26], -1);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][26], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][26], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][26], 150);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][26], 1);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][26], 1);

    LoadingHp[playerid][27] = CreatePlayerTextDraw(playerid, 523.000, 282.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][27], 63.000, 3.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][27], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][27], -1);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][27], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][27], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][27], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][27], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][27], 1);

    LoadingHp[playerid][28] = CreatePlayerTextDraw(playerid, 523.000, 282.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, LoadingHp[playerid][28], 63.000, 3.000);
    PlayerTextDrawAlignment(playerid, LoadingHp[playerid][28], 1);
    PlayerTextDrawColor(playerid, LoadingHp[playerid][28], 505428735);
    PlayerTextDrawSetShadow(playerid, LoadingHp[playerid][28], 0);
    PlayerTextDrawSetOutline(playerid, LoadingHp[playerid][28], 0);
    PlayerTextDrawBackgroundColor(playerid, LoadingHp[playerid][28], 255);
    PlayerTextDrawFont(playerid, LoadingHp[playerid][28], 4);
    PlayerTextDrawSetProportional(playerid, LoadingHp[playerid][28], 1);    

    //Matikan Hp
    MatikanHp[playerid][0] = CreatePlayerTextDraw(playerid, 573.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][0], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][0], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][0], 16423679);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][0], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][0], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][0], 1);

    MatikanHp[playerid][1] = CreatePlayerTextDraw(playerid, 483.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][1], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][1], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][1], 16423679);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][1], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][1], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][1], 1);

    MatikanHp[playerid][2] = CreatePlayerTextDraw(playerid, 573.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][2], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][2], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][2], 16423679);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][2], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][2], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][2], 1);

    MatikanHp[playerid][3] = CreatePlayerTextDraw(playerid, 483.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][3], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][3], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][3], 16423679);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][3], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][3], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][3], 1);

    MatikanHp[playerid][4] = CreatePlayerTextDraw(playerid, 490.500, 148.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][4], 120.597, 263.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][4], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][4], 16423679);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][4], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][4], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][4], 1);

    MatikanHp[playerid][5] = CreatePlayerTextDraw(playerid, 504.500, 130.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][5], 92.597, 298.500);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][5], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][5], 16423679);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][5], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][5], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][5], 1);

    MatikanHp[playerid][6] = CreatePlayerTextDraw(playerid, 572.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][6], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][6], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][6], 255);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][6], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][6], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][6], 1);

    MatikanHp[playerid][7] = CreatePlayerTextDraw(playerid, 484.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][7], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][7], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][7], 255);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][7], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][7], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][7], 1);

    MatikanHp[playerid][8] = CreatePlayerTextDraw(playerid, 572.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][8], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][8], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][8], 255);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][8], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][8], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][8], 1);

    MatikanHp[playerid][9] = CreatePlayerTextDraw(playerid, 484.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][9], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][9], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][9], 255);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][9], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][9], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][9], 1);

    MatikanHp[playerid][10] = CreatePlayerTextDraw(playerid, 505.500, 131.179, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][10], 90.583, 295.200);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][10], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][10], 255);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][10], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][10], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][10], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][10], 1);

    MatikanHp[playerid][11] = CreatePlayerTextDraw(playerid, 491.500, 149.270, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][11], 118.694, 259.500);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][11], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][11], 255);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][11], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][11], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][11], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][11], 1);

    MatikanHp[playerid][12] = CreatePlayerTextDraw(playerid, 569.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][12], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][12], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][12], 505428735);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][12], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][12], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][12], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][12], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][12], 1);

    MatikanHp[playerid][13] = CreatePlayerTextDraw(playerid, 487.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][13], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][13], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][13], 505428735);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][13], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][13], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][13], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][13], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][13], 1);

    MatikanHp[playerid][14] = CreatePlayerTextDraw(playerid, 508.500, 135.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][14], 82.583, 287.200);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][14], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][14], 505428735);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][14], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][14], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][14], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][14], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][14], 1);

    MatikanHp[playerid][15] = CreatePlayerTextDraw(playerid, 569.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][15], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][15], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][15], 505428735);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][15], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][15], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][15], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][15], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][15], 1);

    MatikanHp[playerid][16] = CreatePlayerTextDraw(playerid, 487.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][16], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][16], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][16], 505428735);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][16], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][16], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][16], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][16], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][16], 1);

    MatikanHp[playerid][17] = CreatePlayerTextDraw(playerid, 494.500, 152.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][17], 112.800, 253.500);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][17], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][17], 505428735);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][17], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][17], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][17], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][17], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][17], 1);

    MatikanHp[playerid][18] = CreatePlayerTextDraw(playerid, 529.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][18], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][18], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][18], 255);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][18], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][18], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][18], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][18], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][18], 1);

    MatikanHp[playerid][19] = CreatePlayerTextDraw(playerid, 562.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][19], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][19], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][19], 255);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][19], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][19], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][19], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][19], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][19], 1);

    MatikanHp[playerid][20] = CreatePlayerTextDraw(playerid, 534.000, 140.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][20], 34.000, 12.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][20], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][20], 255);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][20], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][20], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][20], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][20], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][20], 1);

    MatikanHp[playerid][21] = CreatePlayerTextDraw(playerid, 562.000, 144.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][21], 3.000, 4.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][21], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][21], 1768516095);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][21], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][21], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][21], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][21], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][21], 1);

    MatikanHp[playerid][22] = CreatePlayerTextDraw(playerid, 540.000, 145.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][22], 19.000, 1.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][22], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][22], 1768516095);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][22], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][22], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][22], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][22], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][22], 1);

    MatikanHp[playerid][23] = CreatePlayerTextDraw(playerid, 490.000, 172.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][23], 4.000, 29.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][23], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][23], 255);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][23], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][23], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][23], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][23], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][23], 1);
    // PlayerTextDrawSetSelectable(playerid, MatikanHp[playerid][23], 1);

    MatikanHp[playerid][24] = CreatePlayerTextDraw(playerid, 490.000, 208.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][24], 4.000, 29.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][24], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][24], 255);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][24], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][24], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][24], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][24], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][24], 1);
    // PlayerTextDrawSetSelectable(playerid, MatikanHp[playerid][24], 1);

    MatikanHp[playerid][25] = CreatePlayerTextDraw(playerid, 552.000, 363.000, "X");
    PlayerTextDrawLetterSize(playerid, MatikanHp[playerid][25], 0.399, 1.800);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][25], 2);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][25], -1);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][25], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][25], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][25], 150);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][25], 1);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][25], 1);

    MatikanHp[playerid][26] = CreatePlayerTextDraw(playerid, 534.000, 350.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][26], 36.000, 43.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][26], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][26], 255);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][26], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][26], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][26], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][26], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][26], 1);
    PlayerTextDrawSetSelectable(playerid, MatikanHp[playerid][26], 1);

    MatikanHp[playerid][27] = CreatePlayerTextDraw(playerid, 552.000, 389.000, "Cancel");
    PlayerTextDrawLetterSize(playerid, MatikanHp[playerid][27], 0.170, 0.999);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][27], 2);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][27], -1);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][27], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][27], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][27], 150);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][27], 1);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][27], 1);

    MatikanHp[playerid][28] = CreatePlayerTextDraw(playerid, 500.000, 222.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][28], 38.000, 46.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][28], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][28], 48731135);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][28], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][28], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][28], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][28], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][28], 1);

    MatikanHp[playerid][29] = CreatePlayerTextDraw(playerid, 518.000, 230.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][29], 68.000, 30.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][29], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][29], 48731135);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][29], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][29], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][29], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][29], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][29], 1);

    MatikanHp[playerid][30] = CreatePlayerTextDraw(playerid, 565.000, 222.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][30], 38.000, 46.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][30], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][30], 48731135);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][30], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][30], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][30], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][30], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][30], 1);

    MatikanHp[playerid][31] = CreatePlayerTextDraw(playerid, 503.000, 225.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][31], 34.000, 39.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][31], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][31], -1);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][31], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][31], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][31], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][31], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][31], 1);
    PlayerTextDrawSetSelectable(playerid, MatikanHp[playerid][31], 1);

    MatikanHp[playerid][32] = CreatePlayerTextDraw(playerid, 505.000, 229.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][32], 30.000, 32.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][32], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][32], -2147483393);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][32], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][32], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][32], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][32], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][32], 1);

    MatikanHp[playerid][33] = CreatePlayerTextDraw(playerid, 507.000, 231.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][33], 26.000, 27.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][33], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][33], -1);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][33], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][33], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][33], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][33], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][33], 1);

    MatikanHp[playerid][34] = CreatePlayerTextDraw(playerid, 520.000, 230.000, "I");
    PlayerTextDrawLetterSize(playerid, MatikanHp[playerid][34], 0.170, 1.500);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][34], 2);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][34], -2147483393);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][34], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][34], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][34], 150);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][34], 1);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][34], 1);

    MatikanHp[playerid][35] = CreatePlayerTextDraw(playerid, 553.000, 161.000, "12.00");
    PlayerTextDrawLetterSize(playerid, MatikanHp[playerid][35], 0.399, 2.697);
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][35], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][35], 2);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][35], -1);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][35], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][35], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][35], 150);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][35], 1);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][35], 1);

    MatikanHp[playerid][36] = CreatePlayerTextDraw(playerid, 514.000, 227.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MatikanHp[playerid][36], 12.000, 30.000);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][36], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][36], -1);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][36], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][36], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][36], 255);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][36], 4);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][36], 1);

    MatikanHp[playerid][37] = CreatePlayerTextDraw(playerid, 537.000, 240.000, "Clik button to off");
    PlayerTextDrawLetterSize(playerid, MatikanHp[playerid][37], 0.170, 0.999);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][37], 1);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][37], -1);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][37], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][37], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][37], 150);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][37], 1);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][37], 1);

    MatikanHp[playerid][38] = CreatePlayerTextDraw(playerid, 554.000, 186.000, "19, May 2024");
    PlayerTextDrawLetterSize(playerid, MatikanHp[playerid][38], 0.169, 0.998);
    PlayerTextDrawAlignment(playerid, MatikanHp[playerid][38], 2);
    PlayerTextDrawColor(playerid, MatikanHp[playerid][38], -1);
    PlayerTextDrawSetShadow(playerid, MatikanHp[playerid][38], 0);
    PlayerTextDrawSetOutline(playerid, MatikanHp[playerid][38], 0);
    PlayerTextDrawBackgroundColor(playerid, MatikanHp[playerid][38], 150);
    PlayerTextDrawFont(playerid, MatikanHp[playerid][38], 1);
    PlayerTextDrawSetProportional(playerid, MatikanHp[playerid][38], 1);    

    //layar hp mati
    LayarMati[playerid][0] = CreatePlayerTextDraw(playerid, 573.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][0], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][0], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][0], 16423679);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][0], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][0], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][0], 1);

    LayarMati[playerid][1] = CreatePlayerTextDraw(playerid, 483.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][1], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][1], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][1], 16423679);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][1], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][1], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][1], 1);

    LayarMati[playerid][2] = CreatePlayerTextDraw(playerid, 573.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][2], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][2], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][2], 16423679);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][2], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][2], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][2], 1);

    LayarMati[playerid][3] = CreatePlayerTextDraw(playerid, 483.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][3], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][3], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][3], 16423679);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][3], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][3], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][3], 1);

    LayarMati[playerid][4] = CreatePlayerTextDraw(playerid, 490.500, 148.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][4], 120.597, 263.000);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][4], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][4], 16423679);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][4], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][4], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][4], 1);

    LayarMati[playerid][5] = CreatePlayerTextDraw(playerid, 504.500, 130.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][5], 92.597, 298.500);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][5], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][5], 16423679);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][5], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][5], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][5], 1);

    LayarMati[playerid][6] = CreatePlayerTextDraw(playerid, 572.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][6], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][6], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][6], 255);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][6], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][6], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][6], 1);

    LayarMati[playerid][7] = CreatePlayerTextDraw(playerid, 484.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][7], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][7], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][7], 255);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][7], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][7], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][7], 1);

    LayarMati[playerid][8] = CreatePlayerTextDraw(playerid, 572.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][8], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][8], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][8], 255);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][8], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][8], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][8], 1);

    LayarMati[playerid][9] = CreatePlayerTextDraw(playerid, 484.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][9], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][9], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][9], 255);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][9], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][9], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][9], 1);

    LayarMati[playerid][10] = CreatePlayerTextDraw(playerid, 505.500, 131.179, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][10], 90.583, 295.200);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][10], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][10], 255);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][10], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][10], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][10], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][10], 1);

    LayarMati[playerid][11] = CreatePlayerTextDraw(playerid, 491.500, 149.270, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][11], 118.694, 259.500);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][11], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][11], 255);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][11], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][11], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][11], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][11], 1);

    LayarMati[playerid][12] = CreatePlayerTextDraw(playerid, 569.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][12], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][12], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][12], 255);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][12], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][12], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][12], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][12], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][12], 1);

    LayarMati[playerid][13] = CreatePlayerTextDraw(playerid, 487.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][13], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][13], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][13], 255);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][13], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][13], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][13], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][13], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][13], 1);

    LayarMati[playerid][14] = CreatePlayerTextDraw(playerid, 508.500, 135.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][14], 82.583, 287.200);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][14], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][14], 255);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][14], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][14], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][14], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][14], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][14], 1);

    LayarMati[playerid][15] = CreatePlayerTextDraw(playerid, 569.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][15], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][15], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][15], 255);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][15], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][15], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][15], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][15], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][15], 1);

    LayarMati[playerid][16] = CreatePlayerTextDraw(playerid, 487.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][16], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][16], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][16], 255);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][16], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][16], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][16], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][16], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][16], 1);

    LayarMati[playerid][17] = CreatePlayerTextDraw(playerid, 494.500, 152.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][17], 112.800, 253.500);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][17], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][17], 255);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][17], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][17], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][17], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][17], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][17], 1);

    LayarMati[playerid][18] = CreatePlayerTextDraw(playerid, 529.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][18], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][18], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][18], 255);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][18], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][18], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][18], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][18], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][18], 1);

    LayarMati[playerid][19] = CreatePlayerTextDraw(playerid, 562.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][19], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][19], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][19], 255);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][19], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][19], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][19], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][19], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][19], 1);

    LayarMati[playerid][20] = CreatePlayerTextDraw(playerid, 534.000, 140.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][20], 34.000, 12.000);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][20], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][20], 255);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][20], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][20], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][20], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][20], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][20], 1);

    LayarMati[playerid][21] = CreatePlayerTextDraw(playerid, 562.000, 144.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][21], 3.000, 4.000);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][21], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][21], 1751673087);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][21], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][21], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][21], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][21], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][21], 1);

    LayarMati[playerid][22] = CreatePlayerTextDraw(playerid, 540.000, 145.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, LayarMati[playerid][22], 19.000, 1.000);
    PlayerTextDrawAlignment(playerid, LayarMati[playerid][22], 1);
    PlayerTextDrawColor(playerid, LayarMati[playerid][22], 1751673087);
    PlayerTextDrawSetShadow(playerid, LayarMati[playerid][22], 0);
    PlayerTextDrawSetOutline(playerid, LayarMati[playerid][22], 0);
    PlayerTextDrawBackgroundColor(playerid, LayarMati[playerid][22], 255);
    PlayerTextDrawFont(playerid, LayarMati[playerid][22], 4);
    PlayerTextDrawSetProportional(playerid, LayarMati[playerid][22], 1);    

    //button HP 
    ButtonHidup[playerid] = CreatePlayerTextDraw(playerid, 609.000, 202.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, ButtonHidup[playerid], 4.000, 37.000);
    PlayerTextDrawAlignment(playerid, ButtonHidup[playerid], 1);
    PlayerTextDrawColor(playerid, ButtonHidup[playerid], 255);
    PlayerTextDrawSetShadow(playerid, ButtonHidup[playerid], 0);
    PlayerTextDrawSetOutline(playerid, ButtonHidup[playerid], 0);
    PlayerTextDrawBackgroundColor(playerid, ButtonHidup[playerid], 255);
    PlayerTextDrawFont(playerid, ButtonHidup[playerid], 4);
    PlayerTextDrawSetProportional(playerid, ButtonHidup[playerid], 1);
    PlayerTextDrawSetSelectable(playerid, ButtonHidup[playerid], 1);    

    //X CHAT
    XHP[playerid][0] = CreatePlayerTextDraw(playerid, 573.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, XHP[playerid][0], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][0], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][0], 16423679);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][0], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][0], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][0], 1);

    XHP[playerid][1] = CreatePlayerTextDraw(playerid, 483.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, XHP[playerid][1], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][1], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][1], 16423679);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][1], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][1], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][1], 1);

    XHP[playerid][2] = CreatePlayerTextDraw(playerid, 573.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, XHP[playerid][2], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][2], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][2], 16423679);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][2], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][2], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][2], 1);

    XHP[playerid][3] = CreatePlayerTextDraw(playerid, 483.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, XHP[playerid][3], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][3], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][3], 16423679);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][3], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][3], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][3], 1);

    XHP[playerid][4] = CreatePlayerTextDraw(playerid, 490.500, 148.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, XHP[playerid][4], 120.597, 263.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][4], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][4], 16423679);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][4], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][4], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][4], 1);

    XHP[playerid][5] = CreatePlayerTextDraw(playerid, 504.500, 130.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, XHP[playerid][5], 92.597, 298.500);
    PlayerTextDrawAlignment(playerid, XHP[playerid][5], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][5], 16423679);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][5], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][5], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][5], 1);

    XHP[playerid][6] = CreatePlayerTextDraw(playerid, 572.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, XHP[playerid][6], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][6], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][6], 255);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][6], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][6], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][6], 1);

    XHP[playerid][7] = CreatePlayerTextDraw(playerid, 484.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, XHP[playerid][7], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][7], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][7], 255);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][7], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][7], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][7], 1);

    XHP[playerid][8] = CreatePlayerTextDraw(playerid, 572.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, XHP[playerid][8], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][8], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][8], 255);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][8], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][8], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][8], 1);

    XHP[playerid][9] = CreatePlayerTextDraw(playerid, 484.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, XHP[playerid][9], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][9], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][9], 255);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][9], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][9], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][9], 1);

    XHP[playerid][10] = CreatePlayerTextDraw(playerid, 505.500, 131.179, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, XHP[playerid][10], 90.583, 295.200);
    PlayerTextDrawAlignment(playerid, XHP[playerid][10], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][10], 255);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][10], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][10], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][10], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][10], 1);

    XHP[playerid][11] = CreatePlayerTextDraw(playerid, 491.500, 149.270, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, XHP[playerid][11], 118.694, 259.500);
    PlayerTextDrawAlignment(playerid, XHP[playerid][11], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][11], 255);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][11], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][11], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][11], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][11], 1);

    XHP[playerid][12] = CreatePlayerTextDraw(playerid, 569.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, XHP[playerid][12], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][12], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][12], 505428735);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][12], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][12], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][12], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][12], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][12], 1);

    XHP[playerid][13] = CreatePlayerTextDraw(playerid, 487.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, XHP[playerid][13], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][13], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][13], 505428735);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][13], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][13], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][13], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][13], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][13], 1);

    XHP[playerid][14] = CreatePlayerTextDraw(playerid, 508.500, 135.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, XHP[playerid][14], 82.583, 287.200);
    PlayerTextDrawAlignment(playerid, XHP[playerid][14], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][14], 505428735);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][14], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][14], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][14], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][14], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][14], 1);

    XHP[playerid][15] = CreatePlayerTextDraw(playerid, 569.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, XHP[playerid][15], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][15], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][15], 505428735);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][15], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][15], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][15], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][15], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][15], 1);

    XHP[playerid][16] = CreatePlayerTextDraw(playerid, 487.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, XHP[playerid][16], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][16], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][16], 505428735);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][16], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][16], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][16], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][16], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][16], 1);

    XHP[playerid][17] = CreatePlayerTextDraw(playerid, 494.500, 152.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, XHP[playerid][17], 112.800, 253.500);
    PlayerTextDrawAlignment(playerid, XHP[playerid][17], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][17], 505428735);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][17], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][17], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][17], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][17], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][17], 1);

    XHP[playerid][18] = CreatePlayerTextDraw(playerid, 529.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, XHP[playerid][18], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][18], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][18], 255);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][18], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][18], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][18], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][18], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][18], 1);

    XHP[playerid][19] = CreatePlayerTextDraw(playerid, 562.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, XHP[playerid][19], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][19], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][19], 255);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][19], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][19], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][19], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][19], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][19], 1);

    XHP[playerid][20] = CreatePlayerTextDraw(playerid, 534.000, 140.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, XHP[playerid][20], 34.000, 12.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][20], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][20], 255);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][20], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][20], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][20], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][20], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][20], 1);

    XHP[playerid][21] = CreatePlayerTextDraw(playerid, 562.000, 144.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, XHP[playerid][21], 3.000, 4.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][21], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][21], 1768516095);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][21], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][21], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][21], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][21], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][21], 1);

    XHP[playerid][22] = CreatePlayerTextDraw(playerid, 540.000, 145.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, XHP[playerid][22], 19.000, 1.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][22], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][22], 1768516095);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][22], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][22], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][22], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][22], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][22], 1);

    XHP[playerid][23] = CreatePlayerTextDraw(playerid, 584.000, 143.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, XHP[playerid][23], 14.000, 6.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][23], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][23], -1);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][23], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][23], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][23], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][23], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][23], 1);

    XHP[playerid][24] = CreatePlayerTextDraw(playerid, 584.500, 144.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, XHP[playerid][24], 13.000, 4.500);
    PlayerTextDrawAlignment(playerid, XHP[playerid][24], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][24], -1329275137);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][24], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][24], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][24], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][24], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][24], 1);

    XHP[playerid][25] = CreatePlayerTextDraw(playerid, 585.500, 145.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, XHP[playerid][25], 8.000, 2.500);
    PlayerTextDrawAlignment(playerid, XHP[playerid][25], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][25], -1);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][25], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][25], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][25], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][25], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][25], 1);

    XHP[playerid][26] = CreatePlayerTextDraw(playerid, 579.500, 142.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, XHP[playerid][26], 0.800, 6.500);
    PlayerTextDrawAlignment(playerid, XHP[playerid][26], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][26], -1);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][26], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][26], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][26], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][26], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][26], 1);

    XHP[playerid][27] = CreatePlayerTextDraw(playerid, 577.500, 143.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, XHP[playerid][27], 0.800, 5.500);
    PlayerTextDrawAlignment(playerid, XHP[playerid][27], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][27], -1);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][27], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][27], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][27], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][27], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][27], 1);

    XHP[playerid][28] = CreatePlayerTextDraw(playerid, 575.489, 144.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, XHP[playerid][28], 1.000, 4.500);
    PlayerTextDrawAlignment(playerid, XHP[playerid][28], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][28], -1);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][28], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][28], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][28], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][28], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][28], 1);

    XHP[playerid][29] = CreatePlayerTextDraw(playerid, 573.799, 146.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, XHP[playerid][29], 0.800, 2.500);
    PlayerTextDrawAlignment(playerid, XHP[playerid][29], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][29], -1);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][29], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][29], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][29], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][29], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][29], 1);

    XHP[playerid][30] = CreatePlayerTextDraw(playerid, 506.489, 407.700, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, XHP[playerid][30], 92.000, 8.500);
    PlayerTextDrawAlignment(playerid, XHP[playerid][30], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][30], -2071623937);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][30], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][30], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][30], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][30], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][30], 1);
    PlayerTextDrawSetSelectable(playerid, XHP[playerid][30], 1);

    XHP[playerid][31] = CreatePlayerTextDraw(playerid, 538.000, 182.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, XHP[playerid][31], 30.000, 31.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][31], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][31], -1);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][31], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][31], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][31], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][31], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][31], 1);

    XHP[playerid][32] = CreatePlayerTextDraw(playerid, 530.000, 208.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, XHP[playerid][32], 48.000, 23.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][32], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][32], -1);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][32], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][32], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][32], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][32], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][32], 1);

    XHP[playerid][33] = CreatePlayerTextDraw(playerid, 551.000, 384.000, "Hindari Chat dari yang tidak jelas");
    PlayerTextDrawLetterSize(playerid, XHP[playerid][33], 0.137, 0.796);
    PlayerTextDrawAlignment(playerid, XHP[playerid][33], 2);
    PlayerTextDrawColor(playerid, XHP[playerid][33], -252116993);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][33], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][33], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][33], 150);
    PlayerTextDrawFont(playerid, XHP[playerid][33], 1);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][33], 1);

    XHP[playerid][34] = CreatePlayerTextDraw(playerid, 515.489, 289.700, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, XHP[playerid][34], 72.000, 19.500);
    PlayerTextDrawAlignment(playerid, XHP[playerid][34], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][34], 255);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][34], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][34], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][34], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][34], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][34], 1);
    PlayerTextDrawSetSelectable(playerid, XHP[playerid][34], 1);

    XHP[playerid][35] = CreatePlayerTextDraw(playerid, 515.489, 264.700, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, XHP[playerid][35], 72.000, 19.500);
    PlayerTextDrawAlignment(playerid, XHP[playerid][35], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][35], 255);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][35], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][35], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][35], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][35], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][35], 1);
    PlayerTextDrawSetSelectable(playerid, XHP[playerid][35], 1);

    XHP[playerid][36] = CreatePlayerTextDraw(playerid, 552.000, 293.000, "Mulai Chat");
    PlayerTextDrawLetterSize(playerid, XHP[playerid][36], 0.170, 1.098);
    PlayerTextDrawAlignment(playerid, XHP[playerid][36], 2);
    PlayerTextDrawColor(playerid, XHP[playerid][36], -252116993);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][36], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][36], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][36], 150);
    PlayerTextDrawFont(playerid, XHP[playerid][36], 1);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][36], 1);

    XHP[playerid][37] = CreatePlayerTextDraw(playerid, 554.000, 249.000, "Your Name X : Hujn Mk");
    PlayerTextDrawLetterSize(playerid, XHP[playerid][37], 0.137, 0.796);
    PlayerTextDrawAlignment(playerid, XHP[playerid][37], 2);
    PlayerTextDrawColor(playerid, XHP[playerid][37], -252116993);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][37], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][37], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][37], 150);
    PlayerTextDrawFont(playerid, XHP[playerid][37], 1);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][37], 1);

    XHP[playerid][38] = CreatePlayerTextDraw(playerid, 524.000, 233.000, "Hi, Lival_Johnson!");
    PlayerTextDrawLetterSize(playerid, XHP[playerid][38], 0.200, 1.098);
    PlayerTextDrawAlignment(playerid, XHP[playerid][38], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][38], -252116993);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][38], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][38], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][38], 150);
    PlayerTextDrawFont(playerid, XHP[playerid][38], 1);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][38], 1);

    XHP[playerid][39] = CreatePlayerTextDraw(playerid, 552.000, 269.000, "Buat Account");
    PlayerTextDrawLetterSize(playerid, XHP[playerid][39], 0.170, 1.098);
    PlayerTextDrawAlignment(playerid, XHP[playerid][39], 2);
    PlayerTextDrawColor(playerid, XHP[playerid][39], -252116993);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][39], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][39], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][39], 150);
    PlayerTextDrawFont(playerid, XHP[playerid][39], 1);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][39], 1);

    XHP[playerid][40] = CreatePlayerTextDraw(playerid, 515.000, 142.000, "12.00");
    PlayerTextDrawLetterSize(playerid, XHP[playerid][40], 0.180, 1.098);
    PlayerTextDrawTextSize(playerid, XHP[playerid][40], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, XHP[playerid][40], 2);
    PlayerTextDrawColor(playerid, XHP[playerid][40], -1);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][40], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][40], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][40], 150);
    PlayerTextDrawFont(playerid, XHP[playerid][40], 1);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][40], 1);

    XHP[playerid][41] = CreatePlayerTextDraw(playerid, 551.000, 393.000, "Dan mengandung user +18");
    PlayerTextDrawLetterSize(playerid, XHP[playerid][41], 0.137, 0.796);
    PlayerTextDrawAlignment(playerid, XHP[playerid][41], 2);
    PlayerTextDrawColor(playerid, XHP[playerid][41], -252116993);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][41], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][41], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][41], 150);
    PlayerTextDrawFont(playerid, XHP[playerid][41], 1);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][41], 1);

    XHP[playerid][42] = CreatePlayerTextDraw(playerid, 515.489, 314.700, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, XHP[playerid][42], 72.000, 19.500);
    PlayerTextDrawAlignment(playerid, XHP[playerid][42], 1);
    PlayerTextDrawColor(playerid, XHP[playerid][42], 255);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][42], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][42], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][42], 255);
    PlayerTextDrawFont(playerid, XHP[playerid][42], 4);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][42], 1);
    PlayerTextDrawSetSelectable(playerid, XHP[playerid][42], 1);

    XHP[playerid][43] = CreatePlayerTextDraw(playerid, 552.000, 319.000, "Chat Log");
    PlayerTextDrawLetterSize(playerid, XHP[playerid][43], 0.170, 1.098);
    PlayerTextDrawAlignment(playerid, XHP[playerid][43], 2);
    PlayerTextDrawColor(playerid, XHP[playerid][43], -252116993);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][43], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][43], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][43], 150);
    PlayerTextDrawFont(playerid, XHP[playerid][43], 1);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][43], 1);

    XHP[playerid][44] = CreatePlayerTextDraw(playerid, 552.000, 337.000, "Di awasi Zeus");
    PlayerTextDrawLetterSize(playerid, XHP[playerid][44], 0.107, 0.596);
    PlayerTextDrawAlignment(playerid, XHP[playerid][44], 2);
    PlayerTextDrawColor(playerid, XHP[playerid][44], -252116993);
    PlayerTextDrawSetShadow(playerid, XHP[playerid][44], 0);
    PlayerTextDrawSetOutline(playerid, XHP[playerid][44], 0);
    PlayerTextDrawBackgroundColor(playerid, XHP[playerid][44], 150);
    PlayerTextDrawFont(playerid, XHP[playerid][44], 1);
    PlayerTextDrawSetProportional(playerid, XHP[playerid][44], 1);    

    //kontak
    KontakHp[playerid][0] = CreatePlayerTextDraw(playerid, 573.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][0], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][0], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][0], 16423679);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][0], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][0], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][0], 1);

    KontakHp[playerid][1] = CreatePlayerTextDraw(playerid, 483.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][1], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][1], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][1], 16423679);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][1], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][1], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][1], 1);

    KontakHp[playerid][2] = CreatePlayerTextDraw(playerid, 573.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][2], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][2], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][2], 16423679);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][2], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][2], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][2], 1);

    KontakHp[playerid][3] = CreatePlayerTextDraw(playerid, 483.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][3], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][3], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][3], 16423679);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][3], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][3], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][3], 1);

    KontakHp[playerid][4] = CreatePlayerTextDraw(playerid, 490.500, 148.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][4], 120.597, 263.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][4], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][4], 16423679);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][4], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][4], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][4], 1);

    KontakHp[playerid][5] = CreatePlayerTextDraw(playerid, 504.500, 130.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][5], 92.597, 298.500);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][5], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][5], 16423679);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][5], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][5], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][5], 1);

    KontakHp[playerid][6] = CreatePlayerTextDraw(playerid, 572.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][6], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][6], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][6], 255);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][6], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][6], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][6], 1);

    KontakHp[playerid][7] = CreatePlayerTextDraw(playerid, 484.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][7], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][7], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][7], 255);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][7], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][7], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][7], 1);

    KontakHp[playerid][8] = CreatePlayerTextDraw(playerid, 572.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][8], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][8], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][8], 255);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][8], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][8], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][8], 1);

    KontakHp[playerid][9] = CreatePlayerTextDraw(playerid, 484.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][9], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][9], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][9], 255);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][9], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][9], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][9], 1);

    KontakHp[playerid][10] = CreatePlayerTextDraw(playerid, 505.500, 131.179, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][10], 90.583, 295.200);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][10], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][10], 255);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][10], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][10], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][10], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][10], 1);

    KontakHp[playerid][11] = CreatePlayerTextDraw(playerid, 491.500, 149.270, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][11], 118.694, 259.500);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][11], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][11], 255);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][11], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][11], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][11], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][11], 1);

    KontakHp[playerid][12] = CreatePlayerTextDraw(playerid, 569.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][12], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][12], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][12], 505428735);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][12], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][12], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][12], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][12], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][12], 1);

    KontakHp[playerid][13] = CreatePlayerTextDraw(playerid, 487.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][13], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][13], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][13], 505428735);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][13], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][13], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][13], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][13], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][13], 1);

    KontakHp[playerid][14] = CreatePlayerTextDraw(playerid, 508.500, 135.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][14], 82.583, 287.200);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][14], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][14], 505428735);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][14], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][14], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][14], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][14], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][14], 1);

    KontakHp[playerid][15] = CreatePlayerTextDraw(playerid, 569.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][15], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][15], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][15], 505428735);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][15], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][15], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][15], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][15], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][15], 1);

    KontakHp[playerid][16] = CreatePlayerTextDraw(playerid, 487.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][16], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][16], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][16], 505428735);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][16], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][16], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][16], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][16], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][16], 1);

    KontakHp[playerid][17] = CreatePlayerTextDraw(playerid, 494.500, 152.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][17], 112.800, 253.500);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][17], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][17], 505428735);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][17], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][17], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][17], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][17], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][17], 1);

    KontakHp[playerid][18] = CreatePlayerTextDraw(playerid, 529.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][18], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][18], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][18], 255);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][18], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][18], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][18], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][18], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][18], 1);

    KontakHp[playerid][19] = CreatePlayerTextDraw(playerid, 562.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][19], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][19], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][19], 255);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][19], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][19], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][19], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][19], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][19], 1);

    KontakHp[playerid][20] = CreatePlayerTextDraw(playerid, 534.000, 140.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][20], 34.000, 12.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][20], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][20], 255);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][20], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][20], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][20], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][20], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][20], 1);

    KontakHp[playerid][21] = CreatePlayerTextDraw(playerid, 562.000, 144.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][21], 3.000, 4.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][21], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][21], 1768516095);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][21], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][21], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][21], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][21], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][21], 1);

    KontakHp[playerid][22] = CreatePlayerTextDraw(playerid, 540.000, 145.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][22], 19.000, 1.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][22], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][22], 1768516095);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][22], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][22], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][22], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][22], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][22], 1);

    KontakHp[playerid][23] = CreatePlayerTextDraw(playerid, 584.000, 143.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][23], 14.000, 6.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][23], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][23], -1);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][23], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][23], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][23], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][23], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][23], 1);

    KontakHp[playerid][24] = CreatePlayerTextDraw(playerid, 584.500, 144.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][24], 13.000, 4.500);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][24], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][24], -1329275137);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][24], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][24], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][24], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][24], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][24], 1);

    KontakHp[playerid][25] = CreatePlayerTextDraw(playerid, 585.500, 145.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][25], 8.000, 2.500);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][25], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][25], -1);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][25], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][25], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][25], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][25], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][25], 1);

    KontakHp[playerid][26] = CreatePlayerTextDraw(playerid, 579.500, 142.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][26], 0.800, 6.500);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][26], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][26], -1);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][26], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][26], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][26], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][26], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][26], 1);

    KontakHp[playerid][27] = CreatePlayerTextDraw(playerid, 577.500, 143.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][27], 0.800, 5.500);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][27], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][27], -1);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][27], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][27], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][27], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][27], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][27], 1);

    KontakHp[playerid][28] = CreatePlayerTextDraw(playerid, 575.489, 144.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][28], 1.000, 4.500);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][28], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][28], -1);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][28], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][28], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][28], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][28], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][28], 1);

    KontakHp[playerid][29] = CreatePlayerTextDraw(playerid, 573.799, 146.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][29], 0.800, 2.500);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][29], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][29], -1);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][29], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][29], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][29], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][29], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][29], 1);

    KontakHp[playerid][30] = CreatePlayerTextDraw(playerid, 506.489, 407.700, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][30], 92.000, 8.500);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][30], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][30], -2071623937);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][30], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][30], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][30], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][30], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][30], 1);
    PlayerTextDrawSetSelectable(playerid, KontakHp[playerid][30], 1);

    KontakHp[playerid][31] = CreatePlayerTextDraw(playerid, 538.000, 182.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][31], 30.000, 31.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][31], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][31], -1);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][31], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][31], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][31], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][31], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][31], 1);

    KontakHp[playerid][32] = CreatePlayerTextDraw(playerid, 530.000, 208.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][32], 48.000, 23.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][32], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][32], -1);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][32], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][32], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][32], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][32], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][32], 1);

    KontakHp[playerid][33] = CreatePlayerTextDraw(playerid, 603.000, 392.000, "Hindari Telepon Tidak di kenal, Awas Scam!");
    PlayerTextDrawLetterSize(playerid, KontakHp[playerid][33], 0.138, 0.797);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][33], 3);
    PlayerTextDrawColor(playerid, KontakHp[playerid][33], -252116993);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][33], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][33], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][33], 150);
    PlayerTextDrawFont(playerid, KontakHp[playerid][33], 1);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][33], 1);

    KontakHp[playerid][34] = CreatePlayerTextDraw(playerid, 515.489, 289.700, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][34], 72.000, 19.500);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][34], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][34], -1819044865);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][34], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][34], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][34], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][34], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][34], 1);
    PlayerTextDrawSetSelectable(playerid, KontakHp[playerid][34], 1);

    KontakHp[playerid][35] = CreatePlayerTextDraw(playerid, 515.489, 264.700, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][35], 72.000, 19.500);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][35], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][35], -1819044865);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][35], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][35], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][35], 255);
    PlayerTextDrawFont(playerid, KontakHp[playerid][35], 4);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][35], 1);
    PlayerTextDrawSetSelectable(playerid, KontakHp[playerid][35], 1);

    KontakHp[playerid][36] = CreatePlayerTextDraw(playerid, 552.000, 293.000, "Cek Contact");
    PlayerTextDrawLetterSize(playerid, KontakHp[playerid][36], 0.170, 1.098);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][36], 2);
    PlayerTextDrawColor(playerid, KontakHp[playerid][36], -252116993);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][36], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][36], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][36], 150);
    PlayerTextDrawFont(playerid, KontakHp[playerid][36], 1);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][36], 1);

    KontakHp[playerid][37] = CreatePlayerTextDraw(playerid, 554.000, 249.000, "Your Number : +6281399443322");
    PlayerTextDrawLetterSize(playerid, KontakHp[playerid][37], 0.138, 0.797);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][37], 2);
    PlayerTextDrawColor(playerid, KontakHp[playerid][37], -252116993);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][37], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][37], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][37], 150);
    PlayerTextDrawFont(playerid, KontakHp[playerid][37], 1);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][37], 1);

    KontakHp[playerid][38] = CreatePlayerTextDraw(playerid, 524.000, 233.000, "Hi, Lival_Johnson!");
    PlayerTextDrawLetterSize(playerid, KontakHp[playerid][38], 0.200, 1.098);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][38], 1);
    PlayerTextDrawColor(playerid, KontakHp[playerid][38], -252116993);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][38], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][38], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][38], 150);
    PlayerTextDrawFont(playerid, KontakHp[playerid][38], 1);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][38], 1);

    KontakHp[playerid][39] = CreatePlayerTextDraw(playerid, 552.000, 269.000, "Add Contact");
    PlayerTextDrawLetterSize(playerid, KontakHp[playerid][39], 0.170, 1.098);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][39], 2);
    PlayerTextDrawColor(playerid, KontakHp[playerid][39], -252116993);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][39], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][39], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][39], 150);
    PlayerTextDrawFont(playerid, KontakHp[playerid][39], 1);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][39], 1);

    KontakHp[playerid][40] = CreatePlayerTextDraw(playerid, 515.000, 142.000, "12.00");
    PlayerTextDrawLetterSize(playerid, KontakHp[playerid][40], 0.180, 1.098);
    PlayerTextDrawTextSize(playerid, KontakHp[playerid][40], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, KontakHp[playerid][40], 2);
    PlayerTextDrawColor(playerid, KontakHp[playerid][40], -1);
    PlayerTextDrawSetShadow(playerid, KontakHp[playerid][40], 0);
    PlayerTextDrawSetOutline(playerid, KontakHp[playerid][40], 0);
    PlayerTextDrawBackgroundColor(playerid, KontakHp[playerid][40], 150);
    PlayerTextDrawFont(playerid, KontakHp[playerid][40], 1);
    PlayerTextDrawSetProportional(playerid, KontakHp[playerid][40], 1);

    //bank
    BankHp[playerid][0] = CreatePlayerTextDraw(playerid, 573.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][0], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][0], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][0], 16423679);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][0], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][0], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][0], 1);

    BankHp[playerid][1] = CreatePlayerTextDraw(playerid, 483.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][1], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][1], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][1], 16423679);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][1], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][1], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][1], 1);

    BankHp[playerid][2] = CreatePlayerTextDraw(playerid, 573.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][2], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][2], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][2], 16423679);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][2], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][2], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][2], 1);

    BankHp[playerid][3] = CreatePlayerTextDraw(playerid, 483.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][3], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][3], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][3], 16423679);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][3], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][3], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][3], 1);

    BankHp[playerid][4] = CreatePlayerTextDraw(playerid, 490.500, 148.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][4], 120.597, 263.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][4], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][4], 16423679);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][4], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][4], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][4], 1);

    BankHp[playerid][5] = CreatePlayerTextDraw(playerid, 504.500, 130.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][5], 92.597, 298.500);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][5], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][5], 16423679);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][5], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][5], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][5], 1);

    BankHp[playerid][6] = CreatePlayerTextDraw(playerid, 572.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][6], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][6], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][6], 255);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][6], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][6], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][6], 1);

    BankHp[playerid][7] = CreatePlayerTextDraw(playerid, 484.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][7], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][7], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][7], 255);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][7], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][7], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][7], 1);

    BankHp[playerid][8] = CreatePlayerTextDraw(playerid, 572.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][8], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][8], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][8], 255);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][8], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][8], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][8], 1);

    BankHp[playerid][9] = CreatePlayerTextDraw(playerid, 484.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][9], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][9], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][9], 255);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][9], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][9], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][9], 1);

    BankHp[playerid][10] = CreatePlayerTextDraw(playerid, 505.500, 131.179, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][10], 90.583, 295.200);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][10], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][10], 255);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][10], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][10], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][10], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][10], 1);

    BankHp[playerid][11] = CreatePlayerTextDraw(playerid, 491.500, 149.270, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][11], 118.694, 259.500);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][11], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][11], 255);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][11], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][11], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][11], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][11], 1);

    BankHp[playerid][12] = CreatePlayerTextDraw(playerid, 569.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][12], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][12], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][12], 505428735);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][12], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][12], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][12], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][12], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][12], 1);

    BankHp[playerid][13] = CreatePlayerTextDraw(playerid, 487.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][13], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][13], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][13], 505428735);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][13], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][13], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][13], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][13], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][13], 1);

    BankHp[playerid][14] = CreatePlayerTextDraw(playerid, 508.500, 135.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][14], 82.583, 287.200);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][14], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][14], 505428735);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][14], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][14], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][14], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][14], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][14], 1);

    BankHp[playerid][15] = CreatePlayerTextDraw(playerid, 569.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][15], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][15], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][15], 505428735);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][15], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][15], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][15], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][15], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][15], 1);

    BankHp[playerid][16] = CreatePlayerTextDraw(playerid, 487.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][16], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][16], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][16], 505428735);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][16], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][16], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][16], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][16], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][16], 1);

    BankHp[playerid][17] = CreatePlayerTextDraw(playerid, 494.500, 152.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][17], 112.800, 253.500);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][17], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][17], 505428735);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][17], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][17], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][17], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][17], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][17], 1);

    BankHp[playerid][18] = CreatePlayerTextDraw(playerid, 529.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][18], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][18], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][18], 255);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][18], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][18], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][18], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][18], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][18], 1);

    BankHp[playerid][19] = CreatePlayerTextDraw(playerid, 562.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][19], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][19], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][19], 255);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][19], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][19], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][19], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][19], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][19], 1);

    BankHp[playerid][20] = CreatePlayerTextDraw(playerid, 534.000, 140.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][20], 34.000, 12.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][20], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][20], 255);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][20], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][20], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][20], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][20], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][20], 1);

    BankHp[playerid][21] = CreatePlayerTextDraw(playerid, 562.000, 144.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][21], 3.000, 4.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][21], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][21], 1768516095);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][21], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][21], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][21], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][21], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][21], 1);

    BankHp[playerid][22] = CreatePlayerTextDraw(playerid, 540.000, 145.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][22], 19.000, 1.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][22], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][22], 1768516095);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][22], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][22], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][22], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][22], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][22], 1);

    BankHp[playerid][23] = CreatePlayerTextDraw(playerid, 584.000, 143.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][23], 14.000, 6.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][23], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][23], -1);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][23], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][23], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][23], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][23], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][23], 1);

    BankHp[playerid][24] = CreatePlayerTextDraw(playerid, 584.500, 144.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][24], 13.000, 4.500);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][24], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][24], -1329275137);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][24], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][24], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][24], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][24], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][24], 1);

    BankHp[playerid][25] = CreatePlayerTextDraw(playerid, 585.500, 145.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][25], 8.000, 2.500);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][25], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][25], -1);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][25], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][25], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][25], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][25], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][25], 1);

    BankHp[playerid][26] = CreatePlayerTextDraw(playerid, 579.500, 142.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][26], 0.800, 6.500);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][26], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][26], -1);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][26], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][26], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][26], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][26], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][26], 1);

    BankHp[playerid][27] = CreatePlayerTextDraw(playerid, 577.500, 143.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][27], 0.800, 5.500);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][27], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][27], -1);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][27], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][27], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][27], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][27], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][27], 1);

    BankHp[playerid][28] = CreatePlayerTextDraw(playerid, 575.489, 144.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][28], 1.000, 4.500);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][28], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][28], -1);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][28], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][28], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][28], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][28], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][28], 1);

    BankHp[playerid][29] = CreatePlayerTextDraw(playerid, 573.799, 146.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][29], 0.800, 2.500);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][29], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][29], -1);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][29], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][29], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][29], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][29], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][29], 1);

    BankHp[playerid][30] = CreatePlayerTextDraw(playerid, 506.489, 407.700, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][30], 92.000, 8.500);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][30], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][30], -2071623937);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][30], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][30], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][30], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][30], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][30], 1);
    PlayerTextDrawSetSelectable(playerid, BankHp[playerid][30], 1);

    BankHp[playerid][31] = CreatePlayerTextDraw(playerid, 504.489, 187.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][31], 94.000, 80.500);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][31], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][31], 539026175);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][31], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][31], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][31], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][31], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][31], 1);

    BankHp[playerid][32] = CreatePlayerTextDraw(playerid, 499.489, 194.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][32], 104.000, 66.500);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][32], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][32], 539026175);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][32], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][32], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][32], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][32], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][32], 1);

    BankHp[playerid][33] = CreatePlayerTextDraw(playerid, 496.000, 183.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][33], 20.000, 28.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][33], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][33], 539026175);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][33], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][33], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][33], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][33], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][33], 1);

    BankHp[playerid][34] = CreatePlayerTextDraw(playerid, 496.000, 245.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][34], 20.000, 28.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][34], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][34], 539026175);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][34], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][34], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][34], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][34], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][34], 1);

    BankHp[playerid][35] = CreatePlayerTextDraw(playerid, 587.000, 183.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][35], 20.000, 28.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][35], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][35], 539026175);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][35], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][35], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][35], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][35], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][35], 1);

    BankHp[playerid][36] = CreatePlayerTextDraw(playerid, 587.000, 245.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][36], 20.000, 28.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][36], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][36], 539026175);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][36], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][36], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][36], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][36], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][36], 1);

    BankHp[playerid][37] = CreatePlayerTextDraw(playerid, 513.489, 306.700, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][37], 72.000, 19.500);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][37], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][37], 539026175);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][37], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][37], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][37], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][37], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][37], 1);
    PlayerTextDrawSetSelectable(playerid, BankHp[playerid][37], 1);

    BankHp[playerid][38] = CreatePlayerTextDraw(playerid, 564.000, 211.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][38], 28.000, 32.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][38], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][38], -12775937);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][38], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][38], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][38], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][38], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][38], 1);

    BankHp[playerid][39] = CreatePlayerTextDraw(playerid, 576.000, 211.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][39], 28.000, 32.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][39], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][39], -5302017);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][39], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][39], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][39], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][39], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][39], 1);

    BankHp[playerid][40] = CreatePlayerTextDraw(playerid, 513.489, 281.700, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, BankHp[playerid][40], 72.000, 19.500);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][40], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][40], 539026175);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][40], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][40], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][40], 255);
    PlayerTextDrawFont(playerid, BankHp[playerid][40], 4);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][40], 1);
    PlayerTextDrawSetSelectable(playerid, BankHp[playerid][40], 1);

    BankHp[playerid][41] = CreatePlayerTextDraw(playerid, 507.000, 189.000, "MBANKING DPR");
    PlayerTextDrawLetterSize(playerid, BankHp[playerid][41], 0.159, 0.898);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][41], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][41], -252116993);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][41], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][41], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][41], 150);
    PlayerTextDrawFont(playerid, BankHp[playerid][41], 1);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][41], 1);

    BankHp[playerid][42] = CreatePlayerTextDraw(playerid, 601.000, 258.000, "6243 - 1332 - 1442 - 1009");
    PlayerTextDrawLetterSize(playerid, BankHp[playerid][42], 0.139, 0.798);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][42], 3);
    PlayerTextDrawColor(playerid, BankHp[playerid][42], -252116993);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][42], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][42], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][42], 150);
    PlayerTextDrawFont(playerid, BankHp[playerid][42], 1);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][42], 1);

    BankHp[playerid][43] = CreatePlayerTextDraw(playerid, 507.000, 220.000, "$1.999.999");
    PlayerTextDrawLetterSize(playerid, BankHp[playerid][43], 0.220, 1.199);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][43], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][43], -252116993);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][43], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][43], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][43], 150);
    PlayerTextDrawFont(playerid, BankHp[playerid][43], 1);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][43], 1);

    BankHp[playerid][44] = CreatePlayerTextDraw(playerid, 550.000, 310.000, "Invoice");
    PlayerTextDrawLetterSize(playerid, BankHp[playerid][44], 0.170, 1.098);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][44], 2);
    PlayerTextDrawColor(playerid, BankHp[playerid][44], -252116993);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][44], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][44], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][44], 150);
    PlayerTextDrawFont(playerid, BankHp[playerid][44], 1);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][44], 1);

    BankHp[playerid][45] = CreatePlayerTextDraw(playerid, 601.000, 393.000, "Di Awasi Oleh Komif");
    PlayerTextDrawLetterSize(playerid, BankHp[playerid][45], 0.139, 0.798);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][45], 3);
    PlayerTextDrawColor(playerid, BankHp[playerid][45], -252116993);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][45], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][45], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][45], 150);
    PlayerTextDrawFont(playerid, BankHp[playerid][45], 1);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][45], 1);

    BankHp[playerid][46] = CreatePlayerTextDraw(playerid, 525.000, 173.000, "Hi, Lival_Johnson!");
    PlayerTextDrawLetterSize(playerid, BankHp[playerid][46], 0.200, 1.098);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][46], 1);
    PlayerTextDrawColor(playerid, BankHp[playerid][46], -252116993);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][46], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][46], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][46], 150);
    PlayerTextDrawFont(playerid, BankHp[playerid][46], 1);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][46], 1);

    BankHp[playerid][47] = CreatePlayerTextDraw(playerid, 550.000, 286.000, "Transfer");
    PlayerTextDrawLetterSize(playerid, BankHp[playerid][47], 0.170, 1.098);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][47], 2);
    PlayerTextDrawColor(playerid, BankHp[playerid][47], -252116993);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][47], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][47], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][47], 150);
    PlayerTextDrawFont(playerid, BankHp[playerid][47], 1);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][47], 1);

    BankHp[playerid][48] = CreatePlayerTextDraw(playerid, 515.000, 142.000, "12.00");
    PlayerTextDrawLetterSize(playerid, BankHp[playerid][48], 0.180, 1.098);
    PlayerTextDrawTextSize(playerid, BankHp[playerid][48], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, BankHp[playerid][48], 2);
    PlayerTextDrawColor(playerid, BankHp[playerid][48], -1);
    PlayerTextDrawSetShadow(playerid, BankHp[playerid][48], 0);
    PlayerTextDrawSetOutline(playerid, BankHp[playerid][48], 0);
    PlayerTextDrawBackgroundColor(playerid, BankHp[playerid][48], 150);
    PlayerTextDrawFont(playerid, BankHp[playerid][48], 1);
    PlayerTextDrawSetProportional(playerid, BankHp[playerid][48], 1);    

    //maxim
    MaximHp[playerid][0] = CreatePlayerTextDraw(playerid, 573.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][0], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][0], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][0], 16423679);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][0], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][0], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][0], 1);

    MaximHp[playerid][1] = CreatePlayerTextDraw(playerid, 483.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][1], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][1], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][1], 16423679);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][1], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][1], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][1], 1);

    MaximHp[playerid][2] = CreatePlayerTextDraw(playerid, 573.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][2], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][2], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][2], 16423679);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][2], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][2], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][2], 1);

    MaximHp[playerid][3] = CreatePlayerTextDraw(playerid, 483.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][3], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][3], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][3], 16423679);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][3], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][3], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][3], 1);

    MaximHp[playerid][4] = CreatePlayerTextDraw(playerid, 490.500, 148.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][4], 120.597, 263.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][4], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][4], 16423679);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][4], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][4], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][4], 1);

    MaximHp[playerid][5] = CreatePlayerTextDraw(playerid, 504.500, 130.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][5], 92.597, 298.500);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][5], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][5], 16423679);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][5], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][5], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][5], 1);

    MaximHp[playerid][6] = CreatePlayerTextDraw(playerid, 572.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][6], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][6], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][6], 255);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][6], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][6], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][6], 1);

    MaximHp[playerid][7] = CreatePlayerTextDraw(playerid, 484.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][7], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][7], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][7], 255);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][7], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][7], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][7], 1);

    MaximHp[playerid][8] = CreatePlayerTextDraw(playerid, 572.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][8], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][8], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][8], 255);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][8], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][8], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][8], 1);

    MaximHp[playerid][9] = CreatePlayerTextDraw(playerid, 484.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][9], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][9], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][9], 255);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][9], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][9], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][9], 1);

    MaximHp[playerid][10] = CreatePlayerTextDraw(playerid, 505.500, 131.179, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][10], 90.583, 295.200);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][10], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][10], 255);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][10], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][10], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][10], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][10], 1);

    MaximHp[playerid][11] = CreatePlayerTextDraw(playerid, 491.500, 149.270, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][11], 118.694, 259.500);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][11], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][11], 255);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][11], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][11], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][11], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][11], 1);

    MaximHp[playerid][12] = CreatePlayerTextDraw(playerid, 569.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][12], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][12], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][12], 505428735);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][12], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][12], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][12], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][12], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][12], 1);

    MaximHp[playerid][13] = CreatePlayerTextDraw(playerid, 487.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][13], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][13], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][13], 505428735);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][13], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][13], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][13], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][13], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][13], 1);

    MaximHp[playerid][14] = CreatePlayerTextDraw(playerid, 508.500, 135.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][14], 82.583, 287.200);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][14], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][14], 505428735);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][14], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][14], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][14], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][14], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][14], 1);

    MaximHp[playerid][15] = CreatePlayerTextDraw(playerid, 569.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][15], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][15], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][15], 505428735);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][15], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][15], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][15], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][15], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][15], 1);

    MaximHp[playerid][16] = CreatePlayerTextDraw(playerid, 487.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][16], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][16], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][16], 505428735);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][16], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][16], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][16], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][16], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][16], 1);

    MaximHp[playerid][17] = CreatePlayerTextDraw(playerid, 494.500, 152.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][17], 112.800, 253.500);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][17], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][17], 505428735);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][17], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][17], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][17], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][17], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][17], 1);

    MaximHp[playerid][18] = CreatePlayerTextDraw(playerid, 529.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][18], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][18], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][18], 255);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][18], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][18], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][18], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][18], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][18], 1);

    MaximHp[playerid][19] = CreatePlayerTextDraw(playerid, 562.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][19], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][19], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][19], 255);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][19], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][19], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][19], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][19], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][19], 1);

    MaximHp[playerid][20] = CreatePlayerTextDraw(playerid, 534.000, 140.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][20], 34.000, 12.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][20], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][20], 255);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][20], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][20], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][20], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][20], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][20], 1);

    MaximHp[playerid][21] = CreatePlayerTextDraw(playerid, 562.000, 144.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][21], 3.000, 4.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][21], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][21], 1768516095);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][21], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][21], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][21], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][21], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][21], 1);

    MaximHp[playerid][22] = CreatePlayerTextDraw(playerid, 540.000, 145.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][22], 19.000, 1.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][22], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][22], 1768516095);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][22], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][22], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][22], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][22], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][22], 1);

    MaximHp[playerid][23] = CreatePlayerTextDraw(playerid, 584.000, 143.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][23], 14.000, 6.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][23], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][23], -1);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][23], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][23], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][23], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][23], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][23], 1);

    MaximHp[playerid][24] = CreatePlayerTextDraw(playerid, 584.500, 144.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][24], 13.000, 4.500);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][24], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][24], -1329275137);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][24], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][24], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][24], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][24], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][24], 1);

    MaximHp[playerid][25] = CreatePlayerTextDraw(playerid, 585.500, 145.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][25], 8.000, 2.500);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][25], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][25], -1);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][25], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][25], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][25], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][25], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][25], 1);

    MaximHp[playerid][26] = CreatePlayerTextDraw(playerid, 579.500, 142.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][26], 0.800, 6.500);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][26], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][26], -1);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][26], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][26], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][26], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][26], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][26], 1);

    MaximHp[playerid][27] = CreatePlayerTextDraw(playerid, 577.500, 143.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][27], 0.800, 5.500);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][27], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][27], -1);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][27], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][27], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][27], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][27], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][27], 1);

    MaximHp[playerid][28] = CreatePlayerTextDraw(playerid, 575.489, 144.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][28], 1.000, 4.500);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][28], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][28], -1);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][28], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][28], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][28], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][28], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][28], 1);

    MaximHp[playerid][29] = CreatePlayerTextDraw(playerid, 573.799, 146.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][29], 0.800, 2.500);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][29], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][29], -1);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][29], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][29], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][29], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][29], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][29], 1);

    MaximHp[playerid][30] = CreatePlayerTextDraw(playerid, 506.489, 407.700, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][30], 92.000, 8.500);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][30], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][30], -2071623937);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][30], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][30], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][30], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][30], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][30], 1);
    PlayerTextDrawSetSelectable(playerid, MaximHp[playerid][30], 1);

    MaximHp[playerid][31] = CreatePlayerTextDraw(playerid, 504.489, 187.700, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][31], 94.000, 80.500);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][31], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][31], -2686721);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][31], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][31], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][31], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][31], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][31], 1);

    MaximHp[playerid][32] = CreatePlayerTextDraw(playerid, 499.489, 194.700, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][32], 104.000, 66.500);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][32], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][32], -2686721);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][32], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][32], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][32], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][32], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][32], 1);

    MaximHp[playerid][33] = CreatePlayerTextDraw(playerid, 496.000, 183.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][33], 20.000, 28.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][33], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][33], -2686721);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][33], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][33], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][33], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][33], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][33], 1);

    MaximHp[playerid][34] = CreatePlayerTextDraw(playerid, 496.000, 245.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][34], 20.000, 28.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][34], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][34], -2686721);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][34], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][34], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][34], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][34], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][34], 1);

    MaximHp[playerid][35] = CreatePlayerTextDraw(playerid, 587.000, 183.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][35], 20.000, 28.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][35], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][35], -2686721);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][35], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][35], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][35], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][35], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][35], 1);

    MaximHp[playerid][36] = CreatePlayerTextDraw(playerid, 587.000, 245.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][36], 20.000, 28.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][36], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][36], -2686721);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][36], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][36], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][36], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][36], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][36], 1);

    MaximHp[playerid][37] = CreatePlayerTextDraw(playerid, 504.489, 293.700, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][37], 94.000, 22.500);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][37], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][37], -2686721);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][37], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][37], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][37], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][37], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][37], 1);

    MaximHp[playerid][38] = CreatePlayerTextDraw(playerid, 496.000, 288.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][38], 20.000, 34.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][38], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][38], -2686721);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][38], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][38], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][38], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][38], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][38], 1);

    MaximHp[playerid][39] = CreatePlayerTextDraw(playerid, 587.000, 288.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][39], 20.000, 34.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][39], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][39], -2686721);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][39], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][39], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][39], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][39], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][39], 1);

    MaximHp[playerid][40] = CreatePlayerTextDraw(playerid, 504.489, 325.700, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][40], 94.000, 19.500);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][40], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][40], -2686721);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][40], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][40], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][40], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][40], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][40], 1);
    PlayerTextDrawSetSelectable(playerid, MaximHp[playerid][40], 1);

    MaximHp[playerid][41] = CreatePlayerTextDraw(playerid, 496.000, 321.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][41], 17.000, 29.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][41], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][41], -2686721);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][41], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][41], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][41], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][41], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][41], 1);

    MaximHp[playerid][42] = CreatePlayerTextDraw(playerid, 590.000, 321.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][42], 17.000, 29.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][42], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][42], -2686721);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][42], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][42], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][42], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][42], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][42], 1);

    MaximHp[playerid][43] = CreatePlayerTextDraw(playerid, 507.489, 208.700, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][43], 15.000, 4.500);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][43], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][43], 505428735);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][43], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][43], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][43], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][43], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][43], 1);

    MaximHp[playerid][44] = CreatePlayerTextDraw(playerid, 503.000, 203.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][44], 24.000, 12.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][44], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][44], 505428735);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][44], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][44], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][44], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][44], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][44], 1);

    MaximHp[playerid][45] = CreatePlayerTextDraw(playerid, 509.000, 194.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][45], 11.000, 12.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][45], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][45], 505428735);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][45], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][45], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][45], 255);
    PlayerTextDrawFont(playerid, MaximHp[playerid][45], 4);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][45], 1);

    MaximHp[playerid][46] = CreatePlayerTextDraw(playerid, 525.000, 204.000, "Hi, Lival_Johnson!");
    PlayerTextDrawLetterSize(playerid, MaximHp[playerid][46], 0.200, 1.099);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][46], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][46], 505428735);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][46], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][46], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][46], 150);
    PlayerTextDrawFont(playerid, MaximHp[playerid][46], 1);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][46], 1);

    MaximHp[playerid][47] = CreatePlayerTextDraw(playerid, 504.000, 216.000, "Temukan Maxim Anda dalam");
    PlayerTextDrawLetterSize(playerid, MaximHp[playerid][47], 0.170, 1.099);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][47], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][47], 505428735);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][47], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][47], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][47], 150);
    PlayerTextDrawFont(playerid, MaximHp[playerid][47], 1);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][47], 1);

    MaximHp[playerid][48] = CreatePlayerTextDraw(playerid, 504.000, 226.000, "hitungan detik! Pesan sekarang");
    PlayerTextDrawLetterSize(playerid, MaximHp[playerid][48], 0.170, 1.099);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][48], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][48], 505428735);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][48], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][48], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][48], 150);
    PlayerTextDrawFont(playerid, MaximHp[playerid][48], 1);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][48], 1);

    MaximHp[playerid][49] = CreatePlayerTextDraw(playerid, 504.000, 236.000, "dan nikmati perjalanan anda");
    PlayerTextDrawLetterSize(playerid, MaximHp[playerid][49], 0.170, 1.099);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][49], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][49], 505428735);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][49], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][49], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][49], 150);
    PlayerTextDrawFont(playerid, MaximHp[playerid][49], 1);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][49], 1);

    MaximHp[playerid][50] = CreatePlayerTextDraw(playerid, 504.000, 248.000, "dengan layanan kami.");
    PlayerTextDrawLetterSize(playerid, MaximHp[playerid][50], 0.170, 1.099);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][50], 1);
    PlayerTextDrawColor(playerid, MaximHp[playerid][50], 505428735);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][50], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][50], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][50], 150);
    PlayerTextDrawFont(playerid, MaximHp[playerid][50], 1);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][50], 1);

    MaximHp[playerid][51] = CreatePlayerTextDraw(playerid, 551.000, 295.000, "Maxim Drive Online");
    PlayerTextDrawLetterSize(playerid, MaximHp[playerid][51], 0.170, 1.099);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][51], 2);
    PlayerTextDrawColor(playerid, MaximHp[playerid][51], 505428735);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][51], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][51], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][51], 150);
    PlayerTextDrawFont(playerid, MaximHp[playerid][51], 1);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][51], 1);

    MaximHp[playerid][52] = CreatePlayerTextDraw(playerid, 551.000, 305.000, "0");
    PlayerTextDrawLetterSize(playerid, MaximHp[playerid][52], 0.170, 1.099);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][52], 2);
    PlayerTextDrawColor(playerid, MaximHp[playerid][52], 505428735);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][52], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][52], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][52], 150);
    PlayerTextDrawFont(playerid, MaximHp[playerid][52], 1);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][52], 1);

    MaximHp[playerid][53] = CreatePlayerTextDraw(playerid, 553.000, 330.000, "Order Now!");
    PlayerTextDrawLetterSize(playerid, MaximHp[playerid][53], 0.170, 1.099);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][53], 2);
    PlayerTextDrawColor(playerid, MaximHp[playerid][53], 505428735);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][53], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][53], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][53], 150);
    PlayerTextDrawFont(playerid, MaximHp[playerid][53], 1);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][53], 1);

    MaximHp[playerid][54] = CreatePlayerTextDraw(playerid, 515.000, 142.000, "12.00");
    PlayerTextDrawLetterSize(playerid, MaximHp[playerid][54], 0.180, 1.098);
    PlayerTextDrawTextSize(playerid, MaximHp[playerid][54], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, MaximHp[playerid][54], 2);
    PlayerTextDrawColor(playerid, MaximHp[playerid][54], -1);
    PlayerTextDrawSetShadow(playerid, MaximHp[playerid][54], 0);
    PlayerTextDrawSetOutline(playerid, MaximHp[playerid][54], 0);
    PlayerTextDrawBackgroundColor(playerid, MaximHp[playerid][54], 150);
    PlayerTextDrawFont(playerid, MaximHp[playerid][54], 1);
    PlayerTextDrawSetProportional(playerid, MaximHp[playerid][54], 1);

    //spotify
    SpotyfHp[playerid][0] = CreatePlayerTextDraw(playerid, 573.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][0], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][0], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][0], 16423679);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][0], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][0], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][0], 1);

    SpotyfHp[playerid][1] = CreatePlayerTextDraw(playerid, 483.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][1], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][1], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][1], 16423679);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][1], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][1], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][1], 1);

    SpotyfHp[playerid][2] = CreatePlayerTextDraw(playerid, 573.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][2], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][2], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][2], 16423679);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][2], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][2], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][2], 1);

    SpotyfHp[playerid][3] = CreatePlayerTextDraw(playerid, 483.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][3], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][3], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][3], 16423679);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][3], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][3], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][3], 1);

    SpotyfHp[playerid][4] = CreatePlayerTextDraw(playerid, 490.500, 148.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][4], 120.597, 263.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][4], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][4], 16423679);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][4], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][4], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][4], 1);

    SpotyfHp[playerid][5] = CreatePlayerTextDraw(playerid, 504.500, 130.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][5], 92.597, 298.500);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][5], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][5], 16423679);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][5], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][5], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][5], 1);

    SpotyfHp[playerid][6] = CreatePlayerTextDraw(playerid, 572.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][6], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][6], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][6], 255);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][6], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][6], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][6], 1);

    SpotyfHp[playerid][7] = CreatePlayerTextDraw(playerid, 484.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][7], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][7], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][7], 255);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][7], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][7], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][7], 1);

    SpotyfHp[playerid][8] = CreatePlayerTextDraw(playerid, 572.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][8], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][8], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][8], 255);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][8], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][8], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][8], 1);

    SpotyfHp[playerid][9] = CreatePlayerTextDraw(playerid, 484.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][9], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][9], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][9], 255);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][9], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][9], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][9], 1);

    SpotyfHp[playerid][10] = CreatePlayerTextDraw(playerid, 505.500, 131.179, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][10], 90.583, 295.200);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][10], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][10], 255);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][10], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][10], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][10], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][10], 1);

    SpotyfHp[playerid][11] = CreatePlayerTextDraw(playerid, 491.500, 149.270, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][11], 118.694, 259.500);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][11], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][11], 255);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][11], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][11], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][11], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][11], 1);

    SpotyfHp[playerid][12] = CreatePlayerTextDraw(playerid, 569.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][12], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][12], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][12], 505428735);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][12], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][12], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][12], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][12], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][12], 1);

    SpotyfHp[playerid][13] = CreatePlayerTextDraw(playerid, 487.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][13], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][13], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][13], 505428735);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][13], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][13], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][13], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][13], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][13], 1);

    SpotyfHp[playerid][14] = CreatePlayerTextDraw(playerid, 508.500, 135.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][14], 82.583, 287.200);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][14], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][14], 505428735);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][14], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][14], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][14], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][14], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][14], 1);

    SpotyfHp[playerid][15] = CreatePlayerTextDraw(playerid, 569.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][15], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][15], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][15], 505428735);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][15], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][15], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][15], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][15], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][15], 1);

    SpotyfHp[playerid][16] = CreatePlayerTextDraw(playerid, 487.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][16], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][16], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][16], 505428735);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][16], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][16], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][16], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][16], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][16], 1);

    SpotyfHp[playerid][17] = CreatePlayerTextDraw(playerid, 494.500, 152.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][17], 112.800, 253.500);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][17], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][17], 505428735);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][17], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][17], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][17], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][17], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][17], 1);

    SpotyfHp[playerid][18] = CreatePlayerTextDraw(playerid, 529.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][18], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][18], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][18], 255);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][18], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][18], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][18], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][18], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][18], 1);

    SpotyfHp[playerid][19] = CreatePlayerTextDraw(playerid, 562.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][19], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][19], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][19], 255);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][19], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][19], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][19], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][19], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][19], 1);

    SpotyfHp[playerid][20] = CreatePlayerTextDraw(playerid, 534.000, 140.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][20], 34.000, 12.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][20], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][20], 255);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][20], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][20], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][20], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][20], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][20], 1);

    SpotyfHp[playerid][21] = CreatePlayerTextDraw(playerid, 562.000, 144.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][21], 3.000, 4.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][21], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][21], 1768516095);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][21], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][21], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][21], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][21], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][21], 1);

    SpotyfHp[playerid][22] = CreatePlayerTextDraw(playerid, 540.000, 145.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][22], 19.000, 1.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][22], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][22], 1768516095);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][22], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][22], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][22], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][22], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][22], 1);

    SpotyfHp[playerid][23] = CreatePlayerTextDraw(playerid, 584.000, 143.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][23], 14.000, 6.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][23], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][23], -1);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][23], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][23], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][23], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][23], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][23], 1);

    SpotyfHp[playerid][24] = CreatePlayerTextDraw(playerid, 584.500, 144.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][24], 13.000, 4.500);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][24], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][24], -1329275137);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][24], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][24], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][24], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][24], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][24], 1);

    SpotyfHp[playerid][25] = CreatePlayerTextDraw(playerid, 585.500, 145.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][25], 8.000, 2.500);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][25], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][25], -1);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][25], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][25], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][25], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][25], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][25], 1);

    SpotyfHp[playerid][26] = CreatePlayerTextDraw(playerid, 579.500, 142.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][26], 0.800, 6.500);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][26], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][26], -1);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][26], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][26], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][26], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][26], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][26], 1);

    SpotyfHp[playerid][27] = CreatePlayerTextDraw(playerid, 577.500, 143.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][27], 0.800, 5.500);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][27], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][27], -1);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][27], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][27], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][27], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][27], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][27], 1);

    SpotyfHp[playerid][28] = CreatePlayerTextDraw(playerid, 575.489, 144.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][28], 1.000, 4.500);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][28], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][28], -1);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][28], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][28], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][28], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][28], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][28], 1);

    SpotyfHp[playerid][29] = CreatePlayerTextDraw(playerid, 573.799, 146.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][29], 0.800, 2.500);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][29], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][29], -1);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][29], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][29], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][29], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][29], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][29], 1);

    SpotyfHp[playerid][30] = CreatePlayerTextDraw(playerid, 506.489, 407.700, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][30], 92.000, 8.500);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][30], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][30], -2071623937);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][30], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][30], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][30], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][30], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][30], 1);
    PlayerTextDrawSetSelectable(playerid, SpotyfHp[playerid][30], 1);

    SpotyfHp[playerid][31] = CreatePlayerTextDraw(playerid, 508.000, 170.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][31], 41.000, 43.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][31], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][31], 47710975);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][31], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][31], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][31], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][31], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][31], 1);

    SpotyfHp[playerid][32] = CreatePlayerTextDraw(playerid, 548.000, 183.000, "Spotify");
    PlayerTextDrawLetterSize(playerid, SpotyfHp[playerid][32], 0.300, 1.500);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][32], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][32], -1);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][32], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][32], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][32], 150);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][32], 1);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][32], 1);

    SpotyfHp[playerid][33] = CreatePlayerTextDraw(playerid, 514.000, 182.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][33], 29.000, 12.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][33], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][33], 255);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][33], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][33], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][33], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][33], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][33], 1);

    SpotyfHp[playerid][34] = CreatePlayerTextDraw(playerid, 514.000, 184.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][34], 29.000, 12.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][34], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][34], 47710975);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][34], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][34], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][34], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][34], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][34], 1);

    SpotyfHp[playerid][35] = CreatePlayerTextDraw(playerid, 517.000, 185.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][35], 23.000, 12.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][35], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][35], 255);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][35], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][35], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][35], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][35], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][35], 1);

    SpotyfHp[playerid][36] = CreatePlayerTextDraw(playerid, 517.000, 187.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][36], 23.000, 11.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][36], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][36], 47710975);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][36], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][36], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][36], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][36], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][36], 1);

    SpotyfHp[playerid][37] = CreatePlayerTextDraw(playerid, 520.000, 188.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][37], 18.000, 11.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][37], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][37], 255);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][37], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][37], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][37], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][37], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][37], 1);

    SpotyfHp[playerid][38] = CreatePlayerTextDraw(playerid, 521.000, 190.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][38], 16.000, 9.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][38], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][38], 47710975);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][38], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][38], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][38], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][38], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][38], 1);

    SpotyfHp[playerid][39] = CreatePlayerTextDraw(playerid, 523.000, 191.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][39], 12.000, 11.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][39], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][39], 255);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][39], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][39], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][39], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][39], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][39], 1);

    SpotyfHp[playerid][40] = CreatePlayerTextDraw(playerid, 507.000, 221.000, "LOADSC6:loadsc6");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][40], 90.000, 90.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][40], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][40], -1);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][40], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][40], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][40], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][40], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][40], 1);

    SpotyfHp[playerid][41] = CreatePlayerTextDraw(playerid, 507.000, 314.000, "No Title.");
    PlayerTextDrawLetterSize(playerid, SpotyfHp[playerid][41], 0.180, 0.899);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][41], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][41], -1);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][41], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][41], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][41], 150);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][41], 1);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][41], 1);

    SpotyfHp[playerid][42] = CreatePlayerTextDraw(playerid, 507.489, 326.700, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][42], 90.000, 0.500);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][42], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][42], -1);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][42], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][42], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][42], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][42], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][42], 0);

    SpotyfHp[playerid][43] = CreatePlayerTextDraw(playerid, 564.000, 325.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][43], 4.000, 4.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][43], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][43], -1);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][43], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][43], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][43], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][43], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][43], 1);

    SpotyfHp[playerid][44] = CreatePlayerTextDraw(playerid, 534.000, 344.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][44], 38.000, 40.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][44], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][44], 47710975);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][44], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][44], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][44], 255);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][44], 4);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][44], 1);
    PlayerTextDrawSetSelectable(playerid, SpotyfHp[playerid][44], 1);

    SpotyfHp[playerid][45] = CreatePlayerTextDraw(playerid, 551.000, 350.000, ">");
    PlayerTextDrawLetterSize(playerid, SpotyfHp[playerid][45], 0.419, 2.899);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][45], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][45], -1);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][45], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][45], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][45], 150);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][45], 1);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][45], 1);

    SpotyfHp[playerid][46] = CreatePlayerTextDraw(playerid, 548.000, 350.000, "I");
    PlayerTextDrawLetterSize(playerid, SpotyfHp[playerid][46], 0.419, 2.899);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][46], 1);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][46], -1);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][46], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][46], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][46], 150);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][46], 1);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][46], 1);

    SpotyfHp[playerid][47] = CreatePlayerTextDraw(playerid, 553.000, 388.000, "Kamu suka musik?, Tapi bingung dimana?");
    PlayerTextDrawLetterSize(playerid, SpotyfHp[playerid][47], 0.140, 0.799);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][47], 2);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][47], -1);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][47], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][47], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][47], 150);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][47], 1);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][47], 1);

    SpotyfHp[playerid][48] = CreatePlayerTextDraw(playerid, 554.000, 398.000, "Di Spotify ajah");
    PlayerTextDrawLetterSize(playerid, SpotyfHp[playerid][48], 0.140, 0.799);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][48], 2);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][48], -1);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][48], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][48], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][48], 150);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][48], 1);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][48], 1);

    SpotyfHp[playerid][49] = CreatePlayerTextDraw(playerid, 515.000, 142.000, "12.00");
    PlayerTextDrawLetterSize(playerid, SpotyfHp[playerid][49], 0.180, 1.098);
    PlayerTextDrawTextSize(playerid, SpotyfHp[playerid][49], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, SpotyfHp[playerid][49], 2);
    PlayerTextDrawColor(playerid, SpotyfHp[playerid][49], -1);
    PlayerTextDrawSetShadow(playerid, SpotyfHp[playerid][49], 0);
    PlayerTextDrawSetOutline(playerid, SpotyfHp[playerid][49], 0);
    PlayerTextDrawBackgroundColor(playerid, SpotyfHp[playerid][49], 150);
    PlayerTextDrawFont(playerid, SpotyfHp[playerid][49], 1);
    PlayerTextDrawSetProportional(playerid, SpotyfHp[playerid][49], 1);


    //stats
    StatsPhone[playerid][0] = CreatePlayerTextDraw(playerid, 573.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][0], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][0], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][0], 16423679);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][0], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][0], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][0], 1);

    StatsPhone[playerid][1] = CreatePlayerTextDraw(playerid, 483.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][1], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][1], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][1], 16423679);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][1], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][1], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][1], 1);

    StatsPhone[playerid][2] = CreatePlayerTextDraw(playerid, 573.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][2], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][2], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][2], 16423679);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][2], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][2], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][2], 1);

    StatsPhone[playerid][3] = CreatePlayerTextDraw(playerid, 483.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][3], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][3], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][3], 16423679);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][3], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][3], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][3], 1);

    StatsPhone[playerid][4] = CreatePlayerTextDraw(playerid, 490.500, 148.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][4], 120.597, 263.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][4], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][4], 16423679);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][4], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][4], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][4], 1);

    StatsPhone[playerid][5] = CreatePlayerTextDraw(playerid, 504.500, 130.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][5], 92.597, 298.500);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][5], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][5], 16423679);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][5], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][5], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][5], 1);

    StatsPhone[playerid][6] = CreatePlayerTextDraw(playerid, 572.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][6], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][6], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][6], 255);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][6], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][6], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][6], 1);

    StatsPhone[playerid][7] = CreatePlayerTextDraw(playerid, 484.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][7], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][7], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][7], 255);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][7], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][7], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][7], 1);

    StatsPhone[playerid][8] = CreatePlayerTextDraw(playerid, 572.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][8], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][8], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][8], 255);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][8], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][8], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][8], 1);

    StatsPhone[playerid][9] = CreatePlayerTextDraw(playerid, 484.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][9], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][9], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][9], 255);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][9], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][9], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][9], 1);

    StatsPhone[playerid][10] = CreatePlayerTextDraw(playerid, 505.500, 131.179, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][10], 90.583, 295.200);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][10], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][10], 255);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][10], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][10], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][10], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][10], 1);

    StatsPhone[playerid][11] = CreatePlayerTextDraw(playerid, 491.500, 149.270, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][11], 118.694, 259.500);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][11], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][11], 255);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][11], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][11], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][11], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][11], 1);

    StatsPhone[playerid][12] = CreatePlayerTextDraw(playerid, 569.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][12], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][12], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][12], 505428735);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][12], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][12], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][12], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][12], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][12], 1);

    StatsPhone[playerid][13] = CreatePlayerTextDraw(playerid, 487.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][13], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][13], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][13], 505428735);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][13], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][13], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][13], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][13], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][13], 1);

    StatsPhone[playerid][14] = CreatePlayerTextDraw(playerid, 508.500, 135.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][14], 82.583, 287.200);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][14], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][14], 505428735);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][14], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][14], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][14], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][14], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][14], 1);

    StatsPhone[playerid][15] = CreatePlayerTextDraw(playerid, 569.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][15], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][15], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][15], 505428735);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][15], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][15], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][15], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][15], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][15], 1);

    StatsPhone[playerid][16] = CreatePlayerTextDraw(playerid, 487.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][16], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][16], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][16], 505428735);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][16], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][16], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][16], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][16], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][16], 1);

    StatsPhone[playerid][17] = CreatePlayerTextDraw(playerid, 494.500, 152.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][17], 112.800, 253.500);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][17], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][17], 505428735);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][17], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][17], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][17], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][17], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][17], 1);

    StatsPhone[playerid][18] = CreatePlayerTextDraw(playerid, 529.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][18], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][18], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][18], 255);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][18], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][18], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][18], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][18], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][18], 1);

    StatsPhone[playerid][19] = CreatePlayerTextDraw(playerid, 562.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][19], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][19], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][19], 255);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][19], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][19], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][19], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][19], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][19], 1);

    StatsPhone[playerid][20] = CreatePlayerTextDraw(playerid, 534.000, 140.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][20], 34.000, 12.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][20], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][20], 255);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][20], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][20], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][20], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][20], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][20], 1);

    StatsPhone[playerid][21] = CreatePlayerTextDraw(playerid, 562.000, 144.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][21], 3.000, 4.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][21], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][21], 1768516095);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][21], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][21], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][21], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][21], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][21], 1);

    StatsPhone[playerid][22] = CreatePlayerTextDraw(playerid, 540.000, 145.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][22], 19.000, 1.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][22], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][22], 1768516095);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][22], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][22], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][22], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][22], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][22], 1);

    StatsPhone[playerid][23] = CreatePlayerTextDraw(playerid, 584.000, 143.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][23], 14.000, 6.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][23], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][23], -1);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][23], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][23], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][23], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][23], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][23], 1);

    StatsPhone[playerid][24] = CreatePlayerTextDraw(playerid, 584.500, 144.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][24], 13.000, 4.500);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][24], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][24], -1329275137);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][24], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][24], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][24], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][24], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][24], 1);

    StatsPhone[playerid][25] = CreatePlayerTextDraw(playerid, 585.500, 145.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][25], 8.000, 2.500);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][25], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][25], -1);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][25], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][25], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][25], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][25], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][25], 1);

    StatsPhone[playerid][26] = CreatePlayerTextDraw(playerid, 579.500, 142.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][26], 0.800, 6.500);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][26], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][26], -1);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][26], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][26], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][26], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][26], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][26], 1);

    StatsPhone[playerid][27] = CreatePlayerTextDraw(playerid, 577.500, 143.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][27], 0.800, 5.500);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][27], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][27], -1);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][27], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][27], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][27], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][27], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][27], 1);

    StatsPhone[playerid][28] = CreatePlayerTextDraw(playerid, 575.489, 144.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][28], 1.000, 4.500);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][28], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][28], -1);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][28], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][28], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][28], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][28], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][28], 1);

    StatsPhone[playerid][29] = CreatePlayerTextDraw(playerid, 573.799, 146.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][29], 0.800, 2.500);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][29], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][29], -1);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][29], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][29], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][29], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][29], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][29], 1);

    StatsPhone[playerid][30] = CreatePlayerTextDraw(playerid, 506.489, 407.700, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][30], 92.000, 8.500);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][30], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][30], -2071623937);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][30], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][30], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][30], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][30], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][30], 1);
    PlayerTextDrawSetSelectable(playerid, StatsPhone[playerid][30], 1);

    StatsPhone[playerid][31] = CreatePlayerTextDraw(playerid, 525.000, 190.000, "100");
    PlayerTextDrawLetterSize(playerid, StatsPhone[playerid][31], 0.140, 0.999);
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][31], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][31], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][31], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][31], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][31], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][31], 150);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][31], 1);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][31], 1);

    StatsPhone[playerid][32] = CreatePlayerTextDraw(playerid, 525.000, 207.000, "+628131994400");
    PlayerTextDrawLetterSize(playerid, StatsPhone[playerid][32], 0.140, 0.999);
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][32], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][32], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][32], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][32], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][32], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][32], 150);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][32], 1);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][32], 1);

    StatsPhone[playerid][33] = CreatePlayerTextDraw(playerid, 525.000, 226.000, "$1.000.000");
    PlayerTextDrawLetterSize(playerid, StatsPhone[playerid][33], 0.140, 0.999);
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][33], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][33], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][33], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][33], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][33], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][33], 150);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][33], 1);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][33], 1);

    StatsPhone[playerid][34] = CreatePlayerTextDraw(playerid, 525.000, 246.000, "$1.000.000");
    PlayerTextDrawLetterSize(playerid, StatsPhone[playerid][34], 0.140, 0.999);
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][34], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][34], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][34], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][34], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][34], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][34], 150);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][34], 1);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][34], 1);

    StatsPhone[playerid][35] = CreatePlayerTextDraw(playerid, 525.000, 266.000, "6787 - 1122 - 3344 - 8922");
    PlayerTextDrawLetterSize(playerid, StatsPhone[playerid][35], 0.140, 0.999);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][35], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][35], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][35], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][35], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][35], 150);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][35], 1);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][35], 1);

    StatsPhone[playerid][36] = CreatePlayerTextDraw(playerid, 551.000, 285.000, "Jobs");
    PlayerTextDrawLetterSize(playerid, StatsPhone[playerid][36], 0.140, 1.199);
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][36], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][36], 2);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][36], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][36], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][36], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][36], 150);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][36], 1);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][36], 1);

    StatsPhone[playerid][37] = CreatePlayerTextDraw(playerid, 525.000, 306.000, "Freelane");
    PlayerTextDrawLetterSize(playerid, StatsPhone[playerid][37], 0.140, 0.999);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][37], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][37], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][37], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][37], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][37], 150);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][37], 1);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][37], 1);

    StatsPhone[playerid][38] = CreatePlayerTextDraw(playerid, 525.000, 326.000, "Freelane");
    PlayerTextDrawLetterSize(playerid, StatsPhone[playerid][38], 0.140, 0.999);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][38], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][38], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][38], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][38], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][38], 150);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][38], 1);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][38], 1);

    StatsPhone[playerid][39] = CreatePlayerTextDraw(playerid, 551.000, 345.000, "PayCheck");
    PlayerTextDrawLetterSize(playerid, StatsPhone[playerid][39], 0.140, 1.199);
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][39], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][39], 2);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][39], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][39], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][39], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][39], 150);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][39], 1);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][39], 1);

    StatsPhone[playerid][40] = CreatePlayerTextDraw(playerid, 525.000, 364.000, "$0");
    PlayerTextDrawLetterSize(playerid, StatsPhone[playerid][40], 0.140, 0.999);
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][40], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][40], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][40], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][40], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][40], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][40], 150);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][40], 1);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][40], 1);

    StatsPhone[playerid][41] = CreatePlayerTextDraw(playerid, 506.000, 188.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][41], 5.000, 7.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][41], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][41], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][41], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][41], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][41], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][41], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][41], 1);

    StatsPhone[playerid][42] = CreatePlayerTextDraw(playerid, 506.000, 199.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][42], 6.000, 2.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][42], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][42], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][42], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][42], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][42], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][42], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][42], 1);

    StatsPhone[playerid][43] = CreatePlayerTextDraw(playerid, 505.000, 195.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][43], 8.000, 7.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][43], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][43], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][43], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][43], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][43], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][43], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][43], 1);

    StatsPhone[playerid][44] = CreatePlayerTextDraw(playerid, 509.000, 203.000, "C");
    PlayerTextDrawLetterSize(playerid, StatsPhone[playerid][44], 0.180, 1.699);
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][44], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][44], 2);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][44], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][44], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][44], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][44], 150);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][44], 1);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][44], 1);

    StatsPhone[playerid][45] = CreatePlayerTextDraw(playerid, 508.000, 203.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][45], 5.000, 7.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][45], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][45], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][45], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][45], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][45], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][45], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][45], 1);

    StatsPhone[playerid][46] = CreatePlayerTextDraw(playerid, 509.000, 212.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][46], 5.000, 7.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][46], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][46], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][46], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][46], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][46], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][46], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][46], 1);

    StatsPhone[playerid][47] = CreatePlayerTextDraw(playerid, 506.000, 224.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][47], 10.000, 12.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][47], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][47], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][47], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][47], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][47], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][47], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][47], 1);

    StatsPhone[playerid][48] = CreatePlayerTextDraw(playerid, 511.000, 224.000, "$");
    PlayerTextDrawLetterSize(playerid, StatsPhone[playerid][48], 0.140, 1.199);
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][48], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][48], 2);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][48], 505428735);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][48], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][48], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][48], 150);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][48], 1);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][48], 1);

    StatsPhone[playerid][49] = CreatePlayerTextDraw(playerid, 506.000, 247.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][49], 13.000, 9.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][49], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][49], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][49], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][49], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][49], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][49], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][49], 1);

    StatsPhone[playerid][50] = CreatePlayerTextDraw(playerid, 512.000, 246.000, "$");
    PlayerTextDrawLetterSize(playerid, StatsPhone[playerid][50], 0.140, 1.199);
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][50], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][50], 2);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][50], 505428735);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][50], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][50], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][50], 150);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][50], 1);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][50], 1);

    StatsPhone[playerid][51] = CreatePlayerTextDraw(playerid, 518.000, 246.000, "=");
    PlayerTextDrawLetterSize(playerid, StatsPhone[playerid][51], 0.140, 1.199);
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][51], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][51], 2);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][51], 505428735);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][51], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][51], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][51], 150);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][51], 1);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][51], 1);

    StatsPhone[playerid][52] = CreatePlayerTextDraw(playerid, 551.000, 170.000, "Information");
    PlayerTextDrawLetterSize(playerid, StatsPhone[playerid][52], 0.140, 1.199);
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][52], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][52], 2);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][52], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][52], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][52], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][52], 150);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][52], 1);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][52], 1);

    StatsPhone[playerid][53] = CreatePlayerTextDraw(playerid, 507.000, 246.000, "=");
    PlayerTextDrawLetterSize(playerid, StatsPhone[playerid][53], 0.140, 1.199);
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][53], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][53], 2);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][53], 505428735);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][53], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][53], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][53], 150);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][53], 1);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][53], 1);

    StatsPhone[playerid][54] = CreatePlayerTextDraw(playerid, 507.000, 274.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][54], 11.000, 2.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][54], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][54], -421070081);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][54], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][54], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][54], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][54], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][54], 1);

    StatsPhone[playerid][55] = CreatePlayerTextDraw(playerid, 508.000, 275.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][55], 9.000, -7.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][55], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][55], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][55], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][55], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][55], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][55], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][55], 1);

    StatsPhone[playerid][56] = CreatePlayerTextDraw(playerid, 509.000, 274.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][56], 1.000, -4.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][56], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][56], 505428735);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][56], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][56], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][56], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][56], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][56], 1);

    StatsPhone[playerid][57] = CreatePlayerTextDraw(playerid, 511.000, 274.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][57], 1.000, -4.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][57], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][57], 505428735);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][57], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][57], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][57], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][57], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][57], 1);

    StatsPhone[playerid][58] = CreatePlayerTextDraw(playerid, 513.000, 274.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][58], 1.000, -4.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][58], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][58], 505428735);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][58], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][58], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][58], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][58], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][58], 1);

    StatsPhone[playerid][59] = CreatePlayerTextDraw(playerid, 515.000, 274.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][59], 1.000, -4.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][59], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][59], 505428735);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][59], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][59], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][59], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][59], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][59], 1);

    StatsPhone[playerid][60] = CreatePlayerTextDraw(playerid, 512.000, 269.000, "V");
    PlayerTextDrawLetterSize(playerid, StatsPhone[playerid][60], 0.329, -0.700);
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][60], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][60], 2);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][60], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][60], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][60], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][60], 150);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][60], 1);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][60], 1);

    StatsPhone[playerid][61] = CreatePlayerTextDraw(playerid, 509.000, 308.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][61], 11.000, 6.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][61], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][61], -421070081);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][61], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][61], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][61], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][61], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][61], 1);

    StatsPhone[playerid][62] = CreatePlayerTextDraw(playerid, 515.000, 310.000, "U");
    PlayerTextDrawLetterSize(playerid, StatsPhone[playerid][62], 0.260, -0.700);
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][62], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][62], 2);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][62], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][62], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][62], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][62], 150);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][62], 1);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][62], 1);

    StatsPhone[playerid][63] = CreatePlayerTextDraw(playerid, 509.000, 328.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][63], 11.000, 6.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][63], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][63], -421070081);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][63], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][63], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][63], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][63], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][63], 1);

    StatsPhone[playerid][64] = CreatePlayerTextDraw(playerid, 515.000, 330.000, "U");
    PlayerTextDrawLetterSize(playerid, StatsPhone[playerid][64], 0.260, -0.700);
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][64], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][64], 2);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][64], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][64], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][64], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][64], 150);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][64], 1);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][64], 1);

    StatsPhone[playerid][65] = CreatePlayerTextDraw(playerid, 510.000, 361.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][65], 12.000, 15.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][65], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][65], -976958209);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][65], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][65], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][65], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][65], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][65], 1);

    StatsPhone[playerid][66] = CreatePlayerTextDraw(playerid, 516.000, 369.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][66], 1.000, -4.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][66], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][66], 505428735);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][66], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][66], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][66], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][66], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][66], 1);

    StatsPhone[playerid][67] = CreatePlayerTextDraw(playerid, 515.000, 142.000, "12.00");
    PlayerTextDrawLetterSize(playerid, StatsPhone[playerid][67], 0.180, 1.098);
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][67], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][67], 2);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][67], -1);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][67], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][67], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][67], 150);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][67], 1);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][67], 1);

    StatsPhone[playerid][68] = CreatePlayerTextDraw(playerid, 516.000, 369.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, StatsPhone[playerid][68], 3.000, -1.000);
    PlayerTextDrawAlignment(playerid, StatsPhone[playerid][68], 1);
    PlayerTextDrawColor(playerid, StatsPhone[playerid][68], 505428735);
    PlayerTextDrawSetShadow(playerid, StatsPhone[playerid][68], 0);
    PlayerTextDrawSetOutline(playerid, StatsPhone[playerid][68], 0);
    PlayerTextDrawBackgroundColor(playerid, StatsPhone[playerid][68], 255);
    PlayerTextDrawFont(playerid, StatsPhone[playerid][68], 4);
    PlayerTextDrawSetProportional(playerid, StatsPhone[playerid][68], 1);    

    //HP DAY
    PHONRBAR[playerid][0] = CreatePlayerTextDraw(playerid, 573.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][0], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][0], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][0], 16423679);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][0], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][0], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][0], 1);

    PHONRBAR[playerid][1] = CreatePlayerTextDraw(playerid, 483.000, 121.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][1], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][1], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][1], 16423679);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][1], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][1], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][1], 1);

    PHONRBAR[playerid][2] = CreatePlayerTextDraw(playerid, 573.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][2], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][2], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][2], 16423679);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][2], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][2], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][2], 1);

    PHONRBAR[playerid][3] = CreatePlayerTextDraw(playerid, 483.000, 382.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][3], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][3], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][3], 16423679);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][3], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][3], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][3], 1);

    PHONRBAR[playerid][4] = CreatePlayerTextDraw(playerid, 490.500, 148.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][4], 120.597, 263.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][4], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][4], 16423679);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][4], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][4], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][4], 1);

    PHONRBAR[playerid][5] = CreatePlayerTextDraw(playerid, 504.500, 130.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][5], 92.597, 298.500);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][5], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][5], 16423679);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][5], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][5], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][5], 1);

    PHONRBAR[playerid][6] = CreatePlayerTextDraw(playerid, 572.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][6], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][6], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][6], 255);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][6], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][6], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][6], 1);

    PHONRBAR[playerid][7] = CreatePlayerTextDraw(playerid, 484.000, 122.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][7], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][7], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][7], 255);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][7], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][7], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][7], 1);

    PHONRBAR[playerid][8] = CreatePlayerTextDraw(playerid, 572.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][8], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][8], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][8], 255);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][8], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][8], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][8], 1);

    PHONRBAR[playerid][9] = CreatePlayerTextDraw(playerid, 484.000, 380.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][9], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][9], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][9], 255);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][9], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][9], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][9], 1);

    PHONRBAR[playerid][10] = CreatePlayerTextDraw(playerid, 505.500, 131.179, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][10], 90.584, 295.200);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][10], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][10], 255);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][10], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][10], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][10], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][10], 1);

    PHONRBAR[playerid][11] = CreatePlayerTextDraw(playerid, 491.500, 149.270, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][11], 118.694, 259.500);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][11], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][11], 255);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][11], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][11], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][11], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][11], 1);

    PHONRBAR[playerid][12] = CreatePlayerTextDraw(playerid, 569.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][12], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][12], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][12], 12582911);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][12], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][12], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][12], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][12], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][12], 1);

    PHONRBAR[playerid][13] = CreatePlayerTextDraw(playerid, 487.000, 126.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][13], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][13], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][13], 12582911);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][13], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][13], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][13], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][13], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][13], 1);

    PHONRBAR[playerid][14] = CreatePlayerTextDraw(playerid, 508.500, 135.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][14], 82.584, 287.200);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][14], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][14], 12582911);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][14], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][14], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][14], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][14], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][14], 1);

    PHONRBAR[playerid][15] = CreatePlayerTextDraw(playerid, 569.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][15], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][15], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][15], 12582911);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][15], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][15], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][15], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][15], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][15], 1);

    PHONRBAR[playerid][16] = CreatePlayerTextDraw(playerid, 487.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][16], 46.000, 56.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][16], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][16], 12582911);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][16], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][16], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][16], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][16], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][16], 1);

    PHONRBAR[playerid][17] = CreatePlayerTextDraw(playerid, 494.500, 152.289, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][17], 112.800, 253.500);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][17], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][17], 12582911);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][17], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][17], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][17], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][17], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][17], 1);

    PHONRBAR[playerid][18] = CreatePlayerTextDraw(playerid, 529.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][18], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][18], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][18], 255);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][18], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][18], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][18], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][18], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][18], 1);

    PHONRBAR[playerid][19] = CreatePlayerTextDraw(playerid, 562.000, 138.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][19], 10.000, 17.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][19], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][19], 255);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][19], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][19], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][19], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][19], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][19], 1);

    PHONRBAR[playerid][20] = CreatePlayerTextDraw(playerid, 534.000, 140.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][20], 34.000, 12.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][20], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][20], 255);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][20], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][20], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][20], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][20], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][20], 1);

    PHONRBAR[playerid][21] = CreatePlayerTextDraw(playerid, 562.000, 144.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][21], 3.000, 4.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][21], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][21], 1768516095);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][21], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][21], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][21], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][21], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][21], 1);

    PHONRBAR[playerid][22] = CreatePlayerTextDraw(playerid, 540.000, 145.500, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][22], 19.000, 1.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][22], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][22], 1768516095);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][22], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][22], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][22], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][22], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][22], 1);

    PHONRBAR[playerid][23] = CreatePlayerTextDraw(playerid, 584.000, 143.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][23], 14.000, 6.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][23], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][23], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][23], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][23], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][23], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][23], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][23], 1);

    PHONRBAR[playerid][24] = CreatePlayerTextDraw(playerid, 584.500, 144.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][24], 13.000, 4.500);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][24], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][24], -1329275137);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][24], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][24], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][24], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][24], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][24], 1);

    PHONRBAR[playerid][25] = CreatePlayerTextDraw(playerid, 585.500, 145.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][25], 8.000, 2.500);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][25], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][25], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][25], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][25], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][25], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][25], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][25], 1);

    PHONRBAR[playerid][26] = CreatePlayerTextDraw(playerid, 579.500, 142.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][26], 0.800, 6.500);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][26], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][26], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][26], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][26], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][26], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][26], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][26], 1);

    PHONRBAR[playerid][27] = CreatePlayerTextDraw(playerid, 577.500, 143.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][27], 0.800, 5.500);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][27], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][27], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][27], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][27], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][27], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][27], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][27], 1);

    PHONRBAR[playerid][28] = CreatePlayerTextDraw(playerid, 575.489, 144.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][28], 1.000, 4.500);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][28], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][28], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][28], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][28], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][28], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][28], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][28], 1);

    PHONRBAR[playerid][29] = CreatePlayerTextDraw(playerid, 573.799, 146.699, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][29], 0.800, 2.500);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][29], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][29], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][29], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][29], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][29], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][29], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][29], 1);

    PHONRBAR[playerid][30] = CreatePlayerTextDraw(playerid, 506.489, 407.700, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][30], 92.000, 8.500);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][30], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][30], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][30], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][30], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][30], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][30], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][30], 1);
    PlayerTextDrawSetSelectable(playerid, PHONRBAR[playerid][30], 1);

    PHONRBAR[playerid][31] = CreatePlayerTextDraw(playerid, 536.000, 396.000, "STATS");
    PlayerTextDrawLetterSize(playerid, PHONRBAR[playerid][31], 0.150, 0.699);
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][31], -4.000, 0.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][31], 2);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][31], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][31], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][31], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][31], 150);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][31], 1);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][31], 1);

    PHONRBAR[playerid][32] = CreatePlayerTextDraw(playerid, 570.000, 396.000, "CAMERA");
    PlayerTextDrawLetterSize(playerid, PHONRBAR[playerid][32], 0.150, 0.699);
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][32], -4.000, 0.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][32], 2);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][32], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][32], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][32], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][32], 150);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][32], 1);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][32], 1);

    PHONRBAR[playerid][33] = CreatePlayerTextDraw(playerid, 518.000, 208.000, "MAPS");
    PlayerTextDrawLetterSize(playerid, PHONRBAR[playerid][33], 0.150, 0.699);
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][33], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][33], 2);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][33], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][33], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][33], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][33], 150);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][33], 1);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][33], 1);

    PHONRBAR[playerid][34] = CreatePlayerTextDraw(playerid, 552.000, 208.000, "KONTAK");
    PlayerTextDrawLetterSize(playerid, PHONRBAR[playerid][34], 0.150, 0.699);
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][34], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][34], 2);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][34], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][34], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][34], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][34], 150);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][34], 1);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][34], 1);

    PHONRBAR[playerid][35] = CreatePlayerTextDraw(playerid, 585.000, 208.000, "AIRDROP");
    PlayerTextDrawLetterSize(playerid, PHONRBAR[playerid][35], 0.150, 0.699);
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][35], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][35], 2);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][35], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][35], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][35], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][35], 150);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][35], 1);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][35], 1);

    PHONRBAR[playerid][36] = CreatePlayerTextDraw(playerid, 518.000, 264.000, "X");
    PlayerTextDrawLetterSize(playerid, PHONRBAR[playerid][36], 0.150, 0.699);
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][36], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][36], 2);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][36], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][36], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][36], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][36], 150);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][36], 1);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][36], 1);

    PHONRBAR[playerid][37] = CreatePlayerTextDraw(playerid, 552.000, 264.000, "PUBLIC SERVICE");
    PlayerTextDrawLetterSize(playerid, PHONRBAR[playerid][37], 0.150, 0.699);
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][37], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][37], 2);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][37], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][37], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][37], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][37], 150);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][37], 1);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][37], 1);

    PHONRBAR[playerid][38] = CreatePlayerTextDraw(playerid, 585.000, 264.000, "MI-CHAT");
    PlayerTextDrawLetterSize(playerid, PHONRBAR[playerid][38], 0.150, 0.699);
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][38], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][38], 2);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][38], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][38], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][38], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][38], 150);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][38], 1);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][38], 1);

    PHONRBAR[playerid][39] = CreatePlayerTextDraw(playerid, 506.500, 179.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][39], 23.000, 27.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][39], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][39], 674187519);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][39], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][39], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][39], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][39], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][39], 1);
    PlayerTextDrawSetSelectable(playerid, PHONRBAR[playerid][39], 1);

    PHONRBAR[playerid][40] = CreatePlayerTextDraw(playerid, 540.500, 179.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][40], 23.000, 27.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][40], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][40], 674187519);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][40], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][40], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][40], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][40], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][40], 1);
    PlayerTextDrawSetSelectable(playerid, PHONRBAR[playerid][40], 1);

    PHONRBAR[playerid][41] = CreatePlayerTextDraw(playerid, 572.500, 179.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][41], 23.000, 27.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][41], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][41], 674187519);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][41], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][41], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][41], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][41], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][41], 1);
    PlayerTextDrawSetSelectable(playerid, PHONRBAR[playerid][41], 1);

    PHONRBAR[playerid][42] = CreatePlayerTextDraw(playerid, 506.500, 234.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][42], 23.000, 27.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][42], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][42], 674187519);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][42], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][42], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][42], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][42], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][42], 1);
    PlayerTextDrawSetSelectable(playerid, PHONRBAR[playerid][42], 1);

    PHONRBAR[playerid][43] = CreatePlayerTextDraw(playerid, 539.500, 234.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][43], 23.000, 27.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][43], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][43], 674187519);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][43], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][43], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][43], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][43], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][43], 1);
    PlayerTextDrawSetSelectable(playerid, PHONRBAR[playerid][43], 1);

    PHONRBAR[playerid][44] = CreatePlayerTextDraw(playerid, 572.500, 234.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][44], 23.000, 27.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][44], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][44], 674187519);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][44], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][44], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][44], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][44], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][44], 1);
    PlayerTextDrawSetSelectable(playerid, PHONRBAR[playerid][44], 1);

    PHONRBAR[playerid][45] = CreatePlayerTextDraw(playerid, 506.500, 291.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][45], 23.000, 27.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][45], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][45], 674187519);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][45], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][45], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][45], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][45], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][45], 1);
    PlayerTextDrawSetSelectable(playerid, PHONRBAR[playerid][45], 1);

    PHONRBAR[playerid][46] = CreatePlayerTextDraw(playerid, 540.500, 291.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][46], 23.000, 27.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][46], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][46], 674187519);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][46], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][46], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][46], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][46], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][46], 1);
    PlayerTextDrawSetSelectable(playerid, PHONRBAR[playerid][46], 1);

    PHONRBAR[playerid][47] = CreatePlayerTextDraw(playerid, 573.500, 291.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][47], 23.000, 27.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][47], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][47], 674187519);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][47], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][47], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][47], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][47], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][47], 1);
    PlayerTextDrawSetSelectable(playerid, PHONRBAR[playerid][47], 1);

    PHONRBAR[playerid][48] = CreatePlayerTextDraw(playerid, 524.500, 366.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][48], 23.000, 27.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][48], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][48], 674187519);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][48], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][48], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][48], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][48], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][48], 1);
    PlayerTextDrawSetSelectable(playerid, PHONRBAR[playerid][48], 1);

    PHONRBAR[playerid][49] = CreatePlayerTextDraw(playerid, 558.500, 366.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][49], 23.000, 27.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][49], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][49], 674187519);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][49], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][49], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][49], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][49], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][49], 1);
    PlayerTextDrawSetSelectable(playerid, PHONRBAR[playerid][49], 1);

    PHONRBAR[playerid][50] = CreatePlayerTextDraw(playerid, 518.000, 321.000, "MUSIC");
    PlayerTextDrawLetterSize(playerid, PHONRBAR[playerid][50], 0.150, 0.699);
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][50], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][50], 2);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][50], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][50], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][50], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][50], 150);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][50], 1);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][50], 1);

    PHONRBAR[playerid][51] = CreatePlayerTextDraw(playerid, 552.000, 321.000, "MAXIM");
    PlayerTextDrawLetterSize(playerid, PHONRBAR[playerid][51], 0.150, 0.699);
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][51], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][51], 2);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][51], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][51], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][51], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][51], 150);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][51], 1);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][51], 1);

    PHONRBAR[playerid][52] = CreatePlayerTextDraw(playerid, 585.000, 321.000, "M-BANK");
    PlayerTextDrawLetterSize(playerid, PHONRBAR[playerid][52], 0.150, 0.699);
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][52], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][52], 2);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][52], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][52], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][52], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][52], 150);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][52], 1);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][52], 1);

    PHONRBAR[playerid][53] = CreatePlayerTextDraw(playerid, 551.000, 350.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][53], 4.000, 4.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][53], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][53], -145);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][53], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][53], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][53], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][53], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][53], 1);

    PHONRBAR[playerid][54] = CreatePlayerTextDraw(playerid, 546.000, 350.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][54], 4.000, 4.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][54], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][54], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][54], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][54], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][54], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][54], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][54], 1);

    PHONRBAR[playerid][55] = CreatePlayerTextDraw(playerid, 556.000, 350.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][55], 4.000, 4.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][55], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][55], -145);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][55], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][55], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][55], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][55], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][55], 1);

    PHONRBAR[playerid][56] = CreatePlayerTextDraw(playerid, 512.000, 184.000, "HUD:radar_waypoint");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][56], 12.000, 15.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][56], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][56], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][56], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][56], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][56], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][56], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][56], 1);

    PHONRBAR[playerid][57] = CreatePlayerTextDraw(playerid, 547.000, 186.000, "HUD:radar_saveGame");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][57], 10.000, 12.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][57], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][57], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][57], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][57], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][57], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][57], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][57], 1);

    PHONRBAR[playerid][58] = CreatePlayerTextDraw(playerid, 579.000, 184.000, "HUD:radar_triadsCasino");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][58], 11.000, 15.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][58], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][58], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][58], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][58], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][58], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][58], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][58], 1);

    PHONRBAR[playerid][59] = CreatePlayerTextDraw(playerid, 514.000, 238.000, "X");
    PlayerTextDrawLetterSize(playerid, PHONRBAR[playerid][59], 0.337, 1.899);
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][59], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][59], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][59], 255);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][59], 1);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][59], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][59], -1);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][59], 1);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][59], 1);

    PHONRBAR[playerid][60] = CreatePlayerTextDraw(playerid, 545.000, 240.000, "HUD:radar_enemyAttack");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][60], 13.000, 14.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][60], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][60], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][60], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][60], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][60], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][60], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][60], 1);

    PHONRBAR[playerid][61] = CreatePlayerTextDraw(playerid, 578.000, 239.000, "LD_CHAT:goodcha");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][61], 13.000, 15.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][61], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][61], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][61], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][61], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][61], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][61], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][61], 1);

    PHONRBAR[playerid][62] = CreatePlayerTextDraw(playerid, 512.000, 298.000, "HUD:radar_dateDisco");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][62], 11.000, 13.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][62], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][62], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][62], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][62], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][62], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][62], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][62], 1);

    PHONRBAR[playerid][63] = CreatePlayerTextDraw(playerid, 546.000, 298.000, "HUD:radar_gangG");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][63], 12.000, 13.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][63], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][63], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][63], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][63], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][63], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][63], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][63], 1);

    PHONRBAR[playerid][64] = CreatePlayerTextDraw(playerid, 580.000, 298.500, "HUD:radar_cash");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][64], 11.000, 12.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][64], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][64], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][64], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][64], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][64], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][64], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][64], 1);

    PHONRBAR[playerid][65] = CreatePlayerTextDraw(playerid, 530.000, 373.000, "LD_DRV:nawtxt");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][65], 11.000, 12.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][65], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][65], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][65], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][65], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][65], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][65], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][65], 1);

    PHONRBAR[playerid][66] = CreatePlayerTextDraw(playerid, 562.500, 369.000, "HUD:radar_light");
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][66], 15.000, 19.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][66], 1);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][66], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][66], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][66], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][66], 255);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][66], 4);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][66], 1);

    PHONRBAR[playerid][67] = CreatePlayerTextDraw(playerid, 515.000, 142.000, "12.00");
    PlayerTextDrawLetterSize(playerid, PHONRBAR[playerid][67], 0.180, 1.098);
    PlayerTextDrawTextSize(playerid, PHONRBAR[playerid][67], -1.000, 0.000);
    PlayerTextDrawAlignment(playerid, PHONRBAR[playerid][67], 2);
    PlayerTextDrawColor(playerid, PHONRBAR[playerid][67], -1);
    PlayerTextDrawSetShadow(playerid, PHONRBAR[playerid][67], 0);
    PlayerTextDrawSetOutline(playerid, PHONRBAR[playerid][67], 0);
    PlayerTextDrawBackgroundColor(playerid, PHONRBAR[playerid][67], 150);
    PlayerTextDrawFont(playerid, PHONRBAR[playerid][67], 1);
    PlayerTextDrawSetProportional(playerid, PHONRBAR[playerid][67], 1);
}


