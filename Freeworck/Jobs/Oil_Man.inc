enum E_MINYAK
{
    STREAMER_TAG_MAP_ICON:OlahMap
}
new MinyakArea[MAX_PLAYERS][E_MINYAK];

CreateCheckPointNambangMinyak()
{
	new str[150];
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Saring Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 245.9554,1435.1583,23.3703, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Saring Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 245.9404,1410.4113,23.3703, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Saring Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 245.9491,1385.8496,23.3703, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Saring Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 245.9520,1361.1824,23.3703, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);				

  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 267.1021,1366.4138,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 276.0147,1366.4136,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 271.8436,1371.1244,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 267.1106,1388.1152,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 276.0151,1388.1483,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 271.7975,1392.7133,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 286.6679,1397.9862,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 286.7048,1396.1743,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 286.6674,1390.1317,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 286.7076,1388.2010,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 286.6678,1382.2014,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 286.7061,1380.2324,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 286.6654,1374.7360,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 286.6953,1372.7306,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 286.6672,1366.6675,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 286.7064,1364.8593,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 286.6592,1359.6442,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 286.7076,1357.6288,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 286.6651,1351.8483,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 286.7079,1349.8446,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 286.6667,1345.4875,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 286.7080,1343.6483,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 286.6672,1338.7766,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 286.7059,1336.8816,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 276.0136,1344.5802,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 271.8786,1347.8354,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"ALT {ffffff}Ambil Minyak");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, 267.1110,1344.5775,10.5859, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	


}	

Function:Minyak1(playerid)
{
	Inventory_Add(playerid, "Minyak", 2969, RandomEx(1,3));
	return 1;
}

CMD:kerjaminyak1(playerid, params[])
{
	if(pData[playerid][pDutyMinyak] == 0) return ErrorMsg(playerid, "You haven't taken the job from Mr. Jack!");
	if(Inventory_Count(playerid, "Minyak") > 99)   return Error(playerid, "You can't bring much more!"); 
    if(pData[playerid][pProgress] == 0)
    {
		ShowProgressbar(playerid, "Mengambil Minyak..", 10);
		ApplyAnimation(playerid,"INT_HOUSE","wash_up",4.0, 1, 0, 0, 0, 0,1);	
		SetTimerEx("Minyak1", 10000, false, "dd", playerid); 
	}	
	return 1;
}


Function:Saringminyak(playerid)
{
    Inventory_Add(playerid, "Essence", 3015, 2);
    Inventory_Remove(playerid, "Minyak", 2);
    Inventory_Add(playerid, "Material", 1158, 1);
	return 1;
}


CMD:saringminyak(playerid, params[])
{
	if(pData[playerid][pDutyMinyak] == 0) return ErrorMsg(playerid, "You haven't taken the job from Mr. Jack!");
	if(Inventory_Count(playerid, "Minyak") < 2)   return Error(playerid, "You Dont item Minyak!"); 
    if(pData[playerid][pProgress] == 0)
    {	
		ShowProgressbar(playerid, "Mengolah Minyak..", 8);
		ApplyAnimation(playerid,"INT_HOUSE","wash_up",4.0, 1, 0, 0, 0, 0,1);
	    SetTimerEx("Saringminyak", 8000, false, "dd", playerid); 
	}    
	return 1;
}