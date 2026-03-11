CMD:createstone(playerid, params[])
{
	static
	    id = -1;

	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "You are not logged in yet.");

	if(pData[playerid][pAdmin] < 8)
		return PermissionError(playerid);

	id = Stone_Create(playerid);

	if (id == -1)
	    return ErrorMsg(playerid, "The server has reached the limit for stone bins.");

	Info(playerid, "You have successfully created stone bin ID: %d.", id);
	return 1;
}

CMD:deletestone(playerid, params[])
{
	static
	    id = 0;

	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "You are not logged in yet.");
	
	if(pData[playerid][pAdmin] < 8)
		return PermissionError(playerid);

	if (sscanf(params, "d", id))
	    return Usage(playerid, "/deletestone [stone id]");

	if ((id < 0 || id >= MAX_STONES_BINS) || !StoneData[id][stoneExists])
	    return ErrorMsg(playerid, "You have specified an invalid stone ID.");

	Stone_Delete(id);
	Info(playerid, "You have successfully Delete stone bin ID: %d.", id);
	return 1;
}

