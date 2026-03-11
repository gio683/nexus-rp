stock getplantname(value)
{
    new pstring[128];
    if(value == 1) format(pstring, sizeof(pstring), "Padi");
    if(value == 2) format(pstring, sizeof(pstring), "Jagung");
    if(value == 3) format(pstring, sizeof(pstring), "Cabai");
    if(value == 4) format(pstring, sizeof(pstring), "Garam");
    return pstring; 
}

stock PlantNearest(playerid)
{
    for (new i = 0; i != MAX_PLANT; i ++) if (PlantData[i][PlantExist] && IsPlayerInRangeOfPoint(playerid, 2.0, PlantData[i][PlantPos][0], PlantData[i][PlantPos][1], PlantData[i][PlantPos][2]))
	{
		if (GetPlayerInterior(playerid) == PlantData[i][PlantInt] && GetPlayerVirtualWorld(playerid) == PlantData[i][PlantVW])
			return i;
	}
	return -1;
}

stock IsAtLadangFarmer(playerid)
{
	if(IsPlayerConnected(playerid))
	{
        if(IsPlayerInDynamicArea(playerid, AreaData[areaFarmer][0]))
        {
            if(pData[playerid][pDutyFarmer] == 0) return ErrorMsg(playerid, "You haven't taken the job from Mr. Jogn!");
            return 1;
        }
	}
	return 0;
}

Function:Plant_Load()
{
    new rows = cache_num_rows();

    if(rows)
    {
        for(new i = 0; i < rows; i++)
        {
            Iter_Add(Plants, i);
            
            cache_get_value_name_int(i, "PID", PlantData[i][PlantID]);
            cache_get_value_name_int(i, "PlantType", PlantData[i][PlantType]);
            cache_get_value_name_int(i, "PlantTime", PlantData[i][PlantTime]);
            cache_get_value_name_float(i, "PlantX", PlantData[i][PlantPos][0]);
            cache_get_value_name_float(i, "PlantY", PlantData[i][PlantPos][1]);
            cache_get_value_name_float(i, "PlantZ", PlantData[i][PlantPos][2]);
            cache_get_value_name_float(i, "PlantA", PlantData[i][PlantPos][3]);
            cache_get_value_name_int(i, "PlantInt", PlantData[i][PlantInt]);
            cache_get_value_name_int(i, "PlantVW", PlantData[i][PlantVW]);


            PlantData[i][PlantExist] = true;
            PlantData[i][PlantReady] = false;
            RefrestPlant(i);
        }
        printf("[Plant Farmer]: %d Load ...", rows);
    }
    return 1;
}

SavePlantData(pid)
{
    new query[400];
    format(query, sizeof(query), "UPDATE `plants` SET `PlantType` = '%d', `PlantTime` = '%d', `PlantX` = '%.4f', `PlantY` = '%.4f', `PlantZ` = '%.4f', `PlantA` = '%.4f', `PlantInt` = '%d', `PlantVW` = '%d'  WHERE `PID` = '%d'",
    PlantData[pid][PlantType],
    PlantData[pid][PlantTime],
    PlantData[pid][PlantPos][0],
    PlantData[pid][PlantPos][1],
    PlantData[pid][PlantPos][2],
    PlantData[pid][PlantPos][3],
    PlantData[pid][PlantInt],
    PlantData[pid][PlantVW],
    PlantData[pid][PlantID]);

    printf("Plant %d Saved", PlantData[pid][PlantID]);    
    return mysql_tquery(g_SQL, query);
}

RefrestPlant(plantid)
{
    if (plantid != -1 && PlantData[plantid][PlantExist])
	{
        if(IsValidDynamicObject(PlantData[plantid][PlantObject])) DestroyDynamicObject(PlantData[plantid][PlantObject]);
        if(IsValidDynamicCP(PlantData[plantid][PlantCP])) DestroyDynamicCP(PlantData[plantid][PlantCP]);

        if(PlantData[plantid][PlantType] == PADI)
        {
            PlantData[plantid][PlantObject] = CreateDynamicObject(2247, PlantData[plantid][PlantPos][0], PlantData[plantid][PlantPos][1], PlantData[plantid][PlantPos][2] - 1.0, 0.0, 0.0, PlantData[plantid][PlantPos][3], PlantData[plantid][PlantVW], PlantData[plantid][PlantInt]);
        }
        else if(PlantData[plantid][PlantType] == JAGUNG)
        {
            PlantData[plantid][PlantObject] = CreateDynamicObject(862, PlantData[plantid][PlantPos][0], PlantData[plantid][PlantPos][1], PlantData[plantid][PlantPos][2] - 1.0, 0.0, 0.0, PlantData[plantid][PlantPos][3], PlantData[plantid][PlantVW], PlantData[plantid][PlantInt]);
        }
        else if(PlantData[plantid][PlantType] == CABAI)
        {
            PlantData[plantid][PlantObject] = CreateDynamicObject(2010, PlantData[plantid][PlantPos][0], PlantData[plantid][PlantPos][1], PlantData[plantid][PlantPos][2] - 1.5, 0.0, 0.0, PlantData[plantid][PlantPos][3], PlantData[plantid][PlantVW], PlantData[plantid][PlantInt]);
        }
        else if(PlantData[plantid][PlantType] == TEBU)
        {
            PlantData[plantid][PlantObject] = CreateDynamicObject(883, PlantData[plantid][PlantPos][0], PlantData[plantid][PlantPos][1], PlantData[plantid][PlantPos][2] - 6.0, 0.0, 0.0, PlantData[plantid][PlantPos][3], PlantData[plantid][PlantVW], PlantData[plantid][PlantInt]);
        }
        PlantData[plantid][PlantCP] = CreateDynamicCP(PlantData[plantid][PlantPos][0], PlantData[plantid][PlantPos][1], PlantData[plantid][PlantPos][2], 1.5, PlantData[plantid][PlantVW], PlantData[plantid][PlantInt], -1, 5.0);
    }    
    return 1;
}

Function:OnPlantCreated(pid)
{
    if (pid == -1 && !PlantData[pid][PlantExist])
        return 0;
	
    PlantData[pid][PlantID] = cache_insert_id();
    SavePlantData(pid);
    return 1;
}

timer CreatePlant[3000](playerid, type, time)
{
    new pid,
        Float:x,
        Float:y,
        Float:z,
        Float:ang;

    AccountData[playerid][pHarvest] = -1;
    if(GetPlayerPos(playerid, x, y, z) && GetPlayerFacingAngle(playerid, ang))
    {
        if ((pid = Iter_Free(Plants)) != -1)
        {
            Iter_Add(Plants, pid);
            PlantData[pid][PlantExist] = true;
            PlantData[pid][PlantType] = type;

            PlantData[pid][PlantPos][0] = x;
            PlantData[pid][PlantPos][1] = y;
            PlantData[pid][PlantPos][2] = z;
            PlantData[pid][PlantPos][3] = ang;
            PlantData[pid][PlantTime] = time;

            PlantData[pid][PlantInt] = GetPlayerInterior(playerid);
            PlantData[pid][PlantVW] = GetPlayerVirtualWorld(playerid);


            mysql_tquery(g_SQL, "INSERT INTO `plants` (`PlantInt`) VALUES(0)", "OnPlantCreated", "d", pid);
            RefrestPlant(pid);
            return pid;
        }
    }    
    return -1;
}

stock DestroyPlant(plantid)
{
    if (plantid != -1 && PlantData[plantid][PlantExist])
	{
	    new
	        string[64];

		format(string, sizeof(string), "DELETE FROM `plants` WHERE `PID` = '%d'", PlantData[plantid][PlantID]);
		mysql_query(g_SQL, string);

		if (IsValidDynamicObject(PlantData[plantid][PlantObject])) DestroyDynamicObject(PlantData[plantid][PlantObject]);
        if(IsValidDynamicCP(PlantData[plantid][PlantCP])) DestroyDynamicCP(PlantData[plantid][PlantCP]);

        Iter_Remove(Plants, plantid);
	    PlantData[plantid][PlantExist] = false;
		PlantData[plantid][PlantID] = 0;
	}
    return 1;
}

timer HarvestPlant[3000](playerid, plantid)
{
    if(PlantNearest(playerid) != plantid && GetPlayerSpecialAction(playerid) == SPECIAL_ACTION_DUCK && !PlantData[plantid][PlantExist])
        return 0;

    AccountData[playerid][pBladder] += 3;    
    switch (PlantData[plantid][PlantType])
    {
        case PADI:
        {
            new rand = Random(10, 15);
            Inventory_Add(playerid, "Padi", 2912, rand);

            DestroyPlant(plantid);
			SetPlayerThirst(playerid, AccountData[playerid][pEnergy] -5);
            AccountData[playerid][pHarvest] = -1;
            PlantData[plantid][PlantHarvest] = 0;
        }
        case JAGUNG:
        {
            new rand = Random(10, 15);
            Inventory_Add(playerid, "Jagung", 2912, rand);
            DestroyPlant(plantid);
            SetPlayerThirst(playerid, AccountData[playerid][pEnergy] -5);
            AccountData[playerid][pHarvest] = -1;
            PlantData[plantid][PlantHarvest] = 0;
        }
        case CABAI:
        {
            new rand = Random(10, 15);
            Inventory_Add(playerid, "Cabai", 2912, rand);
            DestroyPlant(plantid);
            SetPlayerThirst(playerid, AccountData[playerid][pEnergy] -5);
            AccountData[playerid][pHarvest] = -1;
            PlantData[plantid][PlantHarvest] = 0;
        }
        case TEBU:
        {
            new rand = Random(10, 15);
            Inventory_Add(playerid, "Garam", 2912, rand);
            DestroyPlant(plantid);
            SetPlayerThirst(playerid, AccountData[playerid][pEnergy] -5);
            AccountData[playerid][pHarvest] = -1;
            PlantData[plantid][PlantHarvest] = 0;
        }
    }    
    return 1;
}


Dialog:Menanam(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;

    if(AccountData[playerid][pHarvest] != -1) 
    {
        ErrorMsg(playerid, "Kamu dalam proses menanam.");
        return 1;
    }
    if(AccountData[playerid][pHunger] < 15 || AccountData[playerid][pEnergy] < 15) return ErrorMsg(playerid, "Kamu terlalu lelah untuk melakukan pekerjaan saat ini");
    
	if (PlantNearest(playerid) != -1)
	    return ErrorMsg(playerid, "Kamu tidak bisa menanam didekat tanaman lain!");

    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return ErrorMsg(playerid, "Kamu");  

    if (!strcmp(inputtext, "Padi", true))
	{   
		if(!IsAtLadangFarmer(playerid))
			return ErrorMsg(playerid, "Kamu tidak sedang berada di ladang flint!");

        if(Inventory_Count(playerid, "Bibit Padi") < 1) return ErrorMsg(playerid, "Kamu tidak memiliki bibit padi"); 
        
        ShowProgressbar(playerid, "MENANAM", 20); 
        Inventory_Remove(playerid, "Bibit Padi", 1);
        
        ApplyAnimation(playerid, "BOMBER", "BOM_Plant", 4.1, 0, 0, 0, 0, 0, 1);

        AccountData[playerid][pHarvest] = 1;
        defer CreatePlant(playerid,PADI, 120);
	}
    if (!strcmp(inputtext, "Jagung", true))
    {
        if(!IsAtLadangFarmer(playerid))
			return ErrorMsg(playerid, "Kamu tidak sedang berada di ladang flint!");

        if(Inventory_Count(playerid, "Bibit Jagung") < 1) return ErrorMsg(playerid, "Kamu tidak memiliki bibit jagung"); 

        ShowProgressbar(playerid, "MENANAM", 20); 
        Inventory_Remove(playerid, "Bibit Jagung", 1);

        ApplyAnimation(playerid, "BOMBER", "BOM_Plant", 4.1, 0, 0, 0, 0, 0, 1);
        
        AccountData[playerid][pHarvest] = 1;
        defer CreatePlant(playerid,JAGUNG, 120);
    }
    if (!strcmp(inputtext, "Cabai", true))
    {
        if(!IsAtLadangFarmer(playerid))
			return ErrorMsg(playerid, "Kamu tidak sedang berada di ladang flint!");

        if(Inventory_Count(playerid, "Bibit Cabai") < 1) return ErrorMsg(playerid, "Kamu tidak memiliki bibit Cabai"); 

        ShowProgressbar(playerid, "MENANAM", 20); 
        Inventory_Remove(playerid, "Bibit Cabai", 1);
        
        ApplyAnimation(playerid, "BOMBER", "BOM_Plant", 4.1, 0, 0, 0, 0, 0, 1);

        AccountData[playerid][pHarvest] = 1;
        defer CreatePlant(playerid,CABAI, 120);
    }
    if (!strcmp(inputtext, "Garam", true))
    {
        if(!IsAtLadangFarmer(playerid))
			return ErrorMsg(playerid, "Kamu tidak sedang berada di ladang flint!");

        if(Inventory_Count(playerid, "Bibit Garam") < 1) return ErrorMsg(playerid, "Kamu tidak memiliki bibit Garam"); 

        ShowProgressbar(playerid, "MENANAM", 20);    
        Inventory_Remove(playerid, "Bibit Garam", 1);
        
        ApplyAnimation(playerid, "BOMBER", "BOM_Plant", 4.1, 0, 0, 0, 0, 0, 1);

        AccountData[playerid][pHarvest] = 1;
        defer CreatePlant(playerid,TEBU, 120);
    }
    return 1;
}

Dialog:SellPlant(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;
    if(listitem == 0)
    {
        if(!Inventory_HasItem(playerid, "Garam")) return ErrorMsg(playerid, "Kamu tidak memiliki Garam dalam kantong mu");
        SetTimerEx("JualGaram", 10000, false, "d", playerid); 
        ShowProgressbar(playerid, "MENJUAL GARAM", 10); 
    }
    if(listitem == 1)
    {
        if(!Inventory_HasItem(playerid, "Beras")) return ErrorMsg(playerid, "Kamu tidak memiliki Beras dalam kantong mu");
        SetTimerEx("JualCannedRice", 10000, false, "d", playerid); 
        ShowProgressbar(playerid, "MENJUAL BERAS", 10); 
    }
    else if(listitem == 2)
    {
        if(!Inventory_HasItem(playerid, "Tepung")) return ErrorMsg(playerid, "Kamu tidak memiliki Tepung dalam kantong mu");
        SetTimerEx("JualCorn", 10000, false, "d", playerid); 
        ShowProgressbar(playerid, "MENJUAL TEPUNG", 10);         
    }
    else if(listitem == 3)
    {
        if(!Inventory_HasItem(playerid, "Sambal")) return ErrorMsg(playerid, "Kamu tidak memiliki sambel dalam kantong mu");
        SetTimerEx("JualChili", 10000, false, "d", playerid); 
        ShowProgressbar(playerid, "MENJUAL SAMBEL", 10);         
    }
    else if(listitem == 4)
    {
        if(!Inventory_HasItem(playerid, "Gula")) return ErrorMsg(playerid, "Kamu tidak memiliki Gula dalam kantong mu");
        SetTimerEx("JualSugar", 10000, false, "d", playerid); 
        ShowProgressbar(playerid, "MENJUAL GULA", 10);         
    }    
    return 1;
}

Function:JualGaram(playerid, response, listitem, inputtext[])
{
    GiveMoney(playerid, garam * Inventory_Count(playerid, "Garam"));
    SuccesMsg(playerid, sprintf("Kamu telah menjual %d Beras seharga $%d", Inventory_Count(playerid, "Garam"), Inventory_Count(playerid, "Garam") * garam));
    Inventory_Remove(playerid, "Garam", Inventory_Count(playerid, "Garam"));
}

Function:JualCannedRice(playerid, response, listitem, inputtext[])
{
    GiveMoney(playerid, beras * Inventory_Count(playerid, "Beras"));
    SuccesMsg(playerid, sprintf("Kamu telah menjual %d Beras seharga $%d", Inventory_Count(playerid, "Beras"), Inventory_Count(playerid, "Beras") * beras));
    Inventory_Remove(playerid, "Beras", Inventory_Count(playerid, "Beras"));
}

Function:JualCorn(playerid, response, listitem, inputtext[])
{
    GiveMoney(playerid, tepung * Inventory_Count(playerid, "Tepung"));
    SuccesMsg(playerid, sprintf("Kamu telah menjual %d Tepung seharga $%d", Inventory_Count(playerid, "Tepung"), Inventory_Count(playerid, "Tepung") * tepung));
    Inventory_Remove(playerid, "Tepung", Inventory_Count(playerid, "Tepung"));
}

Function:JualChili(playerid, response, listitem, inputtext[])
{
    GiveMoney(playerid, sambal * Inventory_Count(playerid, "Sambal"));
    SuccesMsg(playerid, sprintf("Kamu telah menjual %d Sambal seharga $%d", Inventory_Count(playerid, "Sambal"), Inventory_Count(playerid, "Sambal") * sambal));
    Inventory_Remove(playerid, "Sambal", Inventory_Count(playerid, "Sambal"));
}

Function:JualSugar(playerid, response, listitem, inputtext[])
{
    GiveMoney(playerid, gula * Inventory_Count(playerid, "Gula"));
    SuccesMsg(playerid, sprintf("Kamu telah menjual %d Gula seharga $%d", Inventory_Count(playerid, "Gula"), Inventory_Count(playerid, "Gula") * gula));
    Inventory_Remove(playerid, "Gula", Inventory_Count(playerid, "Gula"));
}

Dialog:BuyRice(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;
    new jumlah = strval(inputtext);
    if(jumlah < 1) return ErrorMsg(playerid, "Input tidak valid");
    if(GetMoney(playerid) < jumlah * 2) return ErrorMsg(playerid, "Uang kamu tidak cukup untuk membeli bibit");

    TakeMoney(playerid, jumlah * 2);
    Inventory_Add(playerid, "Bibit Padi", 1575, jumlah);
    return 1;
}

Dialog:BuyCorn(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;
    new jumlah = strval(inputtext);
    if(jumlah < 1) return ErrorMsg(playerid, "Input tidak valid");
    //if(Inventory_Count(playerid, "Bibit Jagung") + jumlah > 20) return ErrorMsg(playerid, "Kamu hanya bisa membawa maksimal 29 bibit Corn");
    if(GetMoney(playerid) < jumlah * 2) return ErrorMsg(playerid, "Uang kamu tidak cukup untuk membeli bibit");

    TakeMoney(playerid, jumlah * 2);
    Inventory_Add(playerid, "Bibit Jagung", 1575, jumlah);
    return 1;
}

Dialog:BuyChili(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;
    new jumlah = strval(inputtext);
    if(jumlah < 1) return ErrorMsg(playerid, "Input tidak valid");
    //if(Inventory_Count(playerid, "Bibit Cabai") + jumlah > 20) return ErrorMsg(playerid, "Kamu hanya bisa membawa maksimal 20 bibit Corn");
    if(GetMoney(playerid) < jumlah * 2) return ErrorMsg(playerid, "Uang kamu tidak cukup untuk membeli bibit");

    TakeMoney(playerid, jumlah * 2);
    Inventory_Add(playerid, "Bibit Cabai", 1575, jumlah);
    return 1;
}

Dialog:BuySugarcane(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;
    new jumlah = strval(inputtext);
    if(jumlah < 1) return ErrorMsg(playerid, "Input tidak valid");
    //if(Inventory_Count(playerid, "Bibit Tebu") + jumlah > 20) return ErrorMsg(playerid, "Kamu hanya bisa membawa maksimal 20 bibit Sugar cane");
    if(GetMoney(playerid) < jumlah * 2) return ErrorMsg(playerid, "Uang kamu tidak cukup untuk membeli bibit");

    TakeMoney(playerid, jumlah * 2);
    Inventory_Add(playerid, "Bibit Garam", 1575, jumlah);
    return 1;
}


Dialog:BuyPlantx(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;
    if(response)
	{
		if(listitem == 0) //AH
		{
            Dialog_Show(playerid, BuyRice, DIALOG_STYLE_INPUT, ""LIGHT_BLUE""SERVER_NAME""WHITE" - Rice", "Masukan jumlah Rice yang ingin anda beli", "Beli", "Kembali");
        }
        if(listitem == 1)
        {
            Dialog_Show(playerid, BuyCorn, DIALOG_STYLE_INPUT, ""LIGHT_BLUE""SERVER_NAME""WHITE" - Corn", "Masukan jumlah Rice yang ingin anda beli", "Beli", "Kembali");
        }
        if(listitem == 2)
        {
            Dialog_Show(playerid, BuyChili, DIALOG_STYLE_INPUT, ""LIGHT_BLUE""SERVER_NAME""WHITE" - Chili", "Masukan jumlah Chili yang ingin anda beli", "Beli", "Kembali");
        }
        if(listitem == 3)
        {
            Dialog_Show(playerid, BuySugarcane, DIALOG_STYLE_INPUT, ""LIGHT_BLUE""SERVER_NAME""WHITE" - Garam", "Masukan jumlah Garam yang ingin anda beli", "Beli", "Kembali");
        }
    }
    return 1;
}

Dialog:Pekerjaan_Petani(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;

    if(!Inventory_HasItem(playerid, "Plastik")) return ErrorMsg(playerid, "Kamu membutuhkan 1 plastik untuk mengolah tanaman");
    switch(listitem)
    {
        case 0:
        {
            if(AccountData[playerid][pHunger] < 15 || AccountData[playerid][pEnergy] < 15) return ErrorMsg(playerid, "Kamu terlalu lelah untuk melakukan pekerjaan saat ini");
            if(Inventory_Count(playerid, "Padi") < 5) return ErrorMsg(playerid, "Jumlah Rice yang kamu miliki tidak mencukupi untuk di olah");
            Inventory_Remove(playerid, "Padi", 5);
            Inventory_Remove(playerid, "Plastik");

            SetTimerEx("BuatCannedRice", 20000, false, "d", playerid); 
            ShowProgressbar(playerid, "MENGOLAH PADI", 20); 
            ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 1, 0, 0, 0, 0, 1);
        }
        case 1:
        {
            if(AccountData[playerid][pHunger] < 15 || AccountData[playerid][pEnergy] < 15) return ErrorMsg(playerid, "Kamu terlalu lelah untuk melakukan pekerjaan saat ini");
            if(Inventory_Count(playerid, "Jagung") < 5) return ErrorMsg(playerid, "Jumlah Corn yang kamu miliki tidak mencukupi untuk di olah");
            Inventory_Remove(playerid, "Jagung", 5);
            Inventory_Remove(playerid, "Plastik");

            SetTimerEx("BuatCornBeku", 10000, false, "d", playerid); 
            ShowProgressbar(playerid, "MENGOLAH PADI", 10); 
            ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 1, 0, 0, 0, 0, 1);
        }
        case 2:
        {
            if(AccountData[playerid][pHunger] < 15 || AccountData[playerid][pEnergy] < 15) return ErrorMsg(playerid, "Kamu terlalu lelah untuk melakukan pekerjaan saat ini");
            if(Inventory_Count(playerid, "Cabai") < 5) return ErrorMsg(playerid, "Jumlah Chili yang kamu miliki tidak mencukupi untuk di olah");
            Inventory_Remove(playerid, "Cabai", 5);
            Inventory_Remove(playerid, "Plastik");

            SetTimerEx("BuatSambel", 10000, false, "d", playerid); 
            ShowProgressbar(playerid, "MENGOLAH CABAI", 10); 
            ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 1, 0, 0, 0, 0, 1);
        }
        case 3:
        {
            if(AccountData[playerid][pHunger] < 15 || AccountData[playerid][pEnergy] < 15) return ErrorMsg(playerid, "Kamu terlalu lelah untuk melakukan pekerjaan saat ini");
            if(Inventory_Count(playerid, "Garam") < 5) return ErrorMsg(playerid, "Jumlah Garam yang kamu miliki tidak mencukupi untuk di olah");
            Inventory_Remove(playerid, "Garam", 5);
            Inventory_Remove(playerid, "Plastik");

            SetTimerEx("BuatSugar", 10000, false, "d", playerid); 
            ShowProgressbar(playerid, "MENGOLAH GARAM", 10); 
            ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 1, 0, 0, 0, 0, 1);
        }
    }
    return 1;
}


Function:BuatCannedRice(playerid)
{
    ClearAnimations(playerid);
    Inventory_Add(playerid, "Beras", 2912, Random(1, 3));
    AccountData[playerid][pBladder] += RandomEx(1, 5);
}

Function:BuatCornBeku(playerid)
{
    ClearAnimations(playerid);
    Inventory_Add(playerid, "Tepung", 2912, Random(1, 3));
    AccountData[playerid][pBladder] += RandomEx(1, 5);
}

Function:BuatSambel(playerid)
{
    ClearAnimations(playerid);
    Inventory_Add(playerid, "Sambal", 2912, Random(1, 3));
    AccountData[playerid][pBladder] += RandomEx(1, 5);
}

Function:BuatSugar(playerid)
{
    ClearAnimations(playerid);
    Inventory_Add(playerid, "Gula", 2912, Random(1, 3));
    AccountData[playerid][pBladder] += RandomEx(1, 5);
}