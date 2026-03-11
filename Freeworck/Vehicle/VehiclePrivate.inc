
//Private Vehicle Player System Define
//new Float: VehicleFuel[MAX_VEHICLES] = 100.0;
new bool:VehicleHealthSecurity[MAX_VEHICLES] = false, Float:VehicleHealthSecurityData[MAX_VEHICLES] = 1000.0;
new AdminVehicle[MAX_VEHICLES char];

enum pvdata
{
	cID,
	cOwner,
	cModel,
	cColor1,
	cColor2,
	cPaintJob,
	cNeon,
	cTogNeon,
	cLocked,
	cInsu,
	cClaim,
	cClaimTime,
	cPlate[15],
	cPlateTime,
	cTicket,
	cPrice,
	Float:cHealth,
	cFuel,
	Float:cPosX,
	Float:cPosY,
	Float:cPosZ,
	Float:cPosA,
	cInt,
	cVw,
	pvdoorfl,
	pvdoorfr,
	pvdoorbl,
	pvdoorbr,		
	cDamage0,
	cDamage1,
	cDamage2,
	cDamage3,
	cMod[17],
	cLumber,
	cMetal,
	cCoal,
	cProduct,
	cGasOil,
	cRent,
	cVeh,
	cDeath,
	cPark,
	cToy[5],
	cToyID[5],
	cAttachedToy[5],
	Float:cToyPosX[5],
	Float:cToyPosY[5],
	Float:cToyPosZ[5],
	Float:cToyRotX[5],
	Float:cToyRotY[5],
	Float:cToyRotZ[5],
	cToyColor[5],
	cToyIndex[5],
	cToyTexture1[5],
	cToyTexture2[5],
	cToyTextureID[5],
	cImpounded,
	cImpoundPrice,	
};
new pvData[MAX_PRIVATE_VEHICLE][pvdata],
#define PlayerVehicles pvData
#define VehicleData pvData
Iterator:PVehicles<MAX_PRIVATE_VEHICLE + 1>;

//Private Vehicle Player System Native
Float:GetPlayerMaxVehicle(playerid)
{
	if(AccountData[playerid][pVip] == 0) return MAX_PLAYER_VEHICLE;
	if(AccountData[playerid][pVip] == 1) return MAX_PLAYER_VEHICLE + 3;
	if(AccountData[playerid][pVip] == 2) return MAX_PLAYER_VEHICLE + 4;
	if(AccountData[playerid][pVip] == 3) return MAX_PLAYER_VEHICLE + 5;
	return MAX_PLAYER_VEHICLE;
}

enum E_CSTORAGE
{
	Float:c_quantity
};

new VehicleStorage[][E_CSTORAGE] =
{
  {100.0},
  {50.0},
  {50.0},
  {500.0},
  {100.0},
  {50.0},
  {0.0},
  {2000.0},
  {0.0},
  {1000.0},
  {50.0},
  {50.0},
  {50.0},
  {100.0},
  {500.0},
  {50.0},
  {2000.0},
  {2000.0},
  {50.0},
  {50.0},
  {150.0},
  {50.0},
  {150.0},
  {5000.0},
  {0.0},
  {0.0},
  {50.0},
  {5000.0},
  {5000.0},
  {50.0},
  {50.0},
  {0.0},
  {0.0},
  {500.0},
  {0.0},
  {0.0},
  {50.0},
  {0.0},
  {150.0},
  {50.0},
  {100.0},
  {0.0},
  {0.0},
  {0.0},
  {5000.0},
  {50.0},
  {50.0},
  {0.0},
  {0.0},
  {0.0},
  {0.0},
  {0.0},
  {50.0},
  {100.0},
  {100.0},
  {500.0},
  {500.0},
  {0.0},
  {50.0},
  {150.0},
  {0.0},
  {0.0},
  {0.0},
  {0.0},
  {0.0},
  {0.0},
  {50.0},
  {50.0},
  {0.0},
  {0.0},
  {50.0},
  {0.0},
  {0.0},
  {0.0},
  {50.0},
  {50.0},
  {0.0},
  {50.0},
  {150.0},
  {50.0},
  {50.0},
  {0.0},
  {150.0},
  {200.0},
  {100.0},
  {0.0},
  {0.0},
  {1000.0},
  {1000.0},
  {50.0},
  {5000.0},
  {50.0},
  {50.0},
  {50.0},
  {0.0},
  {100.0},
  {50.0},
  {5000.0},
  {500.0},
  {500.0},
  {0.0},
  {0.0},
  {0.0},
  {0.0},
  {0.0},
  {100.0},
  {50.0},
  {50.0},
  {300.0},
  {0.0},
  {0.0},
  {0.0},
  {0.0},
  {0.0},
  {500.0},
  {500.0},
  {50.0},
  {50.0},
  {50.0},
  {5000.0},
  {0.0},
  {0.0},
  {0.0},
  {0.0},
  {0.0},
  {0.0},
  {50.0},
  {50.0},
  {5000.0},
  {50.0},
  {0.0},
  {0.0},
  {0.0},
  {50.0},
  {50.0},
  {100.0},
  {50.0},
  {0.0},
  {0.0},
  {0.0},
  {50.0},
  {50.0},
  {50.0},
  {150.0},
  {2000.0},
  {50.0},
  {50.0},
  {50.0},
  {5000.0},
  {50.0},
  {50.0},
  {50.0},
  {50.0},
  {0.0},
  {150.0},
  {50.0},
  {500.0},
  {500.0},
  {50.0},
  {50.0},
  {50.0},
  {50.0},
  {50.0},
  {2000.0},
  {0.0},
  {50.0},
  {50.0},
  {50.0},
  {0.0},
  {0.0},
  {0.0},
  {0.0},
  {0.0},
  {5000.0},
  {0.0},
  {50.0},
  {50.0},
  {0.0},
  {0.0},
  {50.0},
  {50.0},
  {0.0},
  {0.0},
  {0.0},
  {0.0},
  {50.0},
  {0.0},
  {50.0},
  {5000.0},
  {50.0},
  {0.0},
  {0.0},
  {0.0},
  {0.0},
  {0.0},
  {0.0},
  {5000.0},
  {5000.0},
  {5000.0},
  {5000.0},
  {50.0},
  {5000.0},
  {50.0},
  {50.0},
  {50.0},
  {50.0},
  {0.0},
  {0.0},
  {0.0},
  {500.0},
  {0.0},
  {0.0}
};

new const g_arrVehicleNames[][] = {
	"Landstalker", "Bravura", "Buffalo", "Linerunner", "Perrenial", "Sentinel", "Dumper", "Firetruck", "Trashmaster",
	"Stretch", "Manana", "Infernus", "Voodoo", "Pony", "Mule", "Cheetah", "Ambulance", "Leviathan", "Moonbeam",
	"Esperanto", "Taxi", "Washington", "Bobcat", "Whoopee", "BF Injection", "Hunter", "Premier", "Enforcer",
	"Securicar", "Banshee", "Predator", "Bus", "Rhino", "Barracks", "Hotknife", "Trailer", "Previon", "Coach",
	"Cabbie", "Stallion", "Rumpo", "RC Bandit", "Romero", "Packer", "Monster", "Admiral", "Squalo", "Seasparrow",
	"Pizzaboy", "Tram", "Trailer", "Turismo", "Speeder", "Reefer", "Tropic", "Flatbed", "Yankee", "Caddy", "Solair",
	"Berkley's RC Van", "Skimmer", "PCJ-600", "Faggio", "Freeway", "RC Baron", "RC Raider", "Glendale", "Oceanic",
	"Sanchez", "Sparrow", "Patriot", "Quad", "Coastguard", "Dinghy", "Hermes", "Sabre", "Rustler", "ZR-350", "Walton",
	"Regina", "Comet", "BMX", "Burrito", "Camper", "Marquis", "Baggage", "Dozer", "Maverick", "News Chopper", "Rancher",
	"FBI Rancher", "Virgo", "Greenwood", "Jetmax", "Hotring", "Sandking", "Blista Compact", "Police Maverick",
	"Boxville", "Benson", "Mesa", "RC Goblin", "Hotring Racer A", "Hotring Racer B", "Bloodring Banger", "Rancher",
	"Super GT", "Elegant", "Journey", "Bike", "Mountain Bike", "Beagle", "Cropduster", "Stunt", "Tanker", "Roadtrain",
	"Nebula", "Majestic", "Buccaneer", "Shamal", "Hydra", "FCR-900", "NRG-500", "HPV1000", "Cement Truck", "Tow Truck",
	"Fortune", "Cadrona", "SWAT Truck", "Willard", "Forklift", "Tractor", "Combine", "Feltzer", "Remington", "Slamvan",
	"Blade", "Streak", "Freight", "Vortex", "Vincent", "Bullet", "Clover", "Sadler", "Firetruck", "Hustler", "Intruder",
	"Primo", "Cargobob", "Tampa", "Sunrise", "Merit", "Utility", "Nevada", "Yosemite", "Windsor", "Monster", "Monster",
	"Uranus", "Jester", "Sultan", "Stratum", "Elegy", "Raindance", "RC Tiger", "Flash", "Tahoma", "Savanna", "Bandito",
	"Freight Flat", "Streak Carriage", "Kart", "Mower", "Dune", "Sweeper", "Broadway", "Tornado", "AT-400", "DFT-30",
	"Huntley", "Stafford", "BF-400", "News Van", "Tug", "Trailer", "Emperor", "Wayfarer", "Euros", "Hotdog", "Club",
	"Freight Box", "Trailer", "Andromada", "Dodo", "RC Cam", "Launch", "LSPD Car", "SFPD Car", "LVPD Car",
	"Police Rancher", "Picador", "S.W.A.T", "Alpha", "Phoenix", "Glendale", "Sadler", "Luggage", "Luggage", "Stairs",
	"Boxville", "Tiller", "Utility Trailer"
};

GetEngineStatus(vehicleid)
{
	static
	engine,
	lights,
	alarm,
	doors,
	bonnet,
	boot,
	objective;

	GetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);

	if(engine != 1)
		return 0;

	return 1;
}

GetLightStatus(vehicleid)
{
	static
	engine,
	lights,
	alarm,
	doors,
	bonnet,
	boot,
	objective;

	GetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);

	if(lights != 1)
		return 0;

	return 1;
}

ReturnAnyVehiclePark(slot, i)
{
	new tmpcount;
	if(slot < 1 && slot > MAX_PRIVATE_VEHICLE) return -1;
	foreach(new id : PVehicles)
	{
	    if(pvData[id][cPark] == i && pvData[id][cPark] > -1)
	    {
     		tmpcount++;
       		if(tmpcount == slot)
       		{
        		return id;
  			}
	    }
	}
	return -1;
}

GetAnyVehiclePark(i)
{
	new tmpcount;
	foreach(new id : PVehicles)
	{
	    if(pvData[id][cPark] == i)
	    {
     		tmpcount++;
		}
	}
	return tmpcount;
}

GetHoodStatus(vehicleid)
{
	static
	engine,
	lights,
	alarm,
	doors,
	bonnet,
	boot,
	objective;

	GetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);

	if(bonnet != 1)
		return 0;

	return 1;
}

GetTrunkStatus(vehicleid)
{
	static
	engine,
	lights,
	alarm,
	doors,
	bonnet,
	boot,
	objective;

	GetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);

	if(boot != 1)
		return 0;

	return 1;
}

GetVehicleModelByName(const name[])
{
	if(IsNumeric(name) && (strval(name) >= 400 && strval(name) <= 611))
		return strval(name);

	for (new i = 0; i < sizeof(g_arrVehicleNames); i ++)
	{
		if(strfind(g_arrVehicleNames[i], name, true) != -1)
		{
			return i + 400;
		}
	}
	return 0;
}
Vehicle_Nearest(playerid, Float:range = 5.5)
{
	new Float:fX,
		Float:fY,
		Float:fZ;

	foreach(new i : PVehicles)
	{
		if(pvData[i][cVeh] != INVALID_VEHICLE_ID)
		{
			GetVehiclePos(pvData[i][cVeh], fX, fY, fZ);

			if(IsPlayerInRangeOfPoint(playerid, range, fX, fY, fZ)) 
			{
				return i;
			}
		}
	}
	return -1;
}

Vehicle_Nearest2(playerid)
{
	foreach(new i : PVehicles)
	{
		if(pvData[i][cVeh] != INVALID_VEHICLE_ID && IsPlayerInAnyVehicle(playerid) && pvData[i][cVeh] == GetPlayerVehicleID(playerid))
		{
			return i;
		}
	}
	return -1;
}

Vehicle_GetID(vehicleid)
{
	foreach(new i : PVehicles) if (pvData[i][cVeh] == vehicleid)
	{
	    return i;
	}
	return -1;
}

Vehicle_Inside(playerid)
{
	new carid;

	if (IsPlayerInAnyVehicle(playerid) && (carid = Vehicle_GetID(GetPlayerVehicleID(playerid))) != -1)
	    return carid;

	return -1;
}

GetVehicleOwner(carid)
{
	foreach(new i : Player)
	{
		if(pvData[carid][cOwner] == pData[i][pID])
		{
			return i;
		}
	}
	return INVALID_PLAYER_ID;
}


GetVehicleOwnerName(carid)
{
	static Oname[MAX_PLAYER_NAME];
	foreach(new i : Player)
	{
		if(pvData[carid][cOwner] == pData[i][pID])
		{
			format(Oname, MAX_PLAYER_NAME, pData[i][pName]);
		}
	}
	return Oname;
}
Vehicle_IsOwner(playerid, carid)
{
	if(!pData[playerid][IsLoggedIn] || pData[playerid][pID] == -1)
		return 0;

	if((Iter_Contains(PVehicles, carid) && pvData[carid][cOwner] != 0) && pvData[carid][cOwner] == pData[playerid][pID])
		return 1;

	return 0;
}

Vehicle_GetStatus(carid)
{
	if(IsValidVehicle(pvData[carid][cVeh]) && pvData[carid][cVeh] != INVALID_VEHICLE_ID)
	{
		GetVehicleDamageStatus(pvData[carid][cVeh], pvData[carid][cDamage0], pvData[carid][cDamage1], pvData[carid][cDamage2], pvData[carid][cDamage3]);
		GetVehicleHealth(pvData[carid][cVeh], pvData[carid][cHealth]);
		pvData[carid][cFuel] = GetVehicleFuel(pvData[carid][cVeh]);
		GetVehiclePos(pvData[carid][cVeh], pvData[carid][cPosX], pvData[carid][cPosY], pvData[carid][cPosZ]);
		GetVehicleZAngle(pvData[carid][cVeh],pvData[carid][cPosA]);
	}
	return 1;
}

CountParkedVeh(id)
{
	if(id > -1)
	{
		new count = 0;
		foreach(new i : PVehicles)
		{
			if(pvData[i][cPark] == id)
				count++;
		}
		return count;
	}
	return 0;
}

SetValidVehicleHealth(vehicleid, Float:health) {
	VehicleHealthSecurity[vehicleid] = true;
	SetVehicleHealth(vehicleid, health);
	return 1;
}

ValidRepairVehicle(vehicleid) {
	VehicleHealthSecurity[vehicleid] = true;
	RepairVehicle(vehicleid);
	return 1;
}


//Private Vehicle Player System Function

stock OnPlayerVehicleRespawn(i)
{

	if(pvData[i][cClaim] == 0 && pvData[i][cDeath] == 0 && pvData[i][cPark] < 0)
	{
		pvData[i][cVeh] = CreateVehicle(pvData[i][cModel], pvData[i][cPosX], pvData[i][cPosY], pvData[i][cPosZ], pvData[i][cPosA], pvData[i][cColor1], pvData[i][cColor2], -1);
		SetVehicleNumberPlate(pvData[i][cVeh], pvData[i][cPlate]);
		SetVehicleVirtualWorld(pvData[i][cVeh], pvData[i][cVw]);
		LinkVehicleToInterior(pvData[i][cVeh], pvData[i][cInt]);
		SetVehicleFuel(pvData[i][cVeh], pvData[i][cFuel]);
	}
	if(IsValidVehicle(pvData[i][cVeh]))
	{
		if(pvData[i][cHealth] < 350.0)
		{
			SetValidVehicleHealth(pvData[i][cVeh], 350.0);
		}
		else
		{
			SetValidVehicleHealth(pvData[i][cVeh], pvData[i][cHealth]);
		}
		UpdateVehicleDamageStatus(pvData[i][cVeh], pvData[i][cDamage0], pvData[i][cDamage1], pvData[i][cDamage2], pvData[i][cDamage3]);
		if(pvData[i][cPaintJob] != -1)
		{
			ChangeVehiclePaintjob(pvData[i][cVeh], pvData[i][cPaintJob]);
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
		if(pvData[i][cTogNeon] == 1)
		{
			if(pvData[i][cNeon] != 0)
			{
				SetVehicleNeonLights(pvData[i][cVeh], true, pvData[i][cNeon], 0);
			}
		}		
	}
	for(new idx = 0; idx < 5; idx ++)
	{
	    if(pvData[i][cToyID][idx] != 0)
	    {
	        pvData[i][cToy][idx] = CreateDynamicObject(pvData[i][cToyID][idx], pvData[i][cToyPosX][idx], pvData[i][cToyPosY][idx], pvData[i][cToyPosZ][idx], pvData[i][cToyRotX][idx], pvData[i][cToyRotY][idx], pvData[i][cToyRotZ][idx],  -1, -1, -1, 50.0, 0.0);
			AttachDynamicObjectToVehicle(pvData[i][cToy][idx], pvData[i][cVeh], pvData[i][cToyPosX][idx], pvData[i][cToyPosY][idx], pvData[i][cToyPosZ][idx], pvData[i][cToyRotX][idx], pvData[i][cToyRotY][idx], pvData[i][cToyRotZ][idx]);
		}
	}
    return 1;
}

function LoadPlayerVehicle(playerid)
{
	new query[400];
	mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM `vehicle` WHERE `owner` = %d", pData[playerid][pID]);
	mysql_query(g_SQL, query, true);	
	new count = cache_num_rows(), tempString[56];
	if(count > 0)
	{
		for(new z = 0; z < count; z++)
		{
			new i = Iter_Free(PVehicles);
			cache_get_value_name_int(z, "id", pvData[i][cID]);
			//pvData[i][VehicleOwned] = true;
			cache_get_value_name_int(z, "owner", pvData[i][cOwner]);
			cache_get_value_name_int(z, "locked", pvData[i][cLocked]);
			cache_get_value_name_int(z, "insu", pvData[i][cInsu]);
			cache_get_value_name_int(z, "claim", pvData[i][cClaim]);
			cache_get_value_name_int(z, "claim_time", pvData[i][cClaimTime]);
			cache_get_value_name_float(z, "x", pvData[i][cPosX]);
			cache_get_value_name_float(z, "y", pvData[i][cPosY]);
			cache_get_value_name_float(z, "z", pvData[i][cPosZ]);
			cache_get_value_name_float(z, "a", pvData[i][cPosA]);
			cache_get_value_name_float(z, "health", pvData[i][cHealth]);
			cache_get_value_name_int(z, "fuel", pvData[i][cFuel]);
			cache_get_value_name_int(z, "int", pvData[i][cInt]);
			cache_get_value_name_int(z, "vw", pvData[i][cVw]);
			cache_get_value_name_int(z, "damage0", pvData[i][cDamage0]);
			cache_get_value_name_int(z, "damage1", pvData[i][cDamage1]);
			cache_get_value_name_int(z, "damage2", pvData[i][cDamage2]);
			cache_get_value_name_int(z, "damage3", pvData[i][cDamage3]);
			cache_get_value_name_int(z, "color1", pvData[i][cColor1]);
			cache_get_value_name_int(z, "color2", pvData[i][cColor2]);
			cache_get_value_name_int(z, "paintjob", pvData[i][cPaintJob]);
			cache_get_value_name_int(z, "neon", pvData[i][cNeon]);
			pvData[i][cTogNeon] = 0;
			cache_get_value_name_int(z, "price", pvData[i][cPrice]);
			cache_get_value_name_int(z, "model", pvData[i][cModel]);
			cache_get_value_name(z, "plate", tempString);
			format(pvData[i][cPlate], 16, tempString);
			cache_get_value_name_int(z, "plate_time", pvData[i][cPlateTime]);
			cache_get_value_name_int(z, "ticket", pvData[i][cTicket]);

			cache_get_value_name_int(z, "mod0", pvData[i][cMod][0]);
			cache_get_value_name_int(z, "mod1", pvData[i][cMod][1]);
			cache_get_value_name_int(z, "mod2", pvData[i][cMod][2]);
			cache_get_value_name_int(z, "mod3", pvData[i][cMod][3]);
			cache_get_value_name_int(z, "mod4", pvData[i][cMod][4]);
			cache_get_value_name_int(z, "mod5", pvData[i][cMod][5]);
			cache_get_value_name_int(z, "mod6", pvData[i][cMod][6]);
			cache_get_value_name_int(z, "mod7", pvData[i][cMod][7]);
			cache_get_value_name_int(z, "mod8", pvData[i][cMod][8]);
			cache_get_value_name_int(z, "mod9", pvData[i][cMod][9]);
			cache_get_value_name_int(z, "mod10", pvData[i][cMod][10]);
			cache_get_value_name_int(z, "mod11", pvData[i][cMod][11]);
			cache_get_value_name_int(z, "mod12", pvData[i][cMod][12]);
			cache_get_value_name_int(z, "mod13", pvData[i][cMod][13]);
			cache_get_value_name_int(z, "mod14", pvData[i][cMod][14]);
			cache_get_value_name_int(z, "mod15", pvData[i][cMod][15]);
			cache_get_value_name_int(z, "mod16", pvData[i][cMod][16]);
			cache_get_value_name_int(z, "rental", pvData[i][cRent]);
			cache_get_value_name_int(z, "park", pvData[i][cPark]);

			cache_get_value_name_int(z, "toyid0", pvData[i][cToyID][0]);
			cache_get_value_name_int(z, "toyid1", pvData[i][cToyID][1]);
			cache_get_value_name_int(z, "toyid2", pvData[i][cToyID][2]);
			cache_get_value_name_int(z, "toyid3", pvData[i][cToyID][3]);
			cache_get_value_name_int(z, "toyid4", pvData[i][cToyID][4]);

			cache_get_value_name_float(z, "toyposx0", pvData[i][cToyPosX][0]);
			cache_get_value_name_float(z, "toyposy0", pvData[i][cToyPosY][0]);
			cache_get_value_name_float(z, "toyposz0", pvData[i][cToyPosZ][0]);

			cache_get_value_name_float(z, "toyposx1", pvData[i][cToyPosX][1]);
			cache_get_value_name_float(z, "toyposy1", pvData[i][cToyPosY][1]);
			cache_get_value_name_float(z, "toyposz1", pvData[i][cToyPosZ][1]);

			cache_get_value_name_float(z, "toyposx2", pvData[i][cToyPosX][2]);
			cache_get_value_name_float(z, "toyposy2", pvData[i][cToyPosY][2]);
			cache_get_value_name_float(z, "toyposz2", pvData[i][cToyPosZ][2]);

			cache_get_value_name_float(z, "toyposx3", pvData[i][cToyPosX][3]);
			cache_get_value_name_float(z, "toyposy3", pvData[i][cToyPosY][3]);
			cache_get_value_name_float(z, "toyposz3", pvData[i][cToyPosZ][3]);

			cache_get_value_name_float(z, "toyposx4", pvData[i][cToyPosX][4]);
			cache_get_value_name_float(z, "toyposy4", pvData[i][cToyPosY][4]);
			cache_get_value_name_float(z, "toyposz4", pvData[i][cToyPosZ][4]);

			cache_get_value_name_float(z, "toyrotx0", pvData[i][cToyRotX][0]);
			cache_get_value_name_float(z, "toyroty0", pvData[i][cToyRotY][0]);
			cache_get_value_name_float(z, "toyrotz0", pvData[i][cToyRotZ][0]);

			cache_get_value_name_float(z, "toyrotx1", pvData[i][cToyRotX][1]);
			cache_get_value_name_float(z, "toyroty1", pvData[i][cToyRotY][1]);
			cache_get_value_name_float(z, "toyrotz1", pvData[i][cToyRotZ][1]);

			cache_get_value_name_float(z, "toyrotx2", pvData[i][cToyRotX][2]);
			cache_get_value_name_float(z, "toyroty2", pvData[i][cToyRotY][2]);
			cache_get_value_name_float(z, "toyrotz2", pvData[i][cToyRotZ][2]);

			cache_get_value_name_float(z, "toyrotx3", pvData[i][cToyRotX][3]);
			cache_get_value_name_float(z, "toyroty3", pvData[i][cToyRotY][3]);
			cache_get_value_name_float(z, "toyrotz3", pvData[i][cToyRotZ][3]);

			cache_get_value_name_float(z, "toyrotx4", pvData[i][cToyRotX][4]);
			cache_get_value_name_float(z, "toyroty4", pvData[i][cToyRotY][4]);
			cache_get_value_name_float(z, "toyrotz4", pvData[i][cToyRotZ][4]);

			// cache_get_value_name_int(z, "vehImpounded", pvData[i][cImpounded]);
            // cache_get_value_name_int(z, "vehImpoundPrice", pvData[i][cImpoundPrice]);

			new str[500];
			mysql_format(g_SQL, str, sizeof(str), "SELECT * FROM `carstorage` WHERE `ID` = '%d'", pvData[i][cID]);
			mysql_tquery(g_SQL, str, "OnLoadCarStorage", "dd", i, playerid);

			Iter_Add(PVehicles, i);

			// if(pvData[i][cImpounded] != 0 && pvData[i][cImpounded] != 1)
			// {
			// 	pvData[i][cImpounded] = 0;
			// }

			if(pvData[i][cClaim] == 0)
			{
				OnPlayerVehicleRespawn(i);
			}
			else
			{
				pvData[i][cVeh] = 0;
			}
		}
		printf("[P_VEHICLE] Loaded player vehicle from: %s(%d)", pData[playerid][pName], playerid);
	}
	return 1;
}

function EngineStatus(playerid, vehicleid)
{
	if(!GetEngineStatus(vehicleid))
	{
		foreach(new ii : PVehicles)
		{
			if(vehicleid == pvData[ii][cVeh])
			{
				if(pvData[ii][cTicket] >= 2000)
					return Error(playerid, "Kendaraan ini sudah ditilang oleh Polisi! /v insu - untuk memeriksa");
			}
		}
		new Float: f_vHealth;
		GetVehicleHealth(vehicleid, f_vHealth);
		if(f_vHealth < 350.0) return Error(playerid, "Kendaraan tidak dapat Menyala, Sudah rusak!");
		if(GetVehicleFuel(vehicleid) <= 0.0) return Error(playerid, "Kendaraan tidak dapat Menyala, Bensin habis!");
		
		SwitchVehicleEngine(vehicleid, true);
		ShowDiplay(playerid, "Vehicle Engine", "Engine ~g~ON", 4);
	}
	else
	{
		//SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s mematikan mesin kendaraan %s.", ReturnName(playerid, 0), GetVehicleNameByVehicle(GetPlayerVehicleID(playerid)));
		SwitchVehicleEngine(vehicleid, false);
		ShowDiplay(playerid, "Vehicle Engine", "Engine ~r~OFF", 4);
	}
	return 1;
}

function RemovePlayerVehicle(playerid)
{
	foreach(new i : PVehicles)
	{
		if(pvData[i][cOwner] == pData[playerid][pID])
		{
			Vehicle_GetStatus(i);
			new cQuery[2248]/*, color1, color2, paintjob*/;
			pvData[i][cOwner] = -1;
			//GetVehicleColor(pvData[i][cVeh], color1, color2);
			//paintjob = GetVehiclePaintjob(pvData[i][cVeh]);
			//pvData[i][VehicleOwned] = false;
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "UPDATE `vehicle` SET ");
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`x`='%f', ", cQuery, pvData[i][cPosX]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`y`='%f', ", cQuery, pvData[i][cPosY]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`z`='%f', ", cQuery, pvData[i][cPosZ]+0.1);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`a`='%f', ", cQuery, pvData[i][cPosA]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`health`='%f', ", cQuery, pvData[i][cHealth]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`fuel`=%d, ", cQuery, pvData[i][cFuel]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`int`=%d, ", cQuery, pvData[i][cInt]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`price`=%d, ", cQuery, pvData[i][cPrice]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`vw`=%d, ", cQuery, pvData[i][cVw]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`model`=%d, ", cQuery, pvData[i][cModel]);
			if(pvData[i][cLocked] == 1)
				mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`locked`=1, ", cQuery);
			else
				mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`locked`=0, ", cQuery);
			/*if(pvData[i][VehicleAlarm])
				mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`alarm` = 1, ", cQuery);
			else
				mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`alarm` = 0, ", cQuery);*/
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`insu`='%d', ", cQuery, pvData[i][cInsu]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`claim`='%d', ", cQuery, pvData[i][cClaim]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`claim_time`='%d', ", cQuery, pvData[i][cClaimTime]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`plate`='%e', ", cQuery, pvData[i][cPlate]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`plate_time`='%d', ", cQuery, pvData[i][cPlateTime]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`ticket`='%d', ", cQuery, pvData[i][cTicket]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`color1`=%d, ", cQuery, pvData[i][cColor1]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`color2`=%d, ", cQuery, pvData[i][cColor2]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`paintjob`=%d, ", cQuery, pvData[i][cPaintJob]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`neon`=%d, ", cQuery, pvData[i][cNeon]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`damage0`=%d, ", cQuery, pvData[i][cDamage0]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`damage1`=%d, ", cQuery, pvData[i][cDamage1]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`damage2`=%d, ", cQuery, pvData[i][cDamage2]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`damage3`=%d, ", cQuery, pvData[i][cDamage3]);
			new tempString[56];
			for(new z = 0; z < 17; z++)
			{
				format(tempString, sizeof(tempString), "mod%d", z);
				mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`%s`=%d, ", cQuery, tempString, pvData[i][cMod][z]);
			}
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyid0` = '%d', ", cQuery, pvData[i][cToyID][0]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyid1` = '%d', ", cQuery, pvData[i][cToyID][1]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyid2` = '%d', ", cQuery, pvData[i][cToyID][2]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyid3` = '%d', ", cQuery, pvData[i][cToyID][3]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyid4` = '%d', ", cQuery, pvData[i][cToyID][4]);

			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposx0` = '%f', ", cQuery, pvData[i][cToyPosX][0]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposx1` = '%f', ", cQuery, pvData[i][cToyPosX][1]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposx2` = '%f', ", cQuery, pvData[i][cToyPosX][2]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposx3` = '%f', ", cQuery, pvData[i][cToyPosX][3]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposx4` = '%f', ", cQuery, pvData[i][cToyPosX][4]);

			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposy0` = '%f', ", cQuery, pvData[i][cToyPosY][0]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposy1` = '%f', ", cQuery, pvData[i][cToyPosY][1]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposy2` = '%f', ", cQuery, pvData[i][cToyPosY][2]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposy3` = '%f', ", cQuery, pvData[i][cToyPosY][3]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposy4` = '%f', ", cQuery, pvData[i][cToyPosY][4]);

			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposz0` = '%f', ", cQuery, pvData[i][cToyPosZ][0]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposz1` = '%f', ", cQuery, pvData[i][cToyPosZ][1]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposz2` = '%f', ", cQuery, pvData[i][cToyPosZ][2]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposz3` = '%f', ", cQuery, pvData[i][cToyPosZ][3]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposz4` = '%f', ", cQuery, pvData[i][cToyPosZ][4]);

			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyrotx0` = '%f', ", cQuery, pvData[i][cToyRotX][0]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyrotx1` = '%f', ", cQuery, pvData[i][cToyRotX][1]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyrotx2` = '%f', ", cQuery, pvData[i][cToyRotX][2]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyrotx3` = '%f', ", cQuery, pvData[i][cToyRotX][3]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyrotx4` = '%f', ", cQuery, pvData[i][cToyRotX][4]);

			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyroty0` = '%f', ", cQuery, pvData[i][cToyRotY][0]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyroty1` = '%f', ", cQuery, pvData[i][cToyRotY][1]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyroty2` = '%f', ", cQuery, pvData[i][cToyRotY][2]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyroty3` = '%f', ", cQuery, pvData[i][cToyRotY][3]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyroty4` = '%f', ", cQuery, pvData[i][cToyRotY][4]);

			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyrotz0` = '%f', ", cQuery, pvData[i][cToyRotZ][0]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyrotz1` = '%f', ", cQuery, pvData[i][cToyRotZ][1]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyrotz2` = '%f', ", cQuery, pvData[i][cToyRotZ][2]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyrotz3` = '%f', ", cQuery, pvData[i][cToyRotZ][3]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyrotz4` = '%f', ", cQuery, pvData[i][cToyRotZ][4]);
			
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`park`=%d,", cQuery, pvData[i][cPark]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`rental`=%d ", cQuery, pvData[i][cRent]);
			// mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`vehImpounded`= '%d', ", cQuery, pvData[i][cImpounded]);
			// mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`vehImpoundPrice`= '%d', ", cQuery, pvData[i][cImpoundPrice]);			
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%sWHERE `id` = %d", cQuery, pvData[i][cID]);
			mysql_query(g_SQL, cQuery, true);

			if(pvData[i][cNeon] != 0)
			{
				SetVehicleNeonLights(pvData[i][cVeh], false, pvData[i][cNeon], 0);
			}
			/*if(IsAPickup(pvData[i][cVeh]))
			{
				for(new a; a < LUMBER_LIMIT; a++)
				{
					if(IsValidDynamicObject(LumberObjects[pvData[i][cVeh]][a]))
					{
						DestroyDynamicObject(LumberObjects[pvData[i][cVeh]][a]);
						LumberObjects[pvData[i][cVeh]][a] = -1;
					}
				}
			}*/
			for(new idx = 0; idx < 5; idx ++)
			{
				if(pvData[i][cToyID][idx] != 0)
				{
					DestroyDynamicObject(pvData[i][cToy][idx]);
				}
			}
			if(pvData[i][cVeh] != 0)
			{
				DisableVehicleSpeedCap(GetPlayerVehicleID(playerid));
				if(IsValidVehicle(pvData[i][cVeh])) DestroyVehicle(pvData[i][cVeh]);
				pvData[i][cVeh] = INVALID_VEHICLE_ID;
			}
			Iter_SafeRemove(PVehicles, i, i);
		}
	}
	return 1;
}

function UpdateVehicleData(playerid)
{
	foreach(new i : PVehicles)
	{
		if(pvData[i][cOwner] == pData[playerid][pID])
		{
			Vehicle_GetStatus(i);
			new cQuery[2248];
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "UPDATE `vehicle` SET ");
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`x`='%f', ", cQuery, pvData[i][cPosX]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`y`='%f', ", cQuery, pvData[i][cPosY]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`z`='%f', ", cQuery, pvData[i][cPosZ]+0.1);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`a`='%f', ", cQuery, pvData[i][cPosA]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`health`='%f', ", cQuery, pvData[i][cHealth]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`fuel`=%d, ", cQuery, pvData[i][cFuel]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`int`=%d, ", cQuery, pvData[i][cInt]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`price`=%d, ", cQuery, pvData[i][cPrice]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`vw`=%d, ", cQuery, pvData[i][cVw]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`model`=%d, ", cQuery, pvData[i][cModel]);
			if(pvData[i][cLocked] == 1)
				mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`locked`=1, ", cQuery);
			else
				mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`locked`=0, ", cQuery);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`insu`='%d', ", cQuery, pvData[i][cInsu]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`claim`='%d', ", cQuery, pvData[i][cClaim]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`claim_time`='%d', ", cQuery, pvData[i][cClaimTime]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`plate`='%e', ", cQuery, pvData[i][cPlate]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`plate_time`='%d', ", cQuery, pvData[i][cPlateTime]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`ticket`='%d', ", cQuery, pvData[i][cTicket]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`color1`=%d, ", cQuery, pvData[i][cColor1]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`color2`=%d, ", cQuery, pvData[i][cColor2]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`paintjob`=%d, ", cQuery, pvData[i][cPaintJob]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`neon`=%d, ", cQuery, pvData[i][cNeon]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`damage0`=%d, ", cQuery, pvData[i][cDamage0]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`damage1`=%d, ", cQuery, pvData[i][cDamage1]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`damage2`=%d, ", cQuery, pvData[i][cDamage2]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`damage3`=%d, ", cQuery, pvData[i][cDamage3]);
			new tempString[56];
			for(new z = 0; z < 17; z++)
			{
				format(tempString, sizeof(tempString), "mod%d", z);
				mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`%s`=%d, ", cQuery, tempString, pvData[i][cMod][z]);
			}
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyid0` = '%d', ", cQuery, pvData[i][cToyID][0]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyid1` = '%d', ", cQuery, pvData[i][cToyID][1]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyid2` = '%d', ", cQuery, pvData[i][cToyID][2]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyid3` = '%d', ", cQuery, pvData[i][cToyID][3]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyid4` = '%d', ", cQuery, pvData[i][cToyID][4]);

			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposx0` = '%f', ", cQuery, pvData[i][cToyPosX][0]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposx1` = '%f', ", cQuery, pvData[i][cToyPosX][1]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposx2` = '%f', ", cQuery, pvData[i][cToyPosX][2]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposx3` = '%f', ", cQuery, pvData[i][cToyPosX][3]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposx4` = '%f', ", cQuery, pvData[i][cToyPosX][4]);

			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposy0` = '%f', ", cQuery, pvData[i][cToyPosY][0]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposy1` = '%f', ", cQuery, pvData[i][cToyPosY][1]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposy2` = '%f', ", cQuery, pvData[i][cToyPosY][2]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposy3` = '%f', ", cQuery, pvData[i][cToyPosY][3]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposy4` = '%f', ", cQuery, pvData[i][cToyPosY][4]);

			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposz0` = '%f', ", cQuery, pvData[i][cToyPosZ][0]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposz1` = '%f', ", cQuery, pvData[i][cToyPosZ][1]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposz2` = '%f', ", cQuery, pvData[i][cToyPosZ][2]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposz3` = '%f', ", cQuery, pvData[i][cToyPosZ][3]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyposz4` = '%f', ", cQuery, pvData[i][cToyPosZ][4]);

			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyrotx0` = '%f', ", cQuery, pvData[i][cToyRotX][0]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyrotx1` = '%f', ", cQuery, pvData[i][cToyRotX][1]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyrotx2` = '%f', ", cQuery, pvData[i][cToyRotX][2]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyrotx3` = '%f', ", cQuery, pvData[i][cToyRotX][3]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyrotx4` = '%f', ", cQuery, pvData[i][cToyRotX][4]);

			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyroty0` = '%f', ", cQuery, pvData[i][cToyRotY][0]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyroty1` = '%f', ", cQuery, pvData[i][cToyRotY][1]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyroty2` = '%f', ", cQuery, pvData[i][cToyRotY][2]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyroty3` = '%f', ", cQuery, pvData[i][cToyRotY][3]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyroty4` = '%f', ", cQuery, pvData[i][cToyRotY][4]);

			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyrotz0` = '%f', ", cQuery, pvData[i][cToyRotZ][0]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyrotz1` = '%f', ", cQuery, pvData[i][cToyRotZ][1]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyrotz2` = '%f', ", cQuery, pvData[i][cToyRotZ][2]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyrotz3` = '%f', ", cQuery, pvData[i][cToyRotZ][3]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`toyrotz4` = '%f', ", cQuery, pvData[i][cToyRotZ][4]);
			
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`park`=%d,", cQuery, pvData[i][cPark]);
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`rental`=%d ", cQuery, pvData[i][cRent]);

			// mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`vehImpounded`='%d', ", cQuery, pvData[i][cImpounded]);
			// mysql_format(g_SQL, cQuery, sizeof(cQuery), "%s`vehImpoundPrice`='%d', ", cQuery, pvData[i][cImpoundPrice]);

			mysql_format(g_SQL, cQuery, sizeof(cQuery), "%sWHERE `id` = %d", cQuery, pvData[i][cID]);
			mysql_query(g_SQL, cQuery, true);
		}
	}
	return 1;
}

function OnVehCreated(playerid, oid, pid, model, color1, color2, Float:x, Float:y, Float:z, Float:a)
{
	new i = Iter_Free(PVehicles);
	new price = GetVehicleCost(model);
	pvData[i][cID] = cache_insert_id();
	pvData[i][cOwner] = pid;
	pvData[i][cModel] = model;
	pvData[i][cColor1] = color1;
	pvData[i][cColor2] = color2;
	pvData[i][cPaintJob] = -1;
	pvData[i][cNeon] = 0;
	pvData[i][cTogNeon] = 0;
	pvData[i][cLocked] = 0;
	pvData[i][cInsu] = 3;
	pvData[i][cClaim] = 0;
	pvData[i][cClaimTime] = 0;
	pvData[i][cTicket] = 0;
	pvData[i][cPrice] = price;
	pvData[i][cHealth] = 1000;
	pvData[i][cFuel] = 100;
	format(pvData[i][cPlate], 16, "GP-None");
	pvData[i][cPlateTime] = 0;
	pvData[i][cPosX] = x;
	pvData[i][cPosY] = y;
	pvData[i][cPosZ] = z;
	pvData[i][cPosA] = a;
	pvData[i][cInt] = 0;
	pvData[i][cVw] = 0;
	pvData[i][cLumber] = -1;
	pvData[i][cMetal] = 0;
	pvData[i][cCoal] = 0;
	pvData[i][cProduct] = 0;
	pvData[i][cGasOil] = 0;
	pvData[i][cRent] = 0;
	pvData[i][cPark] = -1;
	pvData[i][cImpounded] = 0;
	for(new j = 0; j < 17; j++)
		pvData[i][cMod][j] = 0;
	for(new mod = 0; mod < 5; mod++)
	    pvData[i][cToyID][mod] = 0;
	Iter_Add(PVehicles, i);
	OnPlayerVehicleRespawn(i);

	Servers(playerid, "Anda telah membuat kendaraan kepada %s dengan (model=%d, color1=%d, color2=%d)", pData[oid][pName], model, color1, color2);
	return 1;
}

function OnVehBuyPV(playerid, pid, model, color1, color2, cost, Float:x, Float:y, Float:z, Float:a)
{
	new i = Iter_Free(PVehicles);
	pvData[i][cID] = cache_insert_id();
	pvData[i][cOwner] = pid;
	pvData[i][cModel] = model;
	pvData[i][cColor1] = color1;
	pvData[i][cColor2] = color2;
	pvData[i][cPaintJob] = -1;
	pvData[i][cNeon] = 0;
	pvData[i][cTogNeon] = 0;
	pvData[i][cLocked] = 0;
	pvData[i][cInsu] = 3;
	pvData[i][cClaim] = 0;
	pvData[i][cClaimTime] = 0;
	pvData[i][cTicket] = 0;
	pvData[i][cPrice] = cost;
	pvData[i][cHealth] = 1000;
	pvData[i][cFuel] = 100;
	format(pvData[i][cPlate], 16, "GP-None");
	pvData[i][cPlateTime] = 0;
	pvData[i][cPosX] = x;
	pvData[i][cPosY] = y;
	pvData[i][cPosZ] = z;
	pvData[i][cPosA] = a;
	pvData[i][cInt] = 0;
	pvData[i][cVw] = 0;
	pvData[i][cLumber] = -1;
	pvData[i][cMetal] = 0;
	pvData[i][cCoal] = 0;
	pvData[i][cProduct] = 0;
	pvData[i][cGasOil] = 0;
	pvData[i][cRent] = 0;
	pvData[i][cPark] = -1;
	pvData[i][cImpounded] = 0;
	for(new j = 0; j < 17; j++)
		pvData[i][cMod][j] = 0;
	for(new mod = 0; mod < 5; mod++)
	    pvData[i][cToyID][mod] = 0;
	Iter_Add(PVehicles, i);
	OnPlayerVehicleRespawn(i);

	Servers(playerid, "Anda telah membeli kendaraan seharga %s dengan model %s(%d)", FormatMoney(GetVehicleCost(model)), GetVehicleModelName(model), model);

	pData[playerid][pBuyPvModel] = 0;
	return 1;
}

function OnVehBuyVIPPV(playerid, pid, model, color1, color2, cost, Float:x, Float:y, Float:z, Float:a)
{
	new i = Iter_Free(PVehicles);
	pvData[i][cID] = cache_insert_id();
	pvData[i][cOwner] = pid;
	pvData[i][cModel] = model;
	pvData[i][cColor1] = color1;
	pvData[i][cColor2] = color2;
	pvData[i][cPaintJob] = -1;
	pvData[i][cNeon] = 0;
	pvData[i][cTogNeon] = 0;
	pvData[i][cLocked] = 0;
	pvData[i][cInsu] = 3;
	pvData[i][cClaim] = 0;
	pvData[i][cClaimTime] = 0;
	pvData[i][cTicket] = 0;
	pvData[i][cPrice] = cost;
	pvData[i][cHealth] = 1000;
	pvData[i][cFuel] = 100;
	format(pvData[i][cPlate], 16, "GP-None");
	pvData[i][cPlateTime] = 0;
	pvData[i][cPosX] = x;
	pvData[i][cPosY] = y;
	pvData[i][cPosZ] = z;
	pvData[i][cPosA] = a;
	pvData[i][cInt] = 0;
	pvData[i][cVw] = 0;
	pvData[i][cLumber] = -1;
	pvData[i][cMetal] = 0;
	pvData[i][cCoal] = 0;
	pvData[i][cProduct] = 0;
	pvData[i][cGasOil] = 0;
	pvData[i][cRent] = 0;
	pvData[i][cPark] = -1;
	pvData[i][cImpounded] = 0;
	for(new j = 0; j < 17; j++)
		pvData[i][cMod][j] = 0;
	for(new mod = 0; mod < 5; mod++)
	    pvData[i][cToyID][mod] = 0;
	Iter_Add(PVehicles, i);
	OnPlayerVehicleRespawn(i);

	Servers(playerid, "Anda telah membeli kendaraan VIP seharga %d gold dengan model %s(%d)", GetVipVehicleCost(model), GetVehicleModelName(model), model);

	return 1;
}

function OnVehRentPV(playerid, pid, model, color1, color2, cost, Float:x, Float:y, Float:z, Float:a, rental)
{
	new i = Iter_Free(PVehicles);
	pvData[i][cID] = cache_insert_id();
	pvData[i][cOwner] = pid;
	pvData[i][cModel] = model;
	pvData[i][cColor1] = color1;
	pvData[i][cColor2] = color2;
	pvData[i][cPaintJob] = -1;
	pvData[i][cNeon] = 0;
	pvData[i][cTogNeon] = 0;
	pvData[i][cLocked] = 0;
	pvData[i][cInsu] = 3;
	pvData[i][cClaim] = 0;
	pvData[i][cClaimTime] = 0;
	pvData[i][cTicket] = 0;
	pvData[i][cPrice] = cost;
	pvData[i][cHealth] = 1000;
	pvData[i][cFuel] = 100;
	format(pvData[i][cPlate], 16, "GP-None");
	pvData[i][cPlateTime] = 0;
	pvData[i][cPosX] = x;
	pvData[i][cPosY] = y;
	pvData[i][cPosZ] = z;
	pvData[i][cPosA] = a;
	pvData[i][cInt] = 0;
	pvData[i][cVw] = 0;
	pvData[i][cLumber] = -1;
	pvData[i][cMetal] = 0;
	pvData[i][cCoal] = 0;
	pvData[i][cProduct] = 0;
	pvData[i][cGasOil] = 0;
	pvData[i][cRent] = rental;
	pvData[i][cPark] = -1;
	pvData[i][cImpounded] = 0;
	for(new j = 0; j < 17; j++)
		pvData[i][cMod][j] = 0;
	for(new mod = 0; mod < 5; mod++)
	    pvData[i][cToyID][mod] = 0;
	pData[playerid][pRents] = pvData[i][cID];
	Iter_Add(PVehicles, i);
	OnPlayerVehicleRespawn(i);

	Servers(playerid, "Anda telah menyewa kendaraan %s(%d)", GetVehicleModelName(model), model);

	pData[playerid][pBuyPvModel] = 0;
	return 1;
}

function RespawnPV(vehicleid)
{
	SetVehicleToRespawn(vehicleid);
	SetValidVehicleHealth(vehicleid, 1000);
	SetVehicleFuel(vehicleid, 100);
	return 1;
}

// Private Vehicle Player System Commands
CMD:aeject(playerid, params[])
{
	if(pData[playerid][pAdmin] > 1)
		return Error(playerid, "Anda bukan Admin!");

	new vehicleid = GetPlayerVehicleID(playerid);
	if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		new otherid;
		if(sscanf(params, "u", otherid))
			return Usage(playerid, "/aeject [playerid id/name]");

		if(IsPlayerInVehicle(otherid, vehicleid))
		{
			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s telah menendang %s dari kendaraannya.", ReturnName(playerid));
			Servers(otherid, "{ff0000}%s {ffffff}telah menendang anda dari kendaraan", pData[playerid][pAdminname]);
			RemovePlayerFromVehicle(otherid);
		}
		else
		{
			Error(otherid, "Player/Target tidak berada didalam Kendaraan");
		}
	}
	else
	{
		Error(playerid, "Anda tidak berada didalam kendaraan");
	}
	return 1;
}

CMD:limitspeed(playerid, params[])
{
	if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		new Float:speed;
		if(sscanf(params, "f", speed))
			return Usage(playerid, "/limitspeed [speed - 0 to disable]");

		if(speed > 0.0)
		{
			Info(playerid, "Set Vehicle Limit Speed to %f", speed);
			SetVehicleSpeedCap(GetPlayerVehicleID(playerid), speed);
		}
		else if(speed < 1.0)
		{
			Info(playerid, "You disable this Vehicle Speed");
			DisableVehicleSpeedCap(GetPlayerVehicleID(playerid));
		}
	}
	return 1;
}

CMD:eject(playerid, params[])
{
	new vehicleid = GetPlayerVehicleID(playerid);
	if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		new otherid;
		if(sscanf(params, "u", otherid))
			return Usage(playerid, "/eject [playerid id/name]");

		if(IsPlayerInVehicle(otherid, vehicleid))
		{
			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s telah menendang %s dari kendaraannya.", ReturnName(playerid), ReturnName(otherid));
			Servers(otherid, "%s telah menendang anda dari kendaraan", pData[playerid][pName]);
			RemovePlayerFromVehicle(otherid);
		}
		else
		{
			Error(otherid, "Player/Target tidak berada didalam Kendaraan");
		}
	}
	else
	{
		Error(playerid, "Anda tidak berada didalam kendaraan");
	}
	return 1;
}

CMD:createpv(playerid, params[])
{
	if(pData[playerid][pAdmin] < 5)
		return PermissionError(playerid);

	new model, color1, color2, otherid;
	if(sscanf(params, "uddd", otherid, model, color1, color2)) return Usage(playerid, "/createpv [name/playerid] [model] [color1] [color2]");

	if(color1 < 0 || color1 > 255) { Error(playerid, "Color Number can't be below 0 or above 255 !"); return 1; }
	if(color2 < 0 || color2 > 255) { Error(playerid, "Color Number can't be below 0 or above 255 !"); return 1; }
	if(model < 400 || model > 611) { Error(playerid, "Vehicle Number can't be below 400 or above 611 !"); return 1; }
	if(otherid == INVALID_PLAYER_ID) return Error(playerid, "Invalid player ID!");
	new count = 0, limit = MAX_PLAYER_VEHICLE + GetPlayerMaxVehicle(otherid);
	foreach(new ii : PVehicles)
	{
		if(pvData[ii][cOwner] == pData[otherid][pID])
			count++;
	}
	if(count >= limit)
	{
		Error(playerid, "This player have too many vehicles, sell a vehicle first!");
		return 1;
	}
	new cQuery[1024];
	new Float:x,Float:y,Float:z, Float:a;
	GetPlayerPos(otherid,x,y,z);
	GetPlayerFacingAngle(otherid,a);
	mysql_format(g_SQL, cQuery, sizeof(cQuery), "INSERT INTO `vehicle` (`owner`, `model`, `color1`, `color2`, `x`, `y`, `z`, `a`) VALUES (%d, %d, %d, %d, '%f', '%f', '%f', '%f')", pData[otherid][pID], model, color1, color2, x, y, z, a);
	mysql_tquery(g_SQL, cQuery, "OnVehCreated", "ddddddffff", playerid, otherid, pData[otherid][pID], model, color1, color2, x, y, z, a);
	return 1;
}

CMD:deletepv(playerid, params[])
{
	if(pData[playerid][pAdmin] < 5)
		return PermissionError(playerid);

	new vehid;
	if(sscanf(params, "d", vehid)) return Usage(playerid, "/deletepv [vehid] | /mypv - for find vehid");
	if(vehid == INVALID_VEHICLE_ID) return Error(playerid, "Invalid id");

	foreach(new i : PVehicles)			
	{
		if(vehid == pvData[i][cVeh])
		{
			Servers(playerid, "Your deleted private vehicle id %d (database id: %d).", vehid, pvData[i][cID]);
			new query[128];
			mysql_format(g_SQL, query, sizeof(query), "DELETE FROM vehicle WHERE id = '%d'", pvData[i][cID]);
			mysql_tquery(g_SQL, query);
			for(new idx = 0; idx < 5; idx ++)
			{
			    if(pvData[i][cToyID][idx] != 0)
			    {
					DestroyDynamicObject(pvData[i][cToy][idx]);
				}
			}

			new zquery[300];
			for (new ai = 0; ai != MAX_CAR_STORAGE; ai ++)
			{
				CarStorage[i][ai][cItemExists] = false;
				CarStorage[i][ai][cItemModel] = 0;
				CarStorage[i][ai][cItemQuantity] = 0;
			}
			mysql_format(g_SQL, zquery, sizeof(zquery), "DELETE FROM `carstorage` WHERE `ID` = '%d'", pvData[i][cID]);
			mysql_tquery(g_SQL, zquery);

			pvData[i][cToyID][0] = 0;
			pvData[i][cToyID][1] = 0;
			pvData[i][cToyID][2] = 0;
			pvData[i][cToyID][3] = 0;
			pvData[i][cToyID][4] = 0;
			if(IsValidVehicle(pvData[i][cVeh])) DestroyVehicle(pvData[i][cVeh]);
			pvData[i][cVeh] = INVALID_VEHICLE_ID;
			Iter_SafeRemove(PVehicles, i, i);
		}
	}
	return 1;
}

CMD:pvlist(playerid, params[])
{
	if(pData[playerid][pAdmin] < 1)
		return PermissionError(playerid);

	new count = 0, created = 0;
	foreach(new i : PVehicles)
	{
		count++;
		if(IsValidVehicle(pvData[i][cVeh]))
		{
			created++;
		}
	}
	Info(playerid, "Foreach total: %d, Created: %d", count, created);
	return 1;
}

CMD:ainsu(playerid, params[])
{
    if(pData[playerid][pAdmin] < 3)
        return PermissionError(playerid);

    new otherid;
    if(sscanf(params, "u", otherid)) return Usage(playerid, "/ainsu [name/playerid]");
    if(otherid == INVALID_PLAYER_ID || !IsPlayerConnected(otherid)) return Error(playerid, "Invalid playerid");

    new bool:found = false, msg2[512];
    format(msg2, sizeof(msg2), "ID\tInsurance\tClaim Time\tTicket\n");
    foreach(new i : PVehicles)
    {
        if(pvData[i][cOwner] == pData[otherid][pID])
        {
            if(pvData[i][cClaimTime] != 0)
            {
                format(msg2, sizeof(msg2), "%s\t%d\t%s\t%s\t%s\n", msg2, pvData[i][cVeh], GetVehicleModelName(pvData[i][cModel]), pvData[i][cVeh], pvData[i][cInsu], ConvertTimestamp(Timestamp:pvData[i][cClaimTime]), FormatMoney(pvData[i][cTicket]));
                found = true;
            }
            else
            {
                format(msg2, sizeof(msg2), "%s\t%d\t%s\tClaimed\t%s\n", msg2, pvData[i][cVeh], GetVehicleModelName(pvData[i][cModel]), pvData[i][cVeh], pvData[i][cInsu], FormatMoney(pvData[i][cTicket]));
                found = true;
            }
        }
    }
    if(found)
        ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "{7fffd4}Nexus{FFFFFF} - Insurance Vehicles", msg2, "Close", "");
    else
        ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "{7fffd4}Nexus{FFFFFF} - Insurance Vehicles", ""YELLOW_E"This Player Doesn't Have a Vehicle", "Close", "");
    return 1;
}

CMD:aveh(playerid, params[])
{
	if(pData[playerid][pAdmin] < 1)
		return PermissionError(playerid);

	new vehicleid = GetNearestVehicleToPlayer(playerid, 5.0, false);

	if(vehicleid == INVALID_VEHICLE_ID)
		return Error(playerid, "Kamu tidak berada didekat Kendaraan apapun.");
	
	Servers(playerid, "Vehicle ID near on you id: %d (Model: %s(%d))", vehicleid, GetVehicleName(vehicleid), GetVehicleModel(vehicleid));
	return 1;
}

CMD:sendcar(playerid, params[])
{
    if(pData[playerid][pAdmin] < 1)
        return PermissionError(playerid);
    
    new otherid, vehid, Float:x, Float:y, Float:z;
    if(sscanf(params, "ud", otherid, vehid)) return Usage(playerid, "/sendcar [Player Id/Name] [Id Vehicle] | /mypv [Player Id/Name ] - For Find Id Vehicle");
    
    if(!IsPlayerConnected(otherid)) return Error(playerid, "Player id not online!");
    if(!IsValidVehicle(vehid)) return Error(playerid, "Invalid veh id");
    
    GetPlayerPos(otherid, x, y, z);
    SetVehiclePos(vehid, x, y, z+0.5);
    SetVehicleVirtualWorld(vehid, GetPlayerVirtualWorld(otherid));
    LinkVehicleToInterior(vehid, GetPlayerInterior(otherid));
    Servers(playerid, "VEHICLE: "WHITE_E"Your has send vehicle id %d to player %s(%d) | Location: %s.", vehid, pData[otherid][pName], otherid, GetLocation(x, y, z));
    return 1;
}

CMD:getcar(playerid, params[])
{
    if(pData[playerid][pAdmin] < 1)
        return PermissionError(playerid);
        
    new vehid, Float:posisiX, Float:posisiY, Float:posisiZ, Float:posisiA;
    if(sscanf(params, "d", vehid)) return Usage(playerid, "/getcar [Id Vehicle] | /mypv [Player Id/Name ] - For Find Id Vehicle");
    if(vehid == INVALID_VEHICLE_ID) return Error(playerid, "Invalid id");
    if(!IsValidVehicle(vehid)) return Error(playerid, "Invalid veh id");
    GetPlayerPos(playerid, posisiX, posisiY, posisiZ);
    GetPlayerFacingAngle(playerid, posisiA);
    Servers(playerid, "VEHICLE: "WHITE_E"Your get spawn vehicle to %s (vehicle id: %d).", GetLocation(posisiX, posisiY, posisiZ), vehid);
    SetVehiclePos(vehid, posisiX, posisiY, posisiZ+0.5);
    SetVehicleZAngle(vehid, posisiA);
    SetVehicleVirtualWorld(vehid, GetPlayerVirtualWorld(playerid));
    LinkVehicleToInterior(vehid, GetPlayerInterior(playerid));
    PutPlayerInVehicle(playerid, vehid, 0);
    return 1;
}

CMD:gotocar(playerid, params[])
{
    if(pData[playerid][pAdmin] < 1)
        return PermissionError(playerid);
        
    new vehid, Float:posisiX, Float:posisiY, Float:posisiZ;
    if(sscanf(params, "d", vehid)) return Usage(playerid, "/gotocar [Id Vehicle] | /mypv [Player Id/Name ] - For Find Id Vehicle");
    if(vehid == INVALID_VEHICLE_ID) return Error(playerid, "Invalid id");
    if(!IsValidVehicle(vehid)) return Error(playerid, "Invalid id");
    
    GetVehiclePos(vehid, posisiX, posisiY, posisiZ);
    Servers(playerid, "Your teleport to %s (vehicle id: %d).", GetLocation(posisiX, posisiY, posisiZ), vehid);
    SetPlayerPosition(playerid, posisiX, posisiY, posisiZ+3.0, 4.0, 0);
    return 1;
}

CMD:respawnveh(playerid, params[])
{
	if(pData[playerid][pAdmin] < 1)
		return PermissionError(playerid);

	new vehid, Float:posisiX, Float:posisiY, Float:posisiZ;
	if(sscanf(params, "d", vehid)) return Usage(playerid, "/respawnveh [vehid] | /mypv - for find vehid");
	if(vehid == INVALID_VEHICLE_ID) return Error(playerid, "Invalid id");
	if(!IsValidVehicle(vehid)) return Error(playerid, "Invalid id");
	GetVehiclePos(vehid, posisiX, posisiY, posisiZ);
	if(IsVehicleEmpty(vehid))
	{
		SetTimerEx("RespawnPV", 3000, false, "d", vehid);
		Servers(playerid, "Your respawned vehicle location %s (vehicle id: %d).", GetLocation(posisiX, posisiY, posisiZ), vehid);
	}
	else Error(playerid, "This Vehicle in used by someone.");
	return 1;
}

CMD:mypv(playerid, params[])
{
	if(pData[playerid][pAdmin] < 3)
		return PermissionError(playerid);

	new otherid;
	if(sscanf(params, "u", otherid)) return Usage(playerid, "/mypv [name/playerid]");
	if(otherid == INVALID_PLAYER_ID) return Error(playerid, "Invalid playerid");

	if(!GetOwnedVeh(otherid)) return ErrorMsg(playerid, ""YELLOW_E"You Don't Have a Vehicle");
	new vid, _tmpstring[1000], count = GetOwnedVeh(otherid), CMDSString[1000], status[1000], status1[1000], status2[1000];
	CMDSString = "";
	strcat(CMDSString,"ID\tModel [DATABASE ID]\tPLATE[EXPIRED]\t\tSTATUS\n",sizeof(CMDSString));
	Loop(itt, (count + 1), 1)
	{
	    vid = ReturnPlayerVehID(otherid, itt);
	    if(pvData[vid][cPark] != -1)
	    {
	        status = "Despawned";
	    }
	    else if(pvData[vid][cClaim] != 0)
	    {
	        status = "Despawned";
	    }                                
	    // else if(pvData[vid][cImpounded] != 0)
	    // {
	    //     status = "Despawned";
	    // }  
	    else
	    {
	        format(status, sizeof(status), "%d", pvData[vid][cVeh]);
	    }
	    if(pvData[vid][cRent] != 0)
	    {
	        status1 = "{7fffd4}Rent";
	    }
	    else 
	    {
	        status1 = "{7fffd4}Owned";
	    }
	    if(pvData[vid][cPark] != -1)
	    {
	        status2 = "Garasi Kota";
	    }
	    else if(pvData[vid][cClaim] != 0)
	    {
	        status2 = "Insurance";
	    }                            
	    // else if(pvData[vid][cImpounded] != 0)
	    // {
	    //     status2 = "Officer Impound";
	    // } 
	    else
	    {
	        status2 = "Spawned";
	    }
	    if(itt == count)
	    {
	        format(_tmpstring, sizeof(_tmpstring), "{ffffff}[%s]\t%s [%d]{ffffff}\t%s\t%s {ffffff}| %s\n", status, GetVehicleModelName(pvData[vid][cModel]), pvData[vid][cID], pvData[vid][cPlate], status1, status2);
	    }
	    else format(_tmpstring, sizeof(_tmpstring), "{ffffff}[%s]\t%s [%d]{ffffff}\t%s\t\t%s {ffffff}| %s\n", status, GetVehicleModelName(pvData[vid][cModel]), pvData[vid][cID], pvData[vid][cPlate], status1, status2);
	    strcat(CMDSString, _tmpstring);
	}
	ShowPlayerDialog(playerid, DIALOG_MYVEH, DIALOG_STYLE_TABLIST_HEADERS, "{7fffd4}Nexus{ffffff} - Owned Vehicles", CMDSString, "Select", "Close");
	return 1;
}


CMD:mypvdayehtl(playerid, params[])
{
		if(!GetOwnedVeh(playerid)) return ErrorMsg(playerid, ""YELLOW_E"You Don't Have a Vehicle");
		new vid, _tmpstring[1000], count = GetOwnedVeh(playerid), CMDSString[1000], status[1000], status1[1000], status2[1000];
		CMDSString = "";
		strcat(CMDSString,"ID\tModel [DATABASE ID]\tPLATE[EXPIRED]\t\tSTATUS\n",sizeof(CMDSString));
		Loop(itt, (count + 1), 1)
		{
		    vid = ReturnPlayerVehID(playerid, itt);
		    if(pvData[vid][cPark] != -1)
		    {
		        status = "Despawned";
		    }
		    else if(pvData[vid][cClaim] != 0)
		    {
		        status = "Despawned";
		    }                                
		    // else if(pvData[vid][cImpounded] != 0)
		    // {
		    //     status = "Despawned";
		    // }  
		    else
		    {
		        format(status, sizeof(status), "%d", pvData[vid][cVeh]);
		    }
		    if(pvData[vid][cRent] != 0)
		    {
		        status1 = "{7fffd4}Rent";
		    }
		    else 
		    {
		        status1 = "{7fffd4}Owned";
		    }
		    if(pvData[vid][cPark] != -1)
		    {
		        status2 = "Garasi Kota";
		    }
		    else if(pvData[vid][cClaim] != 0)
		    {
		        status2 = "Insurance";
		    }                            
		    // else if(pvData[vid][cImpounded] != 0)
		    // {
		    //     status2 = "Officer Impound";
		    // } 
		    else
		    {
		        status2 = "Spawned";
		    }
		    if(itt == count)
		    {
		        format(_tmpstring, sizeof(_tmpstring), "{ffffff}[%s]\t%s [%d]{ffffff}\t%s\t%s {ffffff}| %s\n", status, GetVehicleModelName(pvData[vid][cModel]), pvData[vid][cID], pvData[vid][cPlate], status1, status2);
		    }
		    else format(_tmpstring, sizeof(_tmpstring), "{ffffff}[%s]\t%s [%d]{ffffff}\t%s\t\t%s {ffffff}| %s\n", status, GetVehicleModelName(pvData[vid][cModel]), pvData[vid][cID], pvData[vid][cPlate], status1, status2);
		    strcat(CMDSString, _tmpstring);
		}
		ShowPlayerDialog(playerid, DIALOG_MYVEH, DIALOG_STYLE_TABLIST_HEADERS, "{7fffd4}Nexus{ffffff} - Owned Vehicles", CMDSString, "Select", "Close");
		return 1;
}

CMD:light(playerid, params[])
{
	new vehicleid = GetPlayerVehicleID(playerid);
	if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{	
		if(!IsEngineVehicle(vehicleid))
			return ErrorMsg(playerid, "Kamu tidak berada didalam kendaraan.");
		
		switch(GetLightStatus(vehicleid))
		{
			case false:
			{
				SwitchVehicleLight(vehicleid, true);
				ShowDiplay(playerid, "Vehicle Lights", "lights ~g~On", 4);
				/*PlayerTextDrawColor(playerid, SPEEDOFIVEM[playerid][58], 1370746111);
				PlayerTextDrawColor(playerid, SPEEDOFIVEM[playerid][59], 1370746111);
				PlayerTextDrawColor(playerid, SPEEDOFIVEM[playerid][60], 1370746111);
				PlayerTextDrawColor(playerid, SPEEDOFIVEM[playerid][60], 1370746111);
				PlayerTextDrawColor(playerid, SPEEDOFIVEM[playerid][61], 1370746111);
				PlayerTextDrawColor(playerid, SPEEDOFIVEM[playerid][62], 1370746111);*/
			}
			case true:
			{
				SwitchVehicleLight(vehicleid, false);
				ShowDiplay(playerid, "Vehicle Lights", "lights ~r~Off", 4);
				/*PlayerTextDrawColor(playerid, SPEEDOFIVEM[playerid][58], -1);
				PlayerTextDrawColor(playerid, SPEEDOFIVEM[playerid][59], -1);
				PlayerTextDrawColor(playerid, SPEEDOFIVEM[playerid][60], -1);
				PlayerTextDrawColor(playerid, SPEEDOFIVEM[playerid][60], -1);
				PlayerTextDrawColor(playerid, SPEEDOFIVEM[playerid][61], -1);
				PlayerTextDrawColor(playerid, SPEEDOFIVEM[playerid][62], -1);*/
			}
		}
	}
	else return ErrorMsg(playerid, "Anda harus mengendarai kendaraan!");
	return 1;
}

CMD:hood(playerid, params[])
{
    new vehicleid = GetNearestVehicleToPlayer(playerid, 3.5, false);

    if(vehicleid == INVALID_VEHICLE_ID)
       	return Error(playerid, "Kamu tidak berada didekat Kendaraan apapun.");

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    switch (GetHoodStatus(vehicleid))
    {
     	case false:
      	{
      		SwitchVehicleBonnet(vehicleid, true);
       		ShowDiplay(playerid, "Vehicle Hood", "Hood ~g~Open", 4);
       	}
       	case true:
       	{
       		SwitchVehicleBonnet(vehicleid, false);
       		ShowDiplay(playerid, "Vehicle Hood", "Hood ~r~Close", 4);
       	}
    }
	return 1;
}
CMD:trunk(playerid, params[])
{
	if(IsPlayerInAnyVehicle(playerid)) return Error(playerid, "Kamu harus keluar dari kendaraan.");

	new vehicleid = GetNearestVehicleToPlayer(playerid, 3.5, false);

	if(vehicleid == INVALID_VEHICLE_ID)
		return Error(playerid, "Kamu tidak berada didekat Kendaraan apapun.");

    if(!IsDoorVehicle(vehicleid))
        return Error(playerid, "Kendaraan ini tidak memiliki trunk.");

	switch (GetTrunkStatus(vehicleid))
	{
		case false:
		{
            if(AccountData[playerid][pInjured] == 1)  return ErrorMsg(playerid, "You injured at the moment.");  
            new id = -1;
            id = Vehicle_Nearest(playerid, 4.5);

            if (id != -1 && !IsPlayerInAnyVehicle(playerid))
            {
                if (VehicleData[id][cLocked])
                    return ErrorMsg(playerid, "Kendaraan terkunci.");
                                    
                Car_ShowTrunk(playerid, id);
                AccountData[playerid][pCar] = id;
                HideRadialVehicle(playerid);
            } 
            else ErrorMsg(playerid, "Kamu tidak berada didekat Kendaraan apapun."); 				
			SwitchVehicleBoot(vehicleid, true);
			ShowDiplay(playerid, "Vehicle Trunk", "Trunk ~g~Open", 4);
		}
		case true:
		{
			SwitchVehicleBoot(vehicleid, false);
			ShowDiplay(playerid, "Vehicle Trunk", "Trunk ~r~Close", 4);
		}
	}	
	return 1;
}

CMD:lock(playerid, params[])
{
	static
		carid = -1;

	if((carid = Vehicle_Nearest(playerid)) != -1)
	{
		if(Vehicle_IsOwner(playerid, carid))
		{
    		if(!pvData[carid][cLocked])
    		{
    			pvData[carid][cLocked] = 1;

				new Float:X, Float:Y, Float:Z;
				ShowDiplay(playerid, "Vehicle Key", "Key ~r~Lock", 4);
				GetPlayerPos(playerid, X, Y, Z);
				SwitchVehicleDoors(pvData[carid][cVeh], true);
			}
			else
			{
				pvData[carid][cLocked] = 0;
				new Float:X, Float:Y, Float:Z;
				ShowDiplay(playerid, "Vehicle Key", "Key ~g~UnLocked", 4);
				GetPlayerPos(playerid, X, Y, Z);
				SwitchVehicleDoors(pvData[carid][cVeh], false);
			}
		}
		else ErrorMsg(playerid, "Kamu tidak berada didekat Kendaraan apapun yang ingin anda kunci.");
	}
	return 1;
//	else Error(playerid, "Kamu tidak berada didekat Kendaraan apapun yang ingin anda kunci.");
}

CMD:neon(playerid, params[])
{
	new vehicleid = GetPlayerVehicleID(playerid);
	if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		if(!IsEngineVehicle(vehicleid))
			return Error(playerid, "Kamu tidak berada didalam kendaraan.");
		
		new carid = -1;
		if((carid = Vehicle_Nearest(playerid)) != -1)
		{
			if(Vehicle_IsOwner(playerid, carid))
			{
				if(pvData[carid][cTogNeon] == 0)
				{
					if(pvData[carid][cNeon] != 0)
					{
						SetVehicleNeonLights(pvData[carid][cVeh], true, pvData[carid][cNeon], 0);
						ShowDiplay(playerid, "Vehicle Neon", "Neon ~g~ON", 4);
						pvData[carid][cTogNeon] = 1;
					}
					else
					{
						SetVehicleNeonLights(pvData[carid][cVeh], false, pvData[carid][cNeon], 0);
						pvData[carid][cTogNeon] = 0;
					}
				}
				else
				{
					SetVehicleNeonLights(pvData[carid][cVeh], false, pvData[carid][cNeon], 0);
					ShowDiplay(playerid, "Vehicle Neon", "Neon ~r~OFF", 4);
					pvData[carid][cTogNeon] = 0;
				}
			}
		}
	}
	else return Error(playerid, "Anda harus mengendarai kendaraan!");
	return 1;
}

CMD:engine(playerid, params[])
{
	new vehicleid = GetPlayerVehicleID(playerid);
	if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{	
		if(!IsEngineVehicle(vehicleid))
			return Error(playerid, "Kamu tidak berada didalam kendaraan.");
		
		if(GetEngineStatus(vehicleid))
		{
			EngineStatus(playerid, vehicleid);
		}
		else
		{
			//Info(playerid, "Anda mencoba menyalakan mesin kendaraan..");
			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s mencoba menghidupkan mesin kendaraan %s.", GetName(playerid), GetVehicleNameByVehicle(GetPlayerVehicleID(playerid)));
			ShowDiplay(playerid, "Vehicle Engine", "Menyalakan Mesin", 4);
			SetTimerEx("EngineStatus", 3000, false, "id", playerid, vehicleid);
		}
	}
	else return Error(playerid, "Anda harus mengendarai kendaraan!");
	return 1;
}

GetOwnedVeh(playerid)
{
	new tmpcount;
	foreach(new vid : PVehicles)
	{
	    if(pvData[vid][cOwner] == pData[playerid][pID])
	    {
     		tmpcount++;
		}
	}
	return tmpcount;
}	

ReturnPlayerVehID(playerid, hslot)
{
	new tmpcount;
	if(hslot < 1 && hslot > MAX_PLAYER_VEHICLE) return -1;
	foreach(new vid : PVehicles)
	{
	    if(pvData[vid][cOwner] == pData[playerid][pID])
	    {
     		tmpcount++;
       		if(tmpcount == hslot)
       		{
        		return vid;
  			}
	    }
	}
	return -1;
}

stock GetNearestVehicle2(playerid, Float:radius = 4.5 )
{
	static
	    Float:fX,
	    Float:fY,
	    Float:fZ;

	foreach(new i : Vehicle) if (IsValidVehicle(i) && GetVehiclePos(i, fX, fY, fZ))
	{
	    if (IsPlayerInRangeOfPoint(playerid, radius, fX, fY, fZ)) return i;
	}
	return INVALID_VEHICLE_ID;
}

CMD:givepv(playerid, params[])
{
	new vehid, otherid;
	if(sscanf(params, "ud", otherid, vehid)) return Usage(playerid, "/givepv [ Id Player/ Name ] [Id Vehicle] | /mypv - For Check Your Id Vehicle"); 
	if(vehid == INVALID_VEHICLE_ID) return Error(playerid, "Invalid id");

	if(!IsPlayerConnected(otherid) || !NearPlayer(playerid, otherid, 4.0))
		return Error(playerid, "The specified player is disconnected or not near you.");
	
/*if((vehid = Vehicle_Nearest(playerid)) != -1)
{
	if(Vehicle_IsOwner(playerid, vehid))
	{
		if(!pvData[vehid][cLocked])
		{
			pvData[vehid][cLocked] = 1;

			InfoTD_MSG(playerid, 4000, "You have ~r~locked~w~ the vehicle!");
			PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);

			SwitchVehicleDoors(pvData[vehid][cVeh], true);
		}
	}*/
	foreach(new i : PVehicles)
	{
		if(vehid == pvData[i][cVeh])
		{
			if(pvData[i][cOwner] == pData[playerid][pID])
			{
				new nearid = GetNearestVehicleToPlayer(playerid, 5.0, false);
				if(vehid == nearid)
				{
					if(pvData[i][cRent] != 0) return Error(playerid, "You can't give rental vehicle!");
					Info(playerid, "Anda memberikan kendaraan %s(%d) anda kepada %s.", GetVehicleName(vehid), GetVehicleModel(vehid), ReturnName(otherid));
					Info(otherid, "%s Telah memberikan kendaraan %s(%d) kepada anda.(/mypv)", ReturnName(playerid), GetVehicleName(vehid), GetVehicleModel(vehid));
					pvData[i][cOwner] = pData[otherid][pID];
					new query[128];
					mysql_format(g_SQL, query, sizeof(query), "UPDATE vehicle SET owner='%d' WHERE id='%d'", pData[otherid][pID], pvData[i][cID]);
					mysql_tquery(g_SQL, query);

					new zquery[300];
					for (new ai = 0; ai != MAX_CAR_STORAGE; ai ++)
					{
						CarStorage[i][ai][cItemExists] = false;
						CarStorage[i][ai][cItemModel] = 0;
						CarStorage[i][ai][cItemQuantity] = 0;
					}
					format(zquery, sizeof(zquery), "UPDATE `carstorage` SET owner='%d' WHERE `ID` = '%d'", pData[otherid][pID], pvData[i][cID]);
					mysql_tquery(g_SQL, zquery);					
					return 1;
				}
				else return Error(playerid, "Anda harus berada di dekat kendaraan yang anda jual!");
			}
			else return Error(playerid, "ID kendaraan ini bukan punya mu! gunakan /v my(/mypv) untuk mencari ID.");
		}
	}
	return 1;
}

GetDistanceToCar(playerid, veh, Float: posX = 0.0, Float: posY = 0.0, Float: posZ = 0.0) {

	new
	Float: Floats[2][3];

	if(posX == 0.0 && posY == 0.0 && posZ == 0.0) {
		if(!IsPlayerInAnyVehicle(playerid)) GetPlayerPos(playerid, Floats[0][0], Floats[0][1], Floats[0][2]);
		else GetVehiclePos(GetPlayerVehicleID(playerid), Floats[0][0], Floats[0][1], Floats[0][2]);
	}
	else {
		Floats[0][0] = posX;
		Floats[0][1] = posY;
		Floats[0][2] = posZ;
	}
	GetVehiclePos(veh, Floats[1][0], Floats[1][1], Floats[1][2]);
	return floatround(floatsqroot((Floats[1][0] - Floats[0][0]) * (Floats[1][0] - Floats[0][0]) + (Floats[1][1] - Floats[0][1]) * (Floats[1][1] - Floats[0][1]) + (Floats[1][2] - Floats[0][2]) * (Floats[1][2] - Floats[0][2])));
}

GetClosestCar(playerid, exception = INVALID_VEHICLE_ID) 
{

	new
	Float: Distance,
	target = -1,
	Float: vPos[3];

	if(!IsPlayerInAnyVehicle(playerid)) GetPlayerPos(playerid, vPos[0], vPos[1], vPos[2]);
	else GetVehiclePos(GetPlayerVehicleID(playerid), vPos[0], vPos[1], vPos[2]);

	for(new v; v < MAX_VEHICLES; v++) if(GetVehicleModel(v) >= 400) 
	{
		if(v != exception && (target < 0 || Distance > GetDistanceToCar(playerid, v, vPos[0], vPos[1], vPos[2]))) 
		{
			target = v;
            Distance = GetDistanceToCar(playerid, v, vPos[0], vPos[1], vPos[2]); // Before the rewrite, we'd be running GetPlayerPos 2000 times...
        }
    }
    return target;
}

CMD:tow(playerid, params[]) 
{
	if(IsPlayerInAnyVehicle(playerid))
	{
		new carid = GetPlayerVehicleID(playerid);
		if(IsATowTruck(carid))
		{
			new closestcar = GetClosestCar(playerid, carid);

			if(GetDistanceToCar(playerid, closestcar) <= 8 && !IsTrailerAttachedToVehicle(carid)) 
			{
				/*for(new x;x<sizeof(SAGSVehicles);x++)
				{
					if(SAGSVehicles[x] == closestcar) return Error(playerid, "You cant tow faction vehicle.");
					Info(playerid, "You has towed the vehicle in trailer.");
					AttachTrailerToVehicle(closestcar, carid);
					return 1;
				}
				for(new xx;xx<sizeof(SAPDVehicles);xx++)
				{
					if(SAPDVehicles[xx] == closestcar) return Error(playerid, "You cant tow faction vehicle.");
					Info(playerid, "You has towed the vehicle in trailer.");
					AttachTrailerToVehicle(closestcar, carid);
					return 1;
				}
				for(new y;y<sizeof(SAMDVehicles);y++)
				{
					if(SAMDVehicles[y] == closestcar) return Error(playerid, "You cant tow faction vehicle.");
					Info(playerid, "You has towed the vehicle in trailer.");
					AttachTrailerToVehicle(closestcar, carid);
					return 1;
				}
				for(new yy;yy<sizeof(SANAVehicles);yy++)
				{
					if(SANAVehicles[yy] == closestcar) return Error(playerid, "You cant tow faction vehicle.");
					Info(playerid, "You has towed the vehicle in trailer.");
					AttachTrailerToVehicle(closestcar, carid);
					return 1;
				}*/
				Info(playerid, "You has towed the vehicle in trailer.");
				AttachTrailerToVehicle(closestcar, carid);
				return 1;
			}
		}
		else
		{
			Error(playerid, "Anda harus mengendarai Tow truck.");
			return 1;
		}
	}
	else
	{
		Error(playerid, "Anda harus mengendarai Tow truck.");
		return 1;
	}
	return 1;
}

CMD:untow(playerid, params[])
{
	if(IsPlayerInAnyVehicle(playerid))
	{
		if(IsTrailerAttachedToVehicle(GetPlayerVehicleID(playerid)))
		{
			Info(playerid, "You has untowed the vehicle trailer.");
			DetachTrailerFromVehicle(GetPlayerVehicleID(playerid));
		}
		else
		{
			Error(playerid, "Tow penderek kosong!");
		}
	}
	else
	{
		Error(playerid, "Anda harus mengendarai Tow truck.");
		return 1;
	}
	return 1;
}


CMD:buyplate(playerid, params[])
{
	if(!IsPlayerInRangeOfPoint(playerid, 3.0, 1073.0903,1785.2115,14.2375)) return Error(playerid, "Anda harus berada di SAPD!");
		
	new vehid;
	if(sscanf(params, "d", vehid)) return Usage(playerid, "/buyplate [vehid] | /v my(/mypv) - for find vehid");
	
	if(vehid == INVALID_VEHICLE_ID || !IsValidVehicle(vehid))
		return Error(playerid, "Invalid id");
			
	foreach(new i : PVehicles)
	{
		if(vehid == pvData[i][cVeh])
		{
			if(pvData[i][cOwner] == pData[playerid][pID])
			{
				if(GetMoney(playerid) < 500) return Error(playerid, "Anda butuh $500 untuk membeli Plate baru.");
				TakeMoney(playerid, 500);
				new rand = RandomEx(1111, 9999);
				format(pvData[i][cPlate], 32, "DP-%d-RP", rand);
				SetVehicleNumberPlate(pvData[i][cVeh], pvData[i][cPlate]);
				pvData[i][cPlateTime] = gettime() + (15 * 86400);
				Info(playerid, "Model: %s || New plate: %s || Plate Time: %s || Plate Price: $500", GetVehicleModelName(pvData[i][cModel]), pvData[i][cPlate], ConvertTimestamp(Timestamp:pvData[i][cPlateTime]));
			}
			else return Error(playerid, "ID kendaraan ini bukan punya mu! gunakan /mypv untuk mencari ID.");
		}
	}
	return 1;
}

CMD:buyinsu(playerid, params[])
{
	if(!IsPlayerInRangeOfPoint(playerid, 3.0, 1020.5152,-1953.6028,13.1335)) return Error(playerid, "Anda harus berada di Service Insurasi!");
		
	new vehid;
	if(sscanf(params, "d", vehid)) return Usage(playerid, "/buyinsu [vehid] | /v my(mypv) - for find vehid");
	if(vehid == INVALID_VEHICLE_ID) return Error(playerid, "Invalid id");
			
	foreach(new i : PVehicles)
	{
		if(vehid == pvData[i][cVeh])
		{
			if(pvData[i][cOwner] == pData[playerid][pID] && pvData[i][cClaim] == 0)
			{
				if(GetMoney(playerid) < 500) return Error(playerid, "Anda butuh $500 untuk membeli Insurance.");
				TakeMoney(playerid, 500);
				pvData[i][cInsu]++;
				Info(playerid, "Model: %s || Total Insurance: %d || Insurance Price: $500", GetVehicleModelName(pvData[i][cModel]), pvData[i][cInsu]);
			}
			else return Error(playerid, "ID kendaraan ini bukan punya mu! gunakan /v my(/mypv) untuk mencari ID.");
		}
	}
	return 1;
}

CMD:sellpv(playerid, params[])
{
	if(!IsPlayerInRangeOfPoint(playerid, 3.0, 1020.5152,-1953.6028,13.1335)) return Error(playerid, "Anda harus berada di Service Insurasi!");
	
	new vehid;
	if(sscanf(params, "d", vehid)) return Usage(playerid, "/sellpv [Id Vehicle] | /mypv - For Check Your Id Vehicle");
	if(vehid == INVALID_VEHICLE_ID) return Error(playerid, "Invalid id");
			
	foreach(new i : PVehicles)
	{
		if(vehid == pvData[i][cVeh])
		{
			if(pvData[i][cOwner] == pData[playerid][pID])
			{
				if(!IsValidVehicle(pvData[i][cVeh])) return Error(playerid, "Your vehicle is not spanwed!");
				if(pvData[i][cRent] != 0) return Error(playerid, "You can't sell rental vehicle!");
				new pay = pvData[i][cPrice] / 2;
				GiveMoney(playerid, pay);
				
				Info(playerid, "Anda menjual kendaraan model %s(%d) dengan seharga "LG_E"%s", GetVehicleName(vehid), GetVehicleModel(vehid), FormatMoney(pay));
				new query[128];
				mysql_format(g_SQL, query, sizeof(query), "DELETE FROM vehicle WHERE id = '%d'", pvData[i][cID]);
				mysql_tquery(g_SQL, query);
				if(IsValidVehicle(pvData[i][cVeh])) DestroyVehicle(pvData[i][cVeh]);
				pvData[i][cVeh] = INVALID_VEHICLE_ID;
				Iter_SafeRemove(PVehicles, i, i);
			}
			else return Error(playerid, "ID kendaraan ini bukan punya mu! gunakan /v my(/mypv) untuk mencari ID.");
		}
	}
	return 1;
}

CMD:payticket(playerid, params[])
{
	if(!IsPlayerInRangeOfPoint(playerid, 3.0, 1073.0903,1785.2115,14.2375)) return Error(playerid, "Anda harus berada di kantor SAPD!");
	
	new vehid;
	if(sscanf(params, "d", vehid))
		return Usage(playerid, "/payticket [vehid] | /v my(/mypv) - for find vehid");
		
	if(vehid == INVALID_VEHICLE_ID || !IsValidVehicle(vehid))
		return Error(playerid, "Invalid id");
		
	foreach(new i : PVehicles)
	{
		if(vehid == pvData[i][cVeh])
		{
			if(pvData[i][cOwner] == pData[playerid][pID])
			{
				new ticket = pvData[i][cTicket];
				
				if(ticket > GetMoney(playerid))
					return Error(playerid, "Not enough money! check your ticket in /v insu.");
					
				if(ticket > 0)
				{
					TakeMoney(playerid, ticket);
					pvData[i][cTicket] = 0;
					Info(playerid, "Anda telah berhasil membayar ticket tilang kendaraan %s(id: %d) sebesar ~r~%s", GetVehicleName(vehid), vehid, FormatMoney(ticket));
					return 1;
				}
			}
			else return Error(playerid, "Kendaraan ini bukan milik anda! /v my(/mypv) - for find vehid");
		}
	}
	return 1;
}


Dialog:RadioLink(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        if(!IsPlayerInAnyVehicle(playerid)) return Error(playerid, "You're not in vehicle.");
        SetVehicleRadio(GetPlayerVehicleID(playerid), inputtext);
    }
    return 1;
}

Dialog:RadioList(playerid, response, listitem, inputtext[]) 
{
    if (response) 
	{
        new url[128];
        format(url,sizeof(url),"%s",RadioStation[listitem][Link]);

        if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER) {
            SetVehicleRadio(GetPlayerVehicleID(playerid), url);
            SendCustomMessage(playerid,"RADIO","You've been set the radio to: "YELLOW_E"%s", inputtext);
            return 1;
        }
    }
    return 1;
}

CMD:vradio(playerid, params[])
{
	if(isnull(params)) 
	{
		Usage(playerid, "/vradio [listen/stop/url]");
		return 1;
	}
	if(IsABike(GetPlayerVehicleID(playerid))) return Error(playerid, "Bike does't have radio.");
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return Error(playerid, "You need to be driver to use this command.");

	if (!strcmp(params, "listen", true)) 
	{
		new output[1024];
		for (new i = 0; i < 34; i ++) {
			strcat(output, sprintf("%s\n", RadioStation[i][Name]));
		}
		Dialog_Show(playerid, RadioList, DIALOG_STYLE_LIST, "Radio List", output, "Select", "Close");
	} else if (!strcmp(params, "stop", true)) 
	{
		StopVehicleRadio(GetPlayerVehicleID(playerid));
		SendCustomMessage(playerid, "RADIO", "You've been stopped vehicle radio.");
	} 
	else if (!strcmp(params, "url", true)) 
	{
		Dialog_Show(playerid, RadioLink, DIALOG_STYLE_INPUT, "Insert Inputtext", "Masukkan Nama radio yang akan di dengar:", "Play", "Close");
	} else Usage(playerid, "/vradio [listen/stop/url]");

	return 1;
}