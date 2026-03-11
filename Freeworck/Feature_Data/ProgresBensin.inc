#include <YSI\y_hooks>
/* var */
new PlayerText: BensinTd[MAX_PLAYERS][12];
new LoadingPlayerBensin[MAX_PLAYERS];
new TimerLoadingBensin[MAX_PLAYERS];
new ProgressTimerBensin[MAX_PLAYERS][128];
/* Hide TD */
HideProgresBensin(playerid)
{
    for(new i = 0; i < 12; i++)
    {
        PlayerTextDrawHide(playerid, BensinTd[playerid][i]);
    }    
    TogglePlayerControllable(playerid, 1);
    AccountData[playerid][pProgress] = 0; 
    ShowHbeAll(playerid);   
    return 1;
}

/* Create TD */
CreateProgressBensin(playerid)
{
    BensinTd[playerid][0] = CreatePlayerTextDraw(playerid, 616.000, 315.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, BensinTd[playerid][0], 13.000, -118.000);
    PlayerTextDrawAlignment(playerid, BensinTd[playerid][0], 1);
    PlayerTextDrawColor(playerid, BensinTd[playerid][0], 281255345);
    PlayerTextDrawSetShadow(playerid, BensinTd[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, BensinTd[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, BensinTd[playerid][0], 255);
    PlayerTextDrawFont(playerid, BensinTd[playerid][0], 4);
    PlayerTextDrawSetProportional(playerid, BensinTd[playerid][0], 1);

    BensinTd[playerid][1] = CreatePlayerTextDraw(playerid, 615.000, 315.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, BensinTd[playerid][1], 1.000, -118.000);
    PlayerTextDrawAlignment(playerid, BensinTd[playerid][1], 1);
    PlayerTextDrawColor(playerid, BensinTd[playerid][1], 1687547391);
    PlayerTextDrawSetShadow(playerid, BensinTd[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, BensinTd[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, BensinTd[playerid][1], 255);
    PlayerTextDrawFont(playerid, BensinTd[playerid][1], 4);
    PlayerTextDrawSetProportional(playerid, BensinTd[playerid][1], 1);

    BensinTd[playerid][2] = CreatePlayerTextDraw(playerid, 628.000, 315.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, BensinTd[playerid][2], 1.000, -118.000);
    PlayerTextDrawAlignment(playerid, BensinTd[playerid][2], 1);
    PlayerTextDrawColor(playerid, BensinTd[playerid][2], 1687547391);
    PlayerTextDrawSetShadow(playerid, BensinTd[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, BensinTd[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, BensinTd[playerid][2], 255);
    PlayerTextDrawFont(playerid, BensinTd[playerid][2], 4);
    PlayerTextDrawSetProportional(playerid, BensinTd[playerid][2], 1);

    BensinTd[playerid][3] = CreatePlayerTextDraw(playerid, 616.000, 315.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, BensinTd[playerid][3], 13.000, -1.000);
    PlayerTextDrawAlignment(playerid, BensinTd[playerid][3], 1);
    PlayerTextDrawColor(playerid, BensinTd[playerid][3], 1687547391);
    PlayerTextDrawSetShadow(playerid, BensinTd[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, BensinTd[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, BensinTd[playerid][3], 255);
    PlayerTextDrawFont(playerid, BensinTd[playerid][3], 4);
    PlayerTextDrawSetProportional(playerid, BensinTd[playerid][3], 1);

    BensinTd[playerid][4] = CreatePlayerTextDraw(playerid, 616.000, 198.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, BensinTd[playerid][4], 13.000, -1.000);
    PlayerTextDrawAlignment(playerid, BensinTd[playerid][4], 1);
    PlayerTextDrawColor(playerid, BensinTd[playerid][4], 1687547391);
    PlayerTextDrawSetShadow(playerid, BensinTd[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, BensinTd[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, BensinTd[playerid][4], 255);
    PlayerTextDrawFont(playerid, BensinTd[playerid][4], 4);
    PlayerTextDrawSetProportional(playerid, BensinTd[playerid][4], 1);

    BensinTd[playerid][5] = CreatePlayerTextDraw(playerid, 622.000, 313.000, "V");
    PlayerTextDrawLetterSize(playerid, BensinTd[playerid][5], 0.518, -1.700);
    PlayerTextDrawAlignment(playerid, BensinTd[playerid][5], 2);
    PlayerTextDrawColor(playerid, BensinTd[playerid][5], 1687547391);
    PlayerTextDrawSetShadow(playerid, BensinTd[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, BensinTd[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, BensinTd[playerid][5], 150);
    PlayerTextDrawFont(playerid, BensinTd[playerid][5], 1);
    PlayerTextDrawSetProportional(playerid, BensinTd[playerid][5], 1);

    BensinTd[playerid][6] = CreatePlayerTextDraw(playerid, 622.000, 297.000, "V");
    PlayerTextDrawLetterSize(playerid, BensinTd[playerid][6], 0.518, -1.700);
    PlayerTextDrawAlignment(playerid, BensinTd[playerid][6], 2);
    PlayerTextDrawColor(playerid, BensinTd[playerid][6], 1687547391);
    PlayerTextDrawSetShadow(playerid, BensinTd[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, BensinTd[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, BensinTd[playerid][6], 150);
    PlayerTextDrawFont(playerid, BensinTd[playerid][6], 1);
    PlayerTextDrawSetProportional(playerid, BensinTd[playerid][6], 1);

    BensinTd[playerid][7] = CreatePlayerTextDraw(playerid, 622.000, 280.000, "V");
    PlayerTextDrawLetterSize(playerid, BensinTd[playerid][7], 0.518, -1.700);
    PlayerTextDrawAlignment(playerid, BensinTd[playerid][7], 2);
    PlayerTextDrawColor(playerid, BensinTd[playerid][7], 1687547391);
    PlayerTextDrawSetShadow(playerid, BensinTd[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, BensinTd[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, BensinTd[playerid][7], 150);
    PlayerTextDrawFont(playerid, BensinTd[playerid][7], 1);
    PlayerTextDrawSetProportional(playerid, BensinTd[playerid][7], 1);

    BensinTd[playerid][8] = CreatePlayerTextDraw(playerid, 622.000, 264.000, "V");
    PlayerTextDrawLetterSize(playerid, BensinTd[playerid][8], 0.518, -1.700);
    PlayerTextDrawAlignment(playerid, BensinTd[playerid][8], 2);
    PlayerTextDrawColor(playerid, BensinTd[playerid][8], 1687547391);
    PlayerTextDrawSetShadow(playerid, BensinTd[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, BensinTd[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, BensinTd[playerid][8], 150);
    PlayerTextDrawFont(playerid, BensinTd[playerid][8], 1);
    PlayerTextDrawSetProportional(playerid, BensinTd[playerid][8], 1);

    BensinTd[playerid][9] = CreatePlayerTextDraw(playerid, 622.000, 249.000, "V");
    PlayerTextDrawLetterSize(playerid, BensinTd[playerid][9], 0.518, -1.700);
    PlayerTextDrawAlignment(playerid, BensinTd[playerid][9], 2);
    PlayerTextDrawColor(playerid, BensinTd[playerid][9], 1687547391);
    PlayerTextDrawSetShadow(playerid, BensinTd[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, BensinTd[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, BensinTd[playerid][9], 150);
    PlayerTextDrawFont(playerid, BensinTd[playerid][9], 1);
    PlayerTextDrawSetProportional(playerid, BensinTd[playerid][9], 1);

    BensinTd[playerid][10] = CreatePlayerTextDraw(playerid, 622.000, 233.000, "V");
    PlayerTextDrawLetterSize(playerid, BensinTd[playerid][10], 0.518, -1.700);
    PlayerTextDrawAlignment(playerid, BensinTd[playerid][10], 2);
    PlayerTextDrawColor(playerid, BensinTd[playerid][10], 1687547391);
    PlayerTextDrawSetShadow(playerid, BensinTd[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, BensinTd[playerid][10], 0);
    PlayerTextDrawBackgroundColor(playerid, BensinTd[playerid][10], 150);
    PlayerTextDrawFont(playerid, BensinTd[playerid][10], 1);
    PlayerTextDrawSetProportional(playerid, BensinTd[playerid][10], 1);

    BensinTd[playerid][11] = CreatePlayerTextDraw(playerid, 577.000, 162.000, "_");
    PlayerTextDrawTextSize(playerid, BensinTd[playerid][11], 90.000, 90.000);
    PlayerTextDrawAlignment(playerid, BensinTd[playerid][11], 1);
    PlayerTextDrawColor(playerid, BensinTd[playerid][11], 1687547391);
    PlayerTextDrawSetShadow(playerid, BensinTd[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, BensinTd[playerid][11], 0);
    PlayerTextDrawBackgroundColor(playerid, BensinTd[playerid][11], -256);
    PlayerTextDrawFont(playerid, BensinTd[playerid][11], 5);
    PlayerTextDrawSetProportional(playerid, BensinTd[playerid][11], 0);
    PlayerTextDrawSetPreviewModel(playerid, BensinTd[playerid][11], 1650);
    PlayerTextDrawSetPreviewRot(playerid, BensinTd[playerid][11], 0.000, 0.000, 0.000, 4.899);
    PlayerTextDrawSetPreviewVehCol(playerid, BensinTd[playerid][11], 0, 0);

    return 1;
}
/* Hook OnPlayerConnect */
hook OnPlayerConnect(playerid)
{
    CreateProgressBensin(playerid);
    return 1;
}

/* Func */
ShowProgressbarBensin(playerid, Times)
{   
    if(pData[playerid][pProgress] > 0) return 1;

    LoadingPlayerBensin[playerid] = 0;
    pData[playerid][pProgress] = 1;
    new Float:Value = LoadingPlayerBensin[playerid]*-118.0/100;
    new Timer = Times*1000/100;
    PlayerTextDrawTextSize(playerid, BensinTd[playerid][0], 13.0, Value);
    for(new idx; idx < 12; idx++) PlayerTextDrawShow(playerid, BensinTd[playerid][idx]);
    TogglePlayerControllable(playerid, 0);
    TimerLoadingBensin[playerid] = SetTimerEx("UpdtLoadingBensin", Timer, true, "d", playerid);
    return 1;
}

stock UpdateLoadingBensin(playerid)
{
    new Float:Value = LoadingPlayerBensin[playerid]*-118.0/100;
    PlayerTextDrawTextSize(playerid, BensinTd[playerid][0], 13.0, Value);
    PlayerTextDrawShow(playerid, BensinTd[playerid][0]);
    return 1;
}

forward UpdtLoadingBensin(playerid);
public UpdtLoadingBensin(playerid)
{
    LoadingPlayerBensin[playerid] += 1;
    UpdateLoadingBensin(playerid);
    if(LoadingPlayerBensin[playerid] >= 100)
    {
        KillTimer(TimerLoadingBensin[playerid]);
        LoadingPlayerBensin[playerid] = 0;
        pData[playerid][pProgress] = 0;
        HideProgresBensin(playerid);
        SetTimerEx(ProgressTimerBensin[playerid], 500, false, "d", playerid);
    }
    return 1;
}