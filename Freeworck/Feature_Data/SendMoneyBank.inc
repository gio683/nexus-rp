enum eBankMoney
{
    NotifBank,
    NotifBankMesage[300],
    NotifBankSize
}
new BankMoneyInfo[MAX_PLAYERS][6][eBankMoney];
new MaxPlayerBankFlleca[MAX_PLAYERS];
new PlayerText:TextdrawMoneyBank[MAX_PLAYERS][1*6];
new PlayerText:TextdrawMoneyBankLoading[MAX_PLAYERS][1*6];
new IndexFleeca[MAX_PLAYERS];
new LoadingMoneyFleeca[MAX_PLAYERS];

function HideBankMoney(playerid)
{
    if(!IndexFleeca[playerid]) return 1;
    --IndexFleeca[playerid];
    MaxPlayerBankFlleca[playerid]--;
    for(new i=-1;++i<1;) PlayerTextDrawDestroy(playerid, TextdrawMoneyBank[playerid][(IndexFleeca[playerid]*1)+i]);
    for(new i=-1;++i<1;) PlayerTextDrawDestroy(playerid, TextdrawMoneyBankLoading[playerid][(IndexFleeca[playerid]*1)+i]);
    return 1;
}

function BankLoadingUpdt(playerid)
{
    if(!IndexFleeca[playerid]) return 1;
    for(new x=-1; ++x <IndexFleeca[playerid];)
    {
        new Float:Value = LoadingMoneyFleeca[playerid] * 115/110;
        for(new i=-1;++i<1;) PlayerTextDrawTextSize(playerid, TextdrawMoneyBankLoading[playerid][(x*1)+i], Value, -3.0);
        for(new i=-1;++i<1;) PlayerTextDrawShow(playerid, TextdrawMoneyBankLoading[playerid][(x*1)+i]);
    }
    return 1;
}
function BankLoading(playerid)
{
    for(new x=-1; ++x <IndexFleeca[playerid];)
    {
        LoadingMoneyFleeca[x] -= 15;
        BankLoadingUpdt(x);
        if(LoadingMoneyFleeca[x] <= 5)
        {
            LoadingMoneyFleeca[x] = 115;
        }
    }
    return 1;
}
stock BankIncome(playerid, pesan[])
{
    PlayerPlaySound(playerid, 17001, 0.0, 0.0, 0.0);
    ShowBankFleeca(playerid, pesan, 1);
    return 1;
}
stock BankInLeave(playerid, pesan[])
{
    PlayerPlaySound(playerid, 17001, 0.0, 0.0, 0.0);
    ShowBankFleeca(playerid, pesan, 2);
    return 1;
}

stock ShowBankFleeca(const playerid, const string:message[], const icon)
{
    if(MaxPlayerBankFlleca[playerid] == 8) return 1;
    MaxPlayerBankFlleca[playerid]++;
    for(new x=-1; ++x <IndexFleeca[playerid];)
    {
        for(new i=-1;++i<1;) PlayerTextDrawDestroy(playerid, TextdrawMoneyBank[playerid][(x*1) + i]);
        for(new i=-1;++i<1;) PlayerTextDrawDestroy(playerid, TextdrawMoneyBankLoading[playerid][(x*1) + i]);
        BankMoneyInfo[playerid][IndexFleeca[playerid]-x] = BankMoneyInfo[playerid][(IndexFleeca[playerid]-x)-1];
    }
    format(BankMoneyInfo[playerid][0][NotifBankMesage], 300, "%s", message);
    BankMoneyInfo[playerid][0][NotifBank] = icon;
    BankMoneyInfo[playerid][0][NotifBankSize] = 2;
    ++IndexFleeca[playerid];
    new Float:new_x=0.0;
    for(new x=-1;++x<IndexFleeca[playerid];)
    {
        CreateBankMoney(playerid, x, x * 1, new_x);
        new_x += (BankMoneyInfo[playerid][x][NotifBankSize]*7.0)+0.5;
    }
    SetTimerEx("HideBankMoney", 3000, false, "d", playerid);
    return 1;
}

stock CreateBankMoney(const playerid, index, i, const Float:new_x)
{
    new lines = BankMoneyInfo[playerid][index][NotifBankSize];
    new Float:x = (lines * 1) + new_x;
    new Float:posisibaru = x+0.5;
    if(BankMoneyInfo[playerid][index][NotifBank] == 1)
    {
        TextdrawMoneyBank[playerid][i] = CreatePlayerTextDraw(playerid, 435.000, 243.000+posisibaru, BankMoneyInfo[playerid][index][NotifBankMesage]);
        PlayerTextDrawLetterSize(playerid, TextdrawMoneyBank[playerid][i], 0.119, 0.999);
        PlayerTextDrawAlignment(playerid, TextdrawMoneyBank[playerid][i], 3);
        PlayerTextDrawColor(playerid, TextdrawMoneyBank[playerid][i], -1);
        PlayerTextDrawSetShadow(playerid, TextdrawMoneyBank[playerid][i], 0);
        PlayerTextDrawSetOutline(playerid, TextdrawMoneyBank[playerid][i], 0);
        PlayerTextDrawBackgroundColor(playerid, TextdrawMoneyBank[playerid][i], 150);
        PlayerTextDrawFont(playerid, TextdrawMoneyBank[playerid][i], 1);
        PlayerTextDrawSetProportional(playerid, TextdrawMoneyBank[playerid][i], 1);
        PlayerTextDrawShow(playerid, TextdrawMoneyBank[playerid][i]);
    }
    if(BankMoneyInfo[playerid][index][NotifBank] == 2)
    {

        TextdrawMoneyBank[playerid][i] = CreatePlayerTextDraw(playerid, 435.000, 243.000+posisibaru, BankMoneyInfo[playerid][index][NotifBankMesage]);
        PlayerTextDrawLetterSize(playerid, TextdrawMoneyBank[playerid][i], 0.119, 0.999);
        PlayerTextDrawAlignment(playerid, TextdrawMoneyBank[playerid][i], 3);
        PlayerTextDrawColor(playerid, TextdrawMoneyBank[playerid][i], -1);
        PlayerTextDrawSetShadow(playerid, TextdrawMoneyBank[playerid][i], 0);
        PlayerTextDrawSetOutline(playerid, TextdrawMoneyBank[playerid][i], 0);
        PlayerTextDrawBackgroundColor(playerid, TextdrawMoneyBank[playerid][i], 150);
        PlayerTextDrawFont(playerid, TextdrawMoneyBank[playerid][i], 1);
        PlayerTextDrawSetProportional(playerid, TextdrawMoneyBank[playerid][i], 1);
        PlayerTextDrawShow(playerid, TextdrawMoneyBank[playerid][i]);
    }        
    return true;
}
