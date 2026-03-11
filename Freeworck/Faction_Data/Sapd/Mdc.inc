CMD:mdc(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if (pData[playerid][pFaction] != 1)
		return Error(playerid, "You must be a police officer.");

	if (!IsPlayerInAnyVehicle(playerid))
	    return Error(playerid, "You must be inside a vehicle.");

	if (!IsSAPDCar(GetPlayerVehicleID(playerid)))
	    return Error(playerid, "You must be inside a police vehicle.");

	ShowPlayerDialog(playerid, DIALOG_MDC, DIALOG_STYLE_LIST, "Mobile Data Computer", "Name search\nTrace Plate\nTrace Phone\nCitizens Information", "Select", "Cancel");
	return 1;
}

Dialog:DialogMDCSearchName(playerid, response, listitem, inputtext[])
{
	if (response)
	{
        new otherid = floatround(strval(inputtext));
        if(!IsPlayerConnected(otherid))
		    return Error(playerid, "Data of people with that name is not found!");
        SetPVarInt(playerid, "MDCotherid", otherid);
        new plate[62];
        format(plate, sizeof(plate), "MDC: Personal Data (%s)", pData[otherid][pName]);
        Dialog_Show(playerid, DialogMDCNameData, DIALOG_STYLE_LIST, plate, "Arrest Record\nCrime Record", "Search", "back");
    } 
    else callcmd::mdc(playerid, "");
    return 1;
}

Dialog:DialogMDCNameData(playerid, response, listitem, inputtext[])
{
	if (response)
	{
        switch(listitem)
        {
            case 0:
            {
                new id = GetPVarInt(playerid, "MDCotherid");
                ShowArrestRecord(playerid, id);
            }
            case 1:
            {
                new id = GetPVarInt(playerid, "MDCotherid");
                ShowCrimeRecord(playerid, id);
            }
        }
    } 
    else
    {
        new otherid = GetPVarInt(playerid, "MDCotherid");
        new plate[62];
        format(plate, sizeof(plate), "MDC: Personal Data (%s)", pData[otherid][pName]);
        Dialog_Show(playerid, DialogMDCNameData, DIALOG_STYLE_LIST, plate, "Arrest Record\nCrime Record", "Search", "back");
    } 
    return 1;
}

ShowCrimeRecord(playerid, targetid)
{
	new query[512], list[4056], msg[1012], nameissued[52], date[128];
	mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM crimerecord WHERE owner = '%d' ORDER BY id ASC", pData[targetid][pID]);
	mysql_query(g_SQL, query);
	new rows = cache_num_rows();
	if(rows)
	{
		format(list, sizeof(list), "Date\tName\tCharge description\tIssued By\n");
		for(new i = 0; i < rows; i++)
		{
            cache_get_value_name(i, "date", date);
			cache_get_value_name(i, "reason", msg);
            cache_get_value_name(i, "issue", nameissued);
			format(list, sizeof(list), "%s%s\t"YELLOW_E"%s\t"PINK_E"%s\t"BLUE_E"%s\n", list, date, pData[playerid][pName], msg, nameissued);
		}
		Dialog_Show(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "Crime Record:", list, "Close", "");
	}
	return 1;
}

ShowArrestRecord(playerid, targetid)
{
	new query[512], list[4056], msg[1012], nameissued[52], date[128], fine;
	mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM arrestrecord WHERE owner = '%d' ORDER BY id ASC", pData[targetid][pID]);
	mysql_query(g_SQL, query);
	new rows = cache_num_rows();
	if(rows)
	{
		format(list, sizeof(list), "Date\tName\tCharge description\tIssued By\tFine\n");
		for(new i = 0; i < rows; i++)
		{
            cache_get_value_name(i, "date", date);
            cache_get_value_name(i, "issued", nameissued);
			cache_get_value_name(i, "reason", msg);
            cache_get_value_name_int(i, "fine", fine);
			format(list, sizeof(list), "%s%s\t"YELLOW_E"%s\t"PINK_E"%s\t"BLUE_E"%s\t"GREEN_E"$%s\n", list, date, pData[playerid][pName], msg, nameissued, FormatMoney(fine));
		}
		Dialog_Show(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "Arrest Record:", list, "Close", "");
	}
	return 1;
}