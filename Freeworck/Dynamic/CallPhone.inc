#define MAX_CALLPHONE 50

enum E_CALLPHONE
{
    //Save Database
    Float:ccPosX,
    Float:ccPosY,
    Float:ccPosZ,
    Float:ccPosRX,
    Float:ccPosRY,
    Float:ccPosRZ,
    ccInterior,
    ccWorld,

    //Not Saving Database
    ccPickup,
    ccObjectID,
    Text3D:ccLabel
}
new CallPhone[MAX_CALLPHONE][E_CALLPHONE];
new Iterator:CallPhone<MAX_CALLPHONE>;

//------------------Stock In Here------------------//

CallPhoneRefresh(id)
{
	if(id != -1)
	{		
		if(IsValidDynamic3DTextLabel(CallPhone[id][ccLabel]))
            DestroyDynamic3DTextLabel(CallPhone[id][ccLabel]);

		if(IsValidDynamicObject(CallPhone[id][ccObjectID]))
			DestroyDynamicObject(CallPhone[id][ccObjectID]);

        if(IsValidDynamicPickup(CallPhone[id][ccPickup]))
            DestroyDynamicPickup(CallPhone[id][ccPickup]);

        new tstr[218];
		format(tstr, sizeof(tstr), ""YELLOW_E"[ID: %d]\n"WHITE_E"Use '/payphone' for call", id);
		CallPhone[id][ccLabel] = CreateDynamic3DTextLabel(tstr, COLOR_WHITE, CallPhone[id][ccPosX], CallPhone[id][ccPosY], CallPhone[id][ccPosZ], 5.0);
        CallPhone[id][ccObjectID] = CreateDynamicObject(1216, CallPhone[id][ccPosX], CallPhone[id][ccPosY], CallPhone[id][ccPosZ], CallPhone[id][ccPosRX], CallPhone[id][ccPosRY], CallPhone[id][ccPosRZ], CallPhone[id][ccWorld], CallPhone[id][ccInterior]);
        CallPhone[id][ccPickup] = CreateDynamicPickup(1239, 23, CallPhone[id][ccPosX], CallPhone[id][ccPosY]+0.2, CallPhone[id][ccPosZ]);
	}
}

Phone_BeingEdited(id)
{
	if(!Iter_Contains(CallPhone, id)) return 0;
	foreach(new i : Player) if(pData[i][EditingPhone] == id) return 1;
	return 0;
}

function LoadCallPhone()
{	
	static bid;

	new rows = cache_num_rows();
 	if(rows)
  	{
		for(new i; i < rows; i++)
		{
            cache_get_value_name_int(i, "id", bid);
			cache_get_value_name_float(i, "posx", CallPhone[bid][ccPosX]);
			cache_get_value_name_float(i, "posy", CallPhone[bid][ccPosY]);
			cache_get_value_name_float(i, "posz", CallPhone[bid][ccPosZ]);
			cache_get_value_name_float(i, "posrx", CallPhone[bid][ccPosRX]);
			cache_get_value_name_float(i, "posry", CallPhone[bid][ccPosRY]);
			cache_get_value_name_float(i, "posrz", CallPhone[bid][ccPosRZ]);
            cache_get_value_name_int(i, "interior", CallPhone[bid][ccInterior]);
            cache_get_value_name_int(i, "world", CallPhone[bid][ccWorld]);
			CallPhoneRefresh(bid);
			Iter_Add(CallPhone, bid);
		}
		printf("[CALLPHONE] Number of Loaded: %d.", rows);
	}
}

Save_Payphone(id)
{
    new cQuery[518];
    format(cQuery, sizeof(cQuery), "UPDATE callphone SET posx='%f', posy='%f', posz='%f', posrx='%f', posry='%f', posrz='%f', interior='%d', world='%d' WHERE id='%d'",
    CallPhone[id][ccPosX], 
    CallPhone[id][ccPosY], 
    CallPhone[id][ccPosZ],
    CallPhone[id][ccPosRX],
    CallPhone[id][ccPosRY],
    CallPhone[id][ccPosRZ],
    CallPhone[id][ccInterior],
    CallPhone[id][ccWorld],
    id
    );
    return mysql_tquery(g_SQL, cQuery);
}

//----------------Function In Here----------------//


//----------------Command Public On Here----------------//
CMD:createphone(playerid, params[])
{
	if(pData[playerid][pAdmin] < 4)
		return PermissionError(playerid);
	
	new query[512];
	new phoneid = Iter_Free(CallPhone);

	if(phoneid == -1) return Error(playerid, "Can't add any more Park Point.");

	new Float: x, Float: y, Float: z;
 	GetPlayerPos(playerid, x, y, z);

 	CallPhone[phoneid][ccPosX] = x; 
 	CallPhone[phoneid][ccPosY] = y;
 	CallPhone[phoneid][ccPosZ] = z;
 	CallPhone[phoneid][ccPosRX] = CallPhone[phoneid][ccPosRY] = CallPhone[phoneid][ccPosRZ] = 0.0;
	CallPhone[phoneid][ccInterior] = GetPlayerInterior(playerid);
	CallPhone[phoneid][ccWorld] = GetPlayerVirtualWorld(playerid);

    CallPhoneRefresh(phoneid);
	
    Iter_Add(CallPhone, phoneid);

	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO callphone SET id='%d', posx='%f', posy='%f', posz='%f', interior='%d', world='%d'", phoneid, CallPhone[phoneid][ccPosX], CallPhone[phoneid][ccPosY], CallPhone[phoneid][ccPosZ], CallPhone[phoneid][ccInterior], CallPhone[phoneid][ccWorld]);
	mysql_tquery(g_SQL, query, "OnCallPhoneCreated", "i", phoneid);
	return 1;
}

function OnCallPhoneCreated(playerid, id)
{
	Save_Payphone(id);
	Servers(playerid, "You has created Phone Point id: %d.", id);
	return 1;
}

CMD:gotophone(playerid, params[])
{
	new id;
	if(pData[playerid][pAdmin] < 2)
        return PermissionError(playerid);
		
	if(sscanf(params, "d", id))
		return Usage(playerid, "/gotophone [id]");
	if(!Iter_Contains(CallPhone, id)) return Error(playerid, "That Phone ID is not exists");
	
	SetPlayerPos(playerid, CallPhone[id][ccPosX], CallPhone[id][ccPosY], CallPhone[id][ccPosZ]);
    SetPlayerInterior(playerid, CallPhone[id][ccInterior]);
    SetPlayerVirtualWorld(playerid, CallPhone[id][ccWorld]);
	Servers(playerid, "You has teleport to Phone ID %d", id);
	return 1;
}

CMD:deletephone(playerid, params[])
{
    if(pData[playerid][pAdmin] < 4)
		return PermissionError(playerid);
		
	new id, query[512];
	if(sscanf(params, "i", id)) return Usage(playerid, "/deletephone [id]");
	if(!Iter_Contains(CallPhone, id)) return Error(playerid, "Invalid Phone ID.");

    if(Phone_BeingEdited(id)) return Error(playerid, "Can't remove specified phone because its being edited.");
	
	DestroyDynamicObject(CallPhone[id][ccObjectID]);
	DestroyDynamic3DTextLabel(CallPhone[id][ccLabel]);
    DestroyDynamicPickup(CallPhone[id][ccPickup]);
	
	CallPhone[id][ccInterior] = CallPhone[id][ccWorld] = 0;
	CallPhone[id][ccObjectID] = -1;
	CallPhone[id][ccLabel] = Text3D: -1;
    CallPhone[id][ccPickup] = -1;
	Iter_Remove(CallPhone, id);
	
	mysql_format(g_SQL, query, sizeof(query), "DELETE FROM callphone WHERE ID=%d", id);
	mysql_tquery(g_SQL, query);
	SendAdminMessage(COLOR_RED, "Admin %s has deleted Phone ID %d", pData[playerid][pAdminname], id);
	return 1;
}

CMD:editphone(playerid, params[])
{
    if(pData[playerid][pAdmin] < 4)
		return PermissionError(playerid);
	
	if(pData[playerid][EditingPhone] != -1) return Error(playerid, "You're already editing.");

	new id;
	if(sscanf(params, "i", id)) return Usage(playerid, "/editphone [id]");
	if(!Iter_Contains(CallPhone, id)) return Error(playerid, "Invalid ID.");
	if(!IsPlayerInRangeOfPoint(playerid, 30.0, CallPhone[id][ccPosX], CallPhone[id][ccPosY], CallPhone[id][ccPosZ])) return Error(playerid, "You're not near the dynamic payphone you want to edit.");
	pData[playerid][EditingPhone] = id;
	EditDynamicObject(playerid, CallPhone[id][ccObjectID]);
	return 1;
}

CMD:payphone(playerid, params[])
{
	static
        ph;
	foreach(new wid : CallPhone)
	{
		if(IsPlayerInRangeOfPoint(playerid, 8.0, CallPhone[wid][ccPosX], CallPhone[wid][ccPosY], CallPhone[wid][ccPosZ]))
		{
			if(sscanf(params, "d", ph))
			{
				Usage(playerid, "/payphone [phone number] 933 - Taxi Call | 911 - SAPD Crime Call | 922 - SAMD Medic Call");
				foreach(new ii : Player)
				{	
					if(pData[ii][pMechDuty] == 1)
					{
						SendClientMessageEx(playerid, COLOR_GREEN, "Mekanik Duty: %s | PH: [%d]", ReturnName(ii), pData[ii][pPhone]);
					}
				}
				return 1;
			}
			if(ph == 911)
			{
				TakeMoney(playerid, 10);
				SetPlayerSpecialAction(playerid, SPECIAL_ACTION_USECELLPHONE);
				Info(playerid, "You are making a payphone, the fee is deducted by $1.0");

				if(pData[playerid][pCallTime] >= gettime())
					return Error(playerid, "You must wait %d seconds before sending another call.", pData[playerid][pCallTime] - gettime());
				
				new Float:x, Float:y, Float:z;
				GetPlayerPos(playerid, x, y, z);
				Info(playerid, "Warning: This number for emergency crime only! please wait for SAPD respon!");
				SendFactionMessage(1, COLOR_BLUE, "[EMERGENCY CALL] "WHITE_E"%s calling the emergency crime! Ph: ["GREEN_E"%d"WHITE_E"] | Location: %s", ReturnName(playerid), pData[playerid][pPhone], GetLocation(x, y, z));
			
				pData[playerid][pCallTime] = gettime() + 60;
			}
			if(ph == 922)
			{
				TakeMoney(playerid, 10);
				SetPlayerSpecialAction(playerid, SPECIAL_ACTION_USECELLPHONE);
				Info(playerid, "You are making a payphone, the fee is deducted by $10.0");

				if(pData[playerid][pCallTime] >= gettime())
					return Error(playerid, "You must wait %d seconds before sending another call.", pData[playerid][pCallTime] - gettime());
				
				new Float:x, Float:y, Float:z;
				GetPlayerPos(playerid, x, y, z);
				Info(playerid, "Warning: This number for emergency medical only! please wait for SAMD respon!");
				SendFactionMessage(3, COLOR_PINK2, "[EMERGENCY CALL] "WHITE_E"%s calling the emergency medical! Ph: ["GREEN_E"%d"WHITE_E"] | Location: %s", ReturnName(playerid), pData[playerid][pPhone], GetLocation(x, y, z));
			
				pData[playerid][pCallTime] = gettime() + 60;
			}
			if(ph == 933)
			{
				TakeMoney(playerid, 10);
				SetPlayerSpecialAction(playerid, SPECIAL_ACTION_USECELLPHONE);
				Info(playerid, "You are making a payphone, the fee is deducted by $10.0");

				if(pData[playerid][pCallTime] >= gettime())
					return Error(playerid, "You must wait %d seconds before sending another call.", pData[playerid][pCallTime] - gettime());
				
				new Float:x, Float:y, Float:z;
				GetPlayerPos(playerid, x, y, z);
				Info(playerid, "Your calling has sent to the taxi driver. please wait for respon!");
				pData[playerid][pCallTime] = gettime() + 60;
				foreach(new tx : Player)
				{
					if(pData[tx][pJob] == 1 || pData[tx][pJob2] == 1)
					{
						SendClientMessageEx(tx, COLOR_YELLOW, "[TAXI CALL] "WHITE_E"%s calling the taxi for order! Ph: ["GREEN_E"%d"WHITE_E"] | Location: %s", ReturnName(playerid), pData[playerid][pPhone], GetLocation(x, y, z));
					}
				}
			}
			if(ph == pData[playerid][pPhone]) return Error(playerid, "Nomor sedang sibuk!");
			foreach(new ii : Player)
			{
				if(pData[ii][pPhone] == ph)
				{
					if(pData[ii][IsLoggedIn] == false || !IsPlayerConnected(ii)) return Error(playerid, "This number is not actived!");

					if(pData[ii][pCall] == INVALID_PLAYER_ID)
					{
						TakeMoney(playerid, 10);
						SetPlayerSpecialAction(playerid, SPECIAL_ACTION_USECELLPHONE);
						Info(playerid, "You are making a payphone, the fee is deducted by $10.0");

						pData[playerid][pCall] = ii;
						
						SendClientMessageEx(playerid, COLOR_YELLOW, "[CELLPHONE to %d] "WHITE_E"phone begins to ring, please wait for answer!", ph);
						SendClientMessageEx(ii, COLOR_YELLOW, "[CELLPHONE form %d] "WHITE_E"Your phonecell is ringing, type '/p' to answer it!", pData[playerid][pPhone]);
						PlayerPlaySound(playerid, 3600, 0,0,0);
						PlayerPlaySound(ii, 6003, 0,0,0);
						SetPlayerSpecialAction(playerid, SPECIAL_ACTION_USECELLPHONE);
						SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, "* %s takes out a cellphone and calling someone.", ReturnName(playerid));
						return 1;
					}
					else
					{
						Error(playerid, "Nomor ini sedang sibuk.");
						return 1;
					}
				}
			}
		}
	}
	return 1;
}
