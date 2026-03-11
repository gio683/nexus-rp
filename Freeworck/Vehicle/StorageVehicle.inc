Float:GetVehicleMaxKillo(modelid)
{
    if(VehicleStorage[modelid - 400][c_quantity])
		return VehicleStorage[modelid - 400][c_quantity];

	return 300.0;
}

stock Car_GetFreeID(carid)
{
	if (carid == -1)
	    return 0;

	for (new i = 0; i < MAX_CAR_STORAGE; i ++)
	{
	    if (!CarStorage[carid][i][cItemExists])
	        return i;
	}
	return -1;
}


stock Car_AddItem(carid, item[], model, quantity = 1, slotid = -1)
{
    if (carid == -1 )
	    return 0;

	new
		itemid = Car_GetItemID(carid, item),
		string[328];

	if (itemid == -1)
	{
	    itemid = Car_GetFreeID(carid);

	    if (itemid != -1)
	    {
	        if (slotid != -1)
	            itemid = slotid;

	        CarStorage[carid][itemid][cItemExists] = true;
	        CarStorage[carid][itemid][cItemModel] = model;
	        CarStorage[carid][itemid][cItemQuantity] = quantity;

	        strpack(CarStorage[carid][itemid][cItemName], item, 32 char);

			format(string, sizeof(string), "INSERT INTO `carstorage` (`ID`, `itemName`, `itemModel`, `itemQuantity`) VALUES('%d', '%s', '%d', '%d')",VehicleData[carid][cID], item, model, quantity);
			mysql_tquery(g_SQL, string, "OnCarStorageAdd", "dd", carid, itemid);

	        return itemid;
		}
		return -1;
	}
	else
	{
	    format(string, sizeof(string), "UPDATE `carstorage` SET `itemQuantity` = `itemQuantity` + %d WHERE `ID` = '%d' AND `itemID` = '%d'", quantity,VehicleData[carid][cID], CarStorage[carid][itemid][cItemID]);
	    mysql_tquery(g_SQL, string);

	    CarStorage[carid][itemid][cItemQuantity] += quantity;
	}
	return itemid;
}


forward OnCarStorageAdd(carid, itemid);
public OnCarStorageAdd(carid, itemid)
{
	CarStorage[carid][itemid][cItemID] = cache_insert_id();
	return 1;
}

stock Car_GetItemID(carid, item[])
{
	if (carid == -1 )
	    return 0;

	for (new i = 0; i < MAX_CAR_STORAGE; i ++)
	{
	    if (!CarStorage[carid][i][cItemExists])
	        continue;

		if (!strcmp(CarStorage[carid][i][cItemName], item)) return i;
	}
	return -1;
}
	
stock Car_RemoveItem(carid, item[], quantity = 1)
{
    if (carid == -1)
	    return 0;

	new
		itemid = Car_GetItemID(carid, item),
		string[456];

	if (itemid != -1)
	{
	    if (CarStorage[carid][itemid][cItemQuantity] > 0)
	    {
	        CarStorage[carid][itemid][cItemQuantity] -= quantity;
		}
		if (quantity == -1 || CarStorage[carid][itemid][cItemQuantity] < 1)
		{
		    CarStorage[carid][itemid][cItemExists] = false;
		    CarStorage[carid][itemid][cItemModel] = 0;
		    CarStorage[carid][itemid][cItemQuantity] = 0;

		    format(string, sizeof(string), "DELETE FROM `carstorage` WHERE `ID` = '%d' AND `itemID` = '%d'",VehicleData[carid][cID], CarStorage[carid][itemid][cItemID]);
	        mysql_tquery(g_SQL, string);

			printf(string);
			
		}
		else if (quantity != -1 && CarStorage[carid][itemid][cItemQuantity] > 0)
		{
			format(string, sizeof(string), "UPDATE `carstorage` SET `itemQuantity` = `itemQuantity` - %d WHERE `ID` = '%d' AND `itemID` = '%d'", quantity,VehicleData[carid][cID], CarStorage[carid][itemid][cItemID]);
            mysql_tquery(g_SQL, string);

		}
		return 1;
	}
	return 0;
}

Function:OnLoadCarStorage(carid)
{
	new name[128];
	new count = cache_num_rows();
	if(count > 0)
	{
	    for(new i = 0; i < count; i++)
	    {
			CarStorage[carid][i][cItemExists] = true;
			cache_get_value_name_int(i, "itemID", CarStorage[carid][i][cItemID]);
			cache_get_value_name_int(i, "itemModel", CarStorage[carid][i][cItemModel]);
			cache_get_value_name_int(i, "itemQuantity", CarStorage[carid][i][cItemQuantity]);

			cache_get_value_name(i, "itemName", name);
			strpack(CarStorage[carid][i][cItemName], name, 32 char);
		}
	}
	return 1;
}


Car_ShowTrunk(playerid, carid)
{
	static
	    string[MAX_CAR_STORAGE * 32],
		amount = 0,
		name[32];

	string[0] = 0;
	amount = 0;

	for (new i = 0; i != MAX_CAR_STORAGE; i ++)
	{
	    if (CarStorage[carid][i][cItemExists])
		{
			strunpack(name, CarStorage[carid][i][cItemName]);

			if (CarStorage[carid][i][cItemQuantity] == 1) {
                format(string, sizeof(string), "%s%s\n", string, name);
			}
			else format(string, sizeof(string), "%s%s (%d)\n", string, name, CarStorage[carid][i][cItemQuantity]);

			amount++;
		}
	}
	if(amount < MAX_CAR_STORAGE)
	{
		format(string, sizeof(string), "%s"LIGHTGREEN"+ Tambahakan Barang\n", string);
	}

	new Float:max_veh_killo = GetVehicleMaxKillo(GetVehicleModel(VehicleData[carid][cVeh]));
	ShowPlayerDialog(playerid, DIALOG_TRUNK, DIALOG_STYLE_LIST, sprintf("Vehicle Storage (%.2f/%.2f) KG", GetVehicleItemAllKG(carid), max_veh_killo), string, "Select", "Cancel");
	return 1;
}
