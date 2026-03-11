ShowModshopModel(playerid)
{
	ShowPlayerSelectionMenu(playerid, MODEL_SELECTION_MODSHOP, "Vehicle Modification:", ModShop, sizeof(ModShop));
	return 1;
}

ShowEditModshop(playerid)
{
	new string[512];
	new veh = pData[playerid][pTargetVehicle];
	format(string, sizeof(string), "Edit Position (TextDraw Click)\nEdit Position (Swipe Object)\nRemove Modification\nPos X: %.1f\nPos Y: %.1f\nPos Z: %.1f\nRot X: %.1f\nRot Y: %.1f\nRot Z: %.1f\nRefresh Vehicle Modification",
	pvData[veh][cToyPosX][selectslot[playerid]], pvData[veh][cToyPosY][selectslot[playerid]], pvData[veh][cToyPosZ][selectslot[playerid]],
	pvData[veh][cToyRotX][selectslot[playerid]], pvData[veh][cToyRotY][selectslot[playerid]], pvData[veh][cToyRotZ][selectslot[playerid]]);
	ShowPlayerDialog(playerid, DIALOG_MODEDIT, DIALOG_STYLE_LIST, "Vehicle ModShop", string, "Select", "Cancel");
	return 1;
}

CMD:vtoys(playerid, params[])
{
	if(!IsPlayerInAnyVehicle(playerid))
		return Error(playerid, "You must be inside of any Vehicle's!");

    if(GetEngineStatus(GetPlayerVehicleID(playerid)))
        return Error(playerid, "Turn off the engine first!");

	new string[350];
	new veh = Vehicle_Inside(playerid);
	if(veh == -1)
	    return Error(playerid, "You're not inside valid player vehicle!");

    if(IsPlayerInRangeOfPoint(playerid, 3.0, 473.7734,-1836.1630,5.1791) || IsPlayerInRangeOfPoint(playerid, 3.0, 473.5551,-1832.7668,5.1792))
	{
		if(pvData[veh][cToyID][0] == 0)
		{
		    strcat(string, "Mod Slot 1 {00FF00}Available\n");
		}
		else strcat(string, "Mod Slot 1 {FF0000}Slot Used\n");

		if(pvData[veh][cToyID][1] == 0)
		{
		    strcat(string, "Mod Slot 2 {00FF00}Available\n");
		}
		else strcat(string, "Mod Slot 2 {FF0000}Slot Used\n");

		if(pvData[veh][cToyID][2] == 0)
		{
		    strcat(string, "Mod Slot 3 {00FF00}Available\n");
		}
		else strcat(string, "Mod Slot 3 {FF0000}Slot Used\n");

		if(pvData[veh][cToyID][3] == 0)
		{
		    strcat(string, "Mod Slot 4 {00FF00}Available {FFFFFF}(VIP Only)\n");
		}
		else strcat(string, "Mod Slot 4 {FF0000}Slot Used {FFFFFF}(VIP Only)\n");

		if(pvData[veh][cToyID][4] == 0)
		{
		    strcat(string, "Mod Slot 5 {00FF00}Available {FFFFFF}(VIP Only)\n");
		}
		else strcat(string, "Mod Slot 5 {FF0000}Slot Used {FFFFFF}(VIP Only)\n");

		strcat(string, "Refresh all Modifications\n");
		strcat(string, "Remove all Modifications");

		ShowPlayerDialog(playerid, DIALOG_MODSHOP, DIALOG_STYLE_LIST, "Vehicle ModShop", string, "Select", "Cancel");
		pData[playerid][pTargetVehicle] = veh;
	}
	else
	{
	    ShowPlayerDialog(playerid, DIALOG_MODREFRESH, DIALOG_STYLE_LIST, "Vehicle ModShop", "Refresh all Modifications\nRemove all Modifications", "Select", "Close");
		pData[playerid][pTargetVehicle] = veh;
	}
	return 1;
}