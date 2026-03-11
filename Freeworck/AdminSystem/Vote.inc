

function VoteTime()
{
    new pertanyaan[128], unknown, count = Iter_Count(Player);
    unknown = count-(GetGVarInt("Yes")+GetGVarInt("No"));

    GetGVarString("VoteQuest", pertanyaan, 128);

    SendClientMessageToAllEx(COLOR_ARWIN, "VOTE: "YELLOW_E"%s", pertanyaan);
    SendClientMessageToAllEx(COLOR_ARWIN, "VOTE: "GREEN_E"(%d) Yes"WHITE_E", "RED_E"(%d) No, "WHITE_E"(%d) "ARWIN_E"Unknown", GetGVarInt("Yes"), GetGVarInt("No"), (unknown < 0) ? (unknown*-1) : unknown);

    foreach(new i : Player) {
        SetPVarInt(i, "Vote", 0);
    }
    SetGVarInt("Yes", 0);
    SetGVarInt("No", 0);
    SetGVarInt("Vote", 0);
    return 1;
}

CMD:vote(playerid, params[])
{
    new vote[10], string[64];

    if (pData[playerid][pAdmin] < 2)
        return PermissionError(playerid);

    if(sscanf(params, "s[10]S()[64]", vote, string))
        return Usage(playerid, "/vote [create/end]");

    if(!strcmp(vote, "create", true))
    {
        new pertanyaan[128];
    
        if(sscanf(string,"s[128]", pertanyaan))
            return Usage(playerid, "/vote create [vote]");

        SendClientMessageToAllEx(COLOR_ARWIN, "VOTE: "YELLOW_E"%s", pertanyaan);
        SendClientMessageToAllEx(COLOR_ARWIN, "VOTE: "GREEN_E"/yes "WHITE_E"to accept, "RED_E"/no"WHITE_E" to deny");
        SetGVarString("VoteQuest", pertanyaan);
        SetGVarInt("Yes", 0);
        SetGVarInt("No", 0);
        SetGVarInt("Vote", 1);
    
        TimerVote = SetTimer("VoteTime", 45000, false);
        foreach(new i : Player) {
            SetPVarInt(i, "Vote", 0);
        }
    }
    if(!strcmp(vote, "end", true))
    {
        if(!GetGVarInt("Vote"))
        return Error(playerid, "Tidak ada vote yang sedang berlangsung.");

        SendClientMessageToAllEx(TOMATO, "AdmCmd: %s ended this voting.",ReturnName2(playerid));
        SetGVarString("VoteQuest", "(null)");

        SetGVarInt("Vote", 0);
        SetGVarInt("Yes", 0);
        SetGVarInt("No", 0);

        foreach(new i : Player) {
            SetPVarInt(i, "Vote", 0);
        }
        KillTimer(TimerVote);
    }
    return 1;
}

CMD:no(playerid, params[])
{
    if(!GetGVarInt("Vote"))
        return Error(playerid, "Tidak ada vote yang sedang berlangsung.");

    if(GetPVarInt(playerid, "Vote"))
        return Error(playerid, "Anda sudah memvoting sebelumnya.");

    SetGVarInt("No", GetGVarInt("No")+1);
    SetPVarInt(playerid, "Vote", 1);
    Servers(playerid, "You're vote "RED_E"No");
    return 1;
}

CMD:yes(playerid, params[])
{
    if(!GetGVarInt("Vote"))
        return Error(playerid, "Tidak ada vote yang sedang berlangsung.");

    if(GetPVarInt(playerid, "Vote"))
        return Error(playerid, "Anda sudah memvoting sebelumnya.");

    SetGVarInt("Yes", GetGVarInt("Yes")+1);
    SetPVarInt(playerid, "Vote", 1);
    Servers(playerid, "You're vote "GREEN_E"Yes");
    return 1;
}