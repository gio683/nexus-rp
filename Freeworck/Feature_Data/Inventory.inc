#include <YSI_Coding\y_hooks>
new PlayerText:INFOINVE[MAX_PLAYERS][22];
new PlayerText:INDEXINVE[MAX_PLAYERS][MAX_INVENTORY];
new PlayerText:GARISBAWH[MAX_PLAYERS][MAX_INVENTORY];
new PlayerText:MODELINVE[MAX_PLAYERS][MAX_INVENTORY];
new PlayerText:NAMEINVE[MAX_PLAYERS][MAX_INVENTORY];
new PlayerText:JUMLHBRANGINV[MAX_PLAYERS][MAX_INVENTORY];
new PlayerText:BERATINVE[MAX_PLAYERS][MAX_INVENTORY];

enum e_InventoryItems
{
	e_InventoryItem[32],
	e_InventoryModel,
	Float:e_InventoryWeight
};
//Tambahkan item
new const g_aInventoryItems[][e_InventoryItems] =
{
	//Equment
	{"Money", 1212, 0.0},
	{"Radio", 19942, 0.002},
	{"TollKit", 19627, 1.000},
	{"Botol Bekas", 1486, 0.005},
	{"Phone_Book", 18867, 0.015},
	{"Sampah", 1265, 0.015},
	{"Jerigen", 1650, 0.10},
	{"Obat_Stress", 1241, 0.050},
	{"Phone 15 Max", 18866, 0.300},
	{"Boombox", 2102, 0.100},
	{"Backpack", 3026, 0.150},
	{"Karcis Test", 2962, 0.0},

	//SAPD
	{"Tazer", 346, 0.001},
	{"Repair_Baja", 19627, 1.005},
	{"Repair", 19627, 1.000},
	{"Borgol", 19418, 0.100},

	//EMS
	{"Perban", 11736, 0.100},
	{"Medkit", 11738, 0.100},
	{"Medical", 11747, 0.100},
	{"Obat Stress", 1241, 0.050},

	//mancing
	{"Joran", 18632, 0.100},
	{"Umpan", 1485, 0.100},
	{"Pancingan", 18632, 1.000},
	{"Penyu", 1609, 0.055},
	{"Blue_Fish", 1604, 0.045},
	{"Nemo", 1599, 0.020},
	{"Ikan_Makarel", 19630, 0.030},
	{"FirstAid", 11738, 0.050},
	{"Ikan", 19630, 0.080},

	//makan dan minum
	{"Water", 2958, 0.010},
	{"Starling", 1455, 0.025},
	{"Chiken", 19847, 0.055},
	{"Roti", 19883, 0.02},
	{"Kebab", 2769, 0.050},
	{"Cappucino", 19835, 0.025},
	{"Snack", 2821, 0.015},
	{"Air_Mineral", 2647, 0.030},
	{"Milx_Max", 19570, 0.050},
	{"Ciki", 19565, 0.010},
	{"Jus", 1546, 0.020},
	{"Nasgor", 2663, 0.040},
	{"Steak", 19811, 0.100},
	{"Kopi", 19835, 0.020},

	//PEDAGANG
	{"Paket A", 2768, 0.200},
	{"Paket B", 19811, 0.300},
	{"Paket C", 19568, 0.400},
	{"Orange", 19574, 0.150},
	{"Baking Soda", 2821, 0.002},

	//dark work
	{"Dirty Money", 1212, 0.0},
	{"Painkiller", 1241, 0.002},
	{"Kanabis", 800, 0.225},
	{"Marijuana", 1578, 0.200},
	{"Lockpick", 11746, 0.105},
	{"Gold", 19941, 1.000},
	{"Asam_Muriatic", 19573, 0.020},
	{"Ephedrine", 19473, 0.100},
	{"Meth", 1579, 0.300},
	{"Vest", 19515, 0.355},
	{"Kevlar", 1242, 0.350},
    {"Knife", 335, 0.5},
    {"Katana", 339, 0.5},
    {"Colt 45", 346, 0.8},
    {"Silenced 9mm", 374, 0.8},
    {"Micro SMG", 352, 0.8},
    {"Sawn-off Shotgun", 350, 0.8},
    {"Desert Eagle", 348, 0.8},
    {"MP5", 353, 2.5},
    {"Shotgun", 349, 2.5},
    {"AK-47", 355, 2.3},
    {"M4", 356, 2.5},
    {"Rifle", 357, 2.5},
    {"Sniper", 358, 3.5},
    {"Chainsaw", 341, 5.5},
    {"Magazine", 2039, 2.5},

	//bahan jahit pakaian
	{"Pakaian", 2399, 0.050},
	{"Kain", 1642, 0.015},
	{"Thread", 2384, 0.005},
	{"Tali", 19087, 0.005},

	//pertanian
	{"Bibit Jagung", 1575, 0.010},
	{"Bibit Padi", 1575, 0.010},
	{"Bibit Cabai", 1575, 0.010},
	{"Bibit Garam", 1575, 0.010},
    {"Padi", 2912, 0.020},
    {"Jagung", 2912, 0.020},
    {"Cabai", 2912, 0.015},
	{"Sambal", 2912, 0.010},
	{"Tepung", 2912, 0.020},
	{"Gula", 2912, 0.020},
	{"Karung", 1550, 0.050},
    {"Garam", 2912, 0.030},
    {"Beras", 2912, 0.100},


	//JOB SAPI
	{"Daging", 2804, 0.250},
	{"Canned Milk", 19569, 0.100},
	{"Milk", 19570, 0.150},

	//PENAMBANG MINYAK
	{"Minyak", 2969, 0.100},
	{"Essence", 3015, 0.150},

	//PENAMBANG
	{"Stone", 905, 0.500},
	{"Washing Stone", 2936, 0.450},
	{"Emas", 16104, 0.350},
	{"Besi", 1519, 0.150},
	{"Component", 3096, 0.100},
	{"Material", 1158, 0.150},
	{"Berlian", 1559, 1.130},
	{"Tembaga", 11748, 0.350},

	//REYCLE
	{"Boxmats", 2912, 0.200},
	{"Kaca", 1649, 0.015},
	{"Plastik", 1264, 0.010},
	{"Karet", 19587, 0.050},
	{"Baja", 2040, 0.250},
	{"Aluminium", 19809, 0.300},

	//GOLD PANNING
	{"Gold Ore", 2936, 1.250},
	{"Silver Ore", 905, 1.100},

	//TUKANG AYAM
	{"Ayam Hidup", 16776, 0.650},
	{"Ayam Potong", 2806, 0.300},
	{"Ayam Cuci", 2805, 0.500},
	{"Ayam Kemas", 2768, 0.600},
	{"Wool", 19274, 0.005},

	//TUKANG KAYU
	{"Kayu Potongan", 1463, 0.750},
	{"Kayu Kemas", 1271, 0.650}
};
new InventoryOpen[MAX_PLAYERS];

Float:GetItemAllKG(playerid)
{
	new Float:totalkg;
	forex(inv, MAX_INVENTORY)
	{
		if (InventoryData[playerid][inv][invExists])
		{
			for (new i = 0; i < sizeof(g_aInventoryItems); i ++)
			{
				if(!strcmp(g_aInventoryItems[i][e_InventoryItem], InventoryData[playerid][inv][invItem], true))
				{
					totalkg += g_aInventoryItems[i][e_InventoryWeight] * InventoryData[playerid][inv][invQuantity];
				}
			}
		}
	}
	return totalkg;
}

// check nya masih ngasal ini
Float:GetItemKG(item[], Float:quantity)
{
	new Float:totalkg;
	for (new i = 0; i < sizeof(g_aInventoryItems); i ++)
	{
		if(!strcmp(g_aInventoryItems[i][e_InventoryItem], item, true))
		{
			totalkg += quantity * g_aInventoryItems[i][e_InventoryWeight];
		}
	}
	return totalkg;
}

Float:GetGItemKG(items[], Float:quantity)
{
	new Float:totalkg;
	for (new i = 0; i < sizeof(g_aInventoryItems); i ++)
	{
		if(!strcmp(g_aInventoryItems[i][e_InventoryItem], items, true))
		{
			totalkg += quantity * g_aInventoryItems[i][e_InventoryWeight];
		}
	}
	return totalkg;
}

Float:GetDropKG(itemid, Float:quantity)
{
	new Float:totalkg;
	for (new i = 0; i < sizeof(g_aInventoryItems); i ++)
	{
		if(!strcmp(g_aInventoryItems[i][e_InventoryItem], DroppedItems[itemid][droppedItem], true))
		{
			totalkg += quantity * g_aInventoryItems[i][e_InventoryWeight];
		}
	}
	return totalkg;
}

stock IsInventoryFull(playerid, items[], Float:quantity = 1.0)
{
    if(GetItemAllKG(playerid) + GetItemKG(items, quantity) > GetPlayerMaxInventory(playerid))
    {
        return 1;
    }
    return 0;
}

stock Float:GetInventorySpace(playerid)
{
	return GetItemAllKG(playerid) - GetPlayerMaxInventory(playerid);
}

stock Inventory_HasItem(playerid, item[])
{
	return (Inventory_GetItemID(playerid, item) != -1);
}

Float:GetPlayerMaxInventory(playerid)
{
	if(AccountData[playerid][pVip] == 0) return MAX_INVENTORY_KILLO;
	if(AccountData[playerid][pVip] == 1) return MAX_INVENTORY_KILLO + 20.0;
	if(AccountData[playerid][pVip] == 2) return MAX_INVENTORY_KILLO + 25.0;
	if(AccountData[playerid][pVip] == 3) return MAX_INVENTORY_KILLO + 35.0;
	if(AccountData[playerid][pVip] == 4) return MAX_INVENTORY_KILLO + 45.0;
	return MAX_INVENTORY_KILLO;
}

Float:GetVehicleItemAllKG(vehicleid)
{
	new Float:totalkg;
	forex(inv, MAX_CAR_STORAGE)
	{
		if (CarStorage[vehicleid][inv][cItemExists])
		{
			for (new i = 0; i < sizeof(g_aInventoryItems); i ++)
			{
				if(!strcmp(g_aInventoryItems[i][e_InventoryItem], CarStorage[vehicleid][inv][cItemName], true))
				{
					totalkg += g_aInventoryItems[i][e_InventoryWeight] * CarStorage[vehicleid][inv][cItemQuantity];
				}
			}
		}
	}
	return totalkg;
}

stock IsCarStorageFull(vehicleid, items[], quantity = 1)
{
	new Float:max_veh_killo = GetVehicleMaxKillo(GetVehicleModel(VehicleData[vehicleid][cVeh]));

    if((GetVehicleItemAllKG(vehicleid) + GetItemKG(items, quantity)) > max_veh_killo)
    {
        return 1;
    }
	else
	{
		return 0;
	}
}

stock Inventory_Clear(playerid)
{
	static
	    string[400];

	forex(i, MAX_INVENTORY)
	{
	    if (InventoryData[playerid][i][invExists])
	    {
	        InventoryData[playerid][i][invExists] = 0;
	        InventoryData[playerid][i][invModel] = 0;
	        InventoryData[playerid][i][invQuantity] = 0;
		}
	}
	mysql_format(g_SQL, string, sizeof(string), "DELETE FROM `inventory` WHERE `ID` = '%d'", AccountData[playerid][pID]);
	return mysql_tquery(g_SQL, string);
}

stock Inventory_GetItemID(playerid, item[])
{
	forex(i, MAX_INVENTORY)
	{
	    if (!InventoryData[playerid][i][invExists])
	        continue;

		if (!strcmp(InventoryData[playerid][i][invItem], item)) return i;
	}
	return -1;
}

stock Inventory_GetFreeID(playerid)
{
	if (Inventory_Items(playerid) >= 20)
		return -1;

	forex(i, MAX_INVENTORY)
	{
	    if (!InventoryData[playerid][i][invExists])
	        return i;
	}
	return -1;
}

stock Inventory_Items(playerid)
{
    new count;

    forex(i, MAX_INVENTORY) if (InventoryData[playerid][i][invExists]) {
        count++;
	}
	return count;
}

stock Inventory_Count(playerid, item[])
{
	new itemid = Inventory_GetItemID(playerid, item);

	if (itemid != -1)
	    return InventoryData[playerid][itemid][invQuantity];

	return 0;
}

stock PlayerHasItem(playerid, item[])
{
	return (Inventory_GetItemID(playerid, item) != -1);
}

stock Inventory_Set(playerid, item[], model, amount)
{
	new itemid = Inventory_GetItemID(playerid, item);

	if (itemid == -1 && amount > 0)
		Inventory_Add(playerid, item, model, amount);

	else if (amount > 0 && itemid != -1)
	    Inventory_SetQuantity(playerid, item, amount);

	else if (amount < 1 && itemid != -1)
	{
	    Inventory_Remove(playerid, item, -1);
	}

	return 1;
}

stock Inventory_SetQuantity(playerid, item[], quantity)
{
	new
	    itemid = Inventory_GetItemID(playerid, item),
	    string[128];

	if (itemid != -1)
	{
	    format(string, sizeof(string), "UPDATE `inventory` SET `invQuantity` = %d WHERE `ID` = '%d' AND `invID` = '%d'", quantity, AccountData[playerid][pID], InventoryData[playerid][itemid][invID]);
	    mysql_tquery(g_SQL, string);

	    InventoryData[playerid][itemid][invQuantity] = quantity;
	}
	return 1;
}

stock ResetInventoryTemp(playerid)
{
	InventoryTemp[playerid][iAmount] = 0;
	InventoryTemp[playerid][iHouseID] = -1;
	format(InventoryTemp[playerid][iItemName], 45, "_");
}

stock Inventory_Remove(playerid, item[], quantity = 1)
{

	new
		itemid = Inventory_GetItemID(playerid, item),
		string[300];

	if (itemid != -1)
	{
	    if (InventoryData[playerid][itemid][invQuantity] > 0)
	    {
	        InventoryData[playerid][itemid][invQuantity] -= quantity;
		}
		if (quantity == -1 || InventoryData[playerid][itemid][invQuantity] < 1)
		{
			ShowItemBox(playerid, item, sprintf("Removed_%dx", quantity), InventoryData[playerid][itemid][invModel], 3);
		    InventoryData[playerid][itemid][invExists] = false;
		    InventoryData[playerid][itemid][invModel] = 0;
		    InventoryData[playerid][itemid][invQuantity] = 0;
		    strpack(InventoryData[playerid][itemid][invItem], "", 32 char);

		    mysql_format(g_SQL, string, sizeof(string), "DELETE FROM `inventory` WHERE `ID` = '%d' AND `invID` = '%d'", AccountData[playerid][pID], InventoryData[playerid][itemid][invID]);
	        mysql_tquery(g_SQL, string);

		}
		else if (quantity != -1 && InventoryData[playerid][itemid][invQuantity] > 0)
		{
			ShowItemBox(playerid, item, sprintf("Removed_%dx", quantity), InventoryData[playerid][itemid][invModel], 3);

			mysql_format(g_SQL, string, sizeof(string), "UPDATE `inventory` SET `invQuantity` = `invQuantity` - %d WHERE `ID` = '%d' AND `invID` = '%d'", quantity, AccountData[playerid][pID], InventoryData[playerid][itemid][invID]);
            mysql_tquery(g_SQL, string);

		}

		return 1;
	}
	return 0;
}

stock Inventory_Add(playerid, item[], model, quantity = 1)
{
	new
		itemid = Inventory_GetItemID(playerid, item),
		string[300];

	if(GetItemAllKG(playerid) + GetItemKG(item, quantity) > GetPlayerMaxInventory(playerid)) return ErrorMsg(playerid, "Inventory mu sudah penuh");


	if (itemid == -1)
	{
	    itemid = Inventory_GetFreeID(playerid);

		ShowItemBox(playerid, item, sprintf("Recived_%dx", quantity), model, 3);
		if(itemid >= MAX_INVENTORY) return ErrorMsg(playerid, "Inventory mu sudah penuh");
	    if (itemid != -1)
	    {

	        InventoryData[playerid][itemid][invExists] = true;
	        InventoryData[playerid][itemid][invModel] = model;
	        InventoryData[playerid][itemid][invQuantity] = quantity;

	        strpack(InventoryData[playerid][itemid][invItem], item, 32 char);

			format(string, sizeof(string), "INSERT INTO `inventory` (`ID`, `invItem`, `invModel`, `invQuantity`) VALUES('%d', '%s', '%d', '%d')", AccountData[playerid][pID], item, model, quantity);
			mysql_tquery(g_SQL, string, "OnInventoryAdd", "dd", playerid, itemid);
	        return itemid;
		}
		return -1;
	}
	else
	{
		ShowItemBox(playerid, item, sprintf("Recived_%dx", quantity), model, 3);

	    format(string, sizeof(string), "UPDATE `inventory` SET `invQuantity` = `invQuantity` + %d WHERE `ID` = '%d' AND `invID` = '%d'", quantity, AccountData[playerid][pID], InventoryData[playerid][itemid][invID]);
	    mysql_tquery(g_SQL, string);

	    InventoryData[playerid][itemid][invQuantity] += quantity;
	}
	return itemid;
}

function OnInventoryAdd(playerid, itemid)
{
	InventoryData[playerid][itemid][invID] = cache_insert_id();
	return 1;
}

function LoadPlayerItems(playerid)
{
	new name[128];
	new count = cache_num_rows();
	if(count > 0)
	{
	    forex(i, count)
	    {
	        InventoryData[playerid][i][invExists] = true;

	        cache_get_value_name_int(i, "invID", InventoryData[playerid][i][invID]);
	        cache_get_value_name_int(i, "invModel", InventoryData[playerid][i][invModel]);
	        cache_get_value_name_int(i, "invQuantity", InventoryData[playerid][i][invQuantity]);

	        cache_get_value_name(i, "invItem", name);

			strpack(InventoryData[playerid][i][invItem], name, 32 char);
		}
	}
	return 1;
}

CMD:setitem(playerid, params[])
{
	new
	    userid,
		item[32],
		amount,
		dc[10000];

	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "Kamu belum login.");

	if (CheckAdmin(playerid, 8))
	    return ErrorMsg(playerid, "Anda tidak bisa akses perintah ini!");

	if (sscanf(params, "uds[32]", userid, amount, item))
	    return SyntaxMsg(playerid, "/setitem [playerid/PartOfName] [amount] [item name]");

	if(GetItemAllKG(userid) + GetItemKG(item, amount) > GetPlayerMaxInventory(userid)) return ErrorMsg(playerid, "Inventory mu sudah penuh");

	for (new i = 0; i < sizeof(g_aInventoryItems); i ++) if (!strcmp(g_aInventoryItems[i][e_InventoryItem], item, true))
	{
	    format(dc, sizeof(dc),  "```[AdmCmd] %s {C6E2FF}menetapkan %s milik %s dengan jumlah %d.```", AccountData[playerid][pAdminname], item, ReturnName(userid), amount);
	    SendDiscordMessage(10, dc);
		new id = Inventory_Set(userid, g_aInventoryItems[i][e_InventoryItem], g_aInventoryItems[i][e_InventoryModel], amount);
		if(id == -1) return ErrorMsg(playerid,  "Anda tidak memiliki slot inventory yang tersisa.");
		return SendAdminMessage(COLOR_GREY,"[AdmCmd]"RED" %s {C6E2FF}menetapkan %s milik %s dengan jumlah %d.", ReturnName(playerid), item, ReturnName(userid), amount);
	}
	ErrorMsg(playerid, "Nama item yang kamu masukan tidak ada (gunakan /itemlist).");
	return 1;
}

CMD:additem(playerid, params[])
{
	new
	    userid,
		item[32],
		amount,
		dc[10000];

	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "Kamu belum login.");

	if (CheckAdmin(playerid, 8))
	    return ErrorMsg(playerid, "Anda tidak bisa akses perintah ini!");

	if (sscanf(params, "uds[32]", userid, amount, item))
	    return SyntaxMsg(playerid, "/additem [playerid/PartOfName] [amount] [item name]");

	if(GetItemAllKG(userid) + GetItemKG(item, amount) > GetPlayerMaxInventory(userid)) return ErrorMsg(playerid, "Inventory mu sudah penuh");

	for (new i = 0; i < sizeof(g_aInventoryItems); i ++) if (!strcmp(g_aInventoryItems[i][e_InventoryItem], item, true))
	{
	    format(dc, sizeof(dc),  "```[AdmCmd] %s {C6E2FF}memberikan %s kepada %s dengan jumlah %d.```", AccountData[playerid][pAdminname], item, ReturnName(userid), amount);
	    SendDiscordMessage(10, dc);
		new id = Inventory_Add(userid, g_aInventoryItems[i][e_InventoryItem], g_aInventoryItems[i][e_InventoryModel], amount);
		if(id == -1) return ErrorMsg(playerid,  "Anda tidak memiliki slot inventory yang tersisa.");
		return SendAdminMessage(COLOR_GREY,"[AdmCmd]"RED" %s {C6E2FF}memberikan %s kepada %s dengan jumlah %d.", ReturnName(playerid), item, ReturnName(userid), amount);
	}
	ErrorMsg(playerid, "Nama item yang kamu masukan tidak ada (gunakan /itemlist).");
	return 1;
}


CMD:itemlist(playerid, params[])
{
	if(pData[playerid][pAdmin] < 4)
		return ErrorMsg(playerid, "Anda tidak bisa akses perintah ini!");

	new string[1024];

	if (!strlen(string))
	{
		for (new i = 0; i < sizeof(g_aInventoryItems); i ++)
		{
			format(string, sizeof(string), "%s%s\n", string, g_aInventoryItems[i][e_InventoryItem]);
		}
	}
	return ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_LIST, "List of Items", string, "Select", "Cancel");
}

stock Inventory_Close(playerid)
{
	Inventory_Update(playerid);
	ShowHbeAll(playerid);
	InventoryOpen[playerid] = 0;
	CancelSelectTextDraw(playerid);
	AccountData[playerid][pSelectItem] = -1;
    forex(i, 22){
        PlayerTextDrawHide(playerid, INFOINVE[playerid][i]);
    }
    forex(ii, 20){
        PlayerTextDrawHide(playerid, INDEXINVE[playerid][ii]);
    }
    for (new i = 0; i < MAX_INVENTORY; i++) {
        PlayerTextDrawHide(playerid, GARISBAWH[playerid][i]);
        PlayerTextDrawHide(playerid, MODELINVE[playerid][i]);
        PlayerTextDrawHide(playerid, NAMEINVE[playerid][i]);
        PlayerTextDrawHide(playerid, JUMLHBRANGINV[playerid][i]);
        PlayerTextDrawHide(playerid, BERATINVE[playerid][i]);
    }

    forex(ai, 8){
        PlayerTextDrawHide(playerid, INFOINVE2[playerid][ai]);
    }
    forex(aii, 10){
        PlayerTextDrawHide(playerid, INDEXINVE2[playerid][aii]);
    }
    // for (new aa = 0; aa < MAX_INVENTORY; aa++) {
    //     PlayerTextDrawHide(playerid, GARISBAWAHINVE2[playerid][aa]);
    //     PlayerTextDrawHide(playerid, MODELINVEINVE2[playerid][aa]);
    //     PlayerTextDrawHide(playerid, NAMEINVE2[playerid][aa]);
    //     PlayerTextDrawHide(playerid, JUMLHBRANGINV2[playerid][aa]);
    //     PlayerTextDrawHide(playerid, BERATINVE2[playerid][aa]);
    // }
	return 1;
}

CMD:i(playerid, params[])
{
    if(pData[playerid][pProgress] == 1 || pData[playerid][pInjured] == 1) return ErrorMsg(playerid, "You are doing something, please wait");
	Inventory_Show(playerid);
	SetPlayerChatBubble(playerid,"> Membuka Tas..",COLOR_PURPLE,30.0,10000);
	return 1;
}


stock Inventory_Show(playerid)
{
	if(!IsPlayerConnected(playerid))
		return 0;

	new str[1256], string[256], strpname[256], Float:quantitybar;
	InventoryOpen[playerid] = 1;
	PlayerPlaySound(playerid, 1039, 0,0,0);
	SelectTextDraw(playerid, COLOR_LBLUE);

	Inventory_Update(playerid);

    forex(i, 22){
        PlayerTextDrawShow(playerid, INFOINVE[playerid][i]);
    }
    forex(ii, 20){
        PlayerTextDrawShow(playerid, INDEXINVE[playerid][ii]);
    }
	for(new i = 0; i < MAX_INVENTORY; i++)
	{

		format(str, sizeof(str), "%.2f/%.2f",  GetItemAllKG(playerid), GetPlayerMaxInventory(playerid));
		PlayerTextDrawSetString(playerid, INFOINVE[playerid][21], str);
        format(strpname, sizeof(strpname), "%s", GetName(playerid));
        PlayerTextDrawSetString(playerid, INFOINVE[playerid][20], strpname);
	PlayerTextDrawShow(playerid, INFOINVE[playerid][20]);

		quantitybar = GetItemAllKG(playerid) * 120.0 / GetPlayerMaxInventory(playerid);
        PlayerTextDrawTextSize(playerid, INFOINVE[playerid][17], quantitybar, 9.0);


		if(InventoryData[playerid][i][invExists])
		{
			PlayerTextDrawShow(playerid, GARISBAWH[playerid][i]);
			PlayerTextDrawShow(playerid, MODELINVE[playerid][i]);
			PlayerTextDrawShow(playerid, NAMEINVE[playerid][i]);
			PlayerTextDrawShow(playerid, JUMLHBRANGINV[playerid][i]);
			PlayerTextDrawShow(playerid, BERATINVE[playerid][i]);
            PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][i], InventoryData[playerid][i][invModel]);
            PlayerTextDrawSetString(playerid, BERATINVE[playerid][i], sprintf("(%.2f)", GetGItemKG(InventoryData[playerid][i][invItem], InventoryData[playerid][i][invQuantity])));

            strunpack(string, InventoryData[playerid][i][invItem]);
            format(str, sizeof(str), "%s", string);
            PlayerTextDrawSetString(playerid, NAMEINVE[playerid][i], str);
            format(str, sizeof(str), "%dx", InventoryData[playerid][i][invQuantity]);
            PlayerTextDrawSetString(playerid, JUMLHBRANGINV[playerid][i], str);
		}
	}

	//INVENTORY2
    forex(ai, 8)
    {
        PlayerTextDrawShow(playerid, INFOINVE2[playerid][ai]);
    }
    forex(aii, 10)
    {
        PlayerTextDrawShow(playerid, INDEXINVE2[playerid][aii]);
    }

	format(str, sizeof(str), "Ground Items");
	PlayerTextDrawSetString(playerid, INFOINVE2[playerid][7], str);
    format(strpname, sizeof(strpname), "%s", GetName(playerid));
    PlayerTextDrawSetString(playerid, INFOINVE2[playerid][6], strpname);

    // for (new aa = 0; aa < MAX_INVENTORY2; aa++)
    // {
    //     PlayerTextDrawShow(playerid, GARISBAWAHINVE2[playerid][aa]);
    //     PlayerTextDrawHide(playerid, MODELINVEINVE2[playerid][aa]);
    //     PlayerTextDrawHide(playerid, NAMEINVE2[playerid][aa]);
    //     PlayerTextDrawHide(playerid, JUMLHBRANGINV2[playerid][aa]);
    //     PlayerTextDrawHide(playerid, BERATINVE2[playerid][aa]);
    // }
	return 1;
}

forward OnPlayerUseItem(playerid, itemid, name[]);
public OnPlayerUseItem(playerid, itemid, name[])
{
	if(!strcmp(name, "Snack"))
	{
	    callcmd::eatsnack(playerid, "");
	}
	else if(!strcmp(name, "Kebab"))
	{
	    callcmd::eatkebab(playerid, "");
	}
	else if(!strcmp(name, "Air_Mineral"))
	{
	    callcmd::drinkmineral(playerid, "");
	}
	else if(!strcmp(name, "Paket A"))
	{
		Inventory_Remove(playerid, "Paket A", 1);
		Inventory_Add(playerid, "Cappucino", 19835, 4);
		Inventory_Add(playerid, "Roti", 19883, 5);
		Inventory_Add(playerid, "Chiken", 19847, 1);
		Inventory_Close(playerid);
	}
	else if(!strcmp(name, "Paket B"))
	{
		Inventory_Remove(playerid, "Paket B", 1);
	    Inventory_Add(playerid, "Kebab", 2769, 2);
	    Inventory_Add(playerid, "Chiken", 19847, 4);
	    Inventory_Add(playerid, "Starling", 1455, 4);
		Inventory_Close(playerid);
	}
	else if(!strcmp(name, "Paket C"))
	{
		Inventory_Remove(playerid, "Paket C", 1);
        Inventory_Add(playerid, "Steak", 19811, 2);
        Inventory_Add(playerid, "Air_Mineral", 2647, 2);
        Inventory_Add(playerid, "Starling", 1455, 2);
        Inventory_Add(playerid, "Milx_Max", 19570, 4);
		Inventory_Close(playerid);
	}
	else if(!strcmp(name, "Roti"))
	{
	    callcmd::eatroti(playerid, "");
	}
	else if(!strcmp(name, "Water"))
	{
	    callcmd::drinkwater(playerid, "");
	}
	else if(!strcmp(name, "Chiken"))
	{
	    callcmd::chiken(playerid, "");
	}
	else if(!strcmp(name, "Cappucino"))
	{
	    callcmd::drinkcappucino(playerid, "");
	}
	else if(!strcmp(name, "Starling"))
	{
	    callcmd::drinkstarling(playerid, "");
	}
	else if(!strcmp(name, "Milx_Max"))
	{
	    callcmd::drinkmilk(playerid, "");
	}
	else if(!strcmp(name, "Steak"))
	{
	    callcmd::steak(playerid, "");
	}
	else if(!strcmp(name, "Marijuana"))
	{
		new Float:armor;
		GetPlayerArmour(playerid, armor);
		if(armor+20 > 80)
		{
			WarningMsg(playerid, "Anda mengalami overdosis!");
			if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
			{
				ApplyAnimation(playerid, "PED", "WALK_DRUNK", 4.1, 1, 1, 1, 1, 1, 1);
			}
			SetArmour(playerid, 80);
		}

	    ShowProgressbar(playerid, "Menggunakan Marijuana..", 7);
	    ApplyAnimation(playerid,"SMOKING","M_smk_in",4.0, 1, 0, 0, 0, 0, 1);

	    Inventory_Remove(playerid, "Marijuana", 1);
		SetArmour(playerid, armor+20);

		new string[128];
		format(string, sizeof(string), "%s Menggunakan Marijuana.", GetRPName(playerid));
		SetPlayerChatBubble(playerid, string, COLOR_PURPLE, 30.0, 10000);

		Inventory_Close(playerid);

	}

	else if(!strcmp(name, "Jerigen"))
	{
	    new vehicleid = GetNearestVehicleToPlayer(playerid, 3.5, false);
		if(vehicleid == INVALID_VEHICLE_ID) return ErrorMsg(playerid, "Anda tidak berada di dekat kendaraan apapun.");
		if(GetVehicleFuel(vehicleid) >= 100)
			return ErrorMsg(playerid, "Bahan bakar kendaraan tidak bisa lebih dari 100 liter.");
		new fuels = GetVehicleFuel(vehicleid);
		SetPlayerAttachedObject(playerid, 3, 1650, 6, 0.000000, -0.025000, 0.066000, 0.000000, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000);
		ShowProgressbar(playerid, "Mengisi Bensin Kendaraan..", 8);
		ApplyAnimation(playerid,"BD_FIRE","wash_up",4.0, 1, 0, 0, 0, 0, 1);
		SetVehicleFuel(vehicleid, fuels+50);
		Inventory_Remove(playerid, "Jerigen", 1);
		Inventory_Close(playerid);

	}
	else if(!strcmp(name, "Milk"))
	{
		callcmd::olahsusujan(playerid, "");
	}
	else if(!strcmp(name, "Backpack"))
	{
		ShowProgressbar(playerid, "Opened Backpack..", 5);

		new string[128];
		format(string, sizeof(string), "> %s Opened the backpack and took out item.", GetRPName(playerid));
		SetPlayerChatBubble(playerid, string, COLOR_PURPLE, 30.0, 10000);


		Inventory_Close(playerid);
		Inventory_Remove(playerid, "Backpack", 1);
		Inventory_Add(playerid, "Chiken", 19847, 10);
		Inventory_Add(playerid, "Cappucino", 19835, 10);
		Inventory_Add(playerid, "Phone 15 Max", 18866, 1);
		pData[playerid][pPhoneBook] = 1;
		GiveMoney(playerid, 4500);
		pData[playerid][pPhone] = random(90000) + 10000;
		Inventory_Close(playerid);

		SuccesMsg(playerid, "Anda Diberi Kompensasi 10 Chiken, 10 Cappucino Dan $4500");
	}
	else if(!strcmp(name, "Vest"))
	{

	    ShowProgressbarWar(playerid, "Use vest..", 10);
		ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.0, 0, 0, 0, 0, 0, 1);

		Inventory_Remove(playerid, "Vest", 1);
		pData[playerid][pArmour] = 100;

		SetArmour(playerid, pData[playerid][pArmour]);

		new string[128];
		format(string, sizeof(string), "> %s Use vestnya.", GetRPName(playerid));
		SetPlayerChatBubble(playerid, string, COLOR_PURPLE, 30.0, 10000);

		Inventory_Close(playerid);

	}
	else if(!strcmp(name, "Kevlar"))
	{

	    ShowProgressbarWar(playerid, "Use Kevlar..", 12);
		ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.0, 0, 0, 0, 0, 0, 1);

		Inventory_Remove(playerid, "Kevlar", 1);
		pData[playerid][pArmour] = 100;
		AccountData[playerid][pBladder] += RandomEx(5, 10);

		SetArmour(playerid, pData[playerid][pArmour]);

		new string[128];
		format(string, sizeof(string), "> %s Use Kevlarnya.", GetRPName(playerid));
		SetPlayerChatBubble(playerid, string, COLOR_PURPLE, 30.0, 10000);

		Inventory_Close(playerid);

	}
	else if(!strcmp(name, "Perban"))
	{
		if(pData[playerid][pHealth] >= 101) return ErrorMsg(playerid, "Anda tidak bisa memakai perban saat ini!");
		ShowProgressbarWar(playerid, "Use perban..", 7);
		ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.0, 0, 0, 0, 0, 0, 1);

		Inventory_Remove(playerid, "Perban", 1);
		new Float:darahhh;
		GetPlayerHealth(playerid, darahhh);
		SetHealth(playerid, darahhh+20);

		new string[128];
		format(string, sizeof(string), "> %s Use perban.", GetRPName(playerid));
		SetPlayerChatBubble(playerid, string, COLOR_PURPLE, 30.0, 10000);

		Inventory_Close(playerid);

	}
	else if(!strcmp(name, "Obat Stress"))
	{
	    if(pData[playerid][pBladder] < 10) return ErrorMsg(playerid, "Anda sedang tidak stress");
		pData[playerid][pBladder] -= 50;
		Inventory_Remove(playerid, "Obat_Stress", 1);
		ShowProgressbar(playerid, "Menggunakan obat stress..", 5);
        ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, 0, 0, 0, 0, 0,1);

		new string[128];
		format(string, sizeof(string), "> %s Menggunakan obat stress.", GetRPName(playerid));
		SetPlayerChatBubble(playerid, string, COLOR_PURPLE, 30.0, 10000);

		Inventory_Close(playerid);

	}
    else if (!strcmp(name, "Magazine")) {
        callcmd::usemag(playerid, "");
    }
    else if (!strcmp(name, "Colt 45", true)) {
        EquipWeapon(playerid, "Colt 45");
    }
	else if (!strcmp(name, "Silenced 9mm", true)) {
		EquipWeapon(playerid, "Silenced 9mm");
	}
    else if (!strcmp(name, "Desert Eagle", true)) {
        EquipWeapon(playerid, "Desert Eagle");
    }
    else if (!strcmp(name, "Shotgun", true)) {
        EquipWeapon(playerid, "Shotgun");
    }
    else if (!strcmp(name, "Micro SMG", true)) {
        EquipWeapon(playerid, "Micro SMG");
    }
    else if (!strcmp(name, "Sawn-off Shotgun", true)) {
        EquipWeapon(playerid, "Sawn-off Shotgun");
    }
    else if (!strcmp(name, "MP5", true)) {
        EquipWeapon(playerid, "MP5");
    }
    else if (!strcmp(name, "AK-47", true)) {
        EquipWeapon(playerid, "AK-47");
    }
	else if (!strcmp(name, "M4", true)) {
        EquipWeapon(playerid, "M4");
    }
    else if (!strcmp(name, "Rifle", true)) {
        EquipWeapon(playerid, "Rifle");
    }
    else if (!strcmp(name, "Sniper", true)) {
        EquipWeapon(playerid, "Sniper");
    }
    else ErrorMsg(playerid, "This item cannot be used.");
	return 1;
}

stock CreatePlayerInv(playerid)
{
	INDEXINVE[playerid][0] = CreatePlayerTextDraw(playerid, 128.000, 175.000, "LD_BUM:blkdot"); //SLOT INVEN
	PlayerTextDrawTextSize(playerid, INDEXINVE[playerid][0], 29.000, 41.000);
	PlayerTextDrawAlignment(playerid, INDEXINVE[playerid][0], 1);
	PlayerTextDrawColor(playerid, INDEXINVE[playerid][0], 100);
	PlayerTextDrawSetShadow(playerid, INDEXINVE[playerid][0], 0);
	PlayerTextDrawSetOutline(playerid, INDEXINVE[playerid][0], 0);
	PlayerTextDrawBackgroundColor(playerid, INDEXINVE[playerid][0], 255);
	PlayerTextDrawFont(playerid, INDEXINVE[playerid][0], 4);
	PlayerTextDrawSetProportional(playerid, INDEXINVE[playerid][0], 1);
	PlayerTextDrawSetSelectable(playerid, INDEXINVE[playerid][0], 1);

	INDEXINVE[playerid][1] = CreatePlayerTextDraw(playerid, 163.000, 175.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, INDEXINVE[playerid][1], 29.000, 41.000);
	PlayerTextDrawAlignment(playerid, INDEXINVE[playerid][1], 1);
	PlayerTextDrawColor(playerid, INDEXINVE[playerid][1], 100);
	PlayerTextDrawSetShadow(playerid, INDEXINVE[playerid][1], 0);
	PlayerTextDrawSetOutline(playerid, INDEXINVE[playerid][1], 0);
	PlayerTextDrawBackgroundColor(playerid, INDEXINVE[playerid][1], 255);
	PlayerTextDrawFont(playerid, INDEXINVE[playerid][1], 4);
	PlayerTextDrawSetProportional(playerid, INDEXINVE[playerid][1], 1);
	PlayerTextDrawSetSelectable(playerid, INDEXINVE[playerid][1], 1);

	INDEXINVE[playerid][2] = CreatePlayerTextDraw(playerid, 198.000, 175.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, INDEXINVE[playerid][2], 29.000, 41.000);
	PlayerTextDrawAlignment(playerid, INDEXINVE[playerid][2], 1);
	PlayerTextDrawColor(playerid, INDEXINVE[playerid][2], 100);
	PlayerTextDrawSetShadow(playerid, INDEXINVE[playerid][2], 0);
	PlayerTextDrawSetOutline(playerid, INDEXINVE[playerid][2], 0);
	PlayerTextDrawBackgroundColor(playerid, INDEXINVE[playerid][2], 255);
	PlayerTextDrawFont(playerid, INDEXINVE[playerid][2], 4);
	PlayerTextDrawSetProportional(playerid, INDEXINVE[playerid][2], 1);
	PlayerTextDrawSetSelectable(playerid, INDEXINVE[playerid][2], 1);

	INDEXINVE[playerid][3] = CreatePlayerTextDraw(playerid, 232.000, 175.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, INDEXINVE[playerid][3], 29.000, 41.000);
	PlayerTextDrawAlignment(playerid, INDEXINVE[playerid][3], 1);
	PlayerTextDrawColor(playerid, INDEXINVE[playerid][3], 100);
	PlayerTextDrawSetShadow(playerid, INDEXINVE[playerid][3], 0);
	PlayerTextDrawSetOutline(playerid, INDEXINVE[playerid][3], 0);
	PlayerTextDrawBackgroundColor(playerid, INDEXINVE[playerid][3], 255);
	PlayerTextDrawFont(playerid, INDEXINVE[playerid][3], 4);
	PlayerTextDrawSetProportional(playerid, INDEXINVE[playerid][3], 1);
	PlayerTextDrawSetSelectable(playerid, INDEXINVE[playerid][3], 1);

	INDEXINVE[playerid][4] = CreatePlayerTextDraw(playerid, 265.000, 175.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, INDEXINVE[playerid][4], 29.000, 41.000);
	PlayerTextDrawAlignment(playerid, INDEXINVE[playerid][4], 1);
	PlayerTextDrawColor(playerid, INDEXINVE[playerid][4], 100);
	PlayerTextDrawSetShadow(playerid, INDEXINVE[playerid][4], 0);
	PlayerTextDrawSetOutline(playerid, INDEXINVE[playerid][4], 0);
	PlayerTextDrawBackgroundColor(playerid, INDEXINVE[playerid][4], 255);
	PlayerTextDrawFont(playerid, INDEXINVE[playerid][4], 4);
	PlayerTextDrawSetProportional(playerid, INDEXINVE[playerid][4], 1);
	PlayerTextDrawSetSelectable(playerid, INDEXINVE[playerid][4], 1);

	INDEXINVE[playerid][5] = CreatePlayerTextDraw(playerid, 128.000, 220.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, INDEXINVE[playerid][5], 29.000, 41.000);
	PlayerTextDrawAlignment(playerid, INDEXINVE[playerid][5], 1);
	PlayerTextDrawColor(playerid, INDEXINVE[playerid][5], 100);
	PlayerTextDrawSetShadow(playerid, INDEXINVE[playerid][5], 0);
	PlayerTextDrawSetOutline(playerid, INDEXINVE[playerid][5], 0);
	PlayerTextDrawBackgroundColor(playerid, INDEXINVE[playerid][5], 255);
	PlayerTextDrawFont(playerid, INDEXINVE[playerid][5], 4);
	PlayerTextDrawSetProportional(playerid, INDEXINVE[playerid][5], 1);
	PlayerTextDrawSetSelectable(playerid, INDEXINVE[playerid][5], 1);

	INDEXINVE[playerid][6] = CreatePlayerTextDraw(playerid, 163.000, 220.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, INDEXINVE[playerid][6], 29.000, 41.000);
	PlayerTextDrawAlignment(playerid, INDEXINVE[playerid][6], 1);
	PlayerTextDrawColor(playerid, INDEXINVE[playerid][6], 100);
	PlayerTextDrawSetShadow(playerid, INDEXINVE[playerid][6], 0);
	PlayerTextDrawSetOutline(playerid, INDEXINVE[playerid][6], 0);
	PlayerTextDrawBackgroundColor(playerid, INDEXINVE[playerid][6], 255);
	PlayerTextDrawFont(playerid, INDEXINVE[playerid][6], 4);
	PlayerTextDrawSetProportional(playerid, INDEXINVE[playerid][6], 1);
	PlayerTextDrawSetSelectable(playerid, INDEXINVE[playerid][6], 1);

	INDEXINVE[playerid][7] = CreatePlayerTextDraw(playerid, 198.000, 220.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, INDEXINVE[playerid][7], 29.000, 41.000);
	PlayerTextDrawAlignment(playerid, INDEXINVE[playerid][7], 1);
	PlayerTextDrawColor(playerid, INDEXINVE[playerid][7], 100);
	PlayerTextDrawSetShadow(playerid, INDEXINVE[playerid][7], 0);
	PlayerTextDrawSetOutline(playerid, INDEXINVE[playerid][7], 0);
	PlayerTextDrawBackgroundColor(playerid, INDEXINVE[playerid][7], 255);
	PlayerTextDrawFont(playerid, INDEXINVE[playerid][7], 4);
	PlayerTextDrawSetProportional(playerid, INDEXINVE[playerid][7], 1);
	PlayerTextDrawSetSelectable(playerid, INDEXINVE[playerid][7], 1);

	INDEXINVE[playerid][8] = CreatePlayerTextDraw(playerid, 232.000, 220.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, INDEXINVE[playerid][8], 29.000, 41.000);
	PlayerTextDrawAlignment(playerid, INDEXINVE[playerid][8], 1);
	PlayerTextDrawColor(playerid, INDEXINVE[playerid][8], 100);
	PlayerTextDrawSetShadow(playerid, INDEXINVE[playerid][8], 0);
	PlayerTextDrawSetOutline(playerid, INDEXINVE[playerid][8], 0);
	PlayerTextDrawBackgroundColor(playerid, INDEXINVE[playerid][8], 255);
	PlayerTextDrawFont(playerid, INDEXINVE[playerid][8], 4);
	PlayerTextDrawSetProportional(playerid, INDEXINVE[playerid][8], 1);
	PlayerTextDrawSetSelectable(playerid, INDEXINVE[playerid][8], 1);

	INDEXINVE[playerid][9] = CreatePlayerTextDraw(playerid, 265.000, 220.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, INDEXINVE[playerid][9], 29.000, 41.000);
	PlayerTextDrawAlignment(playerid, INDEXINVE[playerid][9], 1);
	PlayerTextDrawColor(playerid, INDEXINVE[playerid][9], 100);
	PlayerTextDrawSetShadow(playerid, INDEXINVE[playerid][9], 0);
	PlayerTextDrawSetOutline(playerid, INDEXINVE[playerid][9], 0);
	PlayerTextDrawBackgroundColor(playerid, INDEXINVE[playerid][9], 255);
	PlayerTextDrawFont(playerid, INDEXINVE[playerid][9], 4);
	PlayerTextDrawSetProportional(playerid, INDEXINVE[playerid][9], 1);
	PlayerTextDrawSetSelectable(playerid, INDEXINVE[playerid][9], 1);

	INDEXINVE[playerid][10] = CreatePlayerTextDraw(playerid, 128.000, 267.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, INDEXINVE[playerid][10], 29.000, 41.000);
	PlayerTextDrawAlignment(playerid, INDEXINVE[playerid][10], 1);
	PlayerTextDrawColor(playerid, INDEXINVE[playerid][10], 100);
	PlayerTextDrawSetShadow(playerid, INDEXINVE[playerid][10], 0);
	PlayerTextDrawSetOutline(playerid, INDEXINVE[playerid][10], 0);
	PlayerTextDrawBackgroundColor(playerid, INDEXINVE[playerid][10], 255);
	PlayerTextDrawFont(playerid, INDEXINVE[playerid][10], 4);
	PlayerTextDrawSetProportional(playerid, INDEXINVE[playerid][10], 1);
	PlayerTextDrawSetSelectable(playerid, INDEXINVE[playerid][10], 1);

	INDEXINVE[playerid][11] = CreatePlayerTextDraw(playerid, 163.000, 267.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, INDEXINVE[playerid][11], 29.000, 41.000);
	PlayerTextDrawAlignment(playerid, INDEXINVE[playerid][11], 1);
	PlayerTextDrawColor(playerid, INDEXINVE[playerid][11], 100);
	PlayerTextDrawSetShadow(playerid, INDEXINVE[playerid][11], 0);
	PlayerTextDrawSetOutline(playerid, INDEXINVE[playerid][11], 0);
	PlayerTextDrawBackgroundColor(playerid, INDEXINVE[playerid][11], 255);
	PlayerTextDrawFont(playerid, INDEXINVE[playerid][11], 4);
	PlayerTextDrawSetProportional(playerid, INDEXINVE[playerid][11], 1);
	PlayerTextDrawSetSelectable(playerid, INDEXINVE[playerid][11], 1);

	INDEXINVE[playerid][12] = CreatePlayerTextDraw(playerid, 198.000, 267.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, INDEXINVE[playerid][12], 29.000, 41.000);
	PlayerTextDrawAlignment(playerid, INDEXINVE[playerid][12], 1);
	PlayerTextDrawColor(playerid, INDEXINVE[playerid][12], 100);
	PlayerTextDrawSetShadow(playerid, INDEXINVE[playerid][12], 0);
	PlayerTextDrawSetOutline(playerid, INDEXINVE[playerid][12], 0);
	PlayerTextDrawBackgroundColor(playerid, INDEXINVE[playerid][12], 255);
	PlayerTextDrawFont(playerid, INDEXINVE[playerid][12], 4);
	PlayerTextDrawSetProportional(playerid, INDEXINVE[playerid][12], 1);
	PlayerTextDrawSetSelectable(playerid, INDEXINVE[playerid][12], 1);

	INDEXINVE[playerid][13] = CreatePlayerTextDraw(playerid, 232.000, 267.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, INDEXINVE[playerid][13], 29.000, 41.000);
	PlayerTextDrawAlignment(playerid, INDEXINVE[playerid][13], 1);
	PlayerTextDrawColor(playerid, INDEXINVE[playerid][13], 100);
	PlayerTextDrawSetShadow(playerid, INDEXINVE[playerid][13], 0);
	PlayerTextDrawSetOutline(playerid, INDEXINVE[playerid][13], 0);
	PlayerTextDrawBackgroundColor(playerid, INDEXINVE[playerid][13], 255);
	PlayerTextDrawFont(playerid, INDEXINVE[playerid][13], 4);
	PlayerTextDrawSetProportional(playerid, INDEXINVE[playerid][13], 1);
	PlayerTextDrawSetSelectable(playerid, INDEXINVE[playerid][13], 1);

	INDEXINVE[playerid][14] = CreatePlayerTextDraw(playerid, 265.000, 267.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, INDEXINVE[playerid][14], 29.000, 41.000);
	PlayerTextDrawAlignment(playerid, INDEXINVE[playerid][14], 1);
	PlayerTextDrawColor(playerid, INDEXINVE[playerid][14], 100);
	PlayerTextDrawSetShadow(playerid, INDEXINVE[playerid][14], 0);
	PlayerTextDrawSetOutline(playerid, INDEXINVE[playerid][14], 0);
	PlayerTextDrawBackgroundColor(playerid, INDEXINVE[playerid][14], 255);
	PlayerTextDrawFont(playerid, INDEXINVE[playerid][14], 4);
	PlayerTextDrawSetProportional(playerid, INDEXINVE[playerid][14], 1);
	PlayerTextDrawSetSelectable(playerid, INDEXINVE[playerid][14], 1);

	INDEXINVE[playerid][15] = CreatePlayerTextDraw(playerid, 128.000, 313.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, INDEXINVE[playerid][15], 29.000, 41.000);
	PlayerTextDrawAlignment(playerid, INDEXINVE[playerid][15], 1);
	PlayerTextDrawColor(playerid, INDEXINVE[playerid][15], 100);
	PlayerTextDrawSetShadow(playerid, INDEXINVE[playerid][15], 0);
	PlayerTextDrawSetOutline(playerid, INDEXINVE[playerid][15], 0);
	PlayerTextDrawBackgroundColor(playerid, INDEXINVE[playerid][15], 255);
	PlayerTextDrawFont(playerid, INDEXINVE[playerid][15], 4);
	PlayerTextDrawSetProportional(playerid, INDEXINVE[playerid][15], 1);
	PlayerTextDrawSetSelectable(playerid, INDEXINVE[playerid][15], 1);

	INDEXINVE[playerid][16] = CreatePlayerTextDraw(playerid, 163.000, 313.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, INDEXINVE[playerid][16], 29.000, 41.000);
	PlayerTextDrawAlignment(playerid, INDEXINVE[playerid][16], 1);
	PlayerTextDrawColor(playerid, INDEXINVE[playerid][16], 100);
	PlayerTextDrawSetShadow(playerid, INDEXINVE[playerid][16], 0);
	PlayerTextDrawSetOutline(playerid, INDEXINVE[playerid][16], 0);
	PlayerTextDrawBackgroundColor(playerid, INDEXINVE[playerid][16], 255);
	PlayerTextDrawFont(playerid, INDEXINVE[playerid][16], 4);
	PlayerTextDrawSetProportional(playerid, INDEXINVE[playerid][16], 1);
	PlayerTextDrawSetSelectable(playerid, INDEXINVE[playerid][16], 1);

	INDEXINVE[playerid][17] = CreatePlayerTextDraw(playerid, 198.000, 313.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, INDEXINVE[playerid][17], 29.000, 41.000);
	PlayerTextDrawAlignment(playerid, INDEXINVE[playerid][17], 1);
	PlayerTextDrawColor(playerid, INDEXINVE[playerid][17], 100);
	PlayerTextDrawSetShadow(playerid, INDEXINVE[playerid][17], 0);
	PlayerTextDrawSetOutline(playerid, INDEXINVE[playerid][17], 0);
	PlayerTextDrawBackgroundColor(playerid, INDEXINVE[playerid][17], 255);
	PlayerTextDrawFont(playerid, INDEXINVE[playerid][17], 4);
	PlayerTextDrawSetProportional(playerid, INDEXINVE[playerid][17], 1);
	PlayerTextDrawSetSelectable(playerid, INDEXINVE[playerid][17], 1);

	INDEXINVE[playerid][18] = CreatePlayerTextDraw(playerid, 232.000, 313.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, INDEXINVE[playerid][18], 29.000, 41.000);
	PlayerTextDrawAlignment(playerid, INDEXINVE[playerid][18], 1);
	PlayerTextDrawColor(playerid, INDEXINVE[playerid][18], 100);
	PlayerTextDrawSetShadow(playerid, INDEXINVE[playerid][18], 0);
	PlayerTextDrawSetOutline(playerid, INDEXINVE[playerid][18], 0);
	PlayerTextDrawBackgroundColor(playerid, INDEXINVE[playerid][18], 255);
	PlayerTextDrawFont(playerid, INDEXINVE[playerid][18], 4);
	PlayerTextDrawSetProportional(playerid, INDEXINVE[playerid][18], 1);
	PlayerTextDrawSetSelectable(playerid, INDEXINVE[playerid][18], 1);

	INDEXINVE[playerid][19] = CreatePlayerTextDraw(playerid, 265.000, 313.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, INDEXINVE[playerid][19], 29.000, 41.000);
	PlayerTextDrawAlignment(playerid, INDEXINVE[playerid][19], 1);
	PlayerTextDrawColor(playerid, INDEXINVE[playerid][19], 100);
	PlayerTextDrawSetShadow(playerid, INDEXINVE[playerid][19], 0);
	PlayerTextDrawSetOutline(playerid, INDEXINVE[playerid][19], 0);
	PlayerTextDrawBackgroundColor(playerid, INDEXINVE[playerid][19], 255);
	PlayerTextDrawFont(playerid, INDEXINVE[playerid][19], 4);
	PlayerTextDrawSetProportional(playerid, INDEXINVE[playerid][19], 1);
	PlayerTextDrawSetSelectable(playerid, INDEXINVE[playerid][19], 1);

	GARISBAWH[playerid][0] = CreatePlayerTextDraw(playerid, 128.000, 215.000, "LD_SPAC:white"); //GARASI BAWAH ITEM
	PlayerTextDrawTextSize(playerid, GARISBAWH[playerid][0], 29.000, 2.000);
	PlayerTextDrawAlignment(playerid, GARISBAWH[playerid][0], 1);
	PlayerTextDrawColor(playerid, GARISBAWH[playerid][0], 742281471);
	PlayerTextDrawSetShadow(playerid, GARISBAWH[playerid][0], 0);
	PlayerTextDrawSetOutline(playerid, GARISBAWH[playerid][0], 0);
	PlayerTextDrawBackgroundColor(playerid, GARISBAWH[playerid][0], 255);
	PlayerTextDrawFont(playerid, GARISBAWH[playerid][0], 4);
	PlayerTextDrawSetProportional(playerid, GARISBAWH[playerid][0], 1);

	GARISBAWH[playerid][1] = CreatePlayerTextDraw(playerid, 163.000, 215.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, GARISBAWH[playerid][1], 29.000, 2.000);
	PlayerTextDrawAlignment(playerid, GARISBAWH[playerid][1], 1);
	PlayerTextDrawColor(playerid, GARISBAWH[playerid][1], 742281471);
	PlayerTextDrawSetShadow(playerid, GARISBAWH[playerid][1], 0);
	PlayerTextDrawSetOutline(playerid, GARISBAWH[playerid][1], 0);
	PlayerTextDrawBackgroundColor(playerid, GARISBAWH[playerid][1], 255);
	PlayerTextDrawFont(playerid, GARISBAWH[playerid][1], 4);
	PlayerTextDrawSetProportional(playerid, GARISBAWH[playerid][1], 1);

	GARISBAWH[playerid][2] = CreatePlayerTextDraw(playerid, 198.000, 215.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, GARISBAWH[playerid][2], 29.000, 2.000);
	PlayerTextDrawAlignment(playerid, GARISBAWH[playerid][2], 1);
	PlayerTextDrawColor(playerid, GARISBAWH[playerid][2], 742281471);
	PlayerTextDrawSetShadow(playerid, GARISBAWH[playerid][2], 0);
	PlayerTextDrawSetOutline(playerid, GARISBAWH[playerid][2], 0);
	PlayerTextDrawBackgroundColor(playerid, GARISBAWH[playerid][2], 255);
	PlayerTextDrawFont(playerid, GARISBAWH[playerid][2], 4);
	PlayerTextDrawSetProportional(playerid, GARISBAWH[playerid][2], 1);

	GARISBAWH[playerid][3] = CreatePlayerTextDraw(playerid, 232.000, 215.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, GARISBAWH[playerid][3], 29.000, 2.000);
	PlayerTextDrawAlignment(playerid, GARISBAWH[playerid][3], 1);
	PlayerTextDrawColor(playerid, GARISBAWH[playerid][3], 742281471);
	PlayerTextDrawSetShadow(playerid, GARISBAWH[playerid][3], 0);
	PlayerTextDrawSetOutline(playerid, GARISBAWH[playerid][3], 0);
	PlayerTextDrawBackgroundColor(playerid, GARISBAWH[playerid][3], 255);
	PlayerTextDrawFont(playerid, GARISBAWH[playerid][3], 4);
	PlayerTextDrawSetProportional(playerid, GARISBAWH[playerid][3], 1);

	GARISBAWH[playerid][4] = CreatePlayerTextDraw(playerid, 265.000, 215.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, GARISBAWH[playerid][4], 29.000, 2.000);
	PlayerTextDrawAlignment(playerid, GARISBAWH[playerid][4], 1);
	PlayerTextDrawColor(playerid, GARISBAWH[playerid][4], 742281471);
	PlayerTextDrawSetShadow(playerid, GARISBAWH[playerid][4], 0);
	PlayerTextDrawSetOutline(playerid, GARISBAWH[playerid][4], 0);
	PlayerTextDrawBackgroundColor(playerid, GARISBAWH[playerid][4], 255);
	PlayerTextDrawFont(playerid, GARISBAWH[playerid][4], 4);
	PlayerTextDrawSetProportional(playerid, GARISBAWH[playerid][4], 1);

	GARISBAWH[playerid][5] = CreatePlayerTextDraw(playerid, 128.000, 260.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, GARISBAWH[playerid][5], 29.000, 2.000);
	PlayerTextDrawAlignment(playerid, GARISBAWH[playerid][5], 1);
	PlayerTextDrawColor(playerid, GARISBAWH[playerid][5], 742281471);
	PlayerTextDrawSetShadow(playerid, GARISBAWH[playerid][5], 0);
	PlayerTextDrawSetOutline(playerid, GARISBAWH[playerid][5], 0);
	PlayerTextDrawBackgroundColor(playerid, GARISBAWH[playerid][5], 255);
	PlayerTextDrawFont(playerid, GARISBAWH[playerid][5], 4);
	PlayerTextDrawSetProportional(playerid, GARISBAWH[playerid][5], 1);

	GARISBAWH[playerid][6] = CreatePlayerTextDraw(playerid, 163.000, 260.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, GARISBAWH[playerid][6], 29.000, 2.000);
	PlayerTextDrawAlignment(playerid, GARISBAWH[playerid][6], 1);
	PlayerTextDrawColor(playerid, GARISBAWH[playerid][6], 742281471);
	PlayerTextDrawSetShadow(playerid, GARISBAWH[playerid][6], 0);
	PlayerTextDrawSetOutline(playerid, GARISBAWH[playerid][6], 0);
	PlayerTextDrawBackgroundColor(playerid, GARISBAWH[playerid][11], 255);
	PlayerTextDrawFont(playerid, GARISBAWH[playerid][6], 4);
	PlayerTextDrawSetProportional(playerid, GARISBAWH[playerid][6], 1);

	GARISBAWH[playerid][7] = CreatePlayerTextDraw(playerid, 198.000, 260.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, GARISBAWH[playerid][7], 29.000, 2.000);
	PlayerTextDrawAlignment(playerid, GARISBAWH[playerid][7], 1);
	PlayerTextDrawColor(playerid, GARISBAWH[playerid][7], 742281471);
	PlayerTextDrawSetShadow(playerid, GARISBAWH[playerid][7], 0);
	PlayerTextDrawSetOutline(playerid, GARISBAWH[playerid][7], 0);
	PlayerTextDrawBackgroundColor(playerid, GARISBAWH[playerid][7], 255);
	PlayerTextDrawFont(playerid, GARISBAWH[playerid][7], 4);
	PlayerTextDrawSetProportional(playerid, GARISBAWH[playerid][7], 1);

	GARISBAWH[playerid][8] = CreatePlayerTextDraw(playerid, 232.000, 260.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, GARISBAWH[playerid][8], 29.000, 2.000);
	PlayerTextDrawAlignment(playerid, GARISBAWH[playerid][8], 1);
	PlayerTextDrawColor(playerid, GARISBAWH[playerid][8], 742281471);
	PlayerTextDrawSetShadow(playerid, GARISBAWH[playerid][8], 0);
	PlayerTextDrawSetOutline(playerid, GARISBAWH[playerid][8], 0);
	PlayerTextDrawBackgroundColor(playerid, GARISBAWH[playerid][8], 255);
	PlayerTextDrawFont(playerid, GARISBAWH[playerid][8], 4);
	PlayerTextDrawSetProportional(playerid, GARISBAWH[playerid][8], 1);

	GARISBAWH[playerid][9] = CreatePlayerTextDraw(playerid, 265.000, 260.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, GARISBAWH[playerid][9], 29.000, 2.000);
	PlayerTextDrawAlignment(playerid, GARISBAWH[playerid][9], 1);
	PlayerTextDrawColor(playerid, GARISBAWH[playerid][9], 742281471);
	PlayerTextDrawSetShadow(playerid, GARISBAWH[playerid][9], 0);
	PlayerTextDrawSetOutline(playerid, GARISBAWH[playerid][9], 0);
	PlayerTextDrawBackgroundColor(playerid, GARISBAWH[playerid][9], 255);
	PlayerTextDrawFont(playerid, GARISBAWH[playerid][9], 4);
	PlayerTextDrawSetProportional(playerid, GARISBAWH[playerid][9], 1);

	GARISBAWH[playerid][10] = CreatePlayerTextDraw(playerid, 128.000, 306.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, GARISBAWH[playerid][10], 29.000, 2.000);
	PlayerTextDrawAlignment(playerid, GARISBAWH[playerid][10], 1);
	PlayerTextDrawColor(playerid, GARISBAWH[playerid][10], 742281471);
	PlayerTextDrawSetShadow(playerid, GARISBAWH[playerid][10], 0);
	PlayerTextDrawSetOutline(playerid, GARISBAWH[playerid][10], 0);
	PlayerTextDrawBackgroundColor(playerid, GARISBAWH[playerid][10], 255);
	PlayerTextDrawFont(playerid, GARISBAWH[playerid][10], 4);
	PlayerTextDrawSetProportional(playerid, GARISBAWH[playerid][10], 1);

	GARISBAWH[playerid][11] = CreatePlayerTextDraw(playerid, 163.000, 306.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, GARISBAWH[playerid][11], 29.000, 2.000);
	PlayerTextDrawAlignment(playerid, GARISBAWH[playerid][11], 1);
	PlayerTextDrawColor(playerid, GARISBAWH[playerid][11], 742281471);
	PlayerTextDrawSetShadow(playerid, GARISBAWH[playerid][11], 0);
	PlayerTextDrawSetOutline(playerid, GARISBAWH[playerid][11], 0);
	PlayerTextDrawBackgroundColor(playerid, GARISBAWH[playerid][11], 255);
	PlayerTextDrawFont(playerid, GARISBAWH[playerid][11], 4);
	PlayerTextDrawSetProportional(playerid, GARISBAWH[playerid][11], 1);

	GARISBAWH[playerid][12] = CreatePlayerTextDraw(playerid, 198.000, 306.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, GARISBAWH[playerid][12], 29.000, 2.000);
	PlayerTextDrawAlignment(playerid, GARISBAWH[playerid][12], 1);
	PlayerTextDrawColor(playerid, GARISBAWH[playerid][12], 742281471);
	PlayerTextDrawSetShadow(playerid, GARISBAWH[playerid][12], 0);
	PlayerTextDrawSetOutline(playerid, GARISBAWH[playerid][12], 0);
	PlayerTextDrawBackgroundColor(playerid, GARISBAWH[playerid][12], 255);
	PlayerTextDrawFont(playerid, GARISBAWH[playerid][12], 4);
	PlayerTextDrawSetProportional(playerid, GARISBAWH[playerid][12], 1);

	GARISBAWH[playerid][13] = CreatePlayerTextDraw(playerid, 232.000, 306.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, GARISBAWH[playerid][13], 29.000, 2.000);
	PlayerTextDrawAlignment(playerid, GARISBAWH[playerid][13], 1);
	PlayerTextDrawColor(playerid, GARISBAWH[playerid][13], 742281471);
	PlayerTextDrawSetShadow(playerid, GARISBAWH[playerid][13], 0);
	PlayerTextDrawSetOutline(playerid, GARISBAWH[playerid][13], 0);
	PlayerTextDrawBackgroundColor(playerid, GARISBAWH[playerid][13], 255);
	PlayerTextDrawFont(playerid, GARISBAWH[playerid][13], 4);
	PlayerTextDrawSetProportional(playerid, GARISBAWH[playerid][13], 1);

	GARISBAWH[playerid][14] = CreatePlayerTextDraw(playerid, 265.000, 306.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, GARISBAWH[playerid][14], 29.000, 2.000);
	PlayerTextDrawAlignment(playerid, GARISBAWH[playerid][14], 1);
	PlayerTextDrawColor(playerid, GARISBAWH[playerid][14], 742281471);
	PlayerTextDrawSetShadow(playerid, GARISBAWH[playerid][14], 0);
	PlayerTextDrawSetOutline(playerid, GARISBAWH[playerid][14], 0);
	PlayerTextDrawBackgroundColor(playerid, GARISBAWH[playerid][14], 255);
	PlayerTextDrawFont(playerid, GARISBAWH[playerid][14], 4);
	PlayerTextDrawSetProportional(playerid, GARISBAWH[playerid][14], 1);

	GARISBAWH[playerid][15] = CreatePlayerTextDraw(playerid, 128.000, 352.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, GARISBAWH[playerid][15], 29.000, 2.000);
	PlayerTextDrawAlignment(playerid, GARISBAWH[playerid][15], 1);
	PlayerTextDrawColor(playerid, GARISBAWH[playerid][15], 742281471);
	PlayerTextDrawSetShadow(playerid, GARISBAWH[playerid][15], 0);
	PlayerTextDrawSetOutline(playerid, GARISBAWH[playerid][15], 0);
	PlayerTextDrawBackgroundColor(playerid, GARISBAWH[playerid][15], 255);
	PlayerTextDrawFont(playerid, GARISBAWH[playerid][15], 4);
	PlayerTextDrawSetProportional(playerid, GARISBAWH[playerid][15], 1);

	GARISBAWH[playerid][16] = CreatePlayerTextDraw(playerid, 163.000, 352.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, GARISBAWH[playerid][16], 29.000, 2.000);
	PlayerTextDrawAlignment(playerid, GARISBAWH[playerid][16], 1);
	PlayerTextDrawColor(playerid, GARISBAWH[playerid][16], 742281471);
	PlayerTextDrawSetShadow(playerid, GARISBAWH[playerid][16], 0);
	PlayerTextDrawSetOutline(playerid, GARISBAWH[playerid][16], 0);
	PlayerTextDrawBackgroundColor(playerid, GARISBAWH[playerid][16], 255);
	PlayerTextDrawFont(playerid, GARISBAWH[playerid][16], 4);
	PlayerTextDrawSetProportional(playerid, GARISBAWH[playerid][16], 1);

	GARISBAWH[playerid][17] = CreatePlayerTextDraw(playerid, 198.000, 352.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, GARISBAWH[playerid][17], 29.000, 2.000);
	PlayerTextDrawAlignment(playerid, GARISBAWH[playerid][17], 1);
	PlayerTextDrawColor(playerid, GARISBAWH[playerid][17], 742281471);
	PlayerTextDrawSetShadow(playerid, GARISBAWH[playerid][17], 0);
	PlayerTextDrawSetOutline(playerid, GARISBAWH[playerid][17], 0);
	PlayerTextDrawBackgroundColor(playerid, GARISBAWH[playerid][17], 255);
	PlayerTextDrawFont(playerid, GARISBAWH[playerid][17], 4);
	PlayerTextDrawSetProportional(playerid, GARISBAWH[playerid][17], 1);

	GARISBAWH[playerid][18] = CreatePlayerTextDraw(playerid, 232.000, 352.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, GARISBAWH[playerid][18], 29.000, 2.000);
	PlayerTextDrawAlignment(playerid, GARISBAWH[playerid][18], 1);
	PlayerTextDrawColor(playerid, GARISBAWH[playerid][18], 742281471);
	PlayerTextDrawSetShadow(playerid, GARISBAWH[playerid][18], 0);
	PlayerTextDrawSetOutline(playerid, GARISBAWH[playerid][18], 0);
	PlayerTextDrawBackgroundColor(playerid, GARISBAWH[playerid][18], 255);
	PlayerTextDrawFont(playerid, GARISBAWH[playerid][18], 4);
	PlayerTextDrawSetProportional(playerid, GARISBAWH[playerid][18], 1);

	GARISBAWH[playerid][19] = CreatePlayerTextDraw(playerid, 265.000, 352.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, GARISBAWH[playerid][19], 29.000, 2.000);
	PlayerTextDrawAlignment(playerid, GARISBAWH[playerid][19], 1);
	PlayerTextDrawColor(playerid, GARISBAWH[playerid][19], 742281471);
	PlayerTextDrawSetShadow(playerid, GARISBAWH[playerid][19], 0);
	PlayerTextDrawSetOutline(playerid, GARISBAWH[playerid][19], 0);
	PlayerTextDrawBackgroundColor(playerid, GARISBAWH[playerid][19], 255);
	PlayerTextDrawFont(playerid, GARISBAWH[playerid][19], 4);
	PlayerTextDrawSetProportional(playerid, GARISBAWH[playerid][19], 1);

	MODELINVE[playerid][0] = CreatePlayerTextDraw(playerid, 125.000, 178.000, "_"); //SELECT ITEM
	PlayerTextDrawTextSize(playerid, MODELINVE[playerid][0], 35.000, 36.000);
	PlayerTextDrawAlignment(playerid, MODELINVE[playerid][0], 1);
	PlayerTextDrawColor(playerid, MODELINVE[playerid][0], -1);
	PlayerTextDrawSetShadow(playerid, MODELINVE[playerid][0], 0);
	PlayerTextDrawSetOutline(playerid, MODELINVE[playerid][0], 0);
	PlayerTextDrawBackgroundColor(playerid, MODELINVE[playerid][0], 0);
	PlayerTextDrawFont(playerid, MODELINVE[playerid][0], 5);
	PlayerTextDrawSetProportional(playerid, MODELINVE[playerid][0], 0);
	PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][0], 1212);
	PlayerTextDrawSetPreviewRot(playerid, MODELINVE[playerid][0], 0.000, 0.000, 0.000, 1.000);
	PlayerTextDrawSetPreviewVehCol(playerid, MODELINVE[playerid][0], 0, 0);
	PlayerTextDrawSetSelectable(playerid, MODELINVE[playerid][0], 1);

	MODELINVE[playerid][1] = CreatePlayerTextDraw(playerid, 160.000, 178.000, "_");
	PlayerTextDrawTextSize(playerid, MODELINVE[playerid][1], 35.000, 36.000);
	PlayerTextDrawAlignment(playerid, MODELINVE[playerid][1], 1);
	PlayerTextDrawColor(playerid, MODELINVE[playerid][1], -1);
	PlayerTextDrawSetShadow(playerid, MODELINVE[playerid][1], 0);
	PlayerTextDrawSetOutline(playerid, MODELINVE[playerid][1], 0);
	PlayerTextDrawBackgroundColor(playerid, MODELINVE[playerid][1], 0);
	PlayerTextDrawFont(playerid, MODELINVE[playerid][1], 5);
	PlayerTextDrawSetProportional(playerid, MODELINVE[playerid][1], 0);
	PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][1], 1212);
	PlayerTextDrawSetPreviewRot(playerid, MODELINVE[playerid][1], 0.000, 0.000, 0.000, 1.000);
	PlayerTextDrawSetPreviewVehCol(playerid, MODELINVE[playerid][1], 0, 0);
	PlayerTextDrawSetSelectable(playerid, MODELINVE[playerid][1], 1);

	MODELINVE[playerid][2] = CreatePlayerTextDraw(playerid, 195.000, 178.000, "_");
	PlayerTextDrawTextSize(playerid, MODELINVE[playerid][2], 35.000, 36.000);
	PlayerTextDrawAlignment(playerid, MODELINVE[playerid][2], 1);
	PlayerTextDrawColor(playerid, MODELINVE[playerid][2], -1);
	PlayerTextDrawSetShadow(playerid, MODELINVE[playerid][2], 0);
	PlayerTextDrawSetOutline(playerid, MODELINVE[playerid][2], 0);
	PlayerTextDrawBackgroundColor(playerid, MODELINVE[playerid][2], 0);
	PlayerTextDrawFont(playerid, MODELINVE[playerid][2], 5);
	PlayerTextDrawSetProportional(playerid, MODELINVE[playerid][2], 0);
	PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][2], 1212);
	PlayerTextDrawSetPreviewRot(playerid, MODELINVE[playerid][2], 0.000, 0.000, 0.000, 1.000);
	PlayerTextDrawSetPreviewVehCol(playerid, MODELINVE[playerid][2], 0, 0);
	PlayerTextDrawSetSelectable(playerid, MODELINVE[playerid][2], 1);

	MODELINVE[playerid][3] = CreatePlayerTextDraw(playerid, 229.000, 178.000, "_");
	PlayerTextDrawTextSize(playerid, MODELINVE[playerid][3], 35.000, 36.000);
	PlayerTextDrawAlignment(playerid, MODELINVE[playerid][3], 1);
	PlayerTextDrawColor(playerid, MODELINVE[playerid][3], -1);
	PlayerTextDrawSetShadow(playerid, MODELINVE[playerid][3], 0);
	PlayerTextDrawSetOutline(playerid, MODELINVE[playerid][3], 0);
	PlayerTextDrawBackgroundColor(playerid, MODELINVE[playerid][3], 0);
	PlayerTextDrawFont(playerid, MODELINVE[playerid][3], 5);
	PlayerTextDrawSetProportional(playerid, MODELINVE[playerid][3], 0);
	PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][3], 1212);
	PlayerTextDrawSetPreviewRot(playerid, MODELINVE[playerid][3], 0.000, 0.000, 0.000, 1.000);
	PlayerTextDrawSetPreviewVehCol(playerid, MODELINVE[playerid][3], 0, 0);
	PlayerTextDrawSetSelectable(playerid, MODELINVE[playerid][3], 1);

	MODELINVE[playerid][4] = CreatePlayerTextDraw(playerid, 262.000, 178.000, "_");
	PlayerTextDrawTextSize(playerid, MODELINVE[playerid][4], 35.000, 36.000);
	PlayerTextDrawAlignment(playerid, MODELINVE[playerid][4], 1);
	PlayerTextDrawColor(playerid, MODELINVE[playerid][4], -1);
	PlayerTextDrawSetShadow(playerid, MODELINVE[playerid][4], 0);
	PlayerTextDrawSetOutline(playerid, MODELINVE[playerid][4], 0);
	PlayerTextDrawBackgroundColor(playerid, MODELINVE[playerid][4], 0);
	PlayerTextDrawFont(playerid, MODELINVE[playerid][4], 5);
	PlayerTextDrawSetProportional(playerid, MODELINVE[playerid][4], 0);
	PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][4], 1212);
	PlayerTextDrawSetPreviewRot(playerid, MODELINVE[playerid][4], 0.000, 0.000, 0.000, 1.000);
	PlayerTextDrawSetPreviewVehCol(playerid, MODELINVE[playerid][4], 0, 0);
	PlayerTextDrawSetSelectable(playerid, MODELINVE[playerid][4], 1);

	MODELINVE[playerid][5] = CreatePlayerTextDraw(playerid, 125.000, 222.000, "_");
	PlayerTextDrawTextSize(playerid, MODELINVE[playerid][5], 35.000, 36.000);
	PlayerTextDrawAlignment(playerid, MODELINVE[playerid][5], 1);
	PlayerTextDrawColor(playerid, MODELINVE[playerid][5], -1);
	PlayerTextDrawSetShadow(playerid, MODELINVE[playerid][5], 0);
	PlayerTextDrawSetOutline(playerid, MODELINVE[playerid][5], 0);
	PlayerTextDrawBackgroundColor(playerid, MODELINVE[playerid][5], 0);
	PlayerTextDrawFont(playerid, MODELINVE[playerid][5], 5);
	PlayerTextDrawSetProportional(playerid, MODELINVE[playerid][5], 0);
	PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][5], 1212);
	PlayerTextDrawSetPreviewRot(playerid, MODELINVE[playerid][5], 0.000, 0.000, 0.000, 1.000);
	PlayerTextDrawSetPreviewVehCol(playerid, MODELINVE[playerid][5], 0, 0);
	PlayerTextDrawSetSelectable(playerid, MODELINVE[playerid][5], 1);

	MODELINVE[playerid][6] = CreatePlayerTextDraw(playerid, 160.000, 222.000, "_");
	PlayerTextDrawTextSize(playerid, MODELINVE[playerid][6], 35.000, 36.000);
	PlayerTextDrawAlignment(playerid, MODELINVE[playerid][6], 1);
	PlayerTextDrawColor(playerid, MODELINVE[playerid][6], -1);
	PlayerTextDrawSetShadow(playerid, MODELINVE[playerid][6], 0);
	PlayerTextDrawSetOutline(playerid, MODELINVE[playerid][6], 0);
	PlayerTextDrawBackgroundColor(playerid, MODELINVE[playerid][6], 0);
	PlayerTextDrawFont(playerid, MODELINVE[playerid][6], 5);
	PlayerTextDrawSetProportional(playerid, MODELINVE[playerid][6], 0);
	PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][6], 1212);
	PlayerTextDrawSetPreviewRot(playerid, MODELINVE[playerid][6], 0.000, 0.000, 0.000, 1.000);
	PlayerTextDrawSetPreviewVehCol(playerid, MODELINVE[playerid][6], 0, 0);
	PlayerTextDrawSetSelectable(playerid, MODELINVE[playerid][6], 1);

	MODELINVE[playerid][7] = CreatePlayerTextDraw(playerid, 195.000, 222.000, "_");
	PlayerTextDrawTextSize(playerid, MODELINVE[playerid][7], 35.000, 36.000);
	PlayerTextDrawAlignment(playerid, MODELINVE[playerid][7], 1);
	PlayerTextDrawColor(playerid, MODELINVE[playerid][7], -1);
	PlayerTextDrawSetShadow(playerid, MODELINVE[playerid][7], 0);
	PlayerTextDrawSetOutline(playerid, MODELINVE[playerid][7], 0);
	PlayerTextDrawBackgroundColor(playerid, MODELINVE[playerid][7], 0);
	PlayerTextDrawFont(playerid, MODELINVE[playerid][7], 5);
	PlayerTextDrawSetProportional(playerid, MODELINVE[playerid][7], 0);
	PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][7], 1212);
	PlayerTextDrawSetPreviewRot(playerid, MODELINVE[playerid][7], 0.000, 0.000, 0.000, 1.000);
	PlayerTextDrawSetPreviewVehCol(playerid, MODELINVE[playerid][7], 0, 0);
	PlayerTextDrawSetSelectable(playerid, MODELINVE[playerid][7], 1);

	MODELINVE[playerid][8] = CreatePlayerTextDraw(playerid, 229.000, 222.000, "_");
	PlayerTextDrawTextSize(playerid, MODELINVE[playerid][8], 35.000, 36.000);
	PlayerTextDrawAlignment(playerid, MODELINVE[playerid][8], 1);
	PlayerTextDrawColor(playerid, MODELINVE[playerid][8], -1);
	PlayerTextDrawSetShadow(playerid, MODELINVE[playerid][8], 0);
	PlayerTextDrawSetOutline(playerid, MODELINVE[playerid][8], 0);
	PlayerTextDrawBackgroundColor(playerid, MODELINVE[playerid][8], 0);
	PlayerTextDrawFont(playerid, MODELINVE[playerid][8], 5);
	PlayerTextDrawSetProportional(playerid, MODELINVE[playerid][8], 0);
	PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][8], 1212);
	PlayerTextDrawSetPreviewRot(playerid, MODELINVE[playerid][8], 0.000, 0.000, 0.000, 1.000);
	PlayerTextDrawSetPreviewVehCol(playerid, MODELINVE[playerid][8], 0, 0);
	PlayerTextDrawSetSelectable(playerid, MODELINVE[playerid][8], 1);

	MODELINVE[playerid][9] = CreatePlayerTextDraw(playerid, 262.000, 222.000, "_");
	PlayerTextDrawTextSize(playerid, MODELINVE[playerid][9], 35.000, 36.000);
	PlayerTextDrawAlignment(playerid, MODELINVE[playerid][9], 1);
	PlayerTextDrawColor(playerid, MODELINVE[playerid][9], -1);
	PlayerTextDrawSetShadow(playerid, MODELINVE[playerid][9], 0);
	PlayerTextDrawSetOutline(playerid, MODELINVE[playerid][9], 0);
	PlayerTextDrawBackgroundColor(playerid, MODELINVE[playerid][9], 0);
	PlayerTextDrawFont(playerid, MODELINVE[playerid][9], 5);
	PlayerTextDrawSetProportional(playerid, MODELINVE[playerid][9], 0);
	PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][9], 1212);
	PlayerTextDrawSetPreviewRot(playerid, MODELINVE[playerid][9], 0.000, 0.000, 0.000, 1.000);
	PlayerTextDrawSetPreviewVehCol(playerid, MODELINVE[playerid][9], 0, 0);
	PlayerTextDrawSetSelectable(playerid, MODELINVE[playerid][9], 1);

	MODELINVE[playerid][10] = CreatePlayerTextDraw(playerid, 125.000, 269.000, "_");
	PlayerTextDrawTextSize(playerid, MODELINVE[playerid][10], 35.000, 36.000);
	PlayerTextDrawAlignment(playerid, MODELINVE[playerid][10], 1);
	PlayerTextDrawColor(playerid, MODELINVE[playerid][10], -1);
	PlayerTextDrawSetShadow(playerid, MODELINVE[playerid][10], 0);
	PlayerTextDrawSetOutline(playerid, MODELINVE[playerid][10], 0);
	PlayerTextDrawBackgroundColor(playerid, MODELINVE[playerid][10], 0);
	PlayerTextDrawFont(playerid, MODELINVE[playerid][10], 5);
	PlayerTextDrawSetProportional(playerid, MODELINVE[playerid][10], 0);
	PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][10], 1212);
	PlayerTextDrawSetPreviewRot(playerid, MODELINVE[playerid][10], 0.000, 0.000, 0.000, 1.000);
	PlayerTextDrawSetPreviewVehCol(playerid, MODELINVE[playerid][10], 0, 0);
	PlayerTextDrawSetSelectable(playerid, MODELINVE[playerid][10], 1);

	MODELINVE[playerid][11] = CreatePlayerTextDraw(playerid, 160.000, 269.000, "_");
	PlayerTextDrawTextSize(playerid, MODELINVE[playerid][11], 35.000, 36.000);
	PlayerTextDrawAlignment(playerid, MODELINVE[playerid][11], 1);
	PlayerTextDrawColor(playerid, MODELINVE[playerid][11], -1);
	PlayerTextDrawSetShadow(playerid, MODELINVE[playerid][11], 0);
	PlayerTextDrawSetOutline(playerid, MODELINVE[playerid][11], 0);
	PlayerTextDrawBackgroundColor(playerid, MODELINVE[playerid][11], 0);
	PlayerTextDrawFont(playerid, MODELINVE[playerid][11], 5);
	PlayerTextDrawSetProportional(playerid, MODELINVE[playerid][11], 0);
	PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][11], 1212);
	PlayerTextDrawSetPreviewRot(playerid, MODELINVE[playerid][11], 0.000, 0.000, 0.000, 1.000);
	PlayerTextDrawSetPreviewVehCol(playerid, MODELINVE[playerid][11], 0, 0);
	PlayerTextDrawSetSelectable(playerid, MODELINVE[playerid][11], 1);

	MODELINVE[playerid][12] = CreatePlayerTextDraw(playerid, 195.000, 269.000, "_");
	PlayerTextDrawTextSize(playerid, MODELINVE[playerid][12], 35.000, 36.000);
	PlayerTextDrawAlignment(playerid, MODELINVE[playerid][12], 1);
	PlayerTextDrawColor(playerid, MODELINVE[playerid][12], -1);
	PlayerTextDrawSetShadow(playerid, MODELINVE[playerid][12], 0);
	PlayerTextDrawSetOutline(playerid, MODELINVE[playerid][12], 0);
	PlayerTextDrawBackgroundColor(playerid, MODELINVE[playerid][12], 0);
	PlayerTextDrawFont(playerid, MODELINVE[playerid][12], 5);
	PlayerTextDrawSetProportional(playerid, MODELINVE[playerid][12], 0);
	PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][12], 1212);
	PlayerTextDrawSetPreviewRot(playerid, MODELINVE[playerid][12], 0.000, 0.000, 0.000, 1.000);
	PlayerTextDrawSetPreviewVehCol(playerid, MODELINVE[playerid][12], 0, 0);
	PlayerTextDrawSetSelectable(playerid, MODELINVE[playerid][12], 1);

	MODELINVE[playerid][13] = CreatePlayerTextDraw(playerid, 229.000, 269.000, "_");
	PlayerTextDrawTextSize(playerid, MODELINVE[playerid][13], 35.000, 36.000);
	PlayerTextDrawAlignment(playerid, MODELINVE[playerid][13], 1);
	PlayerTextDrawColor(playerid, MODELINVE[playerid][13], -1);
	PlayerTextDrawSetShadow(playerid, MODELINVE[playerid][13], 0);
	PlayerTextDrawSetOutline(playerid, MODELINVE[playerid][13], 0);
	PlayerTextDrawBackgroundColor(playerid, MODELINVE[playerid][13], 0);
	PlayerTextDrawFont(playerid, MODELINVE[playerid][13], 5);
	PlayerTextDrawSetProportional(playerid, MODELINVE[playerid][13], 0);
	PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][13], 1212);
	PlayerTextDrawSetPreviewRot(playerid, MODELINVE[playerid][13], 0.000, 0.000, 0.000, 1.000);
	PlayerTextDrawSetPreviewVehCol(playerid, MODELINVE[playerid][13], 0, 0);
	PlayerTextDrawSetSelectable(playerid, MODELINVE[playerid][13], 1);

	MODELINVE[playerid][14] = CreatePlayerTextDraw(playerid, 262.000, 269.000, "_");
	PlayerTextDrawTextSize(playerid, MODELINVE[playerid][14], 35.000, 36.000);
	PlayerTextDrawAlignment(playerid, MODELINVE[playerid][14], 1);
	PlayerTextDrawColor(playerid, MODELINVE[playerid][14], -1);
	PlayerTextDrawSetShadow(playerid, MODELINVE[playerid][14], 0);
	PlayerTextDrawSetOutline(playerid, MODELINVE[playerid][14], 0);
	PlayerTextDrawBackgroundColor(playerid, MODELINVE[playerid][14], 0);
	PlayerTextDrawFont(playerid, MODELINVE[playerid][14], 5);
	PlayerTextDrawSetProportional(playerid, MODELINVE[playerid][14], 0);
	PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][14], 1212);
	PlayerTextDrawSetPreviewRot(playerid, MODELINVE[playerid][14], 0.000, 0.000, 0.000, 1.000);
	PlayerTextDrawSetPreviewVehCol(playerid, MODELINVE[playerid][14], 0, 0);
	PlayerTextDrawSetSelectable(playerid, MODELINVE[playerid][14], 1);

	MODELINVE[playerid][15] = CreatePlayerTextDraw(playerid, 125.000, 315.000, "_");
	PlayerTextDrawTextSize(playerid, MODELINVE[playerid][15], 35.000, 36.000);
	PlayerTextDrawAlignment(playerid, MODELINVE[playerid][15], 1);
	PlayerTextDrawColor(playerid, MODELINVE[playerid][15], -1);
	PlayerTextDrawSetShadow(playerid, MODELINVE[playerid][15], 0);
	PlayerTextDrawSetOutline(playerid, MODELINVE[playerid][15], 0);
	PlayerTextDrawBackgroundColor(playerid, MODELINVE[playerid][15], 0);
	PlayerTextDrawFont(playerid, MODELINVE[playerid][15], 5);
	PlayerTextDrawSetProportional(playerid, MODELINVE[playerid][15], 0);
	PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][15], 1212);
	PlayerTextDrawSetPreviewRot(playerid, MODELINVE[playerid][15], 0.000, 0.000, 0.000, 1.000);
	PlayerTextDrawSetPreviewVehCol(playerid, MODELINVE[playerid][15], 0, 0);
	PlayerTextDrawSetSelectable(playerid, MODELINVE[playerid][15], 1);

	MODELINVE[playerid][16] = CreatePlayerTextDraw(playerid, 160.000, 315.000, "_");
	PlayerTextDrawTextSize(playerid, MODELINVE[playerid][16], 35.000, 36.000);
	PlayerTextDrawAlignment(playerid, MODELINVE[playerid][16], 1);
	PlayerTextDrawColor(playerid, MODELINVE[playerid][16], -1);
	PlayerTextDrawSetShadow(playerid, MODELINVE[playerid][16], 0);
	PlayerTextDrawSetOutline(playerid, MODELINVE[playerid][16], 0);
	PlayerTextDrawBackgroundColor(playerid, MODELINVE[playerid][16], 0);
	PlayerTextDrawFont(playerid, MODELINVE[playerid][16], 5);
	PlayerTextDrawSetProportional(playerid, MODELINVE[playerid][16], 0);
	PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][16], 1212);
	PlayerTextDrawSetPreviewRot(playerid, MODELINVE[playerid][16], 0.000, 0.000, 0.000, 1.000);
	PlayerTextDrawSetPreviewVehCol(playerid, MODELINVE[playerid][16], 0, 0);
	PlayerTextDrawSetSelectable(playerid, MODELINVE[playerid][16], 1);

	MODELINVE[playerid][17] = CreatePlayerTextDraw(playerid, 195.000, 315.000, "_");
	PlayerTextDrawTextSize(playerid, MODELINVE[playerid][17], 35.000, 36.000);
	PlayerTextDrawAlignment(playerid, MODELINVE[playerid][17], 1);
	PlayerTextDrawColor(playerid, MODELINVE[playerid][17], -1);
	PlayerTextDrawSetShadow(playerid, MODELINVE[playerid][17], 0);
	PlayerTextDrawSetOutline(playerid, MODELINVE[playerid][17], 0);
	PlayerTextDrawBackgroundColor(playerid, MODELINVE[playerid][17], 0);
	PlayerTextDrawFont(playerid, MODELINVE[playerid][17], 5);
	PlayerTextDrawSetProportional(playerid, MODELINVE[playerid][17], 0);
	PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][17], 1212);
	PlayerTextDrawSetPreviewRot(playerid, MODELINVE[playerid][17], 0.000, 0.000, 0.000, 1.000);
	PlayerTextDrawSetPreviewVehCol(playerid, MODELINVE[playerid][17], 0, 0);
	PlayerTextDrawSetSelectable(playerid, MODELINVE[playerid][17], 1);

	MODELINVE[playerid][18] = CreatePlayerTextDraw(playerid, 229.000, 315.000, "_");
	PlayerTextDrawTextSize(playerid, MODELINVE[playerid][18], 35.000, 36.000);
	PlayerTextDrawAlignment(playerid, MODELINVE[playerid][18], 1);
	PlayerTextDrawColor(playerid, MODELINVE[playerid][18], -1);
	PlayerTextDrawSetShadow(playerid, MODELINVE[playerid][18], 0);
	PlayerTextDrawSetOutline(playerid, MODELINVE[playerid][18], 0);
	PlayerTextDrawBackgroundColor(playerid, MODELINVE[playerid][18], 0);
	PlayerTextDrawFont(playerid, MODELINVE[playerid][18], 5);
	PlayerTextDrawSetProportional(playerid, MODELINVE[playerid][18], 0);
	PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][18], 1212);
	PlayerTextDrawSetPreviewRot(playerid, MODELINVE[playerid][18], 0.000, 0.000, 0.000, 1.000);
	PlayerTextDrawSetPreviewVehCol(playerid, MODELINVE[playerid][18], 0, 0);
	PlayerTextDrawSetSelectable(playerid, MODELINVE[playerid][18], 1);

	MODELINVE[playerid][19] = CreatePlayerTextDraw(playerid, 262.000, 315.000, "_");
	PlayerTextDrawTextSize(playerid, MODELINVE[playerid][19], 35.000, 36.000);
	PlayerTextDrawAlignment(playerid, MODELINVE[playerid][19], 1);
	PlayerTextDrawColor(playerid, MODELINVE[playerid][19], -1);
	PlayerTextDrawSetShadow(playerid, MODELINVE[playerid][19], 0);
	PlayerTextDrawSetOutline(playerid, MODELINVE[playerid][19], 0);
	PlayerTextDrawBackgroundColor(playerid, MODELINVE[playerid][19], 0);
	PlayerTextDrawFont(playerid, MODELINVE[playerid][19], 5);
	PlayerTextDrawSetProportional(playerid, MODELINVE[playerid][19], 0);
	PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][19], 1212);
	PlayerTextDrawSetPreviewRot(playerid, MODELINVE[playerid][19], 0.000, 0.000, 0.000, 1.000);
	PlayerTextDrawSetPreviewVehCol(playerid, MODELINVE[playerid][19], 0, 0);
	PlayerTextDrawSetSelectable(playerid, MODELINVE[playerid][19], 1);

	NAMEINVE[playerid][0] = CreatePlayerTextDraw(playerid, 129.000, 176.000, "Money"); //nama barang
	PlayerTextDrawLetterSize(playerid, NAMEINVE[playerid][0], 0.108, 0.598);
	PlayerTextDrawAlignment(playerid, NAMEINVE[playerid][0], 1);
	PlayerTextDrawColor(playerid, NAMEINVE[playerid][0], -1);
	PlayerTextDrawSetShadow(playerid, NAMEINVE[playerid][0], 0);
	PlayerTextDrawSetOutline(playerid, NAMEINVE[playerid][0], 0);
	PlayerTextDrawBackgroundColor(playerid, NAMEINVE[playerid][0], 150);
	PlayerTextDrawFont(playerid, NAMEINVE[playerid][0], 1);
	PlayerTextDrawSetProportional(playerid, NAMEINVE[playerid][0], 1);

	NAMEINVE[playerid][1] = CreatePlayerTextDraw(playerid, 164.000, 176.000, "Money");
	PlayerTextDrawLetterSize(playerid, NAMEINVE[playerid][1], 0.108, 0.598);
	PlayerTextDrawAlignment(playerid, NAMEINVE[playerid][1], 1);
	PlayerTextDrawColor(playerid, NAMEINVE[playerid][1], -1);
	PlayerTextDrawSetShadow(playerid, NAMEINVE[playerid][1], 0);
	PlayerTextDrawSetOutline(playerid, NAMEINVE[playerid][1], 0);
	PlayerTextDrawBackgroundColor(playerid, NAMEINVE[playerid][1], 150);
	PlayerTextDrawFont(playerid, NAMEINVE[playerid][1], 1);
	PlayerTextDrawSetProportional(playerid, NAMEINVE[playerid][1], 1);

	NAMEINVE[playerid][2] = CreatePlayerTextDraw(playerid, 199.000, 176.000, "Money");
	PlayerTextDrawLetterSize(playerid, NAMEINVE[playerid][2], 0.108, 0.598);
	PlayerTextDrawAlignment(playerid, NAMEINVE[playerid][2], 1);
	PlayerTextDrawColor(playerid, NAMEINVE[playerid][2], -1);
	PlayerTextDrawSetShadow(playerid, NAMEINVE[playerid][2], 0);
	PlayerTextDrawSetOutline(playerid, NAMEINVE[playerid][2], 0);
	PlayerTextDrawBackgroundColor(playerid, NAMEINVE[playerid][2], 150);
	PlayerTextDrawFont(playerid, NAMEINVE[playerid][2], 1);
	PlayerTextDrawSetProportional(playerid, NAMEINVE[playerid][2], 1);

	NAMEINVE[playerid][3] = CreatePlayerTextDraw(playerid, 233.000, 176.000, "Money");
	PlayerTextDrawLetterSize(playerid, NAMEINVE[playerid][3], 0.108, 0.598);
	PlayerTextDrawAlignment(playerid, NAMEINVE[playerid][3], 1);
	PlayerTextDrawColor(playerid, NAMEINVE[playerid][3], -1);
	PlayerTextDrawSetShadow(playerid, NAMEINVE[playerid][3], 0);
	PlayerTextDrawSetOutline(playerid, NAMEINVE[playerid][3], 0);
	PlayerTextDrawBackgroundColor(playerid, NAMEINVE[playerid][3], 150);
	PlayerTextDrawFont(playerid, NAMEINVE[playerid][3], 1);
	PlayerTextDrawSetProportional(playerid, NAMEINVE[playerid][3], 1);

	NAMEINVE[playerid][4] = CreatePlayerTextDraw(playerid, 266.000, 176.000, "Money");
	PlayerTextDrawLetterSize(playerid, NAMEINVE[playerid][4], 0.108, 0.598);
	PlayerTextDrawAlignment(playerid, NAMEINVE[playerid][4], 1);
	PlayerTextDrawColor(playerid, NAMEINVE[playerid][4], -1);
	PlayerTextDrawSetShadow(playerid, NAMEINVE[playerid][4], 0);
	PlayerTextDrawSetOutline(playerid, NAMEINVE[playerid][4], 0);
	PlayerTextDrawBackgroundColor(playerid, NAMEINVE[playerid][4], 150);
	PlayerTextDrawFont(playerid, NAMEINVE[playerid][4], 1);
	PlayerTextDrawSetProportional(playerid, NAMEINVE[playerid][4], 1);

	NAMEINVE[playerid][5] = CreatePlayerTextDraw(playerid, 129.000, 221.000, "Money");
	PlayerTextDrawLetterSize(playerid, NAMEINVE[playerid][5], 0.108, 0.598);
	PlayerTextDrawAlignment(playerid, NAMEINVE[playerid][5], 1);
	PlayerTextDrawColor(playerid, NAMEINVE[playerid][5], -1);
	PlayerTextDrawSetShadow(playerid, NAMEINVE[playerid][5], 0);
	PlayerTextDrawSetOutline(playerid, NAMEINVE[playerid][5], 0);
	PlayerTextDrawBackgroundColor(playerid, NAMEINVE[playerid][5], 150);
	PlayerTextDrawFont(playerid, NAMEINVE[playerid][5], 1);
	PlayerTextDrawSetProportional(playerid, NAMEINVE[playerid][5], 1);

	NAMEINVE[playerid][6] = CreatePlayerTextDraw(playerid, 164.000, 221.000, "Money");
	PlayerTextDrawLetterSize(playerid, NAMEINVE[playerid][6], 0.108, 0.598);
	PlayerTextDrawAlignment(playerid, NAMEINVE[playerid][6], 1);
	PlayerTextDrawColor(playerid, NAMEINVE[playerid][6], -1);
	PlayerTextDrawSetShadow(playerid, NAMEINVE[playerid][6], 0);
	PlayerTextDrawSetOutline(playerid, NAMEINVE[playerid][6], 0);
	PlayerTextDrawBackgroundColor(playerid, NAMEINVE[playerid][6], 150);
	PlayerTextDrawFont(playerid, NAMEINVE[playerid][6], 1);
	PlayerTextDrawSetProportional(playerid, NAMEINVE[playerid][6], 1);

	NAMEINVE[playerid][7] = CreatePlayerTextDraw(playerid, 199.000, 221.000, "Money");
	PlayerTextDrawLetterSize(playerid, NAMEINVE[playerid][7], 0.108, 0.598);
	PlayerTextDrawAlignment(playerid, NAMEINVE[playerid][7], 1);
	PlayerTextDrawColor(playerid, NAMEINVE[playerid][7], -1);
	PlayerTextDrawSetShadow(playerid, NAMEINVE[playerid][7], 0);
	PlayerTextDrawSetOutline(playerid, NAMEINVE[playerid][7], 0);
	PlayerTextDrawBackgroundColor(playerid, NAMEINVE[playerid][7], 150);
	PlayerTextDrawFont(playerid, NAMEINVE[playerid][7], 1);
	PlayerTextDrawSetProportional(playerid, NAMEINVE[playerid][7], 1);

	NAMEINVE[playerid][8] = CreatePlayerTextDraw(playerid, 233.000, 221.000, "Money");
	PlayerTextDrawLetterSize(playerid, NAMEINVE[playerid][8], 0.108, 0.598);
	PlayerTextDrawAlignment(playerid, NAMEINVE[playerid][8], 1);
	PlayerTextDrawColor(playerid, NAMEINVE[playerid][8], -1);
	PlayerTextDrawSetShadow(playerid, NAMEINVE[playerid][8], 0);
	PlayerTextDrawSetOutline(playerid, NAMEINVE[playerid][8], 0);
	PlayerTextDrawBackgroundColor(playerid, NAMEINVE[playerid][8], 150);
	PlayerTextDrawFont(playerid, NAMEINVE[playerid][8], 1);
	PlayerTextDrawSetProportional(playerid, NAMEINVE[playerid][8], 1);

	NAMEINVE[playerid][9] = CreatePlayerTextDraw(playerid, 266.000, 221.000, "Money");
	PlayerTextDrawLetterSize(playerid, NAMEINVE[playerid][9], 0.108, 0.598);
	PlayerTextDrawAlignment(playerid, NAMEINVE[playerid][9], 1);
	PlayerTextDrawColor(playerid, NAMEINVE[playerid][9], -1);
	PlayerTextDrawSetShadow(playerid, NAMEINVE[playerid][9], 0);
	PlayerTextDrawSetOutline(playerid, NAMEINVE[playerid][9], 0);
	PlayerTextDrawBackgroundColor(playerid, NAMEINVE[playerid][9], 150);
	PlayerTextDrawFont(playerid, NAMEINVE[playerid][9], 1);
	PlayerTextDrawSetProportional(playerid, NAMEINVE[playerid][9], 1);

	NAMEINVE[playerid][10] = CreatePlayerTextDraw(playerid, 129.000, 268.000, "Money");
	PlayerTextDrawLetterSize(playerid, NAMEINVE[playerid][10], 0.108, 0.598);
	PlayerTextDrawAlignment(playerid, NAMEINVE[playerid][10], 1);
	PlayerTextDrawColor(playerid, NAMEINVE[playerid][10], -1);
	PlayerTextDrawSetShadow(playerid, NAMEINVE[playerid][10], 0);
	PlayerTextDrawSetOutline(playerid, NAMEINVE[playerid][10], 0);
	PlayerTextDrawBackgroundColor(playerid, NAMEINVE[playerid][10], 150);
	PlayerTextDrawFont(playerid, NAMEINVE[playerid][10], 1);
	PlayerTextDrawSetProportional(playerid, NAMEINVE[playerid][10], 1);

	NAMEINVE[playerid][11] = CreatePlayerTextDraw(playerid, 164.000, 268.000, "Money");
	PlayerTextDrawLetterSize(playerid, NAMEINVE[playerid][11], 0.108, 0.598);
	PlayerTextDrawAlignment(playerid, NAMEINVE[playerid][11], 1);
	PlayerTextDrawColor(playerid, NAMEINVE[playerid][11], -1);
	PlayerTextDrawSetShadow(playerid, NAMEINVE[playerid][11], 0);
	PlayerTextDrawSetOutline(playerid, NAMEINVE[playerid][11], 0);
	PlayerTextDrawBackgroundColor(playerid, NAMEINVE[playerid][11], 150);
	PlayerTextDrawFont(playerid, NAMEINVE[playerid][11], 1);
	PlayerTextDrawSetProportional(playerid, NAMEINVE[playerid][11], 1);

	NAMEINVE[playerid][12] = CreatePlayerTextDraw(playerid, 199.000, 268.000, "Money");
	PlayerTextDrawLetterSize(playerid, NAMEINVE[playerid][12], 0.108, 0.598);
	PlayerTextDrawAlignment(playerid, NAMEINVE[playerid][12], 1);
	PlayerTextDrawColor(playerid, NAMEINVE[playerid][12], -1);
	PlayerTextDrawSetShadow(playerid, NAMEINVE[playerid][12], 0);
	PlayerTextDrawSetOutline(playerid, NAMEINVE[playerid][12], 0);
	PlayerTextDrawBackgroundColor(playerid, NAMEINVE[playerid][12], 150);
	PlayerTextDrawFont(playerid, NAMEINVE[playerid][12], 1);
	PlayerTextDrawSetProportional(playerid, NAMEINVE[playerid][12], 1);

	NAMEINVE[playerid][13] = CreatePlayerTextDraw(playerid, 233.000, 268.000, "Money");
	PlayerTextDrawLetterSize(playerid, NAMEINVE[playerid][13], 0.108, 0.598);
	PlayerTextDrawAlignment(playerid, NAMEINVE[playerid][13], 1);
	PlayerTextDrawColor(playerid, NAMEINVE[playerid][13], -1);
	PlayerTextDrawSetShadow(playerid, NAMEINVE[playerid][13], 0);
	PlayerTextDrawSetOutline(playerid, NAMEINVE[playerid][13], 0);
	PlayerTextDrawBackgroundColor(playerid, NAMEINVE[playerid][13], 150);
	PlayerTextDrawFont(playerid, NAMEINVE[playerid][13], 1);
	PlayerTextDrawSetProportional(playerid, NAMEINVE[playerid][13], 1);

	NAMEINVE[playerid][14] = CreatePlayerTextDraw(playerid, 266.000, 268.000, "Money");
	PlayerTextDrawLetterSize(playerid, NAMEINVE[playerid][14], 0.108, 0.598);
	PlayerTextDrawAlignment(playerid, NAMEINVE[playerid][14], 1);
	PlayerTextDrawColor(playerid, NAMEINVE[playerid][14], -1);
	PlayerTextDrawSetShadow(playerid, NAMEINVE[playerid][14], 0);
	PlayerTextDrawSetOutline(playerid, NAMEINVE[playerid][14], 0);
	PlayerTextDrawBackgroundColor(playerid, NAMEINVE[playerid][14], 150);
	PlayerTextDrawFont(playerid, NAMEINVE[playerid][14], 1);
	PlayerTextDrawSetProportional(playerid, NAMEINVE[playerid][14], 1);

	NAMEINVE[playerid][15] = CreatePlayerTextDraw(playerid, 129.000, 314.000, "Money");
	PlayerTextDrawLetterSize(playerid, NAMEINVE[playerid][15], 0.108, 0.598);
	PlayerTextDrawAlignment(playerid, NAMEINVE[playerid][15], 1);
	PlayerTextDrawColor(playerid, NAMEINVE[playerid][15], -1);
	PlayerTextDrawSetShadow(playerid, NAMEINVE[playerid][15], 0);
	PlayerTextDrawSetOutline(playerid, NAMEINVE[playerid][15], 0);
	PlayerTextDrawBackgroundColor(playerid, NAMEINVE[playerid][15], 150);
	PlayerTextDrawFont(playerid, NAMEINVE[playerid][15], 1);
	PlayerTextDrawSetProportional(playerid, NAMEINVE[playerid][15], 1);

	NAMEINVE[playerid][16] = CreatePlayerTextDraw(playerid, 164.000, 314.000, "Money");
	PlayerTextDrawLetterSize(playerid, NAMEINVE[playerid][16], 0.108, 0.598);
	PlayerTextDrawAlignment(playerid, NAMEINVE[playerid][16], 1);
	PlayerTextDrawColor(playerid, NAMEINVE[playerid][16], -1);
	PlayerTextDrawSetShadow(playerid, NAMEINVE[playerid][16], 0);
	PlayerTextDrawSetOutline(playerid, NAMEINVE[playerid][16], 0);
	PlayerTextDrawBackgroundColor(playerid, NAMEINVE[playerid][16], 150);
	PlayerTextDrawFont(playerid, NAMEINVE[playerid][16], 1);
	PlayerTextDrawSetProportional(playerid, NAMEINVE[playerid][16], 1);

	NAMEINVE[playerid][17] = CreatePlayerTextDraw(playerid, 199.000, 314.000, "Money");
	PlayerTextDrawLetterSize(playerid, NAMEINVE[playerid][17], 0.108, 0.598);
	PlayerTextDrawAlignment(playerid, NAMEINVE[playerid][17], 1);
	PlayerTextDrawColor(playerid, NAMEINVE[playerid][17], -1);
	PlayerTextDrawSetShadow(playerid, NAMEINVE[playerid][17], 0);
	PlayerTextDrawSetOutline(playerid, NAMEINVE[playerid][17], 0);
	PlayerTextDrawBackgroundColor(playerid, NAMEINVE[playerid][17], 150);
	PlayerTextDrawFont(playerid, NAMEINVE[playerid][17], 1);
	PlayerTextDrawSetProportional(playerid, NAMEINVE[playerid][17], 1);

	NAMEINVE[playerid][18] = CreatePlayerTextDraw(playerid, 233.000, 314.000, "Money");
	PlayerTextDrawLetterSize(playerid, NAMEINVE[playerid][18], 0.108, 0.598);
	PlayerTextDrawAlignment(playerid, NAMEINVE[playerid][18], 1);
	PlayerTextDrawColor(playerid, NAMEINVE[playerid][18], -1);
	PlayerTextDrawSetShadow(playerid, NAMEINVE[playerid][18], 0);
	PlayerTextDrawSetOutline(playerid, NAMEINVE[playerid][18], 0);
	PlayerTextDrawBackgroundColor(playerid, NAMEINVE[playerid][18], 150);
	PlayerTextDrawFont(playerid, NAMEINVE[playerid][18], 1);
	PlayerTextDrawSetProportional(playerid, NAMEINVE[playerid][18], 1);

	NAMEINVE[playerid][19] = CreatePlayerTextDraw(playerid, 266.000, 314.000, "Money");
	PlayerTextDrawLetterSize(playerid, NAMEINVE[playerid][19], 0.108, 0.598);
	PlayerTextDrawAlignment(playerid, NAMEINVE[playerid][19], 1);
	PlayerTextDrawColor(playerid, NAMEINVE[playerid][19], -1);
	PlayerTextDrawSetShadow(playerid, NAMEINVE[playerid][19], 0);
	PlayerTextDrawSetOutline(playerid, NAMEINVE[playerid][19], 0);
	PlayerTextDrawBackgroundColor(playerid, NAMEINVE[playerid][19], 150);
	PlayerTextDrawFont(playerid, NAMEINVE[playerid][19], 1);
	PlayerTextDrawSetProportional(playerid, NAMEINVE[playerid][19], 1);

	JUMLHBRANGINV[playerid][0] = CreatePlayerTextDraw(playerid, 129.000, 209.000, "100x"); //jumalh barang
	PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV[playerid][0], 0.079, 0.419);
	PlayerTextDrawAlignment(playerid, JUMLHBRANGINV[playerid][0], 1);
	PlayerTextDrawColor(playerid, JUMLHBRANGINV[playerid][0], -1);
	PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV[playerid][0], 0);
	PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV[playerid][0], 0);
	PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV[playerid][0], 150);
	PlayerTextDrawFont(playerid, JUMLHBRANGINV[playerid][0], 1);
	PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV[playerid][0], 1);

	JUMLHBRANGINV[playerid][1] = CreatePlayerTextDraw(playerid, 164.000, 209.000, "100x");
	PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV[playerid][1], 0.079, 0.419);
	PlayerTextDrawAlignment(playerid, JUMLHBRANGINV[playerid][1], 1);
	PlayerTextDrawColor(playerid, JUMLHBRANGINV[playerid][1], -1);
	PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV[playerid][1], 0);
	PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV[playerid][1], 0);
	PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV[playerid][1], 150);
	PlayerTextDrawFont(playerid, JUMLHBRANGINV[playerid][1], 1);
	PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV[playerid][1], 1);

	JUMLHBRANGINV[playerid][2] = CreatePlayerTextDraw(playerid, 199.000, 209.000, "100x");
	PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV[playerid][2], 0.079, 0.419);
	PlayerTextDrawAlignment(playerid, JUMLHBRANGINV[playerid][2], 1);
	PlayerTextDrawColor(playerid, JUMLHBRANGINV[playerid][2], -1);
	PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV[playerid][2], 0);
	PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV[playerid][2], 0);
	PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV[playerid][2], 150);
	PlayerTextDrawFont(playerid, JUMLHBRANGINV[playerid][2], 1);
	PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV[playerid][2], 1);

	JUMLHBRANGINV[playerid][3] = CreatePlayerTextDraw(playerid, 233.000, 209.000, "100x");
	PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV[playerid][3], 0.079, 0.419);
	PlayerTextDrawAlignment(playerid, JUMLHBRANGINV[playerid][3], 1);
	PlayerTextDrawColor(playerid, JUMLHBRANGINV[playerid][3], -1);
	PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV[playerid][3], 0);
	PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV[playerid][3], 0);
	PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV[playerid][3], 150);
	PlayerTextDrawFont(playerid, JUMLHBRANGINV[playerid][3], 1);
	PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV[playerid][3], 1);

	JUMLHBRANGINV[playerid][4] = CreatePlayerTextDraw(playerid, 266.000, 209.000, "100x");
	PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV[playerid][4], 0.079, 0.419);
	PlayerTextDrawAlignment(playerid, JUMLHBRANGINV[playerid][4], 1);
	PlayerTextDrawColor(playerid, JUMLHBRANGINV[playerid][4], -1);
	PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV[playerid][4], 0);
	PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV[playerid][4], 0);
	PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV[playerid][4], 150);
	PlayerTextDrawFont(playerid, JUMLHBRANGINV[playerid][4], 1);
	PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV[playerid][4], 1);

	JUMLHBRANGINV[playerid][5] = CreatePlayerTextDraw(playerid, 129.000, 253.000, "100x");
	PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV[playerid][5], 0.079, 0.419);
	PlayerTextDrawAlignment(playerid, JUMLHBRANGINV[playerid][5], 1);
	PlayerTextDrawColor(playerid, JUMLHBRANGINV[playerid][5], -1);
	PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV[playerid][5], 0);
	PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV[playerid][5], 0);
	PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV[playerid][5], 150);
	PlayerTextDrawFont(playerid, JUMLHBRANGINV[playerid][5], 1);
	PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV[playerid][5], 1);

	JUMLHBRANGINV[playerid][6] = CreatePlayerTextDraw(playerid, 164.000, 253.000, "100x");
	PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV[playerid][6], 0.079, 0.419);
	PlayerTextDrawAlignment(playerid, JUMLHBRANGINV[playerid][6], 1);
	PlayerTextDrawColor(playerid, JUMLHBRANGINV[playerid][6], -1);
	PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV[playerid][6], 0);
	PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV[playerid][6], 0);
	PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV[playerid][6], 150);
	PlayerTextDrawFont(playerid, JUMLHBRANGINV[playerid][6], 1);
	PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV[playerid][6], 1);

	JUMLHBRANGINV[playerid][7] = CreatePlayerTextDraw(playerid, 119.000, 253.000, "100x");
	PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV[playerid][7], 0.079, 0.419);
	PlayerTextDrawAlignment(playerid, JUMLHBRANGINV[playerid][7], 1);
	PlayerTextDrawColor(playerid, JUMLHBRANGINV[playerid][7], -1);
	PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV[playerid][7], 0);
	PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV[playerid][7], 0);
	PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV[playerid][7], 150);
	PlayerTextDrawFont(playerid, JUMLHBRANGINV[playerid][7], 1);
	PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV[playerid][7], 1);

	JUMLHBRANGINV[playerid][8] = CreatePlayerTextDraw(playerid, 233.000, 253.000, "100x");
	PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV[playerid][8], 0.079, 0.419);
	PlayerTextDrawAlignment(playerid, JUMLHBRANGINV[playerid][8], 1);
	PlayerTextDrawColor(playerid, JUMLHBRANGINV[playerid][8], -1);
	PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV[playerid][8], 0);
	PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV[playerid][8], 0);
	PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV[playerid][8], 150);
	PlayerTextDrawFont(playerid, JUMLHBRANGINV[playerid][8], 1);
	PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV[playerid][8], 1);

	JUMLHBRANGINV[playerid][9] = CreatePlayerTextDraw(playerid, 266.000, 253.000, "100x");
	PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV[playerid][9], 0.079, 0.419);
	PlayerTextDrawAlignment(playerid, JUMLHBRANGINV[playerid][9], 1);
	PlayerTextDrawColor(playerid, JUMLHBRANGINV[playerid][9], -1);
	PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV[playerid][9], 0);
	PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV[playerid][9], 0);
	PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV[playerid][9], 150);
	PlayerTextDrawFont(playerid, JUMLHBRANGINV[playerid][9], 1);
	PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV[playerid][9], 1);

	JUMLHBRANGINV[playerid][10] = CreatePlayerTextDraw(playerid, 129.000, 300.000, "100x");
	PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV[playerid][10], 0.079, 0.419);
	PlayerTextDrawAlignment(playerid, JUMLHBRANGINV[playerid][10], 1);
	PlayerTextDrawColor(playerid, JUMLHBRANGINV[playerid][10], -1);
	PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV[playerid][10], 0);
	PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV[playerid][10], 0);
	PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV[playerid][10], 150);
	PlayerTextDrawFont(playerid, JUMLHBRANGINV[playerid][10], 1);
	PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV[playerid][10], 1);

	JUMLHBRANGINV[playerid][11] = CreatePlayerTextDraw(playerid, 164.000, 300.000, "100x");
	PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV[playerid][11], 0.079, 0.419);
	PlayerTextDrawAlignment(playerid, JUMLHBRANGINV[playerid][11], 1);
	PlayerTextDrawColor(playerid, JUMLHBRANGINV[playerid][11], -1);
	PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV[playerid][11], 0);
	PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV[playerid][11], 0);
	PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV[playerid][11], 150);
	PlayerTextDrawFont(playerid, JUMLHBRANGINV[playerid][11], 1);
	PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV[playerid][11], 1);

	JUMLHBRANGINV[playerid][12] = CreatePlayerTextDraw(playerid, 119.000, 300.000, "100x");
	PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV[playerid][12], 0.079, 0.419);
	PlayerTextDrawAlignment(playerid, JUMLHBRANGINV[playerid][12], 1);
	PlayerTextDrawColor(playerid, JUMLHBRANGINV[playerid][12], -1);
	PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV[playerid][12], 0);
	PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV[playerid][12], 0);
	PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV[playerid][12], 150);
	PlayerTextDrawFont(playerid, JUMLHBRANGINV[playerid][12], 1);
	PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV[playerid][12], 1);

	JUMLHBRANGINV[playerid][13] = CreatePlayerTextDraw(playerid, 233.000, 300.000, "100x");
	PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV[playerid][13], 0.079, 0.419);
	PlayerTextDrawAlignment(playerid, JUMLHBRANGINV[playerid][13], 1);
	PlayerTextDrawColor(playerid, JUMLHBRANGINV[playerid][13], -1);
	PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV[playerid][13], 0);
	PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV[playerid][13], 0);
	PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV[playerid][13], 150);
	PlayerTextDrawFont(playerid, JUMLHBRANGINV[playerid][13], 1);
	PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV[playerid][13], 1);

	JUMLHBRANGINV[playerid][14] = CreatePlayerTextDraw(playerid, 266.000, 300.000, "100x");
	PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV[playerid][14], 0.079, 0.419);
	PlayerTextDrawAlignment(playerid, JUMLHBRANGINV[playerid][14], 1);
	PlayerTextDrawColor(playerid, JUMLHBRANGINV[playerid][14], -1);
	PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV[playerid][14], 0);
	PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV[playerid][14], 0);
	PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV[playerid][14], 150);
	PlayerTextDrawFont(playerid, JUMLHBRANGINV[playerid][14], 1);
	PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV[playerid][14], 1);

	JUMLHBRANGINV[playerid][15] = CreatePlayerTextDraw(playerid, 129.000, 346.000, "100x");
	PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV[playerid][15], 0.079, 0.419);
	PlayerTextDrawAlignment(playerid, JUMLHBRANGINV[playerid][15], 1);
	PlayerTextDrawColor(playerid, JUMLHBRANGINV[playerid][15], -1);
	PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV[playerid][15], 0);
	PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV[playerid][15], 0);
	PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV[playerid][15], 150);
	PlayerTextDrawFont(playerid, JUMLHBRANGINV[playerid][15], 1);
	PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV[playerid][15], 1);

	JUMLHBRANGINV[playerid][16] = CreatePlayerTextDraw(playerid, 164.000, 346.000, "100x");
	PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV[playerid][16], 0.079, 0.419);
	PlayerTextDrawAlignment(playerid, JUMLHBRANGINV[playerid][16], 1);
	PlayerTextDrawColor(playerid, JUMLHBRANGINV[playerid][16], -1);
	PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV[playerid][16], 0);
	PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV[playerid][16], 0);
	PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV[playerid][16], 150);
	PlayerTextDrawFont(playerid, JUMLHBRANGINV[playerid][16], 1);
	PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV[playerid][16], 1);

	JUMLHBRANGINV[playerid][17] = CreatePlayerTextDraw(playerid, 119.000, 346.000, "100x");
	PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV[playerid][17], 0.079, 0.419);
	PlayerTextDrawAlignment(playerid, JUMLHBRANGINV[playerid][17], 1);
	PlayerTextDrawColor(playerid, JUMLHBRANGINV[playerid][17], -1);
	PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV[playerid][17], 0);
	PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV[playerid][17], 0);
	PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV[playerid][17], 150);
	PlayerTextDrawFont(playerid, JUMLHBRANGINV[playerid][17], 1);
	PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV[playerid][17], 1);

	JUMLHBRANGINV[playerid][18] = CreatePlayerTextDraw(playerid, 233.000, 346.000, "100x");
	PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV[playerid][18], 0.079, 0.419);
	PlayerTextDrawAlignment(playerid, JUMLHBRANGINV[playerid][18], 1);
	PlayerTextDrawColor(playerid, JUMLHBRANGINV[playerid][18], -1);
	PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV[playerid][18], 0);
	PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV[playerid][18], 0);
	PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV[playerid][18], 150);
	PlayerTextDrawFont(playerid, JUMLHBRANGINV[playerid][18], 1);
	PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV[playerid][18], 1);

	JUMLHBRANGINV[playerid][19] = CreatePlayerTextDraw(playerid, 266.000, 346.000, "100x");
	PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV[playerid][19], 0.079, 0.419);
	PlayerTextDrawAlignment(playerid, JUMLHBRANGINV[playerid][19], 1);
	PlayerTextDrawColor(playerid, JUMLHBRANGINV[playerid][19], -1);
	PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV[playerid][19], 0);
	PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV[playerid][19], 0);
	PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV[playerid][19], 150);
	PlayerTextDrawFont(playerid, JUMLHBRANGINV[playerid][19], 1);
	PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV[playerid][19], 1);

	BERATINVE[playerid][0] = CreatePlayerTextDraw(playerid, 156.000, 209.000, "(0.00)"); //berat
	PlayerTextDrawLetterSize(playerid, BERATINVE[playerid][0], 0.079, 0.499);
	PlayerTextDrawAlignment(playerid, BERATINVE[playerid][0], 3);
	PlayerTextDrawColor(playerid, BERATINVE[playerid][0], -1);
	PlayerTextDrawSetShadow(playerid, BERATINVE[playerid][0], 0);
	PlayerTextDrawSetOutline(playerid, BERATINVE[playerid][0], 0);
	PlayerTextDrawBackgroundColor(playerid, BERATINVE[playerid][0], 150);
	PlayerTextDrawFont(playerid, BERATINVE[playerid][0], 1);
	PlayerTextDrawSetProportional(playerid, BERATINVE[playerid][0], 1);

	BERATINVE[playerid][1] = CreatePlayerTextDraw(playerid, 191.000, 209.000, "(0.00)");
	PlayerTextDrawLetterSize(playerid, BERATINVE[playerid][1], 0.079, 0.499);
	PlayerTextDrawAlignment(playerid, BERATINVE[playerid][1], 3);
	PlayerTextDrawColor(playerid, BERATINVE[playerid][1], -1);
	PlayerTextDrawSetShadow(playerid, BERATINVE[playerid][1], 0);
	PlayerTextDrawSetOutline(playerid, BERATINVE[playerid][1], 0);
	PlayerTextDrawBackgroundColor(playerid, BERATINVE[playerid][1], 150);
	PlayerTextDrawFont(playerid, BERATINVE[playerid][1], 1);
	PlayerTextDrawSetProportional(playerid, BERATINVE[playerid][1], 1);

	BERATINVE[playerid][2] = CreatePlayerTextDraw(playerid, 226.000, 209.000, "(0.00)");
	PlayerTextDrawLetterSize(playerid, BERATINVE[playerid][2], 0.079, 0.499);
	PlayerTextDrawAlignment(playerid, BERATINVE[playerid][2], 3);
	PlayerTextDrawColor(playerid, BERATINVE[playerid][2], -1);
	PlayerTextDrawSetShadow(playerid, BERATINVE[playerid][2], 0);
	PlayerTextDrawSetOutline(playerid, BERATINVE[playerid][2], 0);
	PlayerTextDrawBackgroundColor(playerid, BERATINVE[playerid][2], 150);
	PlayerTextDrawFont(playerid, BERATINVE[playerid][2], 1);
	PlayerTextDrawSetProportional(playerid, BERATINVE[playerid][2], 1);

	BERATINVE[playerid][3] = CreatePlayerTextDraw(playerid, 260.000, 209.000, "(0.00)");
	PlayerTextDrawLetterSize(playerid, BERATINVE[playerid][3], 0.079, 0.499);
	PlayerTextDrawAlignment(playerid, BERATINVE[playerid][3], 3);
	PlayerTextDrawColor(playerid, BERATINVE[playerid][3], -1);
	PlayerTextDrawSetShadow(playerid, BERATINVE[playerid][3], 0);
	PlayerTextDrawSetOutline(playerid, BERATINVE[playerid][3], 0);
	PlayerTextDrawBackgroundColor(playerid, BERATINVE[playerid][3], 150);
	PlayerTextDrawFont(playerid, BERATINVE[playerid][3], 1);
	PlayerTextDrawSetProportional(playerid, BERATINVE[playerid][3], 1);

	BERATINVE[playerid][4] = CreatePlayerTextDraw(playerid, 293.000, 209.000, "(0.00)");
	PlayerTextDrawLetterSize(playerid, BERATINVE[playerid][4], 0.079, 0.499);
	PlayerTextDrawAlignment(playerid, BERATINVE[playerid][4], 3);
	PlayerTextDrawColor(playerid, BERATINVE[playerid][4], -1);
	PlayerTextDrawSetShadow(playerid, BERATINVE[playerid][4], 0);
	PlayerTextDrawSetOutline(playerid, BERATINVE[playerid][4], 0);
	PlayerTextDrawBackgroundColor(playerid, BERATINVE[playerid][4], 150);
	PlayerTextDrawFont(playerid, BERATINVE[playerid][4], 1);
	PlayerTextDrawSetProportional(playerid, BERATINVE[playerid][4], 1);

	BERATINVE[playerid][5] = CreatePlayerTextDraw(playerid, 156.000, 254.000, "(0.00)");
	PlayerTextDrawLetterSize(playerid, BERATINVE[playerid][5], 0.079, 0.499);
	PlayerTextDrawAlignment(playerid, BERATINVE[playerid][5], 3);
	PlayerTextDrawColor(playerid, BERATINVE[playerid][5], -1);
	PlayerTextDrawSetShadow(playerid, BERATINVE[playerid][5], 0);
	PlayerTextDrawSetOutline(playerid, BERATINVE[playerid][5], 0);
	PlayerTextDrawBackgroundColor(playerid, BERATINVE[playerid][5], 150);
	PlayerTextDrawFont(playerid, BERATINVE[playerid][5], 1);
	PlayerTextDrawSetProportional(playerid, BERATINVE[playerid][5], 1);

	BERATINVE[playerid][6] = CreatePlayerTextDraw(playerid, 191.000, 254.000, "(0.00)");
	PlayerTextDrawLetterSize(playerid, BERATINVE[playerid][6], 0.079, 0.499);
	PlayerTextDrawAlignment(playerid, BERATINVE[playerid][6], 3);
	PlayerTextDrawColor(playerid, BERATINVE[playerid][6], -1);
	PlayerTextDrawSetShadow(playerid, BERATINVE[playerid][6], 0);
	PlayerTextDrawSetOutline(playerid, BERATINVE[playerid][6], 0);
	PlayerTextDrawBackgroundColor(playerid, BERATINVE[playerid][6], 150);
	PlayerTextDrawFont(playerid, BERATINVE[playerid][6], 1);
	PlayerTextDrawSetProportional(playerid, BERATINVE[playerid][6], 1);

	BERATINVE[playerid][7] = CreatePlayerTextDraw(playerid, 226.000, 254.000, "(0.00)");
	PlayerTextDrawLetterSize(playerid, BERATINVE[playerid][7], 0.079, 0.499);
	PlayerTextDrawAlignment(playerid, BERATINVE[playerid][7], 3);
	PlayerTextDrawColor(playerid, BERATINVE[playerid][7], -1);
	PlayerTextDrawSetShadow(playerid, BERATINVE[playerid][7], 0);
	PlayerTextDrawSetOutline(playerid, BERATINVE[playerid][7], 0);
	PlayerTextDrawBackgroundColor(playerid, BERATINVE[playerid][7], 150);
	PlayerTextDrawFont(playerid, BERATINVE[playerid][7], 1);
	PlayerTextDrawSetProportional(playerid, BERATINVE[playerid][7], 1);

	BERATINVE[playerid][8] = CreatePlayerTextDraw(playerid, 260.000, 254.000, "(0.00)");
	PlayerTextDrawLetterSize(playerid, BERATINVE[playerid][8], 0.079, 0.499);
	PlayerTextDrawAlignment(playerid, BERATINVE[playerid][8], 3);
	PlayerTextDrawColor(playerid, BERATINVE[playerid][8], -1);
	PlayerTextDrawSetShadow(playerid, BERATINVE[playerid][8], 0);
	PlayerTextDrawSetOutline(playerid, BERATINVE[playerid][8], 0);
	PlayerTextDrawBackgroundColor(playerid, BERATINVE[playerid][8], 150);
	PlayerTextDrawFont(playerid, BERATINVE[playerid][8], 1);
	PlayerTextDrawSetProportional(playerid, BERATINVE[playerid][8], 1);

	BERATINVE[playerid][9] = CreatePlayerTextDraw(playerid, 293.000, 254.000, "(0.00)");
	PlayerTextDrawLetterSize(playerid, BERATINVE[playerid][9], 0.079, 0.499);
	PlayerTextDrawAlignment(playerid, BERATINVE[playerid][9], 3);
	PlayerTextDrawColor(playerid, BERATINVE[playerid][9], -1);
	PlayerTextDrawSetShadow(playerid, BERATINVE[playerid][9], 0);
	PlayerTextDrawSetOutline(playerid, BERATINVE[playerid][9], 0);
	PlayerTextDrawBackgroundColor(playerid, BERATINVE[playerid][9], 150);
	PlayerTextDrawFont(playerid, BERATINVE[playerid][9], 1);
	PlayerTextDrawSetProportional(playerid, BERATINVE[playerid][9], 1);

	BERATINVE[playerid][10] = CreatePlayerTextDraw(playerid, 156.000, 300.000, "(0.00)");
	PlayerTextDrawLetterSize(playerid, BERATINVE[playerid][10], 0.079, 0.499);
	PlayerTextDrawAlignment(playerid, BERATINVE[playerid][10], 3);
	PlayerTextDrawColor(playerid, BERATINVE[playerid][10], -1);
	PlayerTextDrawSetShadow(playerid, BERATINVE[playerid][10], 0);
	PlayerTextDrawSetOutline(playerid, BERATINVE[playerid][10], 0);
	PlayerTextDrawBackgroundColor(playerid, BERATINVE[playerid][10], 150);
	PlayerTextDrawFont(playerid, BERATINVE[playerid][10], 1);
	PlayerTextDrawSetProportional(playerid, BERATINVE[playerid][10], 1);

	BERATINVE[playerid][11] = CreatePlayerTextDraw(playerid, 191.000, 300.000, "(0.00)");
	PlayerTextDrawLetterSize(playerid, BERATINVE[playerid][11], 0.079, 0.499);
	PlayerTextDrawAlignment(playerid, BERATINVE[playerid][11], 3);
	PlayerTextDrawColor(playerid, BERATINVE[playerid][11], -1);
	PlayerTextDrawSetShadow(playerid, BERATINVE[playerid][11], 0);
	PlayerTextDrawSetOutline(playerid, BERATINVE[playerid][11], 0);
	PlayerTextDrawBackgroundColor(playerid, BERATINVE[playerid][11], 150);
	PlayerTextDrawFont(playerid, BERATINVE[playerid][11], 1);
	PlayerTextDrawSetProportional(playerid, BERATINVE[playerid][11], 1);

	BERATINVE[playerid][12] = CreatePlayerTextDraw(playerid, 226.000, 300.000, "(0.00)");
	PlayerTextDrawLetterSize(playerid, BERATINVE[playerid][12], 0.079, 0.499);
	PlayerTextDrawAlignment(playerid, BERATINVE[playerid][12], 3);
	PlayerTextDrawColor(playerid, BERATINVE[playerid][12], -1);
	PlayerTextDrawSetShadow(playerid, BERATINVE[playerid][12], 0);
	PlayerTextDrawSetOutline(playerid, BERATINVE[playerid][12], 0);
	PlayerTextDrawBackgroundColor(playerid, BERATINVE[playerid][12], 150);
	PlayerTextDrawFont(playerid, BERATINVE[playerid][12], 1);
	PlayerTextDrawSetProportional(playerid, BERATINVE[playerid][12], 1);

	BERATINVE[playerid][13] = CreatePlayerTextDraw(playerid, 260.000, 300.000, "(0.00)");
	PlayerTextDrawLetterSize(playerid, BERATINVE[playerid][13], 0.079, 0.499);
	PlayerTextDrawAlignment(playerid, BERATINVE[playerid][13], 3);
	PlayerTextDrawColor(playerid, BERATINVE[playerid][13], -1);
	PlayerTextDrawSetShadow(playerid, BERATINVE[playerid][13], 0);
	PlayerTextDrawSetOutline(playerid, BERATINVE[playerid][13], 0);
	PlayerTextDrawBackgroundColor(playerid, BERATINVE[playerid][13], 150);
	PlayerTextDrawFont(playerid, BERATINVE[playerid][13], 1);
	PlayerTextDrawSetProportional(playerid, BERATINVE[playerid][13], 1);

	BERATINVE[playerid][14] = CreatePlayerTextDraw(playerid, 293.000, 300.000, "(0.00)");
	PlayerTextDrawLetterSize(playerid, BERATINVE[playerid][14], 0.079, 0.499);
	PlayerTextDrawAlignment(playerid, BERATINVE[playerid][14], 3);
	PlayerTextDrawColor(playerid, BERATINVE[playerid][14], -1);
	PlayerTextDrawSetShadow(playerid, BERATINVE[playerid][14], 0);
	PlayerTextDrawSetOutline(playerid, BERATINVE[playerid][14], 0);
	PlayerTextDrawBackgroundColor(playerid, BERATINVE[playerid][14], 150);
	PlayerTextDrawFont(playerid, BERATINVE[playerid][14], 1);
	PlayerTextDrawSetProportional(playerid, BERATINVE[playerid][14], 1);

	BERATINVE[playerid][15] = CreatePlayerTextDraw(playerid, 156.000, 346.000, "(0.00)");
	PlayerTextDrawLetterSize(playerid, BERATINVE[playerid][15], 0.079, 0.499);
	PlayerTextDrawAlignment(playerid, BERATINVE[playerid][15], 3);
	PlayerTextDrawColor(playerid, BERATINVE[playerid][15], -1);
	PlayerTextDrawSetShadow(playerid, BERATINVE[playerid][15], 0);
	PlayerTextDrawSetOutline(playerid, BERATINVE[playerid][15], 0);
	PlayerTextDrawBackgroundColor(playerid, BERATINVE[playerid][15], 150);
	PlayerTextDrawFont(playerid, BERATINVE[playerid][15], 1);
	PlayerTextDrawSetProportional(playerid, BERATINVE[playerid][15], 1);

	BERATINVE[playerid][16] = CreatePlayerTextDraw(playerid, 191.000, 346.000, "(0.00)");
	PlayerTextDrawLetterSize(playerid, BERATINVE[playerid][16], 0.079, 0.499);
	PlayerTextDrawAlignment(playerid, BERATINVE[playerid][16], 3);
	PlayerTextDrawColor(playerid, BERATINVE[playerid][16], -1);
	PlayerTextDrawSetShadow(playerid, BERATINVE[playerid][16], 0);
	PlayerTextDrawSetOutline(playerid, BERATINVE[playerid][16], 0);
	PlayerTextDrawBackgroundColor(playerid, BERATINVE[playerid][16], 150);
	PlayerTextDrawFont(playerid, BERATINVE[playerid][16], 1);
	PlayerTextDrawSetProportional(playerid, BERATINVE[playerid][16], 1);

	BERATINVE[playerid][17] = CreatePlayerTextDraw(playerid, 226.000, 346.000, "(0.00)");
	PlayerTextDrawLetterSize(playerid, BERATINVE[playerid][17], 0.079, 0.499);
	PlayerTextDrawAlignment(playerid, BERATINVE[playerid][17], 3);
	PlayerTextDrawColor(playerid, BERATINVE[playerid][17], -1);
	PlayerTextDrawSetShadow(playerid, BERATINVE[playerid][17], 0);
	PlayerTextDrawSetOutline(playerid, BERATINVE[playerid][17], 0);
	PlayerTextDrawBackgroundColor(playerid, BERATINVE[playerid][17], 150);
	PlayerTextDrawFont(playerid, BERATINVE[playerid][17], 1);
	PlayerTextDrawSetProportional(playerid, BERATINVE[playerid][17], 1);

	BERATINVE[playerid][18] = CreatePlayerTextDraw(playerid, 260.000, 346.000, "(0.00)");
	PlayerTextDrawLetterSize(playerid, BERATINVE[playerid][18], 0.079, 0.499);
	PlayerTextDrawAlignment(playerid, BERATINVE[playerid][18], 3);
	PlayerTextDrawColor(playerid, BERATINVE[playerid][18], -1);
	PlayerTextDrawSetShadow(playerid, BERATINVE[playerid][18], 0);
	PlayerTextDrawSetOutline(playerid, BERATINVE[playerid][18], 0);
	PlayerTextDrawBackgroundColor(playerid, BERATINVE[playerid][18], 150);
	PlayerTextDrawFont(playerid, BERATINVE[playerid][18], 1);
	PlayerTextDrawSetProportional(playerid, BERATINVE[playerid][18], 1);

	BERATINVE[playerid][19] = CreatePlayerTextDraw(playerid, 293.000, 346.000, "(0.00)");
	PlayerTextDrawLetterSize(playerid, BERATINVE[playerid][19], 0.079, 0.499);
	PlayerTextDrawAlignment(playerid, BERATINVE[playerid][19], 3);
	PlayerTextDrawColor(playerid, BERATINVE[playerid][19], -1);
	PlayerTextDrawSetShadow(playerid, BERATINVE[playerid][19], 0);
	PlayerTextDrawSetOutline(playerid, BERATINVE[playerid][19], 0);
	PlayerTextDrawBackgroundColor(playerid, BERATINVE[playerid][19], 150);
	PlayerTextDrawFont(playerid, BERATINVE[playerid][19], 1);
	PlayerTextDrawSetProportional(playerid, BERATINVE[playerid][19], 1);

	INFOINVE[playerid][0] = CreatePlayerTextDraw(playerid, 123.000, 175.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, INFOINVE[playerid][0], 1.000, 178.000);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][0], 1);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][0], 100);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][0], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][0], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][0], 255);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][0], 4);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][0], 1);

	INFOINVE[playerid][1] = CreatePlayerTextDraw(playerid, 123.000, 264.000, "LD_BUM:blkdot");//scrol bawah
	PlayerTextDrawTextSize(playerid, INFOINVE[playerid][1], 1.000, 89.000);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][1], 1);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][1], 742281471);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][1], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][1], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][1], 255);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][1], 4);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][1], 1);
	PlayerTextDrawSetSelectable(playerid, INFOINVE[playerid][1], 1);

	INFOINVE[playerid][2] = CreatePlayerTextDraw(playerid, 301.000, 210.000, "LD_SPAC:white"); //jumlah
	PlayerTextDrawTextSize(playerid, INFOINVE[playerid][2], 43.000, 13.000);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][2], 1);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][2], 742281471);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][2], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][2], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][2], 255);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][2], 4);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][2], 1);
	PlayerTextDrawSetSelectable(playerid, INFOINVE[playerid][2], 1);

	INFOINVE[playerid][3] = CreatePlayerTextDraw(playerid, 301.000, 226.000, "LD_SPAC:white"); //use
	PlayerTextDrawTextSize(playerid, INFOINVE[playerid][3], 43.000, 44.000);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][3], 1);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][3], 0);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][3], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][3], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][3], 255);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][3], 4);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][3], 1);
	PlayerTextDrawSetSelectable(playerid, INFOINVE[playerid][3], 1);

	INFOINVE[playerid][4] = CreatePlayerTextDraw(playerid, 301.000, 272.000, "LD_SPAC:white"); //give
	PlayerTextDrawTextSize(playerid, INFOINVE[playerid][4], 43.000, 13.000);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][4], 1);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][4], 742281471);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][4], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][4], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][4], 255);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][4], 4);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][4], 1);
	PlayerTextDrawSetSelectable(playerid, INFOINVE[playerid][4], 1);

	INFOINVE[playerid][5] = CreatePlayerTextDraw(playerid, 301.000, 289.000, "LD_SPAC:white"); //drop
	PlayerTextDrawTextSize(playerid, INFOINVE[playerid][5], 43.000, 13.000);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][5], 1);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][5], 742281471);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][5], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][5], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][5], 255);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][5], 4);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][5], 1);
	PlayerTextDrawSetSelectable(playerid, INFOINVE[playerid][5], 1);

	INFOINVE[playerid][6] = CreatePlayerTextDraw(playerid, 310.000, 304.000, "LD_BEAT:chit"); //close
	PlayerTextDrawTextSize(playerid, INFOINVE[playerid][6], 25.000, 26.000);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][6], 1);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][6], 742281471);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][6], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][6], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][6], 255);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][6], 4);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][6], 1);
	PlayerTextDrawSetSelectable(playerid, INFOINVE[playerid][6], 1);

	INFOINVE[playerid][7] = CreatePlayerTextDraw(playerid, 305.000, 255.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, INFOINVE[playerid][7], 30.000, 3.000);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][7], 1);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][7], -1);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][7], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][7], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][7], 255);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][7], 4);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][7], 1);

	INFOINVE[playerid][8] = CreatePlayerTextDraw(playerid, 305.000, 252.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, INFOINVE[playerid][8], 16.000, 3.000);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][8], 1);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][8], -1);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][8], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][8], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][8], 255);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][8], 4);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][8], 1);

	INFOINVE[playerid][9] = CreatePlayerTextDraw(playerid, 308.000, 249.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, INFOINVE[playerid][9], 16.000, 3.000);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][9], 1);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][9], -1);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][9], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][9], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][9], 255);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][9], 4);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][9], 1);

	INFOINVE[playerid][10] = CreatePlayerTextDraw(playerid, 331.000, 242.000, "/");
	PlayerTextDrawLetterSize(playerid, INFOINVE[playerid][10], 0.629, 1.699);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][10], 1);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][10], -1);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][10], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][10], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][10], 150);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][10], 1);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][10], 1);

	INFOINVE[playerid][11] = CreatePlayerTextDraw(playerid, 323.000, 212.000, "AMOUNT");
	PlayerTextDrawLetterSize(playerid, INFOINVE[playerid][11], 0.128, 0.898);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][11], 2);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][11], -1);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][11], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][11], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][11], 150);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][11], 1);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][11], 1);

	INFOINVE[playerid][12] = CreatePlayerTextDraw(playerid, 323.000, 235.000, "USE");
	PlayerTextDrawLetterSize(playerid, INFOINVE[playerid][12], 0.128, 0.898);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][12], 2);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][12], -1);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][12], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][12], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][12], 150);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][12], 1);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][12], 1);

	INFOINVE[playerid][13] = CreatePlayerTextDraw(playerid, 323.000, 274.000, "GIVE");
	PlayerTextDrawLetterSize(playerid, INFOINVE[playerid][13], 0.128, 0.898);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][13], 2);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][13], -1);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][13], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][13], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][13], 150);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][13], 1);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][13], 1);

	INFOINVE[playerid][14] = CreatePlayerTextDraw(playerid, 323.000, 291.000, "DROP");
	PlayerTextDrawLetterSize(playerid, INFOINVE[playerid][14], 0.128, 0.898);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][14], 2);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][14], -1);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][14], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][14], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][14], 150);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][14], 1);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][14], 1);

	INFOINVE[playerid][15] = CreatePlayerTextDraw(playerid, 323.000, 311.000, "X");
	PlayerTextDrawLetterSize(playerid, INFOINVE[playerid][15], 0.250, 1.199);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][15], 2);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][15], -1);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][15], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][15], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][15], 150);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][15], 1);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][15], 1);

	INFOINVE[playerid][16] = CreatePlayerTextDraw(playerid, 155.000, 162.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, INFOINVE[playerid][16], 139.000, 11.000);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][16], 1);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][16], 100);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][16], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][16], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][16], 255);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][16], 4);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][16], 1);

	INFOINVE[playerid][17] = CreatePlayerTextDraw(playerid, 156.000, 163.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, INFOINVE[playerid][17], 17.000, 9.000);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][17], 1);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][17], 742281471);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][17], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][17], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][17], 255);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][17], 4);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][17], 1);

	INFOINVE[playerid][18] = CreatePlayerTextDraw(playerid, 136.000, 166.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, INFOINVE[playerid][18], 16.000, 7.000);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][18], 1);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][18], -1);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][18], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][18], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][18], 255);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][18], 4);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][18], 1);

	INFOINVE[playerid][19] = CreatePlayerTextDraw(playerid, 144.000, 169.000, "U");
	PlayerTextDrawLetterSize(playerid, INFOINVE[playerid][19], 0.388, -1.200);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][19], 2);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][19], -1);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][19], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][19], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][19], 150);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][19], 1);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][19], 1);

	INFOINVE[playerid][20] = CreatePlayerTextDraw(playerid, 155.000, 152.000, "Lival_Johnson");
	PlayerTextDrawLetterSize(playerid, INFOINVE[playerid][20], 0.128, 0.898);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][20], 1);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][20], -1);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][20], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][20], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][20], 150);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][20], 1);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][20], 1);

	INFOINVE[playerid][21] = CreatePlayerTextDraw(playerid, 294.000, 152.000, "50.0/85.0KG");
	PlayerTextDrawLetterSize(playerid, INFOINVE[playerid][21], 0.128, 0.898);
	PlayerTextDrawAlignment(playerid, INFOINVE[playerid][21], 3);
	PlayerTextDrawColor(playerid, INFOINVE[playerid][21], -1);
	PlayerTextDrawSetShadow(playerid, INFOINVE[playerid][21], 0);
	PlayerTextDrawSetOutline(playerid, INFOINVE[playerid][21], 0);
	PlayerTextDrawBackgroundColor(playerid, INFOINVE[playerid][21], 150);
	PlayerTextDrawFont(playerid, INFOINVE[playerid][21], 1);
	PlayerTextDrawSetProportional(playerid, INFOINVE[playerid][21], 1);
	return 1;
}

stock Inventory_Update(playerid)
{
	new str[256], string[256], strpname[256], Float:quantitybar;
	for(new i = 0; i < MAX_INVENTORY; i++)
	{

		format(str, sizeof(str), "%.2f/%.2f",  GetItemAllKG(playerid), GetPlayerMaxInventory(playerid));
		PlayerTextDrawSetString(playerid, INFOINVE[playerid][21], str);
        format(strpname, sizeof(strpname), "%s", GetName(playerid));
        PlayerTextDrawSetString(playerid, INFOINVE[playerid][20], strpname);

		quantitybar = GetItemAllKG(playerid) * 120.0 / GetPlayerMaxInventory(playerid);
        PlayerTextDrawTextSize(playerid, INFOINVE[playerid][17], quantitybar, 9.0);


		if(InventoryData[playerid][i][invExists])
		{
            PlayerTextDrawSetPreviewModel(playerid, MODELINVE[playerid][i], InventoryData[playerid][i][invModel]);
            PlayerTextDrawSetString(playerid, BERATINVE[playerid][i], sprintf("(%.2f)", GetGItemKG(InventoryData[playerid][i][invItem], InventoryData[playerid][i][invQuantity])));

            strunpack(string, InventoryData[playerid][i][invItem]);
            format(str, sizeof(str), "%s", string);
            PlayerTextDrawSetString(playerid, NAMEINVE[playerid][i], str);
            format(str, sizeof(str), "%dx", InventoryData[playerid][i][invQuantity]);
            PlayerTextDrawSetString(playerid, JUMLHBRANGINV[playerid][i], str);
		}
	}
	return 1;
}

CMD:clearitem(playerid, params[])
{
	if(pData[playerid][pAdmin] < 4)
		return ErrorMsg(playerid, "Anda tidak bisa akses perintah ini!");

	new targetid;
	if(sscanf(params, "u", targetid))
		return SendClientMessage(playerid, -1, "/clearitems [playerid/PartOfName]");

	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, -1, "You have specified invalid player!");


	SendAdminMessage(TOMATO,"[AdmCmd]"YELLOW_E" %s"WHITE" telah dibersihkan %s's inventory.", ReturnName(playerid), ReturnName(targetid));
	Inventory_Clear(targetid);
	return 1;
}

stock MenuStore_SelectRow(playerid, row)
{
	pData[playerid][pSelectItem] = row;
    PlayerTextDrawHide(playerid,MODELINVE[playerid][row]);
	PlayerTextDrawShow(playerid,MODELINVE[playerid][row]);
}

stock MenuStore_UnselectRow(playerid)
{
	if(pData[playerid][pSelectItem] != -1)
	{
		new row = pData[playerid][pSelectItem];
		PlayerTextDrawHide(playerid,MODELINVE[playerid][row]);
		PlayerTextDrawShow(playerid,MODELINVE[playerid][row]);
	}

	pData[playerid][pSelectItem] = -1;
}


stock FriskInventory(playerid, targetID, bool:taken = true)
{
    if (!IsPlayerConnected(playerid))
	    return 0;

	new
		amounts[MAX_INVENTORY],
		str[2012],
		gstr[300],
		string[256];

	format(str, sizeof(str), "Slot\tName\tAmount\n");
    forex(i, MAX_INVENTORY)
	{
		new count;
	    if (!InventoryData[playerid][i][invExists])
	        format(str, sizeof(str), "%s"GREEN"#%d\t{AFAFAF}Slot Kosong\t-\n", str, i + 1);

		else
		{
			amounts[i] = InventoryData[playerid][i][invQuantity];
			strunpack(string, InventoryData[playerid][i][invItem]);
			format(str, sizeof(str), "%s"GREEN"#%d\t%s\t%d\n", str, i + 1, string, amounts[i]);
		}
		for (new ix = 0; ix < MAX_INVENTORY; ix ++) if (InventoryData[playerid][ix][invExists])
		{
			count++;
			format(gstr, sizeof(gstr), ""ALICEBLUE"Geledah (%d/%d)", count, MAX_INVENTORY);
		}
	}
	if(taken) Dialog_Show(targetID, DialogFrisk, DIALOG_STYLE_TABLIST_HEADERS, gstr, str, "Ambil", "Keluar");
	else Dialog_Show(targetID, DIALOG_NONE, DIALOG_STYLE_TABLIST_HEADERS, gstr, str, "Keluar", "");
	return 1;
}
Dialog:DialogFrisk(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	new string[300];

	AccountData[playerid][pListitem] = listitem;
	strunpack(string, InventoryData[AccountData[playerid][pFriskID]][AccountData[playerid][pListitem]][invItem]);

	Dialog_Show(playerid, FriskAmount, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - Jumlah Ambil", sprintf(""WHITE"Barang: "GREEN"%s"WHITE"\nDimiliki: "GREEN"(%d)"WHITE"\nMasukan jumlah barang yang ingin kamu ambil: ", string, InventoryData[AccountData[playerid][pFriskID]][AccountData[playerid][pListitem]][invQuantity]), "Ambil", "Batal");
	return  1;
}

Dialog:FriskAmount(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	new string[300];
	if(!AccountData[AccountData[playerid][pFriskID]][pSpawned]) return ErrorMsg(playerid, "Player tidak valid");
	strunpack(string, InventoryData[AccountData[playerid][pFriskID]][AccountData[playerid][pListitem]][invItem]);

	if(strval(inputtext) < 0 || strval(inputtext) > 10000) return ErrorMsg(playerid, "Jumlah yang kamu masukan tidak valid");
	if(Inventory_Count(AccountData[playerid][pFriskID], string) < strval(inputtext)) return ErrorMsg(playerid, "Barang yang dimiliki orang tersebut kurang");
	if(IsInventoryFull(playerid, string, strval(inputtext))) return ErrorMsg(playerid, "Inventory kamu penuh");

	Info(AccountData[playerid][pFriskID],"[Search]: "YELLOW"%s(%s) "WHITE"telah menggambil "YELLOW"%s"WHITE" milik mu dengan jumlah "LIGHT_BLUE"%d.", ReturnName(playerid), ReturnAdminName(playerid), string, strval(inputtext));
	Info(playerid,"[Search]: "WHITE"kamu telah menggambil "YELLOW"%s "WHITE"milik "YELLOW"%s(%s) "WHITE"sebanyak %d.", string, ReturnName(AccountData[playerid][pFriskID]), ReturnAdminName(AccountData[playerid][pFriskID]), strval(inputtext));

	Inventory_Add(playerid, string, InventoryData[AccountData[playerid][pFriskID]][AccountData[playerid][pListitem]][invModel], strval(inputtext));
	Inventory_Remove(AccountData[playerid][pFriskID], string, strval(inputtext));

	AccountData[playerid][pFriskID] = INVALID_PLAYER_ID;
	AccountData[playerid][pListitem] = 0;
	return 1;
}


Dialog:DIALOG_DROPITEM(playerid, response, listitem, inputtext[])
{
    if(response)
    {
		new
		    itemid = AccountData[playerid][pSelectItem],
		    string[32],
			str[356];
		strunpack(string, InventoryData[playerid][itemid][invItem]);

		if (isnull(inputtext))
		    return format(str, sizeof(str), "Drop Item", "Barang: %s - Jumlah: %d\n\n"YELLOW"Harap tentukan berapa banyak item ini yang ingin Kamu Drop:", string, InventoryData[playerid][itemid][invQuantity]),
				Dialog_Show(playerid, DIALOG_DROPITEM, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - DROP", str, "Drop", "Cancel");
		if (strval(inputtext) < 1 || strval(inputtext) > InventoryData[playerid][itemid][invQuantity])
			return format(str, sizeof(str), "ERROR: Jumlah yang tidak mencukupi yang ditentukan.\n\nBarang: %s - Kuantitas: %d\n\nSilakan tentukan berapa banyak item ini yang ingin Kamu drop:", string, InventoryData[playerid][itemid][invQuantity]),
				Dialog_Show(playerid, DIALOG_DROPITEM, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - DROP", str, "Drop", "Cancel");

		new id = -1;
		if ((id = Garbage_Nearest(playerid)) != -1)
		{
			if (GarbageData[id][garbageCapacity] >= 100)
				return ErrorMsg(playerid, "This garbage bin is full of Sampah.");

			GarbageData[id][garbageCapacity] += strval(inputtext);
			Garbage_Save(id);

			Inventory_Remove(playerid, string, strval(inputtext));
			Inventory_Close(playerid);
			SendActionMessage(playerid, sprintf("Throws a %s into the garbage bin.", string));

			if(IsValidDynamic3DTextLabel(GarbageData[id][garbageText3D]))
				UpdateDynamic3DTextLabelText(GarbageData[id][garbageText3D], COLOR_CLIENT, sprintf(""WHITE"[%d, Trash Capacity: "LIGHT_BLUE"%d/100"WHITE"]\n\n"LIGHT_GREEN"[ALT]"WHITE" Memungut Sampah.", id, GarbageData[id][garbageCapacity]));
		}
		else ErrorMsg(playerid, "Tidak ada tempat sampah di sekitar mu");
	}
	return 1;
}