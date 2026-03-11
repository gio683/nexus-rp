#include <YSI\y_hooks>
/* var */
new PlayerText: PROGRESSBAR[MAX_PLAYERS][25];
new LoadingPlayerBar[MAX_PLAYERS];
new TimerLoading[MAX_PLAYERS];
new ProgressTimer[MAX_PLAYERS][128];
new LoadingText[MAX_PLAYERS][128];
new PlayerText3D:LoadingLabel[MAX_PLAYERS];
/* Hide TD */
HidePROGRESSDAYSAMP(playerid)
{
    if(LoadingLabel[playerid] != PlayerText3D:-1)
        DeletePlayer3DTextLabel(playerid, LoadingLabel[playerid]), LoadingLabel[playerid] = PlayerText3D:-1;

    for(new i = 0; i < 25; i++)
    {
        PlayerTextDrawHide(playerid, PROGRESSBAR[playerid][i]);
    }    
    RemovePlayerAttachedObject(playerid, 3);
    ClearAnimations(playerid);
    SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
    TogglePlayerControllable(playerid, 1);
    AccountData[playerid][pProgress] = 0;    
    return 1;
}

HidePROGRESSDAYSAMPWar(playerid)
{
    if(LoadingLabel[playerid] != PlayerText3D:-1)
        DeletePlayer3DTextLabel(playerid, LoadingLabel[playerid]), LoadingLabel[playerid] = PlayerText3D:-1;

    for(new i = 0; i < 25; i++)
    {
        PlayerTextDrawHide(playerid, PROGRESSBAR[playerid][i]);
    }       
    RemovePlayerAttachedObject(playerid, 3);
    ClearAnimations(playerid);
    SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
    AccountData[playerid][pProgress] = 0;    
    return 1;
}


stock GetProgressDots(value)
{
    new dots[64];

    if(value == 100)
        dots = "----------";
    else if(value >= 90 && value < 100)
        dots = "---------|";
    else if(value >= 80 && value < 90)
        dots = "--------||";
    else if(value >= 70 && value < 80)
        dots = "-------|||";
    else if(value >= 60 && value < 70)
        dots = "------||||";
    else if(value >= 50 && value < 60)
        dots = "-----|||||";
    else if(value >= 40 && value < 50)
        dots = "----||||||";
    else if(value >= 30 && value < 40)
        dots = "---|||||||";
    else if(value >= 20 && value < 30)
        dots = "--||||||||";
    else if(value >= 10 && value < 20)
        dots = "-|||||||||";
    else if(value >= 0 && value < 10)
        dots = "||||||||||";
 
    return dots;
}

/* Create TD */
CreateProgress(playerid)
{
    PROGRESSBAR[playerid][0] = CreatePlayerTextDraw(playerid, 377.000, 424.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][0], 101.000, 2.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][0], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][0], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][0], 255);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][0], 4);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][0], 1);

    PROGRESSBAR[playerid][1] = CreatePlayerTextDraw(playerid, 377.000, 443.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][1], 101.000, 2.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][1], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][1], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][1], 255);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][1], 4);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][1], 1);

    PROGRESSBAR[playerid][2] = CreatePlayerTextDraw(playerid, 377.000, 443.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][2], 1.000, -17.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][2], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][2], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][2], 255);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][2], 4);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][2], 1);

    PROGRESSBAR[playerid][3] = CreatePlayerTextDraw(playerid, 477.000, 443.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][3], 1.000, -17.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][3], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][3], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][3], 255);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][3], 4);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][3], 1);

    PROGRESSBAR[playerid][4] = CreatePlayerTextDraw(playerid, 378.000, 443.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][4], 99.000, -17.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][4], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][4], 877223679);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][4], 255);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][4], 4);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][4], 1);

    PROGRESSBAR[playerid][5] = CreatePlayerTextDraw(playerid, 380.000, 416.000, ">");
    PlayerTextDrawLetterSize(playerid, PROGRESSBAR[playerid][5], 0.230, 3.799);
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][5], 0.000, -5.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][5], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][5], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][5], 150);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][5], 1);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][5], 1);

    PROGRESSBAR[playerid][6] = CreatePlayerTextDraw(playerid, 386.000, 416.000, ">");
    PlayerTextDrawLetterSize(playerid, PROGRESSBAR[playerid][6], 0.230, 3.799);
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][6], 0.000, -5.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][6], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][6], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][6], 150);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][6], 1);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][6], 1);

    PROGRESSBAR[playerid][7] = CreatePlayerTextDraw(playerid, 391.000, 416.000, ">");
    PlayerTextDrawLetterSize(playerid, PROGRESSBAR[playerid][7], 0.230, 3.799);
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][7], 0.000, -5.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][7], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][7], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][7], 150);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][7], 1);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][7], 1);

    PROGRESSBAR[playerid][8] = CreatePlayerTextDraw(playerid, 396.000, 416.000, ">");
    PlayerTextDrawLetterSize(playerid, PROGRESSBAR[playerid][8], 0.230, 3.799);
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][8], 0.000, -5.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][8], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][8], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][8], 150);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][8], 1);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][8], 1);

    PROGRESSBAR[playerid][9] = CreatePlayerTextDraw(playerid, 401.000, 416.000, ">");
    PlayerTextDrawLetterSize(playerid, PROGRESSBAR[playerid][9], 0.230, 3.799);
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][9], 0.000, -5.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][9], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][9], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][9], 150);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][9], 1);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][9], 1);

    PROGRESSBAR[playerid][10] = CreatePlayerTextDraw(playerid, 406.000, 416.000, ">");
    PlayerTextDrawLetterSize(playerid, PROGRESSBAR[playerid][10], 0.230, 3.799);
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][10], 0.000, -5.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][10], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][10], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][10], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][10], 150);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][10], 1);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][10], 1);

    PROGRESSBAR[playerid][11] = CreatePlayerTextDraw(playerid, 411.000, 416.000, ">");
    PlayerTextDrawLetterSize(playerid, PROGRESSBAR[playerid][11], 0.230, 3.799);
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][11], 0.000, -5.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][11], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][11], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][11], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][11], 150);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][11], 1);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][11], 1);

    PROGRESSBAR[playerid][12] = CreatePlayerTextDraw(playerid, 415.000, 416.000, ">");
    PlayerTextDrawLetterSize(playerid, PROGRESSBAR[playerid][12], 0.230, 3.799);
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][12], 0.000, -5.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][12], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][12], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][12], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][12], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][12], 150);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][12], 1);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][12], 1);

    PROGRESSBAR[playerid][13] = CreatePlayerTextDraw(playerid, 420.000, 416.000, ">");
    PlayerTextDrawLetterSize(playerid, PROGRESSBAR[playerid][13], 0.230, 3.799);
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][13], 0.000, -5.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][13], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][13], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][13], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][13], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][13], 150);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][13], 1);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][13], 1);

    PROGRESSBAR[playerid][14] = CreatePlayerTextDraw(playerid, 425.000, 416.000, ">");
    PlayerTextDrawLetterSize(playerid, PROGRESSBAR[playerid][14], 0.230, 3.799);
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][14], 0.000, -5.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][14], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][14], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][14], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][14], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][14], 150);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][14], 1);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][14], 1);

    PROGRESSBAR[playerid][15] = CreatePlayerTextDraw(playerid, 430.000, 416.000, ">");
    PlayerTextDrawLetterSize(playerid, PROGRESSBAR[playerid][15], 0.230, 3.799);
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][15], 0.000, -5.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][15], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][15], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][15], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][15], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][15], 150);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][15], 1);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][15], 1);

    PROGRESSBAR[playerid][16] = CreatePlayerTextDraw(playerid, 436.000, 416.000, ">");
    PlayerTextDrawLetterSize(playerid, PROGRESSBAR[playerid][16], 0.230, 3.799);
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][16], 0.000, -5.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][16], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][16], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][16], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][16], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][16], 150);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][16], 1);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][16], 1);

    PROGRESSBAR[playerid][17] = CreatePlayerTextDraw(playerid, 442.000, 416.000, ">");
    PlayerTextDrawLetterSize(playerid, PROGRESSBAR[playerid][17], 0.230, 3.799);
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][17], 0.000, -5.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][17], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][17], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][17], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][17], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][17], 150);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][17], 1);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][17], 1);

    PROGRESSBAR[playerid][18] = CreatePlayerTextDraw(playerid, 447.000, 416.000, ">");
    PlayerTextDrawLetterSize(playerid, PROGRESSBAR[playerid][18], 0.230, 3.799);
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][18], 0.000, -5.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][18], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][18], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][18], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][18], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][18], 150);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][18], 1);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][18], 1);

    PROGRESSBAR[playerid][19] = CreatePlayerTextDraw(playerid, 453.000, 416.000, ">");
    PlayerTextDrawLetterSize(playerid, PROGRESSBAR[playerid][19], 0.230, 3.799);
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][19], 0.000, -5.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][19], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][19], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][19], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][19], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][19], 150);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][19], 1);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][19], 1);

    PROGRESSBAR[playerid][20] = CreatePlayerTextDraw(playerid, 458.000, 416.000, ">");
    PlayerTextDrawLetterSize(playerid, PROGRESSBAR[playerid][20], 0.230, 3.799);
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][20], 0.000, -5.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][20], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][20], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][20], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][20], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][20], 150);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][20], 1);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][20], 1);

    PROGRESSBAR[playerid][21] = CreatePlayerTextDraw(playerid, 463.000, 416.000, ">");
    PlayerTextDrawLetterSize(playerid, PROGRESSBAR[playerid][21], 0.230, 3.799);
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][21], 0.000, -5.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][21], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][21], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][21], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][21], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][21], 150);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][21], 1);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][21], 1);

    PROGRESSBAR[playerid][22] = CreatePlayerTextDraw(playerid, 469.000, 416.000, ">");
    PlayerTextDrawLetterSize(playerid, PROGRESSBAR[playerid][22], 0.230, 3.799);
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][22], 0.000, -5.000);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][22], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][22], 488713140);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][22], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][22], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][22], 150);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][22], 1);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][22], 1);

    PROGRESSBAR[playerid][23] = CreatePlayerTextDraw(playerid, 377.000, 415.000, "Sabar yah cayang/...");
    PlayerTextDrawLetterSize(playerid, PROGRESSBAR[playerid][23], 0.140, 0.799);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][23], 1);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][23], -1);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][23], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][23], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][23], 150);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][23], 1);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][23], 1);

    PROGRESSBAR[playerid][24] = CreatePlayerTextDraw(playerid, 477.000, 415.000, "100");
    PlayerTextDrawLetterSize(playerid, PROGRESSBAR[playerid][24], 0.140, 0.799);
    PlayerTextDrawAlignment(playerid, PROGRESSBAR[playerid][24], 3);
    PlayerTextDrawColor(playerid, PROGRESSBAR[playerid][24], -1);
    PlayerTextDrawSetShadow(playerid, PROGRESSBAR[playerid][24], 0);
    PlayerTextDrawSetOutline(playerid, PROGRESSBAR[playerid][24], 0);
    PlayerTextDrawBackgroundColor(playerid, PROGRESSBAR[playerid][24], 150);
    PlayerTextDrawFont(playerid, PROGRESSBAR[playerid][24], 1);
    PlayerTextDrawSetProportional(playerid, PROGRESSBAR[playerid][24], 1);

    return 1;
}
/* Hook OnPlayerConnect */
hook OnPlayerConnect(playerid)
{
    CreateProgress(playerid);
    return 1;
}
/* Func */
ShowProgressbar(playerid, text[] = "", Times)
{   
    if(pData[playerid][pProgress] > 0) return 1;

    format(LoadingText[playerid], 128, text);
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, Float:x, Float:y, Float:z);
    if(IsPlayerInAnyVehicle(playerid))
    {
        if(VehicleLabel[GetPlayerVehicleID(playerid)] == Text3D:INVALID_STREAMER_ID)
        {
            LoadingLabel[playerid] = CreatePlayer3DTextLabel(playerid, sprintf("%s's %s progress\n%s", ReturnName(playerid), LoadingText[playerid], GetProgressDots(0)), X11_YELLOW, Float:x, Float:y, Float:z, 1.0, -1, INVALID_VEHICLE_ID, 1);
        }
    }
    else
    {
        LoadingLabel[playerid] = CreatePlayer3DTextLabel(playerid, sprintf("%s's %s progress\n%s", ReturnName(playerid), LoadingText[playerid], GetProgressDots(0)), X11_YELLOW, Float:x, Float:y, Float:z, 1.0, -1, INVALID_VEHICLE_ID, 1);
    }

    LoadingPlayerBar[playerid] = 0;
    pData[playerid][pProgress] = 1;
    new Float:Value = LoadingPlayerBar[playerid]*99.0/100;
    new Timer = Times*1000/100;
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][4], Value,  -17.0);
    PlayerTextDrawSetString(playerid, PROGRESSBAR[playerid][23], text);
    for(new idx; idx < 25; idx++) PlayerTextDrawShow(playerid, PROGRESSBAR[playerid][idx]);
    TogglePlayerControllable(playerid, 0);
    TimerLoading[playerid] = SetTimerEx("UpdtLoading", Timer, true, "d", playerid);
    return 1;
}

ShowProgressbarWar(playerid, text[] = "", Times)
{   
    if(pData[playerid][pProgress] > 0) return 1;

    format(LoadingText[playerid], 128, text);
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, Float:x, Float:y, Float:z);
    if(IsPlayerInAnyVehicle(playerid))
    {
        if(VehicleLabel[GetPlayerVehicleID(playerid)] == Text3D:INVALID_STREAMER_ID)
        {
            LoadingLabel[playerid] = CreatePlayer3DTextLabel(playerid, sprintf("%s's %s progress\n%s", ReturnName(playerid), LoadingText[playerid], GetProgressDots(0)), X11_YELLOW, Float:x, Float:y, Float:z, 1.0, -1, INVALID_VEHICLE_ID, 1);
        }
    }
    else
    {
        LoadingLabel[playerid] = CreatePlayer3DTextLabel(playerid, sprintf("%s's %s progress\n%s", ReturnName(playerid), LoadingText[playerid], GetProgressDots(0)), X11_YELLOW, Float:x, Float:y, Float:z, 1.0, -1, INVALID_VEHICLE_ID, 1);
    }

    LoadingPlayerBar[playerid] = 0;
    pData[playerid][pProgress] = 1;
    new Float:Value = LoadingPlayerBar[playerid]*99.0/100;
    new Timer = Times*1000/100;
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][4], Value,  -17.0);
    PlayerTextDrawSetString(playerid, PROGRESSBAR[playerid][23], text);
    for(new idx; idx < 25; idx++) PlayerTextDrawShow(playerid, PROGRESSBAR[playerid][idx]);
    TimerLoading[playerid] = SetTimerEx("UpdtLoadingWar", Timer, true, "d", playerid);
    SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
    TogglePlayerControllable(playerid, 1);
    return 1;
}

stock UpdateLoading(playerid)
{
    if(LoadingLabel[playerid] != PlayerText3D:-1) UpdatePlayer3DTextLabelText(playerid, LoadingLabel[playerid], X11_YELLOW, sprintf("%s's %s progress\n%s", ReturnName(playerid), LoadingText[playerid], GetProgressDots(LoadingPlayerBar[playerid])));

    new str[100];   
    format(str, sizeof(str), "%d", LoadingPlayerBar[playerid]);
    PlayerTextDrawSetString(playerid, PROGRESSBAR[playerid][24], str);
    // PlayerTextDrawShow(playerid, PROGRESSBAR[playerid][24]);

    new Float:Value = LoadingPlayerBar[playerid]*99.0/100;
    PlayerTextDrawTextSize(playerid, PROGRESSBAR[playerid][4], Value,  -17.0);
    PlayerTextDrawShow(playerid, PROGRESSBAR[playerid][4]);
    return 1;
}

forward UpdtLoading(playerid);
public UpdtLoading(playerid)
{
    if(LoadingLabel[playerid] != PlayerText3D:-1) UpdatePlayer3DTextLabelText(playerid, LoadingLabel[playerid], X11_YELLOW, sprintf("%s's %s progress\n%s", ReturnName(playerid), LoadingText[playerid], GetProgressDots(LoadingPlayerBar[playerid])));
    LoadingPlayerBar[playerid] += 1;
    UpdateLoading(playerid);
    if(LoadingPlayerBar[playerid] >= 100)
    {
        KillTimer(TimerLoading[playerid]);
        LoadingPlayerBar[playerid] = 0;
        pData[playerid][pProgress] = 0;
        HidePROGRESSDAYSAMP(playerid);
        SetTimerEx(ProgressTimer[playerid], 500, false, "d", playerid);
        TogglePlayerControllable(playerid, 1);
    }
    return 1;
}

forward UpdtLoadingWar(playerid);
public UpdtLoadingWar(playerid)
{
    if(LoadingLabel[playerid] != PlayerText3D:-1) UpdatePlayer3DTextLabelText(playerid, LoadingLabel[playerid], X11_YELLOW, sprintf("%s's %s progress\n%s", ReturnName(playerid), LoadingText[playerid], GetProgressDots(LoadingPlayerBar[playerid])));
    LoadingPlayerBar[playerid] += 1;
    UpdateLoading(playerid);
    if(LoadingPlayerBar[playerid] >= 100)
    {
        KillTimer(TimerLoading[playerid]);
        LoadingPlayerBar[playerid] = 0;
        pData[playerid][pProgress] = 0;
        HidePROGRESSDAYSAMPWar(playerid);
        SetTimerEx(ProgressTimer[playerid], 500, false, "d", playerid);
    }
    return 1;
}