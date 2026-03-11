Function:Float:GetWareHouseItemAllKG(playerid)
{
	new Float:totalkg;
	forex(inv, MAX_WAREHOUSE_STORAGE)
	{
		if (WareHouse[playerid][inv][cItemExists])
		{
			for (new i = 0; i < sizeof(g_aInventoryItems); i ++) 
			{
				if(!strcmp(g_aInventoryItems[i][e_InventoryItem], WareHouse[playerid][inv][cItemName], true))
				{
					totalkg += g_aInventoryItems[i][e_InventoryWeight] * WareHouse[playerid][inv][cItemQuantity];
				}
			}
		}
	}
	return totalkg;
}


stock IsWareHouseFull(playerid, items[], quantity = 1)
{
    if((GetWareHouseItemAllKG(playerid) + GetItemKG(items, quantity)) > 200)
    {
        return 1;
    }
	else
	{
		return 0;
	}
}

stock Warehouse_GetFreeID(playerid)
{
	for (new i = 0; i < MAX_WAREHOUSE_STORAGE; i ++)
	{
	    if (!WareHouse[playerid][i][cItemExists])
	        return i;
	}
	return -1;
}


stock Warehouse_AddItem(playerid, item[], model, quantity = 1, slotid = -1)
{
	new
		itemid = Warehouse_GetItemID(playerid, item),
		string[328];

	if (itemid == -1)
	{
	    itemid = Warehouse_GetFreeID(playerid);

	    if (itemid != -1)
	    {
	        if (slotid != -1)
	            itemid = slotid;

	        WareHouse[playerid][itemid][cItemExists] = true;
	        WareHouse[playerid][itemid][cItemModel] = model;
	        WareHouse[playerid][itemid][cItemQuantity] = quantity;

	        strpack(WareHouse[playerid][itemid][cItemName], item, 32 char);

			format(string, sizeof(string), "INSERT INTO `warehouse` (`ID`, `itemName`, `itemModel`, `itemQuantity`) VALUES('%d', '%s', '%d', '%d')", AccountData[playerid][pID], item, model, quantity);
			mysql_tquery(g_SQL, string, "OnWareHouseAdd", "dd", playerid, itemid);

	        return itemid;
		}
		return -1;
	}
	else
	{
	    format(string, sizeof(string), "UPDATE `warehouse` SET `itemQuantity` = `itemQuantity` + %d WHERE `ID` = '%d' AND `itemID` = '%d'", quantity, AccountData[playerid][pID], WareHouse[playerid][itemid][cItemID]);
	    mysql_tquery(g_SQL, string);

	    WareHouse[playerid][itemid][cItemQuantity] += quantity;
	}
	return itemid;
}


forward OnWareHouseAdd(playerid, itemid);
public OnWareHouseAdd(playerid, itemid)
{
	WareHouse[playerid][itemid][cItemID] = cache_insert_id();
	return 1;
}

stock Warehouse_GetItemID(playerid, item[])
{
	for (new i = 0; i < MAX_WAREHOUSE_STORAGE; i ++)
	{
	    if (!WareHouse[playerid][i][cItemExists])
	        continue;

		if (!strcmp(WareHouse[playerid][i][cItemName], item)) return i;
	}
	return -1;
}
	
stock Warehouse_RemoveItem(playerid, item[], quantity = 1)
{
	new
		itemid = Warehouse_GetItemID(playerid, item),
		string[456];

	if (itemid != -1)
	{
	    if (WareHouse[playerid][itemid][cItemQuantity] > 0)
	    {
	        WareHouse[playerid][itemid][cItemQuantity] -= quantity;
		}
		if (quantity == -1 || WareHouse[playerid][itemid][cItemQuantity] < 1)
		{
		    WareHouse[playerid][itemid][cItemExists] = false;
		    WareHouse[playerid][itemid][cItemModel] = 0;
		    WareHouse[playerid][itemid][cItemQuantity] = 0;

		    format(string, sizeof(string), "DELETE FROM `warehouse` WHERE `ID` = '%d' AND `itemID` = '%d'", AccountData[playerid][pID], WareHouse[playerid][itemid][cItemID]);
	        mysql_tquery(g_SQL, string);

			printf(string);
			
		}
		else if (quantity != -1 && WareHouse[playerid][itemid][cItemQuantity] > 0)
		{
			format(string, sizeof(string), "UPDATE `warehouse` SET `itemQuantity` = `itemQuantity` - %d WHERE `ID` = '%d' AND `itemID` = '%d'", quantity,AccountData[playerid][pID], WareHouse[playerid][itemid][cItemID]);
            mysql_tquery(g_SQL, string);

		}
		return 1;
	}
	return 0;
}

Function:OnLoadWareHouse(playerid)
{
	new name[128];
	new count = cache_num_rows();
	if(count > 0)
	{
	    for(new i = 0; i < count; i++)
	    {
			WareHouse[playerid][i][cItemExists] = true;
			cache_get_value_name_int(i, "itemID", WareHouse[playerid][i][cItemID]);
			cache_get_value_name_int(i, "itemModel", WareHouse[playerid][i][cItemModel]);
			cache_get_value_name_int(i, "itemQuantity", WareHouse[playerid][i][cItemQuantity]);

			cache_get_value_name(i, "itemName", name);
			strpack(WareHouse[playerid][i][cItemName], name, 32 char);
		}
	}
	return 1;
}

Warehouse_Show(playerid, targetid)
{
	static
	    string[MAX_WAREHOUSE_STORAGE * 32],
		amount = 0,
		name[32];

	amount = 0;
	string[0] = 0;

	for (new i = 0; i != MAX_WAREHOUSE_STORAGE; i ++)
	{
		if (WareHouse[playerid][i][cItemExists])
		{
			strunpack(name, WareHouse[playerid][i][cItemName]);

			if (WareHouse[playerid][i][cItemQuantity] == 1) {
                format(string, sizeof(string), "%s%s\n", string, name);
			}
			else format(string, sizeof(string), "%s%s (%d)\n", string, name, WareHouse[playerid][i][cItemQuantity]);
			amount++;
		}
	}
	if(amount < MAX_WAREHOUSE_STORAGE)
	{
		format(string, sizeof(string), "%s"LIGHTGREEN"+ Tambahakan Barang\n", string);
	}
	Dialog_Show(targetid, ViewWarehouse, DIALOG_STYLE_LIST, sprintf("Warehouse Storage %.2f/%.2f KG", GetWareHouseItemAllKG(playerid), 200.0), string, "Select", "Cancel");
	return 1;
}

Dialog:ViewWarehouse(playerid, response, listitem, inputtext[])
{
	new string[128];
	
	new count = 0;
	if(response)
	{
		for (new i = 0; i != MAX_WAREHOUSE_STORAGE; i ++)
		{
			if(WareHouse[playerid][i][cItemExists] && count++ == listitem)
			{
				AccountData[playerid][pStorageItem] = i;
				AccountData[playerid][pSelectItem] = i;

				strunpack(string, WareHouse[playerid][i][cItemName]);

				format(string, sizeof(string), "%s (Amount: %d)", string, WareHouse[playerid][i][cItemQuantity]);
				Dialog_Show(playerid, WareHouseOption, DIALOG_STYLE_LIST, string, "Take Item\nStore Item", "Select", "Back");
				return 1;
			}
		}
		 
   		Inventory_Show(playerid);
		AccountData[playerid][pStorageSelect] = 5; 
	}
	return 1;
}

Dialog:WareHouseOption(playerid, response, listitem, inputtext[])
{
    new
		itemid = -1,
		string[32];

	itemid = AccountData[playerid][pStorageItem];
	strunpack(string, WareHouse[playerid][itemid][cItemName]);
	    
	if (response)
	{
		switch (listitem)
		{
			case 0:
			{
			    if (WareHouse[playerid][itemid][cItemQuantity] == 1)
			    {
					if(IsInventoryFull(playerid, WareHouse[playerid][itemid][cItemName], WareHouse[playerid][itemid][cItemQuantity])) return ErrorMsg(playerid, "Inventory mu penuh");
			        new id = Inventory_Add(playerid, string, WareHouse[playerid][itemid][cItemModel], 1);

					if (id == -1)
        			    return ErrorMsg(playerid, "Kamu tidak memiliki slot inventory yang tersisa.");

                    Warehouse_RemoveItem(playerid, string);

			        SuccesMsg(playerid, sprintf("Berhasil mengambil %s dari gudang", InventoryData[playerid][itemid][invItem], GetVehicleModelName(GetVehicleModel(GetNearestVehicle2(playerid)))));
					Warehouse_Show(playerid, playerid);
				}
			    else
			    {
			        new str[156];
			        format(str, sizeof(str), "Barang: %s - Jumlah: %d\n\n"YELLOW_E"Harap tentukan berapa banyak item ini yang ingin Kamu ambil dari gudang:", string, WareHouse[playerid][itemid][cItemQuantity]);
			        Dialog_Show(playerid, WarehouseTake, DIALOG_STYLE_INPUT, ""LIGHTBLUE"CityStars"WHITE" - Warehouse Take", str, "Take", "Back");
			    }
			}
			case 1:
			{
				new id = Inventory_GetItemID(playerid, string);
				if (id == -1)
				{
					Warehouse_Show(playerid, playerid);
					return ErrorMsg(playerid, "Kamu tidak memiliki item ini lagi untuk disimpan!");
				}
				else if (InventoryData[playerid][id][invQuantity] == 1)
				{
					if(IsWareHouseFull(playerid, string, 1)) return ErrorMsg(playerid, "Gudang kendaraan kamu telah penuh");

					Warehouse_AddItem(playerid, string, InventoryData[playerid][id][invModel], 1);
					Inventory_Remove(playerid, string);

					SuccesMsg(playerid, sprintf("Berhasil menyimpan %s kedalam gudang", InventoryData[playerid][itemid][invItem]));
					Inventory_Update(playerid);
				}
				else if (InventoryData[playerid][id][invQuantity] > 1)
				{
					new str[128];
					AccountData[playerid][pSelectItem] = id;
					format(str, sizeof(str), "Barang: %s - Jumlah: %d\n\n"YELLOW_E"Harap tentukan berapa banyak item ini yang ingin Kamu simpan kedalam gudang:", string, InventoryData[playerid][id][invQuantity]);
                    Dialog_Show(playerid, WarehousePut, DIALOG_STYLE_INPUT, ""LIGHTBLUE"CityStars"WHITE" - Warehouse Deposit", str, "Store", "Back");
				}
			}
		}
	}
	else
	{
		Warehouse_Show(playerid, playerid);
	}
    return 1;
}

Dialog:WarehouseTake(playerid, response, listitem, inputtext[])
{
	new itemid = AccountData[playerid][pSelectItem];
	new string[32];
	strunpack(string, WareHouse[playerid][AccountData[playerid][pSelectItem]][cItemName]);
	if (response)
	{
		new amount = strval(inputtext);

		if (amount < 1 || amount > WareHouse[playerid][AccountData[playerid][pSelectItem]][cItemQuantity])
		{
			new str[156];
			format(str, sizeof(str), "Barang: %s - Jumlah: %d\n\n"YELLOW_E"Harap tentukan berapa banyak item ini yang ingin Kamu ambil dari gudang:", string, WareHouse[playerid][AccountData[playerid][pSelectItem]][cItemQuantity]);
			Dialog_Show(playerid, WarehouseTake, DIALOG_STYLE_INPUT, ""LIGHTBLUE"CityStars"WHITE" - Warehouse Take", str, "Take", "Back");

			return 1;
		}

	    if(IsInventoryFull(playerid, WareHouse[playerid][itemid][cItemName], amount)) return ErrorMsg(playerid, "Inventory mu penuh");

		new id = Inventory_Add(playerid, string, WareHouse[playerid][AccountData[playerid][pSelectItem]][cItemModel], amount);

		if (id == -1)
			return ErrorMsg(playerid, "Kamu tidak memiliki slot inventory yang tersisa.");

		Warehouse_RemoveItem(playerid, string, amount);

		SuccesMsg(playerid, sprintf("Berhasil mengambil %s kedalam gudang", InventoryData[playerid][itemid][invItem]));
		Warehouse_Show(playerid, playerid);
	}
	else Warehouse_Show(playerid, playerid);
	return 1;
}	

Dialog:WarehousePut(playerid, response, listitem, inputtext[])
{
    new
		string[32];
		    
    strunpack(string, InventoryData[playerid][AccountData[playerid][pSelectItem]][invItem]);
    

	if(response)
	{
		new amount = strval(inputtext);

		if (amount < 1 || amount > InventoryData[playerid][AccountData[playerid][pSelectItem]][invQuantity])
		{
			new str[156];
			format(str, sizeof(str), "Barang: %s - Jumlah: %d\n\n"YELLOW_E"Harap tentukan berapa banyak item ini yang ingin Kamu simpan kedalam gudang:", string, InventoryData[playerid][AccountData[playerid][pSelectItem]][invQuantity]);
			Dialog_Show(playerid, WarehousePut, DIALOG_STYLE_INPUT, ""LIGHTBLUE"CityStars"WHITE" - Gudang", str, "Store", "Back");
			return 1;
		}

		if(IsWareHouseFull(playerid, string, amount)) return ErrorMsg(playerid, "Gudang kendaraan kamu telah penuh");

		Warehouse_AddItem(playerid, string, InventoryData[playerid][AccountData[playerid][pSelectItem]][invModel], amount);
		Inventory_Remove(playerid, string, amount);

		Inventory_Update(playerid);
		SuccesMsg(playerid, sprintf("Berhasil menyimpan %s kedalam gudang", InventoryData[playerid][AccountData[playerid][pSelectItem]][invItem]));
	}
	else Warehouse_Show(playerid, playerid);
	return 1;
}


Dialog:Dinasker(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				if(GetMoney(playerid) < 1000) return ErrorMsg(playerid, "Kamu tidak memiliki $1000 di kantong untuk menyewa gudang");
				if(AccountData[playerid][pWarehouse] == 1) return ErrorMsg(playerid, "Masa belaku warehouse kamu masih aktif");

				TakeMoney(playerid, 1000);
				AccountData[playerid][pWarehouse] = 1;
				AccountData[playerid][pWarehouseTime] = (gettime()+((24*3600)*7));
				SendCustomMessage(playerid, "Warehouse", ""WHITE"You managed to rent a warehouse at a price "LIGHTGREEN"$500"WHITE" valid until "LBLUE"%s", ConvertTimestamp(Timestamp:AccountData[playerid][pWarehouseTime]));
			}
			case 1:
			{
				if(AccountData[playerid][pWarehouse] == 0) return ErrorMsg(playerid, "Kamu belum menyewa gudang");
				Dialog_Show(playerid, WarehouseDuration, DIALOG_STYLE_MSGBOX, ""LIGHTBLUE"CityStars"WHITE" - Perpanjang Gudang", ""WHITE"valid until "LBLUE"%s\n\n"WHITE"Tekan '"YELLOW_E"Perpanjang"WHITE"' untuk memperpanjang masa sewa gudang kamu", "Perpanjang", "Tutup", ConvertTimestamp(Timestamp:AccountData[playerid][pWarehouseTime]));
			}
		}
	}
	return 1;
}

Dialog:WarehouseDuration(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(GetMoney(playerid) < 500) return ErrorMsg(playerid, "Kamu tidak memiliki $1500 di kantong untuk memperpanjang gudang");
		AccountData[playerid][pWarehouse] = 1;
		AccountData[playerid][pWarehouseTime] = (gettime()+((24*3600)*7));
		TakeMoney(playerid, 500);
		SendCustomMessage(playerid, "Warehouse", ""WHITE"You have successfully extended the warehouse at a price "LIGHTGREEN"$500"WHITE" valid until "LBLUE"%s", ConvertTimestamp(Timestamp:AccountData[playerid][pWarehouseTime]));
	}
	return 1;
}