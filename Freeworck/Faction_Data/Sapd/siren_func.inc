#include <YSI\y_hooks>

new 
	gELMTimer[MAX_VEHICLES],
	gELMCount[MAX_VEHICLES] = {0, ...},
	bool:gToggleELM[MAX_VEHICLES] = {false, ...};

new
	gSirenObject[MAX_VEHICLES] = {INVALID_STREAMER_ID, ...},
	bool:gToggleSiren[MAX_VEHICLES] = {false, ...};


enum BlinkingLights
{
	V_BLINK,
	V_BLINKING
};
new g_vehicle_params[MAX_VEHICLES][BlinkingLights];

forward BlinkingLight(playerid);
public BlinkingLight(playerid)
{
	new vehicleid = GetPVarInt(playerid,"BlinkVehID"), panels, doors, lights, tires;
	if(g_vehicle_params[vehicleid][V_BLINK] == 1)
{
GetVehicleDamageStatus(vehicleid, panels, doors, lights, tires);

if(g_vehicle_params[vehicleid][V_BLINKING] == 1)
{
	UpdateVehicleDamageStatus(vehicleid, 0, doors, 1, tires);
	g_vehicle_params[vehicleid][V_BLINKING] = 69;
	}
		else if(g_vehicle_params[vehicleid][V_BLINKING] == 69)
		{
			UpdateVehicleDamageStatus(vehicleid, 0, doors, 69, tires);
			g_vehicle_params[vehicleid][V_BLINKING] = 0;
		}
		else if(g_vehicle_params[vehicleid][V_BLINKING] == 0)
		{
			UpdateVehicleDamageStatus(vehicleid, 0, doors, 1, tires);
			g_vehicle_params[vehicleid][V_BLINKING] = 4;
		}
		else
		{
			UpdateVehicleDamageStatus(vehicleid, 0, doors, 4, tires);
			g_vehicle_params[vehicleid][V_BLINKING] = 1;
		}
	}
}

forward ToggleELM(vehicleid);
public ToggleELM(vehicleid)
{
	if(gToggleELM[vehicleid])
	{
		static panels, doors, lights, tires;
	    GetVehicleDamageStatus(vehicleid, panels, doors, lights, tires);

	    switch(gELMCount[vehicleid])
	    {
	        case 0: UpdateVehicleDamageStatus(vehicleid, panels, doors, 2, tires);
	        case 1: UpdateVehicleDamageStatus(vehicleid, panels, doors, 5, tires);
	        case 2: UpdateVehicleDamageStatus(vehicleid, panels, doors, 2, tires);
	        case 3: UpdateVehicleDamageStatus(vehicleid, panels, doors, 4, tires);
	        case 4: UpdateVehicleDamageStatus(vehicleid, panels, doors, 5, tires);
	        case 5: UpdateVehicleDamageStatus(vehicleid, panels, doors, 4, tires);
	    }

	    if(gELMCount[vehicleid] >= 5) gELMCount[vehicleid] = 0;
	    gELMCount[vehicleid]++;
	}
    return 1;
}

hook OnVehicleDestroyed(vehicleid)
{
	if(gToggleELM[vehicleid])
	{
		gToggleELM[vehicleid] = false;
		KillTimer(gELMTimer[vehicleid]);
	}

	if(gToggleSiren[vehicleid])
	{
		gToggleSiren[vehicleid] = false;

		if(IsValidDynamicObject(gSirenObject[vehicleid]))
			DestroyDynamicObject(gSirenObject[vehicleid]);

		gSirenObject[vehicleid] = INVALID_STREAMER_ID;
	}
	return 1;
}

public OnVehicleSirenStateChange(playerid, vehicleid, newstate)
{
    if(newstate)
    {

    }
    else
    {

    }
    return 1;
}



SSCANF:VehicleSiren(string[]) 
{
	if(!strcmp(string,"roof",true)) return 1;
	else if(!strcmp(string,"dashboard",true)) return 2;
	else if(!strcmp(string,"mid",true)) return 3;
	else if(!strcmp(string,"off",true)) return 4;
	return 0;
}

CMD:siren(playerid, params[])
{

	if(AccountData[playerid][pFaction] == FACTION_POLICE || AccountData[playerid][pFaction] == FACTION_MEDIS)
	{
		new vehicleid = GetPlayerVehicleID(playerid);
		SetPVarInt(playerid, "BlinkVehID", vehicleid);
		if(g_vehicle_params[vehicleid][V_BLINK] == 1)
		{
			g_vehicle_params[vehicleid][V_BLINK] = 0;
			Info(playerid, "Siren {FF0000}OFF");
		}
		else
		{
			g_vehicle_params[vehicleid][V_BLINK] = 1;
			Info(playerid, "Siren {00FF00}ON");
		}
	}
	else
	{
		return Error(playerid, "You not police/medical.");
	}
    return 1;
}

CMD:elm(playerid, params[])
{
    new
        vehicleid = GetPlayerVehicleID(playerid)
	;

    if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
        return ErrorMsg(playerid, "Harus diposisi kemudi untuk menggunakan perintah ini!.");

    foreach(new fvid : FactionVeh)
	{
		if(vehicleid == fvData[fvid][fvVeh])
		{
			if(!gToggleELM[vehicleid])
			{
				gToggleELM[vehicleid] = true;
				gELMTimer[vehicleid] = SetTimerEx("ToggleELM", 200, true, "d", vehicleid);
				SuccesMsg(playerid, "Emergency Light Mode status : ~g~Enabled");
			}
			else
			{
				static panels, doors, lights, tires;

				gToggleELM[vehicleid] = false;
				KillTimer(gELMTimer[vehicleid]);

				GetVehicleDamageStatus(vehicleid, panels, doors, lights, tires);
				UpdateVehicleDamageStatus(vehicleid, panels, doors, 0, tires);
				SuccesMsg(playerid,"Emergency Light Mode status : ~r~Disabled");
			}
		}
	}
	return 1;
}

CMD:togsiren(playerid, params[])
{
    new
        vehicleid = GetPlayerVehicleID(playerid),
		action,
		nextParams[128]
	;

	if(sscanf(params, "k<VehicleSiren>S()[128]", action, nextParams))
	{
		InfoMsg(playerid, "/togsiren [entity]");
		InfoMsg(playerid, "Entity : roof/dashboard/mid/off");
		return 1;
	}
	foreach(new fvid : FactionVeh)
	{
		if(vehicleid == fvData[fvid][fvVeh])
		{
			switch(action) 
			{
				case 1: // roof
				{
					if(!gToggleSiren[vehicleid])
					{
						static
							Float:fSize[3],
							Float:fSeat[3];

						GetVehicleModelInfo(GetVehicleModel(vehicleid), VEHICLE_MODEL_INFO_SIZE, fSize[0], fSize[1], fSize[2]);
						GetVehicleModelInfo(GetVehicleModel(vehicleid), VEHICLE_MODEL_INFO_FRONTSEAT, fSeat[0], fSeat[1], fSeat[2]);

						gSirenObject[vehicleid] = CreateDynamicObject(18646, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
						AttachDynamicObjectToVehicle(gSirenObject[vehicleid], vehicleid, -fSeat[0], fSeat[1], fSize[2] / 2.0, 0.0, 0.0, 0.0);
						gToggleSiren[vehicleid] = true;
						SuccesMsg(playerid, "Portable siren ~y~Enabled");
					}
					else ErrorMsg(playerid, "Turn off siren first!");
				}
				case 2: // dashboard
				{
					if(!gToggleSiren[vehicleid])
					{
						static
							Float:fSize[3],
							Float:fSeat[3];

						GetVehicleModelInfo(GetVehicleModel(vehicleid), VEHICLE_MODEL_INFO_SIZE, fSize[0], fSize[1], fSize[2]);
						GetVehicleModelInfo(GetVehicleModel(vehicleid), VEHICLE_MODEL_INFO_FRONTSEAT, fSeat[0], fSeat[1], fSeat[2]);

						gSirenObject[vehicleid] = CreateDynamicObject(18646, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
						AttachDynamicObjectToVehicle(gSirenObject[vehicleid], vehicleid, -fSeat[0] / 10.0, fSeat[1] + 0.7, fSize[2] / 4.0, 0.0, 0.0, 0.0);
						gToggleSiren[vehicleid] = true;
						SuccesMsg(playerid, "Portable siren ~y~Enabled");
					}
					else ErrorMsg(playerid, "Turn off siren first!");
				}
				case 3: // mid
				{
					if(!gToggleSiren[vehicleid])
					{
						static
							Float:fSize[3],
							Float:fSeat[3];

						GetVehicleModelInfo(GetVehicleModel(vehicleid), VEHICLE_MODEL_INFO_SIZE, fSize[0], fSize[1], fSize[2]);
						GetVehicleModelInfo(GetVehicleModel(vehicleid), VEHICLE_MODEL_INFO_FRONTSEAT, fSeat[0], fSeat[1], fSeat[2]);

						gSirenObject[vehicleid] = CreateDynamicObject(18646, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
						AttachDynamicObjectToVehicle(gSirenObject[vehicleid], vehicleid, -fSeat[0] / 10.0, fSeat[1] / 7.0, fSize[2] / 2.0, 0.0, 0.0, 0.0);
						gToggleSiren[vehicleid] = true;
						SuccesMsg(playerid, "Portable siren Enabled");
					}
					else ErrorMsg(playerid, "Turn off siren first!");
				}
				case 4:
				{
					if(IsValidDynamicObject(gSirenObject[vehicleid]))
						DestroyDynamicObject(gSirenObject[vehicleid]);

					gSirenObject[vehicleid] = INVALID_STREAMER_ID;
					gToggleSiren[vehicleid] = false;
					SuccesMsg(playerid, "Portable siren Disabled");
				}
			}
		}
	}
    return 1;
}