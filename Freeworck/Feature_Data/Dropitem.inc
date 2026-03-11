stock Item_Delete(itemid)
{
    new query[450];
    if (itemid != -1 && DroppedItems[itemid][droppedExists])
	{
        DroppedItems[itemid][droppedModel] = 0;
		DroppedItems[itemid][droppedExists] = false;
		DroppedItems[itemid][droppedQuantity] = 0;
	    DroppedItems[itemid][droppedPos][0] = 0.0;
	    DroppedItems[itemid][droppedPos][1] = 0.0;
	    DroppedItems[itemid][droppedPos][2] = 0.0;
	    DroppedItems[itemid][droppedInt] = 0;
	    DroppedItems[itemid][droppedWorld] = 0;

	  	if(DroppedItems[itemid][droppedObject] != INVALID_STREAMER_ID) DestroyDynamicObject(DroppedItems[itemid][droppedObject]), DroppedItems[itemid][droppedObject] = INVALID_STREAMER_ID;

		if(IsValidDynamic3DTextLabel(DroppedItems[itemid][droppedText3D])) DestroyDynamic3DTextLabel(DroppedItems[itemid][droppedText3D]);

		DroppedItems[itemid][droppedText3D] = Text3D:INVALID_STREAMER_ID;
		

	    mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `dropped` WHERE `ID` = '%d'", DroppedItems[itemid][droppedID]);
	    mysql_tquery(g_SQL, query);

		Iter_Remove(DroppedItem, itemid);
	}
	return 1;
}

stock Item_Nearest(playerid)
{
    for (new i = 0; i != MAX_DROPPED_ITEMS; i ++) if (DroppedItems[i][droppedExists] && IsPlayerInRangeOfPoint(playerid, 1.5, DroppedItems[i][droppedPos][0], DroppedItems[i][droppedPos][1], DroppedItems[i][droppedPos][2]))
	{
	    if (GetPlayerInterior(playerid) == DroppedItems[i][droppedInt] && GetPlayerVirtualWorld(playerid) == DroppedItems[i][droppedWorld])
	        return i;
	}
	return -1;
}

stock PickupItem(playerid, itemid)
{
	if (itemid != -1 && DroppedItems[itemid][droppedExists])
	{
		if(GetItemAllKG(playerid) + GetDropKG(itemid, DroppedItems[itemid][droppedQuantity]) > GetPlayerMaxInventory(playerid)) return ErrorMsg(playerid, "Inventory mu sudah penuh");
	    new id = Inventory_Add(playerid, DroppedItems[itemid][droppedItem], DroppedItems[itemid][droppedModel], DroppedItems[itemid][droppedQuantity]);

	    if (id == -1)
	        return ErrorMsg(playerid, "Slot Inventory kamu FULL.");

	    Item_Delete(itemid);
	}
	return 1;
}

Function:Dropped_Load()
{
	new rows = cache_num_rows();
 	if(rows)
  	{
    	forex(i, rows)
		{
		    cache_get_value_name_int(i, "ID", DroppedItems[i][droppedID]);

			cache_get_value_name(i, "itemName", DroppedItems[i][droppedItem]);
			cache_get_value_name(i, "itemPlayer", DroppedItems[i][droppedPlayer]);

			cache_get_value_name_int(i, "itemModel", DroppedItems[i][droppedModel]);
			cache_get_value_name_int(i, "itemQuantity", DroppedItems[i][droppedQuantity]);
			cache_get_value_name_float(i, "itemX", DroppedItems[i][droppedPos][0]);
			cache_get_value_name_float(i, "itemY", DroppedItems[i][droppedPos][1]);
			cache_get_value_name_float(i, "itemZ", DroppedItems[i][droppedPos][2]);
			cache_get_value_name_int(i, "itemInt", DroppedItems[i][droppedInt]);
			cache_get_value_name_int(i, "itemWorld", DroppedItems[i][droppedWorld]);

			DroppedItems[i][droppedExists] = true;

			Iter_Add(DroppedItem, i);

			DroppedItems[i][droppedTime] = (gettime() + 300);

			DroppedItems[i][droppedObject] = CreateDynamicObject(DroppedItems[i][droppedModel], DroppedItems[i][droppedPos][0], DroppedItems[i][droppedPos][1], DroppedItems[i][droppedPos][2], 0.0, 0.0, 0.0, DroppedItems[i][droppedWorld], DroppedItems[i][droppedInt]);
			DroppedItems[i][droppedText3D] = CreateDynamic3DTextLabel(sprintf("[%s]\n: (Q: %d, %.3f KG) :", DroppedItems[i][droppedItem], DroppedItems[i][droppedQuantity], GetGItemKG(DroppedItems[i][droppedItem], DroppedItems[i][droppedQuantity])), X11_LIGHT_SKY_BLUE_1,DroppedItems[i][droppedPos][0], DroppedItems[i][droppedPos][1], DroppedItems[i][droppedPos][2], 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, DroppedItems[i][droppedWorld], DroppedItems[i][droppedInt]);
		}
		printf("[SERVER]: %d drop item were loaded from database...", rows);
	}
	return 1;
}

DropItem(item[], player[], model, quantity, Float:x, Float:y, Float:z, interior, world, weaponid = 0, ammo = 0)
{
	new
	   query[300], index;

	if ((index = Iter_Free(DroppedItem)) != -1)
	{
		Iter_Add(DroppedItem, index);
	    format(DroppedItems[index][droppedItem], 32, item);
	    format(DroppedItems[index][droppedPlayer], 24, player);

		DroppedItems[index][droppedModel] = model;
		DroppedItems[index][droppedTime] = (gettime() + 300);
		DroppedItems[index][droppedQuantity] = quantity;
		DroppedItems[index][droppedWeapon] = weaponid;
  		DroppedItems[index][droppedAmmo] = ammo;
		DroppedItems[index][droppedPos][0] = x;
		DroppedItems[index][droppedPos][1] = y;
		DroppedItems[index][droppedPos][2] = z;
		DroppedItems[index][droppedExists] = true;

		DroppedItems[index][droppedInt] = interior;
		DroppedItems[index][droppedWorld] = world;

		DroppedItems[index][droppedObject] = CreateDynamicObject(model, x, y, z, 0.0, 0.0, 0.0, world, interior);

 		DroppedItems[index][droppedText3D] = CreateDynamic3DTextLabel(sprintf("[%s]"WHITE"\n: (Q: %d, %.3f KG) :", item, quantity, GetGItemKG(item, quantity)), X11_GREEN, x, y, z, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, world, interior);

 		format(query, sizeof(query), "INSERT INTO `dropped` (`itemName`, `itemPlayer`, `itemModel`, `itemQuantity`, `itemWeapon`, `itemAmmo`, `itemX`, `itemY`, `itemZ`, `itemInt`, `itemWorld`) VALUES('%s', '%s', '%d', '%d', '%d', '%d', '%.4f', '%.4f', '%.4f', '%d', '%d')", item, player, model, quantity, weaponid, ammo, x, y, z, interior, world);
		mysql_tquery(g_SQL, query, "OnDroppedItem", "d", index);
		return index;
	}
	return -1;
}

Function:OnDroppedItem(itemid)
{
	if (itemid == -1 || !DroppedItems[itemid][droppedModel])
	    return 0;

	DroppedItems[itemid][droppedID] = cache_insert_id();
	return 1;
}

DropPlayerItem(playerid, itemid, quantity = 1)
{
	if (itemid == -1 || !InventoryData[playerid][itemid][invExists])
	    return 0;

    new
		Float:x,
  		Float:y,
    	Float:z,
		Float:angle,
		string[32];

	strunpack(string, InventoryData[playerid][itemid][invItem]);

	if (InventoryData[playerid][itemid][invQuantity] < 2)
	{
		if (!strcmp(string, "Colt 45") && AccountData[playerid][pHoldWeapon] == 22)
			HoldWeapon(playerid, 0);

		else if (!strcmp(string, "Desert Eagle") && AccountData[playerid][pHoldWeapon] == 24)
			HoldWeapon(playerid, 0);

		else if (!strcmp(string, "Shotgun") && AccountData[playerid][pHoldWeapon] == 25)
			HoldWeapon(playerid, 0);

		else if (!strcmp(string, "Sawn-off Shotgun") && AccountData[playerid][pHoldWeapon] == 26)
			HoldWeapon(playerid, 0);

		else if (!strcmp(string, "Micro SMG") && AccountData[playerid][pHoldWeapon] == 28)
			HoldWeapon(playerid, 0);

		else if (!strcmp(string, "MP5") && AccountData[playerid][pHoldWeapon] == 29)
			HoldWeapon(playerid, 0);

		else if (!strcmp(string, "AK-47") && AccountData[playerid][pHoldWeapon] == 30)
			HoldWeapon(playerid, 0);

	 	else if (!strcmp(string, "Rifle") && AccountData[playerid][pHoldWeapon] == 33)
		 	HoldWeapon(playerid, 0);

		else if (!strcmp(string, "Sniper") && AccountData[playerid][pHoldWeapon] == 34)
			HoldWeapon(playerid, 0);
	}

	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, angle);

	DropItem(string, ReturnName(playerid), InventoryData[playerid][itemid][invModel], quantity, x, y, z - 0.9, GetPlayerInterior(playerid), GetPlayerVirtualWorld(playerid));
 	Inventory_Remove(playerid, string, quantity);
	Inventory_Close(playerid);

	ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, 0, 0, 0, 0, 0, 1);
 	SendActionMessage(playerid, sprintf("%s menaruh %s lalu membuangnya.", ReturnName(playerid), string));
	return 1;
}

Dialog:DropItem(playerid, response, listitem, inputtext[])
{
    new
        itemid = AccountData[playerid][pSelectItem],
        string[32];

    strunpack(string, InventoryData[playerid][itemid][invItem]);

    if(response)
    {
        if(isnull(inputtext))
            return Dialog_Show(playerid, DropItem, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - DROP", "Barang: %s - Jumlah: %d\n\n"YELLOW"Harap tentukan berapa banyak item ini yang ingin Kamu jatuhkan:", "Drop", "Cancel", string, InventoryData[playerid][itemid][invQuantity]);

        if(strval(inputtext) < 1 || strval(inputtext) > InventoryData[playerid][itemid][invQuantity])
            return Dialog_Show(playerid, DropItem, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - DROP", "Error: Jumlah yang ditentukan tidak mencukupi.\n\nItem: %s - Quantity: %d\n\n"YELLOW"Harap tentukan berapa banyak item ini yang ingin Kamu jatuhkan:", "Drop", "Cancel", string, InventoryData[playerid][itemid][invQuantity]);

        DropPlayerItem(playerid, itemid, strval(inputtext));
		Inventory_Close(playerid);
        // removetdkanan(playerid);
    }
    return 1;
}
