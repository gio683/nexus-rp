new PenjaraDenda[MAX_PLAYERS], PenjaraTime[MAX_PLAYERS],
    ReasonPenjara[MAX_PLAYERS];

stock ShowFactionMenu(playerid)
{
    if(pData[playerid][pFaction] > 0) 
    {
        if(!pData[playerid][pOnDuty]) return ErrorMsg(playerid, "Kamu tidak On Duty!.");
        callcmd::panelfac(playerid, "");
    } 
    else if(pData[playerid][pFamily] > -1) 
    {
        callcmd::panelfamily(playerid, "");
    } 
    else return ErrorMsg(playerid, "Kamu bukan bagian dari faction/family!");
    return 1;
}

CMD:panelfac(playerid, params[])
{
    if(pData[playerid][pFaction] > 0 && pData[playerid][pOnDuty] == 1)
    {
        if(pData[playerid][pFaction] == 1)
        {
            new str[555], count = 0, header[128];

            strcat(header, "-\tPocket ID\n");
            foreach(new i : Player) if(IsPlayerConnected(i) && NearPlayer(playerid, i, 5) && i != playerid)
            {
                format(str, sizeof(str), "Pocket\t%d\n", i);
                strcat(header, str);
                SetPlayerListitemValue(playerid, count++, i);
            }
            if(count) {
                Dialog_Show(playerid, ListPanelFaction, DIALOG_STYLE_TABLIST_HEADERS, ""SERVER_NAME" - Action", header, "Pilih", "Tutup");
            }
        }
        else if(pData[playerid][pFaction] == 2)
        {
            new str[555], count = 0, header[128];

            strcat(header, "-\tPocket ID\n");
            foreach(new i : Player) if(IsPlayerConnected(i) && NearPlayer(playerid, i, 5) && i != playerid)
            {
                format(str, sizeof(str), "Pocket\t%d\n", i);
                strcat(header, str);
                SetPlayerListitemValue(playerid, count++, i);
            }
            if(count) {
                Dialog_Show(playerid, ListPanelFaction, DIALOG_STYLE_TABLIST_HEADERS, ""SERVER_NAME" - Action", header, "Pilih", "Tutup");
            }
        }
        else if(pData[playerid][pFaction] == 3)
        {
            new str[555], count = 0, header[128];

            strcat(header, "-\tPocket ID\n");
            foreach(new i : Player) if(IsPlayerConnected(i) && NearPlayer(playerid, i, 5) && i != playerid)
            {
                format(str, sizeof(str), "Pocket\t%d\n", i);
                strcat(header, str);
                SetPlayerListitemValue(playerid, count++, i);
            }
            if(count) {
                Dialog_Show(playerid, ListPanelFaction, DIALOG_STYLE_TABLIST_HEADERS, ""SERVER_NAME" - Action", header, "Pilih", "Tutup");
            }
        }
        else if(pData[playerid][pFaction] == 5)
        {
            new str[555], count = 0, header[128];

            strcat(header, "-\tPocket ID\n");
            foreach(new i : Player) if(IsPlayerConnected(i) && NearPlayer(playerid, i, 5) && i != playerid)
            {
                format(str, sizeof(str), "Pocket\t%d\n", i);
                strcat(header, str);
                SetPlayerListitemValue(playerid, count++, i);
            }
            if(count) {
                Dialog_Show(playerid, ListPanelFaction, DIALOG_STYLE_TABLIST_HEADERS, ""SERVER_NAME" - Action", header, "Pilih", "Tutup");
            }
        }
    }
    return 1;
}

Dialog:ListPanelFaction(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        if(pData[playerid][pFaction] == 1)
        {
            new string[288], otherid = GetPlayerListitemValue(playerid, listitem);

            format(string, sizeof(string), "Pending Invoice\nManual Invoicing\nGeledah\nBorgol\nBuka Borgol\nSeret\nMasukan Mobil\nKeluarkan Paksa\nPenjarakan\nEmergency call (911)\nList of Citizens' Debts");
            Dialog_Show(playerid, PanelFaction, DIALOG_STYLE_LIST, ""SERVER_NAME" - Faction Panel", string, "Pilih", "Batal");
            SetPVarInt(playerid, "FacionPanelList", otherid);
        }
        else if(pData[playerid][pFaction] == 3)
        {
            new string[288], otherid = GetPlayerListitemValue(playerid, listitem);

            format(string, sizeof(string), "Pending Invoice\nManual Invoicing\nTreatment\nSeret\nCheck Health\nEmergency call (911)");
            Dialog_Show(playerid, PanelFaction, DIALOG_STYLE_LIST, ""SERVER_NAME" - Faction Panel", string, "Pilih", "Batal");
            SetPVarInt(playerid, "FacionPanelList", otherid);
        }
        else if(pData[playerid][pFaction] == 5)
        {
            new string[288], otherid = GetPlayerListitemValue(playerid, listitem);

            format(string, sizeof(string), "Pending Invoice\nManual Invoicing");
            Dialog_Show(playerid, PanelFaction, DIALOG_STYLE_LIST, ""SERVER_NAME" - Faction Panel", string, "Pilih", "Batal");
            SetPVarInt(playerid, "FacionPanelList", otherid);
        }
    }
    return 1;
}

Dialog:PanelFaction(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        switch(listitem)
        {
            case 0: //Cek Invoice
            {
                new Float:x,
                Float:y,
                Float:z,
                nearhim[855],
                count;

                GetPlayerPos(playerid, x, y, z);

                foreach(new i : Player) if(AccountData[i][IsLoggedIn] && i != playerid && IsPlayerInRangeOfPoint(i, 2.0, x, y, z)) {
                    strcat(nearhim, sprintf("Pocket - %s (%d)", i, ReturnName(i)));
                    count ++;
                }
                if(count > 0) Dialog_Show(playerid, CEK_INVOICE_ID, DIALOG_STYLE_LIST, ""LIGHTBLUE"Nexus"WHITE" - Invoice (ID)", sprintf("%s", nearhim), "Pilih", "Batal");
                else ErrorMsg(playerid, "There is no one around you");                    
            }
            case 1: //Give InVoice
            {
                new Float:x,
                    Float:y,
                    Float:z,
                    nearhim[855],
                    count;

                GetPlayerPos(playerid, x, y, z);

                foreach(new i : Player) if(AccountData[i][IsLoggedIn] && i != playerid && IsPlayerInRangeOfPoint(i, 2.0, x, y, z)) {
                    if(count % 2 == 0) strcat(nearhim, sprintf(""WHITE"Pocket - "YELLOW_E"%s (%d)\n", ReturnName(i), i));
                    else strcat(nearhim, sprintf(""GREY_E"Pocket - "YELLOW_E"%s (%d)\n", ReturnName(i), i));
                    count ++;
                }
                if(count > 0) Dialog_Show(playerid, INVOICE_ID, DIALOG_STYLE_LIST, ""LIGHTBLUE"Nexus"WHITE" - Invoice (ID)", sprintf("%s", nearhim), "Pilih", "Batal");
                else ErrorMsg(playerid, "There is no one around you");                    
            }
            case 2: //Geledah and Revive
            {
                if(pData[playerid][pFaction] == 1)
                {
                    Dialog_Show(playerid, ListGeledahFac, DIALOG_STYLE_LIST, ""SERVER_NAME" - Geledah", "Geledah Weapon\nGeledah Inventory", "Select", "Batal");
                }     

                if(pData[playerid][pFaction] == 3)
                {
                    new Float:x,
                        Float:y,
                        Float:z,
                        nearhim[855],
                        count;

                    GetPlayerPos(playerid, x, y, z);

                    foreach(new i : Player) if(AccountData[i][IsLoggedIn] && i != playerid && IsPlayerInRangeOfPoint(i, 2.0, x, y, z)) {
                        if(count % 2 == 0) strcat(nearhim, sprintf(""WHITE"Pocket - "YELLOW_E"%s (%d)\n", ReturnName(i), i));
                        else strcat(nearhim, sprintf(""GREY_E"Pocket - "YELLOW_E"%s (%d)\n", ReturnName(i), i));
                        count ++;
                    }
                    if(count > 0) Dialog_Show(playerid, TREATMENT_ID, DIALOG_STYLE_LIST, ""LIGHTBLUE"Nexus"WHITE" - Medic Treatment (ID)", sprintf("%s", nearhim), "Pilih", "Batal");
                    else ErrorMsg(playerid, "There is no one around you");
                }
            }
            case 3: //Borgol dan seret
            {
                if(pData[playerid][pFaction] == 1)
                {                
                    new otherid = GetPVarInt(playerid, "FacionPanelList");

                    pData[otherid][pCuffed] = 1;
                    InfoMsg(otherid, sprintf("You've been cuffed by ~r~%s", ReturnName(playerid)));
                    SendActionMessage(playerid, sprintf("Tightens a pair of handcuffs on %s's wrists.", ReturnName(otherid)));
                    SetPlayerSpecialAction(otherid, SPECIAL_ACTION_CUFFED);
                    TogglePlayerControllable(otherid, 0);  
                }
                if(pData[playerid][pFaction] == 3)
                {
                    new otherid = GetPVarInt(playerid, "FacionPanelList");
                    if(pData[otherid][pDragged] == 0)
                    {
                        pData[playerid][pOnDrag] = otherid;
                        pData[otherid][pDragged] = 1;
                        pData[otherid][pDraggedBy] = playerid;

                        pData[otherid][pDragTimer] = SetTimerEx("DragUpdate", 1000, true, "ii", playerid, otherid);
                    }
                    else if(pData[otherid][pDragged] == 1)
                    {
                        StopDragging(playerid);
                        StopDragging(otherid);
                    }                    
                }                                  
            }
            case 4: //Buka Borgol dan cek heatlh
            {
                new otherid = GetPVarInt(playerid, "FacionPanelList");
                if(pData[playerid][pFaction] == 1)
                {
                    pData[otherid][pCuffed] = 0;
                    InfoMsg(otherid, sprintf("You've been uncuffed by ~g~%s", ReturnName(playerid)));
                    SendActionMessage(playerid, sprintf("Taken outs handcuffs from %s's wrists.",ReturnName(otherid)));
                    SetPlayerSpecialAction(otherid, SPECIAL_ACTION_NONE);
                    TogglePlayerControllable(otherid, 1);
                }    
                if(pData[playerid][pFaction] == 3)
                {
                    Health_Show(playerid, otherid);
                }    
            }
            case 5: //Seret dan Emergency
            {
                new otherid = GetPVarInt(playerid, "FacionPanelList");
                if(pData[playerid][pFaction] == 1)
                {
                    if(pData[otherid][pDragged] == 0)
                    {
                        pData[playerid][pOnDrag] = otherid;
                        pData[otherid][pDragged] = 1;
                        pData[otherid][pDraggedBy] = playerid;

                        pData[otherid][pDragTimer] = SetTimerEx("DragUpdate", 1000, true, "ii", playerid, otherid);
                    }
                    else if(pData[otherid][pDragged] == 1)
                    {
                        StopDragging(playerid);
                        StopDragging(otherid);
                    }
                }    
                if(pData[playerid][pFaction] == 3)
                {
                    ShowEmergency(playerid);  
                }    
            }
            case 6: //Masukkan Mobil
            {
                new vehicleid = GetNearestVehicleToPlayer(playerid, 3.0, false), otherid = GetPVarInt(playerid, "FacionPanelList");

                if(vehicleid == INVALID_VEHICLE_ID) return ErrorMsg(playerid, "Anda tidak berada di dekat kendaraan apa pun");
                if(!pData[otherid][pCuffed]) return ErrorMsg(playerid, "Pemain tidak diborgol saat ini.");
                if(GetVehicleMaxSeats(vehicleid) < 2) return ErrorMsg(playerid, "Anda tidak dapat memasukan pemain itu di dalam kendaraan ini");
                if(!IsPlayerInVehicle(otherid, vehicleid))
                {
                    new seatid = GetAvailableSeat(vehicleid, 2);

                    if(seatid == -1) return ErrorMsg(playerid, "Tidak ada lagi kursi yang tersisa.");

                    new string[64];

                    format(string, sizeof(string), "You've been ~r~detained~w~ by %s.", ReturnName(playerid));
                    TogglePlayerControllable(otherid, 0);
                    
                    PutPlayerInVehicle(otherid, vehicleid, seatid);

                    SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s opens the door and places %s into the vehicle.", ReturnName(playerid), ReturnName(otherid));
                    InfoTD_MSG(otherid, 3500, string);
                }
            }
            case 7: //Keluarkan Paksa
            {
                new vehicleid = GetNearestVehicleToPlayer(playerid, 3.0, false), otherid = GetPVarInt(playerid, "FacionPanelList");

                if(vehicleid == INVALID_VEHICLE_ID) return ErrorMsg(playerid, "Anda tidak berada di dekat kendaraan apa pun.");
                if(IsPlayerInVehicle(otherid, vehicleid))
                {
                    TogglePlayerControllable(otherid, 0);
                    pData[otherid][pCuffed] = 1;
                    SetPlayerSpecialAction(otherid, SPECIAL_ACTION_CUFFED);

                    RemoveFromVehicle(otherid);
                    SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s opens the door and pulls %s out the vehicle.", ReturnName(playerid), ReturnName(otherid));
                }
            }
            case 8: //Penjarakan
            {
                Dialog_Show(playerid, AddHargaDenda, DIALOG_STYLE_INPUT, ""SERVER_NAME" - Penjara", "Mohon masukkan harga denda ini :", "Input", "Cancel");
            }
            case 9: //Emergency
            {
                ShowEmergency(playerid);
            }
            case 10: //List of Citizens' Debts
            {
                new str[2000];
                strcat(str, "Nama Lengkap\tNomor Handphone\tTotal Hutang\n");
                foreach(new i : Player)
                {
                    if(AccountData[i][pBankMoney] < 0 && AccountData[i][pSpawned])
                    {
                        format(str, sizeof(str), "%s"YELLOW_E"%s"WHITE"\t%d\t"LIGHTGREEN"$%d"WHITE"\n", str, ReturnName(i), AccountData[i][pPhone], AccountData[i][pBankMoney]);
                    }
                }
                Dialog_Show(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, ""LIGHTBLUE"Nexus"WHITE" - List of Citizens' Debts", str, "Close", "");                
            }
        }
    }
    return 1;
}

Dialog:AddHargaDenda(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        if(isnull(inputtext))
        {
            ErrorMsg(playerid, "Silakan masukkan harga denda!");
            Dialog_Show(playerid, AddHargaDenda, DIALOG_STYLE_INPUT, ""SERVER_NAME" - Penjara", "Mohon masukkan harga denda ini :", "Input", "Cancel");
            return 1;
        }
        else if(strlen(inputtext) < 1 || strlen(inputtext) > 9999999)
        {
            ErrorMsg(playerid, "Silakan masukkan harga denda! Harus antara $1 - 9999999 karakter.");
            Dialog_Show(playerid, AddHargaDenda, DIALOG_STYLE_INPUT, ""SERVER_NAME" - Penjara", "Mohon masukkan harga denda ini :", "Input", "Cancel");
            return 1;
        }
        else if(!IsValidAngka(inputtext))
        {
            ErrorMsg(playerid, "Denda hanya dapat berisi angka");
            Dialog_Show(playerid, AddHargaDenda, DIALOG_STYLE_INPUT, ""SERVER_NAME" - Penjara", "Mohon masukkan harga denda ini :", "Input", "Cancel");
            return 1;
        }
        else
        {
            PenjaraDenda[playerid] = strval(inputtext);
            new str[288];
            format(str, sizeof(str),"Denda Penjara Sebesar : $%d\nMohon masukkan reason penjara yang ingin diberikan :", PenjaraDenda[playerid]);
            Dialog_Show(playerid, ReasonPenjara, DIALOG_STYLE_INPUT, ""SERVER_NAME" - Penjara", str, "Input", "Cancel");
        }
    }
    return 1;
}


Dialog:ReasonPenjara(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        if(isnull(inputtext))
        {
            ErrorMsg(playerid, "Silakan masukkan reason penjara!");
            new str[288];
            format(str, sizeof(str),"Denda Penjara Sebesar : $%d\nMohon masukkan reason penjara yang ingin diberikan :", PenjaraDenda[playerid]);
            Dialog_Show(playerid, ReasonPenjara, DIALOG_STYLE_INPUT, ""SERVER_NAME" - Penjara", str, "Input", "Cancel");
            return 1;
        }
        else if(strlen(inputtext) < 1 || strlen(inputtext) > 120)
        {
            new str[288];
            ErrorMsg(playerid, "Silakan masukkan reason penjara! Harus antara 1 - 120 karakter.");
            format(str, sizeof(str),"Denda Penjara Sebesar : $%d\nMohon masukkan reason penjara yang ingin diberikan :", PenjaraDenda[playerid]);
            Dialog_Show(playerid, ReasonPenjara, DIALOG_STYLE_INPUT, ""SERVER_NAME" - Penjara", str, "Input", "Cancel");
            return 1;
        }
        else if(!IsValidHuruf(inputtext))
        {
            new str[288];
            ErrorMsg(playerid, "Denda hanya dapat berisi huruf");
            format(str, sizeof(str),"Denda Penjara Sebesar : $%d\nMohon masukkan reason penjara yang ingin diberikan :", PenjaraDenda[playerid]);
            Dialog_Show(playerid, ReasonPenjara, DIALOG_STYLE_INPUT, ""SERVER_NAME" - Penjara", str, "Input", "Cancel");
            return 1;
        }
        else
        {
            new str[288];
            format(str, sizeof(str),"Denda Penjara Sebesar : $%d\n Reason Penjara : %s\nMohon masukkan berapa waktu penjara yang ingin diberikan :", PenjaraDenda[playerid], inputtext);
            Dialog_Show(playerid, AddWaktuPenjara, DIALOG_STYLE_INPUT, ""SERVER_NAME" - Penjara", str, "Input", "Cancel");
            format(ReasonPenjara[playerid], 230, inputtext);
        }
    }
    return 1;
}

Dialog:AddWaktuPenjara(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        if(isnull(inputtext))
        {
            ErrorMsg(playerid, "Silakan masukkan waktu penjara!");
            new str[288];
            format(str, sizeof(str),"Denda Penjara Sebesar : $%d\n Reason Penjara : %s\nMohon masukkan berapa waktu penjara yang ingin diberikan :", PenjaraDenda[playerid], ReasonPenjara[playerid]);
            Dialog_Show(playerid, AddWaktuPenjara, DIALOG_STYLE_INPUT, ""SERVER_NAME" - Penjara", str, "Input", "Cancel");
            return 1;
        }
        else if(strlen(inputtext) < 1 || strlen(inputtext) > 9999999)
        {
            ErrorMsg(playerid, "Silakan masukkan waktu penjara! Harus antara 1 - 9999999 Time.");
            new str[288];
            format(str, sizeof(str),"Denda Penjara Sebesar : $%d\n Reason Penjara : %s\nMohon masukkan berapa waktu penjara yang ingin diberikan :", PenjaraDenda[playerid], ReasonPenjara[playerid]);
            Dialog_Show(playerid, AddWaktuPenjara, DIALOG_STYLE_INPUT, ""SERVER_NAME" - Penjara", str, "Input", "Cancel");
            return 1;
        }
        else if(!IsValidAngka(inputtext))
        {
            ErrorMsg(playerid, "hanya dapat berisi angka");
            new str[288];
            format(str, sizeof(str),"Denda Penjara Sebesar : $%d\n Reason Penjara : %s\nMohon masukkan berapa waktu penjara yang ingin diberikan :", PenjaraDenda[playerid], ReasonPenjara[playerid]);
            Dialog_Show(playerid, AddWaktuPenjara, DIALOG_STYLE_INPUT, ""SERVER_NAME" - Penjara", str, "Input", "Cancel");
            return 1;
        }
        else
        {
            new RandomPenjara = RandomEx(1, 4),
                otherid = GetPVarInt(playerid, "FacionPanelList");

            PenjaraTime[playerid] = strval(inputtext);
            TakeMoney(otherid, PenjaraDenda[playerid]);
            pData[otherid][pArrest] = RandomPenjara;
            pData[otherid][pArrestTime] = PenjaraTime[playerid] * 60;

            SetPlayerArrest(otherid, RandomPenjara);

            new query[512];
            mysql_format(g_SQL, query, sizeof(query), "INSERT INTO arrestrecord(owner, reason, issued, date, fine) VALUES ('%d', '%s', '%s', CURRENT_TIMESTAMP(), '%d')", pData[otherid][pID], ReasonPenjara[playerid], ReturnName(playerid), FormatMoney(PenjaraDenda[playerid]));
            mysql_tquery(g_SQL, query);
            SendFactionMessage(1, COLOR_BLUE, ""BLUE_E"ARREST: "RED_E"%s "YELLOW_E"Has Been Arrested By "SBLUE_E"%s", ReturnName2(otherid), ReturnName2(playerid));
        }
    }
    return 1;
}

stock GeledahInv(playerid, otherid)
{
    if(!IsPlayerConnected(otherid)) return 0;

    new
        inv[255],
        name[128],
        count = 0,
        str[258],
        infoinv[258];

    strcat(inv, "Name\tJumlah\tBerat Barang\n");
    for (new i = 0; i < MAX_INVENTORY; i++) if(InventoryData[otherid][i][invExists]) {
        strunpack(name, InventoryData[otherid][i][invItem]);
        format(infoinv, sizeof(infoinv), "%s\t%d\t%.3f\n", name, InventoryData[otherid][i][invQuantity], GetItemAllKG(otherid));
        strcat(inv, infoinv);
        ListedInventory[playerid][count++] = i;
    }
    if(count) {
        pData[playerid][pStorageSelect] = 0;
        format(str, sizeof(str), ""SERVER_NAME" - Geledah");
        Dialog_Show(playerid, GeledahInvFac, DIALOG_STYLE_TABLIST_HEADERS, str, inv, "Select", "Close");
        return 1;
    }
    ErrorMsg(playerid, "There are no one item in your inventory.");
    return 1;
}

Dialog:ListGeledahFac(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        new otherid = GetPVarInt(playerid, "FacionPanelList");
        switch(listitem)
        {
            case 0: //SENJATA
            {
                ResetWeapons(otherid);
            }
            case 1: //ITEM
            {
                FriskInventory(otherid, playerid);
                AccountData[playerid][pFrisk] = true;
            }
        }
    }
    return 1;
}

Dialog:CEK_INVOICE_ID(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;
    new count = 0;

    new Float:x,
        Float:y,
        Float:z;
    
    GetPlayerPos(playerid, x, y, z);

    foreach(new i : Player)
    {
        if(AccountData[i][IsLoggedIn] && i != playerid && IsPlayerInRangeOfPoint(i, 2.0, x, y, z) && count++ == listitem)
        {
            if (!IsPlayerNearPlayer(playerid, i, 6.0)) return ErrorMsg(playerid, "You are not near that player.");
            if (i == INVALID_PLAYER_ID) return ErrorMsg(playerid, "Invalid player ID.");
            ShowPlayerInvoice(playerid, i);
        }
    }
    return 1;
}

Dialog:TREATMENT_ID(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;
    new count = 0;

    new Float:x,
        Float:y,
        Float:z;
    
    GetPlayerPos(playerid, x, y, z);

    foreach(new i : Player)
    {
        if(AccountData[i][IsLoggedIn] && i != playerid && IsPlayerInRangeOfPoint(i, 2.0, x, y, z) && count++ == listitem)
        {
            if (!IsPlayerNearPlayer(playerid, i, 6.0)) return ErrorMsg(playerid, "You are not near that player.");
            if (i == INVALID_PLAYER_ID) return ErrorMsg(playerid, "Invalid player ID.");
 
            DisplayTreatment(playerid, i);
        }
    }
    return 1;
}

CMD:panelfamily(playerid, params[]) {
    if (pData[playerid][pFamily] > -1) {
        new str[555], count = 0, header[128];

        strcat(header, "-\tKantong ID\n");
        foreach(new i : Player) if (IsPlayerConnected(i) && NearPlayer(playerid, i, 5) && i != playerid) {
            format(str, sizeof(str), "Kantong\t%d\n", i);
            strcat(header, str);
            SetPlayerListitemValue(playerid, count++, i);
        }
        if (count) {
            Dialog_Show(playerid, ListPanelBadside, DIALOG_STYLE_TABLIST_HEADERS, ""SERVER_NAME" - Family Panel", header, "Pilih", "Tutup");
        } else {
            Dialog_Show(playerid, ShowOnly, DIALOG_STYLE_MSGBOX, ""SERVER_NAME" - Family Panel", "Tidak ada orang disekitar kamu", "", "Keluar");
        }
    }

    return 1;
}

Dialog:ListPanelBadside(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        if(pData[playerid][pFamily] > -1)
        {
            new string[288], otherid = GetPlayerListitemValue(playerid, listitem);

            format(string, sizeof(string), "Geledah\nIkat\nBuka Ikat\nSeret\nMasukan Mobil\nKeluarkan Paksa");
            Dialog_Show(playerid, PanelBadside, DIALOG_STYLE_LIST, ""SERVER_NAME" - Family Panel", string, "Pilih", "Batal");
            SetPVarInt(playerid, "BadsidePanelList", otherid);
        }
    }
    return 1;
}

Dialog:PanelBadside(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        if(pData[playerid][pFamily] > -1)
        {
            switch(listitem)
            {
                case 0: //Geledah
                {
                    Dialog_Show(playerid, ListGeledahFam, DIALOG_STYLE_LIST, ""SERVER_NAME" - Geledah", "Geledah Inventory", "Select", "Batal");
                }
                case 1: //Borgol
                {
                    new otherid = GetPVarInt(playerid, "BadsidePanelList");

                    pData[otherid][pCuffed] = 1;
                    InfoMsg(otherid, sprintf("You've been cuffed by ~r~%s", ReturnName(playerid)));
                    SendActionMessage(playerid, sprintf("Tightens a pair of handcuffs on %s's wrists.", ReturnName(otherid)));
                    SetPlayerSpecialAction(otherid, SPECIAL_ACTION_CUFFED);
                    TogglePlayerControllable(otherid, 0);
                }
                case 2: //Buka Borgol
                {
                    new otherid = GetPVarInt(playerid, "BadsidePanelList");

                    pData[otherid][pCuffed] = 0;
                    InfoMsg(otherid, sprintf("You've been uncuffed by ~g~%s", ReturnName(playerid)));
                    SendActionMessage(playerid, sprintf("Taken outs handcuffs from %s's wrists.",ReturnName(otherid)));
                    SetPlayerSpecialAction(otherid, SPECIAL_ACTION_NONE);
                    TogglePlayerControllable(otherid, 1);
                }
                case 3: //Seret
                {
                    new otherid = GetPVarInt(playerid, "BadsidePanelList");
                    if(pData[otherid][pDragged] == 0)
                    {
                        pData[otherid][pDragged] = 1;
                        pData[otherid][pDraggedBy] = playerid;

                        pData[otherid][pDragTimer] = SetTimerEx("DragUpdate", 1000, true, "ii", playerid, otherid);
                    }
                    else if(pData[otherid][pDragged] == 1)
                    {
                        DeletePVar(playerid, "DragBy");
                        DeletePVar(otherid, "DragBy");
                        pData[otherid][pDragged] = 0;
                        pData[otherid][pDraggedBy] = INVALID_PLAYER_ID;
                        TogglePlayerControllable(otherid, 1);

                        KillTimer(pData[otherid][pDragTimer]);
                    }
                }
                case 4: //Masukkan Mobil
                {
                    new vehicleid = GetNearestVehicleToPlayer(playerid, 3.0, false), otherid = GetPVarInt(playerid, "BadsidePanelList");

                    if(vehicleid == INVALID_VEHICLE_ID) return ErrorMsg(playerid, "Anda tidak berada di dekat kendaraan apa pun");
                    if(!pData[otherid][pCuffed]) return ErrorMsg(playerid, "Pemain tidak diborgol saat ini.");
                    if(GetVehicleMaxSeats(vehicleid) < 2) return ErrorMsg(playerid, "Anda tidak dapat memasukan pemain itu di dalam kendaraan ini");
                    if(!IsPlayerInVehicle(otherid, vehicleid))
                    {
                        new seatid = GetAvailableSeat(vehicleid, 2);

                        if(seatid == -1) return ErrorMsg(playerid, "Tidak ada lagi kursi yang tersisa.");

                        new string[64];

                        format(string, sizeof(string), "You've been ~r~detained~w~ by %s.", ReturnName(playerid));
                        TogglePlayerControllable(otherid, 0);
                        
                        PutPlayerInVehicle(otherid, vehicleid, seatid);

                        SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s opens the door and places %s into the vehicle.", ReturnName(playerid), ReturnName(otherid));
                        InfoTD_MSG(otherid, 3500, string);
                    }
                }
                case 5: //Keluarkan Paksa
                {
                    new vehicleid = GetNearestVehicleToPlayer(playerid, 3.0, false), otherid = GetPVarInt(playerid, "BadsidePanelList");

                    if(vehicleid == INVALID_VEHICLE_ID) return ErrorMsg(playerid, "Anda tidak berada di dekat kendaraan apa pun.");
                    if(IsPlayerInVehicle(otherid, vehicleid))
                    {
                        TogglePlayerControllable(otherid, 0);
                        pData[otherid][pCuffed] = 1;
                        SetPlayerSpecialAction(otherid, SPECIAL_ACTION_CUFFED);

                        RemoveFromVehicle(otherid);
                        SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s opens the door and pulls %s out the vehicle.", ReturnName(playerid), ReturnName(otherid));
                    }
                }
            }
        }
    }
    return 1;
}

Dialog:ListGeledahFam(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        new otherid = GetPVarInt(playerid, "BadsidePanelList");
        switch(listitem)
        {
            case 0: //ITEM
            {
                FriskInventory(otherid, playerid);
                AccountData[playerid][pFrisk] = true;
            }
        }
    }
    return 1;
}