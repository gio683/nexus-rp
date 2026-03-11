// Toy System
enum toys_data
{
	toy_model,
	toy_bone,
	toy_status,
	Float:toy_x,
	Float:toy_y,
	Float:toy_z,
	Float:toy_rx,
	Float:toy_ry,
	Float:toy_rz,
	Float:toy_sx,
	Float:toy_sy,
	Float:toy_sz
}
new PlayerToys[MAX_PLAYERS][6][toys_data];


MySQL_LoadPlayerToys(playerid)
{
	new tstr[512];
	mysql_format(g_SQL, tstr, sizeof(tstr), "SELECT * FROM toys WHERE Owner='%s' LIMIT 1", AccountData[playerid][pName]);
	mysql_tquery(g_SQL, tstr, "LoadPlayerToys", "i", playerid);
}

Function:LoadPlayerToys(playerid)
{
	new rows = cache_num_rows();
	if(rows)
	{
		cache_get_value_name_int(0, "Slot0_Model", PlayerToys[playerid][0][toy_model]);
  		cache_get_value_name_int(0, "Slot0_Bone", PlayerToys[playerid][0][toy_bone]);
		cache_get_value_name_int(0, "Slot0_Status", PlayerToys[playerid][0][toy_status]);
  		cache_get_value_name_float(0, "Slot0_XPos", PlayerToys[playerid][0][toy_x]);
  		cache_get_value_name_float(0, "Slot0_YPos", PlayerToys[playerid][0][toy_y]);
  		cache_get_value_name_float(0, "Slot0_ZPos", PlayerToys[playerid][0][toy_z]);
  		cache_get_value_name_float(0, "Slot0_XRot", PlayerToys[playerid][0][toy_rx]);
  		cache_get_value_name_float(0, "Slot0_YRot", PlayerToys[playerid][0][toy_ry]);
  		cache_get_value_name_float(0, "Slot0_ZRot", PlayerToys[playerid][0][toy_rz]);
  		cache_get_value_name_float(0, "Slot0_XScale", PlayerToys[playerid][0][toy_sx]);
  		cache_get_value_name_float(0, "Slot0_YScale", PlayerToys[playerid][0][toy_sy]);
		cache_get_value_name_float(0, "Slot0_ZScale", PlayerToys[playerid][0][toy_sz]);
		
		cache_get_value_name_int(0, "Slot1_Model", PlayerToys[playerid][1][toy_model]);
  		cache_get_value_name_int(0, "Slot1_Bone", PlayerToys[playerid][1][toy_bone]);
		cache_get_value_name_int(0, "Slot1_Status", PlayerToys[playerid][1][toy_status]);
  		cache_get_value_name_float(0, "Slot1_XPos", PlayerToys[playerid][1][toy_x]);
  		cache_get_value_name_float(0, "Slot1_YPos", PlayerToys[playerid][1][toy_y]);
  		cache_get_value_name_float(0, "Slot1_ZPos", PlayerToys[playerid][1][toy_z]);
  		cache_get_value_name_float(0, "Slot1_XRot", PlayerToys[playerid][1][toy_rx]);
  		cache_get_value_name_float(0, "Slot1_YRot", PlayerToys[playerid][1][toy_ry]);
  		cache_get_value_name_float(0, "Slot1_ZRot", PlayerToys[playerid][1][toy_rz]);
  		cache_get_value_name_float(0, "Slot1_XScale", PlayerToys[playerid][1][toy_sx]);
  		cache_get_value_name_float(0, "Slot1_YScale", PlayerToys[playerid][1][toy_sy]);
		cache_get_value_name_float(0, "Slot1_ZScale", PlayerToys[playerid][1][toy_sz]);
		
		cache_get_value_name_int(0, "Slot2_Model", PlayerToys[playerid][2][toy_model]);
  		cache_get_value_name_int(0, "Slot2_Bone", PlayerToys[playerid][2][toy_bone]);
		cache_get_value_name_int(0, "Slot2_Status", PlayerToys[playerid][2][toy_status]);
  		cache_get_value_name_float(0, "Slot2_XPos", PlayerToys[playerid][2][toy_x]);
  		cache_get_value_name_float(0, "Slot2_YPos", PlayerToys[playerid][2][toy_y]);
  		cache_get_value_name_float(0, "Slot2_ZPos", PlayerToys[playerid][2][toy_z]);
  		cache_get_value_name_float(0, "Slot2_XRot", PlayerToys[playerid][2][toy_rx]);
  		cache_get_value_name_float(0, "Slot2_YRot", PlayerToys[playerid][2][toy_ry]);
  		cache_get_value_name_float(0, "Slot2_ZRot", PlayerToys[playerid][2][toy_rz]);
  		cache_get_value_name_float(0, "Slot2_XScale", PlayerToys[playerid][2][toy_sx]);
  		cache_get_value_name_float(0, "Slot2_YScale", PlayerToys[playerid][2][toy_sy]);
		cache_get_value_name_float(0, "Slot2_ZScale", PlayerToys[playerid][2][toy_sz]);
		
		cache_get_value_name_int(0, "Slot3_Model", PlayerToys[playerid][3][toy_model]);
  		cache_get_value_name_int(0, "Slot3_Bone", PlayerToys[playerid][3][toy_bone]);
		cache_get_value_name_int(0, "Slot3_Status", PlayerToys[playerid][3][toy_status]);
  		cache_get_value_name_float(0, "Slot3_XPos", PlayerToys[playerid][3][toy_x]);
  		cache_get_value_name_float(0, "Slot3_YPos", PlayerToys[playerid][3][toy_y]);
  		cache_get_value_name_float(0, "Slot3_ZPos", PlayerToys[playerid][3][toy_z]);
  		cache_get_value_name_float(0, "Slot3_XRot", PlayerToys[playerid][3][toy_rx]);
  		cache_get_value_name_float(0, "Slot3_YRot", PlayerToys[playerid][3][toy_ry]);
  		cache_get_value_name_float(0, "Slot3_ZRot", PlayerToys[playerid][3][toy_rz]);
  		cache_get_value_name_float(0, "Slot3_XScale", PlayerToys[playerid][3][toy_sx]);
  		cache_get_value_name_float(0, "Slot3_YScale", PlayerToys[playerid][3][toy_sy]);
		cache_get_value_name_float(0, "Slot3_ZScale", PlayerToys[playerid][3][toy_sz]);

		AttachPlayerToys(playerid); // Attach player Toys.
		printf("[Toys] Loaded: %s(%d)", AccountData[playerid][pName], playerid);
	}
	return 1;
}

MySQL_CreatePlayerToy(playerid)
{
	new query[512];
	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `toys` (`Owner`) VALUES ('%s');", AccountData[playerid][pName]);
	mysql_tquery(g_SQL, query);
	AccountData[playerid][pOnBuyToys] = true;

	for(new i = 0; i < 4; i++)
	{
		PlayerToys[playerid][i][toy_model] = 0;
		PlayerToys[playerid][i][toy_bone] = 1;
		PlayerToys[playerid][i][toy_status] = 1;
		PlayerToys[playerid][i][toy_x] = 0.0;
		PlayerToys[playerid][i][toy_y] = 0.0;
		PlayerToys[playerid][i][toy_z] = 0.0;
		PlayerToys[playerid][i][toy_rx] = 0.0;
		PlayerToys[playerid][i][toy_ry] = 0.0;
		PlayerToys[playerid][i][toy_rz] = 0.0;
		PlayerToys[playerid][i][toy_sx] = 1.0;
		PlayerToys[playerid][i][toy_sy] = 1.0;
		PlayerToys[playerid][i][toy_sz] = 1.0;
	}
}

AttachPlayerToys(playerid)
{
	if(PlayerToys[playerid][0][toy_model] != 0)
	{
		if(PlayerToys[playerid][0][toy_status] != 0)
		{
			SetPlayerAttachedObject(playerid,
			0,
			PlayerToys[playerid][0][toy_model],
			PlayerToys[playerid][0][toy_bone],
			PlayerToys[playerid][0][toy_x],
			PlayerToys[playerid][0][toy_y],
			PlayerToys[playerid][0][toy_z],
			PlayerToys[playerid][0][toy_rx],
			PlayerToys[playerid][0][toy_ry],
			PlayerToys[playerid][0][toy_rz],
			PlayerToys[playerid][0][toy_sx],
			PlayerToys[playerid][0][toy_sy],
			PlayerToys[playerid][0][toy_sz]);
		}
	}
	
	if(PlayerToys[playerid][1][toy_model] != 0)
	{
		if(PlayerToys[playerid][1][toy_status] != 0)
		{
			SetPlayerAttachedObject(playerid,
			1,
			PlayerToys[playerid][1][toy_model],
			PlayerToys[playerid][1][toy_bone],
			PlayerToys[playerid][1][toy_x],
			PlayerToys[playerid][1][toy_y],
			PlayerToys[playerid][1][toy_z],
			PlayerToys[playerid][1][toy_rx],
			PlayerToys[playerid][1][toy_ry],
			PlayerToys[playerid][1][toy_rz],
			PlayerToys[playerid][1][toy_sx],
			PlayerToys[playerid][1][toy_sy],
			PlayerToys[playerid][1][toy_sz]);
		}
	}
	
	if(PlayerToys[playerid][2][toy_model] != 0)
	{
		if(PlayerToys[playerid][2][toy_status] != 0)
		{
			SetPlayerAttachedObject(playerid,
			2,
			PlayerToys[playerid][2][toy_model],
			PlayerToys[playerid][2][toy_bone],
			PlayerToys[playerid][2][toy_x],
			PlayerToys[playerid][2][toy_y],
			PlayerToys[playerid][2][toy_z],
			PlayerToys[playerid][2][toy_rx],
			PlayerToys[playerid][2][toy_ry],
			PlayerToys[playerid][2][toy_rz],
			PlayerToys[playerid][2][toy_sx],
			PlayerToys[playerid][2][toy_sy],
			PlayerToys[playerid][2][toy_sz]);
		}
	}
	
	if(PlayerToys[playerid][3][toy_model] != 0)
	{
		if(PlayerToys[playerid][3][toy_status] != 0)
		{
			SetPlayerAttachedObject(playerid,
			3,
			PlayerToys[playerid][3][toy_model],
			PlayerToys[playerid][3][toy_bone],
			PlayerToys[playerid][3][toy_x],
			PlayerToys[playerid][3][toy_y],
			PlayerToys[playerid][3][toy_z],
			PlayerToys[playerid][3][toy_rx],
			PlayerToys[playerid][3][toy_ry],
			PlayerToys[playerid][3][toy_rz],
			PlayerToys[playerid][3][toy_sx],
			PlayerToys[playerid][3][toy_sy],
			PlayerToys[playerid][3][toy_sz]);
		}
	}
	
	return 1;
}

MySQL_SavePlayerToys(playerid)
{
	new line4[1600], lstr[1544];

	mysql_format(g_SQL, lstr, sizeof(lstr),
	"UPDATE `toys` SET `Slot0_Model` = '%i', `Slot0_Bone` = '%i', `Slot0_Status` = '%i', `Slot0_XPos` = '%.3f', `Slot0_YPos` = '%.3f', `Slot0_ZPos` = '%.3f', `Slot0_XRot` = '%.3f', `Slot0_YRot` = '%.3f', `Slot0_ZRot` = '%.3f', `Slot0_XScale` = '%.3f', `Slot0_YScale` = '%.3f', `Slot0_ZScale` = '%.3f',",
		PlayerToys[playerid][0][toy_model],
        PlayerToys[playerid][0][toy_bone],
		PlayerToys[playerid][0][toy_status],
        PlayerToys[playerid][0][toy_x],
        PlayerToys[playerid][0][toy_y],
        PlayerToys[playerid][0][toy_z],
        PlayerToys[playerid][0][toy_rx],
        PlayerToys[playerid][0][toy_ry],
        PlayerToys[playerid][0][toy_rz],
        PlayerToys[playerid][0][toy_sx],
        PlayerToys[playerid][0][toy_sy],
        PlayerToys[playerid][0][toy_sz]);
	strcat(line4, lstr);

	mysql_format(g_SQL, lstr, sizeof(lstr),
	" `Slot1_Model` = '%i', `Slot1_Bone` = '%i', `Slot1_Status` = '%i', `Slot1_XPos` = '%.3f', `Slot1_YPos` = '%.3f', `Slot1_ZPos` = '%.3f', `Slot1_XRot` = '%.3f', `Slot1_YRot` = '%.3f', `Slot1_ZRot` = '%.3f', `Slot1_XScale` = '%.3f', `Slot1_YScale` = '%.3f', `Slot1_ZScale` = '%.3f',",
		PlayerToys[playerid][1][toy_model],
        PlayerToys[playerid][1][toy_bone],
		PlayerToys[playerid][1][toy_status],
        PlayerToys[playerid][1][toy_x],
        PlayerToys[playerid][1][toy_y],
        PlayerToys[playerid][1][toy_z],
        PlayerToys[playerid][1][toy_rx],
        PlayerToys[playerid][1][toy_ry],
        PlayerToys[playerid][1][toy_rz],
        PlayerToys[playerid][1][toy_sx],
        PlayerToys[playerid][1][toy_sy],
        PlayerToys[playerid][1][toy_sz]);
  	strcat(line4, lstr);

    mysql_format(g_SQL, lstr, sizeof(lstr),
	" `Slot2_Model` = '%i', `Slot2_Bone` = '%i', `Slot2_Status` = '%i', `Slot2_XPos` = '%.3f', `Slot2_YPos` = '%.3f', `Slot2_ZPos` = '%.3f', `Slot2_XRot` = '%.3f', `Slot2_YRot` = '%.3f', `Slot2_ZRot` = '%.3f', `Slot2_XScale` = '%.3f', `Slot2_YScale` = '%.3f', `Slot2_ZScale` = '%.3f',",
		PlayerToys[playerid][2][toy_model],
        PlayerToys[playerid][2][toy_bone],
		PlayerToys[playerid][2][toy_status],
        PlayerToys[playerid][2][toy_x],
        PlayerToys[playerid][2][toy_y],
        PlayerToys[playerid][2][toy_z],
        PlayerToys[playerid][2][toy_rx],
        PlayerToys[playerid][2][toy_ry],
        PlayerToys[playerid][2][toy_rz],
        PlayerToys[playerid][2][toy_sx],
        PlayerToys[playerid][2][toy_sy],
        PlayerToys[playerid][2][toy_sz]);
  	strcat(line4, lstr);

    mysql_format(g_SQL, lstr, sizeof(lstr),
	" `Slot3_Model` = '%i', `Slot3_Bone` = '%i', `Slot3_Status` = '%i', `Slot3_XPos` = '%.3f', `Slot3_YPos` = '%.3f', `Slot3_ZPos` = '%.3f', `Slot3_XRot` = '%.3f', `Slot3_YRot` = '%.3f', `Slot3_ZRot` = '%.3f', `Slot3_XScale` = '%.3f', `Slot3_YScale` = '%.3f', `Slot3_ZScale` = '%.3f' WHERE `Owner` = '%s'",
		PlayerToys[playerid][3][toy_model],
        PlayerToys[playerid][3][toy_bone],
		PlayerToys[playerid][3][toy_status],
        PlayerToys[playerid][3][toy_x],
        PlayerToys[playerid][3][toy_y],
        PlayerToys[playerid][3][toy_z],
        PlayerToys[playerid][3][toy_rx],
        PlayerToys[playerid][3][toy_ry],
        PlayerToys[playerid][3][toy_rz],
        PlayerToys[playerid][3][toy_sx],
        PlayerToys[playerid][3][toy_sy],
        PlayerToys[playerid][3][toy_sz],
		AccountData[playerid][pName]);
  	strcat(line4, lstr);

	/*mysql_format(g_SQL, lstr, sizeof(lstr),
	" `Slot4_Model` = '%i', `Slot4_Bone` = '%i', `Slot4_Status` = '%i', `Slot4_XPos` = '%.3f', `Slot4_YPos` = '%.3f', `Slot4_ZPos` = '%.3f', `Slot4_XRot` = '%.3f', `Slot4_YRot` = '%.3f', `Slot4_ZRot` = '%.3f', `Slot4_XScale` = '%.3f', `Slot4_YScale` = '%.3f', `Slot4_ZScale` = '%.3f',",
		PlayerToys[playerid][4][toy_model],
        PlayerToys[playerid][4][toy_bone],
		PlayerToys[playerid][4][toy_status],
        PlayerToys[playerid][4][toy_x],
        PlayerToys[playerid][4][toy_y],
        PlayerToys[playerid][4][toy_z],
        PlayerToys[playerid][4][toy_rx],
        PlayerToys[playerid][4][toy_ry],
        PlayerToys[playerid][4][toy_rz],
        PlayerToys[playerid][4][toy_sx],
        PlayerToys[playerid][4][toy_sy],
        PlayerToys[playerid][4][toy_sz]);
  	strcat(line4, lstr);

	mysql_format(sqlcon, lstr, sizeof(lstr),
	" `Slot5_Model` = '%i', `Slot5_Bone` = '%i', `Slot5_Status` = '%i', `Slot5_XPos` = '%.3f', `Slot5_YPos` = '%.3f', `Slot5_ZPos` = '%.3f', `Slot5_XRot` = '%.3f', `Slot5_YRot` = '%.3f', `Slot5_ZRot` = '%.3f', `Slot5_XScale` = '%.3f', `Slot5_YScale` = '%.3f', `Slot5_ZScale` = '%.3f' WHERE `Owner` = '%s'",
		PlayerToys[playerid][5][toy_model],
        PlayerToys[playerid][5][toy_bone],
		PlayerToys[playerid][5][toy_status],
        PlayerToys[playerid][5][toy_x],
        PlayerToys[playerid][5][toy_y],
        PlayerToys[playerid][5][toy_z],
        PlayerToys[playerid][5][toy_rx],
        PlayerToys[playerid][5][toy_ry],
        PlayerToys[playerid][5][toy_rz],
        PlayerToys[playerid][5][toy_sx],
        PlayerToys[playerid][5][toy_sy],
        PlayerToys[playerid][5][toy_sz],
		AccountData[playerid][pName]);
  	strcat(line4, lstr);*/

    mysql_tquery(g_SQL, line4);
    return 1;
}

CMD:toys(playerid, params[])
{
	if(IsPlayerInAnyVehicle(playerid)) return ErrorMsg(playerid, "CMD ini hanya dapat digunakan diluar kendaraan!");
	if(AccountData[playerid][pSpawned] == false) return ErrorMsg(playerid, "Sistem Mendeteksi kamu tidak sedang login!");

	Dialog_Show(playerid, D_FASHION, DIALOG_STYLE_LIST, ""YELLOW""SERVER_NAME""WHITE" - Edit Toys", "{FFFFFF}Hat/Helmet\n{BABABA}Kacamata\n{FFFFFF}Aksesoris\n{BABABA}Tas/Koper", "Pilih", "Batal");
	return 1;
}

