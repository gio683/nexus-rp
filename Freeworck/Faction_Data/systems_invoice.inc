Function:OnInvoiceCreated(playerid, invoiceid)
{
    if (invoiceid == -1)
        return 0;

    InvoiceData[playerid][invoiceid][invoiceID] = cache_insert_id();
    printf("[INVOICE] Invoce %d created", InvoiceData[playerid][invoiceid][invoiceID]);
    return 1;
}

Invoice_Add(playerid, suspectid, price, reason[], factionid)
{
    new string[500];
    for (new i = 0; i != MAX_PLAYER_INVOICES; i ++) if (!InvoiceData[suspectid][i][invoiceExists])
    {
        InvoiceData[suspectid][i][invoiceExists] = true;
        InvoiceData[suspectid][i][invoiceBy] = AccountData[playerid][pID];
        InvoiceData[suspectid][i][invoiceFee] = price;
        InvoiceData[suspectid][i][invoiceFaction] = factionid;

        format(InvoiceData[suspectid][i][invoiceDate], 36, ReturnDate());
        format(InvoiceData[suspectid][i][invoiceReason], 64, reason);

        format(string, sizeof(string), "INSERT INTO `invoices` (`ID`, `invoiceBy`, `invoiceFee`, `invoiceDate`, `invoiceReason`, `invoiceFaction`) VALUES('%d', '%d', '%d', '%s', '%s', '%d')", AccountData[suspectid][pID], AccountData[playerid][pID], price, InvoiceData[suspectid][i][invoiceDate], reason, factionid);
        mysql_tquery(g_SQL, string, "OnInvoiceCreated", "dd", suspectid, i);
        return i;
    }
    return -1;
}

Invoice_Remove(playerid, invoiceid)
{
    if (invoiceid != -1 && InvoiceData[playerid][invoiceid][invoiceExists])
    {
        new
            string[234];

        format(string, sizeof(string), "DELETE FROM `invoices` WHERE `ID` = '%d' AND `invoiceID` = '%d'", AccountData[playerid][pID], InvoiceData[playerid][invoiceid][invoiceID]);
        mysql_tquery(g_SQL, string);

        InvoiceData[playerid][invoiceid][invoiceExists] = false;
        InvoiceData[playerid][invoiceid][invoiceID] = 0;
        InvoiceData[playerid][invoiceid][invoiceFee] = 0;
    }
    return 1;
}

Function:LoadPlayerInvoice(playerid)
{
    // printf("Loaded Player Invoice for %s", ReturnName(playerid));
    new count = cache_num_rows();
    if(count > 0)
    {
        for(new i = 0; i < count; i++)
        {
            InvoiceData[playerid][i][invoiceExists] = true;
            cache_get_value_name(i, "invoiceReason", InvoiceData[playerid][i][invoiceReason]);
            cache_get_value_name(i, "invoiceDate", InvoiceData[playerid][i][invoiceDate]);
            cache_get_value_name_int(i, "invoiceBy", InvoiceData[playerid][i][invoiceBy]);
            cache_get_value_name_int(i, "invoiceID", InvoiceData[playerid][i][invoiceID]);
            cache_get_value_name_int(i, "invoiceFee", InvoiceData[playerid][i][invoiceFee]);
            cache_get_value_name_int(i, "invoiceFaction", InvoiceData[playerid][i][invoiceFaction]);
        }
    }
    return 1;
}

stock PayInvoice(id, amount)
{
    foreach(new i : Player)
    {
        if(AccountData[i][pID] == id && IsPlayerConnected(i))
        {
            InfoMsg(i, "Seseorang membayar invoice ke kamu");
            AccountData[i][pBankMoney] += amount;
            return 1;
        }
    }
    new query[400];
    mysql_format(g_SQL, query, sizeof(query), "SELECT reg_id, bmoney FROM players WHERE reg_id='%e'", id);
    mysql_tquery(g_SQL, query, "UpdateOfflineBank", "isi", amount);
    return 1;
}

Function:UpdateOfflineBank(amount)
{
    new Player, Bank;
    cache_get_value_name_int(0, "reg_id", Player);
    cache_get_value_name_int(0, "bmoney", Bank);

    MySQLUpdateInt(Player, "bmoney", Bank + amount, "players");
}


Dialog:INVOICE_ID(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;
    new count = 0;

    new Float:x,
        Float:y,
        Float:z;
    
    GetPlayerPos(playerid, x, y, z);

    foreach(new i : Player)
    {
        if(AccountData[i][IsLoggedIn] && IsPlayerInRangeOfPoint(i, 2.0, x, y, z) && i != playerid && count++== listitem)
        {
            if (!IsPlayerNearPlayer(playerid, i, 6.0)) return ErrorMsg(playerid, "You are not near that player.");
            if (i == INVALID_PLAYER_ID) return ErrorMsg(playerid, "Invalid player ID.");
            SetPVarInt(playerid, "invoiceTarget", i);
            Dialog_Show(playerid, INVOICE_REASON, DIALOG_STYLE_INPUT, ""LIGHTBLUE"Nexus"WHITE" - Invoices (Reason)", "Enter the reason you are giving the invoice to the target: ", "Pilih", "Batal");
        }
    }
    return 1;
}

Dialog:INVOICE_REASON(playerid, response, listitem, inputtext[])
{
    if(!response) return DeletePVar(playerid, "invoiceTarget");
    new userid = GetPVarInt(playerid, "invoiceTarget");

    if (userid == INVALID_PLAYER_ID || !IsPlayerNearPlayer(playerid, userid, 5.0))
        return ErrorMsg(playerid, "That player is disconnected or not near you.");

    SetPVarString(playerid, "invoiceReason", inputtext);

    Dialog_Show(playerid, INVOICE_MONEY, DIALOG_STYLE_INPUT, ""LIGHTBLUE"Nexus"WHITE" - Invoices (Pay)", "Enter the nominal invoice you want to give to the target: ", "Pilih", "Batal");
    return 1;
}

Dialog:INVOICE_MONEY(playerid, response, listitem, inputtext[])
{
    if(!response) DeletePVar(playerid, "invoiceTarget"), DeletePVar(playerid, "invoiceReason");
    new userid = GetPVarInt(playerid, "invoiceTarget");
    new reason[300];
    new price = strval(inputtext);

    GetPVarString(playerid, "invoiceReason", reason, sizeof(reason));

    if (userid == INVALID_PLAYER_ID || !IsPlayerNearPlayer(playerid, userid, 5.0))
        return ErrorMsg(playerid, "The player is disconnected or not near you.");
    
    if(isnull(inputtext)) return 1;

    new id = Invoice_Add(playerid, userid, price, reason, AccountData[playerid][pFaction]);

    if (id != -1)
    {
        InfoMsg(playerid, sprintf("You have written an invoice for %s (%s), reason: %s", ReturnName(userid), FormatNumber(price), reason));
        InfoMsg(userid, sprintf("%s has written an invoice for you %s, reason: %s", ReturnName(playerid), FormatNumber(price), reason));

    }
    else
    {
        ErrorMsg(playerid, sprintf("The player already has %d Invoices outstanding.", MAX_PLAYER_INVOICES));
    }
    DeletePVar(playerid, "invoiceTarget"), DeletePVar(playerid, "invoiceReason");
    return 1;
}

Dialog:DIALOG_INVOICE(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;
    if (!InvoiceData[playerid][listitem][invoiceExists])
        return ErrorMsg(playerid, "There is no invoice in the selected slot.");

    if (AccountData[playerid][pBankMoney] < InvoiceData[playerid][listitem][invoiceFee])
        return ErrorMsg(playerid, "Your balance at the bank is not enough to pay the invoice.");

    new Float:gaji_faction = InvoiceData[playerid][listitem][invoiceFee] - (0.2 * InvoiceData[playerid][listitem][invoiceFee]); // 20 %
    new Float:gaji_player = InvoiceData[playerid][listitem][invoiceFee] - (0.8 * InvoiceData[playerid][listitem][invoiceFee]); // 20 %

    AccountData[playerid][pBankMoney] -= InvoiceData[playerid][listitem][invoiceFee];
    MySQLUpdateInt(AccountData[playerid][pID], "bmoney", AccountData[playerid][pBankMoney], "players");
    Server_AddMoney(floatround(gaji_faction));
    PayInvoice(InvoiceData[playerid][listitem][invoiceBy], floatround(gaji_player));
    Invoice_Remove(playerid, listitem);
    InfoMsg(playerid, sprintf("You have paid the invoice of %s for \"%s\".", FormatNumber(InvoiceData[playerid][listitem][invoiceFee]), InvoiceData[playerid][listitem][invoiceReason]));
    return 1;
}

stock ShowPlayerInvoice(playerid, targetid)
{
    new query[512], list[2056], reason[64], fee, date[40];
    mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM invoices WHERE ID = '%d' ORDER BY invoiceID ASC", AccountData[targetid][pID]);
    mysql_query(g_SQL, query);
    new rows = cache_num_rows();
    if(rows)
    {
        format(list, sizeof(list), "Reason\tFee\tDate\n");
        for(new i; i < rows; ++i)
        {
            cache_get_value_name(i, "invoiceReason", reason);
            cache_get_value_name(i, "invoiceDate", date);
            cache_get_value_name_int(i, "invoiceFee", fee);
            
            format(list, sizeof(list), "%s%s\t%s\t%s\n", list, reason, FormatNumber(fee), date);
        }
        new title[48];
        format(title, sizeof(title), "%s Unpaid Invoices", ReturnName(targetid));
        ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, title, list, "Close", "");
    }
    else
    {
        ErrorMsg(playerid, "There is no active invoice on that person.");
    }
    return 1;
}