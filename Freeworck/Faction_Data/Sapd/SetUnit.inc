// Events
public OnVehicleDestroyed(vehicleid)
{
	Callsign_Remove(vehicleid);
	return 1;
}


// Functions
Callsign_Remove(vehicleid)
{
	if(IsCallsignActive(vehicleid))
	{
		if(IsValidDynamic3DTextLabel(gVehicleCallsignLabel[vehicleid]))
			DestroyDynamic3DTextLabel(gVehicleCallsignLabel[vehicleid]);

		gVehicleCallsign[vehicleid] = false;
		gVehicleCallsignText[vehicleid][0] = EOS;
		gVehicleCallsignLabel[vehicleid] = Text3D:INVALID_STREAMER_ID;
	}
	return 1;
}

Callsign_Create(vehicleid, const text[])
{
	if(IsCallsignActive(vehicleid))
	{
		format(gVehicleCallsignText[vehicleid], 64, text);

		if(IsValidDynamic3DTextLabel(gVehicleCallsignLabel[vehicleid])) UpdateDynamic3DTextLabelText(gVehicleCallsignLabel[vehicleid], -1, text);
		else gVehicleCallsignLabel[vehicleid] = CreateDynamic3DTextLabel(text, -1, -0.7, -1.9, -0.3, 10, INVALID_PLAYER_ID, vehicleid, 1);
	}
	return 1;
}

GetPlayerCallsign(playerid) 
{
    new callsign[24];

    if (AccountData[playerid][pOnDuty]) {
        if (!strcmp(AccountData[playerid][pUnit], "None", true)) format(callsign, sizeof(callsign), RED"UNASSIGNED");
        else format(callsign, sizeof(callsign), "%s", AccountData[playerid][pUnit]);
    } else format(callsign, sizeof(callsign), GREY"OFF");
    return callsign;
}

Dialog:ShowOnly(playerid, response, listitem, inputtext[]) {
    playerid = INVALID_PLAYER_ID;
    response = 0;
    listitem = 0;
    inputtext[0] = '\0';
}

Dialog:CallSignInput(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new vehicleid = GetPlayerVehicleID(playerid);

		if(!IsPlayerInAnyVehicle(playerid))
			return Error(playerid, "You're not in any vehicle!");

		if(isnull(inputtext))
			return Dialog_Show(playerid, CallSignInput, DIALOG_STYLE_INPUT, "Call Sign", "Input your call sign:\nNote: input dengan off jika ingin menghapus!", "Place", "Close");


		if(strlen(inputtext) > 64)
			return Dialog_Show(playerid, CallSignInput, DIALOG_STYLE_INPUT, "Call Sign", "Input your call sign:\nNote: input dengan off jika ingin menghapus!\nError - Minimal 64 huruf!", "Place", "Close");

		if(!strcmp(inputtext, "off", true))
		{
			Callsign_Remove(vehicleid);
			Dialog_Show(playerid, ShowOnly, DIALOG_STYLE_MSGBOX, "Call Sign", "Call Sign Removed!", "Close", "");
			return 1;
		}

		gVehicleCallsign[vehicleid] = true;
		Callsign_Create(vehicleid, inputtext);

		SendCustomMessage(playerid, "CALLSIGN", "%s", inputtext);
	}
	return 1;
}
// Commands
CMD:setunit(playerid, params[])
{
	new vehicleid = GetPlayerVehicleID(playerid);

    if(pData[playerid][pFaction] != 1)
        return Error(playerid, "You must be a SAPD.");

	if(!IsPlayerInAnyVehicle(playerid))
		return Error(playerid, "Kamu harus di dalam kendaraan!");

    if(!pData[playerid][pOnDuty])
        return Error(playerid, "You must on duty SAPD to use plant.");

	if(isnull(params))
        return Usage(playerid, "/setunit [text] 'off' untuk menghapus");

    if(strlen(params) > 64)
        return Error(playerid, "Maksimal 64 karakter yang diperbolehkan!.");

    if(!strcmp(params, "off", true))
    {
		Callsign_Remove(vehicleid);
        Servers(playerid, "Callsign pada kendaraan ini telah dihapus.");
        return 1;
    }

    gVehicleCallsign[vehicleid] = true;
	Callsign_Create(vehicleid, params);

    SendCustomMessage(playerid, "CALLSIGN", "%s", params);
    return 1;
}

CMD:asetunit(playerid, params[])
{
	static vehicleid, text[64];

    if(pData[playerid][pAdmin] < 1)
        return PermissionError(playerid);

    if(sscanf(params, "ds[64]", vehicleid, text))
    	return Usage(playerid, "/asetunit [vehicleid] [text] 'off' untuk menghapus.");

    if(!IsValidVehicle(vehicleid))
    	return Error(playerid, "Kendaraan tidak valid!");

    if(strlen(text) > 64)
        return Error(playerid, "Maksimal 64 karakter yang diperbolehkan!.");

    if(!strcmp(text, "off", true))
    {
		Callsign_Remove(vehicleid);
        Servers(playerid, "Callsign pada kendaraan "YELLOW_E"id %d "WHITE"ini telah dihapus.", vehicleid);
        return 1;
    }

    gVehicleCallsign[vehicleid] = true;
	Callsign_Create(vehicleid, text);

    SendCustomMessage(playerid, "CALLSIGN", "%s", text);
    return 1;
}