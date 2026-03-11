CreateCheckPointTukangKayu()
{
	new str[250];
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Tebang");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -552.5690,-166.8710,78.4063, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Tebang");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -545.3589,-166.1390,78.4063, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Tebang");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -535.6589,-165.0362,78.4063, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Tebang");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -527.8782,-157.9109,77.5168, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Tebang");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -532.6939,-157.7866,77.6926, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Tebang");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -544.9431,-158.0317,77.8213, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);


  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Rapihkan Kayu");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -533.8721,-182.9907,79.0046, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Rapihkan Kayu");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -533.8743,-176.0377,78.9846, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Rapihkan Kayu");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -539.8812,-176.0185,78.9846, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Rapihkan Kayu");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -539.8749,-183.1162,79.0046, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Rapihkan Kayu");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -546.3734,-183.0134,78.9946, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Rapihkan Kayu");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -546.3726,-176.0849,78.9746, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Rapihkan Kayu");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -552.3727,-176.1035,78.9746, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Rapihkan Kayu");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -552.3723,-183.0845,78.9946, 2.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
}

Function:potongkayu(playerid)
{
    Inventory_Add(playerid, "Kayu Potongan", 1463, RandomEx(1,3));
	Inventory_Add(playerid, "Material", 1158, RandomEx(2,3));
	pData[playerid][pBladder] += 1;
	return 1;
}

Function:proseskayu(playerid)
{	
	Inventory_Add(playerid, "Kayu Kemas", 1271, 5);
	Inventory_Remove(playerid, "Kayu Potongan", 5);
	return 1;
}

CMD:potongkayuday(playerid, params[])
{
	if(pData[playerid][pDutyLumberJack] == 0) return ErrorMsg(playerid, "You haven't taken the job from Mr. Embas!");
	if(Inventory_Count(playerid, "Kayu Potongan") == 100) return ErrorMsg(playerid, "Anda sudah membawa 100 Kayu Kemas");
    if(pData[playerid][pProgress] == 0)
    {	
		ShowProgressbar(playerid, "memotong kayu..", 5);
		ApplyAnimation(playerid,"CHAINSAW","CSAW_G", 4.1, 1, 1, 1, 1, 0, 1);
		SetTimerEx("potongkayu", 5000, false, "dd", playerid); 
		SetPlayerAttachedObject(playerid, 3, 341, 6, 0.000000, -0.025000, 0.066000, 0.000000, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000);	
	}	
	return 1;
}


CMD:proseskayuday(playerid, params[])
{
	if(pData[playerid][pDutyLumberJack] == 0) return ErrorMsg(playerid, "You haven't taken the job from Mr. Embas!");
    if(Inventory_Count(playerid, "Kayu Potongan") < 4) return ErrorMsg(playerid, "Anda tidak memiliki 5 kayu pocong");
	if(Inventory_Count(playerid, "Kayu Kemas") == 100) return ErrorMsg(playerid, "Anda sudah membawa 100 Kayu Kemas");
    if(pData[playerid][pProgress] == 0)
    {
		ShowProgressbar(playerid, "Memproses kayu potong..", 10);
		SetTimerEx("proseskayu", 10000, false, "dd", playerid); 
		ApplyAnimation(playerid,"INT_HOUSE","wash_up", 4.1, 1, 1, 1, 1, 0, 1);
	}	
	return 1;
}