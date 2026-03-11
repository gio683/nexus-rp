//markgotomark
new Float:markPosX[MAX_PLAYERS], Float:markPosY[MAX_PLAYERS], Float:markPosZ[MAX_PLAYERS];

CMD:mark(playerid, params[])
{
    if(pData[playerid][pAdmin] < 5)
    {
        return PermissionError(playerid);
    }

    new Float:pos[3];
    GetPlayerPos(playerid, pos[0], pos[1], pos[2]);

    markPosX[playerid] = pos[0];
    markPosY[playerid] = pos[1];
    markPosZ[playerid] = pos[2];

    SendClientMessage(playerid, -1, "{B0C4DE}MARK: {FFFFFF}Location is marked!");
    return 1;
}

CMD:gotomark(playerid, params[])
{
    if(pData[playerid][pAdmin] < 5)
    {
        return PermissionError(playerid);
    }

    if(markPosX[playerid] == 0.0 && markPosY[playerid] == 0.0 && markPosZ[playerid] == 0.0)
    {
        SendClientMessage(playerid, -1, "{B0C4DE}ERROR: {FFFFFF}you haven't marked your location yet use /mark to mark it");
        return 1;
    }

    SetPlayerPos(playerid, markPosX[playerid], markPosY[playerid], markPosZ[playerid]);
    SendClientMessage(playerid, -1, "{B0C4DE}MARK: {ffffff}you have successfully goto mark to previous position");
  	return 1;
}
