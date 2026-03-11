Function:Vehicle_LockTireUpdate(vehicleid)
{
	if(!IsVehicleInRangeOfPoint(VehicleData[vehicleid][cVeh], 2.0, VehicleData[vehicleid][cPosX], VehicleData[vehicleid][cPosY], VehicleData[vehicleid][cPosZ]))
	{
		if(VehicleData[vehicleid][vehLockTire])
		{
			SetVehicleZAngle(VehicleData[vehicleid][cVeh], VehicleData[vehicleid][cPosA]);
			SetVehiclePos(VehicleData[vehicleid][cVeh], VehicleData[vehicleid][cPosX], VehicleData[vehicleid][cPosY], VehicleData[vehicleid][cPosZ]);
		}
	}
	return 1;
}

Vehicle_StopLockTire(vehicleid)
{
	if(Iter_Contains(PlayerVehicle, vehicleid))
	{
		if(VehicleData[vehicleid][vehLockTire])
		{
			KillTimer(VehicleData[vehicleid][vehLockTireTimer]);
		}
		return 1;
	}
	return 0;
}
Vehicle_StartLockTire(vehicleid)
{
	if(Iter_Contains(PlayerVehicle, vehicleid))
	{
		VehicleData[vehicleid][vehLockTire] = 1;
		VehicleData[vehicleid][vehLockTireTimer] = SetTimerEx("Vehicle_LockTireUpdate", 1000, true, "d", vehicleid);
		return 1;
	}
	return 0;
}

CMD:locktire(playerid, params[])
{
	static
        id = -1,
		index = -1	
	;

    if(GetFactionType(playerid) != FACTION_POLICE)
        return Error(playerid, "Kamu bukan polisi.");

    //if(!IsPlayerDuty(playerid))
        //return Error(playerid, "You must on duty to lock this vehicle's tire!.");
		
    if((id = Vehicle_Nearest(playerid)) != -1)
    {
		index = id;

		if(index == -1)
			return 0;

		if(!VehicleData[index][vehLockTire])
		{
			GetVehiclePos(id, VehicleData[index][cPos][0], VehicleData[index][cPos][1], VehicleData[index][cPos][2]);
			GetVehicleZAngle(id, VehicleData[index][cPos][3]);

			if(!IsValidDynamic3DTextLabel(VehicleData[index][vehLockTireText]))
				VehicleData[index][vehLockTireText] = CreateDynamic3DTextLabel("** Ban Kendaraan terkunci **", X11_PLUM, VehicleData[index][cPosX], VehicleData[index][cPosY], VehicleData[index][cPosZ], 15, INVALID_PLAYER_ID, VehicleData[index][cVeh], 1, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid));
			
			Vehicle_StartLockTire(index);
			Succes(playerid, sprintf("Roda kendaraan %s telah di kunci", GetVehicleNameByVehicle(id)));
			ApplyAnimation(playerid, "BOMBER", "BOM_Plant", 4.1, 0, 0, 0, 0, 0, 1);
		}
		else
		{
			if(IsValidDynamic3DTextLabel(VehicleData[index][vehLockTireText]))
            	DestroyDynamic3DTextLabel(VehicleData[index][vehLockTireText]);

			VehicleData[index][vehLockTire] = 0;
        	VehicleData[index][vehLockTireText] = Text3D:INVALID_STREAMER_ID;
			Vehicle_StopLockTire(index);
			Succes(playerid, sprintf("Roda kendaraan %s telah di buka", GetVehicleNameByVehicle(id)));
			ApplyAnimation(playerid, "BOMBER", "BOM_Plant", 4.1, 0, 0, 0, 0, 0, 1);		
		}
	}
	else Error(playerid, "Tidak ada kendaraan di dekat mu!");
	return 1;
}