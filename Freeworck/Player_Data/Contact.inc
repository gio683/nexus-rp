new LastSMSNumber[MAX_PLAYERS];
new NewContactName[MAX_PLAYERS][30];
new EditContactID[MAX_PLAYERS];
new ContactsSMSNumber[MAX_PLAYERS];
new ViewingTextID[MAX_PLAYERS][20];
new PhoneFreq[MAX_PLAYERS];

GetNumberOwner(number)
{
	foreach (new i : Player) if (AccountData[i][pPhone] == number && Inventory_HasItem(i, "Phone 15 Max")) {
		return i;
	}
	return INVALID_PLAYER_ID;
}

stock IsNumberOnline(number)
{
	foreach(new i: Player)
	{
		if(AccountData[i][pPhone] == number)
		{
			return true;
		}
	}
	return false;
}

stock IsPlayerInAnim(playerid)
{
	new index = GetPlayerAnimationIndex(playerid);
	return ((index >= 1538 && index <= 1542) || index == 1544 || index == 1250);
}


stock CallPlayer(playerid, params[])
{
	return callcmd::gencallvoice(playerid, "");
}

stock txt(playerid, params[])
{
	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "Kamu belum login.");
	if(IsPlayerInAnim(playerid)) return ErrorMsg(playerid, "You may not use your mobile phone while in water.");
	if (AccountData[playerid][pUsePhone]) return ErrorMsg(playerid, "Ponsel Kamu harus dihidupkan terlebih dahulu.");
	if(AccountData[playerid][pPhoneCredit] < 2) return ErrorMsg(playerid, "Kamu membutuhkan pulsa $2 untuk mengirim pesan");
	new numberOrName[24], TextMsg[170], actualNumber;
	if(sscanf(params, "s[24]s[170]", numberOrName, TextMsg)) return ErrorMsg(playerid, "/sms [phone number OR contact name] [message]");

	if(IsNumeric(numberOrName)) actualNumber = strval(numberOrName);
	else
	{
		for(new i = 0; i < MAX_PHONECONTACTS; i++)
		{
			if(PhoneContacts[playerid][i][cID] > 0 && !isnull(PhoneContacts[playerid][i][ContactName]))
			{
				if(strcmp(numberOrName, PhoneContacts[playerid][i][ContactName], true) == 0)
				{
					actualNumber = PhoneContacts[playerid][i][ContactNumber];
					break;
				}
			}
		}

		if(actualNumber <= 0) return ErrorMsg(playerid, "That name was not found in your contact list.");
	}

	ProcessTextMessage(playerid, actualNumber, TextMsg);
	return true;
}
YCMD:txtback(playerid, params[], help)
{
	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "Kamu belum login.");
	if (AccountData[playerid][pUsePhone]) return ErrorMsg(playerid, "Ponsel Kamu harus dihidupkan terlebih dahulu.");
	if(LastSMSNumber[playerid] == 0) return ErrorMsg(playerid, "Nobody has sent you a message that you can quick-reply to.");
	if(IsPlayerInAnim(playerid)) return ErrorMsg(playerid, "You may not use your mobile phone while in water.");
	if(isnull(params)) return ErrorMsg(playerid, "Usage: /smsback [message] *Will send to the last person that sent you a message*");
	if(AccountData[playerid][pKuota] < 2) return ErrorMsg(playerid, "Kamu membutuhkan saldo $2 di bank untuk mengirim pesan");
	ProcessTextMessage(playerid, LastSMSNumber[playerid], params);
	return true;
}

Dialog:ContactsAdd1(playerid, response, listitem, inputtext[])
{
	if(response == 1)
	{
		if(isnull(inputtext) || strlen(inputtext) > 29) return Dialog_Show(playerid, ContactsAdd1, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - Tambahkan Kontak Baru", "Silakan masukkan NAMA kontak baru:", "Next", "Menu");
		format(NewContactName[playerid], 30, inputtext);
		Dialog_Show(playerid, ContactsAdd2, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - Tambahkan Kontak Baru", "Silakan masukkan NOMOR untuk kontak baru:", "Add", "Menu");
	}
	return true;
}
Dialog:ContactsAdd2(playerid, response, listitem, inputtext[])
{
	if(response == 1)
	{
		if(strval(inputtext) == 0 || !IsNumeric(inputtext) || strval(inputtext) < 0 || strlen(inputtext) > 8) return Dialog_Show(playerid, ContactsAdd2, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - Tambahkan Kontak Baru", "Silakan masukkan NOMOR untuk kontak baru:", "Add", "Menu");

		for(new i = 0; i < MAX_PHONECONTACTS; i++)
		{
			if(PhoneContacts[playerid][i][cID] == 0)
			{
				new query[400];

				PhoneContacts[playerid][i][ContactNumber] = strval(inputtext);
				format(PhoneContacts[playerid][i][ContactName], 30, NewContactName[playerid]);
				NewContactName[playerid][0] = EOS;

				mysql_format(g_SQL, query, sizeof(query), "INSERT INTO phonecontacts (PhoneNumber, ContactNumber, ContactName) VALUES (%i, %i, '%e')",
					AccountData[playerid][pPhone], PhoneContacts[playerid][i][ContactNumber], PhoneContacts[playerid][i][ContactName]);
				mysql_tquery(g_SQL, query, "InsetNewPhoneContact", "ii", playerid, i);
				break;
			}
		}
		return true;
	}
	return true;
}


Dialog:ContactsDelete(playerid, response, listitem, inputtext[])
{
	if(response == 1)
	{
		new query[350], count = 0;
		for(new i = 0; i < MAX_PHONECONTACTS; i++)
		{
			if(PhoneContacts[playerid][i][cID] != 0 && count++ == listitem)
			{

				mysql_format(g_SQL, query, sizeof(query), "DELETE FROM phonecontacts WHERE id = %i", PhoneContacts[playerid][i][cID]);
				mysql_tquery(g_SQL, query);

				PhoneContacts[playerid][i][ContactName][0] = EOS;
				PhoneContacts[playerid][i][ContactNumber] = 0;
				PhoneContacts[playerid][i][cID] = 0;
				break;
			}
		}
	}
	return true;
}
Dialog:ContactsEditMenu(playerid, response, listitem, inputtext[])
{
	if(response == 1)
	{
		new num[200], count = 0;
		for(new i = 0; i < MAX_PHONECONTACTS; i++)
		{
			if(PhoneContacts[playerid][i][cID] != 0 && count++ == listitem)
			{
				format(num, sizeof(num), "%i", PhoneContacts[playerid][i][ContactNumber]);
			}
		}
		for(new i = 0; i < MAX_PHONECONTACTS; i++)
		{
			if(strmatch(inputtext, PhoneContacts[playerid][i][ContactName]))
			{
				EditContactID[playerid] = i;
				Dialog_Show(playerid, ContactsEditName, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - Edit Contact", "Edit NAMA Kontak:", "Next", "Menu");
				return true;
			}
		}
	}
	return true;
}
Dialog:ContactsEditName(playerid, response, listitem, inputtext[])
{
	if(response == 1)
	{
		new query[340];
		if(isnull(inputtext)) return Dialog_Show(playerid, ContactsEditNumber, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - Edit Contact", "Edit NOMOR Kontak:", "Finish", "Menu");
		if(strlen(inputtext) > 29) return Dialog_Show(playerid, ContactsEditName, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - Edit Contact", "Edit NAMA Kontak:", "Next", "Menu");

		format(PhoneContacts[playerid][EditContactID[playerid]][ContactName], 30, inputtext);

		mysql_format(g_SQL, query, sizeof(query), "UPDATE phonecontacts SET ContactName = '%e' WHERE id = %i", inputtext, PhoneContacts[playerid][EditContactID[playerid]][cID]);
		mysql_tquery(g_SQL, query);

		Dialog_Show(playerid, ContactsEditNumber, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - Edit Contact", "Edit NOMOR Kontak:", "Finish", "Menu");
	}
	return true;
}
Dialog:ContactsEditNumber(playerid, response, listitem, inputtext[])
{
	if(response == 1)
	{
		new query[340];
		if(isnull(inputtext) || !IsNumeric(inputtext)) return 1;
		if(strlen(inputtext) > 7) return Dialog_Show(playerid, ContactsEditNumber, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - Edit Contact", "Edit NOMOR Kontak:", "Finish", "Menu");

		PhoneContacts[playerid][EditContactID[playerid]][ContactNumber] = strval(inputtext);

		mysql_format(g_SQL, query, sizeof(query), "UPDATE phonecontacts SET ContactNumber = %i WHERE id = %i", PhoneContacts[playerid][EditContactID[playerid]][ContactNumber], PhoneContacts[playerid][EditContactID[playerid]][cID]);
		mysql_tquery(g_SQL, query);

	}
	return true;
}
Dialog:ContactsView(playerid, response, listitem, inputtext[])
{
	if(response == 1)
	{
		new str[400], count = 0;
		for(new i = 0; i < MAX_PHONECONTACTS; i++)
		{
			if(PhoneContacts[playerid][i][cID] != 0 && count++ == listitem)
			{
				format(str, sizeof(str), "Call (%i)\nSMS (%i)\nShare Location (%i)", PhoneContacts[playerid][i][ContactNumber], PhoneContacts[playerid][i][ContactNumber], PhoneContacts[playerid][i][ContactNumber]);
				Dialog_Show(playerid, ContactsActions, DIALOG_STYLE_LIST, ""YELLOW""SERVER_NAME""WHITE" - Menu Kontak", str, "Select", "Menu");
				return 1;
			}
		}
	}
	return true;
}
Dialog:ContactsActions(playerid, response, listitem, inputtext[])
{
	if(response == 1)
	{
		new num = strval(inputtext[strfind(inputtext, " (") + 2]);

		if(listitem == 0) CallPlayer(playerid, va_return("%d", num));
		else if(listitem == 1)
		{
			Dialog_Show(playerid, ContactsSMS, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - SMS", "Pesan:", "Send", "Menu");
			ContactsSMSNumber[playerid] = num;
		}
		else if(listitem == 2)
		{
			new count = 0;
			foreach(new i : Player)
			{
				if(AccountData[i][pPhone] == num && Inventory_HasItem(i, "Phone 15 Max") && IsPlayerConnected(i))
				{
					count ++;
					if (i == playerid)
					return ErrorMsg(playerid, "Kamu tidak dapat berbagi lokasi dengan diri sendiri!");

					if (AccountData[i][pUsePhone])
						return ErrorMsg(playerid, "Ponsel penerima dimatikan.");

					AccountData[i][pLocOffer] = playerid;

					InfoMsg(playerid, "Successfully shared location to ~y~%s", ReturnName(i));
					new str[500];
					format(str, sizeof(str), ""WHITE"Name: %s\nPhone Number: %d\nDate: %s\n\nSeseorang telah membagikan lokasi kepada Kamu, tekan 'locate' untuk menKamui orang tersebut kedalam map", ReturnName(playerid), AccountData[playerid][pPhone], ReturnDate());
					Dialog_Show(i, ShareLocation, DIALOG_STYLE_MSGBOX, ""YELLOW""SERVER_NAME""WHITE" - SHARE LOCATION", str, "Locate", "Close");
					return 1;
				}
			}

			ErrorMsg(playerid, "Number is inactive");
		}
	}
	return true;
}

Dialog:ShareLocation(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	new Float:x, Float:y, Float:z;

	if(IsPlayerWorkInBus(AccountData[AccountData[playerid][pLocOffer]][pLocOffer]) > 0) return ErrorMsg(playerid, "No Signal");

	GetPlayerPos(AccountData[playerid][pLocOffer], x, y, z);

	SetPlayerWaypoint(playerid, "Share Location", x, y, z);
	InfoMsg(playerid, "Successfully tagged player into the map.");
	return 1;
}
Dialog:PhoneSMS1(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	else
	{
		if(!IsNumeric(inputtext) || isnull(inputtext)) return 1;
		SetPVarInt(playerid, "TempTextNumber", strval(inputtext));
		Dialog_Show(playerid, PhoneSMS2, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - SMS", "Pesan:", "Send", "Cancel");
		return true;
	}
}
Dialog:PhoneSMS2(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	else
	{
		new str[400];
		if(isnull(inputtext)) return 1 && DeletePVar(playerid, "TempTextNumber");

		format(str, sizeof(str), "%i %s", GetPVarInt(playerid, "TempTextNumber"), inputtext);
		txt(playerid, str);
		DeletePVar(playerid, "TempTextNumber");
		return true;
	}
}
Dialog:ContactsSMS(playerid, response, listitem, inputtext[])
{
	if(response == 1)
	{
		if(strlen(inputtext) < 1) return Dialog_Show(playerid, ContactsSMS, DIALOG_STYLE_MSGBOX, ""YELLOW""SERVER_NAME""WHITE" - SMS", "Pesan:", "Send", "Menu");

		new sms_params[128];
		format(sms_params, sizeof(sms_params), "%i %s", ContactsSMSNumber[playerid], inputtext);
		txt(playerid, sms_params);
		ContactsSMSNumber[playerid] = 0;
	}
	return true;
}
Dialog:SMSList(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;

	new query[500];

	if(strcmp("New Message", inputtext, true) == 0)
	{
		Dialog_Show(playerid, PhoneSMS1, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - SMS a number", "Silakan masukkan nomor yang ingin Anda kirim pesan di bawah ini.", "Call", "Cancel");
	}
	else
	{

		if(IsNumeric(inputtext))
		{
			mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM sms WHERE TextTo = %i AND TextFrom = %i OR TextTo = %i AND TextFrom = %i ORDER BY id DESC LIMIT 10",
				strval(inputtext), AccountData[playerid][pPhone], AccountData[playerid][pPhone], strval(inputtext));
			mysql_tquery(g_SQL, query, "ShowPreviousTexts", "i", playerid);

			SetPVarInt(playerid, "SMSViewingNumber", strval(inputtext));
		}
		else
		{
			for(new c = 0; c < GetMaxContactLimitForPlayer(); c++)
			{
				if(PhoneContacts[playerid][c][cID] != 0 && strmatch(inputtext, PhoneContacts[playerid][c][ContactName]))
				{
					mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM sms WHERE TextTo = %i AND TextFrom = %i OR TextTo = %i AND TextFrom = %i ORDER BY id DESC LIMIT 10", PhoneContacts[playerid][c][ContactNumber], AccountData[playerid][pPhone], AccountData[playerid][pPhone], PhoneContacts[playerid][c][ContactNumber]);
					mysql_tquery(g_SQL, query, "ShowPreviousTexts", "i", playerid);

					SetPVarInt(playerid, "SMSViewingNumber", PhoneContacts[playerid][c][ContactNumber]);
					break;
				}
			}
		}
	}
	return true;
}
Dialog:SMSDetails(playerid, response, listitem, inputtext[])
{
	new query[500];

	if(!response)
	{
		mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM sms WHERE TextTo = %i OR TextFrom = %i GROUP BY TextTo ORDER BY id ASC LIMIT 20 OFFSET 0", AccountData[playerid][pPhone], AccountData[playerid][pPhone]);
		mysql_tquery(g_SQL, query, "ShowSMSList", "i", playerid);

		MemberListIndex[playerid] = 0;
		return true;
	}
	if(strcmp(inputtext, "< Previous Page", true) == 0)
	{
		MemberListIndex[playerid] --;
		mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM sms WHERE TextTo = %i AND TextFrom = %i OR TextTo = %i AND TextFrom = %i ORDER BY id DESC LIMIT 10 OFFSET %i",
			GetPVarInt(playerid, "SMSViewingNumber"), AccountData[playerid][pPhone], AccountData[playerid][pPhone], GetPVarInt(playerid, "SMSViewingNumber"), MemberListIndex[playerid] * 10);
		mysql_tquery(g_SQL, query, "ShowPreviousTexts", "i", playerid);
		return true;
	}
	if(strcmp(inputtext, "> Next Page", true) == 0)
	{
		MemberListIndex[playerid] ++;
		mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM sms WHERE TextTo = %i AND TextFrom = %i OR TextTo = %i AND TextFrom = %i ORDER BY id DESC LIMIT 10 OFFSET %i",
			GetPVarInt(playerid, "SMSViewingNumber"), AccountData[playerid][pPhone], AccountData[playerid][pPhone], GetPVarInt(playerid, "SMSViewingNumber"), MemberListIndex[playerid] * 10);
		mysql_tquery(g_SQL, query, "ShowPreviousTexts", "i", playerid);
		return true;
	}
	if(MemberListIndex[playerid] == 0) SetPVarInt(playerid, "TextViewID", ViewingTextID[playerid][listitem]);
	else SetPVarInt(playerid, "TextViewID", ViewingTextID[playerid][listitem - 1]);

	mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM sms WHERE id = %i", GetPVarInt(playerid, "TextViewID"));
	mysql_tquery(g_SQL, query, "ShowSMSDetails", "i", playerid);
	return true;
}
Dialog:SMSActions(playerid, response, listitem, inputtext[])
{
	new query[500], str[400];
	if(!response)
	{
		mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM sms WHERE TextTo = %i AND TextFrom = %i OR TextTo = %i AND TextFrom = %i ORDER BY id DESC LIMIT 10 OFFSET %i",
			GetPVarInt(playerid, "SMSViewingNumber"), AccountData[playerid][pPhone], AccountData[playerid][pPhone], GetPVarInt(playerid, "SMSViewingNumber"), MemberListIndex[playerid] * 10);
		mysql_tquery(g_SQL, query, "ShowPreviousTexts", "i", playerid);
		return true;
	}

	str[0] = EOS;
	if(AccountData[playerid][pPhone] != GetPVarInt(playerid, "SMSViewingNumber")) strcat(str, "Reply\n");
	strcat(str, "Delete Text\nDelete All Texts From This Number");

	Dialog_Show(playerid, SMSFinalAction, DIALOG_STYLE_LIST, ""YELLOW""SERVER_NAME""WHITE" - Select An Action", str, "Select", "Cancel");
	return true;
}
Dialog:SMSFinalAction(playerid, response, listitem, inputtext[])
{
	new query[500];
	if(!response)
	{
		mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM sms WHERE id = %i", GetPVarInt(playerid, "TextViewID"));
		mysql_tquery(g_SQL, query, "ShowSMSDetails", "i", playerid);
		return true;
	}
	if(strcmp(inputtext, "Reply", true) == 0)
	{
		ContactsSMSNumber[playerid] = GetPVarInt(playerid, "SMSViewingNumber");
		Dialog_Show(playerid, ContactsSMS, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - SMS", "Pesan:", "Send", "Menu");
		return true;
	}
	else if(strcmp(inputtext, "Delete Text", true) == 0)
	{
		mysql_format(g_SQL, query, sizeof(query), "DELETE FROM sms WHERE id = %i", GetPVarInt(playerid, "TextViewID"));
		mysql_tquery(g_SQL, query);

		DeletePVar(playerid, "TextViewID");

		mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM sms WHERE TextTo = %i AND TextFrom = %i OR TextTo = %i AND TextFrom = %i ORDER BY id DESC LIMIT 10 OFFSET %i",
			GetPVarInt(playerid, "SMSViewingNumber"), AccountData[playerid][pPhone], AccountData[playerid][pPhone], GetPVarInt(playerid, "SMSViewingNumber"), MemberListIndex[playerid] * 10);
		mysql_tquery(g_SQL, query, "ShowPreviousTexts", "i", playerid);
		return true;
	}
	else if(strcmp(inputtext, "Delete All Texts From This Number", true) == 0)
	{
		Dialog_Show(playerid, SMSActionDeleteAll, DIALOG_STYLE_MSGBOX, ""YELLOW""SERVER_NAME""WHITE" - Are You Sure?", "Click 'Yes' if you're sure you want to delete all texts from this number\n{FF0000}THIS CANNOT BE UNDONE."WHITE"", "Yes", "Cancel");
		return true;
	}
	return true;
}
Dialog:SMSActionDeleteAll(playerid, response, listitem, inputtext[])
{
	new query[500], str[400];
	if(!response)
	{
		str[0] = EOS;
		if(AccountData[playerid][pPhone] != GetPVarInt(playerid, "SMSViewingNumber")) strcat(str, "Reply\n");
		strcat(str, "Delete Text\nDelete All Texts From This Number");

		Dialog_Show(playerid, SMSFinalAction, DIALOG_STYLE_LIST, ""YELLOW""SERVER_NAME""WHITE" - Select An Action", str, "Select", "Cancel");
	}
	mysql_format(g_SQL, query, sizeof(query), "DELETE FROM sms WHERE TextTo = %i AND TextFrom = %i OR TextTo = %i AND TextFrom = %i",
		GetPVarInt(playerid, "SMSViewingNumber"), AccountData[playerid][pPhone], AccountData[playerid][pPhone], GetPVarInt(playerid, "SMSViewingNumber"));
	mysql_tquery(g_SQL, query);
	return true;
}

stock ProcessTextMessage(playerid, number, message[])
{
	if(number < 1 || number > 9999999) return ErrorMsg(playerid, "Invalid network number.");

	foreach(new i: Player)
	{
		if(AccountData[i][pPhone] == number && !AccountData[i][pUsePhone])
		{

			new j, forstring[30], tostring[30];
			format(forstring, sizeof(forstring), "%i", number);
			format(tostring, sizeof(tostring), "%i", AccountData[playerid][pPhone]);
			for(j = 0; j < MAX_PHONECONTACTS; j++)
			{
				if(PhoneContacts[playerid][j][ContactNumber] == number)
				{
					format(forstring, sizeof(forstring), PhoneContacts[playerid][j][ContactName]);
					break;
				}
			}
			for(j = 0; j < MAX_PHONECONTACTS; j++)
			{
				if(PhoneContacts[i][j][ContactNumber] == AccountData[playerid][pPhone])
				{
					format(tostring, sizeof(tostring), PhoneContacts[i][j][ContactName]);
					break;
				}
			}
			AccountData[playerid][pPhoneCredit] -= 2;
			SendCustomMessage(playerid, "Info", "The message was successfully sent to the destination.");
			SendClientMessageEx(i, COLOR_ARWIN, "Pesan dari %s", tostring, message);

			LastSMSNumber[i] = AccountData[playerid][pPhone];

			new StNdRdTh[4], Year, Month, Day, str[400], query[400];
			getdate(Year, Month, Day);
			StNdRdTh = "th";
			if(Day == 1||Day == 21||Day == 31) StNdRdTh = "st";
			else if(Day == 2||Day == 22) StNdRdTh = "nd";
			else if(Day == 3||Day == 23) StNdRdTh = "rd";

			format(str, sizeof(str), "%s on the %i%s of %s %i", GetTimeStringAndSec(), Day, StNdRdTh, GetMonthName(Month), Year);
			mysql_format(g_SQL, query, sizeof(query), "INSERT INTO sms (TextTo, TextFrom, TextMessage, TextTime) VALUES (%i, %i, '%e', '%e')", number, AccountData[playerid][pPhone], message, str);
			mysql_tquery(g_SQL, query);
			return true;
		}
	}

	ErrorMsg(playerid, "\"Your message could not be delivered, please try again later.\"");
	return true;
}

Function:LoadPlayerContacts(playerid)
{
	if(!cache_num_rows()) return true;

	for(new i = 0, x = cache_num_rows(); i < x; i++)
	{
		cache_get_value_name_int(i, "id", PhoneContacts[playerid][i][cID]);
		cache_get_value_name_int(i, "ContactNumber", PhoneContacts[playerid][i][ContactNumber]);
		cache_get_value_name(i, "ContactName", PhoneContacts[playerid][i][ContactName]);
	}
	return true;
}
Function:InsetNewPhoneContact(playerid, slot)
{
	PhoneContacts[playerid][slot][cID] = cache_insert_id();
	return true;
}

Function:ShowPreviousTexts(playerid)
{
	if(!cache_num_rows()) return ErrorMsg(playerid, "No previous texts found.");

	new str[70], lstr[500];
	str[0] = EOS;
	if(MemberListIndex[playerid] > 0) strcat(lstr, "{FFD700}< Previous Page\n");
	new number, textmessage[200];
	for(new i = 0, x = cache_num_rows(); i < x; i++)
	{
		cache_get_value_name_int(i, "id", ViewingTextID[playerid][i]);
		cache_get_value_name_int(i, "TextFrom", number);
		cache_get_value_name(i, "TextMessage", textmessage);

		if(strlen(textmessage) > 50)
		{
			strdel(textmessage, 51, sizeof(textmessage));
			strins(textmessage, "...", 51);
		}

		if(number == AccountData[playerid][pPhone]) format(str, sizeof(str), "[PENGIRIM] %s\n", textmessage);
		else format(str, sizeof(str), "[MENERIMA] %s\n", textmessage);
		strcat(lstr, str);
	}
	if(cache_num_rows() >= 10) strcat(lstr, "\n{FFD700}> Next Page");
	Dialog_Show(playerid, SMSDetails, DIALOG_STYLE_TABLIST, ""YELLOW""SERVER_NAME""WHITE" - Log Pesan", lstr, "Lihat", "Keluar");
	return true;
}
Function:ShowSMSDetails(playerid)
{
	if(!cache_num_rows()) return ErrorMsg(playerid, "A strange error has occurred. Please post a bug report with this error: SMSD1");

	new texttime[64], textfrom[30], number, textby, textmessage[200];
	cache_get_value_name_int(0, "TextFrom", number);
	cache_get_value_name(0, "TextTime", texttime);
	cache_get_value_name(0, "TextMessage", textmessage);
	cache_get_value_name_int(0, "TextTo", textby);

	if(strlen(textmessage) > 100) strins(textmessage, "\n", 101, sizeof(textmessage));

	new str[70], lstr[500];

	if(number != AccountData[playerid][pPhone])
	{
		format(textfrom, 30, "%i", number);
		for(new j = 0; j < MAX_PHONECONTACTS; j++)
		{
			if(PhoneContacts[playerid][j][ContactNumber] == number)
			{
				format(textfrom, sizeof(textfrom), PhoneContacts[playerid][j][ContactName]);
				break;
			}
		}
		format(lstr, sizeof(lstr), "Text From %s", textfrom);
	}
	else
	{
		format(textfrom, 30, "%i", textby);
		for(new j = 0; j < MAX_PHONECONTACTS; j++)
		{
			if(PhoneContacts[playerid][j][ContactNumber] == textby)
			{
				format(textfrom, sizeof(textfrom), PhoneContacts[playerid][j][ContactName]);
				break;
			}
		}
		format(lstr, sizeof(lstr), "Text To %s", textfrom);
	}

	format(str, sizeof(str), "%s\n\n%s", textmessage, texttime);
	Dialog_Show(playerid, SMSActions, DIALOG_STYLE_MSGBOX, lstr, str, "Select", "Cancel");
	return true;
}
Function:ShowSMSList(playerid)
{
	if(!cache_num_rows()) return ErrorMsg(playerid, "No text messages found.");

	new str[70], lstr[500];

	str[0] = EOS;
	new textby, textfrom[30], numbersfound[MAX_PHONECONTACTS];
	for(new i = 0, x = cache_num_rows(); i < x; i++)
	{
		new bool:skip = false;
		cache_get_value_name_int(i, "TextFrom", textby);
		if(textby == AccountData[playerid][pPhone])  cache_get_value_name_int(i, "TextTo", textby);

		valstr(textfrom, textby);
		numbersfound[i] = textby;
		for(new k = 0; k < MAX_PHONECONTACTS; k++)
		{
			if(k == i) continue;

			if(numbersfound[k] == textby) skip = true;
		}

		if(skip) continue;

		for(new j = 0; j < MAX_PHONECONTACTS; j++)
		{
			if(PhoneContacts[playerid][j][ContactNumber] == textby)
			{
				format(textfrom, 30, PhoneContacts[playerid][j][ContactName]);
				break;
			}
		}
		format(str, sizeof(str), "%s\n", textfrom);
		strcat(lstr, str);
	}
	strcat(lstr, "New Message");
	Dialog_Show(playerid, SMSList, DIALOG_STYLE_LIST, ""YELLOW""SERVER_NAME""WHITE" - WhatsApp", lstr, "Pilih", "Batal");
	return true;
}

stock GetContactsCount(playerid)
{
	new count = 0;

	for(new i = 0; i < MAX_PHONECONTACTS; i++)
	{
		if(PhoneContacts[playerid][i][cID] != 0) count ++;
	}
	return count;
}
stock GetMaxContactLimitForPlayer()
{
	/*switch(IsDonator[playerid])
	{
		case 0: return 10;
		case 1: return 15;
		case 2: return 20;
		case 3: return 25;
		case 4: return MAX_PHONECONTACTS;
	}*/

	return MAX_PHONECONTACTS;
}