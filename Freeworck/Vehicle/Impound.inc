stock ShowImpoundedVehicle(playerid)
{
	new bool:found = false, msg2[512];
	format(msg2, sizeof(msg2), "Model(Database ID)\tPrice\n");
 	foreach(new i : PVehicles)
	{
	    if(pvData[i][cImpounded] >= 1)
	    {
	        if(pvData[i][cOwner] == AccountData[playerid][pID])
			{
				format(msg2, sizeof(msg2), "%s%s (VDI: %d)\t%s\n", msg2, GetVehicleModelName(pvData[i][cModel]), pvData[i][cID], FormatNumber(pvData[i][cImpoundPrice]));
				found = true;
			}
		}
	}
	if(found)
		Dialog_Show(playerid, DIALOG_UNIMPOUND, DIALOG_STYLE_TABLIST_HEADERS, ""YELLOW""SERVER_NAME""WHITE" - Impounded Vehicle", msg2, "Pay", "Close");
	else
		Dialog_Show(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""YELLOW""SERVER_NAME""WHITE" - Impounded Vehicle", "There is no your own impounded vehicles", "Close", "");
	return 1;
}

Dialog:DIALOG_UNIMPOUND(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        new count;
     	foreach(new i : PVehicles)
        {
			if(pvData[i][cImpounded] >= 1)
			{
            	if(pvData[i][cOwner] == AccountData[playerid][pID] && count++ == listitem)
            	{
            	    if(GetMoney(playerid) < pvData[i][cImpoundPrice])
            	        return ErrorMsg(playerid, "Kamu tidak punya cukup uang!");

					pvData[i][cVeh] = CreateVehicle(pvData[i][cModel], 941.6551,-1709.9423,13.2725,180.1405, pvData[i][cColor1], pvData[i][cColor2]);
					SetVehicleNumberPlate(pvData[i][cVeh], pvData[i][cPlate]);
					SetVehicleVirtualWorld(pvData[i][cVeh], pvData[i][cVw]);
					LinkVehicleToInterior(pvData[i][cVeh], pvData[i][cInt]);
					SetVehicleFuel(pvData[i][cVeh], pvData[i][cFuel]);

					if(IsValidVehicle(pvData[i][cVeh]))
					{
						if(pvData[i][cPaintJob] != -1)
						{
							ChangeVehiclePaintjob(pvData[i][cVeh], pvData[i][cPaintJob]);
						}
						for(new idx = 0; idx < 5; idx ++)
						{
						    if(pvData[i][cToyID][idx] != 0)
						    {
						        pvData[i][cToy][idx] = CreateDynamicObject(pvData[i][cToyID][idx], pvData[i][cToyPosX][idx], pvData[i][cToyPosY][idx], pvData[i][cToyPosZ][idx], pvData[i][cToyRotX][idx], pvData[i][cToyRotY][idx], pvData[i][cToyRotZ][idx],  -1, -1, -1, 50.0, 0.0);
								AttachDynamicObjectToVehicle(pvData[i][cToy][idx], pvData[i][cVeh], pvData[i][cToyPosX][idx], pvData[i][cToyPosY][idx], pvData[i][cToyPosZ][idx], pvData[i][cToyRotX][idx], pvData[i][cToyRotY][idx], pvData[i][cToyRotZ][idx]);
							}
						}
						for(new z = 0; z < 17; z++)
						{
							if(pvData[i][cMod][z]) AddVehicleComponent(pvData[i][cVeh], pvData[i][cMod][z]);
						}
						if(pvData[i][cLocked] == 1)
						{
							SwitchVehicleDoors(pvData[i][cVeh], true);
						}
						else
						{
							SwitchVehicleDoors(pvData[i][cVeh], false);
						}
					}
					TakeMoney(playerid, pvData[i][cImpoundPrice]);
					Server_AddMoney(pvData[i][cImpoundPrice]);

					pvData[i][cImpounded] = 0;
					pvData[i][cImpoundPrice] = 0;

					SetPlayerInterior(playerid, 0);
					SetPlayerVirtualWorld(playerid, 0);
					PutPlayerInVehicle(playerid, pvData[i][cVeh], 0);
					InfoMsg(playerid, "You have managed to ~y~release~w~ your vehicle from Impound!");
				}
			}
		}
	}
	return 1;
}

CMD:impound(playerid, params[])
{
	new price, vehicleid = GetNearestVehicleToPlayer(playerid, 3.5, false);

	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "Kamu belum login.");

    if(pData[playerid][pFaction] != 1)
		return ErrorMsg(playerid, "Kamu bukan polisi.");

    if (sscanf(params, "d", price))
        return SyntaxMsg(playerid, "/impound [price]");

	if (price < 1 || price > 10000)
	    return ErrorMsg(playerid, "Harga tidak bisa di atas $10,000 atau dibawah $1.");

	if(vehicleid == INVALID_VEHICLE_ID) return Error(playerid, "You not in near any vehicles.");

    for(new i = 0; i < MAX_FACTIONVEH; i++)
    {
        if(Iter_Contains(FactionVeh, i))
        {
            if(vehicleid == FactionVehicle[i][fvVeh])
            {
				if(FactionVehicle[i][fvFaction] != -1) return ErrorMsg(playerid, "Tidak bisa menilang kendaraan milik pemerintah");
            }
        }
    }

    foreach(new i : PVehicles)
    {
        if(pvData[i][cVeh] == vehicleid)
        {
			pvData[i][cImpounded] = 1;
			pvData[i][cImpoundPrice] = price;

		    new zquery[64];
			for (new ai = 0; ai != MAX_CAR_STORAGE; ai ++)
			{
		        CarStorage[i][ai][cItemModel] = 0;
		        CarStorage[i][ai][cItemExists] = false;
		        CarStorage[i][ai][cItemQuantity] = 0;
			}
			format(zquery, 454, "DELETE FROM `carstorage` WHERE `ID` = '%d'", pvData[i][cID]);


			for(new idx = 0; idx < 5; idx ++)
			{
			    if(pvData[i][cToyID][idx] != 0)
			    {
					DestroyDynamicObject(pvData[i][cToy][idx]);
				}
			}

			if(IsValidVehicle(pvData[i][cVeh]))
				DestroyVehicle(pvData[i][cVeh]);

			pvData[i][cVeh] = INVALID_VEHICLE_ID;

			SendClientMessageToAll(X11_LIGHT_YELLOW, "Dispatch: "YELLOW"%s has included %s(%s) in the impound with a fine of "GREEN"%d", ReturnName(playerid), GetVehicleModelName(pvData[i][cModel]), pvData[i][cPlate], pvData[i][cImpoundPrice]);
        }
    }
	return 1;
}