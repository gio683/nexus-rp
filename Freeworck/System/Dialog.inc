//----------------[ Dialog System ]--------------

//----------[ Dialog Login Register]----------
public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
	printf("[OnDialogResponse]: %s(%d) has used dialog id: %d Listitem: %d", pData[playerid][pName], playerid, dialogid, listitem);
	if(dialogid == DIALOG_LOGIN)
    {
        if(!response) return KickEx(playerid);

		new hashed_pass[65];
		SHA256_PassHash(inputtext, pData[playerid][pSalt], hashed_pass, 65);

		if (strcmp(hashed_pass, pData[playerid][pPassword]) == 0)
		{
			new query1[256];
			CheckPlayerChar(playerid);
			printf("[LOGIN] %s(%d) berhasil login dengan password(%s)", pData[playerid][pUCP], playerid, inputtext);

			mysql_format(g_SQL, query1, sizeof(query1), "INSERT INTO loglogin (username,reg_id,password,time) VALUES('%s','%d','%s',CURRENT_TIMESTAMP())", pData[playerid][pUCP], pData[playerid][pID], inputtext);
			mysql_tquery(g_SQL, query1);

		}
		else
		{
			pData[playerid][LoginAttempts]++;

			if (pData[playerid][LoginAttempts] >= 3)
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "UCP Login", "The password you entered is incorrect.\n\n{FFFF00}You have been kicked from the server!", "Keluar", "");
				KickEx(playerid);
			}
			else
			{
				new lstring[512];
				format(lstring, sizeof lstring, "Welcome back to the "SERVER_NAME" server\n{FFFFFF}This UCP has been registered!\nUCP Name: {2c3e50}%s\n{FFFF00}(Please Enter Your Password Below:)", pData[playerid][pUCP]);
				ShowPlayerDialog(playerid, DIALOG_LOGIN, DIALOG_STYLE_PASSWORD, "UCP Login", lstring, "Login", "Keluar");
				ErrorMsg(playerid, "The password you entered is incorrect!");
			}
		}
        return 1;
    }
	if(dialogid == DIALOG_REGISTER)
    {
		if (!response) return Kick(playerid);

		if (strlen(inputtext) <= 5) return ShowPlayerDialog(playerid, DIALOG_REGISTER, DIALOG_STYLE_PASSWORD, "Registration", "Your password must be longer than 5 characters!\nPlease enter your password in the field below:", "Register", "Abort");

		if(!IsValidPassword(inputtext))
		{
			Error(playerid, "Password can contain only A-Z, a-z, 0-9, _, [ ], ( )");
			ShowPlayerDialog(playerid, DIALOG_REGISTER, DIALOG_STYLE_PASSWORD, "Registration", "Your password must be valid characters!\nPlease enter your password in the field below:", "Register", "Abort");
			return 1;
		}

		for (new i = 0; i < 16; i++) pData[playerid][pSalt][i] = random(94) + 33;
		SHA256_PassHash(inputtext, pData[playerid][pSalt], pData[playerid][pPassword], 65);

		new query[842], PlayerIP[16];
		GetPlayerIp(playerid, PlayerIP, sizeof(PlayerIP));
		pData[playerid][pExtraChar] = 0;
		mysql_format(g_SQL, query, sizeof query, "UPDATE playerucp SET password = '%s', salt = '%e', extrac = '%d' WHERE ucp = '%e'", pData[playerid][pPassword], pData[playerid][pSalt], pData[playerid][pExtraChar], pData[playerid][pUCP]);
		mysql_tquery(g_SQL, query, "CheckPlayerChar", "i", playerid);
		return 1;
	}
	if(dialogid == DIALOG_VERIFYCODE)
	{
		if(response)
		{
			new str[200];
			if(isnull(inputtext))
			{
				format(str, sizeof(str), "UCP: {15D4ED}%s\n{ffffff}Please enter the PIN that has been sent by the BOT", pData[playerid][pUCP]);
				return ShowPlayerDialog(playerid, DIALOG_VERIFYCODE, DIALOG_STYLE_INPUT, "Verify Account", str, "Input", "Batal");
			}
			if(!IsNumeric(inputtext))
			{
				format(str, sizeof(str), "UCP: {15D4ED}%s\n{ffffff}Please enter the PIN that has been sent by BOT\n\n{FF0000}PIN only contains 6 digit numbers, not letters", pData[playerid][pUCP]);
				return ShowPlayerDialog(playerid, DIALOG_VERIFYCODE, DIALOG_STYLE_INPUT, "Verify Account", str, "Input", "Batal");
			}
			if(strval(inputtext) == pData[playerid][pVerifyCode])
			{
				new lstring[512];
				format(lstring, sizeof lstring, "{ffffff}Welcome to "SERVER_NAME"\n{ffffff}UCP: {15D4ED}%s\n{ffffff}Password: \nPlease create your new password!:", pData[playerid][pUCP]);
				ShowPlayerDialog(playerid, DIALOG_REGISTER, DIALOG_STYLE_PASSWORD, "Registration", lstring, "Register", "Quit");
				return 1;
			}

			format(str, sizeof(str), "UCP: {15D4ED}%s\n{ffffff}Please enter the PIN that has been sent by BOT\n\n{FF0000}Wrong PIN!", pData[playerid][pUCP]);
			return ShowPlayerDialog(playerid, DIALOG_VERIFYCODE, DIALOG_STYLE_INPUT, "Verify Account", str, "Input", "Batal");
		}
		else
		{
			Kick(playerid);
		}
	}
	if(dialogid == DIALOG_CHARLIST)
    {
		if(response)
		{
			if (PlayerChar[playerid][listitem][0] == EOS)
				return Register(playerid);
			pData[playerid][pChar] = listitem;
			SetPlayerName(playerid, PlayerChar[playerid][listitem]);
			new cQuery[256];
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "SELECT * FROM `players` WHERE `username` = '%s' LIMIT 1;", PlayerChar[playerid][pData[playerid][pChar]]);
			mysql_tquery(g_SQL, cQuery, "AssignPlayerData", "d", playerid);

		}
	}
	if(dialogid == DIALOG_MAKE_CHAR)
	{
	    if(response)
	    {
		    if(strlen(inputtext) < 1 || strlen(inputtext) > 24)
				return ShowPlayerDialog(playerid, DIALOG_MAKE_CHAR, DIALOG_STYLE_INPUT, "Create Character", "Insert your new Character Name\n\nExample: Lival_Johnson, Roy_Phillips, Elena_Ana, etc.", "Create", "Back");
			if(!IsValidRoleplayName(inputtext))
				return ShowPlayerDialog(playerid, DIALOG_MAKE_CHAR, DIALOG_STYLE_INPUT, "Create Character", "Insert your new Character Name\n\nExample: Lival_Johnson, Roy_Phillips, Elena_Ana, etc.", "Create", "Back");
			new characterQuery[178];
			mysql_format(g_SQL, characterQuery, sizeof(characterQuery), "SELECT * FROM `players` WHERE `username` = '%s'", inputtext);
			mysql_tquery(g_SQL, characterQuery, "CheckNamePlayer", "ds", playerid, inputtext);
		    format(pData[playerid][pUCP], 22, GetName(playerid));
		}
	}
	if(dialogid == DIALOG_AGE)
    {
		if(!response) return ShowPlayerDialog(playerid, DIALOG_AGE, DIALOG_STYLE_INPUT, "Date of birth", "Enter your date of birth (Day/Month/Year): 15/04/1998", "Pilih", "Batal");
		if(response)
		{
			new
				iDay,
				iMonth,
				iYear,
				day,
				month,
				year;

			getdate(year, month, day);

			static const
					arrMonthDays[] = {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

			if(sscanf(inputtext, "p</>ddd", iDay, iMonth, iYear)) {
				ShowPlayerDialog(playerid, DIALOG_AGE, DIALOG_STYLE_INPUT, "Date of Birth", "Error! Invalid Input\nEnter date of birth (Date/Month/Year): 04/15/1998", "Pilih", "Batal");
			}
			else if(iYear < 1900 || iYear > year) {
				ShowPlayerDialog(playerid, DIALOG_AGE, DIALOG_STYLE_INPUT, "Year of Birth", "Error! Invalid Input\nEnter date of birth (Date/Month/Year): 04/15/1998", "Pilih", "Batal");
			}
			else if(iMonth < 1 || iMonth > 12) {
				ShowPlayerDialog(playerid, DIALOG_AGE, DIALOG_STYLE_INPUT, "Birth Month", "Error! Invalid Input\nEnter date of birth (Date/Month/Year): 04/15/1998", "Pilih", "Batal");
			}
			else if(iDay < 1 || iDay > arrMonthDays[iMonth - 1]) {
				ShowPlayerDialog(playerid, DIALOG_AGE, DIALOG_STYLE_INPUT, "Date of Birth", "Error! Invalid Input\nEnter date of birth (Date/Month/Year): 04/15/1998", "Pilih", "Batal");
			}
			else
			{
				format(pData[playerid][pAge], 50, inputtext);
				new AtmInfo[560];
		    	format(AtmInfo,1000,"%s", inputtext);
		    	PlayerTextDrawSetString(playerid, RegisterPixel[playerid][32], AtmInfo);
		    }
		}
		else ShowPlayerDialog(playerid, DIALOG_AGE, DIALOG_STYLE_INPUT, "Date of Birth", "Enter date of birth (Date/Month/Year): 04/15/1998", "Pilih", "Batal");
		return 1;
	}
	if(dialogid == DIALOG_TINGGI)
    {
		if(!response) return ShowPlayerDialog(playerid, DIALOG_TINGGI, DIALOG_STYLE_INPUT, "Nexus - {ffffff}Height", "Error! Invalid\nEnter a minimum height of 110 cm and a maximum of 200 cm", "Oke", "Batal");
		if(response)
		{
			new tinggi;

			if(sscanf(inputtext, "p</>d", tinggi)) {
				ShowPlayerDialog(playerid, DIALOG_TINGGI, DIALOG_STYLE_INPUT, "Nexus - {ffffff}Tinggi Badan", "Height", "Error! Invalid\nEnter a minimum height of 110 cm and a maximum of 200 cm", "Oke", "Batal");
			}
			else if(tinggi < 110 || tinggi > 250) {
				ShowPlayerDialog(playerid, DIALOG_TINGGI, DIALOG_STYLE_INPUT, "Nexus - {ffffff}Tinggi Badan", "Height", "Error! Invalid\nEnter a minimum height of 110 cm and a maximum of 200 cm", "Oke", "Batal");
			}
			else
			{
				format(pData[playerid][pTinggi], 50, inputtext);
				new AtmInfo[560];
		    	format(AtmInfo,1000,"%s Cm", inputtext);
		    	PlayerTextDrawSetString(playerid, RegisterPixel[playerid][29], AtmInfo);
		    }
		}
		else ShowPlayerDialog(playerid, DIALOG_TINGGI, DIALOG_STYLE_INPUT,  "Nexus - {ffffff}Tinggi Badan", "Height", "Error! Invalid\nEnter a minimum height of 110 cm and a maximum of 200 cm", "Oke", "Batal");
		return 1;
	}
	if(dialogid == DIALOG_BERAT)
    {
		if(!response) return ShowPlayerDialog(playerid, DIALOG_TINGGI, DIALOG_STYLE_INPUT, "Nexus - {ffffff}Weight Loss", "Error! Invalid\nEnter a minimum body weight of 40 kg and a maximum of 150 kg", "Oke", "Batal");
		if(response)
		{
			new berat;

			if(sscanf(inputtext, "p</>d", berat)) {
				ShowPlayerDialog(playerid, DIALOG_TINGGI, DIALOG_STYLE_INPUT, "Nexus - {ffffff}Weight Loss", "Error! Invalid\nEnter a minimum body weight of 40 kg and a maximum of 150 kg", "Oke", "Batal");
			}
			else if(berat < 40 || berat > 150) {
				ShowPlayerDialog(playerid, DIALOG_TINGGI, DIALOG_STYLE_INPUT, "Nexus - {ffffff}Weight Loss", "Error! Invalid\nEnter a minimum body weight of 40 kg and a maximum of 150 kg", "Oke", "Batal");
			}
			else
			{
			    new AtmInfo[560];
		    	format(AtmInfo,1000,"%s Kg", inputtext);
		    	PlayerTextDrawSetString(playerid, RegisterPixel[playerid][30], AtmInfo);
				format(pData[playerid][pBerat], 50, inputtext);
			}
		}
		else ShowPlayerDialog(playerid, DIALOG_BERAT, DIALOG_STYLE_INPUT,  "Nexus - {ffffff}Weight Loss", "Error! Invalid\nEnter a minimum body weight of 40 kg and a maximum of 150 kg", "Oke", "Batal");
		return 1;
	}
	if(dialogid == DIALOG_ORIGIN)
	{
		if(!response) return ShowPlayerDialog(playerid, DIALOG_ORIGIN, DIALOG_STYLE_LIST, "Nexus  - {ffffff}Origin", "United States Of America\nSingapore\nIndonesia\nAfganistan\nAlbania\nPakistan\nPhillpines\nRussian\nQatar\nSpanish\nArgentina\nArabic\nAustralia\nBangladesh\nBrazil\nBulgaria\nCanada\nChina\nColombia\nCongo\nDenmark\nItalian\nGermany\nHongKong\nIndia\nIran\nIraq\nJamaica\nJapan\nKorea\nMexico", "Oke", "Batal");
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					pData[playerid][pAccent1] = 0;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);
				}
				case 1:
				{
					pData[playerid][pAccent1] = 1;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);
				}
				case 2:
				{
					pData[playerid][pAccent1] = 2;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);
				}
				case 3:
				{
					pData[playerid][pAccent1] = 3;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);
				}
				case 4:
				{
					pData[playerid][pAccent1] = 4;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);
				}
				case 5:
				{
					pData[playerid][pAccent1] = 5;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);
				}
				case 6:
				{
					pData[playerid][pAccent1] = 6;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);
				}
				case 7:
				{
					pData[playerid][pAccent1] = 7;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);
				}
				case 8:
				{
					pData[playerid][pAccent1] = 8;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);
				}
				case 9:
				{
					pData[playerid][pAccent1] = 9;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);
				}
				case 10:
				{
					pData[playerid][pAccent1] = 10;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);
				}
				case 11:
				{
					pData[playerid][pAccent1] = 11;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);

				}
				case 12:
				{
					pData[playerid][pAccent1] = 12;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);

				}
				case 13:
				{
					pData[playerid][pAccent1] = 13;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);

				}
				case 14:
				{
					pData[playerid][pAccent1] = 14;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);

				}
				case 15:
				{
					pData[playerid][pAccent1] = 15;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);

				}
				case 16:
				{
					pData[playerid][pAccent1] = 16;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);

				}
				case 17:
				{
					pData[playerid][pAccent1] = 17;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);

				}
				case 18:
				{
					pData[playerid][pAccent1] = 18;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);

				}
				case 19:
				{
					pData[playerid][pAccent1] = 19;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);

				}
				case 20:
				{
					pData[playerid][pAccent1] = 20;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);

				}
				case 21:
				{
					pData[playerid][pAccent1] = 21;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);

				}
				case 22:
				{
					pData[playerid][pAccent1] = 22;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);

				}
				case 23:
				{
					pData[playerid][pAccent1] = 23;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);

				}
				case 24:
				{
					pData[playerid][pAccent1] = 24;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);

				}
				case 25:
				{
					pData[playerid][pAccent1] = 25;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);

				}
				case 26:
				{
					pData[playerid][pAccent1] = 26;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);

				}
				case 27:
				{
					pData[playerid][pAccent1] = 27;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);

				}
				case 28:
				{
					pData[playerid][pAccent1] = 28;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);

				}
				case 29:
				{
					pData[playerid][pAccent1] = 29;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);

				}
				case 30:
				{
					pData[playerid][pAccent1] = 30;
					new AtmInfo[560];
					format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
					PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);

				}
			}
		}
	}
	if(dialogid == DIALOG_GENDER)
    {
		if(!response) return ShowPlayerDialog(playerid, DIALOG_GENDER, DIALOG_STYLE_LIST, "Gender", "1. Male\n2. Female", "Pilih", "Batal");
		if(response)
		{
			pData[playerid][pGender] = listitem + 1;
			switch (listitem)
			{
				case 0:
				{
					pData[playerid][pSkin] = 59;
					pData[playerid][pGender] = 1;
				}
				case 1:
				{
					pData[playerid][pSkin] = 41;
					pData[playerid][pGender] = 2;
				}
			}
			PlayerPlaySound(playerid, 1063, 0.0, 0.0, 0.0);
			Inventory_Add(playerid, "Backpack", 3026, 1);
			pilihanspawn(playerid);
			SetPlayerSkin(playerid,pData[playerid][pSkin]);
			// InfoMsg(playerid, "Please read this first to start roleplaying");
		}
		else ShowPlayerDialog(playerid, DIALOG_GENDER, DIALOG_STYLE_LIST, "Gender", "1. Male\n2. Female", "Pilih", "Batal");
		return 1;
	}
	if(dialogid == DIALOG_EMAIL)
	{
		if(response)
		{
			if(isnull(inputtext))
			{
				Error(playerid, "This field cannot be left empty!");
				callcmd::email(playerid);
				return 1;
			}
			if(!(2 < strlen(inputtext) < 40))
			{
				Error(playerid, "Please insert a valid email! Must be between 3-40 characters.");
				callcmd::email(playerid);
				return 1;
			}
			if(!IsValidPassword(inputtext))
			{
				Error(playerid, "Email can contain only A-Z, a-z, 0-9, _, [ ], ( )  and @");
				callcmd::email(playerid);
				return 1;
			}
			new query[512];
			mysql_format(g_SQL, query, sizeof(query), "UPDATE players SET email='%e' WHERE reg_id='%d'", inputtext, pData[playerid][pID]);
			mysql_tquery(g_SQL, query);
			Servers(playerid, "Your e-mail has been set to "YELLOW_E"%s!"WHITE_E"(relogin for /stats update)", inputtext);
			return 1;
		}
	}
	if(dialogid == DIALOG_PASSWORD)
	{
		if(response)
		{
			if(!(3 < strlen(inputtext) < 20))
			{
				Error(playerid, "Please insert a valid password! Must be between 4-20 characters.");
				callcmd::changepass(playerid);
				return 1;
			}
			if(!IsValidPassword(inputtext))
			{
				Error(playerid, "Password can contain only A-Z, a-z, 0-9, _, [ ], ( )");
				callcmd::changepass(playerid);
				return 1;
			}
			new query[512];
			for (new i = 0; i < 16; i++) pData[playerid][pSalt][i] = random(94) + 33;
			SHA256_PassHash(inputtext, pData[playerid][pSalt], pData[playerid][pPassword], 65);

			mysql_format(g_SQL, query, sizeof(query), "UPDATE playerucp SET password='%s', salt='%e' WHERE UCP='%s'", pData[playerid][pPassword], pData[playerid][pSalt], pData[playerid][pUCP]);
			mysql_tquery(g_SQL, query);
			Servers(playerid, "Your password has been updated to "YELLOW_E"'%s'", inputtext);
		}
	}
	if(dialogid == DIALOG_STATS)
	{
		if(response)
		{
			return callcmd::settings(playerid);
		}
	}
	// if(dialogid == DIALOG_SETTINGS)
	// {
	// 	if(response)
	// 	{
	// 		switch(listitem)
	// 		{
	// 			case 0:
	// 			{
	// 				return callcmd::email(playerid);
	// 			}
	// 			case 1:
	// 			{
	// 				return callcmd::changepass(playerid);
	// 			}
	// 			case 2:
	// 			{
	// 				ShowPlayerDialog(playerid, DIALOG_HBEMODE, DIALOG_STYLE_LIST, "HBE Mode", ""LG_E"Simple\n"LG_E"Modern\n"RED_E"Disable", "Set", "Close");
	// 			}
	// 			case 3:
	// 			{
	// 				return callcmd::togpm(playerid);
	// 			}
	// 			case 4:
	// 			{
	// 				return callcmd::toglog(playerid);
	// 			}
	// 			case 5:
	// 			{
	// 				return callcmd::togads(playerid);
	// 			}
	// 			case 6:
	// 			{
	// 				return callcmd::togwt(playerid);
	// 			}
	// 		}
	// 	}
	// }
	// if(dialogid == DIALOG_CHANGEAGE)
    // {
	// 	if(response)
	// 	{
	// 		new
	// 			iDay,
	// 			iMonth,
	// 			iYear,
	// 			day,
	// 			month,
	// 			year;

	// 		getdate(year, month, day);

	// 		static const
	// 				arrMonthDays[] = {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

	// 		if(sscanf(inputtext, "p</>ddd", iDay, iMonth, iYear)) {
	// 			ShowPlayerDialog(playerid, DIALOG_CHANGEAGE, DIALOG_STYLE_INPUT, "Tanggal Lahir", "Error! Invalid Input\nMasukan tanggal lahir (Tgl/Bulan/Tahun): 15/04/1998", "Pilih", "Batal");
	// 		}
	// 		else if(iYear < 1900 || iYear > year) {
	// 			ShowPlayerDialog(playerid, DIALOG_CHANGEAGE, DIALOG_STYLE_INPUT, "Tahun Lahir", "Error! Invalid Input\nMasukan tanggal lahir (Tgl/Bulan/Tahun): 15/04/1998", "Pilih", "Batal");
	// 		}
	// 		else if(iMonth < 1 || iMonth > 12) {
	// 			ShowPlayerDialog(playerid, DIALOG_CHANGEAGE, DIALOG_STYLE_INPUT, "Bulan Lahir", "Error! Invalid Input\nMasukan tanggal lahir (Tgl/Bulan/Tahun): 15/04/1998", "Pilih", "Batal");
	// 		}
	// 		else if(iDay < 1 || iDay > arrMonthDays[iMonth - 1]) {
	// 			ShowPlayerDialog(playerid, DIALOG_CHANGEAGE, DIALOG_STYLE_INPUT, "Tanggal Lahir", "Error! Invalid Input\nMasukan tanggal lahir (Tgl/Bulan/Tahun): 15/04/1998", "Pilih", "Batal");
	// 		}
	// 		else
	// 		{
	// 			format(pData[playerid][pAge], 50, inputtext);
	// 			Info(playerid, "New Age for your character is "YELLOW_E"%s.", pData[playerid][pAge]);
	// 			GiveMoney(playerid, -300);
	// 			Server_AddMoney(300);
	// 		}
	// 	}
	// 	return 1;
	// }
	if(dialogid == DIALOG_GOLDSHOP)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					if(pData[playerid][pGold] < 500) return Error(playerid, "Not enough gold!");
					ShowPlayerDialog(playerid, DIALOG_GOLDNAME, DIALOG_STYLE_INPUT, "Change Name", "Input new nickname:\nExample: Charles_Sanders\n", "Change", "Cancel");
				}
				case 1:
				{
					if(pData[playerid][pGold] < 1000) return Error(playerid, "Not enough gold!");
					pData[playerid][pGold] -= 1000;
					pData[playerid][pWarn] = 0;
					Info(playerid, "Warning have been reseted for 1000 gold. Total Warning: 0");
				}
				case 2:
				{
					if(pData[playerid][pGold] < 150) return Error(playerid, "Not enough gold!");
					pData[playerid][pGold] -= 150;
					pData[playerid][pVip] = 1;
					pData[playerid][pVipTime] = gettime() + (7 * 86400);
					Info(playerid, "You has bought VIP level 1 for 150 gold(7 days).");
				}
				case 3:
				{
					if(pData[playerid][pGold] < 250) return Error(playerid, "Not enough gold!");
					pData[playerid][pGold] -= 250;
					pData[playerid][pVip] = 2;
					pData[playerid][pVipTime] = gettime() + (7 * 86400);
					Info(playerid, "You has bought VIP level 2 for 250 gold(7 days).");
				}
				case 4:
				{
					if(pData[playerid][pGold] < 500) return Error(playerid, "Not enough gold!");
					pData[playerid][pGold] -= 500;
					pData[playerid][pVip] = 3;
					pData[playerid][pVipTime] = gettime() + (7 * 86400);
					Info(playerid, "You has bought VIP level 3 for 500 gold(7 days).");
				}
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_GOLDNAME)
	{
		if(response)
		{
			if(strlen(inputtext) < 4) return Error(playerid, "New name can't be shorter than 4 characters!"),  ShowPlayerDialog(playerid, DIALOG_GOLDNAME, DIALOG_STYLE_INPUT, ""WHITE_E"Change Name", "Enter your new name:", "Enter", "Exit");
			if(strlen(inputtext) > 20) return Error(playerid, "New name can't be longer than 20 characters!"),  ShowPlayerDialog(playerid, DIALOG_GOLDNAME, DIALOG_STYLE_INPUT, ""WHITE_E"Change Name", "Enter your new name:", "Enter", "Exit");
			if(!IsValidRoleplayName(inputtext))
			{
				Error(playerid, "Name contains invalid characters, please doublecheck!");
				ShowPlayerDialog(playerid, DIALOG_GOLDNAME, DIALOG_STYLE_INPUT, ""WHITE_E"Change Name", "Enter your new name:", "Enter", "Exit");
				return 1;
			}
			new query[512];
			mysql_format(g_SQL, query, sizeof(query), "SELECT username FROM players WHERE username='%s'", inputtext);
			mysql_tquery(g_SQL, query, "ChangeName", "is", playerid, inputtext);
		}
		return 1;
	}
	//------------[ Private Player Vehicle Dialog ]--------
	if(dialogid == DIALOG_MYVEH)
	{
		if(!response) return 1;
		SetPVarInt(playerid, "ClickedVeh", ReturnPlayerVehID(playerid, (listitem + 1)));
		new vid = GetPVarInt(playerid, "ClickedVeh");
		if(IsValidVehicle(pvData[vid][cVeh]))
		{
			new palid = pvData[vid][cVeh];
			new
  				Float:x,
	    		Float:y,
      			Float:z;

				pData[playerid][pTrackCar] = 1;
				GetVehiclePos(palid, x, y, z);
				SetPlayerRaceCheckpoint(playerid, 1, x, y, z, 0.0, 0.0, 0.0, 3.5);
				InfoMsg(playerid, "Ikuti checkpoint untuk menemukan kendaraan anda!");
		}
		else if(pvData[vid][cPark] > -1)
		{
			pData[playerid][pTrackCar] = 1;
			SetPlayerRaceCheckpoint(playerid, 1, gkData[vid][gkX], gkData[vid][gkY], gkData[vid][gkZ], 0.0, 0.0, 0.0, 3.5);
			InfoMsg(playerid, "Ikuti checkpoint untuk menemukan kendaraan yang ada di dalam garkot!");
		}
		else if(pvData[vid][cClaim] != 0)
		{
			InfoMsg(playerid, "Kendaraan kamu di kantor insuransi!");
		}
		else return ErrorMsg(playerid, "Kendaraanmu belum di spawn!");
		return 1;
	}
	if(dialogid == DIALOG_GOTOVEH)
	{
		if(response)
		{
			new Float:posisiX, Float:posisiY, Float:posisiZ,
				carid = strval(inputtext);

			GetVehiclePos(carid, posisiX, posisiY, posisiZ);
			Servers(playerid, "Your teleport to %s (vehicle id: %d).", GetLocation(posisiX, posisiY, posisiZ), carid);
			SetPlayerPosition(playerid, posisiX, posisiY, posisiZ+3.0, 4.0, 0);
		}
		return 1;
	}
	if(dialogid == DIALOG_GETVEH)
	{
		if(response)
		{
			new Float:posisiX, Float:posisiY, Float:posisiZ,
				carid = strval(inputtext);

			GetPlayerPos(playerid, posisiX, posisiY, posisiZ);
			Servers(playerid, "Your get spawn vehicle to %s (vehicle id: %d).", GetLocation(posisiX, posisiY, posisiZ), carid);
			SetVehiclePos(carid, posisiX, posisiY, posisiZ+0.5);
		}
		return 1;
	}
	if(dialogid == DIALOG_DELETEVEH)
	{
		if(response)
		{
			new carid = strval(inputtext);

			//for(new i = 0; i != MAX_PRIVATE_VEHICLE; i++) if(Iter_Contains(PVehicles, i))
			foreach(new i : PVehicles)
			{
				if(carid == pvData[i][cVeh])
				{
					new query[128];
					mysql_format(g_SQL, query, sizeof(query), "DELETE FROM vehicle WHERE id = '%d'", pvData[i][cID]);
					mysql_tquery(g_SQL, query);
					DestroyVehicle(pvData[i][cVeh]);
					pvData[i][cVeh] = INVALID_VEHICLE_ID;
					Iter_SafeRemove(PVehicles, i, i);
					Servers(playerid, "Your deleted private vehicle id %d (database id: %d).", pvData[i][cVeh], pvData[i][cID]);
				}
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_BUYPLATE)
	{
		if(response)
		{
			new carid = strval(inputtext);

			//for(new i = 0; i != MAX_PRIVATE_VEHICLE; i++) if(Iter_Contains(PVehicles, i))
			foreach(new i : PVehicles)
			{
				if(carid == pvData[i][cVeh])
				{
					if(GetMoney(playerid) < 500) return Error(playerid, "Anda butuh $500 untuk membeli Plate baru.");
					TakeMoney(playerid, 500);
					new rand = RandomEx(1111, 9999);
					format(pvData[i][cPlate], 32, "CSRP-%d", rand);
					SetVehicleNumberPlate(pvData[i][cVeh], pvData[i][cPlate]);
					pvData[i][cPlateTime] = gettime() + (15 * 86400);
					Info(playerid, "Model: %s || New plate: %s || Plate Time: %s || Plate Price: $500", GetVehicleModelName(pvData[i][cModel]), pvData[i][cPlate], ConvertTimestamp(Timestamp:pvData[i][cPlateTime]));
				}
			}
		}
		return 1;
	}
	//-----------[ Player Commands Dialog ]----------
	if(dialogid == DIALOG_HELP)
    {
		if(!response) return 1;
		switch(listitem)
		{
			case 0:
			{
				new str[3500];
				strcat(str, "Keys\tExplanation\nN\t-> As a Button Panel Player\nY\t-> As a Button Default Jobs");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "{2c3e50}Nexus{FFFFFF} - Hotkeys", str, "Close", "");
			}
			case 1:
			{
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - Hunger and Thirst Indicator", "{FFFFFF}Dikarenakan Nexus Roleplay{FFFFFF} Merupakan Server Dengan Mode ROLEPLAY, Sudah Pasti Karakter Anda\t\t\t\t\nDapat Merasakan Lapar Dan Haus Hingga Stress.\t\t\t\t\nBagaimana Cara Membedakannya Dan Menemukan Dilayar Monitor Anda?\t\t\t\t\n\nSecara Umum Ketiganya Terletak Dibawah Kiri Monitor Anda,\t\t\t\t\nLapar ~> Ditandai Dengan Bericon Burger\t\t\t\t\nHaus ~> Ditandai Dengan Bericon Minum.\t\t\t\t\n{FFFFFF}Stress ~> Ditandai Dengan Bericon S Yang Berarti Stress.\t\t\t\t\n\n{FFFFFF}Anda Harus Menggunakan Item Makanan & Minuman Untuk Mengisi Kebutuhan Lapar & Haus,\t\t\t\t\nApabila {FFA500}Kosong{FFFFFF} Sama Sekali Maka Karakter Anda Akan Pingsan Otomatis. Jumlah Pada Bar Stress\t\t\t\t\nSendiri Dirancang Cukup Unik Dimana Anda Justru Mencegahnya Penuh, Apabila Stress Mencapai Bar Tertinggi\t\t\t\t\nMaka Karakter Anda Akan Mengalami {FFA500}Pusing{FFFFFF} Dan Layar Anda Akan Bergoyang - Boyang.\t\t\t\t\nUntuk Menurunkan Stress Anda Dapat Pergi Ke {FFA500}Area Healing{FFFFFF} Yang Berlokasi Ada Di Handphone Atau Konsumsi Marijuana Maupun Rokok jika\n\t\t\t\t\nAnda Memilikinya Ataupun Mengkonsumsi Obat Stress.", "Close", "");
			}
			case 2:
			{
				new str[3500];
				strcat(str, "Command\tExplanation\n/i\t-> Opened Textdraw Inventory\n/e [Name Animation Prop]\t-> To play animation Property\n/elist\t-> For View list Animation Property\n/anim\t-> View List Animation Player\n/health\t-> View Condition Health Player\n/stats\t-> View Stats Player\n/b\t-> Chat OOC For Player\n/report\t-> Report Player/Bug To Admin Nexus\n/ask\t-> Send Question To Admin Nexus\n/astop\t-> Stoping Animation\n/livemode\t-> Share Streaming For Text\n/livestream\t-> View Liat Player It's Live At Platform\nhidegun\t-> Untuk edit weapon\nweapon\tUntuk Give Senjata");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "{2c3e50}Nexus{FFFFFF} - Basic Command", str, "Close", "");
			}
			case 3:
			{
				new line3[500];
				strcat(line3, "Command\tExplanation\n/mypv\t-> To See the Vehicles You Own And Find Vehicle\n/lock\t-> Lock/Unlock Vehicle\n/hood\t-> Open/Close Hood Vehicle\n/trunk\t-> Open/Close Trunk Vehicle\n/vs\t-> Showing Panel Storage Vehicle\nN\t-> Select Icon Car And Showing Panel Vehicle");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "{2c3e50}Nexus{FFFFFF} - Vehicle Command", line3, "Close", "");
				return 1;
			}
			case 4:
			{
				return callcmd::factionhelp(playerid);
			}
			case 5:
			{
				new str[3500];
				strcat(str, "Command\tExplanation\n/lockhouse\t-> Lock/Unlock House");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "{2c3e50}Nexus{FFFFFF} - House Command", str, "Close", "");
			}
			case 6:
			{
				new str[3500];
				strcat(str, "Command\tExplanation\nY\t-> For Buying At Biz\n/bm\t-> View Menu Biz\n/lockbiz\t-> Lock/Unlock Biz\n/mybiz\t-> To See The Business You Own");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "{2c3e50}Nexus{FFFFFF} - Biz Command", str, "Close", "");
			}
			case 7:
			{
				return callcmd::credits(playerid);
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_JOB)
    {
		if(!response) return 1;
		switch(listitem)
		{
			case 0:
			{
				new str[3500];
				strcat(str, "{ffffff}Pekerjaan ini dapat anda dapatkan di Unity Station\n\n{2c3e50}CMDS: /taxiduty /fare\n");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""RED_E"Taxi Job", str, "Close", "");
			}
			case 1:
			{
				new str[3500];
				strcat(str, "{ffffff}Pekerjaan ini dapat anda dapatkan di Backside Commerce\n\n{2c3e50}CMDS: /mechduty /service\n");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""RED_E"Mechanic Job", str, "Close", "");
			}
			case 2:
			{
				new str[3500];
				strcat(str, "{ffffff}Pekerjaan ini khusus untuk Lumber Profesional\n\n{2c3e50}CMDS: /(lum)ber\n");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""RED_E"Lumber Job", str, "Close", "");
			}
			case 3:
			{
				new str[3500];
				strcat(str, "{ffffff}Pekerjaan ini dapat anda dapatkan di Flint Country\n\n{2c3e50}CMDS: /mission /storeproduct /hauling /storegas /gps\n");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""RED_E"Trucker Job", str, "Close", "");
			}
			case 4:
			{
				new str[3500];
				strcat(str, "{ffffff}Pekerjaan ini dapat anda dapatkan di Las Venturas\n\n{2c3e50}CMDS: /ore\n");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""RED_E"Miner Job", str, "Close", "");
			}
			case 5:
			{
				new str[3500];
				strcat(str, "{ffffff}Pekerjaan ini dapat anda dapatkan di Flint Country arah Angel Pine\n\n{2c3e50}CMDS: /createproduct /sellproduct\n");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""RED_E"Production Job", str, "Close", "");
			}
			case 6:
			{
				new str[3500];
				strcat(str, "{ffffff}Pekerjaan ini dapat anda dapatkan di Flint Country\n\n{2c3e50}CMDS: /plant /price /offer\n");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""RED_E"Farmer Job", str, "Close", "");
			}
			case 7:
			{
				new str[3500];
				strcat(str, "{ffffff}Pekerjaan ini dapat anda dapatkan di Market\n\n{2c3e50}CMDS: /startkurir /stopkurir /angkatbox\n");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""RED_E"Farmer Job", str, "Close", "");
			}
		}
	}
	if(dialogid == DIALOG_GPS)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					if(pData[playerid][pCP] > 1 || pData[playerid][pSideJob] > 1)
						return Error(playerid, "Harap selesaikan Pekerjaan mu terlebih dahulu");

					DisablePlayerCheckpoint(playerid);
					DisablePlayerRaceCheckpoint(playerid);
					DisableWaypoint(playerid);
				}
				case 1:
				{
					ShowPublicLocation(playerid);
				}
				case 2:
				{
					ShowPublicLocation1(playerid);
				}
				// case 3:
				// {
				// 	return callcmd::myhouse(playerid);
				// }
				// case 4:
				// {
				// 	return callcmd::mybis(playerid);
				// }
				// case 5:
				// {
				// 	return callcmd::v(playerid, "my");
				// }
				case 3:
				{
					ShowJobLocation(playerid);
				}
	            case 4:
	            {
					if(GetAnyBusiness() <= 0) return Error(playerid, "Tidak ada Business di kota.");
					new id, count = GetAnyBusiness(), location[4096], lstr[596];
					strcat(location,"No\tName Business\tType Business\tDistance\n",sizeof(location));
					Loop(itt, (count + 1), 1)
					{
						id = ReturnBusinessID(itt);

						new type[128];
						if(bData[id][bType] == 1)
						{
							type= "Fast Food";
						}
						else if(bData[id][bType] == 2)
						{
							type= "Market";
						}
						else if(bData[id][bType] == 3)
						{
							type= "Clothes";
						}
						else if(bData[id][bType] == 4)
						{
							type= "Equipment";
						}
						else if(bData[id][bType] == 5)
						{
							type= "Electronics";
						}
						else
						{
							type= "Unknown";
						}

						if(itt == count)
						{
							format(lstr,sizeof(lstr), "%d\t%s\t%s\t%0.2fm\n", itt, bData[id][bName], type, GetPlayerDistanceFromPoint(playerid, bData[id][bExtposX], bData[id][bExtposY], bData[id][bExtposZ]));
						}
						else format(lstr,sizeof(lstr), "%d\t%s\t%s\t%0.2fm\n", itt, bData[id][bName], type, GetPlayerDistanceFromPoint(playerid, bData[id][bExtposX], bData[id][bExtposY], bData[id][bExtposZ]));
						strcat(location,lstr,sizeof(location));
					}
					ShowPlayerDialog(playerid, DIALOG_TRACKBUSINESS, DIALOG_STYLE_TABLIST_HEADERS,"Track Business",location,"Track","Cancel");
	            }
				case 5:
				{
					if(GetAnyWorkshop() <= 0)
						return Error(playerid, "Tidak dapat menemukan Bengkel dikota.");

					new id, count = GetAnyWorkshop(), mission[2024], lstr[3024], wsstatus[128];

					strcat(mission,"No\tName\tStatus\tDistance\n",sizeof(mission));
					Loop(itt, (count + 1), 1)
					{
						id = ReturnWorkshopID(itt);
						if(wsData[id][wStatus] == 1)
						{
							wsstatus = "{00FF00}Opened{FFFFFF}";
						}
						else
						{
							wsstatus = "{FF0000}Closed{FFFFFF}";
						}
						if(itt == count)
						{
							format(lstr,sizeof(lstr), "%d\t%s\t%s\t%0.0fm\n", itt, wsData[id][wName], wsstatus, GetPlayerDistanceFromPoint(playerid, wsData[id][wX], wsData[id][wY], wsData[id][wZ]));
						}
						else format(lstr,sizeof(lstr), "%d\t%s\t%s\t%0.0fm\n", itt, wsData[id][wName], wsstatus, GetPlayerDistanceFromPoint(playerid, wsData[id][wX], wsData[id][wY], wsData[id][wZ]));
						strcat(mission,lstr,sizeof(mission));
					}
					ShowPlayerDialog(playerid, GPS_NEAREST_WORKSHOP, DIALOG_STYLE_TABLIST_HEADERS,"Lokasi Workshop",mission,"Select","Cancel");
					return 1;
				}
				case 6:
				{
				    if(GetAnyGarkot() <= 0) return ErrorMsg(playerid, "Tidak ada Garasi Kota.");
					new id, count = GetAnyGarkot(), location[4096], lstr[596];
					strcat(location,"No\tDistance\n",sizeof(location));
					Loop(itt, (count + 1), 1)
					{
						id = ReturnGarkotID(itt);
						if(itt == count)
						{
							format(lstr,sizeof(lstr), "%d\t%0.2fm\n", itt, GetPlayerDistanceFromPoint(playerid, gkData[id][gkX], gkData[id][gkY], gkData[id][gkZ]));
						}
						else format(lstr,sizeof(lstr), "%d\t%0.2fm\n", itt, GetPlayerDistanceFromPoint(playerid, gkData[id][gkX], gkData[id][gkY], gkData[id][gkZ]));
						strcat(location,lstr,sizeof(location));
					}
					ShowPlayerDialog(playerid, DIALOG_TRACKPARK, DIALOG_STYLE_TABLIST_HEADERS,"Garasi Kota",location,"Pilih","Batal");
					return 1;
				}
			}
		}
	}
	if(dialogid == DIALOG_TRACKBUSINESS)
	{
		if(response)
		{
			new id = ReturnBusinessID((listitem + 1));

			pData[playerid][pTrackBisnis] = 1;
			SetPlayerRaceCheckpoint(playerid, 1, bData[id][bExtposX], bData[id][bExtposY], bData[id][bExtposZ], 0.0, 0.0, 0.0, 3.5);
			Gps(playerid, "Business checkpoint targeted! (%s)", GetLocation(bData[id][bExtposX], bData[id][bExtposY], bData[id][bExtposZ]));
		}
	}
	//workshop
	if(dialogid == GPS_NEAREST_WORKSHOP)
	{
		if(response)
		{
			new id = ReturnWorkshopID((listitem+1));
			DisablePlayerRaceCheckpoint(playerid);
			SetPlayerRaceCheckpoint(playerid, 1, wsData[id][wX], wsData[id][wY], wsData[id][wZ], 0.0, 0.0, 0.0, 7.0); //GPS WORKSHOP
			Gps(playerid, "Workshop yang berjarak %0.0fm berlokasi di %s telah ditandai", GetPlayerDistanceFromPoint(playerid, wsData[id][wX], wsData[id][wY], wsData[id][wZ]), GetLocation(wsData[id][wX], wsData[id][wY], wsData[id][wZ]));
		}
	}
	if(dialogid == DIALOG_FIND_ATM)
	{
	    if(response)
	    {

            SetPlayerRaceCheckpoint(playerid,1, AtmData[listitem][atmX], AtmData[listitem][atmY], AtmData[listitem][atmZ], 0.0, 0.0, 0.0, 3.5);


			SendClientMessage(playerid, COLOR_RIKO, "GPS: {FFFFFF}The Atm You Selected Is Marked On You Map");
		}
	}
	if(dialogid == DIALOG_FIND_BISNIS)
	{
	    if(response)
	    {

            SetPlayerRaceCheckpoint(playerid,1, bData[listitem][bExtposX], bData[listitem][bExtposY], bData[listitem][bExtposZ], 0.0, 0.0, 0.0, 3.5);


			SendClientMessage(playerid, COLOR_RIKO, "GPS: {FFFFFF}The Bisnis You Selected Is Marked On You Map");
		}
	}
	if(dialogid == DIALOG_TRACKPARK)
	{
		if(response)
		{
			new id = ReturnPVehParkID((listitem+1));
			DisablePlayerRaceCheckpoint(playerid);
			SetPlayerRaceCheckpoint(playerid, 1, wsData[id][wX], wsData[id][wY], wsData[id][wZ], 0.0, 0.0, 0.0, 7.0); //GPS GARKOT
			Gps(playerid, "Garkot yang berjarak %0.0fm berlokasi di %s telah ditandai", GetPlayerDistanceFromPoint(playerid, gkData[id][gkX], gkData[id][gkY],gkData[id][gkZ]), GetLocation(gkData[id][gkX], gkData[id][gkY],gkData[id][gkZ]));
		}
	}
	if(dialogid == DIALOG_PAY)
	{
		if(response)
		{
			new mstr[128];
			new otherid = GetPVarInt(playerid, "gcPlayer");
			new money = GetPVarInt(playerid, "gcAmount");

			if(otherid == INVALID_PLAYER_ID)
				return Error(playerid, "Player not connected!");
			GiveMoney(otherid, money);
			TakeMoney(playerid, money);

			format(mstr, sizeof(mstr), "Server: "YELLOW_E"You have sent %s(%i) "GREEN_E"%s", ReturnName(otherid), otherid, FormatMoney(money));
			SendClientMessage(playerid, COLOR_GREY, mstr);
			format(mstr, sizeof(mstr), "Server: "YELLOW_E"%s(%i) has sent you "GREEN_E"%s", ReturnName(playerid), playerid, FormatMoney(money));
			SendClientMessage(otherid, COLOR_GREY, mstr);
			InfoTD_MSG(playerid, 3500, "~g~~h~Money Sent!");
			InfoTD_MSG(otherid, 3500, "~g~~h~Money received!");
			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "%s memberikan uang kepada %s sebesar %s", ReturnName(playerid), ReturnName(otherid), FormatMoney(money));
			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "%s menerima uang dari %s sebesar %s", ReturnName(otherid), ReturnName(playerid), FormatMoney(money));
			ApplyAnimation(playerid, "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0);
			ApplyAnimation(otherid, "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0);

			new query[512];
			mysql_format(g_SQL, query, sizeof(query), "INSERT INTO logpay (player,playerid,toplayer,toplayerid,ammount,time) VALUES('%s','%d','%s','%d','%d',UNIX_TIMESTAMP())", pData[playerid][pName], pData[playerid][pID], pData[otherid][pName], pData[otherid][pID], money);
			mysql_tquery(g_SQL, query);
		}
		return 1;
	}
	//-------------[ Player Weapons Atth ]-----------
	if(dialogid == DIALOG_EDITBONE)
	{
		if(response)
		{
			new weaponid = EditingWeapon[playerid], weaponname[18], string[150];

			GetWeaponName(weaponid, weaponname, sizeof(weaponname));

			WeaponSettings[playerid][weaponid - 22][Bone] = listitem + 1;

			Servers(playerid, "You have successfully changed the bone of your %s.", weaponname);

			mysql_format(g_SQL, string, sizeof(string), "INSERT INTO weaponsettings (Owner, WeaponID, Bone) VALUES ('%d', %d, %d) ON DUPLICATE KEY UPDATE Bone = VALUES(Bone)", pData[playerid][pID], weaponid, listitem + 1);
			mysql_tquery(g_SQL, string);
		}
		EditingWeapon[playerid] = 0;
	}
	//------------[ Family Dialog ]------------
	if(dialogid == FAMILY_SAFE)
	{
		if(!response) return 1;
		new fid = pData[playerid][pFamily];
		switch(listitem)
		{
			case 0: Family_OpenStorage(playerid, fid);
			case 1:
			{
				//Marijuana
				ShowPlayerDialog(playerid, FAMILY_MARIJUANA, DIALOG_STYLE_LIST, "Marijuana", "Withdraw from safe\nDeposit into safe", "Select", "Back");
			}
			case 2:
			{
				//Component
				ShowPlayerDialog(playerid, FAMILY_COMPONENT, DIALOG_STYLE_LIST, "Component", "Withdraw from safe\nDeposit into safe", "Select", "Back");
			}
			case 3:
			{
				//Material
				ShowPlayerDialog(playerid, FAMILY_MATERIAL, DIALOG_STYLE_LIST, "Material", "Withdraw from safe\nDeposit into safe", "Select", "Back");
			}
			case 4:
			{
				//Money
				ShowPlayerDialog(playerid, FAMILY_MONEY, DIALOG_STYLE_LIST, "Money", "Withdraw from safe\nDeposit into safe", "Select", "Back");
			}
		}
		return 1;
	}
	if(dialogid == FAMILY_STORAGE)
	{
		new fid = pData[playerid][pFamily];
		if(response)
		{
			if(listitem == 0)
			{
				Family_WeaponStorage(playerid, fid);
			}
		}
		return 1;
	}
	if(dialogid == FAMILY_WEAPONS)
	{
		new fid = pData[playerid][pFamily];
		if(response)
		{
			if(fData[fid][fGun][listitem] != 0)
			{
				if(pData[playerid][pFamilyRank] < 5)
					return Error(playerid, "Only boss can taken the weapon!");

				GivePlayerWeaponEx(playerid, fData[fid][fGun][listitem], fData[fid][fAmmo][listitem]);

				SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has taken a \"%s\" from their weapon storage.", ReturnName(playerid), ReturnWeaponName(fData[fid][fGun][listitem]));

				fData[fid][fGun][listitem] = 0;
				fData[fid][fAmmo][listitem] = 0;

				Family_Save(fid);
				Family_WeaponStorage(playerid, fid);
			}
			else
			{
				new
					weaponid = GetPlayerWeaponEx(playerid),
					ammo = GetPlayerAmmoEx(playerid);

				if(!weaponid)
					return Error(playerid, "You are not holding any weapon!");

				/*if(weaponid == 23 && pData[playerid][pTazer])
					return Error(playerid, "You can't store a tazer into your safe.");

				if(weaponid == 25 && pData[playerid][pBeanBag])
					return Error(playerid, "You can't store a beanbag shotgun into your safe.");*/

				ResetWeapon(playerid, weaponid);
				SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has stored a \"%s\" into their weapon storage.", ReturnName(playerid), ReturnWeaponName(weaponid));

				fData[fid][fGun][listitem] = weaponid;
				fData[fid][fAmmo][listitem] = ammo;

				Family_Save(fid);
				Family_WeaponStorage(playerid, fid);
			}
		}
		else
		{
			Family_OpenStorage(playerid, fid);
		}
		return 1;
	}
	if(dialogid == FAMILY_MARIJUANA)
	{
		if(response)
		{
			new fid = pData[playerid][pFamily];
			if(fid == -1) return Error(playerid, "You don't have family.");
			if(response)
			{
				switch (listitem)
				{
					case 0:
					{
						if(pData[playerid][pFamilyRank] < 5)
							return Error(playerid, "Only boss can withdraw marijuana!");

						new str[128];
						format(str, sizeof(str), "Marijuana Balance: %d\n\nPlease enter how much marijuana you wish to withdraw from the safe:", fData[fid][fMarijuana]);
						ShowPlayerDialog(playerid, FAMILY_WITHDRAWMARIJUANA, DIALOG_STYLE_INPUT, "Withdraw from safe", str, "Withdraw", "Back");
					}
					case 1:
					{
						new str[128];
						format(str, sizeof(str), "Marijuana Balance: %d\n\nPlease enter how much marijuana you wish to deposit into the safe:", fData[fid][fMarijuana]);
						ShowPlayerDialog(playerid, FAMILY_DEPOSITMARIJUANA, DIALOG_STYLE_INPUT, "Deposit into safe", str, "Deposit", "Back");
					}
				}
			}
			else callcmd::fsafe(playerid);
		}
		return 1;
	}
	if(dialogid == FAMILY_WITHDRAWMARIJUANA)
	{
		new fid = pData[playerid][pFamily];
		if(fid == -1) return Error(playerid, "You don't have family.");

		if(response)
		{
			new amount = strval(inputtext);

			if(isnull(inputtext))
			{
				new str[128];
				format(str, sizeof(str), "Marijuana Balance: %d\n\nPlease enter how much marijuana you wish to withdraw from the safe:", fData[fid][fMarijuana]);
				ShowPlayerDialog(playerid, FAMILY_WITHDRAWMARIJUANA, DIALOG_STYLE_INPUT, "Withdraw from safe", str, "Withdraw", "Back");
				return 1;
			}
			if(amount < 1 || amount > fData[fid][fMarijuana])
			{
				new str[128];
				format(str, sizeof(str), "Error: Insufficient funds.\n\nMarijuana Balance: %d\n\nPlease enter how much marijuana you wish to withdraw from the safe:", fData[fid][fMarijuana]);
				ShowPlayerDialog(playerid, FAMILY_WITHDRAWMARIJUANA, DIALOG_STYLE_INPUT, "Withdraw from safe", str, "Withdraw", "Back");
				return 1;
			}
			fData[fid][fMarijuana] -= amount;
			Inventory_Add(playerid, "Marijuana", 1578, amount);

			Family_Save(fid);
			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has withdrawn %d marijuana from their family safe.", ReturnName(playerid), amount);
			callcmd::fsafe(playerid);
			return 1;
		}
		else callcmd::fsafe(playerid);
		return 1;
	}
	if(dialogid == FAMILY_DEPOSITMARIJUANA)
	{
		new fid = pData[playerid][pFamily];
		if(fid == -1) return Error(playerid, "You don't have family.");
		if(response)
		{
			new amount = strval(inputtext);

			if(isnull(inputtext))
			{
				new str[128];
				format(str, sizeof(str), "Marijuana Balance: %d\n\nPlease enter how much marijuana you wish to deposit into the safe:", fData[fid][fMarijuana]);
				ShowPlayerDialog(playerid, FAMILY_DEPOSITMARIJUANA, DIALOG_STYLE_INPUT, "Deposit into safe", str, "Deposit", "Back");
				return 1;
			}
			if(amount < 1 || amount > Inventory_Count(playerid, "Marijuana"))
			{
				new str[128];
				format(str, sizeof(str), "Error: Insufficient funds.\n\nMarijuana Balance: %d\n\nPlease enter how much marijuana you wish to deposit into the safe:", fData[fid][fMarijuana]);
				ShowPlayerDialog(playerid, FAMILY_DEPOSITMARIJUANA, DIALOG_STYLE_INPUT, "Deposit into safe", str, "Deposit", "Back");
				return 1;
			}
			fData[fid][fMarijuana] += amount;
			Inventory_Remove(playerid, "Marijuana", amount);

			Family_Save(fid);
			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has deposited %d marijuana into their family safe.", ReturnName(playerid), amount);
		}
		else callcmd::fsafe(playerid);
		return 1;
	}
	if(dialogid == FAMILY_COMPONENT)
	{
		if(response)
		{
			new fid = pData[playerid][pFamily];
			if(fid == -1) return Error(playerid, "You don't have family.");
			if(response)
			{
				switch (listitem)
				{
					case 0:
					{
						if(pData[playerid][pFamilyRank] < 5)
							return Error(playerid, "Only boss can withdraw component!");

						new str[128];
						format(str, sizeof(str), "Component Balance: %d\n\nPlease enter how much component you wish to withdraw from the safe:", fData[fid][fComponent]);
						ShowPlayerDialog(playerid, FAMILY_WITHDRAWCOMPONENT, DIALOG_STYLE_INPUT, "Withdraw from safe", str, "Withdraw", "Back");
					}
					case 1:
					{
						new str[128];
						format(str, sizeof(str), "Component Balance: %d\n\nPlease enter how much component you wish to deposit into the safe:", fData[fid][fComponent]);
						ShowPlayerDialog(playerid, FAMILY_DEPOSITCOMPONENT, DIALOG_STYLE_INPUT, "Deposit into safe", str, "Deposit", "Back");
					}
				}
			}
			else callcmd::fsafe(playerid);
		}
		return 1;
	}
	if(dialogid == FAMILY_WITHDRAWCOMPONENT)
	{
		new fid = pData[playerid][pFamily];
		if(fid == -1) return Error(playerid, "You don't have family.");

		if(response)
		{
			new amount = strval(inputtext);

			if(isnull(inputtext))
			{
				new str[128];
				format(str, sizeof(str), "Component Balance: %d\n\nPlease enter how much component you wish to withdraw from the safe:", fData[fid][fComponent]);
				ShowPlayerDialog(playerid, FAMILY_WITHDRAWCOMPONENT, DIALOG_STYLE_INPUT, "Withdraw from safe", str, "Withdraw", "Back");
				return 1;
			}
			if(amount < 1 || amount > fData[fid][fComponent])
			{
				new str[128];
				format(str, sizeof(str), "Error: Insufficient funds.\n\nComponent Balance: %d\n\nPlease enter how much component you wish to withdraw from the safe:", fData[fid][fComponent]);
				ShowPlayerDialog(playerid, FAMILY_WITHDRAWCOMPONENT, DIALOG_STYLE_INPUT, "Withdraw from safe", str, "Withdraw", "Back");
				return 1;
			}
			fData[fid][fComponent] -= amount;
			Inventory_Add(playerid, "Component", 19627, amount);

			Family_Save(fid);
			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has withdrawn %d component from their family safe.", ReturnName(playerid), amount);
			callcmd::fsafe(playerid);
			return 1;
		}
		else callcmd::fsafe(playerid);
		return 1;
	}
	if(dialogid == FAMILY_DEPOSITCOMPONENT)
	{
		new fid = pData[playerid][pFamily];
		if(fid == -1) return Error(playerid, "You don't have family.");
		if(response)
		{
			new amount = strval(inputtext);

			if(isnull(inputtext))
			{
				new str[128];
				format(str, sizeof(str), "Component Balance: %d\n\nPlease enter how much component you wish to deposit into the safe:", fData[fid][fComponent]);
				ShowPlayerDialog(playerid, FAMILY_DEPOSITCOMPONENT, DIALOG_STYLE_INPUT, "Deposit into safe", str, "Deposit", "Back");
				return 1;
			}
			if(amount < 1 || amount > Inventory_Count(playerid, "Component"))
			{
				new str[128];
				format(str, sizeof(str), "Error: Insufficient funds.\n\nComponent Balance: %d\n\nPlease enter how much component you wish to deposit into the safe:", fData[fid][fComponent]);
				ShowPlayerDialog(playerid, FAMILY_DEPOSITCOMPONENT, DIALOG_STYLE_INPUT, "Deposit into safe", str, "Deposit", "Back");
				return 1;
			}
			fData[fid][fComponent] += amount;
			Inventory_Remove(playerid, "Component", amount);

			Family_Save(fid);
			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has deposited %d component into their family safe.", ReturnName(playerid), amount);
		}
		else callcmd::fsafe(playerid);
		return 1;
	}
	if(dialogid == FAMILY_MATERIAL)
	{
		if(response)
		{
			new fid = pData[playerid][pFamily];
			if(fid == -1) return Error(playerid, "You don't have family.");
			if(response)
			{
				switch (listitem)
				{
					case 0:
					{
						if(pData[playerid][pFamilyRank] < 5)
							return Error(playerid, "Only boss can withdraw material!");

						new str[128];
						format(str, sizeof(str), "Material Balance: %d\n\nPlease enter how much material you wish to withdraw from the safe:", fData[fid][fMaterial]);
						ShowPlayerDialog(playerid, FAMILY_WITHDRAWMATERIAL, DIALOG_STYLE_INPUT, "Withdraw from safe", str, "Withdraw", "Back");
					}
					case 1:
					{
						new str[128];
						format(str, sizeof(str), "Material Balance: %d\n\nPlease enter how much material you wish to deposit into the safe:", fData[fid][fMaterial]);
						ShowPlayerDialog(playerid, FAMILY_DEPOSITMATERIAL, DIALOG_STYLE_INPUT, "Deposit into safe", str, "Deposit", "Back");
					}
				}
			}
			else callcmd::fsafe(playerid);
		}
		return 1;
	}
	if(dialogid == FAMILY_WITHDRAWMATERIAL)
	{
		new fid = pData[playerid][pFamily];
		if(fid == -1) return Error(playerid, "You don't have family.");

		if(response)
		{
			new amount = strval(inputtext);

			if(isnull(inputtext))
			{
				new str[128];
				format(str, sizeof(str), "Material Balance: %d\n\nPlease enter how much material you wish to withdraw from the safe:", fData[fid][fMaterial]);
				ShowPlayerDialog(playerid, FAMILY_WITHDRAWMATERIAL, DIALOG_STYLE_INPUT, "Withdraw from safe", str, "Withdraw", "Back");
				return 1;
			}
			if(amount < 1 || amount > fData[fid][fMaterial])
			{
				new str[128];
				format(str, sizeof(str), "Error: Insufficient funds.\n\nMaterial Balance: %d\n\nPlease enter how much material you wish to withdraw from the safe:", fData[fid][fMaterial]);
				ShowPlayerDialog(playerid, FAMILY_WITHDRAWMATERIAL, DIALOG_STYLE_INPUT, "Withdraw from safe", str, "Withdraw", "Back");
				return 1;
			}
			fData[fid][fMaterial] -= amount;
			Inventory_Add(playerid, "Material", 17051, amount);

			Family_Save(fid);
			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has withdrawn %d material from their family safe.", ReturnName(playerid), amount);
			callcmd::fsafe(playerid);
			return 1;
		}
		else callcmd::fsafe(playerid);
		return 1;
	}
	if(dialogid == FAMILY_DEPOSITMATERIAL)
	{
		new fid = pData[playerid][pFamily];
		if(fid == -1) return Error(playerid, "You don't have family.");
		if(response)
		{
			new amount = strval(inputtext);

			if(isnull(inputtext))
			{
				new str[128];
				format(str, sizeof(str), "Material Balance: %d\n\nPlease enter how much material you wish to deposit into the safe:", fData[fid][fMaterial]);
				ShowPlayerDialog(playerid, FAMILY_DEPOSITMATERIAL, DIALOG_STYLE_INPUT, "Deposit into safe", str, "Deposit", "Back");
				return 1;
			}
			if(amount < 1 || amount > Inventory_Count(playerid, "Material"))
			{
				new str[128];
				format(str, sizeof(str), "Error: Insufficient funds.\n\nMaterial Balance: %d\n\nPlease enter how much material you wish to deposit into the safe:", fData[fid][fMaterial]);
				ShowPlayerDialog(playerid, FAMILY_DEPOSITMATERIAL, DIALOG_STYLE_INPUT, "Deposit into safe", str, "Deposit", "Back");
				return 1;
			}
			fData[fid][fMaterial] += amount;
			Inventory_Remove(playerid, "Material", amount);

			Family_Save(fid);
			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has deposited %d material into their family safe.", ReturnName(playerid), amount);
		}
		else callcmd::fsafe(playerid);
		return 1;
	}
	if(dialogid == FAMILY_MONEY)
	{
		if(response)
		{
			new fid = pData[playerid][pFamily];
			if(fid == -1) return Error(playerid, "You don't have family.");
			if(response)
			{
				switch (listitem)
				{
					case 0:
					{
						if(pData[playerid][pFamilyRank] < 5)
							return Error(playerid, "Only boss can withdraw money!");

						new str[128];
						format(str, sizeof(str), "Money Balance: %s\n\nPlease enter how much money you wish to withdraw from the safe:", FormatMoney(fData[fid][fMoney]));
						ShowPlayerDialog(playerid, FAMILY_WITHDRAWMONEY, DIALOG_STYLE_INPUT, "Withdraw from safe", str, "Withdraw", "Back");
					}
					case 1:
					{
						new str[128];
						format(str, sizeof(str), "Money Balance: %s\n\nPlease enter how much money you wish to deposit into the safe:", FormatMoney(fData[fid][fMoney]));
						ShowPlayerDialog(playerid, FAMILY_DEPOSITMONEY, DIALOG_STYLE_INPUT, "Deposit into safe", str, "Deposit", "Back");
					}
				}
			}
			else callcmd::fsafe(playerid);
		}
		return 1;
	}
	if(dialogid == FAMILY_WITHDRAWMONEY)
	{
		new fid = pData[playerid][pFamily];
		if(fid == -1) return Error(playerid, "You don't have family.");

		if(response)
		{
			new amount = strval(inputtext);

			if(isnull(inputtext))
			{
				new str[128];
				format(str, sizeof(str), "Money Balance: %s\n\nPlease enter how much money you wish to withdraw from the safe:", FormatMoney(fData[fid][fMoney]));
				ShowPlayerDialog(playerid, FAMILY_WITHDRAWMONEY, DIALOG_STYLE_INPUT, "Withdraw from safe", str, "Withdraw", "Back");
				return 1;
			}
			if(amount < 1 || amount > fData[fid][fMoney])
			{
				new str[128];
				format(str, sizeof(str), "Error: Insufficient funds.\n\nMoney Balance: %s\n\nPlease enter how much money you wish to withdraw from the safe:", FormatMoney(fData[fid][fMoney]));
				ShowPlayerDialog(playerid, FAMILY_WITHDRAWMONEY, DIALOG_STYLE_INPUT, "Withdraw from safe", str, "Withdraw", "Back");
				return 1;
			}
			fData[fid][fMoney] -= amount;
			GiveMoney(playerid, amount);

			Family_Save(fid);
			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has withdrawn %s money from their family safe.", ReturnName(playerid), FormatMoney(amount));
			callcmd::fsafe(playerid);
			return 1;
		}
		else callcmd::fsafe(playerid);
		return 1;
	}
	if(dialogid == FAMILY_DEPOSITMONEY)
	{
		new fid = pData[playerid][pFamily];
		if(fid == -1) return Error(playerid, "You don't have family.");
		if(response)
		{
			new amount = strval(inputtext);

			if(isnull(inputtext))
			{
				new str[128];
				format(str, sizeof(str), "Money Balance: %s\n\nPlease enter how much money you wish to deposit into the safe:", FormatMoney(fData[fid][fMoney]));
				ShowPlayerDialog(playerid, FAMILY_DEPOSITMONEY, DIALOG_STYLE_INPUT, "Deposit into safe", str, "Deposit", "Back");
				return 1;
			}
			if(amount < 1 || amount > GetMoney(playerid))
			{
				new str[128];
				format(str, sizeof(str), "Error: Insufficient funds.\n\nMoney Balance: %s\n\nPlease enter how much money you wish to deposit into the safe:", FormatMoney(fData[fid][fMoney]));
				ShowPlayerDialog(playerid, FAMILY_DEPOSITMONEY, DIALOG_STYLE_INPUT, "Deposit into safe", str, "Deposit", "Back");
				return 1;
			}
			fData[fid][fMoney] += amount;
			TakeMoney(playerid, amount);

			Family_Save(fid);
			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has deposited %s money into their family safe.", ReturnName(playerid), FormatMoney(amount));
		}
		else callcmd::fsafe(playerid);
		return 1;
	}
	if(dialogid == FAMILY_INFO)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					if(pData[playerid][pFamily] == -1)
						return Error(playerid, "You dont have family!");
					new query[512];
					mysql_format(g_SQL, query, sizeof(query), "SELECT name,leader,marijuana,component,material,money FROM familys WHERE ID = %d", pData[playerid][pFamily]);
					mysql_tquery(g_SQL, query, "ShowFamilyInfo", "i", playerid);
				}
				case 1:
				{
					if(pData[playerid][pFamily] == -1)
						return Error(playerid, "You dont have family!");

					new lstr[1024];
					format(lstr, sizeof(lstr), "Rank\tName\n");
					foreach(new i: Player)
					{
						if(pData[i][pFamily] == pData[playerid][pFamily])
						{
							format(lstr, sizeof(lstr), "%s%s\t%s(%d)", lstr, GetFamilyRank(i), pData[i][pName], i);
							format(lstr, sizeof(lstr), "%s\n", lstr);
						}
					}
					format(lstr, sizeof(lstr), "%s\n", lstr);
					ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "Family Online", lstr, "Close", "");

				}
				case 2:
				{
					if(pData[playerid][pFamily] == -1)
						return Error(playerid, "You dont have family!");
					new query[512];
					mysql_format(g_SQL, query, sizeof(query), "SELECT username,familyrank FROM players WHERE family = %d", pData[playerid][pFamily]);
					mysql_tquery(g_SQL, query, "ShowFamilyMember", "i", playerid);
				}
			}
		}
		return 1;
	}
	//------------[ VIP Locker Dialog ]----------
	if(dialogid == DIALOG_LOCKERVIP)
	{
		if(response)
		{
			switch (listitem)
			{
				case 0:
				{
					SetHealth(playerid, 100);
				}
				case 1:
				{
					GivePlayerWeaponEx(playerid, 1, 1);
					GivePlayerWeaponEx(playerid, 7, 1);
					GivePlayerWeaponEx(playerid, 15, 1);
				}
				case 2:
				{
					switch (pData[playerid][pGender])
					{
						case 1: ShowModelSelectionMenu(playerid, VIPMaleSkins, "Choose your skin");
						case 2: ShowModelSelectionMenu(playerid, VIPFemaleSkins, "Choose your skin");
					}
				}
			}
		}
	}
	//-------------[ Faction Commands Dialog ]-----------
	if(dialogid == DIALOG_LOCKERSAPD)
	{
		if(response)
		{
			switch (listitem)
			{
				case 0:
				{
					if(pData[playerid][pOnDuty] == 1)
					{
						pData[playerid][pOnDuty] = 0;
						SetPlayerColor(playerid, COLOR_WHITE);
						SetPlayerSkin(playerid, pData[playerid][pSkin]);
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s Put Uniform And SAPD Equipment Back In The Locker.", ReturnName(playerid));
						ResetWeapon(playerid, 41);
						ResetWeapon(playerid, 3);
						ResetWeapon(playerid, 4);
						ResetWeapon(playerid, 23);
						ResetWeapon(playerid, 24);
						ResetWeapon(playerid, 25);
						ResetWeapon(playerid, 30);
						KillTimer(DutyTimer);
					}
					else
					{
						pData[playerid][pOnDuty] = 1;
						SetFactionColor(playerid);
						if(pData[playerid][pGender] == 1)
						{
							SetPlayerSkin(playerid, 300);
							pData[playerid][pFacSkin] = 300;
						}
						else
						{
							SetPlayerSkin(playerid, 306);
							pData[playerid][pFacSkin] = 306;
						}
						DutyTimer = SetTimerEx("DutyHour", 1000, true, "i", playerid);
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s Take The SAPD Uniform From The Locker And Put Them On.", ReturnName(playerid));
					}
				}
				case 1:
				{
					SetHealth(playerid, 100);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s Has Taken Medicine And Armour Used It From Locker.", ReturnName(playerid));
					SetArmour(playerid, 100);
				}
				case 2:
				{
					if(pData[playerid][pOnDuty] <= 0)
						return Error(playerid, "You Have To Be On Duty To Pick Up The Uniform.");

	                switch (pData[playerid][pGender])
	                {
	                    case 1: ShowPlayerSelectionMenu(playerid, MODEL_SELECTION_SAPDMaleNorml, "Police Uniform:", sapdmaleunfifrom, sizeof(sapdmaleunfifrom));
	                    case 2: ShowPlayerSelectionMenu(playerid, MODEL_SELECTION_SAPDFemaleNormal, "Police Uniform:", sapdfemaleunforim, sizeof(sapdfemaleunforim));
	                }
	            }
				// case 3:
				// {
	            //     if(pData[playerid][pOnDuty] <= 0)
	            //         return Error(playerid, "You must be on duty fraction to retrieve items from the locker.");
	            //     if(pData[playerid][pFactionRank] < 3)
	            //         return Error(playerid, "You are do not have authorized");

	            //     switch (pData[playerid][pGender])
	            //     {
	            //         case 1: ShowPlayerSelectionMenu(playerid, MODEL_SELECTION_SAPDWar, "Police Uniform War:", sapdwar, sizeof(sapdwar));
	            //         case 2: ShowPlayerSelectionMenu(playerid, MODEL_SELECTION_SAPDFemale, "Police Uniform:", sapdfemale, sizeof(sapdfemale));
	            //     }
				// }
				case 3:
				{
					if(pData[playerid][pOnDuty] <= 0)
						return Error(playerid, "Kamu harus On duty untuk mengambil barang!");

						ShowPlayerDialog(playerid, DIALOG_WEAPONSAPD, DIALOG_STYLE_LIST, "SAPD Weapons/Items", "SPRAYCAN\nNITE STICK\nKNIFE\nSILENCED\nDEAGLE\nSHOTGUN\nAK47", "Pilih", "Batal");
				}
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_WEAPONSAPD)
	{
	if(response)
	{
			switch (listitem)
			{
				case 0:
				{
					GivePlayerWeaponEx(playerid, 41, 200);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Take Equipment In The Form Of %s.", ReturnName(playerid), ReturnWeaponName(41));
				}
				case 1:
				{
					GivePlayerWeaponEx(playerid, 3, 200);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Take Equipment In The Form Of %s.", ReturnName(playerid), ReturnWeaponName(3));
				}
				case 2:
				{
					GivePlayerWeaponEx(playerid, 4, 200);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Take Equipment In The Form Of %s.", ReturnName(playerid), ReturnWeaponName(24));
				}
				case 3:
				{
					GivePlayerWeaponEx(playerid, 23, 200);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Take Equipment In The Form Of %s.", ReturnName(playerid), ReturnWeaponName(25));
				}
				case 4:
				{
					if(pData[playerid][pFactionRank] < 4)
						return Error(playerid, "You Do Not Have Access To Take This Equitment.");
					GivePlayerWeaponEx(playerid, 24, 200);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Take Equipment In The Form Of %s.", ReturnName(playerid), ReturnWeaponName(29));
				}
				case 5:
				{
					if(pData[playerid][pFactionRank] < 8)
						return Error(playerid, "You Do Not Have Access To Take This Equitment.");
				GivePlayerWeaponEx(playerid, 25, 200);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Take Equipment In The Form Of %s.", ReturnName(playerid), ReturnWeaponName(31));
				}
				case 6:
				{
					if(pData[playerid][pFactionRank] < 10)
						return Error(playerid, "You Do Not Have Access To Take This Equitment.");
					GivePlayerWeaponEx(playerid, 30, 200);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Take Equipment In The Form Of %s.", ReturnName(playerid), ReturnWeaponName(34));
				}
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_LOCKERSAGS)
	{
		if(response)
		{
			switch (listitem)
			{
				case 0:
				{
					if(pData[playerid][pOnDuty] == 1)
					{
						pData[playerid][pOnDuty] = 0;
						SetPlayerColor(playerid, COLOR_WHITE);
						SetPlayerSkin(playerid, pData[playerid][pSkin]);
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s places their badge and gun in their locker.", ReturnName(playerid));
					}
					else
					{
						pData[playerid][pOnDuty] = 1;
						SetFactionColor(playerid);
						if(pData[playerid][pGender] == 1)
						{
							SetPlayerSkin(playerid, 295);
							pData[playerid][pFacSkin] = 295;
						}
						else
						{
							SetPlayerSkin(playerid, 141);
							pData[playerid][pFacSkin] = 141;
						}
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s withdraws their badge and on duty from their locker", ReturnName(playerid));
					}
				}
				case 1:
				{
					SetHealth(playerid, 100);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s telah mengambil medical kit dari locker", ReturnName(playerid));
				}
				case 2:
				{
					SetArmour(playerid, 97);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s telah mengambil armour pelindung dari locker", ReturnName(playerid));
				}
				case 3:
				{
					if(pData[playerid][pOnDuty] <= 0)
						return Error(playerid, "Kamu harus On duty untuk mengambil barang!");

					ShowPlayerDialog(playerid, DIALOG_WEAPONSAGS, DIALOG_STYLE_LIST, "SAGS Weapons", "SPRAYCAN\nPARACHUTE\nNITE STICK\nKNIFE\nCOLT45\nSILENCED\nDEAGLE\nMP5", "Pilih", "Batal");
				}
				case 4:
				{
					if(pData[playerid][pOnDuty] <= 0)
						return Error(playerid, "Kamu harus On duty untuk mengambil barang!");
					// switch (pData[playerid][pGender])
					// {
					// 	case 1: ShowModelSelectionMenu(playerid, SAGSMale, "Choose your skin");
					// 	case 2: ShowModelSelectionMenu(playerid, SAGSFemale, "Choose your skin");
					// }
				}
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_WEAPONSAGS)
	{
		if(response)
		{
			switch (listitem)
			{
				case 0:
				{
					GivePlayerWeaponEx(playerid, 41, 200);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s reaches inside the locker and equips a %s.", ReturnName(playerid), ReturnWeaponName(41));
				}
				case 1:
				{
					GivePlayerWeaponEx(playerid, 46, 1);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s reaches inside the locker and equips a %s.", ReturnName(playerid), ReturnWeaponName(46));
				}
				case 2:
				{
					GivePlayerWeaponEx(playerid, 3, 200);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s reaches inside the locker and equips a %s.", ReturnName(playerid), ReturnWeaponName(3));
				}
				case 3:
				{
					GivePlayerWeaponEx(playerid, 4, 200);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s reaches inside the locker and equips a %s.", ReturnName(playerid), ReturnWeaponName(4));
				}
				case 4:
				{
					GivePlayerWeaponEx(playerid, 22, 200);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s reaches inside the locker and equips a %s.", ReturnName(playerid), ReturnWeaponName(22));
				}
				case 5:
				{
					if(pData[playerid][pFactionRank] < 2)
						return Error(playerid, "You are not allowed!");

					GivePlayerWeaponEx(playerid, 23, 200);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s reaches inside the locker and equips a %s.", ReturnName(playerid), ReturnWeaponName(23));
				}
				case 6:
				{
					if(pData[playerid][pFactionRank] < 3)
						return Error(playerid, "You are not allowed!");

					GivePlayerWeaponEx(playerid, 24, 200);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s reaches inside the locker and equips a %s.", ReturnName(playerid), ReturnWeaponName(24));
				}
				case 7:
				{
					if(pData[playerid][pFactionRank] < 4)
						return Error(playerid, "You are not allowed!");
					GivePlayerWeaponEx(playerid, 29, 200);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s reaches inside the locker and equips a %s.", ReturnName(playerid), ReturnWeaponName(29));
				}
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_LOCKERSAMD)
	{
		if(response)
		{
			switch (listitem)
			{
				case 0:
				{
					if(pData[playerid][pOnDuty] == 1)
					{
						pData[playerid][pOnDuty] = 0;
						SetPlayerColor(playerid, COLOR_WHITE);
						SetPlayerSkin(playerid, pData[playerid][pSkin]);
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s Put Uniform And SAFD Equipment Back In The Locker.", ReturnName(playerid));
					}
					else
					{
						pData[playerid][pOnDuty] = 1;
						SetFactionColor(playerid);
						if(pData[playerid][pGender] == 1)
						{
							SetPlayerSkin(playerid, 274);
							pData[playerid][pFacSkin] = 274;
						}
						else
						{
							SetPlayerSkin(playerid, 308);
							pData[playerid][pFacSkin] = 308;
						}
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s Take The SAFD Uniform From The Locker And Put Them On.", ReturnName(playerid));
					}
				}
				case 1:
				{
					SetHealth(playerid, 100);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s Has Taken Equitment From Locker.", ReturnName(playerid));
				}
				case 2:
				{
					if(pData[playerid][pOnDuty] <= 0)
						return Error(playerid, "You Have To Be On Duty To Pick Up The Uniform.");

	                switch (pData[playerid][pGender])
	                {
	                    case 1: ShowPlayerSelectionMenu(playerid, MODEL_SELECTION_SAMDMALE, "{FF9EAA}Fire Uniform:", samdmale, sizeof(samdmale));
	                    case 2: ShowPlayerSelectionMenu(playerid, MODEL_SELECTION_SAMDFEMALE, "{FF9EAA}Fire Uniform:", samdfemale, sizeof(samdfemale));
	                }
	            }
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_LOCKERSANEW)
	{
		if(response)
		{
			switch (listitem)
			{
				case 0:
				{
					if(pData[playerid][pOnDuty] == 1)
					{
						pData[playerid][pOnDuty] = 0;
						SetPlayerColor(playerid, COLOR_WHITE);
						SetPlayerSkin(playerid, pData[playerid][pSkin]);
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s places their badge and gun in their locker.", ReturnName(playerid));
					}
					else
					{
						pData[playerid][pOnDuty] = 1;
						SetFactionColor(playerid);
						if(pData[playerid][pGender] == 1)
						{
							SetPlayerSkin(playerid, 189);
							pData[playerid][pFacSkin] = 189;
						}
						else
						{
							SetPlayerSkin(playerid, 150); //194
							pData[playerid][pFacSkin] = 150; //194
						}
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s withdraws their badge and on duty from their locker", ReturnName(playerid));
					}
				}
				case 1:
				{
					SetHealth(playerid, 100);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s telah mengambil medical kit dari locker", ReturnName(playerid));
				}
				case 2:
				{
					SetArmour(playerid, 97);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "* %s telah mengambil armour pelindung dari locker", ReturnName(playerid));
				}
				case 3:
				{
					if(pData[playerid][pOnDuty] <= 0)
						return Error(playerid, "Kamu harus On duty untuk mengambil barang!");

					ShowPlayerDialog(playerid, DIALOG_WEAPONSANEW, DIALOG_STYLE_LIST, "SAPD Weapons", "CAMERA\nSPRAYCAN\nPARACHUTE\nNITE STICK\nKNIFE\nCOLT45", "Pilih", "Batal");
				}
				case 4:
				{
					if(pData[playerid][pOnDuty] <= 0)
						return Error(playerid, "Kamu harus On duty untuk mengambil barang!");
					// switch (pData[playerid][pGender])
					// {
					// 	case 1: ShowModelSelectionMenu(playerid, SANEWMale, "Choose your skin");
					// 	case 2: ShowModelSelectionMenu(playerid, SANEWFemale, "Choose your skin");
					// }
				}
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_WEAPONSANEW)
	{
		if(response)
		{
			switch (listitem)
			{
				case 0:
				{
					GivePlayerWeaponEx(playerid, 43, 200);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s reaches inside the locker and equips a %s.", ReturnName(playerid), ReturnWeaponName(43));
				}
				case 1:
				{
					GivePlayerWeaponEx(playerid, 41, 200);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s reaches inside the locker and equips a %s.", ReturnName(playerid), ReturnWeaponName(41));
				}
				case 2:
				{
					GivePlayerWeaponEx(playerid, 46, 1);
					SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s reaches inside the locker and equips a %s.", ReturnName(playerid), ReturnWeaponName(46));
				}
				case 3:
				{
					//GivePlayerWeaponEx(playerid, 3, 200);
					//SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s reaches inside the locker and equips a %s.", ReturnName(playerid), ReturnWeaponName(3));
				}
				case 4:
				{
					//GivePlayerWeaponEx(playerid, 4, 200);
					//SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s reaches inside the locker and equips a %s.", ReturnName(playerid), ReturnWeaponName(4));
				}
				case 5:
				{
					if(pData[playerid][pFactionRank] < 3)
						return Error(playerid, "You are not allowed!");

					//GivePlayerWeaponEx(playerid, 22, 200);
					//SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s reaches inside the locker and equips a %s.", ReturnName(playerid), ReturnWeaponName(22));
				}
			}
		}
		return 1;
	}
	//--------[ DIALOG JOB ]--------
	if(dialogid == DIALOG_SERVICE)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						new Float:health, comp;
						GetVehicleHealth(pData[playerid][pMechVeh], health);
						if(health > 1000.0) health = 1000.0;
						if(health > 0.0) health *= -1;
						comp = floatround(health, floatround_round) / 10 + 100;

						if(Inventory_Count(playerid, "Component") < comp) return Error(playerid, "Your component is missing!");
						if(comp <= 0) return Error(playerid, "This vehicle can't be fixing.");
						Inventory_Remove(playerid, "Component", comp);
						Info(playerid, "Anda memperbaiki mesin kendaraan dengan "RED_E"%d component.", comp);
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("EngineFix", 7000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Memperbaiki Mesin..", 7);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pActivityTime] = 0;
						TogglePlayerControllable(playerid, 1);
						Info(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 1:
				{
					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						new panels, doors, light, tires, comp;

						GetVehicleDamageStatus(pData[playerid][pMechVeh], panels, doors, light, tires);
						new cpanels = panels / 1000000;
						new lights = light / 2;
						new pintu;
						if(doors != 0) pintu = 5;
						if(doors == 0) pintu = 0;
						comp = cpanels + lights + pintu + 20;

						if(Inventory_Count(playerid, "Component") < comp) return Error(playerid, "Your component is missing!");
						if(comp <= 0) return Error(playerid, "This vehicle can't be fixing.");
						Inventory_Remove(playerid, "Component", comp);
						Info(playerid, "Anda memperbaiki body kendaraan dengan "RED_E"%d component.", comp);
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("BodyFix", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Fixing Body", 6);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pActivityTime] = 0;
						TogglePlayerControllable(playerid, 1);
						Info(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 2:
				{
					if(IsAtMech(playerid))
					{
						if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
						if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
						{
							if(Inventory_Count(playerid, "Component") < 40) return Error(playerid, "Your component is missing!");
							ShowPlayerDialog(playerid, DIALOG_SERVICE_COLOR, DIALOG_STYLE_INPUT, "Color ID 1", "Enter the color id 1:(0 - 255)", "Next", "Close");
						}
						else
						{
							KillTimer(pData[playerid][pMechanic]);
							pData[playerid][pMechanicStatus] = 0;

							pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
							pData[playerid][pActivityTime] = 0;
							TogglePlayerControllable(playerid, 1);
							Info(playerid, "Your previous customer's vehicle is too far away.");
							return 1;
						}
					}
					else return Error(playerid, "You must in Mechanic Center Area!");
				}
				case 3:
				{
					if(IsAtMech(playerid))
					{

						if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
						if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
						{
							if(Inventory_Count(playerid, "Component") < 100) return Error(playerid, "Your component is missing!");
							ShowPlayerDialog(playerid, DIALOG_SERVICE_PAINTJOB, DIALOG_STYLE_INPUT, "Paintjob", "Enter the vehicle paintjob id:(0 - 2 | 3 - Remove paintJob)", "Paintjob", "Close");
						}
						else
						{
							KillTimer(pData[playerid][pMechanic]);
							pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
							pData[playerid][pMechanicStatus] = 0;
							pData[playerid][pActivityTime] = 0;
							HidePlayerProgressBar(playerid, pData[playerid][activitybar]);
							PlayerTextDrawHide(playerid, ActiveTD[playerid]);
							Info(playerid, "Your previous customer's vehicle is too far away.");
							return 1;
						}
					}
					else return Error(playerid, "You must in Mechanic Center Area!");
				}
				case 4:
				{
					if(IsAtMech(playerid))
					{

						if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
						if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
						{
							if(Inventory_Count(playerid, "Component") < 85) return Error(playerid, "Your component is missing!");
							ShowPlayerDialog(playerid, DIALOG_SERVICE_WHEELS, DIALOG_STYLE_LIST, "Wheels", "Offroad\nMega\nWires\nTwist\nGrove\nImport\nAtomic\nAhab\nVirtual\nAccess\nTrance\nShadow\nRimshine\nClassic\nCutter\nSwitch\nDollar", "Confirm", "back");
						}
						else
						{
							KillTimer(pData[playerid][pMechanic]);
							pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
							pData[playerid][pMechanicStatus] = 0;
							pData[playerid][pActivityTime] = 0;
							TogglePlayerControllable(playerid, 1);
							Info(playerid, "Your previous customer's vehicle is too far away.");
							return 1;
						}
					}
					else return Error(playerid, "You must in Mechanic Center Area!");
				}
				case 5:
				{
					if(IsAtMech(playerid))
					{

						if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
						if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
						{
							if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
							ShowPlayerDialog(playerid, DIALOG_SERVICE_SPOILER,DIALOG_STYLE_LIST,"Choose below","Wheel Arc. Alien Spoiler\nWheel Arc. X-Flow Spoiler\nTransfender Win Spoiler\nTransfender Fury Spoiler\nTransfender Alpha Spoiler\nTransfender Pro Spoiler\nTransfender Champ Spoiler\nTransfender Race Spoiler\nTransfender Drag Spoiler\n","Choose","back");
						}
						else
						{
							KillTimer(pData[playerid][pMechanic]);
							pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
							pData[playerid][pMechanicStatus] = 0;
							pData[playerid][pActivityTime] = 0;
							TogglePlayerControllable(playerid, 1);
							Info(playerid, "Your previous customer's vehicle is too far away.");
							return 1;
						}
					}
					else return Error(playerid, "You must in Mechanic Center Area!");
				}
				case 6:
				{
					if(IsAtMech(playerid))
					{

						if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
						if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
						{
							if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
							ShowPlayerDialog(playerid, DIALOG_SERVICE_HOODS, DIALOG_STYLE_LIST, "Hoods", "Fury\nChamp\nRace\nWorx\n", "Confirm", "back");
						}
						else
						{
							KillTimer(pData[playerid][pMechanic]);
							pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
							pData[playerid][pMechanicStatus] = 0;
							pData[playerid][pActivityTime] = 0;
							TogglePlayerControllable(playerid, 1);
							Info(playerid, "Your previous customer's vehicle is too far away.");
							return 1;
						}
					}
					else return Error(playerid, "You must in Mechanic Center Area!");
				}
				case 7:
				{
					if(IsAtMech(playerid))
					{

						if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
						if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
						{
							if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
							ShowPlayerDialog(playerid, DIALOG_SERVICE_VENTS, DIALOG_STYLE_LIST, "Vents", "Oval\nSquare\n", "Confirm", "back");
						}
						else
						{
							KillTimer(pData[playerid][pMechanic]);
							pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
							pData[playerid][pMechanicStatus] = 0;
							pData[playerid][pActivityTime] = 0;
							TogglePlayerControllable(playerid, 1);
							Info(playerid, "Your previous customer's vehicle is too far away.");
							return 1;
						}
					}
					else return Error(playerid, "You must in Mechanic Center Area!");
				}
				case 8:
				{
					if(IsAtMech(playerid))
					{

						if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
						if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
						{
							if(Inventory_Count(playerid, "Component") < 50) return Error(playerid, "Your component is missing!");
							ShowPlayerDialog(playerid, DIALOG_SERVICE_LIGHTS, DIALOG_STYLE_LIST, "Lights", "Round\nSquare\n", "Confirm", "back");
						}
						else
						{
							KillTimer(pData[playerid][pMechanic]);
							pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
							pData[playerid][pMechanicStatus] = 0;
							pData[playerid][pActivityTime] = 0;
							TogglePlayerControllable(playerid, 1);
							Info(playerid, "Your previous customer's vehicle is too far away.");
							return 1;
						}
					}
					else return Error(playerid, "You must in Mechanic Center Area!");
				}
				case 9:
				{
					if(IsAtMech(playerid))
					{

						if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
						if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
						{
							if(Inventory_Count(playerid, "Component") < 80) return Error(playerid, "Your component is missing!");
							ShowPlayerDialog(playerid, DIALOG_SERVICE_EXHAUSTS, DIALOG_STYLE_LIST, "Exhausts", "Wheel Arc. Alien exhaust\nWheel Arc. X-Flow exhaust\nLow Co. Chromer exhaust\nLow Co. Slamin exhaust\nTransfender Large exhaust\nTransfender Medium exhaust\nTransfender Small exhaust\nTransfender Twin exhaust\nTransfender Upswept exhaust", "Confirm", "back");
						}
						else
						{
							KillTimer(pData[playerid][pMechanic]);
							pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
							pData[playerid][pMechanicStatus] = 0;
							pData[playerid][pActivityTime] = 0;
							TogglePlayerControllable(playerid, 1);
							Info(playerid, "Your previous customer's vehicle is too far away.");
							return 1;
						}
					}
					else return Error(playerid, "You must in Mechanic Center Area!");
				}
				case 10:
				{
					if(IsAtMech(playerid))
					{

						if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
						if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
						{
							if(Inventory_Count(playerid, "Component") < 100) return Error(playerid, "Your component is missing!");
							ShowPlayerDialog(playerid, DIALOG_SERVICE_FRONT_BUMPERS, DIALOG_STYLE_LIST, "Front bumpers", "Wheel Arc. Alien Bumper\nWheel Arc. X-Flow Bumper\nLow co. Chromer Bumper\nLow co. Slamin Bumper", "Confirm", "back");
						}
						else
						{
							KillTimer(pData[playerid][pMechanic]);
							pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
							pData[playerid][pMechanicStatus] = 0;
							pData[playerid][pActivityTime] = 0;
							TogglePlayerControllable(playerid, 1);
							Info(playerid, "Your previous customer's vehicle is too far away.");
							return 1;
						}
					}
					else return Error(playerid, "You must in Mechanic Center Area!");
				}
				case 11:
				{
					if(IsAtMech(playerid))
					{

						if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
						if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
						{
							if(Inventory_Count(playerid, "Component") < 100) return Error(playerid, "Your component is missing!");
							ShowPlayerDialog(playerid, DIALOG_SERVICE_REAR_BUMPERS, DIALOG_STYLE_LIST, "Rear bumpers", "Wheel Arc. Alien Bumper\nWheel Arc. X-Flow Bumper\nLow co. Chromer Bumper\nLow co. Slamin Bumper", "Confirm", "back");
						}
						else
						{
							KillTimer(pData[playerid][pMechanic]);
							pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
							pData[playerid][pMechanicStatus] = 0;
							pData[playerid][pActivityTime] = 0;
							TogglePlayerControllable(playerid, 1);
							Info(playerid, "Your previous customer's vehicle is too far away.");
							return 1;
						}
					}
					else return Error(playerid, "You must in Mechanic Center Area!");
				}
				case 12:
				{
					if(IsAtMech(playerid))
					{

						if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
						if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
						{
							if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
							ShowPlayerDialog(playerid, DIALOG_SERVICE_ROOFS, DIALOG_STYLE_LIST, "Roofs", "Wheel Arc. Alien\nWheel Arc. X-Flow\nLow Co. Hardtop Roof\nLow Co. Softtop Roof\nTransfender Roof Scoop", "Confirm", "back");
						}
						else
						{
							KillTimer(pData[playerid][pMechanic]);
							pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
							pData[playerid][pMechanicStatus] = 0;
							pData[playerid][pActivityTime] = 0;
							TogglePlayerControllable(playerid, 1);
							Info(playerid, "Your previous customer's vehicle is too far away.");
							return 1;
						}
					}
					else return Error(playerid, "You must in Mechanic Center Area!");
				}
				case 13:
				{
					if(IsAtMech(playerid))
					{

						if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
						if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
						{
							if(Inventory_Count(playerid, "Component") < 90) return Error(playerid, "Your component is missing!");
							ShowPlayerDialog(playerid, DIALOG_SERVICE_SIDE_SKIRTS, DIALOG_STYLE_LIST, "Side skirts", "Wheel Arc. Alien Side Skirt\nWheel Arc. X-Flow Side Skirt\nLocos Chrome Strip\nLocos Chrome Flames\nLocos Chrome Arches \nLocos Chrome Trim\nLocos Wheelcovers\nTransfender Side Skirt", "Confirm", "back");
						}
						else
						{
							KillTimer(pData[playerid][pMechanic]);
							pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
							pData[playerid][pMechanicStatus] = 0;
							pData[playerid][pActivityTime] = 0;
							TogglePlayerControllable(playerid, 1);
							Info(playerid, "Your previous customer's vehicle is too far away.");
							return 1;
						}
					}
					else return Error(playerid, "You must in Mechanic Center Area!");
					//Info(playerid, "Side blm ada.");
				}
				case 14:
				{
					if(IsAtMech(playerid))
					{

						if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
						if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
						{
							if(Inventory_Count(playerid, "Component") < 50) return Error(playerid, "Your component is missing!");
							ShowPlayerDialog(playerid, DIALOG_SERVICE_BULLBARS, DIALOG_STYLE_LIST, "Bull bars", "Locos Chrome Grill\nLocos Chrome Bars\nLocos Chrome Lights \nLocos Chrome Bullbar", "Confirm", "back");
						}
						else
						{
							KillTimer(pData[playerid][pMechanic]);
							pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
							pData[playerid][pMechanicStatus] = 0;
							pData[playerid][pActivityTime] = 0;
							TogglePlayerControllable(playerid, 1);
							Info(playerid, "Your previous customer's vehicle is too far away.");
							return 1;
						}
					}
					else return Error(playerid, "You must in Mechanic Center Area!");
				}
				case 15:
				{
					if(IsAtMech(playerid))
					{

						pData[playerid][pMechColor1] = 1086;
						pData[playerid][pMechColor2] = 0;

						if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
						if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
						{
							if(Inventory_Count(playerid, "Component") < 150) return Error(playerid, "Your component is missing!");
							Inventory_Remove(playerid, "Component", 150);
							Info(playerid, "You modify the vehicle with "RED_E"150 component.");
							SetTimerEx("ModifCar", 9000, true, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modif Car", 9);
							PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
						}
						else
						{
							KillTimer(pData[playerid][pMechanic]);
							pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
							pData[playerid][pMechanicStatus] = 0;
							pData[playerid][pMechColor1] = 0;
							pData[playerid][pMechColor2] = 0;
							pData[playerid][pActivityTime] = 0;
							TogglePlayerControllable(playerid, 1);
							Info(playerid, "Your previous customer's vehicle is too far away.");
							return 1;
						}
					}
					else return Error(playerid, "You must in Mechanic Center Area!");
				}
				case 16:
				{
					if(IsAtMech(playerid))
					{

						pData[playerid][pMechColor1] = 1087;
						pData[playerid][pMechColor2] = 0;

						if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
						if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
						{
							if(Inventory_Count(playerid, "Component") < 150) return Error(playerid, "Your component is missing!");
							Inventory_Remove(playerid, "Component", 150);
							Info(playerid, "You modify the vehicle with "RED_E"150 component.");
							SetTimerEx("ModifCar", 10000, true, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modif Car", 10);
							PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
						}
						else
						{
							KillTimer(pData[playerid][pMechanic]);
							pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
							pData[playerid][pMechanicStatus] = 0;
							pData[playerid][pMechColor1] = 0;
							pData[playerid][pMechColor2] = 0;
							pData[playerid][pActivityTime] = 0;
							TogglePlayerControllable(playerid, 1);
							Info(playerid, "Your previous customer's vehicle is too far away.");
							return 1;
						}
					}
					else return Error(playerid, "You must in Mechanic Center Area!");
				}
				case 17:
				{
					if(IsAtMech(playerid))
					{
						pData[playerid][pMechColor1] = 1009;
						pData[playerid][pMechColor2] = 0;

						if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
						if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
						{
							if(Inventory_Count(playerid, "Component") < 250) return Error(playerid, "Your component is missing!");
							Inventory_Remove(playerid, "Component", 250);
							Info(playerid, "You modify the vehicle with "RED_E"250 component.");
							pData[playerid][pMechanicStatus] = 1;
							pData[playerid][pMechanic] = SetTimerEx("ModifCar", 9000, true, "id", playerid, pData[playerid][pMechVeh]);
							PlayerTextDrawSetString(playerid, ActiveTD[playerid], "Add Nos...");
							PlayerTextDrawShow(playerid, ActiveTD[playerid]);
							ShowPlayerProgressBar(playerid, pData[playerid][activitybar]);
							TogglePlayerControllable(playerid, 0);
							PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
						}
						else
						{
							HidePlayerProgressBar(playerid, pData[playerid][activitybar]);
							PlayerTextDrawHide(playerid, ActiveTD[playerid]);
							KillTimer(pData[playerid][pMechanic]);
							pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
							pData[playerid][pMechanicStatus] = 0;
							pData[playerid][pMechColor1] = 0;
							pData[playerid][pMechColor2] = 0;
							pData[playerid][pActivityTime] = 0;
							TogglePlayerControllable(playerid, 1);
							Info(playerid, "Your previous customer's vehicle is too far away.");
							return 1;
						}
					}
					else return Error(playerid, "You must in Mechanic Center Area!");
				}
				case 18:
				{
					if(IsAtMech(playerid))
					{

						pData[playerid][pMechColor1] = 1008;
						pData[playerid][pMechColor2] = 0;

						if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
						if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
						{
							if(Inventory_Count(playerid, "Component") < 375) return Error(playerid, "Your component is missing!");
							Inventory_Remove(playerid, "Component", 375);
							Info(playerid, "You modify the vehicle with "RED_E"375 component.");
							pData[playerid][pMechanicStatus] = 1;
							pData[playerid][pMechanic] = SetTimerEx("ModifCar", 9000, true, "id", playerid, pData[playerid][pMechVeh]);
							PlayerTextDrawSetString(playerid, ActiveTD[playerid], "Add Nos...");
							PlayerTextDrawShow(playerid, ActiveTD[playerid]);
							ShowPlayerProgressBar(playerid, pData[playerid][activitybar]);
							TogglePlayerControllable(playerid, 0);
							PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
						}
						else
						{
							HidePlayerProgressBar(playerid, pData[playerid][activitybar]);
							PlayerTextDrawHide(playerid, ActiveTD[playerid]);
							KillTimer(pData[playerid][pMechanic]);
							pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
							pData[playerid][pMechanicStatus] = 0;
							pData[playerid][pMechColor1] = 0;
							pData[playerid][pMechColor2] = 0;
							pData[playerid][pActivityTime] = 0;
							TogglePlayerControllable(playerid, 1);
							Info(playerid, "Your previous customer's vehicle is too far away.");
							return 1;
						}
					}
					else return Error(playerid, "You must in Mechanic Center Area!");
				}
				case 19:
				{
					if(IsAtMech(playerid))
					{
						pData[playerid][pMechColor1] = 1010;
						pData[playerid][pMechColor2] = 0;

						if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
						if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
						{
							if(Inventory_Count(playerid, "Component") < 500) return Error(playerid, "Your component is missing!");
							Inventory_Remove(playerid, "Component", 500);
							Info(playerid, "You modify the vehicle with "RED_E"500 component.");
							pData[playerid][pMechanicStatus] = 1;
							pData[playerid][pMechanic] = SetTimerEx("ModifCar", 9000, true, "id", playerid, pData[playerid][pMechVeh]);
							PlayerTextDrawSetString(playerid, ActiveTD[playerid], "Add Nos...");
							PlayerTextDrawShow(playerid, ActiveTD[playerid]);
							ShowPlayerProgressBar(playerid, pData[playerid][activitybar]);
							TogglePlayerControllable(playerid, 0);
							PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
						}
						else
						{
							HidePlayerProgressBar(playerid, pData[playerid][activitybar]);
							PlayerTextDrawHide(playerid, ActiveTD[playerid]);
							KillTimer(pData[playerid][pMechanic]);
							pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
							pData[playerid][pMechanicStatus] = 0;
							pData[playerid][pMechColor1] = 0;
							pData[playerid][pMechColor2] = 0;
							pData[playerid][pActivityTime] = 0;
							TogglePlayerControllable(playerid, 1);
							Info(playerid, "Your previous customer's vehicle is too far away.");
							return 1;
						}
					}
					else return Error(playerid, "You must in Mechanic Center Area!");
				}
				case 20:
				{
					if(IsAtMech(playerid))
					{
						if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
						if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
						{
							if(Inventory_Count(playerid, "Component") < 450) return Error(playerid, "Your component is missing!");
							ShowPlayerDialog(playerid, DIALOG_SERVICE_NEON,DIALOG_STYLE_LIST,"Neon","Red\nBlue\nGreen\nYellow\nPink\nWhite\nRemove","Choose","back");
						}
					}
					else return Error(playerid, "You must in Mechanic Center Area!");
				}
			}
		}
	}
	if(dialogid == DIALOG_SERVICE1)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						new Float:health, comp;
						GetVehicleHealth(pData[playerid][pMechVeh], health);
						if(health > 1000.0) health = 1000.0;
						if(health > 0.0) health *= -1;
						comp = floatround(health, floatround_round) / 10 + 100;

						if(Inventory_Count(playerid, "Component") < comp) return Error(playerid, "Your component is missing!");
						if(comp <= 0) return Error(playerid, "This vehicle can't be fixing.");
						Inventory_Remove(playerid, "Component", comp);
						Info(playerid, "Anda memperbaiki mesin kendaraan dengan "RED_E"%d component.", comp);
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("EngineFix", 7000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Memperbaiki Mesin..", 7);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						ShowProgressbar(playerid, "Fixing Engine", 5);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pActivityTime] = 0;
						TogglePlayerControllable(playerid, 1);
						Info(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 1:
				{
					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						new panels, doors, light, tires, comp;

						GetVehicleDamageStatus(pData[playerid][pMechVeh], panels, doors, light, tires);
						new cpanels = panels / 1000000;
						new lights = light / 2;
						new pintu;
						if(doors != 0) pintu = 5;
						if(doors == 0) pintu = 0;
						comp = cpanels + lights + pintu + 20;

						if(Inventory_Count(playerid, "Component") < comp) return Error(playerid, "Your component is missing!");
						if(comp <= 0) return Error(playerid, "This vehicle can't be fixing.");
						Inventory_Remove(playerid, "Component", comp);
						Info(playerid, "Anda memperbaiki body kendaraan dengan "RED_E"%d component.", comp);
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("BodyFix", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Fixing Body", 5);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pActivityTime] = 0;
						TogglePlayerControllable(playerid, 1);
						Info(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 2:
				{
					if(IsAtMech(playerid))
					{
						if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
						if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
						{
							if(Inventory_Count(playerid, "Component") < 40) return Error(playerid, "Your component is missing!");
							ShowPlayerDialog(playerid, DIALOG_SERVICE_COLOR, DIALOG_STYLE_INPUT, "Color ID 1", "Enter the color id 1:(0 - 255)", "Next", "Close");
						}
						else
						{
							KillTimer(pData[playerid][pMechanic]);
							pData[playerid][pMechanicStatus] = 0;

							pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
							pData[playerid][pActivityTime] = 0;
							TogglePlayerControllable(playerid, 1);
							Info(playerid, "Your previous customer's vehicle is too far away.");
							return 1;
						}
					}
					else return Error(playerid, "You must in Mechanic Center Area!");
				}
			}
		}
	}
	if(dialogid == DIALOG_SERVICE_COLOR)
	{
		if(response)
		{
			pData[playerid][pMechColor1] = floatround(strval(inputtext));

			if(pData[playerid][pMechColor1] < 0 || pData[playerid][pMechColor1] > 255)
				return ShowPlayerDialog(playerid, DIALOG_SERVICE_COLOR, DIALOG_STYLE_INPUT, "Color ID 1", "Enter the color id 1:(0 - 255)", "Next", "Close");

			ShowPlayerDialog(playerid, DIALOG_SERVICE_COLOR2, DIALOG_STYLE_INPUT, "Color ID 2", "Enter the color id 2:(0 - 255)", "Next", "Close");
		}
		return 1;
	}
	if(dialogid == DIALOG_SERVICE_COLOR2)
	{
		if(response)
		{
			pData[playerid][pMechColor2] = floatround(strval(inputtext));

			if(pData[playerid][pMechColor2] < 0 || pData[playerid][pMechColor2] > 255)
				return ShowPlayerDialog(playerid, DIALOG_SERVICE_COLOR2, DIALOG_STYLE_INPUT, "Color ID 2", "Enter the color id 2:(0 - 255)", "Next", "Close");

			if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
			if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
			{
				if(Inventory_Count(playerid, "Component") < 30) return Error(playerid, "Your component is missing!");
				Inventory_Remove(playerid, "Component", 30);
				Info(playerid, "Anda mengganti warna kendaraan dengan "RED_E"30 component.");
				pData[playerid][pMechanicStatus] = 1;
				pData[playerid][pMechanic] = SetTimerEx("SprayCar", 2500, false, "id", playerid, pData[playerid][pMechVeh]);
				ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
				PlayerTextDrawSetString(playerid, ActiveTD[playerid], "SprayCar Car...");
				PlayerTextDrawShow(playerid, ActiveTD[playerid]);
				ShowPlayerProgressBar(playerid, pData[playerid][activitybar]);
				TogglePlayerControllable(playerid, 0);
			}
			else
			{
				KillTimer(pData[playerid][pMechanic]);
				pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
				pData[playerid][pMechanicStatus] = 0;
				pData[playerid][pMechColor1] = 0;
				pData[playerid][pMechColor2] = 0;
				pData[playerid][pActivityTime] = 0;
				TogglePlayerControllable(playerid, 1);
				Info(playerid, "Your previous customer's vehicle is too far away.");
				return 1;
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_SERVICE_PAINTJOB)
	{
		if(response)
		{
			pData[playerid][pMechColor1] = floatround(strval(inputtext));

			if(pData[playerid][pMechColor1] < 0 || pData[playerid][pMechColor1] > 3)
				return ShowPlayerDialog(playerid, DIALOG_SERVICE_PAINTJOB, DIALOG_STYLE_INPUT, "Paintjob", "Enter the vehicle paintjob id:(0 - 2 | 3 - Remove paintJob)", "Paintjob", "Close");

			if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
			if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
			{
				if(Inventory_Count(playerid, "Component") < 50) return Error(playerid, "Your component is missing!");
				Inventory_Remove(playerid, "Component", 50);
				Info(playerid, "Anda mengganti paintjob kendaraan dengan "RED_E"50 component.");
				pData[playerid][pMechanicStatus] = 1;
				pData[playerid][pMechanic] = SetTimerEx("PaintjobCar", 3000, false, "id", playerid, pData[playerid][pMechVeh]);
				ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
				PlayerTextDrawSetString(playerid, ActiveTD[playerid], "Painting Car...");
				PlayerTextDrawShow(playerid, ActiveTD[playerid]);
				ShowPlayerProgressBar(playerid, pData[playerid][activitybar]);
				TogglePlayerControllable(playerid, 0);
			}
			else
			{
				KillTimer(pData[playerid][pMechanic]);
				HidePlayerProgressBar(playerid, pData[playerid][activitybar]);
				PlayerTextDrawHide(playerid, ActiveTD[playerid]);
				pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
				pData[playerid][pMechanicStatus] = 0;
				pData[playerid][pMechColor1] = 0;
				pData[playerid][pMechColor2] = 0;
				pData[playerid][pActivityTime] = 0;
				TogglePlayerControllable(playerid, 1);
				InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
				return 1;
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_SERVICE_WHEELS)
	{
		if(response)
		{
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			switch(listitem)
			{
				case 0:
				{
					pData[playerid][pMechColor1] = 1025;
					pData[playerid][pMechColor2] = 0;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 60) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 60);
						Info(playerid, "You modify the vehicle with "RED_E"60 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						TogglePlayerControllable(playerid, 0);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						TogglePlayerControllable(playerid, 1);
						Info(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 1:
				{
					pData[playerid][pMechColor1] = 1074;
					pData[playerid][pMechColor2] = 0;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 60) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 60);
						Info(playerid, "You modify the vehicle with "RED_E"60 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						TogglePlayerControllable(playerid, 0);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						TogglePlayerControllable(playerid, 1);
						Info(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 2:
				{
					pData[playerid][pMechColor1] = 1076;
					pData[playerid][pMechColor2] = 0;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 60) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 60);
						Info(playerid, "You modify the vehicle with "RED_E"60 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						TogglePlayerControllable(playerid, 0);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						TogglePlayerControllable(playerid, 1);
						Info(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 3:
				{
					pData[playerid][pMechColor1] = 1078;
					pData[playerid][pMechColor2] = 0;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 60) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 60);
						Info(playerid, "You modify the vehicle with "RED_E"60 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						TogglePlayerControllable(playerid, 0);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						TogglePlayerControllable(playerid, 1);
						Info(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 4:
				{
					pData[playerid][pMechColor1] = 1081;
					pData[playerid][pMechColor2] = 0;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 60) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 60);
						Info(playerid, "You modify the vehicle with "RED_E"60 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						TogglePlayerControllable(playerid, 0);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						TogglePlayerControllable(playerid, 1);
						Info(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 5:
				{
					pData[playerid][pMechColor1] = 1082;
					pData[playerid][pMechColor2] = 0;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 60) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 60);
						Info(playerid, "You modify the vehicle with "RED_E"60 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						TogglePlayerControllable(playerid, 0);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						TogglePlayerControllable(playerid, 1);
						Info(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 6:
				{
					pData[playerid][pMechColor1] = 1085;
					pData[playerid][pMechColor2] = 0;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 60) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 60);
						Info(playerid, "You modify the vehicle with "RED_E"60 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						TogglePlayerControllable(playerid, 0);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						TogglePlayerControllable(playerid, 1);
						Info(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 7:
				{
					pData[playerid][pMechColor1] = 1096;
					pData[playerid][pMechColor2] = 0;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 60) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 60);
						Info(playerid, "You modify the vehicle with "RED_E"60 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						TogglePlayerControllable(playerid, 0);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						TogglePlayerControllable(playerid, 1);
						Info(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 8:
				{
					pData[playerid][pMechColor1] = 1097;
					pData[playerid][pMechColor2] = 0;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 60) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 60);
						Info(playerid, "You modify the vehicle with "RED_E"60 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						TogglePlayerControllable(playerid, 0);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						TogglePlayerControllable(playerid, 1);
						Info(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 9:
				{
					pData[playerid][pMechColor1] = 1098;
					pData[playerid][pMechColor2] = 0;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 60) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 60);
						Info(playerid, "You modify the vehicle with "RED_E"60 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						TogglePlayerControllable(playerid, 0);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						TogglePlayerControllable(playerid, 1);
						Info(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 10:
				{
					pData[playerid][pMechColor1] = 1084;
					pData[playerid][pMechColor2] = 0;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 60) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 60);
						Info(playerid, "You modify the vehicle with "RED_E"60 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						TogglePlayerControllable(playerid, 0);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						TogglePlayerControllable(playerid, 1);
						Info(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 11:
				{
					pData[playerid][pMechColor1] = 1073;
					pData[playerid][pMechColor2] = 0;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 60) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 60);
						Info(playerid, "You modify the vehicle with "RED_E"60 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						TogglePlayerControllable(playerid, 0);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						TogglePlayerControllable(playerid, 1);
						Info(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 12:
				{
					pData[playerid][pMechColor1] = 1075;
					pData[playerid][pMechColor2] = 0;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 60) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 60);
						Info(playerid, "You modify the vehicle with "RED_E"60 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						TogglePlayerControllable(playerid, 0);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						TogglePlayerControllable(playerid, 1);
						Info(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 13:
				{
					pData[playerid][pMechColor1] = 1077;
					pData[playerid][pMechColor2] = 0;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 60) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 60);
						Info(playerid, "You modify the vehicle with "RED_E"60 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						TogglePlayerControllable(playerid, 0);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						TogglePlayerControllable(playerid, 1);
						Info(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 14:
				{
					pData[playerid][pMechColor1] = 1079;
					pData[playerid][pMechColor2] = 0;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 60) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 60);
						Info(playerid, "You modify the vehicle with "RED_E"60 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						TogglePlayerControllable(playerid, 0);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						TogglePlayerControllable(playerid, 1);
						Info(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 15:
				{
					pData[playerid][pMechColor1] = 1080;
					pData[playerid][pMechColor2] = 0;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 60) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 60);
						Info(playerid, "You modify the vehicle with "RED_E"60 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						TogglePlayerControllable(playerid, 0);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						TogglePlayerControllable(playerid, 1);
						Info(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 16:
				{
					pData[playerid][pMechColor1] = 1083;
					pData[playerid][pMechColor2] = 0;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 60) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 60);
						Info(playerid, "You modify the vehicle with "RED_E"60 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						TogglePlayerControllable(playerid, 0);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						TogglePlayerControllable(playerid, 1);
						Info(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_SERVICE_SPOILER)
	{

		if(response)
		{
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			switch(listitem)
			{
				case 0:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 562 ||
						VehicleModel == 565 ||
						VehicleModel == 559 ||
						VehicleModel == 561 ||
						VehicleModel == 558 ||
						VehicleModel == 560)
						{
							if(VehicleModel == 562)
							{
								pData[playerid][pMechColor1] = 1147;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 565)
							{
								pData[playerid][pMechColor1] = 1049;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 559)
							{
								pData[playerid][pMechColor1] = 1162;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 561)
							{
								pData[playerid][pMechColor1] = 1058;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 558)
							{
								pData[playerid][pMechColor1] = 1164;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 560)
							{
								pData[playerid][pMechColor1] = 1138;
								pData[playerid][pMechColor2] = 0;
							}
							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 1:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 562 ||
						VehicleModel == 565 ||
						VehicleModel == 559 ||
						VehicleModel == 561 ||
						VehicleModel == 558 ||
						VehicleModel == 560)
						{
							if(VehicleModel == 562)
							{
								pData[playerid][pMechColor1] = 1146;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 565)
							{
								pData[playerid][pMechColor1] = 1050;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 559)
							{
								pData[playerid][pMechColor1] = 1158;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 561)
							{
								pData[playerid][pMechColor1] = 1060;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 558)
							{
								pData[playerid][pMechColor1] = 1163;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 560)
							{
								pData[playerid][pMechColor1] = 1139;
								pData[playerid][pMechColor2] = 0;
							}
							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 2:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 401 ||
						VehicleModel == 518 ||
						VehicleModel == 527 ||
						VehicleModel == 415 ||
						VehicleModel == 546 ||
						VehicleModel == 603 ||
						VehicleModel == 426 ||
						VehicleModel == 436 ||
						VehicleModel == 405 ||
						VehicleModel == 477 ||
						VehicleModel == 580 ||
						VehicleModel == 550 ||
						VehicleModel == 549)
						{

							pData[playerid][pMechColor1] = 1001;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 3:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 518 ||
						VehicleModel == 415 ||
						VehicleModel == 546 ||
						VehicleModel == 517 ||
						VehicleModel == 603 ||
						VehicleModel == 405 ||
						VehicleModel == 477 ||
						VehicleModel == 580 ||
						VehicleModel == 550 ||
						VehicleModel == 549)
						{

							pData[playerid][pMechColor1] = 1023;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 4:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 518 ||
						VehicleModel == 415 ||
						VehicleModel == 401 ||
						VehicleModel == 517 ||
						VehicleModel == 426 ||
						VehicleModel == 436 ||
						VehicleModel == 477 ||
						VehicleModel == 547 ||
						VehicleModel == 550 ||
						VehicleModel == 549)
						{

							pData[playerid][pMechColor1] = 1003;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 5:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 589 ||
						VehicleModel == 492 ||
						VehicleModel == 547 ||
						VehicleModel == 405)
						{

							pData[playerid][pMechColor1] = 1000;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 6:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 527 ||
						VehicleModel == 542 ||
						VehicleModel == 405)
						{

							pData[playerid][pMechColor1] = 1014;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 7:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 527 ||
						VehicleModel == 542)
						{

							pData[playerid][pMechColor1] = 1015;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 8:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 546 ||
						VehicleModel == 517)
						{

							pData[playerid][pMechColor1] = 1002;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
			}
		}
	}
	if(dialogid == DIALOG_SERVICE_HOODS)
	{
		if(response)
		{
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			switch(listitem)
			{
				case 0:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(
						VehicleModel == 401 ||
						VehicleModel == 518 ||
						VehicleModel == 589 ||
						VehicleModel == 492 ||
						VehicleModel == 426 ||
						VehicleModel == 550)
						{

							pData[playerid][pMechColor1] = 1005;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
				case 1:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(
						VehicleModel == 401 ||
						VehicleModel == 402 ||
						VehicleModel == 546 ||
						VehicleModel == 426 ||
						VehicleModel == 550)
						{

							pData[playerid][pMechColor1] = 1004;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 2:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 401)
						{

							pData[playerid][pMechColor1] = 1011;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 3:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 549)
						{

							pData[playerid][pMechColor1] = 1012;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_SERVICE_VENTS)
	{
		PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 401 ||
						VehicleModel == 518 ||
						VehicleModel == 546 ||
						VehicleModel == 517 ||
						VehicleModel == 603 ||
						VehicleModel == 547 ||
						VehicleModel == 439 ||
						VehicleModel == 550 ||
						VehicleModel == 549)
						{

							pData[playerid][pMechColor1] = 1142;
							pData[playerid][pMechColor2] = 1143;

							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 1:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 401 ||
						VehicleModel == 518 ||
						VehicleModel == 589 ||
						VehicleModel == 546 ||
						VehicleModel == 517 ||
						VehicleModel == 603 ||
						VehicleModel == 439 ||
						VehicleModel == 550 ||
						VehicleModel == 549)
						{

							pData[playerid][pMechColor1] = 1144;
							pData[playerid][pMechColor2] = 1145;

							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}
				}
			}
		}
	}
	if(dialogid == DIALOG_SERVICE_LIGHTS)
	{
		PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 401 ||
						VehicleModel == 518 ||
						VehicleModel == 589 ||
						VehicleModel == 400 ||
						VehicleModel == 436 ||
						VehicleModel == 439)
						{

							pData[playerid][pMechColor1] = 1013;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 1:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 589 ||
						VehicleModel == 603 ||
						VehicleModel == 400)
						{

							pData[playerid][pMechColor1] = 1024;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_SERVICE_EXHAUSTS)
	{
		if(response)
		{
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			switch(listitem)
			{
				case 0:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 80) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 562 ||
						VehicleModel == 565 ||
						VehicleModel == 559 ||
						VehicleModel == 558 ||
						VehicleModel == 561 ||
						VehicleModel == 560)
						{
							if(VehicleModel == 562)
							{
								pData[playerid][pMechColor1] = 1034;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 565)
							{
								pData[playerid][pMechColor1] = 1046;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 559)
							{
								pData[playerid][pMechColor1] = 1065;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 561)
							{
								pData[playerid][pMechColor1] = 1064;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 560)
							{
								pData[playerid][pMechColor1] = 1028;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 558)
							{
								pData[playerid][pMechColor1] = 1089;
								pData[playerid][pMechColor2] = 0;
							}
							Inventory_Remove(playerid, "Component", 80);
							Info(playerid, "You modify the vehicle with "RED_E"80 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 1:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 80) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 562 ||
						VehicleModel == 565 ||
						VehicleModel == 559 ||
						VehicleModel == 558 ||
						VehicleModel == 561 ||
						VehicleModel == 560)
						{
							if(VehicleModel == 562)
							{
								pData[playerid][pMechColor1] = 1037;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 565)
							{
								pData[playerid][pMechColor1] = 1045;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 559)
							{
								pData[playerid][pMechColor1] = 1066;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 561)
							{
								pData[playerid][pMechColor1] = 1059;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 560)
							{
								pData[playerid][pMechColor1] = 1029;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 558)
							{
								pData[playerid][pMechColor1] = 1092;
								pData[playerid][pMechColor2] = 0;
							}
							Inventory_Remove(playerid, "Component", 80);
							Info(playerid, "You modify the vehicle with "RED_E"80 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 2:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 80) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 575 ||
						VehicleModel == 534 ||
						VehicleModel == 567 ||
						VehicleModel == 536 ||
						VehicleModel == 576 ||
						VehicleModel == 535)
						{
							if(VehicleModel == 575)
							{
								pData[playerid][pMechColor1] = 1044;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 534)
							{
								pData[playerid][pMechColor1] = 1126;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 567)
							{
								pData[playerid][pMechColor1] = 1129;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 536)
							{
								pData[playerid][pMechColor1] = 1104;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 576)
							{
								pData[playerid][pMechColor1] = 1113;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 535)
							{
								pData[playerid][pMechColor1] = 1136;
								pData[playerid][pMechColor2] = 0;
							}
							Inventory_Remove(playerid, "Component", 80);
							Info(playerid, "You modify the vehicle with "RED_E"80 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 3:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 80) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 575 ||
						VehicleModel == 534 ||
						VehicleModel == 567 ||
						VehicleModel == 536 ||
						VehicleModel == 576 ||
						VehicleModel == 535)
						{
							if(VehicleModel == 575)
							{
								pData[playerid][pMechColor1] = 1043;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 534)
							{
								pData[playerid][pMechColor1] = 1127;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 567)
							{
								pData[playerid][pMechColor1] = 1132;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 536)
							{
								pData[playerid][pMechColor1] = 1105;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 576)
							{
								pData[playerid][pMechColor1] = 1135;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 535)
							{
								pData[playerid][pMechColor1] = 1114;
								pData[playerid][pMechColor2] = 0;
							}
							Inventory_Remove(playerid, "Component", 80);
							Info(playerid, "You modify the vehicle with "RED_E"80 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 4:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 80) return Error(playerid, "Your component is missing!");
						if(
						VehicleModel == 401 ||
						VehicleModel == 518 ||
						VehicleModel == 527 ||
						VehicleModel == 542 ||
						VehicleModel == 589 ||
						VehicleModel == 400 ||
						VehicleModel == 517 ||
						VehicleModel == 603 ||
						VehicleModel == 426 ||
						VehicleModel == 547 ||
						VehicleModel == 405 ||
						VehicleModel == 580 ||
						VehicleModel == 550 ||
						VehicleModel == 549 ||
						VehicleModel == 477)
						{

							pData[playerid][pMechColor1] = 1020;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 80);
							Info(playerid, "You modify the vehicle with "RED_E"80 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 5:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 80) return Error(playerid, "Your component is missing!");
						if(
						VehicleModel == 527 ||
						VehicleModel == 542 ||
						VehicleModel == 400 ||
						VehicleModel == 426 ||
						VehicleModel == 436 ||
						VehicleModel == 547 ||
						VehicleModel == 405 ||
						VehicleModel == 477)
						{

							pData[playerid][pMechColor1] = 1021;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 80);
							Info(playerid, "You modify the vehicle with "RED_E"80 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 6:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 80) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 436)
						{

							pData[playerid][pMechColor1] = 1022;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 80);
							Info(playerid, "You modify the vehicle with "RED_E"80 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 7:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 80) return Error(playerid, "Your component is missing!");
						if(
						VehicleModel == 518 ||
						VehicleModel == 415 ||
						VehicleModel == 542 ||
						VehicleModel == 546 ||
						VehicleModel == 400 ||
						VehicleModel == 517 ||
						VehicleModel == 603 ||
						VehicleModel == 426 ||
						VehicleModel == 436 ||
						VehicleModel == 547 ||
						VehicleModel == 405 ||
						VehicleModel == 550 ||
						VehicleModel == 549 ||
						VehicleModel == 477)
						{

							pData[playerid][pMechColor1] = 1019;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 80);
							Info(playerid, "You modify the vehicle with "RED_E"80 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 8:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 80) return Error(playerid, "Your component is missing!");
						if(
						VehicleModel == 401 ||
						VehicleModel == 518 ||
						VehicleModel == 415 ||
						VehicleModel == 542 ||
						VehicleModel == 546 ||
						VehicleModel == 400 ||
						VehicleModel == 517 ||
						VehicleModel == 603 ||
						VehicleModel == 426 ||
						VehicleModel == 415 ||
						VehicleModel == 547 ||
						VehicleModel == 405 ||
						VehicleModel == 550 ||
						VehicleModel == 549 ||
						VehicleModel == 477)
						{

							pData[playerid][pMechColor1] = 1018;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 80);
							Info(playerid, "You modify the vehicle with "RED_E"80 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_SERVICE_FRONT_BUMPERS)
	{
		if(response)
		{
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			switch(listitem)
			{
				case 0:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 100) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 562 ||
						VehicleModel == 565 ||
						VehicleModel == 559 ||
						VehicleModel == 561 ||
						VehicleModel == 558 ||
						VehicleModel == 560)
						{
							if(VehicleModel == 562)
							{
								pData[playerid][pMechColor1] = 1171;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 565)
							{
								pData[playerid][pMechColor1] = 1153;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 559)
							{
								pData[playerid][pMechColor1] = 1160;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 561)
							{
								pData[playerid][pMechColor1] = 1155;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 558)
							{
								pData[playerid][pMechColor1] = 1166;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 560)
							{
								pData[playerid][pMechColor1] = 1169;
								pData[playerid][pMechColor2] = 0;
							}

							Inventory_Remove(playerid, "Component", 100);
							Info(playerid, "You modify the vehicle with "RED_E"100 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 1:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 100) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 562 ||
						VehicleModel == 565 ||
						VehicleModel == 559 ||
						VehicleModel == 561 ||
						VehicleModel == 558 ||
						VehicleModel == 560)
						{
							if(VehicleModel == 562)
							{
								pData[playerid][pMechColor1] = 1172;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 565)
							{
								pData[playerid][pMechColor1] = 1152;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 559)
							{
								pData[playerid][pMechColor1] = 1173;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 561)
							{
								pData[playerid][pMechColor1] = 1157;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 558)
							{
								pData[playerid][pMechColor1] = 1165;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 560)
							{
								pData[playerid][pMechColor1] = 1170;
								pData[playerid][pMechColor2] = 0;
							}

							Inventory_Remove(playerid, "Component", 100);
							Info(playerid, "You modify the vehicle with "RED_E"100 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 2:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 100) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 575 ||
						VehicleModel == 534 ||
						VehicleModel == 567 ||
						VehicleModel == 536 ||
						VehicleModel == 576 ||
						VehicleModel == 535)
						{
							if(VehicleModel == 575)
							{
								pData[playerid][pMechColor1] = 1174;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 534)
							{
								pData[playerid][pMechColor1] = 1179;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 567)
							{
								pData[playerid][pMechColor1] = 1189;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 536)
							{
								pData[playerid][pMechColor1] = 1182;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 576)
							{
								pData[playerid][pMechColor1] = 1191;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 535)
							{
								pData[playerid][pMechColor1] = 1115;
								pData[playerid][pMechColor2] = 0;
							}

							Inventory_Remove(playerid, "Component", 100);
							Info(playerid, "You modify the vehicle with "RED_E"100 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 3:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 100) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 575 ||
						VehicleModel == 534 ||
						VehicleModel == 567 ||
						VehicleModel == 536 ||
						VehicleModel == 576 ||
						VehicleModel == 535)
						{
							if(VehicleModel == 575)
							{
								pData[playerid][pMechColor1] = 1175;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 534)
							{
								pData[playerid][pMechColor1] = 1185;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 567)
							{
								pData[playerid][pMechColor1] = 1188;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 536)
							{
								pData[playerid][pMechColor1] = 1181;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 576)
							{
								pData[playerid][pMechColor1] = 1190;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 535)
							{
								pData[playerid][pMechColor1] = 1116;
								pData[playerid][pMechColor2] = 0;
							}

							Inventory_Remove(playerid, "Component", 100);
							Info(playerid, "You modify the vehicle with "RED_E"100 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_SERVICE_REAR_BUMPERS)
	{
		if(response)
		{
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			switch(listitem)
			{
				case 0:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 100) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 562 ||
						VehicleModel == 565 ||
						VehicleModel == 559 ||
						VehicleModel == 561 ||
						VehicleModel == 558 ||
						VehicleModel == 560)
						{
							if(VehicleModel == 562)
							{
								pData[playerid][pMechColor1] = 1149;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 565)
							{
								pData[playerid][pMechColor1] = 1150;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 559)
							{
								pData[playerid][pMechColor1] = 1159;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 561)
							{
								pData[playerid][pMechColor1] = 1154;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 558)
							{
								pData[playerid][pMechColor1] = 1168;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 560)
							{
								pData[playerid][pMechColor1] = 1141;
								pData[playerid][pMechColor2] = 0;
							}

							Inventory_Remove(playerid, "Component", 100);
							Info(playerid, "You modify the vehicle with "RED_E"100 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 1:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 100) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 562 ||
						VehicleModel == 565 ||
						VehicleModel == 559 ||
						VehicleModel == 561 ||
						VehicleModel == 558 ||
						VehicleModel == 560)
						{
							if(VehicleModel == 562)
							{
								pData[playerid][pMechColor1] = 1148;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 565)
							{
								pData[playerid][pMechColor1] = 1151;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 559)
							{
								pData[playerid][pMechColor1] = 1161;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 561)
							{
								pData[playerid][pMechColor1] = 1156;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 558)
							{
								pData[playerid][pMechColor1] = 1167;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 560)
							{
								pData[playerid][pMechColor1] = 1140;
								pData[playerid][pMechColor2] = 0;
							}

							Inventory_Remove(playerid, "Component", 100);
							Info(playerid, "You modify the vehicle with "RED_E"100 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 2:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 100) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 575 ||
						VehicleModel == 534 ||
						VehicleModel == 567 ||
						VehicleModel == 536 ||
						VehicleModel == 576 ||
						VehicleModel == 535)
						{
							if(VehicleModel == 575)
							{
								pData[playerid][pMechColor1] = 1176;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 534)
							{
								pData[playerid][pMechColor1] = 1180;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 567)
							{
								pData[playerid][pMechColor1] = 1187;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 536)
							{
								pData[playerid][pMechColor1] = 1184;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 576)
							{
								pData[playerid][pMechColor1] = 1192;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 535)
							{
								pData[playerid][pMechColor1] = 1109;
								pData[playerid][pMechColor2] = 0;
							}

							Inventory_Remove(playerid, "Component", 100);
							Info(playerid, "You modify the vehicle with "RED_E"100 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 3:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 100) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 575 ||
						VehicleModel == 534 ||
						VehicleModel == 567 ||
						VehicleModel == 536 ||
						VehicleModel == 576 ||
						VehicleModel == 535)
						{
							if(VehicleModel == 575)
							{
								pData[playerid][pMechColor1] = 1177;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 534)
							{
								pData[playerid][pMechColor1] = 1178;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 567)
							{
								pData[playerid][pMechColor1] = 1186;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 536)
							{
								pData[playerid][pMechColor1] = 1183;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 576)
							{
								pData[playerid][pMechColor1] = 1193;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 535)
							{
								pData[playerid][pMechColor1] = 1110;
								pData[playerid][pMechColor2] = 0;
							}

							Inventory_Remove(playerid, "Component", 100);
							Info(playerid, "You modify the vehicle with "RED_E"100 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_SERVICE_ROOFS)
	{
		if(response)
		{
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			switch(listitem)
			{
				case 0:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 562 ||
						VehicleModel == 565 ||
						VehicleModel == 559 ||
						VehicleModel == 561 ||
						VehicleModel == 558 ||
						VehicleModel == 560)
						{
							if(VehicleModel == 562)
							{
								pData[playerid][pMechColor1] = 1038;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 565)
							{
								pData[playerid][pMechColor1] = 1054;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 559)
							{
								pData[playerid][pMechColor1] = 1067;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 561)
							{
								pData[playerid][pMechColor1] = 1055;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 558)
							{
								pData[playerid][pMechColor1] = 1088;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 560)
							{
								pData[playerid][pMechColor1] = 1032;
								pData[playerid][pMechColor2] = 0;
							}

							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 1:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 562 ||
						VehicleModel == 565 ||
						VehicleModel == 559 ||
						VehicleModel == 561 ||
						VehicleModel == 558 ||
						VehicleModel == 560)
						{
							if(VehicleModel == 562)
							{
								pData[playerid][pMechColor1] = 1038;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 565)
							{
								pData[playerid][pMechColor1] = 1053;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 559)
							{
								pData[playerid][pMechColor1] = 1068;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 561)
							{
								pData[playerid][pMechColor1] = 1061;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 558)
							{
								pData[playerid][pMechColor1] = 1091;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 560)
							{
								pData[playerid][pMechColor1] = 1033;
								pData[playerid][pMechColor2] = 0;
							}

							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 2:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 567 ||
						VehicleModel == 536)
						{
							if(VehicleModel == 567)
							{
								pData[playerid][pMechColor1] = 1130;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 536)
							{
								pData[playerid][pMechColor1] = 1128;
								pData[playerid][pMechColor2] = 0;
							}

							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 3:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(VehicleModel == 567 ||
						VehicleModel == 536)
						{
							if(VehicleModel == 567)
							{
								pData[playerid][pMechColor1] = 1131;
								pData[playerid][pMechColor2] = 0;
							}
							if(VehicleModel == 536)
							{
								pData[playerid][pMechColor1] = 1103;
								pData[playerid][pMechColor2] = 0;
							}

							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 4:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 70) return Error(playerid, "Your component is missing!");
						if(
						VehicleModel == 401 ||
						VehicleModel == 518 ||
						VehicleModel == 589 ||
						VehicleModel == 492 ||
						VehicleModel == 546 ||
						VehicleModel == 603 ||
						VehicleModel == 426 ||
						VehicleModel == 436 ||
						VehicleModel == 580 ||
						VehicleModel == 550 ||
						VehicleModel == 477)
						{

							pData[playerid][pMechColor1] = 1006;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 70);
							Info(playerid, "You modify the vehicle with "RED_E"70 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_SERVICE_SIDE_SKIRTS)
	{
		if(response)
		{
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			switch(listitem)
			{
				case 0:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 90) return Error(playerid, "Your component is missing!");

						if(VehicleModel == 562 ||
						VehicleModel == 565 ||
						VehicleModel == 559 ||
						VehicleModel == 561 ||
						VehicleModel == 558 ||
						VehicleModel == 560)
						{
							if(VehicleModel == 562)
							{
								pData[playerid][pMechColor1] = 1036;
								pData[playerid][pMechColor2] = 1040;
							}
							if(VehicleModel == 565)
							{
								pData[playerid][pMechColor1] = 1047;
								pData[playerid][pMechColor2] = 1051;
							}
							if(VehicleModel == 559)
							{
								pData[playerid][pMechColor1] = 1069;
								pData[playerid][pMechColor2] = 1071;
							}
							if(VehicleModel == 561)
							{
								pData[playerid][pMechColor1] = 1056;
								pData[playerid][pMechColor2] = 1062;
							}
							if(VehicleModel == 558)
							{
								pData[playerid][pMechColor1] = 1090;
								pData[playerid][pMechColor2] = 1094;
							}
							if(VehicleModel == 560)
							{
								pData[playerid][pMechColor1] = 1026;
								pData[playerid][pMechColor2] = 1027;
							}

							Inventory_Remove(playerid, "Component", 90);
							Info(playerid, "You modify the vehicle with "RED_E"90 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 1:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 90) return Error(playerid, "Your component is missing!");

						if(VehicleModel == 562 ||
						VehicleModel == 565 ||
						VehicleModel == 559 ||
						VehicleModel == 561 ||
						VehicleModel == 558 ||
						VehicleModel == 560)
						{
							if(VehicleModel == 562)
							{
								pData[playerid][pMechColor1] = 1039;
								pData[playerid][pMechColor2] = 1041;
							}
							if(VehicleModel == 565)
							{
								pData[playerid][pMechColor1] = 1048;
								pData[playerid][pMechColor2] = 1052;
							}
							if(VehicleModel == 559)
							{
								pData[playerid][pMechColor1] = 1070;
								pData[playerid][pMechColor2] = 1072;
							}
							if(VehicleModel == 561)
							{
								pData[playerid][pMechColor1] = 1057;
								pData[playerid][pMechColor2] = 1063;
							}
							if(VehicleModel == 558)
							{
								pData[playerid][pMechColor1] = 1093;
								pData[playerid][pMechColor2] = 1095;
							}
							if(VehicleModel == 560)
							{
								pData[playerid][pMechColor1] = 1031;
								pData[playerid][pMechColor2] = 1030;
							}

							Inventory_Remove(playerid, "Component", 90);
							Info(playerid, "You modify the vehicle with "RED_E"90 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 2:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 90) return Error(playerid, "Your component is missing!");

						if(VehicleModel == 575 ||
						VehicleModel == 536 ||
						VehicleModel == 576 ||
						VehicleModel == 567)
						{
							if(VehicleModel == 575)
							{
								pData[playerid][pMechColor1] = 1042;
								pData[playerid][pMechColor2] = 1099;
							}
							if(VehicleModel == 536)
							{
								pData[playerid][pMechColor1] = 1108;
								pData[playerid][pMechColor2] = 1107;
							}
							if(VehicleModel == 576)
							{
								pData[playerid][pMechColor1] = 1134;
								pData[playerid][pMechColor2] = 1137;
							}
							if(VehicleModel == 567)
							{
								pData[playerid][pMechColor1] = 1102;
								pData[playerid][pMechColor2] = 1133;
							}

							Inventory_Remove(playerid, "Component", 90);
							Info(playerid, "You modify the vehicle with "RED_E"90 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 3:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 90) return Error(playerid, "Your component is missing!");

						if(VehicleModel == 534)
						{

							pData[playerid][pMechColor1] = 1102;
							pData[playerid][pMechColor2] = 1101;

							Inventory_Remove(playerid, "Component", 90);
							Info(playerid, "You modify the vehicle with "RED_E"90 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 4:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 90) return Error(playerid, "Your component is missing!");

						if(VehicleModel == 534)
						{

							pData[playerid][pMechColor1] = 1106;
							pData[playerid][pMechColor2] = 1124;

							Inventory_Remove(playerid, "Component", 90);
							Info(playerid, "You modify the vehicle with "RED_E"90 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 5:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 90) return Error(playerid, "Your component is missing!");

						if(VehicleModel == 535)
						{

							pData[playerid][pMechColor1] = 1118;
							pData[playerid][pMechColor2] = 1120;

							Inventory_Remove(playerid, "Component", 90);
							Info(playerid, "You modify the vehicle with "RED_E"90 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 6:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 90) return Error(playerid, "Your component is missing!");

						if(VehicleModel == 535)
						{

							pData[playerid][pMechColor1] = 1119;
							pData[playerid][pMechColor2] = 1121;

							Inventory_Remove(playerid, "Component", 90);
							Info(playerid, "You modify the vehicle with "RED_E"90 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 7:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 90) return Error(playerid, "Your component is missing!");

						if(
						VehicleModel == 401 ||
						VehicleModel == 518 ||
						VehicleModel == 527 ||
						VehicleModel == 415 ||
						VehicleModel == 589 ||
						VehicleModel == 546 ||
						VehicleModel == 517 ||
						VehicleModel == 603 ||
						VehicleModel == 436 ||
						VehicleModel == 439 ||
						VehicleModel == 580 ||
						VehicleModel == 549 ||
						VehicleModel == 477)
						{

							pData[playerid][pMechColor1] = 1007;
							pData[playerid][pMechColor2] = 1017;

							Inventory_Remove(playerid, "Component", 90);
							Info(playerid, "You modify the vehicle with "RED_E"90 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_SERVICE_BULLBARS)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 50) return Error(playerid, "Your component is missing!");

						if(VehicleModel == 534)
						{

							pData[playerid][pMechColor1] = 1100;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 50);
							Info(playerid, "You modify the vehicle with "RED_E"50 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 1:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 50) return Error(playerid, "Your component is missing!");

						if(VehicleModel == 534)
						{

							pData[playerid][pMechColor1] = 1123;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 50);
							Info(playerid, "You modify the vehicle with "RED_E"50 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 2:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 50) return Error(playerid, "Your component is missing!");

						if(VehicleModel == 534)
						{

							pData[playerid][pMechColor1] = 1125;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 50);
							Info(playerid, "You modify the vehicle with "RED_E"50 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 3:
				{
					new VehicleModel = GetVehicleModel(pData[playerid][pMechVeh]);

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 50) return Error(playerid, "Your component is missing!");

						if(VehicleModel == 534)
						{

							pData[playerid][pMechColor1] = 1117;
							pData[playerid][pMechColor2] = 0;

							Inventory_Remove(playerid, "Component", 50);
							Info(playerid, "You modify the vehicle with "RED_E"50 component.");
							pData[playerid][pMechanicStatus] = 1;
						    pData[playerid][pMechanic] = SetTimerEx("ModifCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
							ShowProgressbar(playerid, "Modifikasi Kendaraan..", 6);
							ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
						}
						else return ErrorMsg(playerid, "This vehicle is not supported!");

					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
			}
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
		}
		return 1;
	}
	if(dialogid == DIALOG_SERVICE_NEON)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					pData[playerid][pMechColor1] = RED_NEON;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 450) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 450);
						Info(playerid, "You modify the vehicle with "RED_E"450 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("NeonCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Memasang Neon Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 1:
				{
					pData[playerid][pMechColor1] = BLUE_NEON;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 450) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 450);
						Info(playerid, "You modify the vehicle with "RED_E"450 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("NeonCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Memasang Neon Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 2:
				{
					pData[playerid][pMechColor1] = GREEN_NEON;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 450) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 450);
						Info(playerid, "You modify the vehicle with "RED_E"450 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("NeonCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Memasang Neon Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 3:
				{
					pData[playerid][pMechColor1] = YELLOW_NEON;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 450) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 450);
						Info(playerid, "You modify the vehicle with "RED_E"450 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("NeonCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Memasang Neon Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 4:
				{
					pData[playerid][pMechColor1] = PINK_NEON;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 450) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 450);
						Info(playerid, "You modify the vehicle with "RED_E"450 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("NeonCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Memasang Neon Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 5:
				{
					pData[playerid][pMechColor1] = WHITE_NEON;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 450) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 450);
						Info(playerid, "You modify the vehicle with "RED_E"450 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("NeonCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Memasang Neon Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
				case 6:
				{
					pData[playerid][pMechColor1] = 0;

					if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are still doing activities that require energy");
					if(GetNearestVehicleToPlayer(playerid, 3.8, false) == pData[playerid][pMechVeh])
					{
						if(Inventory_Count(playerid, "Component") < 450) return Error(playerid, "Your component is missing!");
						Inventory_Remove(playerid, "Component", 450);
						Info(playerid, "You modify the vehicle with "RED_E"450 component.");
						pData[playerid][pMechanicStatus] = 1;
						pData[playerid][pMechanic] = SetTimerEx("NeonCar", 6000, false, "id", playerid, pData[playerid][pMechVeh]);
						ShowProgressbar(playerid, "Memasang Neon Kendaraan..", 6);
						ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
					}
					else
					{
						KillTimer(pData[playerid][pMechanic]);
						pData[playerid][pMechanicStatus] = 0;
						pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
						pData[playerid][pMechColor1] = 0;
						pData[playerid][pMechColor2] = 0;
						pData[playerid][pActivityTime] = 0;
						InfoMsg(playerid, "Your previous customer's vehicle is too far away.");
						return 1;
					}

				}
			}
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
		}
		return 1;
	}
	if(dialogid == DIALOG_HAULING)
	{
		if(response)
		{
			new id = ReturnRestockGStationID((listitem + 1)), vehicleid = GetPlayerVehicleID(playerid);

			if(IsValidVehicle(pData[playerid][pTrailer]))
			{
				DestroyVehicle(pData[playerid][pTrailer]);
				pData[playerid][pTrailer] = INVALID_VEHICLE_ID;
			}

			if(pData[playerid][pHauling] > -1 || pData[playerid][pMission] > -1)
				return Error(playerid, "Anda sudah sedang melakukan Mission/hauling!");

			if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return Error(playerid, "Anda harus mengendarai truck.");
			if(!IsAHaulTruck(vehicleid)) return Error(playerid, "You're not in Hauling Truck ( Attachable Truck )");

			pData[playerid][pHauling] = id;

			new line9[900];

			format(line9, sizeof(line9), "Silahkan anda mengambil trailer gas oil di gudang miner!\n\nGas Station ID: %d\nLocation: %s\n\nSetelah itu ikuti checkpoint dan antarkan ke Gas Station tujuan hauling anda!",
				id, GetLocation(gsData[id][gsPosX], gsData[id][gsPosY], gsData[id][gsPosZ]));
			SetPlayerRaceCheckpoint(playerid, 1, 329.82, 859.27, 21.40, 0, 0, 0, 5.5);
			ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "Hauling Info", line9, "Close","");
		}
		return 1;
	}
	if(dialogid == DIALOG_RESTOCK)
	{
		if(response)
		{
			new id = ReturnRestockBisnisID((listitem + 1)), vehicleid = GetPlayerVehicleID(playerid);
			if(bData[id][bMoney] < 1000)
				return Error(playerid, "Maaf, Bisnis ini kehabisan uang product.");

			if(pData[playerid][pMission] > -1 || pData[playerid][pHauling] > -1)
				return Error(playerid, "Anda sudah sedang melakukan mission/hauling!");

			if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER && !IsATruck(vehicleid)) return Error(playerid, "Anda harus mengendarai truck.");

			pData[playerid][pMission] = id;
			bData[id][bRestock] = 0;

			new line9[900];
			new type[128];
			if(bData[id][bType] == 1)
			{
				type = "Fast Food";

			}
			else if(bData[id][bType] == 2)
			{
				type = "Market";
			}
			else if(bData[id][bType] == 3)
			{
				type = "Clothes";
			}
			else if(bData[id][bType] == 4)
			{
				type = "Equipment";
			}
			else
			{
				type = "Unknow";
			}
			format(line9, sizeof(line9), "Silahkan anda membeli stock product di gudang!\n\nBisnis ID: %d\nBisnis Owner: %s\nBisnis Name: %s\nBisnis Type: %s\n\nSetelah itu ikuti checkpoint dan antarkan ke bisnis mission anda!",
			id, bData[id][bOwner], bData[id][bName], type);
			SetPlayerRaceCheckpoint(playerid,1, -279.67, -2148.42, 28.54, 0.0, 0.0, 0.0, 3.5);
			//SetPlayerCheckpoint(playerid, -279.67, -2148.42, 28.54, 3.5);
			ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "Mission Info", line9, "Close","");
		}
	}
	if(dialogid == DIALOG_MATERIAL)
	{
		if(response)
		{
			new amount = floatround(strval(inputtext));
			new total = Inventory_Add(playerid, "Material", 1158, amount);
			new value = amount * MaterialPrice;
			if(amount < 0 || amount > 500) return Error(playerid, "amount maximal 0 - 500.");
			if(total > 500) return Error(playerid, "Material terlalu penuh di Inventory! Maximal 500.");
			if(GetMoney(playerid) < value) return Error(playerid, "Uang anda kurang.");
			if(Material < amount) return Error(playerid, "Material stock tidak mencukupi.");
			TakeMoney(playerid, value);
			Inventory_Add(playerid, "Material", 1158, amount);
			Material -= amount;
			Server_AddMoney(value);
			Info(playerid, "Anda berhasil membeli "GREEN_E"%d "WHITE_E"material seharga "RED_E"%s.", amount, FormatMoney(value));
		}
	}
	if(dialogid == DIALOG_OBAT)
	{
		if(response)
		{
			new amount = floatround(strval(inputtext));
			new total = pData[playerid][pObat] + amount;
			new value = amount * ObatPrice;
			if(amount < 0 || amount > 5) return Error(playerid, "amount maximal 0 - 5.");
			if(total > 5) return Error(playerid, "Obat terlalu penuh di Inventory! Maximal 5.");
			if(GetMoney(playerid) < value) return Error(playerid, "Uang anda kurang.");
			if(ObatMyr < amount) return Error(playerid, "Obat stock tidak mencukupi.");
			TakeMoney(playerid, value);
			pData[playerid][pObat] += amount;
			ObatMyr -= amount;
			Server_AddMoney(value);
			Info(playerid, "Anda berhasil membeli "GREEN_E"%d "WHITE_E"obat seharga "RED_E"%s.", amount, FormatMoney(value));
		}
	}
	if(dialogid == DIALOG_COMPONENT)
	{
		if(response)
		{
			new amount = floatround(strval(inputtext));
			new total = Inventory_Add(playerid, "Component", 3096, amount);
			new value = amount * ComponentPrice;
			if(amount < 0 || amount > 500) return Error(playerid, "amount maximal 0 - 500.");
			if(total > 500) return Error(playerid, "Component terlalu penuh di Inventory! Maximal 500.");
			if(GetMoney(playerid) < value) return Error(playerid, "Uang anda kurang.");
			if(Component < amount) return Error(playerid, "Component stock tidak mencukupi.");
			TakeMoney(playerid, value);
			Inventory_Add(playerid, "Component", 3096, amount);
			Component -= amount;
			Server_AddMoney(value);
			Info(playerid, "Anda berhasil membeli "GREEN_E"%d "WHITE_E"component seharga "RED_E"%s.", amount, FormatMoney(value));
		}
	}
	if(dialogid == DIALOG_DRUGS)
	{
		if(response)
		{
			new amount = floatround(strval(inputtext));
			new total = Inventory_Add(playerid, "Marijuana", 1578, amount);
			new value = amount * MarijuanaPrice;
			if(amount < 0 || amount > 100) return Error(playerid, "amount maximal 0 - 100.");
			if(total > 100) return Error(playerid, "Marijuana full in your inventory! max: 100 kg.");
			if(GetMoney(playerid) < value) return Error(playerid, "Uang anda kurang.");
			if(Marijuana < amount) return Error(playerid, "Marijuana stock tidak mencukupi.");
			TakeMoney(playerid, value);
			Inventory_Add(playerid, "Marijuana", 1578, amount);
			Marijuana -= amount;
			Server_AddMoney(value);
			Info(playerid, "Anda berhasil membeli "GREEN_E"%d "WHITE_E"Marijuana seharga "RED_E"%s.", amount, FormatMoney(value));
		}
	}
	// if(dialogid == DIALOG_FOOD)
	// {
	// 	if(response)
	// 	{
	// 		switch(listitem)
	// 		{
	// 			case 0:
	// 			{
	// 				//buy food
	// 				if(pData[playerid][pFood] > 500) return Error(playerid, "Anda sudah membawa 500 Food!");
	// 				new mstr[128];
	// 				format(mstr, sizeof(mstr), ""WHITE_E"Masukan jumlah Food:\nFood Stock: "GREEN_E"%d\n"WHITE_E"Food Price"GREEN_E"%s /item", Food, FormatMoney(FoodPrice));
	// 				ShowPlayerDialog(playerid, DIALOG_FOOD_BUY, DIALOG_STYLE_INPUT, "Buy Food", mstr, "Buy", "Cancel");
	// 			}
	// 			case 1:
	// 			{
	// 				//buy seed
	// 				if(pData[playerid][pSeed] > 100) return Error(playerid, "Anda sudah membawa 100 Seed!");
	// 				new mstr[128];
	// 				format(mstr, sizeof(mstr), ""WHITE_E"Masukan jumlah Seed:\nFood Stock: "GREEN_E"%d\n"WHITE_E"Seed Price"GREEN_E"%s /item", Food, FormatMoney(SeedPrice));
	// 				ShowPlayerDialog(playerid, DIALOG_SEED_BUY, DIALOG_STYLE_INPUT, "Buy Seed", mstr, "Buy", "Cancel");
	// 			}
	// 		}
	// 	}
	// }
	// if(dialogid == DIALOG_FOOD_BUY)
	// {
	// 	if(response)
	// 	{
	// 		new amount = floatround(strval(inputtext));
	// 		new total = pData[playerid][pFood] + amount;
	// 		new value = amount * FoodPrice;
	// 		if(amount < 0 || amount > 500) return Error(playerid, "amount maximal 0 - 500.");
	// 		if(total > 500) return Error(playerid, "Food terlalu penuh di Inventory! Maximal 500.");
	// 		if(GetMoney(playerid) < value) return Error(playerid, "Uang anda kurang.");
	// 		if(Food < amount) return Error(playerid, "Food stock tidak mencukupi.");
	// 		GiveMoney(playerid, -value);
	// 		pData[playerid][pFood] += amount;
	// 		Food -= amount;
	// 		Server_AddMoney(value);
	// 		Info(playerid, "Anda berhasil membeli "GREEN_E"%d "WHITE_E"Food seharga "RED_E"%s.", amount, FormatMoney(value));
	// 	}
	// }
	// if(dialogid == DIALOG_SEED_BUY)
	// {
	// 	if(response)
	// 	{
	// 		new amount = floatround(strval(inputtext));
	// 		new total = pData[playerid][pSeed] + amount;
	// 		new value = amount * SeedPrice;
	// 		if(amount < 0 || amount > 100) return Error(playerid, "amount maximal 0 - 100.");
	// 		if(total > 100) return Error(playerid, "Seed terlalu penuh di Inventory! Maximal 100.");
	// 		if(GetMoney(playerid) < value) return Error(playerid, "Uang anda kurang.");
	// 		if(Food < amount) return Error(playerid, "Food stock tidak mencukupi.");
	// 		GiveMoney(playerid, -value);
	// 		pData[playerid][pSeed] += amount;
	// 		Food -= amount;
	// 		Server_AddMoney(value);
	// 		Info(playerid, "Anda berhasil membeli "GREEN_E"%d "WHITE_E"Seed seharga "RED_E"%s.", amount, FormatMoney(value));
	// 	}
	// }
	// if(dialogid == DIALOG_APOTEK)
	// {
	// 	if(response)
	// 	{
	// 		switch(listitem)
	// 		{
	// 			case 0:
	// 			{
	// 				if(Apotek < 1) return Error(playerid, "Product out of stock!");
	// 				if(GetMoney(playerid) < MedicinePrice) return Error(playerid, "Not enough money.");
	// 				pData[playerid][pMedicine]++;
	// 				Apotek--;
	// 				GiveMoney(playerid, -MedicinePrice);
	// 				Server_AddMoney(MedicinePrice);
	// 				Info(playerid, "Anda membeli medicine seharga "RED_E"%s,"WHITE_E" /use untuk menggunakannya.", FormatMoney(MedicinePrice));
	// 			}
	// 			case 1:
	// 			{
	// 				if(Apotek < 1) return Error(playerid, "Product out of stock!");
	// 				if(pData[playerid][pFaction] != 3) return Error(playerid, "You are not a medical member.");
	// 				if(GetMoney(playerid) < MedkitPrice) return Error(playerid, "Not enough money.");
	// 				pData[playerid][pMedkit]++;
	// 				Apotek--;
	// 				GiveMoney(playerid, -MedkitPrice);
	// 				Server_AddMoney(MedkitPrice);
	// 				Info(playerid, "Anda membeli medkit seharga "RED_E"%s", FormatMoney(MedkitPrice));
	// 			}
	// 			case 2:
	// 			{
	// 				if(Apotek < 1) return Error(playerid, "Product out of stock!");
	// 				if(pData[playerid][pFaction] != 3) return Error(playerid, "You are not a medical member.");
	// 				if(GetMoney(playerid) < 100) return Error(playerid, "Not enough money.");
	// 				pData[playerid][pBandage]++;
	// 				Apotek--;
	// 				GiveMoney(playerid, -100);
	// 				Server_AddMoney(100);
	// 				Info(playerid, "Anda membeli bandage seharga "RED_E"$100");
	// 			}
	// 		}
	// 	}
	// }
	if(dialogid == DIALOG_ATMWITHDRAW)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					if(pData[playerid][pBankMoney] < 50)
						return Error(playerid, "Not enough balance!");

					GiveMoney(playerid, 50);
					pData[playerid][pBankMoney] -= 50;
					BankInLeave(playerid, "~r~- ~g~$50 ~w~InLeave");
				}
				case 1:
				{
					if(pData[playerid][pBankMoney] < 200)
						return Error(playerid, "Not enough balance!");

					GiveMoney(playerid, 200);
					pData[playerid][pBankMoney] -= 200;
					BankInLeave(playerid, "~r~- ~g~$200 ~w~InLeave");
				}
				case 2:
				{
					if(pData[playerid][pBankMoney] < 500)
						return Error(playerid, "Not enough balance!");

					GiveMoney(playerid, 500);
					pData[playerid][pBankMoney] -= 500;
					BankInLeave(playerid, "~r~- ~g~$500 ~w~InLeave");
				}
				case 3:
				{
					if(pData[playerid][pBankMoney] < 1000)
						return Error(playerid, "Not enough balance!");

					GiveMoney(playerid, 1000);
					pData[playerid][pBankMoney] -= 1000;
					BankInLeave(playerid, "~r~- ~g~$1000 ~w~InLeave");
				}
				case 4:
				{
					if(pData[playerid][pBankMoney] < 5000)
						return Error(playerid, "Not enough balance!");

					GiveMoney(playerid, 5000);
					pData[playerid][pBankMoney] -= 5000;
					BankInLeave(playerid, "~r~- ~g~$5000 ~w~InLeave");
				}
			}
		}
	}
	if(dialogid == DIALOG_BANKDEPOSIT)
	{
		if(!response) return true;
		new amount = floatround(strval(inputtext));
		if(amount > GetMoney(playerid)) return Error(playerid, "You do not have the sufficient funds to make this transaction.");
		if(amount < 1) return Error(playerid, "You have entered an invalid amount!");

		else
		{
			new query[512];
			pData[playerid][pBankMoney] = (pData[playerid][pBankMoney] + amount);
			TakeMoney(playerid, amount);
			BankIncome(playerid, "~b~+ ~g~$%s ~w~InCome", FormatMoney(amount));
			mysql_format(g_SQL, query, sizeof(query), "UPDATE players SET bmoney=%d,money=%d WHERE reg_id=%d", pData[playerid][pBankMoney], GetMoney(playerid), pData[playerid][pID]);
			mysql_tquery(g_SQL, query);
		}
	}
	if(dialogid == DIALOG_BANKWITHDRAW)
	{
		if(!response) return true;
		new amount = floatround(strval(inputtext));
		if(amount > pData[playerid][pBankMoney]) return Error(playerid, "You do not have the sufficient funds to make this transaction.");
		if(amount < 1) return Error(playerid, "You have entered an invalid amount!");
		else
		{
			new query[128];
			pData[playerid][pBankMoney] = (pData[playerid][pBankMoney] - amount);
			GiveMoney(playerid, amount);
			mysql_format(g_SQL, query, sizeof(query), "UPDATE players SET bmoney=%d,money=%d WHERE reg_id=%d", pData[playerid][pBankMoney], GetMoney(playerid), pData[playerid][pID]);
			mysql_tquery(g_SQL, query);
		}
	}
	if(dialogid == DIALOG_BANKREKENING)
	{
		if(!response) return true;
		new amount = floatround(strval(inputtext));
		if(amount > pData[playerid][pBankMoney]) return Error(playerid, "Uang dalam rekening anda kurang.");
		if(amount < 1) return Error(playerid, "You have entered an invalid amount!");

		else
		{
			pData[playerid][pTransfer] = amount;
			ShowPlayerDialog(playerid, DIALOG_BANKTRANSFER, DIALOG_STYLE_INPUT, ""LB_E"Bank", "Masukan nomor rekening target:", "Transfer", "Cancel");
		}
	}
	if(dialogid == DIALOG_BANKTRANSFER)
	{
		if(!response) return true;
		new rek = floatround(strval(inputtext)), query[128];

		mysql_format(g_SQL, query, sizeof(query), "SELECT brek FROM players WHERE brek='%d'", rek);
		mysql_tquery(g_SQL, query, "SearchRek", "id", playerid, rek);
		return 1;
	}
	if(dialogid == DIALOG_BANKCONFIRM)
	{
		if(response)
		{
			new query[128], mstr[248];
			mysql_format(g_SQL, query, sizeof(query), "UPDATE players SET bmoney=bmoney+%d WHERE brek=%d", pData[playerid][pTransfer], pData[playerid][pTransferRek]);
			mysql_tquery(g_SQL, query);

			foreach(new ii : Player)
			{
				if(pData[ii][pBankRek] == pData[playerid][pTransferRek])
				{
					pData[ii][pBankMoney] += pData[playerid][pTransfer];
				}
			}

			pData[playerid][pBankMoney] -= pData[playerid][pTransfer];

			BankInLeave(playerid, "~r~- ~g~$%s ~w~InLeave", FormatMoney(pData[playerid][pTransfer]));
			format(mstr, sizeof(mstr), ""WHITE_E"No Rek Target: "YELLOW_E"%d\n"WHITE_E"Nama Target: "YELLOW_E"%s\n"WHITE_E"Jumlah: "GREEN_E"%s\n\n"WHITE_E"Anda telah berhasil mentransfer!", pData[playerid][pTransferRek], pData[playerid][pTransferName], FormatMoney(pData[playerid][pTransfer]));
			ShowPlayerDialog(playerid, DIALOG_BANKSUKSES, DIALOG_STYLE_MSGBOX, ""LB_E"Transfer Sukses", mstr, "Sukses", "");
		}
	}
	if(dialogid == DIALOG_BANKSUKSES)
	{
		if(response)
		{
			pData[playerid][pTransfer] = 0;
			pData[playerid][pTransferRek] = 0;
		}
	}
	if(dialogid == DIALOG_BUYPV)
	{
		new vehicleid = GetPlayerVehicleID(playerid);
		if(response)
		{
			if(!IsPlayerInAnyVehicle(playerid))
			{
				TogglePlayerControllable(playerid, 1);
				Error(playerid,"Anda harus berada di dalam kendaraan untuk membelinya.");
				return 1;
			}
			new cost = GetVehicleCost(GetVehicleModel(vehicleid));
			if(GetMoney(playerid) < cost)
			{
				Error(playerid, "Uang anda tidak mencukupi.!");
				RemovePlayerFromVehicle(playerid);
				//new Float:slx, Float:sly, Float:slz;
				//GetPlayerPos(playerid, slx, sly, slz);
				//SetPlayerPos(playerid, slx, sly+1.2, slz+1.3);
				//TogglePlayerControllable(playerid, 1);
				//SetVehicleToRespawn(vehicleid);
				SetTimerEx("RespawnPV", 3000, false, "d", vehicleid);
				return 1;
			}
			//if(playerid == INVALID_PLAYER_ID) return Error(playerid, "Invalid player ID!");
			new count = 0, limit = MAX_PLAYER_VEHICLE + pData[playerid][pVip];
			foreach(new ii : PVehicles)
			{
				if(pvData[ii][cOwner] == pData[playerid][pID])
					count++;
			}
			if(count >= limit)
			{
				Error(playerid, "Slot kendaraan anda sudah penuh, silahkan jual beberapa kendaraan anda terlebih dahulu!");
				RemovePlayerFromVehicle(playerid);
				//new Float:slx, Float:sly, Float:slz;
				//GetPlayerPos(playerid, slx, sly, slz);
				//SetPlayerPos(playerid, slx, sly, slz+1.3);
				//TogglePlayerControllable(playerid, 1);
				//SetVehicleToRespawn(vehicleid);
				SetTimerEx("RespawnPV", 3000, false, "d", vehicleid);
				return 1;
			}
			TakeMoney(playerid, cost);
			new cQuery[1024];
			new Float:x,Float:y,Float:z, Float:a;
			new model, color1, color2;
			color1 = 0;
			color2 = 0;
			model = GetVehicleModel(GetPlayerVehicleID(playerid));
			x = 1805.93;
			y = -1791.19;
			z = 13.54;
			a = 2.22;
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "INSERT INTO `vehicle` (`owner`, `model`, `color1`, `color2`, `price`, `x`, `y`, `z`, `a`) VALUES (%d, %d, %d, %d, %d, '%f', '%f', '%f', '%f')", pData[playerid][pID], model, color1, color2, cost, x, y, z, a);
			mysql_tquery(g_SQL, cQuery, "OnVehBuyPV", "ddddddffff", playerid, pData[playerid][pID], model, color1, color2, cost, x, y, z, a);
			/*new cQuery[1024], model = GetVehicleModel(GetPlayerVehicleID(playerid)), color1 = 0, color2 = 0,
			Float:x = 1805.13, Float:y = -1708.09, Float:z = 13.54, Float:a = 179.23, price = GetVehicleCost(GetVehicleModel(GetPlayerVehicleID(playerid)));
			format(cQuery, sizeof(cQuery), "INSERT INTO `vehicle` (`owner`, `model`, `color1`, `color2`, `price`, `x`, `y`, `z`, `a`) VALUES (%d, %d, %d, %d, '%f', '%f', '%f', '%f')", pData[playerid][pID], model, color1, color2, price, x, y, z, a);
			MySQL_query(cQuery, false, "OnVehBuyed", "ddddddffff", playerid, pData[playerid][pID], model, color1, color2, price, x, y, z, a);
			Servers(playerid, "harusnya bisaa");*/
			return 1;
		}
		else
		{
			RemovePlayerFromVehicle(playerid);
			//new Float:slx, Float:sly, Float:slz;
			//GetPlayerPos(playerid, slx, sly, slz);
			//SetPlayerPos(playerid, slx, sly, slz+1.3);
			//TogglePlayerControllable(playerid, 1);
			//SetVehicleToRespawn(vehicleid);
			SetTimerEx("RespawnPV", 3000, false, "d", vehicleid);
			return 1;
		}
	}
	if(dialogid == DIALOG_BUYVIPPV)
	{
		new vehicleid = GetPlayerVehicleID(playerid);
		if(response)
		{
			if(!IsPlayerInAnyVehicle(playerid))
			{
				TogglePlayerControllable(playerid, 1);
				Error(playerid,"Anda harus berada di dalam kendaraan untuk membelinya.");
				return 1;
			}
			new gold = GetVipVehicleCost(GetVehicleModel(vehicleid));
			new cost = GetVehicleCost(GetVehicleModel(vehicleid));
			if(pData[playerid][pGold] < gold)
			{
				Error(playerid, "gold anda tidak mencukupi!");
				RemovePlayerFromVehicle(playerid);
				//new Float:slx, Float:sly, Float:slz;
				//GetPlayerPos(playerid, slx, sly, slz);
				//SetPlayerPos(playerid, slx, sly, slz+1.3);
				//TogglePlayerControllable(playerid, 1);
				//SetVehicleToRespawn(vehicleid);
				SetTimerEx("RespawnPV", 3000, false, "d", vehicleid);
				return 1;
			}
			//if(playerid == INVALID_PLAYER_ID) return Error(playerid, "Invalid player ID!");
			new count = 0, limit = MAX_PLAYER_VEHICLE + pData[playerid][pVip];
			foreach(new ii : PVehicles)
			{
				if(pvData[ii][cOwner] == pData[playerid][pID])
					count++;
			}
			if(count >= limit)
			{
				Error(playerid, "Slot kendaraan anda sudah penuh, silahkan jual beberapa kendaraan anda terlebih dahulu!");
				RemovePlayerFromVehicle(playerid);
				//new Float:slx, Float:sly, Float:slz;
				//GetPlayerPos(playerid, slx, sly, slz);
				//SetPlayerPos(playerid, slx, sly, slz+1.3);
				//TogglePlayerControllable(playerid, 1);
				//SetVehicleToRespawn(vehicleid);
				SetTimerEx("RespawnPV", 3000, false, "d", vehicleid);
				return 1;
			}
			pData[playerid][pGold] -= gold;
			new cQuery[1024];
			new Float:x,Float:y,Float:z, Float:a;
			new model, color1, color2;
			color1 = 0;
			color2 = 0;
			model = GetVehicleModel(GetPlayerVehicleID(playerid));
			x = 1805.93;
			y = -1791.19;
			z = 13.54;
			a = 2.22;
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "INSERT INTO `vehicle` (`owner`, `model`, `color1`, `color2`, `price`, `x`, `y`, `z`, `a`) VALUES (%d, %d, %d, %d, %d, '%f', '%f', '%f', '%f')", pData[playerid][pID], model, color1, color2, cost, x, y, z, a);
			mysql_tquery(g_SQL, cQuery, "OnVehBuyVIPPV", "ddddddffff", playerid, pData[playerid][pID], model, color1, color2, cost, x, y, z, a);
			/*new cQuery[1024], model = GetVehicleModel(GetPlayerVehicleID(playerid)), color1 = 0, color2 = 0,
			Float:x = 1805.13, Float:y = -1708.09, Float:z = 13.54, Float:a = 179.23, price = GetVehicleCost(GetVehicleModel(GetPlayerVehicleID(playerid)));
			format(cQuery, sizeof(cQuery), "INSERT INTO `vehicle` (`owner`, `model`, `color1`, `color2`, `price`, `x`, `y`, `z`, `a`) VALUES (%d, %d, %d, %d, '%f', '%f', '%f', '%f')", pData[playerid][pID], model, color1, color2, price, x, y, z, a);
			MySQL_query(cQuery, false, "OnVehBuyed", "ddddddffff", playerid, pData[playerid][pID], model, color1, color2, price, x, y, z, a);
			Servers(playerid, "harusnya bisaa");*/
			return 1;
		}
		else
		{
			RemovePlayerFromVehicle(playerid);
			//new Float:slx, Float:sly, Float:slz;
			//GetPlayerPos(playerid, slx, sly, slz);
			//SetPlayerPos(playerid, slx, sly, slz+1.3);
			//TogglePlayerControllable(playerid, 1);
			//SetVehicleToRespawn(vehicleid);
			SetTimerEx("RespawnPV", 3000, false, "d", vehicleid);
			return 1;
		}
	}
	if(dialogid == DIALOG_BUYPVCP)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					//Bikes
					new str[1024];
					/*format(str, sizeof(str), "%s"WHITE_E"%s\t"LG_E"%s\n", str, GetVehicleModelName(481), FormatMoney(GetVehicleCost(481)));
					format(str, sizeof(str), "%s"WHITE_E"%s\t"LG_E"%s\n", str, GetVehicleModelName(509), FormatMoney(GetVehicleCost(509)));
					format(str, sizeof(str), "%s"WHITE_E"%s\t"LG_E"%s\n", str, GetVehicleModelName(510), FormatMoney(GetVehicleCost(510)));
					format(str, sizeof(str), "%s"WHITE_E"%s\t"LG_E"%s\n", str, GetVehicleModelName(462), FormatMoney(GetVehicleCost(462)));
					format(str, sizeof(str), "%s"WHITE_E"%s\t"LG_E"%s\n", str, GetVehicleModelName(586), FormatMoney(GetVehicleCost(586)));
					format(str, sizeof(str), "%s"WHITE_E"%s\t"LG_E"%s\n", str, GetVehicleModelName(581), FormatMoney(GetVehicleCost(581)));
					format(str, sizeof(str), "%s"WHITE_E"%s\t"LG_E"%s\n", str, GetVehicleModelName(461), FormatMoney(GetVehicleCost(461)));
					format(str, sizeof(str), "%s"WHITE_E"%s\t"LG_E"%s\n", str, GetVehicleModelName(521), FormatMoney(GetVehicleCost(521)));
					format(str, sizeof(str), "%s"WHITE_E"%s\t"LG_E"%s\n", str, GetVehicleModelName(463), FormatMoney(GetVehicleCost(463)));
					format(str, sizeof(str), "%s"WHITE_E"%s\t"LG_E"%s\n", str, GetVehicleModelName(468), FormatMoney(GetVehicleCost(468)));*/

					format(str, sizeof(str), "Kendaraan\tHarga\n"WHITE_E"%s\t\t"LG_E"%s\n%s\t\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n",
					GetVehicleModelName(481), FormatMoney(GetVehicleCost(481)),
					GetVehicleModelName(509), FormatMoney(GetVehicleCost(509)),
					GetVehicleModelName(510), FormatMoney(GetVehicleCost(510)),
					GetVehicleModelName(462), FormatMoney(GetVehicleCost(462)),
					GetVehicleModelName(586), FormatMoney(GetVehicleCost(586)),
					GetVehicleModelName(581), FormatMoney(GetVehicleCost(581)),
					GetVehicleModelName(461), FormatMoney(GetVehicleCost(461)),
					GetVehicleModelName(521), FormatMoney(GetVehicleCost(521)),
					GetVehicleModelName(463), FormatMoney(GetVehicleCost(463)),
					GetVehicleModelName(468), FormatMoney(GetVehicleCost(468))
					);

					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_BIKES, DIALOG_STYLE_TABLIST_HEADERS, "{7fff00}Motorcycle", str, "Buy", "Close");
				}
				case 1:
				{
					//Cars
					new str[1024];
					format(str, sizeof(str), "Kendaraan\tHarga\n"WHITE_E"%s\t\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n",
					GetVehicleModelName(400), FormatMoney(GetVehicleCost(400)),
					GetVehicleModelName(412), FormatMoney(GetVehicleCost(412)),
					GetVehicleModelName(419), FormatMoney(GetVehicleCost(419)),
					GetVehicleModelName(426), FormatMoney(GetVehicleCost(426)),
					GetVehicleModelName(436), FormatMoney(GetVehicleCost(436)),
					GetVehicleModelName(466), FormatMoney(GetVehicleCost(466)),
					GetVehicleModelName(467), FormatMoney(GetVehicleCost(467)),
					GetVehicleModelName(474), FormatMoney(GetVehicleCost(474)),
					GetVehicleModelName(475), FormatMoney(GetVehicleCost(475)),
					GetVehicleModelName(480), FormatMoney(GetVehicleCost(480)),
					GetVehicleModelName(603), FormatMoney(GetVehicleCost(603)),
					GetVehicleModelName(421), FormatMoney(GetVehicleCost(421)),
					GetVehicleModelName(602), FormatMoney(GetVehicleCost(602)),
					GetVehicleModelName(492), FormatMoney(GetVehicleCost(492)),
					GetVehicleModelName(545), FormatMoney(GetVehicleCost(545)),
					GetVehicleModelName(489), FormatMoney(GetVehicleCost(489)),
					GetVehicleModelName(405), FormatMoney(GetVehicleCost(405)),
					GetVehicleModelName(445), FormatMoney(GetVehicleCost(445)),
					GetVehicleModelName(579), FormatMoney(GetVehicleCost(579)),
					GetVehicleModelName(507), FormatMoney(GetVehicleCost(507))
					);

					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CARS, DIALOG_STYLE_TABLIST_HEADERS, "{7fff00}Mobil", str, "Buy", "Close");
				}
				case 2:
				{
					//Unique Cars
					new str[1024];
					format(str, sizeof(str), "Kendaraan\tHarga\n"WHITE_E"%s\t\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n",
					GetVehicleModelName(483), FormatMoney(GetVehicleCost(483)),
					GetVehicleModelName(534), FormatMoney(GetVehicleCost(534)),
					GetVehicleModelName(535), FormatMoney(GetVehicleCost(535)),
					GetVehicleModelName(536), FormatMoney(GetVehicleCost(536)),
					GetVehicleModelName(558), FormatMoney(GetVehicleCost(558)),
					GetVehicleModelName(559), FormatMoney(GetVehicleCost(559)),
					GetVehicleModelName(560), FormatMoney(GetVehicleCost(560)),
					GetVehicleModelName(561), FormatMoney(GetVehicleCost(561)),
					GetVehicleModelName(562), FormatMoney(GetVehicleCost(562)),
					GetVehicleModelName(565), FormatMoney(GetVehicleCost(565)),
					GetVehicleModelName(567), FormatMoney(GetVehicleCost(567)),
					GetVehicleModelName(575), FormatMoney(GetVehicleCost(575)),
					GetVehicleModelName(576), FormatMoney(GetVehicleCost(576))
					);

					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_UCARS, DIALOG_STYLE_TABLIST_HEADERS, "{7fff00}Kendaraan Unik", str, "Buy", "Close");
				}
				case 3:
				{
					//Job Cars
					new str[1024];
					format(str, sizeof(str), "Kendaraan\tHarga\n"WHITE_E"%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s\n%s\t"LG_E"%s",
					GetVehicleModelName(420), FormatMoney(GetVehicleCost(420)),
					GetVehicleModelName(438), FormatMoney(GetVehicleCost(438)),
					GetVehicleModelName(403), FormatMoney(GetVehicleCost(403)),
					GetVehicleModelName(413), FormatMoney(GetVehicleCost(413)),
					GetVehicleModelName(414), FormatMoney(GetVehicleCost(414)),
					GetVehicleModelName(422), FormatMoney(GetVehicleCost(422)),
					GetVehicleModelName(440), FormatMoney(GetVehicleCost(440)),
					GetVehicleModelName(455), FormatMoney(GetVehicleCost(455)),
					GetVehicleModelName(456), FormatMoney(GetVehicleCost(456)),
					GetVehicleModelName(478), FormatMoney(GetVehicleCost(478)),
					GetVehicleModelName(482), FormatMoney(GetVehicleCost(482)),
					GetVehicleModelName(498), FormatMoney(GetVehicleCost(498)),
					GetVehicleModelName(499), FormatMoney(GetVehicleCost(499)),
					GetVehicleModelName(423), FormatMoney(GetVehicleCost(423)),
					GetVehicleModelName(588), FormatMoney(GetVehicleCost(588)),
					GetVehicleModelName(524), FormatMoney(GetVehicleCost(524)),
					GetVehicleModelName(525), FormatMoney(GetVehicleCost(525)),
					GetVehicleModelName(543), FormatMoney(GetVehicleCost(543)),
					GetVehicleModelName(552), FormatMoney(GetVehicleCost(552)),
					GetVehicleModelName(554), FormatMoney(GetVehicleCost(554)),
					GetVehicleModelName(578), FormatMoney(GetVehicleCost(578)),
					GetVehicleModelName(609), FormatMoney(GetVehicleCost(609))
					//GetVehicleModelName(530), FormatMoney(GetVehicleCost(530)) //fortklift
					);

					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_JOBCARS, DIALOG_STYLE_TABLIST_HEADERS, "{7fff00}Kendaraan Job", str, "Buy", "Close");
				}
				case 4:
				{
					// VIP Cars
					new str[1024];
					format(str, sizeof(str), "Kendaraan\tHarga\n"WHITE_E"%s\t\t"YELLOW_E"%d gold\n%s\t"YELLOW_E"%d gold\n%s\t"YELLOW_E"%d gold\n%s\t"YELLOW_E"%d gold\n%s\t"YELLOW_E"%d gold\n%s\t"YELLOW_E"%d gold\n%s\t"YELLOW_E"%d gold\n%s\t"YELLOW_E"%d gold\n%s\t"YELLOW_E"%d gold\n%s\t"YELLOW_E"%d gold\n%s\t"YELLOW_E"%d gold\n%s\t"YELLOW_E"%d gold\n%s\t"YELLOW_E"%d gold\n",
					GetVehicleModelName(522), GetVipVehicleCost(522),
					GetVehicleModelName(411), GetVipVehicleCost(411),
					GetVehicleModelName(451), GetVipVehicleCost(451),
					GetVehicleModelName(415), GetVipVehicleCost(415),
					GetVehicleModelName(402), GetVipVehicleCost(402),
					GetVehicleModelName(541), GetVipVehicleCost(541),
					GetVehicleModelName(429), GetVipVehicleCost(429),
					GetVehicleModelName(506), GetVipVehicleCost(506),
					GetVehicleModelName(494), GetVipVehicleCost(494),
					GetVehicleModelName(502), GetVipVehicleCost(502),
					GetVehicleModelName(503), GetVipVehicleCost(503),
					GetVehicleModelName(409), GetVipVehicleCost(409),
					GetVehicleModelName(477), GetVipVehicleCost(477)
					);

					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_VIPCARS, DIALOG_STYLE_TABLIST_HEADERS, "{7fff00}Kendaraan VIP", str, "Buy", "Close");
				}
			}
		}
	}
	if(dialogid == DIALOG_BUYPVCP_BIKES)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					new modelid = 481;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 1:
				{
					new modelid = 509;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 2:
				{
					new modelid = 510;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 3:
				{
					new modelid = 462;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 4:
				{
					new modelid = 586;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 5:
				{
					new modelid = 581;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 6:
				{
					new modelid = 461;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 7:
				{
					new modelid = 521;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 8:
				{
					new modelid = 463;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 9:
				{
					new modelid = 468;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
			}
		}
	}
	if(dialogid == DIALOG_BUYPVCP_CARS)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					new modelid = 400;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 1:
				{
					new modelid = 412;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 2:
				{
					new modelid = 419;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 3:
				{
					new modelid = 426;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 4:
				{
					new modelid = 436;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 5:
				{
					new modelid = 466;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 6:
				{
					new modelid = 467;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 7:
				{
					new modelid = 474;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 8:
				{
					new modelid = 475;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 9:
				{
					new modelid = 480;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 10:
				{
					new modelid = 603;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 11:
				{
					new modelid = 421;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 12:
				{
					new modelid = 602;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 13:
				{
					new modelid = 492;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 14:
				{
					new modelid = 545;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 15:
				{
					new modelid = 489;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 16:
				{
					new modelid = 405;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 17:
				{
					new modelid = 445;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 18:
				{
					new modelid = 579;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 19:
				{
					new modelid = 507;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
			}
		}
	}
	if(dialogid == DIALOG_BUYPVCP_UCARS)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					new modelid = 483;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 1:
				{
					new modelid = 534;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 2:
				{
					new modelid = 535;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 3:
				{
					new modelid = 536;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 4:
				{
					new modelid = 558;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 5:
				{
					new modelid = 559;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 6:
				{
					new modelid = 560;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 7:
				{
					new modelid = 561;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 8:
				{
					new modelid = 562;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 9:
				{
					new modelid = 565;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 10:
				{
					new modelid = 567;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 11:
				{
					new modelid = 575;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 12:
				{
					new modelid = 576;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
			}
		}
	}
	if(dialogid == DIALOG_BUYPVCP_JOBCARS)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					new modelid = 420;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 1:
				{
					new modelid = 438;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 2:
				{
					new modelid = 403;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 3:
				{
					new modelid = 413;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 4:
				{
					new modelid = 414;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 5:
				{
					new modelid = 422;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 6:
				{
					new modelid = 440;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 7:
				{
					new modelid = 455;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 8:
				{
					new modelid = 456;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 9:
				{
					new modelid = 478;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 10:
				{
					new modelid = 482;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 11:
				{
					new modelid = 498;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 12:
				{
					new modelid = 499;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 13:
				{
					new modelid = 423;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 14:
				{
					new modelid = 588;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 15:
				{
					new modelid = 524;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 16:
				{
					new modelid = 525;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 17:
				{
					new modelid = 543;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 18:
				{
					new modelid = 552;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 19:
				{
					new modelid = 554;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 20:
				{
					new modelid = 578;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 21:
				{
					new modelid = 609;
					new tstr[128], price = GetVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "LG_E"%s", GetVehicleModelName(modelid), FormatMoney(price));
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_CONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
			}
		}
	}
	if(dialogid == DIALOG_BUYPVCP_VIPCARS)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					new modelid = 522;
					new tstr[128], price = GetVipVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "YELLOW_E"%d gold", GetVehicleModelName(modelid), price);
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_VIPCONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 1:
				{
					new modelid = 411;
					new tstr[128], price = GetVipVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "YELLOW_E"%d gold", GetVehicleModelName(modelid), price);
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_VIPCONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 2:
				{
					new modelid = 451;
					new tstr[128], price = GetVipVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "YELLOW_E"%d gold", GetVehicleModelName(modelid), price);
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_VIPCONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 3:
				{
					new modelid = 415;
					new tstr[128], price = GetVipVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "YELLOW_E"%d gold", GetVehicleModelName(modelid), price);
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_VIPCONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 4:
				{
					new modelid = 502;
					new tstr[128], price = GetVipVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "YELLOW_E"%d gold", GetVehicleModelName(modelid), price);
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_VIPCONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 5:
				{
					new modelid = 541;
					new tstr[128], price = GetVipVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "YELLOW_E"%d gold", GetVehicleModelName(modelid), price);
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_VIPCONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 6:
				{
					new modelid = 429;
					new tstr[128], price = GetVipVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "YELLOW_E"%d gold", GetVehicleModelName(modelid), price);
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_VIPCONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 7:
				{
					new modelid = 506;
					new tstr[128], price = GetVipVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "YELLOW_E"%d gold", GetVehicleModelName(modelid), price);
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_VIPCONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 8:
				{
					new modelid = 494;
					new tstr[128], price = GetVipVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "YELLOW_E"%d gold", GetVehicleModelName(modelid), price);
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_VIPCONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 9:
				{
					new modelid = 502;
					new tstr[128], price = GetVipVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "YELLOW_E"%d gold", GetVehicleModelName(modelid), price);
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_VIPCONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 10:
				{
					new modelid = 503;
					new tstr[128], price = GetVipVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "YELLOW_E"%d gold", GetVehicleModelName(modelid), price);
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_VIPCONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 11:
				{
					new modelid = 409;
					new tstr[128], price = GetVipVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "YELLOW_E"%d gold", GetVehicleModelName(modelid), price);
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_VIPCONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
				case 12:
				{
					new modelid = 477;
					new tstr[128], price = GetVipVehicleCost(modelid);
					pData[playerid][pBuyPvModel] = modelid;
					format(tstr, sizeof(tstr), ""WHITE_E"Anda akan membeli kendaraan "PINK_E"%s "WHITE_E"dengan harga "YELLOW_E"%d gold", GetVehicleModelName(modelid), price);
					ShowPlayerDialog(playerid, DIALOG_BUYPVCP_VIPCONFIRM, DIALOG_STYLE_MSGBOX, "Private Vehicles", tstr, "Buy", "Batal");
				}
			}
		}
	}
	if(dialogid == DIALOG_BUYPVCP_CONFIRM)
	{
		new modelid = pData[playerid][pBuyPvModel];
		if(response)
		{
			if(modelid <= 0) return Error(playerid, "Invalid model id.");
			new cost = GetVehicleCost(modelid);
			if(GetMoney(playerid) < cost)
			{
				Error(playerid, "Uang anda tidak mencukupi.!");
				return 1;
			}
			new count = 0, limit = MAX_PLAYER_VEHICLE + pData[playerid][pVip];
			foreach(new ii : PVehicles)
			{
				if(pvData[ii][cOwner] == pData[playerid][pID])
					count++;
			}
			if(count >= limit)
			{
				Error(playerid, "Slot kendaraan anda sudah penuh, silahkan jual beberapa kendaraan anda terlebih dahulu!");
				return 1;
			}
			TakeMoney(playerid, cost);
			new cQuery[1024];
			new Float:x,Float:y,Float:z, Float:a;
			new model, color1, color2;
			color1 = 0;
			color2 = 0;
			model = modelid;
			x = 1798.24;
			y = -1791.35;
			z = 13.53;
			a = 94.50;
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "INSERT INTO `vehicle` (`owner`, `model`, `color1`, `color2`, `price`, `x`, `y`, `z`, `a`) VALUES (%d, %d, %d, %d, %d, '%f', '%f', '%f', '%f')", pData[playerid][pID], model, color1, color2, cost, x, y, z, a);
			mysql_tquery(g_SQL, cQuery, "OnVehBuyPV", "ddddddffff", playerid, pData[playerid][pID], model, color1, color2, cost, x, y, z, a);
			return 1;
		}
		else
		{
			pData[playerid][pBuyPvModel] = 0;
		}
	}
	if(dialogid == DIALOG_BUYPVCP_VIPCONFIRM)
	{
		new modelid = pData[playerid][pBuyPvModel];
		if(response)
		{
			if(modelid <= 0) return Error(playerid, "Invalid model id.");
			new cost = GetVipVehicleCost(modelid);
			if(pData[playerid][pGold] < cost)
			{
				Error(playerid, "Uang anda tidak mencukupi.!");
				return 1;
			}
			new count = 0, limit = MAX_PLAYER_VEHICLE + pData[playerid][pVip];
			foreach(new ii : PVehicles)
			{
				if(pvData[ii][cOwner] == pData[playerid][pID])
					count++;
			}
			if(count >= limit)
			{
				Error(playerid, "Slot kendaraan anda sudah penuh, silahkan jual beberapa kendaraan anda terlebih dahulu!");
				return 1;
			}
			pData[playerid][pGold] -= cost;
			new cQuery[1024];
			new Float:x,Float:y,Float:z, Float:a;
			new model, color1, color2;
			color1 = 0;
			color2 = 0;
			model = modelid;
			x = 1798.24;
			y = -1791.35;
			z = 13.53;
			a = 94.50;
			mysql_format(g_SQL, cQuery, sizeof(cQuery), "INSERT INTO `vehicle` (`owner`, `model`, `color1`, `color2`, `price`, `x`, `y`, `z`, `a`) VALUES (%d, %d, %d, %d, %d, '%f', '%f', '%f', '%f')", pData[playerid][pID], model, color1, color2, cost, x, y, z, a);
			mysql_tquery(g_SQL, cQuery, "OnVehBuyVIPPV", "ddddddffff", playerid, pData[playerid][pID], model, color1, color2, cost, x, y, z, a);
			return 1;
		}
		else
		{
			pData[playerid][pBuyPvModel] = 0;
		}
	}
	/*if(dialogid == DIALOG_SALARY)
	{
		if(!response)
		{
			ListPage[playerid]--;
			if(ListPage[playerid] < 0)
			{
				ListPage[playerid] = 0;
				return 1;
			}
		}
		else
		{
			ListPage[playerid]++;
		}

		DisplaySalary(playerid);
		return 1;
	}*/
	if(dialogid == DIALOG_PAYCHECK)
	{
		if(response)
		{
			if(pData[playerid][pPaycheck] < 3600) return Error(playerid, "Sekarang belum waktunya anda mengambil paycheck.");

			new query[512];
			mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM salary WHERE owner='%d' ORDER BY id ASC LIMIT 30", pData[playerid][pID]);
			mysql_query(g_SQL, query);
			new rows = cache_num_rows();
			if(rows)
			{
				new list[2000], date[30], info[16], money, totalduty, gajiduty, totalsal, total, pajak, hasil;

				totalduty = pData[playerid][pOnDutyTime] + pData[playerid][pTaxiTime];
				for(new i; i < rows; ++i)
				{
					cache_get_value_name(i, "info", info);
					cache_get_value_name(i, "date", date);
					cache_get_value_name_int(i, "money", money);
					totalsal += money;
				}

				if(totalduty > 600)
				{
					gajiduty = 600;
				}
				else
				{
					gajiduty = totalduty;
				}
				total = gajiduty + totalsal;
				pajak = total / 100 * 10;
				hasil = total - pajak;

				format(list, sizeof(list), "Total gaji yang masuk ke rekening bank anda adalah: "LG_E"%s", FormatMoney(hasil));
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "Paycheck", list, "Close", "");
				pData[playerid][pBankMoney] += hasil;
				Server_MinMoney(hasil);
				pData[playerid][pPaycheck] = 0;
				pData[playerid][pOnDutyTime] = 0;
				pData[playerid][pTaxiTime] = 0;
				mysql_format(g_SQL, query, sizeof(query), "DELETE FROM salary WHERE owner='%d'", pData[playerid][pID]);
				mysql_query(g_SQL, query);
			}
			else
			{
				new list[2000], totalduty, gajiduty, total, pajak, hasil;

				totalduty = pData[playerid][pOnDutyTime] + pData[playerid][pTaxiTime];

				if(totalduty > 600)
				{
					gajiduty = 600;
				}
				else
				{
					gajiduty = totalduty;
				}
				total = gajiduty;
				pajak = total / 100 * 10;
				hasil = total - pajak;

				format(list, sizeof(list), "Total gaji yang masuk ke rekening bank anda adalah: "LG_E"%s", FormatMoney(hasil));
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "Paycheck", list, "Close", "");
				pData[playerid][pBankMoney] += hasil;
				Server_MinMoney(hasil);
				pData[playerid][pPaycheck] = 0;
				pData[playerid][pOnDutyTime] = 0;
				pData[playerid][pTaxiTime] = 0;
			}
		}
	}
	// if(dialogid == DIALOG_KUOTA)
	// {
	// 	if(response)
	// 	{
	// 		switch(listitem)
	// 		{
	// 			case 0:
	// 			{
	// 				if(pData[playerid][pPhoneCredit] < 3)
	// 					return Error(playerid, "Pulsa anda tidak mencukupi");

	// 				pData[playerid][pKuota] += 512000;
	// 				pData[playerid][pPhoneCredit] -= 3;
	// 				Servers(playerid, "Berhasil membeli Kuota 512mb");
	// 			}
	// 			case 1:
	// 			{
	// 				if(pData[playerid][pPhoneCredit] < 6)
	// 					return Error(playerid, "Pulsa anda tidak mencukupi");

	// 				pData[playerid][pKuota] += 1000000;
	// 				pData[playerid][pPhoneCredit] -= 6;
	// 				Servers(playerid, "Berhasil membeli Kuota 1gb");
	// 			}
	// 			case 2:
	// 			{
	// 				if(pData[playerid][pPhoneCredit] < 12)
	// 					return Error(playerid, "Pulsa anda tidak mencukupi");

	// 				pData[playerid][pKuota] += 2000000;
	// 				pData[playerid][pPhoneCredit] -= 6;
	// 				Servers(playerid, "Berhasil membeli Kuota 2gb");
	// 			}
	// 		}
	// 	}
	// }
	if(dialogid == DIALOG_PICKUPVEH)
	{
		if(response)
		{
		    foreach(new gkid : Garkot)
			{
				if(IsPlayerInRangeOfPoint(playerid, 3.5, gkData[gkid][gkX], gkData[gkid][gkY],gkData[gkid][gkZ]))
				{
		 			new i = ReturnPVehParkID(playerid, (listitem + 1));

					if(pvData[i][cPark] != -1)
					{
						pvData[i][cPark] = -1;
						pvData[i][cClaim] = 0;

						pvData[i][cPosX] = gkData[gkid][sgkX];
						pvData[i][cPosY] = gkData[gkid][sgkY];
						pvData[i][cPosZ] = gkData[gkid][sgkZ];
						pvData[i][cPosA] = gkData[gkid][sgkA];
						SuccesMsg(playerid, "Kendaraan berhasil diambil");
						OnPlayerVehicleRespawn(i);

						pvData[i][cLocked] = 0;
						SwitchVehicleDoors(pvData[i][cVeh], false);

						PutPlayerInVehicle(playerid, pvData[i][cVeh], 0);
						SetVehiclePos(pvData[i][cVeh], gkData[gkid][sgkX], gkData[gkid][sgkY], gkData[gkid][sgkZ]);
						SwitchVehicleEngine(pvData[i][cVeh], true);
					}
				}
			}
		}
	}
	if(dialogid == DIALOG_CONTAINER)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0://Ocean Dock 1
				{
					if(pData[playerid][pJobTime] > 0)
					{
						Error(playerid, "Anda masih mempunyai delays job untuk "RED_E"%d"WHITE_E"Detik", pData[playerid][pJobTime]);
						return 1;
					}

				    if(DialogHauling[0] == false) // Kalau False atau tidak dipilih
				    {
					    DialogHauling[0] = true; // Dialog 0 telah di pilih
					    DialogSaya[playerid][0] = true;
						SendClientMessage(playerid, COLOR_ARWIN,"CONTAINER: {FFFFFF}Go to marked checkpoint on your map");
						SetPlayerRaceCheckpoint(playerid, 1, -591.8328, -550.5755, 25.5296, 0.0, 0.0, 0.0, 10.0);
						pData[playerid][pSedangContainer] = 1;
					}
					else
					    Error(playerid, "Container Missions already taken by Someone");
				}
				case 1://Ocean Dock 1
				{
					if(pData[playerid][pJobTime] > 0)
					{
						Error(playerid, "Anda masih mempunyai delays job untuk "RED_E"%d"WHITE_E"Detik", pData[playerid][pJobTime]);
						return 1;
					}

				    if(DialogHauling[1] == false) // Kalau False atau tidak dipilih
				    {
					    DialogHauling[1] = true; // Dialog 0 telah di pilih
					    DialogSaya[playerid][1] = true;
						SendClientMessage(playerid, COLOR_ARWIN,"CONTAINER: {FFFFFF}Go to marked checkpoint on your map");
						SetPlayerRaceCheckpoint(playerid, 1, -591.8328, -550.5755, 25.5296, 0.0, 0.0, 0.0, 10.0);
						pData[playerid][pSedangContainer] = 3;
					}
					else
					    Error(playerid, "Container Missions already taken by Someone");
				}
				case 2://Ocean Dock 1
				{
					if(pData[playerid][pJobTime] > 0)
					{
						Error(playerid, "Anda masih mempunyai delays job untuk "RED_E"%d"WHITE_E"Detik", pData[playerid][pJobTime]);
						return 1;
					}

				    if(DialogHauling[2] == false) // Kalau False atau tidak dipilih
				    {
					    DialogHauling[2] = true; // Dialog 0 telah di pilih
					    DialogSaya[playerid][2] = true;
						SendClientMessage(playerid, COLOR_ARWIN,"CONTAINER: {FFFFFF}Go to marked checkpoint on your map");
						SetPlayerRaceCheckpoint(playerid, 1, -591.8328, -550.5755, 25.5296, 0.0, 0.0, 0.0, 10.0);
						pData[playerid][pSedangContainer] = 5;
					}
					else
					    Error(playerid, "Container Missions already taken by Someone");
				}
				case 3://Ocean Dock 1
				{
					if(pData[playerid][pJobTime] > 0)
					{
						Error(playerid, "Anda masih mempunyai delays job untuk "RED_E"%d"WHITE_E"Detik", pData[playerid][pJobTime]);
						return 1;
					}

				    if(DialogHauling[3] == false) // Kalau False atau tidak dipilih
				    {
					    DialogHauling[3] = true; // Dialog 0 telah di pilih
					    DialogSaya[playerid][3] = true;
						SendClientMessage(playerid, COLOR_ARWIN,"CONTAINER: {FFFFFF}Go to marked checkpoint on your map");
						SetPlayerRaceCheckpoint(playerid, 1, -591.8328, -550.5755, 25.5296, 0.0, 0.0, 0.0, 10.0);
						pData[playerid][pSedangContainer] = 7;
					}
					else
					    Error(playerid, "Container Missions already taken by Someone");
				}
				case 4://Ocean Dock 1
				{
					if(pData[playerid][pJobTime] > 0)
					{
						Error(playerid, "Anda masih mempunyai delays job untuk "RED_E"%d"WHITE_E"Detik", pData[playerid][pJobTime]);
						return 1;
					}

				    if(DialogHauling[4] == false) // Kalau False atau tidak dipilih
				    {
					    DialogHauling[4] = true; // Dialog 0 telah di pilih
					    DialogSaya[playerid][4] = true;
						SendClientMessage(playerid, COLOR_ARWIN,"CONTAINER: {FFFFFF}Go to marked checkpoint on your map");
						SetPlayerRaceCheckpoint(playerid, 1, -591.8328, -550.5755, 25.5296, 0.0, 0.0, 0.0, 10.0);
						pData[playerid][pSedangContainer] = 9;
					}
					else
					    Error(playerid, "Container Missions already taken by Someone");
				}
				case 5://Ocean Dock 1
				{
					if(pData[playerid][pJobTime] > 0)
					{
						Error(playerid, "Anda masih mempunyai delays job untuk "RED_E"%d"WHITE_E"Detik", pData[playerid][pJobTime]);
						return 1;
					}

				    if(DialogHauling[5] == false) // Kalau False atau tidak dipilih
				    {
					    DialogHauling[5] = true; // Dialog 0 telah di pilih
					    DialogSaya[playerid][5] = true;
						SendClientMessage(playerid, COLOR_ARWIN,"CONTAINER: {FFFFFF}Go to marked checkpoint on your map");
						SetPlayerRaceCheckpoint(playerid, 1, -591.8328, -550.5755, 25.5296, 0.0, 0.0, 0.0, 10.0);
						pData[playerid][pSedangContainer] = 11;
					}
					else
					    Error(playerid, "Container Missions already taken by Someone");
				}
				case 6://Ocean Dock 1
				{
					if(pData[playerid][pJobTime] > 0)
					{
						Error(playerid, "Anda masih mempunyai delays job untuk "RED_E"%d"WHITE_E"Detik", pData[playerid][pJobTime]);
						return 1;
					}

				    if(DialogHauling[6] == false) // Kalau False atau tidak dipilih
				    {
					    DialogHauling[6] = true; // Dialog 0 telah di pilih
					    DialogSaya[playerid][6] = true;
						SendClientMessage(playerid, COLOR_ARWIN,"CONTAINER: {FFFFFF}Go to marked checkpoint on your map");
						SetPlayerRaceCheckpoint(playerid, 1, -591.8328, -550.5755, 25.5296, 0.0, 0.0, 0.0, 10.0);
						pData[playerid][pSedangContainer] = 13;
					}
					else
					    Error(playerid, "Container Missions already taken by Someone");
				}
			}
		}
	}
	if(dialogid == DIALOG_BOOMBOX)
    {
    	if(!response)
     	{
            SendClientMessage(playerid, COLOR_WHITE, "* Kamu Membatalkan Music");
        	return 1;
        }
		switch(listitem)
  		{
			case 0:
			{
			 	if(GetPVarType(playerid, "BBArea"))
			    {
					SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, "** %s Mematikan Boombox.", ReturnName(playerid));
			        foreach(new i : Player)
					{
			            if(IsPlayerInDynamicArea(i, GetPVarInt(playerid, "BBArea")))
			            {
			                StopStream(i);
						}
					}
			        DeletePVar(playerid, "BBStation");
				}
				SendClientMessage(playerid, COLOR_WHITE, "* Kamu Telah Mematikan Boomboxnya");
			}
			case 1:
			{
				ShowPlayerDialog(playerid,DIALOG_BOOMBOX1,DIALOG_STYLE_INPUT, "Boombox Input URL", "Please put a Music URL to play the Music", "Play", "Cancel");
			}
        }
		return 1;
	}
	if(dialogid == DIALOG_BOOMBOX1)//SET URL
	{
		if(response == 1)
		{
		    if(isnull(inputtext))
		    {
		        Error(playerid, "Kamu Tidak Menulis Apapun");
		        return 1;
		    }
		    if(strlen(inputtext))
		    {
		        if(GetPVarType(playerid, "PlacedBB"))
				{
				    foreach(new i : Player)
					{
						if(IsPlayerInDynamicArea(i, GetPVarInt(playerid, "BBArea")))
						{
							PlayStream(i, inputtext, GetPVarFloat(playerid, "BBX"), GetPVarFloat(playerid, "BBY"), GetPVarFloat(playerid, "BBZ"), 30.0, 1);
				  		}
				  	}
			  		SetPVarString(playerid, "BBStation", inputtext);
				}
			}
		}
		else
		{
		    return 1;
		}
	}
	if(dialogid == DIALOG_MODPOSX)
	{
	    if(response)
	    {
	        if(!IsPlayerInAnyVehicle(playerid))
	            return Error(playerid, "You're no longer inside a Valid Player Vehicle.");

	        new veh = pData[playerid][pTargetVehicle];
			new Float:posisi = floatstr(inputtext), Float:x, Float:y, Float:z, Float:a;
			GetPlayerPos(playerid, x, y, z);
			GetVehicleZAngle(pvData[veh][cVeh], a);

			pvData[veh][cToyPosX][selectslot[playerid]] = posisi;
			DestroyDynamicObject(pvData[veh][cToy][selectslot[playerid]]);
			Servers(playerid, "You've successfully adjusted X position to %f", posisi);

			new carid = GetPlayerVehicleID(playerid);
			pvData[veh][cToy][selectslot[playerid]] = CreateDynamicObject(pvData[veh][cToyID][selectslot[playerid]], x, y, z, 0, 0, a, -1, -1, -1, 50.0, 0.0);
            AttachDynamicObjectToVehicle(pvData[veh][cToy][selectslot[playerid]], carid, posisi, pvData[veh][cToyPosY][selectslot[playerid]], pvData[veh][cToyPosZ][selectslot[playerid]], pvData[veh][cToyRotX][selectslot[playerid]], pvData[veh][cToyRotY][selectslot[playerid]], pvData[veh][cToyRotZ][selectslot[playerid]]);
			UpdatePlayerStreamer(playerid);
			callcmd::vtoys(playerid, "");
		}
		return 1;
	}
	if(dialogid == DIALOG_MODPOSY)
	{
	    if(response)
	    {
	        if(!IsPlayerInAnyVehicle(playerid))
	            return Error(playerid, "You're no longer inside a Valid Player Vehicle.");

	        new veh = pData[playerid][pTargetVehicle];
			new Float:posisi = floatstr(inputtext), Float:x, Float:y, Float:z, Float:a;
			GetPlayerPos(playerid, x, y, z);
			GetVehicleZAngle(pvData[veh][cVeh], a);
			new carid = GetPlayerVehicleID(playerid);

			pvData[veh][cToyPosY][selectslot[playerid]] = posisi;
			DestroyDynamicObject(pvData[veh][cToy][selectslot[playerid]]);
			Servers(playerid, "You've successfully adjusted Y position to %f", posisi);

			pvData[veh][cToy][selectslot[playerid]] = CreateDynamicObject(pvData[veh][cToyID][selectslot[playerid]], x, y, z, 0, 0, a, -1, -1, -1, 50.0, 0.0);
            AttachDynamicObjectToVehicle(pvData[veh][cToy][selectslot[playerid]], carid, pvData[veh][cToyPosX][selectslot[playerid]], posisi, pvData[veh][cToyPosZ][selectslot[playerid]], pvData[veh][cToyRotX][selectslot[playerid]], pvData[veh][cToyRotY][selectslot[playerid]], pvData[veh][cToyRotZ][selectslot[playerid]]);
            UpdatePlayerStreamer(playerid);
            callcmd::vtoys(playerid, "");
		}
		return 1;
	}
	if(dialogid == DIALOG_MODPOSZ)
	{
	    if(response)
	    {
	        if(!IsPlayerInAnyVehicle(playerid))
	            return Error(playerid, "You're no longer inside a Valid Player Vehicle.");

	        new veh = pData[playerid][pTargetVehicle];
			new Float:posisi = floatstr(inputtext), Float:x, Float:y, Float:z, Float:a;
			GetPlayerPos(playerid, x, y, z);
			GetVehicleZAngle(pvData[veh][cVeh], a);
			new carid = GetPlayerVehicleID(playerid);

			pvData[veh][cToyPosZ][selectslot[playerid]] = posisi;
			DestroyDynamicObject(pvData[veh][cToy][selectslot[playerid]] );
			Servers(playerid, "You've successfully adjusted Z position to %f", posisi);

			pvData[veh][cToy][selectslot[playerid]] = CreateDynamicObject(pvData[veh][cToyID][selectslot[playerid]], x, y, z, 0, 0, a, -1, -1, -1, 50.0, 0.0);
            AttachDynamicObjectToVehicle(pvData[veh][cToy][selectslot[playerid]], carid, pvData[veh][cToyPosX][selectslot[playerid]], pvData[veh][cToyPosY][selectslot[playerid]], posisi, pvData[veh][cToyRotX][selectslot[playerid]], pvData[veh][cToyRotY][selectslot[playerid]], pvData[veh][cToyRotZ][selectslot[playerid]]);
            UpdatePlayerStreamer(playerid);
            callcmd::vtoys(playerid, "");
		}
		return 1;
	}
	if(dialogid == DIALOG_MODROTX)
	{
	    if(response)
	    {
	        if(!IsPlayerInAnyVehicle(playerid))
	            return Error(playerid, "You're no longer inside a Valid Player Vehicle.");

	        new veh = pData[playerid][pTargetVehicle];
	        new carid = GetPlayerVehicleID(playerid);
			new Float:posisi = floatstr(inputtext), Float:x, Float:y, Float:z, Float:a;
			GetPlayerPos(playerid, x, y, z);
			GetVehicleZAngle(pvData[veh][cVeh], a);

			pvData[veh][cToyRotX][selectslot[playerid]] = posisi;
			DestroyDynamicObject(pvData[veh][cToy][selectslot[playerid]]);
			Servers(playerid, "You've successfully adjusted X rotation to %f", posisi);

			pvData[veh][cToy][selectslot[playerid]] = CreateDynamicObject(pvData[veh][cToyID][selectslot[playerid]], x, y, z, 0, 0, a, -1, -1, -1, 50.0, 0.0);
            AttachDynamicObjectToVehicle(pvData[veh][cToy][selectslot[playerid]], carid, pvData[veh][cToyPosX][selectslot[playerid]], pvData[veh][cToyPosY][selectslot[playerid]], pvData[veh][cToyPosZ][selectslot[playerid]], posisi, pvData[veh][cToyRotY][selectslot[playerid]], pvData[veh][cToyRotZ][selectslot[playerid]]);
            UpdatePlayerStreamer(playerid);
            callcmd::vtoys(playerid, "");
		}
		return 1;
	}
	if(dialogid == DIALOG_MODROTY)
	{
	    if(response)
	    {
	        if(!IsPlayerInAnyVehicle(playerid))
	            return Error(playerid, "You're no longer inside a Valid Player Vehicle.");

	        new veh = pData[playerid][pTargetVehicle];
	        new carid = GetPlayerVehicleID(playerid);
			new Float:posisi = floatstr(inputtext), Float:x, Float:y, Float:z, Float:a;
			GetPlayerPos(playerid, x, y, z);
			GetVehicleZAngle(pvData[veh][cVeh], a);

			pvData[veh][cToyRotY][selectslot[playerid]] = posisi;
			DestroyDynamicObject(pvData[veh][cToy][selectslot[playerid]]);
			Servers(playerid, "You've successfully adjusted Y rotation to %f", posisi);

			pvData[veh][cToy][selectslot[playerid]] = CreateDynamicObject(pvData[veh][cToyID][selectslot[playerid]], x, y, z, 0, 0, a, -1, -1, -1, 50.0, 0.0);
            AttachDynamicObjectToVehicle(pvData[veh][cToy][selectslot[playerid]], carid, pvData[veh][cToyPosX][selectslot[playerid]], pvData[veh][cToyPosY][selectslot[playerid]], pvData[veh][cToyPosZ][selectslot[playerid]], pvData[veh][cToyRotX][selectslot[playerid]], posisi, pvData[veh][cToyRotZ][selectslot[playerid]]);
            UpdatePlayerStreamer(playerid);
            callcmd::vtoys(playerid, "");
		}
		return 1;
	}
	if(dialogid == DIALOG_MODROTZ)
	{
	    if(response)
	    {
	        if(!IsPlayerInAnyVehicle(playerid))
	            return Error(playerid, "You're no longer inside a Valid Player Vehicle.");

	        new veh = pData[playerid][pTargetVehicle];
	        new carid = GetPlayerVehicleID(playerid);
			new Float:posisi = floatstr(inputtext), Float:x, Float:y, Float:z, Float:a;
			GetPlayerPos(playerid, x, y, z);
			GetVehicleZAngle(pvData[veh][cVeh], a);

			pvData[veh][cToyRotZ][selectslot[playerid]] = posisi;
			DestroyDynamicObject(pvData[veh][cToy][selectslot[playerid]]);
			Servers(playerid, "You've successfully adjusted Z rotation to %f", posisi);

			pvData[veh][cToy][selectslot[playerid]] = CreateDynamicObject(pvData[veh][cToyID][selectslot[playerid]], x, y, z, 0, 0, a, -1, -1, -1, 50.0, 0.0);
            AttachDynamicObjectToVehicle(pvData[veh][cToy][selectslot[playerid]], carid, pvData[veh][cToyPosX][selectslot[playerid]], pvData[veh][cToyPosY][selectslot[playerid]], pvData[veh][cToyPosZ][selectslot[playerid]], pvData[veh][cToyRotX][selectslot[playerid]], pvData[veh][cToyRotY][selectslot[playerid]], posisi);
            UpdatePlayerStreamer(playerid);
            callcmd::vtoys(playerid, "");
		}
		return 1;
	}
	if(dialogid == DIALOG_MODREFRESH)
	{
	    new carid = GetPlayerVehicleID(playerid);
	    if(response)
	    {
	        switch(listitem)
	        {
				case 0:
				{
				    new veh = pData[playerid][pTargetVehicle];
					for(new idx = 0; idx < 5; idx ++)
					{
					    if(pvData[veh][cToyID][idx] != 0)
					    {
							new Float:x, Float:y, Float:z, Float:a;
							GetPlayerPos(playerid, x, y, z);
							GetVehicleZAngle(carid, a);

							DestroyDynamicObject(pvData[veh][cToy][idx]);

							pvData[veh][cToy][idx] = CreateDynamicObject(pvData[veh][cToyID][idx], x, y, z, 0, 0, a, -1, -1, -1, 50.0, 0.0);

							AttachDynamicObjectToVehicle(pvData[veh][cToy][idx], carid, pvData[veh][cToyPosX][idx], pvData[veh][cToyPosY][idx], pvData[veh][cToyPosZ][idx], pvData[veh][cToyRotX][idx], pvData[veh][cToyRotY][idx], pvData[veh][cToyRotZ][idx]);

							UpdatePlayerStreamer(playerid);
							GameTextForPlayer(playerid, "Modification ~r~refreshed", 3000, 4);
							//InfoMsg(playerid, "You've successfully refreshed all modifications!");
						}
					}
				}
				case 1:
				{
				    new veh = pData[playerid][pTargetVehicle];
				    if(!Vehicle_IsOwner(playerid, veh))
				        return Error(playerid, "This option only for vehicle owner!");

                    for(new idx = 0; idx < 5; idx ++)
					{
					    DestroyDynamicObject(pvData[veh][cToy][idx]);
					    pvData[veh][cToyID][idx] = 0;
					    pvData[veh][cToyPosX][idx] = 0.000;
					    pvData[veh][cToyPosY][idx] = 0.000;
					    pvData[veh][cToyPosZ][idx] = 0.000;
					    pvData[veh][cToyRotX][idx] = 0.000;
					    pvData[veh][cToyRotY][idx] = 0.000;
					    pvData[veh][cToyRotZ][idx] = 0.000;
					}
					Servers(playerid, "You're removed all Modifications!");
				}
			}
		}
	}
	if(dialogid == DIALOG_MODSHOP)
	{
	    new carid = GetPlayerVehicleID(playerid);
		if(response)
		{
	        if(!IsPlayerInAnyVehicle(playerid))
	            return Error(playerid, "You're no longer inside a Valid Player Vehicle.");

			switch(listitem)
			{
				case 0: //Mod Slot 1
				{
				    new veh = pData[playerid][pTargetVehicle];
					selectslot[playerid] = 0;
					if(pvData[veh][cToyID][selectslot[playerid]] == 0)
					{
						ShowModshopModel(playerid);
					}
					else
					{
						ShowEditModshop(playerid);
					}
				}
				case 1: //Mod Slot 2
				{
				    new veh = pData[playerid][pTargetVehicle];
					selectslot[playerid] = 1;
					if(pvData[veh][cToyID][selectslot[playerid]] == 0)
					{
						ShowModshopModel(playerid);
					}
					else
					{
						ShowEditModshop(playerid);
					}
				}
				case 2: //Mod Slot 3
				{
				    new veh = pData[playerid][pTargetVehicle];
					selectslot[playerid] = 2;
					if(pvData[veh][cToyID][selectslot[playerid]] == 0)
					{
						ShowModshopModel(playerid);
					}
					else
					{
						ShowEditModshop(playerid);
					}
				}
				case 3: //Mod Slot 3
				{
				    new veh = pData[playerid][pTargetVehicle];
				    if(pData[playerid][pVip] < 1)
				        return Error(playerid, "This slot only for VIP Player!");

					if(!Vehicle_IsOwner(playerid, veh))
					    return Error(playerid, "You only can use this slot on your own vehicle!");

					selectslot[playerid] = 3;
					if(pvData[veh][cToyID][selectslot[playerid]] == 0)
					{
						ShowModshopModel(playerid);
					}
					else
					{
						ShowEditModshop(playerid);
					}
				}
				case 4: //Mod Slot 3
				{
				    new veh = pData[playerid][pTargetVehicle];

				    if(pData[playerid][pVip] < 1)
				        return Error(playerid, "This slot only for VIP Player!");

					if(!Vehicle_IsOwner(playerid, veh))
					    return Error(playerid, "You only can use this slot on your own vehicle!");

					selectslot[playerid] = 4;
					if(pvData[veh][cToyID][selectslot[playerid]] == 0)
					{
						ShowModshopModel(playerid);
					}
					else
					{
						ShowEditModshop(playerid);
					}
				}
				case 5:
				{
				    new veh = pData[playerid][pTargetVehicle];
					for(new idx = 0; idx < 5; idx ++)
					{
					    if(pvData[veh][cToyID][idx] != 0)
					    {
							new Float:x, Float:y, Float:z, Float:a;
							GetPlayerPos(playerid, x, y, z);
							GetVehicleZAngle(carid, a);

							DestroyDynamicObject(pvData[veh][cToy][idx]);

							pvData[veh][cToy][idx] = CreateDynamicObject(pvData[veh][cToyID][idx], x, y, z, 0, 0, a, -1, -1, -1, 50.0, 0.0);

							AttachDynamicObjectToVehicle(pvData[veh][cToy][idx], carid, pvData[veh][cToyPosX][idx], pvData[veh][cToyPosY][idx], pvData[veh][cToyPosZ][idx], pvData[veh][cToyRotX][idx], pvData[veh][cToyRotY][idx], pvData[veh][cToyRotZ][idx]);

							UpdatePlayerStreamer(playerid);
						}
					}
					GameTextForPlayer(playerid, "Modification ~r~refreshed", 3000, 4);
					//InfoMsg(playerid, "You've successfully refreshed all modifications!");
				}
				case 6:
				{
				    new veh = pData[playerid][pTargetVehicle];
                    for(new idx = 0; idx < 5; idx ++)
					{
					    DestroyDynamicObject(pvData[veh][cToy][idx]);
					    pvData[veh][cToyID][idx] = 0;
					    pvData[veh][cToyPosX][idx] = 0.000;
					    pvData[veh][cToyPosY][idx] = 0.000;
					    pvData[veh][cToyPosZ][idx] = 0.000;
					    pvData[veh][cToyRotX][idx] = 0.000;
					    pvData[veh][cToyRotY][idx] = 0.000;
					    pvData[veh][cToyRotZ][idx] = 0.000;
					}
					Servers(playerid, "You're removed all Modifications!");
				}
			}
		}
	}
	if(dialogid == DIALOG_MODEDIT)
	{
	    new carid = GetPlayerVehicleID(playerid);
	    if(response)
	    {
	        if(!IsPlayerInAnyVehicle(playerid))
	            return Error(playerid, "You're no longer inside a Valid Player Vehicle.");

			switch(listitem)
			{
			    case 0:
			    {
			        ShowModshopTD(playerid);
				}
				case 1:
				{
				    new veh = pData[playerid][pTargetVehicle];
				    pvEdit[playerid] = 1;
				    EditVehicleObject(playerid, GetPlayerVehicleID(playerid), pvData[veh][cToy][selectslot[playerid]]);
				}
				case 2:
				{
				    new veh = pData[playerid][pTargetVehicle];
				    DestroyDynamicObject(pvData[veh][cToy][selectslot[playerid]]);
				    pvData[veh][cToyID][selectslot[playerid]] = 0;
					pvData[veh][cToyPosX][selectslot[playerid]] = 0.000;
                	pvData[veh][cToyPosY][selectslot[playerid]] = 0.000;
                	pvData[veh][cToyPosZ][selectslot[playerid]] = 0.000;
                	pvData[veh][cToyRotX][selectslot[playerid]] = 0.000;
                	pvData[veh][cToyRotY][selectslot[playerid]] = 0.000;
                	pvData[veh][cToyRotZ][selectslot[playerid]] = 0.000;
                	Servers(playerid, "You've successfully removed Modification Slot: %d", selectslot[playerid]);
				}
				case 3:
				{
				    new veh = pData[playerid][pTargetVehicle];
				    new string[1280];
				    format(string, sizeof string, "Input new X Position\nCurrent X Position: %f", pvData[veh][cToyPosX][selectslot[playerid]]);
				    ShowPlayerDialog(playerid, DIALOG_MODPOSX, DIALOG_STYLE_INPUT, "Vehicle Modifications", string, "Adjust", "Cancel");
				}
				case 4:
				{
				    new veh = pData[playerid][pTargetVehicle];
				    new string[1280];
				    format(string, sizeof string, "Input new Y Position\nCurrent Y Position: %f", pvData[veh][cToyPosY][selectslot[playerid]]);
				    ShowPlayerDialog(playerid, DIALOG_MODPOSY, DIALOG_STYLE_INPUT, "Vehicle Modifications", string, "Adjust", "Cancel");
        		}
				case 5:
				{
				    new veh = pData[playerid][pTargetVehicle];
				    new string[1280];
				    format(string, sizeof string, "Input new Z Position\nCurrent Z Position: %f", pvData[veh][cToyPosZ][selectslot[playerid]]);
				    ShowPlayerDialog(playerid, DIALOG_MODPOSZ, DIALOG_STYLE_INPUT, "Vehicle Modifications", string, "Adjust", "Cancel");
				}
				case 6:
				{
				    new veh = pData[playerid][pTargetVehicle];
				    new string[1280];
				    format(string, sizeof string, "Input new X Rotation\nCurrent X Rotation: %f", pvData[veh][cToyRotX][selectslot[playerid]]);
				    ShowPlayerDialog(playerid, DIALOG_MODROTX, DIALOG_STYLE_INPUT, "Vehicle Modifications", string, "Adjust", "Cancel");
				}
				case 7:
				{
				    new veh = pData[playerid][pTargetVehicle];
				    new string[1280];
				    format(string, sizeof string, "Input new Y Rotation\nCurrent Y Rotation: %f", pvData[veh][cToyRotY][selectslot[playerid]]);
				    ShowPlayerDialog(playerid, DIALOG_MODROTY, DIALOG_STYLE_INPUT, "Vehicle Modifications", string, "Adjust", "Cancel");
				}
				case 8:
				{
				    new veh = pData[playerid][pTargetVehicle];
				    new string[1280];
				    format(string, sizeof string, "Input new Z Rotation\nCurrent Z Rotation: %f", pvData[veh][cToyRotZ][selectslot[playerid]]);
				    ShowPlayerDialog(playerid, DIALOG_MODROTZ, DIALOG_STYLE_INPUT, "Vehicle Modifications", string, "Adjust", "Cancel");
				}
				case 9:
				{
				    new veh = pData[playerid][pTargetVehicle];

					new Float:x, Float:y, Float:z, Float:a;
					GetPlayerPos(playerid, x, y, z);
					GetVehicleZAngle(pvData[veh][cVeh], a);

					DestroyDynamicObject(pvData[veh][cToy][selectslot[playerid]]);

					pvData[veh][cToy][selectslot[playerid]] = CreateDynamicObject(pvData[veh][cToyID][selectslot[playerid]], x, y, z, 0, 0, a, -1, -1, -1, 50.0, 0.0);
		            AttachDynamicObjectToVehicle(pvData[veh][cToy][selectslot[playerid]], carid, pvData[veh][cToyPosX][selectslot[playerid]], pvData[veh][cToyPosY][selectslot[playerid]], pvData[veh][cToyPosZ][selectslot[playerid]], pvData[veh][cToyRotX][selectslot[playerid]], pvData[veh][cToyRotY][selectslot[playerid]], pvData[veh][cToyRotZ][selectslot[playerid]]);

					UpdatePlayerStreamer(playerid);

		            Servers(playerid, "You've successfully refreshed Vehicle Modification slot %d", selectslot[playerid]);
				}
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_NEWBIE)
	{
		if(response)
		{
			if(strlen(inputtext) > 150)
        		return Error(playerid, "Text terlalu panjang.");

        	for(new i; i < MAX_NSBOARD; i++)
			{
				new string[150];
		    	FixText(inputtext);
		    	format(string,sizeof(string),"%s",ColouredText(inputtext));
		    	SetDynamicObjectMaterialText(NSBData[i][nsBoardID], 0, string, 130, "Ariel", 27, 1, -1, -16777216, 1);
			}
		}
		return 1;
	}
	//Phone
	if(dialogid == DIALOG_MDCPHONE)
	{
	    if(response)
	    {
		    new number = strval(inputtext);
		    new targetid = GetNumberOwner(number);

		    if(!number)
		        return ShowPlayerDialog(playerid, DIALOG_MDCPHONE, DIALOG_STYLE_INPUT, "Trace Phone", "ERROR: Invalid Phone Number!\nPlease Input Number Phone of the Target:", "Trace", "Cancel");

	        if (GetNumberOwner(number) == INVALID_PLAYER_ID)
	            return ShowPlayerDialog(playerid, DIALOG_MDCPHONE, DIALOG_STYLE_INPUT, "Trace Phone", "ERROR: There is no Civillian with that Phone Number!\nPlease Input Number Phone of the Target:", "Trace", "Cancel");

	        if (pData[targetid][pUsePhone] == 0)
	            return ShowPlayerDialog(playerid, DIALOG_MDCPHONE, DIALOG_STYLE_INPUT, "Trace Phone", "ERROR: The Target Phone is Offline\nPlease Input Number Phone of the Target:", "Trace", "Cancel");

			new Float:pz[3];
			GetPlayerPos(targetid, pz[0], pz[1], pz[2]);
			SetPlayerRaceCheckpoint(playerid, 2, pz[0], pz[1], pz[2], pz[0], pz[1], pz[2], 3);
			Servers(playerid, "The target marker is on your radar.");
		}
	}
	if(dialogid == DIALOG_MDCPLATE)
	{
	    if(response)
	    {
         	foreach(new i: PVehicles)
	        {
	            if (!strcmp("NoHave", inputtext) || !strcmp("none", inputtext) || !strcmp("NONE", inputtext))
	                return Error(playerid, "There is no specified vehicle plate 'NoHave' or 'NONE'");

	        	if(!strcmp(pvData[i][cPlate], inputtext, true))
	        	{
	        	    if(IsValidVehicle(pvData[i][cVeh]))
	        	    {
		        	    new Float:pos[3];
		        	    GetVehiclePos(pvData[i][cVeh], pos[0], pos[1], pos[2]);
		        	    SetPlayerRaceCheckpoint(playerid,2, pos[0], pos[1], pos[2], pos[0], pos[1], pos[2], 4);
		        	    SendClientMessage(playerid, COLOR_SERVER, "MDC: {FFFFFF}Target founded, red checkpoints has been added on your radar.");
					}
				}
			}
		}
	}
	if(dialogid == DIALOG_FINDPERSON)
	{
	    new targetid = pData[playerid][pTarget];
	    if(response)
	    {
	    	if(listitem == 0)
	    	{
	    		Error(playerid, "Failed viewing Unpaid Ticket, reason: No Sistem(Leaving server)");
	    		return 1;
	    	}
	    	if(listitem == 1)
	    	{
	    		if(targetid == INVALID_PLAYER_ID)
	                Error(playerid, "Failed viewing personal data, reason: That person is no longer valid(Leaving server)");

				ShowPersonalData(playerid, targetid);
	    	}
		}
		else
		{
			callcmd::mdc(playerid, "");
		}
	}
	if(dialogid == DIALOG_FINDPERSONID)
	{
	    if(response)
	    {
	        new targetid;
	        if(sscanf(inputtext, "u", targetid))
	            return ShowPlayerDialog(playerid, DIALOG_FINDPERSONID, DIALOG_STYLE_INPUT, "Citizens Information", "ERROR: MDC Cannot found that person!\nPlease input the ID or Player Name for the Target Information:", "Search", "Close");

			if(targetid == INVALID_PLAYER_ID)
	            return ShowPlayerDialog(playerid, DIALOG_FINDPERSONID, DIALOG_STYLE_INPUT, "Citizens Information", "ERROR: MDC Cannot found that person!\nPlease input the ID or Player Name for the Target Information:", "Search", "Close");

			pData[playerid][pTarget] = targetid;
			new title[40];
			format(title, sizeof(title), "%s MDC Informations", GetName(targetid));
			ShowPlayerDialog(playerid, DIALOG_FINDPERSON, DIALOG_STYLE_LIST, title, "View Unpaid Ticket(Next)\nView Personal Data", "Select", "Close");
			SendClientMessageEx(playerid, COLOR_SERVER, "MDC: {FFFFFF}Target Founded with Specifier name {FFFF00}%s", GetName(targetid));

		}
		else
		{
			callcmd::mdc(playerid, "");
		}
	}
	if(dialogid == DIALOG_MDC)
	{
	    if(response)
	    {
	        if(listitem == 0)
	        {
	        	Dialog_Show(playerid, DialogMDCSearchName, DIALOG_STYLE_INPUT, "MDC: Search name", "Please input name:", "Search", "back");
	        }
	        if(listitem == 1)
	        {
	            ShowPlayerDialog(playerid, DIALOG_MDCPLATE, DIALOG_STYLE_INPUT, "Trace Plate", "Please Input Number Plate of Target Vehicle:", "Trace", "Cancel");
			}
			if(listitem == 2)
			{
	            ShowPlayerDialog(playerid, DIALOG_MDCPHONE, DIALOG_STYLE_INPUT, "Trace Phone", "Please Input Number Phone of the Target:", "Trace", "Cancel");
			}
			if(listitem == 3)
			{
			    ShowPlayerDialog(playerid, DIALOG_FINDPERSONID, DIALOG_STYLE_INPUT, "Citizens Information", "Please input the ID or Player Name for the Target Information:", "Search", "Close");
			}
		}
	}
	if(dialogid == DIALOG_INSURANCE)
	{
	    if(!response) return 1;
		SetPVarInt(playerid, "ClickedVeh", ReturnPlayerVehID(playerid, (listitem + 1)));
		new i = GetPVarInt(playerid, "ClickedVeh");
		if(GetMoney(playerid) < 500) return ErrorMsg(playerid, "Anda butuh $500 untuk mengambil Service Insurasi.");
		if(pvData[i][cClaim] == 1)
		{
			pvData[i][cClaim] = 0;

			OnPlayerVehicleRespawn(i);

			new randspawn = random(sizeof(Random_Insu));

			pvData[i][cPosX] = Random_Insu[randspawn][0];
			pvData[i][cPosY] = Random_Insu[randspawn][1];
			pvData[i][cPosZ] = Random_Insu[randspawn][2];
			pvData[i][cPosA] = Random_Insu[randspawn][3];

			SetVehiclePos(pvData[i][cVeh], pvData[i][cPosX], pvData[i][cPosY], pvData[i][cPosZ], pvData[i][cPosA]);
	        SetValidVehicleHealth(pvData[i][cVeh], 1000);
			ValidRepairVehicle(pvData[i][cVeh]);
			SetVehicleFuel(pvData[i][cVeh], 50);
			Servers(playerid, "Kamu berhasil mengeluarkan {FFFF00}%s {FFFFFF}milikmu dari Service Insurasi!", GetVehicleModelName(pvData[i][cModel]));
			PutPlayerInVehicle(playerid, pvData[i][cVeh], 0);
			TakeMoney(playerid, 550);
		}
	}
	if(dialogid == DIALOG_AMOUNT)
	{
		if(!response) return 1;

		new
			itemid = AccountData[playerid][pSelectItem],
			string[64];

		if(itemid == -1) return ErrorMsg(playerid, "Kamu belum memilih barang apapun");

		strunpack(string, InventoryData[playerid][itemid][invItem]);

		if(strval(inputtext) < 0) return ErrorMsg(playerid, "Tidak bisa kurang dari 0");
		if(strval(inputtext) > InventoryData[playerid][itemid][invQuantity]) return ErrorMsg(playerid, "Kamu tidak memiliki %s sebanyak itu", string);

		SuccesMsg(playerid, "Set amount to %d", strval(inputtext));
		PlayerTextDrawSetString(playerid,  INFOINVE[playerid][11], sprintf("%d", strval(inputtext)));
		AccountData[playerid][pGiveAmount] = strval(inputtext);
	}
 	if(dialogid == DIALOG_GIVE)
	{
	    if(!response) return 1;
		new count = 0;

	    new Float:x,
	        Float:y,
	        Float:z,
			itemid = -1,
			string[32];

		GetPlayerPos(playerid, x, y, z);

		foreach(new userid : Player)
		{
			if(AccountData[userid][IsLoggedIn] && userid != playerid && IsPlayerInRangeOfPoint(userid, 2.0, x, y, z) && count++ == listitem)
			{
				if (!IsPlayerNearPlayer(playerid, userid, 6.0)) return ErrorMsg(playerid, "Anda tidak berada di dekat pemain itu.");
				if (userid == INVALID_PLAYER_ID) return ErrorMsg(playerid, "Id pemain tidak valid.");
				itemid = AccountData[playerid][pSelectItem];
				if (itemid == -1)
					return 0;

				strunpack(string, InventoryData[playerid][itemid][invItem]);

				if(AccountData[playerid][pGiveAmount] < 1) return ErrorMsg(playerid, "Kamu belum mengatur jumlah untuk di berikan");
				if(AccountData[playerid][pGiveAmount] > InventoryData[playerid][itemid][invQuantity]) return ErrorMsg(playerid, "Kamu tidak memiliki %s sebanyak itu", string);

				if (InventoryData[playerid][itemid][invQuantity] == 1)
				{
					if(IsInventoryFull(userid, string, AccountData[playerid][pGiveAmount])) return ErrorMsg(playerid, "Inventory yang ada kirimi penuh");

					new id = Inventory_Add(userid, string, InventoryData[playerid][itemid][invModel], AccountData[playerid][pGiveAmount]);

					if (id == -1)
						return ErrorMsg(playerid, "Slot Inventory player tersebut FULL.");

					SendActionMessage(playerid, sprintf("Mengeluarkan %s dan memberikannya kepada %s.", string, ReturnName(userid)));
					Inventory_Remove(playerid, string, AccountData[playerid][pGiveAmount]);
					Inventory_Update(playerid);
					Inventory_Close(playerid);
				}
				else
				{
					if(IsInventoryFull(userid, string, AccountData[playerid][pGiveAmount])) return ErrorMsg(playerid, "Inventory yang ada kirimi penuh");

					new id = Inventory_Add(userid, string, InventoryData[playerid][itemid][invModel], AccountData[playerid][pGiveAmount]);

					if (id == -1)
						return ErrorMsg(playerid, "Slot Inventory player tersebut FULL.");

					SendActionMessage(playerid, sprintf("Mengeluarkan %s dan memberikannya kepada %s.", string, ReturnName(userid)));
					Inventory_Remove(playerid, string, AccountData[playerid][pGiveAmount]);
					Inventory_Update(playerid);
					Inventory_Close(playerid);
				}
	    	}
		}
	    return 1;
	}
	if(dialogid == DIALOG_GOJEK)
    {
		if(response)
		{
		    new Float:x, Float:y, Float:z;
			GetPlayerPos(playerid, x, y, z);
            SendFactionMessage(6, COLOR_GREEN, "[GoJek] "WHITE_E"Orderan masuk atas nama %s", ReturnName(playerid));
	    	SendFactionMessage(6, COLOR_WHITE, "[Details] No.HP: %d // Lokasi: %s - Tujuan: %s", pData[playerid][pPhone], GetLocation(x, y, z), inputtext);
		}
	}
	if(dialogid == DIALOG_GOCAR)
    {
		if(response)
		{
		    new Float:x, Float:y, Float:z;
			GetPlayerPos(playerid, x, y, z);
            SendFactionMessage(6, COLOR_GREEN, "[GoCar] "WHITE_E"Orderan masuk atas nama %s", ReturnName(playerid));
	    	SendFactionMessage(6, COLOR_WHITE, "[Details] No.HP: %d // Lokasi: %s - Tujuan: %s", pData[playerid][pPhone], GetLocation(x, y, z), inputtext);
		}
	}
	if(dialogid == DIALOG_GOFOOD)
    {
		if(response)
		{
		    new Float:x, Float:y, Float:z;
			GetPlayerPos(playerid, x, y, z);
            SendFactionMessage(6, COLOR_GREEN, "[GoFood] "WHITE_E"Orderan masuk atas nama %s", ReturnName(playerid));
	    	SendFactionMessage(6, COLOR_WHITE, "[Pesanan] %s", inputtext);
	    	SendFactionMessage(6, COLOR_WHITE, "[Details] No.HP: %d // Tujuan: %s", pData[playerid][pPhone], GetLocation(x, y, z));
		}
	}
	if(dialogid == DIALOG_TOGGLEPHONE)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
				    new gstr[256];
				    format(gstr,sizeof(gstr),"{C6E2FF}iPhone 14 PRO milik %s\nNomor telepon: %d\nNama model: iPhone 14 PRO\nNomor serial: AS6R8127V1JKW\nIMEI (slot 1): 2374236342\nIMEI (slot 2): 8734563737", pData[playerid][pName], pData[playerid][pPhone]);
					ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "HandPhone - TentangPonsel", gstr, "Tutup","");
				}
			}
		}
	}
	if(dialogid == DIALOG_TWITTERNAME)
	{
		if(response)
		{
			if(pData[playerid][pTwitterNameCooldown] > 0)
			{
				Error(playerid, "X changename masih cooldown %d detik", pData[playerid][pTwitterNameCooldown]);
			}
			else
			{
				new query[512];
				format(pData[playerid][pTwittername], 64, inputtext);
				Info(playerid, "Kamu telah mengubah nama X kamu menjadi {0099ff}%s", inputtext);
				pData[playerid][pTwitterNameCooldown] = 600;

				mysql_format(g_SQL, query, sizeof(query), "UPDATE players SET twittername = '%s' WHERE reg_id = %i", inputtext, pData[playerid][pID]);
				mysql_tquery(g_SQL, query);
			}
		}
	}
    if(dialogid == DIALOG_XCHAT)
	{
		if(!response) return 1;


		strcpy(tweet, inputtext);
		Tweet_Add(playerid, inputtext);

		new i = -1;
		new line[512];
		new payout = strlen(tweet) * 10;
		new kuotamb = pData[playerid][pKuota]/1000;
		if(pData[playerid][pKuota] < payout)
			return Error(playerid, "Kuota anda sisa %dmb untuk mengirim %d Character", kuotamb, strlen(tweet));

		if(strlen(tweet) > 70)
		{
			i = strfind(tweet, " ", false, 60);
			if(i > 80 || i == -1) i = 70;

			// store the second line text
			line = " ";
			strcat(line, tweet[i]);

			// delete the rest from msg
			tweet[i] = EOS;
		}

	    new string[126];
		format(string, sizeof(string), "%s", pData[playerid][pTwittername]);
		TextDrawSetString(NameX, string);
		//
		format(string, sizeof(string), "%s", inputtext);
		TextDrawSetString(TextX, string);

		for(new f = 0; f < 26; f ++)
		{
			TextDrawShowForAll(NotifXHpDay[f]);
			TextDrawShowForAll(NameX);
			TextDrawShowForAll(TextX);
		}
		SetTimerEx("HIDEXCHAT", 8000, false, "d", playerid);
        PlayerPlaySound(playerid, 1097, 0.0, 0.0, 0.0);
    }
	if(dialogid == SVPOINT_SAPD)
    {
        new tstr[512];
        if(!response)
            return 1;

        switch(listitem+1)
        {
            case 1:
            {
                new modelid = 596;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {004BFF}Unit{004BFF} :", tstr, "Select", "Close");
            }
            case 2:
            {
                new modelid = 597;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {004BFF}Unit{004BFF} :", tstr, "Select", "Close");
            }
            case 3:
			{
				new modelid = 523;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {004BFF}Unit{004BFF} :", tstr, "Select", "Close");
			}
            case 4:
            {
                new modelid = 599;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {004BFF}Unit{004BFF} :", tstr, "Select", "Close");
            }
            case 5:
            {
                new modelid = 601;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {004BFF}Unit{004BFF} :", tstr, "Select", "Close");
            }
            case 6:
            {
                new modelid = 427;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {004BFF}Unit{004BFF} :", tstr, "Select", "Close");
            }
            case 7:
            {
                new modelid = 528;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {004BFF}Unit{004BFF} :", tstr, "Select", "Close");
            }
            case 8:
            {
                new modelid = 451;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {004BFF}Unit{004BFF} :", tstr, "Select", "Close");
            }
            case 9:
            {
                new modelid = 560;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {004BFF}Unit{004BFF} :", tstr, "Select", "Close");
            }
			case 10:
			{
				new modelid = 525;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {004BFF}Unit{004BFF} :", tstr, "Select", "Close");
			}
			case 11:
            {
                new modelid = 468;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {004BFF}Unit{004BFF} :", tstr, "Select", "Close");
            }
			case 12:
			{
				new modelid = 521;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {004BFF}Unit{004BFF} :", tstr, "Select", "Close");
			}
			case 13:
			{
				new modelid = 522;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {004BFF}Unit{004BFF} :", tstr, "Select", "Close");
			}
			case 14:
			{
				new modelid = 497;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {004BFF}Unit{004BFF} :", tstr, "Select", "Close");
			}
        }
    }
    if(dialogid == SVPOINT_SAGS)
    {
        new tstr[512];
        if(!response)
            return 1;

        switch(listitem+1)
        {
            case 1:
            {
                new modelid = 405;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""WHITE_E"Anda yakin ingin mengeluarkan kendaraan "GREEN_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "Vehicle Spawn (SAGS)", tstr, "Yes", "No");
            }
            case 2:
            {
                new modelid = 409;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""WHITE_E"Anda yakin ingin mengeluarkan kendaraan "GREEN_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "Vehicle Spawn (SAGS)", tstr, "Yes", "No");
            }
            case 3:
            {
                new modelid = 411;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""WHITE_E"Anda yakin ingin mengeluarkan kendaraan "GREEN_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "Vehicle Spawn (SAGS)", tstr, "Yes", "No");
            }
            case 4:
            {
                new modelid = 521;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""WHITE_E"Anda yakin ingin mengeluarkan kendaraan "GREEN_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "Vehicle Spawn (SAGS)", tstr, "Yes", "No");
            }
            case 5:
            {
                new modelid = 437;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""WHITE_E"Anda yakin ingin mengeluarkan kendaraan "GREEN_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "Vehicle Spawn (SAGS)", tstr, "Yes", "No");
            }
            case 6:
            {
                new modelid = 487;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""WHITE_E"Anda yakin ingin mengeluarkan kendaraan "GREEN_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "Vehicle Spawn (SAGS)", tstr, "Yes", "No");
            }
        }
    }
    if(dialogid == SVPOINT_SAMD)
    {
        new tstr[512];
        if(!response)
            return 1;

        switch(listitem+1)
        {
            case 1:
            {
                new modelid = 407;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {FFB6C1}Unit{FFB6C1} :", tstr, "Select", "Close");
            }
            case 2:
            {
                new modelid = 544;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {FFB6C1}Unit{FFB6C1} :", tstr, "Select", "Close");
            }
            case 3:
            {
                new modelid = 416;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {FFB6C1}Unit{FFB6C1} :", tstr, "Select", "Close");
            }
            case 4:
            {
                new modelid = 442;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {FFB6C1}Unit{FFB6C1} :", tstr, "Select", "Close");
            }
            case 5:
            {
                new modelid = 426;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {FFB6C1}Unit{FFB6C1} :", tstr, "Select", "Close");
            }
            case 6:
            {
                new modelid = 586;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {FFB6C1}Unit{FFB6C1} :", tstr, "Select", "Close");
            }
            case 7:
            {
                new modelid = 563;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {FFB6C1}Unit{FFB6C1} :", tstr, "Select", "Close");
            }
        }
    }
    if(dialogid == SVPOINT_SANEWS)
    {
        new tstr[512];
        if(!response)
            return 1;

        switch(listitem+1)
        {
            case 1:
            {
                new modelid = 582;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""WHITE_E"Anda yakin ingin mengeluarkan kendaraan "GREEN_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "Nexus Kendaraan Berita", tstr, "Yes", "No");
            }
            case 2:
            {
                new modelid = 418;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""WHITE_E"Anda yakin ingin mengeluarkan kendaraan "GREEN_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "Nexus Kendaraan Berita", tstr, "Yes", "No");
            }
            case 3:
            {
                new modelid = 413;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""WHITE_E"Anda yakin ingin mengeluarkan kendaraan "GREEN_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "Nexus Kendaraan Berita", tstr, "Yes", "No");
            }
            case 4:
            {
                new modelid = 405;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""WHITE_E"Anda yakin ingin mengeluarkan kendaraan "GREEN_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "Nexus Kendaraan Berita", tstr, "Yes", "No");
            }
            case 5:
            {
                new modelid = 461;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""WHITE_E"Anda yakin ingin mengeluarkan kendaraan "GREEN_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "Nexus Kendaraan Berita", tstr, "Yes", "No");
            }
            case 6:
            {
                new modelid = 488;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""WHITE_E"Anda yakin ingin mengeluarkan kendaraan "GREEN_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "Nexus Kendaraan Berita", tstr, "Yes", "No");
            }
        }
    }
	if(dialogid == SVPOINT_BENGKEL)
    {
        new tstr[512];
        if(!response)
            return 1;

        switch(listitem+1)
        {
            case 1:
            {
                new modelid = 525;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {DB881A}Unit{DB881A} :", tstr, "Select", "Close");
            }
        }
    }
    if(dialogid == SVPOINT_SACF)
    {
        new tstr[512];
        if(!response)
            return 1;

        switch(listitem+1)
        {
            case 1:
            {
                new modelid = 588;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {FF5000}Unit{FF5000} :", tstr, "Select", "Close");
            }
            case 2:
            {
                new modelid = 423;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""YELLOW_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus{FFFFFF} - {FF5000}}Unit{FF5000} :", tstr, "Select", "Close");
            }
        }
    }
	if(dialogid == SVPOINT_GOJEK)
    {
        new tstr[512];
        if(!response)
            return 1;

        switch(listitem+1)
        {
            case 1:
            {
                new modelid = 438;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""WHITE_E"Anda yakin ingin mengeluarkan kendaraan "GREEN_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "Nexus Kendaraan Maxim", tstr, "Yes", "No");
            }
            case 2:
            {
                new modelid = 420;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""WHITE_E"Anda yakin ingin mengeluarkan kendaraan "GREEN_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "Nexus Kendaraan Maxim", tstr, "Yes", "No");
            }
			case 3:
            {
                new modelid = 479;
                AccountData[playerid][pSvModelid] = modelid;
                format(tstr, sizeof(tstr), ""WHITE_E"Anda yakin ingin mengeluarkan kendaraan "GREEN_E"%s"WHITE_E"?", GetVehicleModelName(modelid));
                ShowPlayerDialog(playerid, SVPOINT_SPAWNVEH, DIALOG_STYLE_MSGBOX, "Nexus Kendaraan Maxim", tstr, "Yes", "No");
            }
        }
    }
	if(dialogid == SVPOINT_SPAWNVEH)
    {
        new fvid = Iter_Free(FactionVeh);
        new svid = pData[playerid][pGetSVPOINTID];
        new modelid = pData[playerid][pSvModelid];

		FactionVehicle[fvid][fvModel] = modelid;
        if(response)
        {
            if(svData[svid][svType] == 1) //SAPD
            {
                if(modelid == 597)
                {
                    FactionVehicle[fvid][fvPosX] = svData[svid][svPosX];
					FactionVehicle[fvid][fvPosY] = svData[svid][svPosY];
					FactionVehicle[fvid][fvPosZ] = svData[svid][svPosZ];
					FactionVehicle[fvid][fvPosA] = svData[svid][svPosA];

                    FactionVehicle[fvid][fvColor1] = 0;
                    FactionVehicle[fvid][fvColor2] = 1;

                    FactionVehicle[fvid][fvFaction] = 1;
					FactionVehicle[fvid][fvVeh] = CreateVehicle(modelid, FactionVehicle[fvid][fvPosX], FactionVehicle[fvid][fvPosY], FactionVehicle[fvid][fvPosZ], FactionVehicle[fvid][fvPosA], FactionVehicle[fvid][fvColor1], FactionVehicle[fvid][fvColor2], -1, 1);
					PutPlayerInVehicle(playerid, FactionVehicle[fvid][fvVeh], 0);
                }
				else if(modelid == 451)
				{
					FactionVehicle[fvid][fvPosX] = svData[svid][svPosX];
					FactionVehicle[fvid][fvPosY] = svData[svid][svPosY];
					FactionVehicle[fvid][fvPosZ] = svData[svid][svPosZ];
					FactionVehicle[fvid][fvPosA] = svData[svid][svPosA];

                    FactionVehicle[fvid][fvColor1] = 0;
                    FactionVehicle[fvid][fvColor2] = 1;

                    FactionVehicle[fvid][fvFaction] = 1;
					FactionVehicle[fvid][fvVeh] = CreateVehicle(modelid, FactionVehicle[fvid][fvPosX], FactionVehicle[fvid][fvPosY], FactionVehicle[fvid][fvPosZ], FactionVehicle[fvid][fvPosA], FactionVehicle[fvid][fvColor1], FactionVehicle[fvid][fvColor2], -1, 1);
					PutPlayerInVehicle(playerid, FactionVehicle[fvid][fvVeh], 0);
				}
				else if(modelid == 560)
                {
                    FactionVehicle[fvid][fvPosX] = svData[svid][svPosX];
					FactionVehicle[fvid][fvPosY] = svData[svid][svPosY];
					FactionVehicle[fvid][fvPosZ] = svData[svid][svPosZ];
					FactionVehicle[fvid][fvPosA] = svData[svid][svPosA];

                    FactionVehicle[fvid][fvColor1] = 0;
                    FactionVehicle[fvid][fvColor2] = 1;

                    FactionVehicle[fvid][fvFaction] = 1;
					FactionVehicle[fvid][fvVeh] = CreateVehicle(modelid, FactionVehicle[fvid][fvPosX], FactionVehicle[fvid][fvPosY], FactionVehicle[fvid][fvPosZ], FactionVehicle[fvid][fvPosA], FactionVehicle[fvid][fvColor1], FactionVehicle[fvid][fvColor2], -1, 1);
					PutPlayerInVehicle(playerid, FactionVehicle[fvid][fvVeh], 0);
                }
                else
                {
                    FactionVehicle[fvid][fvPosX] = svData[svid][svPosX];
					FactionVehicle[fvid][fvPosY] = svData[svid][svPosY];
					FactionVehicle[fvid][fvPosZ] = svData[svid][svPosZ];
					FactionVehicle[fvid][fvPosA] = svData[svid][svPosA];

                    FactionVehicle[fvid][fvColor1] = 0;
                    FactionVehicle[fvid][fvColor2] = 1;

                    FactionVehicle[fvid][fvFaction] = 1;
					FactionVehicle[fvid][fvVeh] = CreateVehicle(modelid, FactionVehicle[fvid][fvPosX], FactionVehicle[fvid][fvPosY], FactionVehicle[fvid][fvPosZ], FactionVehicle[fvid][fvPosA], FactionVehicle[fvid][fvColor1], FactionVehicle[fvid][fvColor2], -1, 1);
					PutPlayerInVehicle(playerid, FactionVehicle[fvid][fvVeh], 0);
				}
            }
            else if(svData[svid][svType] == 2) //SAGS
            {
                if(modelid == 487)
                {
                    FactionVehicle[fvid][fvPosX] = svData[svid][svPosX];
					FactionVehicle[fvid][fvPosY] = svData[svid][svPosY];
					FactionVehicle[fvid][fvPosZ] = svData[svid][svPosZ];
					FactionVehicle[fvid][fvPosA] = svData[svid][svPosA];

                    FactionVehicle[fvid][fvColor1] = 0;
                    FactionVehicle[fvid][fvColor2] = 0;

                    FactionVehicle[fvid][fvFaction] = 2;
					FactionVehicle[fvid][fvVeh] = CreateVehicle(modelid, FactionVehicle[fvid][fvPosX], FactionVehicle[fvid][fvPosY], FactionVehicle[fvid][fvPosZ], FactionVehicle[fvid][fvPosA], FactionVehicle[fvid][fvColor1], FactionVehicle[fvid][fvColor2], -1, 0);
					PutPlayerInVehicle(playerid, FactionVehicle[fvid][fvVeh], 0);
                }
                else
                {
                    FactionVehicle[fvid][fvPosX] = svData[svid][svPosX];
					FactionVehicle[fvid][fvPosY] = svData[svid][svPosY];
					FactionVehicle[fvid][fvPosZ] = svData[svid][svPosZ];
					FactionVehicle[fvid][fvPosA] = svData[svid][svPosA];

                    FactionVehicle[fvid][fvColor1] = 0;
                    FactionVehicle[fvid][fvColor2] = 0;

                    FactionVehicle[fvid][fvFaction] = 2;
					FactionVehicle[fvid][fvVeh] = CreateVehicle(modelid, FactionVehicle[fvid][fvPosX], FactionVehicle[fvid][fvPosY], FactionVehicle[fvid][fvPosZ], FactionVehicle[fvid][fvPosA], FactionVehicle[fvid][fvColor1], FactionVehicle[fvid][fvColor2], -1, 0);
					PutPlayerInVehicle(playerid, FactionVehicle[fvid][fvVeh], 0);
                }
            }
            else if(svData[svid][svType] == 3) //SAMD
            {
                if(modelid == 563 || modelid == 487)
                {
                    FactionVehicle[fvid][fvPosX] = svData[svid][svPosX];
					FactionVehicle[fvid][fvPosY] = svData[svid][svPosY];
					FactionVehicle[fvid][fvPosZ] = svData[svid][svPosZ];
					FactionVehicle[fvid][fvPosA] = svData[svid][svPosA];

                    FactionVehicle[fvid][fvColor1] = 3;
                    FactionVehicle[fvid][fvColor2] = 1;

                    FactionVehicle[fvid][fvFaction] = 3;
					FactionVehicle[fvid][fvVeh] = CreateVehicle(modelid, FactionVehicle[fvid][fvPosX], FactionVehicle[fvid][fvPosY], FactionVehicle[fvid][fvPosZ], FactionVehicle[fvid][fvPosA], FactionVehicle[fvid][fvColor1], FactionVehicle[fvid][fvColor2], -1, 0);
					PutPlayerInVehicle(playerid, FactionVehicle[fvid][fvVeh], 0);
                }
                else
                {
                    FactionVehicle[fvid][fvPosX] = svData[svid][svPosX];
					FactionVehicle[fvid][fvPosY] = svData[svid][svPosY];
					FactionVehicle[fvid][fvPosZ] = svData[svid][svPosZ];
					FactionVehicle[fvid][fvPosA] = svData[svid][svPosA];

                    FactionVehicle[fvid][fvColor1] = 3;
                    FactionVehicle[fvid][fvColor2] = 1;

                    FactionVehicle[fvid][fvFaction] = 3;
					FactionVehicle[fvid][fvVeh] = CreateVehicle(modelid, FactionVehicle[fvid][fvPosX], FactionVehicle[fvid][fvPosY], FactionVehicle[fvid][fvPosZ], FactionVehicle[fvid][fvPosA], FactionVehicle[fvid][fvColor1], FactionVehicle[fvid][fvColor2], -1, 0);
					PutPlayerInVehicle(playerid, FactionVehicle[fvid][fvVeh], 0);
				}
            }
            else if(svData[svid][svType] == 4) //SANEWS
            {
                if(modelid == 488)
                {
                    FactionVehicle[fvid][fvPosX] = svData[svid][svPosX];
					FactionVehicle[fvid][fvPosY] = svData[svid][svPosY];
					FactionVehicle[fvid][fvPosZ] = svData[svid][svPosZ];
					FactionVehicle[fvid][fvPosA] = svData[svid][svPosA];

                    FactionVehicle[fvid][fvColor1] = -1;
                    FactionVehicle[fvid][fvColor2] = -1;

                    FactionVehicle[fvid][fvFaction] = 4;
					FactionVehicle[fvid][fvVeh] = CreateVehicle(modelid, FactionVehicle[fvid][fvPosX], FactionVehicle[fvid][fvPosY], FactionVehicle[fvid][fvPosZ], FactionVehicle[fvid][fvPosA], FactionVehicle[fvid][fvColor1], FactionVehicle[fvid][fvColor2], -1, 0);
					PutPlayerInVehicle(playerid, FactionVehicle[fvid][fvVeh], 0);
                }
                else
                {
                    FactionVehicle[fvid][fvPosX] = svData[svid][svPosX];
					FactionVehicle[fvid][fvPosY] = svData[svid][svPosY];
					FactionVehicle[fvid][fvPosZ] = svData[svid][svPosZ];
					FactionVehicle[fvid][fvPosA] = svData[svid][svPosA];

                    FactionVehicle[fvid][fvColor1] = -1;
                    FactionVehicle[fvid][fvColor2] = -1;

                    FactionVehicle[fvid][fvFaction] = 4;
					FactionVehicle[fvid][fvVeh] = CreateVehicle(modelid, FactionVehicle[fvid][fvPosX], FactionVehicle[fvid][fvPosY], FactionVehicle[fvid][fvPosZ], FactionVehicle[fvid][fvPosA], FactionVehicle[fvid][fvColor1], FactionVehicle[fvid][fvColor2], -1, 0);
					PutPlayerInVehicle(playerid, FactionVehicle[fvid][fvVeh], 0);
                }
            }
            else if(svData[svid][svType] == 5) //pedagang
            {
                if(modelid == 588)
                {
                   	FactionVehicle[fvid][fvPosX] = svData[svid][svPosX];
					FactionVehicle[fvid][fvPosY] = svData[svid][svPosY];
					FactionVehicle[fvid][fvPosZ] = svData[svid][svPosZ];
					FactionVehicle[fvid][fvPosA] = svData[svid][svPosA];

                    FactionVehicle[fvid][fvColor1] = -1;
                    FactionVehicle[fvid][fvColor2] = -1;

                    FactionVehicle[fvid][fvFaction] = 5;
					FactionVehicle[fvid][fvVeh] = CreateVehicle(modelid, FactionVehicle[fvid][fvPosX], FactionVehicle[fvid][fvPosY], FactionVehicle[fvid][fvPosZ], FactionVehicle[fvid][fvPosA], FactionVehicle[fvid][fvColor1], FactionVehicle[fvid][fvColor2], -1, 0);
					PutPlayerInVehicle(playerid, FactionVehicle[fvid][fvVeh], 0);
                }
                else
                {
                    FactionVehicle[fvid][fvPosX] = svData[svid][svPosX];
					FactionVehicle[fvid][fvPosY] = svData[svid][svPosY];
					FactionVehicle[fvid][fvPosZ] = svData[svid][svPosZ];
					FactionVehicle[fvid][fvPosA] = svData[svid][svPosA];

                    FactionVehicle[fvid][fvColor1] = -1;
                    FactionVehicle[fvid][fvColor2] = -1;

                    FactionVehicle[fvid][fvFaction] = 5;
					FactionVehicle[fvid][fvVeh] = CreateVehicle(modelid, FactionVehicle[fvid][fvPosX], FactionVehicle[fvid][fvPosY], FactionVehicle[fvid][fvPosZ], FactionVehicle[fvid][fvPosA], FactionVehicle[fvid][fvColor1], FactionVehicle[fvid][fvColor2], -1, 0);
					PutPlayerInVehicle(playerid, FactionVehicle[fvid][fvVeh], 0);
                }
            }
			else if(svData[svid][svType] == 6) //Gojek
            {
                if(modelid == 521)
                {
                   	FactionVehicle[fvid][fvPosX] = svData[svid][svPosX];
					FactionVehicle[fvid][fvPosY] = svData[svid][svPosY];
					FactionVehicle[fvid][fvPosZ] = svData[svid][svPosZ];
					FactionVehicle[fvid][fvPosA] = svData[svid][svPosA];

                    FactionVehicle[fvid][fvColor1] = 6;
                    FactionVehicle[fvid][fvColor2] = 6;

                    FactionVehicle[fvid][fvFaction] = 6;
					FactionVehicle[fvid][fvVeh] = CreateVehicle(modelid, FactionVehicle[fvid][fvPosX], FactionVehicle[fvid][fvPosY], FactionVehicle[fvid][fvPosZ], FactionVehicle[fvid][fvPosA], FactionVehicle[fvid][fvColor1], FactionVehicle[fvid][fvColor2], -1, 0);
					PutPlayerInVehicle(playerid, FactionVehicle[fvid][fvVeh], 0);
                }
                else
                {
                    FactionVehicle[fvid][fvPosX] = svData[svid][svPosX];
					FactionVehicle[fvid][fvPosY] = svData[svid][svPosY];
					FactionVehicle[fvid][fvPosZ] = svData[svid][svPosZ];
					FactionVehicle[fvid][fvPosA] = svData[svid][svPosA];

                    FactionVehicle[fvid][fvColor1] = 6;
                    FactionVehicle[fvid][fvColor2] = 6;

                    FactionVehicle[fvid][fvFaction] = 6;
					FactionVehicle[fvid][fvVeh] = CreateVehicle(modelid, FactionVehicle[fvid][fvPosX], FactionVehicle[fvid][fvPosY], FactionVehicle[fvid][fvPosZ], FactionVehicle[fvid][fvPosA], FactionVehicle[fvid][fvColor1], FactionVehicle[fvid][fvColor2], -1, 0);
					PutPlayerInVehicle(playerid, FactionVehicle[fvid][fvVeh], 0);
                }
            }
			else if(svData[svid][svType] == 7) //Bengkel
            {
                if(modelid == 525)
                {
                   	FactionVehicle[fvid][fvPosX] = svData[svid][svPosX];
					FactionVehicle[fvid][fvPosY] = svData[svid][svPosY];
					FactionVehicle[fvid][fvPosZ] = svData[svid][svPosZ];
					FactionVehicle[fvid][fvPosA] = svData[svid][svPosA];

                    FactionVehicle[fvid][fvColor1] = -1;
                    FactionVehicle[fvid][fvColor2] = -1;

                    FactionVehicle[fvid][fvFaction] = 7;
					FactionVehicle[fvid][fvVeh] = CreateVehicle(modelid, FactionVehicle[fvid][fvPosX], FactionVehicle[fvid][fvPosY], FactionVehicle[fvid][fvPosZ], FactionVehicle[fvid][fvPosA], FactionVehicle[fvid][fvColor1], FactionVehicle[fvid][fvColor2], -1, 0);
					PutPlayerInVehicle(playerid, FactionVehicle[fvid][fvVeh], 0);
                }
                else
                {
                    FactionVehicle[fvid][fvPosX] = svData[svid][svPosX];
					FactionVehicle[fvid][fvPosY] = svData[svid][svPosY];
					FactionVehicle[fvid][fvPosZ] = svData[svid][svPosZ];
					FactionVehicle[fvid][fvPosA] = svData[svid][svPosA];

                    FactionVehicle[fvid][fvColor1] = -1;
                    FactionVehicle[fvid][fvColor2] = -1;

                    FactionVehicle[fvid][fvFaction] = 7;
					FactionVehicle[fvid][fvVeh] = CreateVehicle(modelid, FactionVehicle[fvid][fvPosX], FactionVehicle[fvid][fvPosY], FactionVehicle[fvid][fvPosZ], FactionVehicle[fvid][fvPosA], FactionVehicle[fvid][fvColor1], FactionVehicle[fvid][fvColor2], -1, 0);
					PutPlayerInVehicle(playerid, FactionVehicle[fvid][fvVeh], 0);
                }
            }
            Info(playerid, "Kendaraan %s (id: %d) dari Faction Vehicle (id: %d) telah di spawn", GetVehicleModelName(modelid), FactionVehicle[fvid][fvVeh], svid);
            SuccesMsg(playerid, "Kendaraan berhasil diambil!");
            pData[playerid][pGetSVPOINTID] = -1;
            pData[playerid][pSvModelid] = -1;
			SetValidVehicleHealth(FactionVehicle[fvid][fvVeh], 5000);
			SetVehicleFuel(FactionVehicle[fvid][fvVeh], 100);
            Iter_Add(FactionVeh, fvid);
        }
        return 1;
    }
	if(dialogid == DIALOG_ANTICHEATDAYSAMP)
	{
		if(!response) return 1;

		new queryy[128];
		AntiCheat[listitem][acValue] = (AntiCheat[listitem][acValue] == 0) ? 1 : (AntiCheat[listitem][acValue] == 1) ? 2 : 0;
		dialog_anticheat(playerid);
		mysql_format(g_SQL, queryy, sizeof(queryy), "UPDATE `anticheats` SET `cheatvalue` = '%d' WHERE `chID` = '%d' LIMIT 1",AntiCheat[listitem][acValue],listitem+1);
		mysql_tquery(g_SQL, queryy);
	}

	// if(dialogid == DIALOG_KICKTAB)
	// {
	// 	if(response)
	// 	{
	// 		KickEx(playerid, inputtext);
	// 	}
	// }

    if(dialogid == DIALOG_ADMINTAB)
	{
		if (response)
		{
      		switch (listitem)
			{
				case 0:
				{
					new p2a = GetPVarInt(playerid, "Tabinfo");
    				SetPVarInt(playerid, "Tabinfo", -1);
					DisplayStats(playerid, p2a);
				}
				case 1:
				{
					new p2a = GetPVarInt(playerid, "Tabinfo");
    				SetPVarInt(playerid, "Tabinfo", -1);
					FriskInventory(playerid, p2a, false);
				}
				case 2:
				{
				    new p2a = GetPVarInt(playerid, "Tabinfo");
    				SetPVarInt(playerid, "Tabinfo", -1);
				    new gstr[500];
				    format(gstr,sizeof(gstr),"Apa Kamu Yakin Ingin MengKick - %s?\nMasukkan alasan mengapa Anda ingin mengekick %s!!!", ReturnName(p2a), ReturnName(p2a));
					ShowPlayerDialog(playerid, DIALOG_KICKTAB, DIALOG_STYLE_INPUT, "Kick - Tab", gstr, "Kick", "Back");
					SetPVarInt(playerid, "Kicktab", p2a);
				}
				case 3:
				{
					new p2a = GetPVarInt(playerid, "Tabinfo");
    				SetPVarInt(playerid, "Tabinfo", -1);
					if(pData[p2a][pSpawned] == 0)
					{
					    Error(playerid, "%s(%i) isn't spawned!", pData[p2a][pName], p2a);
					    return true;
					}
					if(GetPlayerState(playerid) != PLAYER_STATE_SPECTATING)
				    {
				        GetPlayerPos(playerid, pData[playerid][pPosX], pData[playerid][pPosY], pData[playerid][pPosZ]);
				        GetPlayerFacingAngle(playerid, pData[playerid][pPosA]);

				        pData[playerid][pInt] = GetPlayerInterior(playerid);
				        pData[playerid][pWorld] = GetPlayerVirtualWorld(playerid);
				    }
				    if(pData[playerid][pAdmin] < pData[p2a][pAdmin])
				        return ErrorMsg(playerid, "You can't spectate admin higher than you.");

				    SetPlayerInterior(playerid, GetPlayerInterior(p2a));
				    SetPlayerVirtualWorld(playerid, GetPlayerVirtualWorld(p2a));

				    TogglePlayerSpectating(playerid, 1);

				    if(IsPlayerInAnyVehicle(p2a))
					{
						new vID = GetPlayerVehicleID(p2a);
				        PlayerSpectateVehicle(playerid, GetPlayerVehicleID(p2a));
						if(GetPlayerState(p2a) == PLAYER_STATE_DRIVER)
					    {
					    	Servers(playerid, "You are now spectating %s(%i) who is driving a %s(%d).", pData[p2a][pName], p2a, GetVehicleModelName(GetVehicleModel(vID)), vID);
						}
						else
						{
						    Servers(playerid, "You are now spectating %s(%i) who is a passenger in %s(%d).", pData[p2a][pName], p2a, GetVehicleModelName(GetVehicleModel(vID)), vID);
						}
					}
				    else
					{
				        PlayerSpectatePlayer(playerid, p2a);
					}
					pData[p2a][playerSpectated]++;
				    SendStaffMessage(COLOR_RED, "%s now spectating %s (ID: %d).", pData[playerid][pAdminname], pData[p2a][pName], p2a);
				    Servers(playerid, "You are now spectating %s (ID: %d).", pData[p2a][pName], p2a);
				    pData[playerid][pSpec] = p2a;
				}
				case 4:
				{
					new p2a = GetPVarInt(playerid, "Tabinfo");
    				SetPVarInt(playerid, "Tabinfo", -1);
					SendPlayerToPlayer(playerid, p2a);
					Servers(p2a, "%s has been teleported to you.", pData[playerid][pName]);
					Servers(playerid, "You has teleport to %s position.", pData[p2a][pName]);
				}
				case 5:
				{
					new p2a = GetPVarInt(playerid, "Tabinfo");
    				SetPVarInt(playerid, "Tabinfo", -1);
					if(pData[playerid][pSpawned] == 0 || pData[p2a][pSpawned] == 0)
						return Error(playerid, "Player/Target sedang tidak spawn!");

					if(pData[playerid][pJail] > 0 || pData[p2a][pJail] > 0)
						return Error(playerid, "Player/Target sedang di jail");

					if(pData[playerid][pArrest] > 0 || pData[p2a][pArrest] > 0)
						return Error(playerid, "Player/Target sedang di arrest");

					if(pData[playerid][pAdmin] < pData[p2a][pAdmin] > 0)
						return Error(playerid, "Anda tidak dapat menarik Admin dengan level paling tinggi");

				    SendPlayerToPlayer(p2a, playerid);

				    Servers(playerid, "Anda menarik %s.", pData[p2a][pName]);
				    Servers(p2a, "%s telah menarik mu.", pData[playerid][pName]);
				}
			}
		}
	}
	if(dialogid == DIALOG_TRUNK)
	{
	    new carid = AccountData[playerid][pCar], string[128], count = 0;
	    if(response)
	    {
		   	for (new i = 0; i != MAX_CAR_STORAGE; i ++)
			{
				if (CarStorage[carid][i][cItemExists] && count++ == listitem)
				{
					AccountData[playerid][pStorageItem] = i;
					AccountData[playerid][pSelectItem] = i;

					strunpack(string, CarStorage[carid][i][cItemName]);

					format(string, sizeof(string), "%s (Amount: %d)", string, CarStorage[carid][i][cItemQuantity]);
					ShowPlayerDialog(playerid, DIALOG_TRUNKOPTION, DIALOG_STYLE_LIST, string, "Take Item\nStore Item", "Select", "Back");
					return 1;
				}
			}
   			Inventory_Show(playerid);
			AccountData[playerid][pStorageSelect] = 2;
		}
	}
	if(dialogid == DIALOG_TRUNKTAKE)
	{
	    new carid = AccountData[playerid][pCar];
		new itemid = AccountData[playerid][pSelectItem];
	    new string[32];
	    strunpack(string, CarStorage[carid][AccountData[playerid][pSelectItem]][cItemName]);
		if (response)
		{
			new amount = strval(inputtext);

			if (amount < 1 || amount > CarStorage[carid][AccountData[playerid][pSelectItem]][cItemQuantity])
			{
				new str[156];
				format(str, sizeof(str), "Barang: %s - Jumlah: %d\n\n"YELLOW_E"Harap tentukan berapa banyak item ini yang ingin Kamu ambil dari bagasi:", string, CarStorage[carid][AccountData[playerid][pSelectItem]][cItemQuantity]);
				ShowPlayerDialog(playerid, DIALOG_TRUNKTAKE, DIALOG_STYLE_INPUT, ""LIGHTBLUE"Nexus"WHITE" - Trunk Take", str, "Take", "Back");

				return 1;
			}
			if(IsInventoryFull(playerid, CarStorage[carid][itemid][cItemName], amount)) return Error(playerid, "Inventory mu penuh");

			new id = Inventory_Add(playerid, string, CarStorage[carid][AccountData[playerid][pStorageItem]][cItemModel], amount);

			if (id == -1)
				return Error(playerid, "Kamu tidak memiliki slot inventory yang tersisa.");

			Car_RemoveItem(carid, string, amount);

			SuccesMsg(playerid, sprintf("Berhasil mengambil %s kedalam kendaraan %s", InventoryData[playerid][itemid][invItem], GetVehicleModelName(GetVehicleModel(GetNearestVehicle2(playerid)))));
			Car_ShowTrunk(playerid, carid);
		}
		else Car_ShowTrunk(playerid, carid);
	}
	if(dialogid == DIALOG_TRUNKOPTION)
	{
	    new
		    carid = AccountData[playerid][pCar],
			itemid = -1,
			string[32];

	    itemid = AccountData[playerid][pStorageItem];

	    strunpack(string, CarStorage[carid][itemid][cItemName]);

		if (response)
		{
			switch (listitem)
			{
			    case 0:
			    {
			        if (CarStorage[carid][itemid][cItemQuantity] == 1)
			        {
						if(IsInventoryFull(playerid, CarStorage[carid][itemid][cItemName], CarStorage[carid][itemid][cItemQuantity])) return Error(playerid, "Inventory mu penuh");
			            new id = Inventory_Add(playerid, string, CarStorage[carid][itemid][cItemModel], 1);

						if (id == -1)
        					return Error(playerid, "Kamu tidak memiliki slot inventory yang tersisa.");

                        Car_RemoveItem(carid, string);

			            SuccesMsg(playerid, sprintf("Berhasil mengambil %s kedalam kendaraan %s", InventoryData[playerid][itemid][invItem], GetVehicleModelName(GetVehicleModel(GetNearestVehicle2(playerid)))));
						Car_ShowTrunk(playerid, carid);
					}
			        else
			        {
			            new str[156];
			            format(str, sizeof(str), "Barang: %s - Jumlah: %d\n\n"YELLOW_E"Harap tentukan berapa banyak item ini yang ingin Kamu ambil dari bagasi:", string, CarStorage[carid][itemid][cItemQuantity]);
			            ShowPlayerDialog(playerid, DIALOG_TRUNKTAKE, DIALOG_STYLE_INPUT, ""LIGHTBLUE"Nexus"WHITE" - Trunk Take", str, "Take", "Back");
			        }
				}
				case 1:
				{
					new id = Inventory_GetItemID(playerid, string);
					if (id == -1)
					{
						Car_ShowTrunk(playerid, carid);

						return Error(playerid, "Kamu tidak memiliki item ini lagi untuk disimpan!");
					}
					else if (InventoryData[playerid][id][invQuantity] == 1)
					{
						if(IsCarStorageFull(carid, string, 1)) return Error(playerid, "Bagasi kendaraan kamu telah penuh");

					    Car_AddItem(carid, string, InventoryData[playerid][id][invModel], 1);
						Inventory_Remove(playerid, string);

						SuccesMsg(playerid, sprintf("Berhasil menyimpan %s kedalam kendaraan %s", InventoryData[playerid][itemid][invItem], GetVehicleModelName(GetVehicleModel(GetNearestVehicle2(playerid)))));
						Inventory_Update(playerid);
					}
					else if (InventoryData[playerid][id][invQuantity] > 1)
					{
					    new str[128];
					    AccountData[playerid][pSelectItem] = id;
						format(str, sizeof(str), "Barang: %s - Jumlah: %d\n\n"YELLOW_E"Harap tentukan berapa banyak item ini yang ingin Kamu simpan kedalam bagasi:", string, InventoryData[playerid][id][invQuantity]);
                        ShowPlayerDialog(playerid, DIALOG_TRUNKPUT, DIALOG_STYLE_INPUT, ""LIGHTBLUE"Nexus"WHITE" - Trunk Deposit", str, "Store", "Back");
					}
				}
			}
		}
		else
		{
		    Car_ShowTrunk(playerid, carid);
		}
	}
	if(dialogid == DIALOG_TRUNKPUT)
	{
		new
		    carid = AccountData[playerid][pCar],
			itemid = AccountData[playerid][pSelectItem],
		    string[32];

        strunpack(string, InventoryData[playerid][AccountData[playerid][pSelectItem]][invItem]);

	    if(response)
	    {

			new amount = strval(inputtext);

			if (amount < 1 || amount > InventoryData[playerid][AccountData[playerid][pSelectItem]][invQuantity])
			{
			    new str[156];
			    format(str, sizeof(str), "Barang: %s - Jumlah: %d\n\n"YELLOW_E"Harap tentukan berapa banyak item ini yang ingin Kamu simpan kedalam bagasi:", string, InventoryData[playerid][AccountData[playerid][pSelectItem]][invQuantity]);
				ShowPlayerDialog(playerid, DIALOG_TRUNKPUT, DIALOG_STYLE_INPUT, ""LIGHTBLUE"Nexus"WHITE" - Car Deposit", str, "Store", "Back");
				return 1;
			}

			if(IsCarStorageFull(carid, string, amount)) return Error(playerid, "Bagasi kendaraan kamu telah penuh");

			Car_AddItem(carid, string, InventoryData[playerid][AccountData[playerid][pSelectItem]][invModel], amount);
			Inventory_Remove(playerid, string, amount);

			SuccesMsg(playerid, sprintf("Berhasil menyimpan %s kedalam kendaraan %s", InventoryData[playerid][itemid][invItem], GetVehicleModelName(GetVehicleModel(GetNearestVehicle2(playerid)))));
			Inventory_Update(playerid);
		}
		else Car_ShowTrunk(playerid, carid);
	}
	//-----------[ Bisnis Dialog ]------------
	if(dialogid == DIALOG_SELL_BISNISS)
	{
		if(!response) return 1;
		new str[248];
		SetPVarInt(playerid, "SellingBisnis", ReturnPlayerBisnisID(playerid, (listitem + 1)));
		format(str, sizeof(str), "Are you sure you will sell bisnis id: %d", GetPVarInt(playerid, "SellingBisnis"));

		ShowPlayerDialog(playerid, DIALOG_SELL_BISNIS, DIALOG_STYLE_MSGBOX, "Sell Bisnis", str, "Sell", "Cancel");
	}
	if(dialogid == DIALOG_SELL_BISNIS)
	{
		if(response)
		{
			new bid = GetPVarInt(playerid, "SellingBisnis"), price;
			price = bData[bid][bPrice] / 2;
			GiveMoney(playerid, price);
			Info(playerid, "Anda berhasil menjual bisnis id (%d) dengan setengah harga("LG_E"%s"WHITE_E") pada saat anda membelinya.", bid, FormatMoney(price));
			new str[150];
			format(str,sizeof(str),"[BIZ]: %s menjual business id %d seharga %s!", GetRPName(playerid), bid, FormatMoney(price));
			// LogServer("Property", str);
			Bisnis_Reset(bid);
			Bisnis_Save(bid);
			Bisnis_Refresh(bid);
		}
		DeletePVar(playerid, "SellingBisnis");
		return 1;
	}
	if(dialogid == DIALOG_MY_BISNIS)
	{
		if(!response) return true;
		SetPVarInt(playerid, "ClickedBisnis", ReturnPlayerBisnisID(playerid, (listitem + 1)));
		ShowPlayerDialog(playerid, BISNIS_INFO, DIALOG_STYLE_LIST, "{0000FF}My Business", "Show Information\nTrack Bisnis", "Select", "Cancel");
		return 1;
	}
	if(dialogid == BISNIS_INFO)
	{
		if(!response) return true;
		new bid = GetPVarInt(playerid, "ClickedBisnis");
		switch(listitem)
		{
			case 0:
			{
				new line9[900];
				new lock[128], type[128];
				if(bData[bid][bLocked] == 1)
				{
					lock = "{FF0000}Locked";

				}
				else
				{
					lock = "{00FF00}Unlocked";
				}
				if(bData[bid][bType] == 1)
				{
					type = "Fast Food";

				}
				else if(bData[bid][bType] == 2)
				{
					type = "Market";
				}
				else if(bData[bid][bType] == 3)
				{
					type = "Clothes";
				}
				else if(bData[bid][bType] == 4)
				{
					type = "Equipment";
				}
				else
				{
					type = "Unknow";
				}
				format(line9, sizeof(line9), "Bisnis ID: %d\nBisnis Owner: %s\nBisnis Name: %s\nBisnis Price: %s\nBisnis Type: %s\nBisnis Status: %s\nBisnis Product: %d",
				bid, bData[bid][bOwner], bData[bid][bName], FormatMoney(bData[bid][bPrice]), type, lock, bData[bid][bProd]);

				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "Bisnis Info", line9, "Close","");
			}
			case 1:
			{
				pData[playerid][pTrackBisnis] = 1;
				SetPlayerRaceCheckpoint(playerid,1, bData[bid][bExtposX], bData[bid][bExtposY], bData[bid][bExtposZ], 0.0, 0.0, 0.0, 3.5);
				//SetPlayerCheckpoint(playerid, bData[bid][bExtpos][0], bData[bid][bExtpos][1], bData[bid][bExtpos][2], 4.0);
				Info(playerid, "Ikuti checkpoint untuk menemukan bisnis anda!");
			}
		}
		return 1;
	}
	if(dialogid == BISNIS_MENU)
	{
		new bid = pData[playerid][pInBiz];
		new lock[128];
		if(bData[bid][bLocked] == 1)
		{
			lock = "Locked";
		}
		else
		{
			lock = "Unlocked";
		}
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					new mstr[248], lstr[512];
					format(mstr,sizeof(mstr),"Bisnis ID %d", bid);
					format(lstr,sizeof(lstr),"Bisnis Name:\t%s\nBisnis Locked:\t%s\nBisnis Product:\t%d\nBisnis Vault:\t%s", bData[bid][bName], lock, bData[bid][bProd], FormatMoney(bData[bid][bMoney]));
					ShowPlayerDialog(playerid, BISNIS_INFO, DIALOG_STYLE_TABLIST, mstr, lstr,"Back","Close");
				}
				case 1:
				{
					new mstr[248];
					format(mstr,sizeof(mstr),"Nama sebelumnya: %s\n\nMasukkan nama bisnis yang kamu inginkan\nMaksimal 32 karakter untuk nama bisnis", bData[bid][bName]);
					ShowPlayerDialog(playerid, BISNIS_NAME, DIALOG_STYLE_INPUT,"Bisnis Name", mstr,"Done","Back");
				}
				case 2: ShowPlayerDialog(playerid, BISNIS_VAULT, DIALOG_STYLE_LIST,"Bisnis Vault","Deposit\nWithdraw","Next","Back");
				case 3:
				{
					Bisnis_ProductMenu(playerid, bid);
				}
				case 4:
				{
					if(bData[bid][bProd] > 100)
						return Error(playerid, "Bisnis ini masih memiliki cukup produck.");
					if(bData[bid][bMoney] < 1000)
						return Error(playerid, "Setidaknya anda mempunyai uang dalam bisnis anda senilai $1.000 untuk merestock product.");
					bData[bid][bRestock] = 1;
					Info(playerid, "Anda berhasil request untuk mengisi stock product kepada trucker, harap tunggu sampai pekerja trucker melayani.");
				}
			}
		}
		return 1;
	}
	if(dialogid == BISNIS_INFO)
	{
		if(response)
		{
			return callcmd::bm(playerid, "\0");
		}
		return 1;
	}
	if(dialogid == BISNIS_NAME)
	{
		if(response)
		{
			new bid = pData[playerid][pInBiz];

			if(!Player_OwnsBisnis(playerid, pData[playerid][pInBiz])) return Error(playerid, "You don't own this bisnis.");

			if (isnull(inputtext))
			{
				new mstr[512];
				format(mstr,sizeof(mstr),""RED_E"NOTE: "WHITE_E"Nama Bisnis tidak di perbolehkan kosong!\n\n"WHITE_E"Nama sebelumnya: %s\n\nMasukkan nama Bisnis yang kamu inginkan\nMaksimal 32 karakter untuk nama Bisnis", bData[bid][bName]);
				ShowPlayerDialog(playerid, BISNIS_NAME, DIALOG_STYLE_INPUT,"Bisnis Name", mstr,"Done","Back");
				return 1;
			}
			if(strlen(inputtext) > 32 || strlen(inputtext) < 5)
			{
				new mstr[512];
				format(mstr,sizeof(mstr),""RED_E"NOTE: "WHITE_E"Nama Bisnis harus 5 sampai 32 karakter.\n\n"WHITE_E"Nama sebelumnya: %s\n\nMasukkan nama Bisnis yang kamu inginkan\nMaksimal 32 karakter untuk nama Bisnis", bData[bid][bName]);
				ShowPlayerDialog(playerid, BISNIS_NAME, DIALOG_STYLE_INPUT,"Bisnis Name", mstr,"Done","Back");
				return 1;
			}
			format(bData[bid][bName], 32, ColouredText(inputtext));

			new query[128];
			mysql_format(g_SQL, query, sizeof(query), "UPDATE bisnis SET name='%s' WHERE ID='%d'", bData[bid][bName], bid);
			mysql_tquery(g_SQL, query);

			Bisnis_Refresh(bid);

			Servers(playerid, "Bisnis name set to: \"%s\".", bData[bid][bName]);
		}
		else return callcmd::bm(playerid, "\0");
		return 1;
	}
	if(dialogid == BISNIS_VAULT)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					new mstr[512];
					format(mstr,sizeof(mstr),"Uang kamu: %s.\n\nMasukkan berapa banyak uang yang akan kamu simpan di dalam bisnis ini", FormatMoney(GetMoney(playerid)));
					ShowPlayerDialog(playerid, BISNIS_DEPOSIT, DIALOG_STYLE_INPUT, "Deposit", mstr, "Deposit", "Back");
				}
				case 1:
				{
					new mstr[512];
					format(mstr,sizeof(mstr),"Business Vault: %s\n\nMasukkan berapa banyak uang yang akan kamu ambil di dalam bisnis ini", FormatMoney(bData[pData[playerid][pInBiz]][bMoney]));
					ShowPlayerDialog(playerid, BISNIS_WITHDRAW, DIALOG_STYLE_INPUT,"Withdraw", mstr,"Withdraw","Back");
				}
			}
		}
		return 1;
	}
	if(dialogid == BISNIS_WITHDRAW)
	{
		if(response)
		{
			new bid = pData[playerid][pInBiz];
			new amount = floatround(strval(inputtext));
			if(amount < 1 || amount > bData[bid][bMoney])
				return Error(playerid, "Invalid amount specified!");

			bData[bid][bMoney] -= amount;

			new query[128];
			mysql_format(g_SQL, query, sizeof(query), "UPDATE bisnis SET money='%d' WHERE ID='%d'", bData[bid][bMoney], bid);
			mysql_tquery(g_SQL, query);

			GiveMoney(playerid, amount);

			SendClientMessageEx(playerid, COLOR_LBLUE,"BUSINESS: "WHITE_E"You have withdrawn "GREEN_E"%s "WHITE_E"from the business vault.", FormatMoney(strval(inputtext)));
		}
		else
			ShowPlayerDialog(playerid, BISNIS_VAULT, DIALOG_STYLE_LIST,"Business Vault","Deposit\nWithdraw","Next","Back");
		return 1;
	}
	if(dialogid == BISNIS_DEPOSIT)
	{
		if(response)
		{
			new bid = pData[playerid][pInBiz];
			new amount = floatround(strval(inputtext));
			if(amount < 1 || amount > GetMoney(playerid))
				return Error(playerid, "Invalid amount specified!");

			bData[bid][bMoney] += amount;

			new query[128];
			mysql_format(g_SQL, query, sizeof(query), "UPDATE bisnis SET money='%d' WHERE ID='%d'", bData[bid][bMoney], bid);
			mysql_tquery(g_SQL, query);

			TakeMoney(playerid, amount);

			SendClientMessageEx(playerid, COLOR_LBLUE,"BUSINESS: "WHITE_E"You have deposit "GREEN_E"%s "WHITE_E"into the business vault.", FormatMoney(strval(inputtext)));
		}
		else
			ShowPlayerDialog(playerid, BISNIS_VAULT, DIALOG_STYLE_LIST,"Business Vault","Deposit\nWithdraw","Next","Back");
		return 1;
	}
	if(dialogid == BISNIS_BUYPROD)
	{
		static
        bizid = -1,
        price;

		if((bizid = pData[playerid][pInBiz]) != -1 && response)
		{
			price = bData[bizid][bP][listitem];

			if(GetMoney(playerid) < price)
				return Error(playerid, "Not enough money!");

			if(bData[bizid][bProd] < 1)
				return Error(playerid, "This business is out of stock product.");

			if(bData[bizid][bType] == 1)
			{
				switch(listitem)
				{
					case 0:
					{
						TakeMoney(playerid, price);
						pData[playerid][pHunger] += 15;
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah membeli makanan seharga %s dan langsung memakannya.", ReturnName(playerid), FormatMoney(price));
						bData[bizid][bProd]--;
						bData[bizid][bMoney] += Server_Percent(price);
						Server_AddPercent(price);
						Bisnis_Save(bizid);
					}
					case 1:
					{
						TakeMoney(playerid, price);
						pData[playerid][pHunger] += 10;
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah membeli makanan seharga %s dan langsung memakannya.", ReturnName(playerid), FormatMoney(price));
						bData[bizid][bProd]--;
						bData[bizid][bMoney] += Server_Percent(price);
						Server_AddPercent(price);
						Bisnis_Save(bizid);
					}
					case 2:
					{
						TakeMoney(playerid, price);
						bData[bizid][bProd]--;
						bData[bizid][bMoney] += Server_Percent(price);
						Server_AddPercent(price);
						Bisnis_Save(bizid);
						pData[playerid][pEnergy] += 15;
						//SetPlayerSpecialAction(playerid,SPECIAL_ACTION_DRINK_SPRUNK);
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah membeli minuman seharga %s.", ReturnName(playerid), FormatMoney(price));
						//SetPVarInt(playerid, "UsingSprunk", 1);
					}
				}
			}
			else if(bData[bizid][bType] == 2)
			{
				switch(listitem)
				{
					case 0:
					{
						TakeMoney(playerid, price);
						Inventory_Add(playerid, "Snack", 2821, 1);
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah membeli snack seharga %s.", ReturnName(playerid), FormatMoney(price));
						bData[bizid][bProd]--;
						bData[bizid][bMoney] += Server_Percent(price);
						Server_AddPercent(price);
						Bisnis_Save(bizid);
					}
					case 1:
					{
						TakeMoney(playerid, price);
						Inventory_Add(playerid, "Air_Mineral", 2647, 1);
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah membeli Sprunk seharga %s.", ReturnName(playerid), FormatMoney(price));
						bData[bizid][bProd]--;
						bData[bizid][bMoney] += Server_Percent(price);
						Server_AddPercent(price);
						Bisnis_Save(bizid);
					}
					case 2:
					{
						TakeMoney(playerid, price);
						pData[playerid][pBoombox] = 1;
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah membeli sebuah boombox seharga %s.", ReturnName(playerid), FormatMoney(price));
						bData[bizid][bProd]--;
						bData[bizid][bMoney] += Server_Percent(price);
						Server_AddPercent(price);
						Bisnis_Save(bizid);
					}
				}
			}
			else if(bData[bizid][bType] == 3)
			{
				switch(listitem)
				{
					case 0:
					{
						ShowSkinSelectorTD(playerid, true);
					}
					case 1:
					{
						TakeMoney(playerid, price);
						pData[playerid][pMask] = 1;
						pData[playerid][pMaskID] = random(90000) + 10000;
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah membeli mask seharga %s.", ReturnName(playerid), FormatMoney(price));
						bData[bizid][bProd]--;
						bData[bizid][bMoney] += Server_Percent(price);
						Server_AddPercent(price);
						Bisnis_Save(bizid);
					}
					case 2:
					{
						TakeMoney(playerid, price);
						pData[playerid][pHelmet] = 1;
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah membeli Helmet seharga %s.", ReturnName(playerid), FormatMoney(price));
						bData[bizid][bProd]--;
						bData[bizid][bMoney] += Server_Percent(price);
						Server_AddPercent(price);
						Bisnis_Save(bizid);
					}
				}
			}
			else if(bData[bizid][bType] == 4)
			{
				switch(listitem)
				{
					case 0:
					{
						TakeMoney(playerid, price);
						GivePlayerWeaponEx(playerid, 1, 1);
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah membeli Brass Knuckles seharga %s.", ReturnName(playerid), FormatMoney(price));
						bData[bizid][bProd]--;
						bData[bizid][bMoney] += Server_Percent(price);
						Server_AddPercent(price);
						Bisnis_Save(bizid);
					}
					case 1:
					{
						TakeMoney(playerid, price);
						GivePlayerWeaponEx(playerid, 4, 1);
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah membeli Knife seharga %s.", ReturnName(playerid), FormatMoney(price));
						bData[bizid][bProd]--;
						bData[bizid][bMoney] += Server_Percent(price);
						Server_AddPercent(price);
						Bisnis_Save(bizid);
					}
					case 2:
					{
						TakeMoney(playerid, price);
						GivePlayerWeaponEx(playerid, 5, 1);
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah membeli Baseball Bat seharga %s.", ReturnName(playerid), FormatMoney(price));
						bData[bizid][bProd]--;
						bData[bizid][bMoney] += Server_Percent(price);
						Server_AddPercent(price);
						Bisnis_Save(bizid);
					}
					case 3:
					{
						TakeMoney(playerid, price);
						GivePlayerWeaponEx(playerid, 6, 1);
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah membeli Shovel seharga %s.", ReturnName(playerid), FormatMoney(price));
						bData[bizid][bProd]--;
						bData[bizid][bMoney] += Server_Percent(price);
						Server_AddPercent(price);
						Bisnis_Save(bizid);
					}
					case 4:
					{
						TakeMoney(playerid, price);
						GivePlayerWeaponEx(playerid, 9, 1);
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah membeli Chainsaw seharga %s.", ReturnName(playerid), FormatMoney(price));
						bData[bizid][bProd]--;
						bData[bizid][bMoney] += Server_Percent(price);
						Server_AddPercent(price);
						Bisnis_Save(bizid);
					}
					case 5:
					{
						TakeMoney(playerid, price);
						GivePlayerWeaponEx(playerid, 15, 1);
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah membeli Cane seharga %s.", ReturnName(playerid), FormatMoney(price));
						bData[bizid][bProd]--;
						bData[bizid][bMoney] += Server_Percent(price);
						Server_AddPercent(price);
						Bisnis_Save(bizid);
					}
					case 6:
					{
						if(pData[playerid][pFishTool] > 2) return Error(playerid, "You only can get 3 fish tool!");
						TakeMoney(playerid, price);
						Inventory_Add(playerid, "Pancingan", 18632, 1);
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah membeli pancingan seharga %s.", ReturnName(playerid), FormatMoney(price));
						bData[bizid][bProd]--;
						bData[bizid][bMoney] += Server_Percent(price);
						Server_AddPercent(price);
						Bisnis_Save(bizid);
					}
					case 7:
					{
						TakeMoney(playerid, price);
						Inventory_Add(playerid, "Umpan", 1485, 5);
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah membeli 5 umpan cacing seharga %s.", ReturnName(playerid), FormatMoney(price));
						bData[bizid][bProd]--;
						bData[bizid][bMoney] += Server_Percent(price);
						Server_AddPercent(price);
						Bisnis_Save(bizid);
					}
				}
			}
			else if(bData[bizid][bType] == 5)
			{
				switch(listitem)
				{
					case 0:
					{
						if(price == 0)
							return Error(playerid, "Harga produk belum di setel oleh pemilik bisnis");

						TakeMoney(playerid, price);
						Inventory_Add(playerid, "Phone 15 Max", 18866, 1);
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah membeli phone seharga %s.", ReturnName(playerid), FormatMoney(price));
						bData[bizid][bProd]--;
						bData[bizid][bMoney] += Server_Percent(price);
						Server_AddPercent(price);

						new queryy[128];
						mysql_format(g_SQL, queryy, sizeof(queryy), "UPDATE bisnis SET prod='%d', money='%d' WHERE ID='%d'", bData[bizid][bProd], bData[bizid][bMoney], bizid);
						mysql_tquery(g_SQL, queryy);
					}
					case 1:
					{
						if(price == 0)
							return Error(playerid, "Harga produk belum di setel oleh pemilik bisnis");

						TakeMoney(playerid, price);
						pData[playerid][pPhoneCredit] += 20;
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah membeli Pulsa 20 Perak seharga %s.", ReturnName(playerid), FormatMoney(price));
						bData[bizid][bProd]--;
						bData[bizid][bMoney] += Server_Percent(price);
						Server_AddPercent(price);

						new query[128];
						mysql_format(g_SQL, query, sizeof(query), "UPDATE bisnis SET prod='%d', money='%d' WHERE ID='%d'", bData[bizid][bProd], bData[bizid][bMoney], bizid);
						mysql_tquery(g_SQL, query);
					}
					case 2:
					{
						if(price == 0)
							return Error(playerid, "Harga produk belum di setel oleh pemilik bisnis");

						TakeMoney(playerid, price);
						pData[playerid][pPhoneBook] = 1;
						pData[playerid][pPhone] = random(90000) + 10000;
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah membeli sebuah phone book seharga %s.", ReturnName(playerid), FormatMoney(price));
						bData[bizid][bProd]--;
						bData[bizid][bMoney] += Server_Percent(price);
						Server_AddPercent(price);

						new query[128];
						mysql_format(g_SQL, query, sizeof(query), "UPDATE bisnis SET prod='%d', money='%d' WHERE ID='%d'", bData[bizid][bProd], bData[bizid][bMoney], bizid);
						mysql_tquery(g_SQL, query);
					}
					case 3:
					{
						if(price == 0)
							return Error(playerid, "Harga produk belum di setel oleh pemilik bisnis");

						TakeMoney(playerid, price);
						pData[playerid][pKuota] += 10000000;
						SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah membeli sebuah kuota 10gb seharga %s.", ReturnName(playerid), FormatMoney(price));
						bData[bizid][bProd]--;
						bData[bizid][bMoney] += Server_Percent(price);
						Server_AddPercent(price);

						new query[128];
						mysql_format(g_SQL, query, sizeof(query), "UPDATE bisnis SET prod='%d', money='%d' WHERE ID='%d'", bData[bizid][bProd], bData[bizid][bMoney], bizid);
						mysql_tquery(g_SQL, query);
					}
				}
			}
		}
		return 1;
	}
	if(dialogid == BISNIS_EDITPROD)
	{
		if(Player_OwnsBisnis(playerid, pData[playerid][pInBiz]))
		{
			if(response)
			{
				static
					item[40],
					str[128];

				strmid(item, inputtext, 0, strfind(inputtext, "-") - 1);
				strpack(pData[playerid][pEditingItem], item, 40 char);

				pData[playerid][pProductModify] = listitem;
				format(str,sizeof(str), "Please enter the new product price for %s:", item);
				ShowPlayerDialog(playerid, BISNIS_PRICESET, DIALOG_STYLE_INPUT, "Business: Set Price", str, "Modify", "Back");
			}
			else
				return callcmd::bm(playerid, "\0");
		}
		return 1;
	}
	if(dialogid == BISNIS_PRICESET)
	{
		static
        item[40];
		new bizid = pData[playerid][pInBiz];
		if(Player_OwnsBisnis(playerid, pData[playerid][pInBiz]))
		{
			if(response)
			{
				strunpack(item, pData[playerid][pEditingItem]);

				if(isnull(inputtext))
				{
					new str[128];
					format(str,sizeof(str), "Please enter the new product price for %s:", item);
					ShowPlayerDialog(playerid, BISNIS_PRICESET, DIALOG_STYLE_INPUT, "Business: Set Price", str, "Modify", "Back");
					return 1;
				}
				if(strval(inputtext) < 1 || strval(inputtext) > 5000)
				{
					new str[128];
					format(str,sizeof(str), "Please enter the new product price for %s ($1 to $5,000):", item);
					ShowPlayerDialog(playerid, BISNIS_PRICESET, DIALOG_STYLE_INPUT, "Business: Set Price", str, "Modify", "Back");
					return 1;
				}
				bData[bizid][bP][pData[playerid][pProductModify]] = strval(inputtext);
				Bisnis_Save(bizid);

				Servers(playerid, "You have adjusted the price of %s to: %s!", item, FormatMoney(strval(inputtext)));
				Bisnis_ProductMenu(playerid, bizid);
			}
			else
			{
				Bisnis_ProductMenu(playerid, bizid);
			}
		}
		return 1;
	}
	if(dialogid == DIALOG_INPUTFUEL)
	{
		if(!response) return true;
		{
			new ph = strval(inputtext);
			pData[playerid][pInputFuel] = ph;
			new HargaFullTank[560];
		    format(HargaFullTank,1000,"%s LITERS", FormatMoney(pData[playerid][pInputFuel]));
		    PlayerTextDrawSetString(playerid, XenoPomTD[playerid][0], HargaFullTank);
		    format(HargaFullTank,1000,"%s", FormatMoney(pData[playerid][pInputFuel]));
		    PlayerTextDrawSetString(playerid, XenoPomTD[playerid][1], HargaFullTank);
		}
	}
	//-----------[ House Dialog ]------------------
	if(dialogid == DIALOG_SELL_HOUSES)
	{
		if(!response) return 1;
		new str[248];
		SetPVarInt(playerid, "SellingHouse", ReturnPlayerHousesID(playerid, (listitem + 1)));
		format(str, sizeof(str), "Are you sure you will sell house id: %d", GetPVarInt(playerid, "SellingHouse"));

		ShowPlayerDialog(playerid, DIALOG_SELL_HOUSE, DIALOG_STYLE_MSGBOX, "Sell House", str, "Sell", "Batal");
	}
	if(dialogid == DIALOG_SELL_HOUSE)
	{
		if(response)
		{
			new hid = GetPVarInt(playerid, "SellingHouse"), price;
			price = hData[hid][hPrice] / 2;
			GiveMoney(playerid, price);
			Info(playerid, "Anda berhasil menjual rumah id (%d) dengan setengah harga("LG_E"%s"WHITE_E") pada saat anda membelinya.", hid, FormatMoney(price));
			// new str[150];
			// format(str,sizeof(str),"[HOUSE]: %s menjual house id %d seharga %s!", GetRPName(playerid), hid, FormatMoney(price));
			// LogServer("Property", str);
			HouseReset(hid);
			House_Save(hid);
			House_Refresh(hid);
		}
		DeletePVar(playerid, "SellingHouse");
		return 1;
	}
	if(dialogid == DIALOG_MY_HOUSES)
	{
		if(!response) return 1;
		SetPVarInt(playerid, "ClickedHouse", ReturnPlayerHousesID(playerid, (listitem + 1)));
		ShowPlayerDialog(playerid, HOUSE_INFO, DIALOG_STYLE_LIST, "{0000FF}My Houses", "Show Information\nTrack House", "Pilih", "Batal");
		return 1;
	}
	if(dialogid == HOUSE_INFO)
	{
		if(!response) return 1;
		new hid = GetPVarInt(playerid, "ClickedHouse");
		switch(listitem)
		{
			case 0:
			{
				new line9[900];
				new lock[128], type[128];
				if(hData[hid][hLocked] == 1)
				{
					lock = "{FF0000}Locked";

				}
				else
				{
					lock = "{00FF00}Unlocked";
				}
				if(hData[hid][hType] == 1)
				{
					type = "Small";

				}
				else if(hData[hid][hType] == 2)
				{
					type = "Medium";
				}
				else if(hData[hid][hType] == 3)
				{
					type = "Big";
				}
				else
				{
					type = "Unknow";
				}
				format(line9, sizeof(line9), "House ID: %d\nHouse Owner: %s\nHouse Address: %s\nHouse Price: %s\nHouse Type: %s\nHouse Status: %s",
				hid, hData[hid][hOwner], hData[hid][hAddress], FormatMoney(hData[hid][hPrice]), type, lock);

				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "House Info", line9, "Tutup","");
			}
			case 1:
			{
				pData[playerid][pTrackHouse] = 1;
				SetPlayerRaceCheckpoint(playerid,1, hData[hid][hExtposX], hData[hid][hExtposY], hData[hid][hExtposZ], 0.0, 0.0, 0.0, 3.5);
				//SetPlayerCheckpoint(playerid, hData[hid][hExtpos][0], hData[hid][hExtpos][1], hData[hid][hExtpos][2], 4.0);
				Info(playerid, "Ikuti checkpoint untuk menemukan rumah anda!");
			}
		}
		return 1;
	}
	if(dialogid == HOUSE_STORAGE)
	{
		new hid = pData[playerid][pInHouse];
		new string[200];
		if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse]))
			if(pData[playerid][pFaction] != 1)
				return ErrorMsg(playerid, "You don't own this house.");
		if(response)
		{
			// if(listitem == 0)
			// {
			// 	House_WeaponStorage(playerid, hid);
			// }
			if(listitem == 0)
			{
				format(string, sizeof(string), "Money\t{3BBD44}%s{ffffff}\n{FF0000}RedMoney\t%s{ffffff}", FormatMoney(hData[hid][hMoney]), FormatMoney(hData[hid][hRedMoney]));
				ShowPlayerDialog(playerid, HOUSE_MONEY, DIALOG_STYLE_TABLIST, "Money Safe", string, "Pilih", "Kembali");
			}
			// else if(listitem == 1)
			// {
			// 	format(string, sizeof(string), "Food\t({3BBD44}%d{ffffff}/%d)\nDrink\t({3BBD44}%d{ffffff}/%d)", hData[hid][hSnack], GetHouseStorage(hid, LIMIT_SNACK), hData[hid][hSprunk], GetHouseStorage(hid, LIMIT_SPRUNK));
			// 	ShowPlayerDialog(playerid, HOUSE_FOODDRINK, DIALOG_STYLE_TABLIST, "Food & Drink", string, "Pilih", "Kembali");
			// }
			// else if(listitem == 2)
			// {
			// 	format(string, sizeof(string), "Medicine\t({3BBD44}%d{ffffff}/%d)\nMedkit\t({3BBD44}%d{ffffff}/%d)\nBandage\t({3BBD44}%d{ffffff}/%d)", hData[hid][hMedicine], GetHouseStorage(hid, LIMIT_MEDICINE), hData[hid][hMedkit], GetHouseStorage(hid, LIMIT_MEDKIT), hData[hid][hBandage], GetHouseStorage(hid, LIMIT_BANDAGE));
			// 	ShowPlayerDialog(playerid, HOUSE_DRUGS, DIALOG_STYLE_TABLIST, "Drugs Storage", string, "Pilih", "Kembali");
			// }
			else if(listitem == 1)
			{
				format(string, sizeof(string), "Material\t({3BBD44}%d{ffffff}/%d)\nComponent\t({3BBD44}%d{ffffff}/%d)\n{FF0000}Marijuana\t(%d{ffffff}/%d)", hData[hid][hMaterial], GetHouseStorage(hid, LIMIT_MATERIAL),  hData[hid][hComponent], GetHouseStorage(hid, LIMIT_COMPONENT), hData[hid][hMarijuana], GetHouseStorage(hid, LIMIT_MARIJUANA));
				ShowPlayerDialog(playerid, HOUSE_OTHER, DIALOG_STYLE_TABLIST, "Other Storage", string, "Pilih", "Kembali");
			}
		}
		return 1;
	}
	if(dialogid == HOUSE_WEAPONS)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse]))
			if(pData[playerid][pFaction] != 1)
				return ErrorMsg(playerid, "You don't own this house.");

		if(response)
		{
			if(hData[houseid][hWeapon][listitem] != 0)
			{
				GivePlayerWeaponEx(playerid, hData[houseid][hWeapon][listitem], hData[houseid][hAmmo][listitem]);

				SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has taken a \"%s\" from their weapon storage.", ReturnName(playerid), ReturnWeaponName(hData[houseid][hWeapon][listitem]));

				hData[houseid][hWeapon][listitem] = 0;
				hData[houseid][hAmmo][listitem] = 0;

				House_Save(houseid);
				House_WeaponStorageSmall(playerid, houseid);
			}
			else
			{
				new
					weaponid = GetPlayerWeaponEx(playerid),
					ammo = GetPlayerAmmoEx(playerid);

				if(!weaponid)
					return ErrorMsg(playerid, "You are not holding any weapon!");

				/*if(weaponid == 23 && pData[playerid][pTazer])
					return ErrorMsg(playerid, "You can't store a tazer into your safe.");

				if(weaponid == 25 && pData[playerid][pBeanBag])
					return ErrorMsg(playerid, "You can't store a beanbag shotgun into your safe.");*/

				ResetWeapon(playerid, weaponid);
				SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has stored a \"%s\" into their weapon storage.", ReturnName(playerid), ReturnWeaponName(weaponid));

				hData[houseid][hWeapon][listitem] = weaponid;
				hData[houseid][hAmmo][listitem] = ammo;

				House_Save(houseid);
				House_WeaponStorageSmall(playerid, houseid);
			}
		}
		return 1;
	}
	if(dialogid == HOUSE_WEAPONSVERYSMALL)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse]))
			if(pData[playerid][pFaction] != 1)
				return ErrorMsg(playerid, "You don't own this house.");

		if(response)
		{
			if(hData[houseid][hWeapon][listitem] != 0)
			{
				GivePlayerWeaponEx(playerid, hData[houseid][hWeapon][listitem], hData[houseid][hAmmo][listitem]);

				SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has taken a \"%s\" from their weapon storage.", ReturnName(playerid), ReturnWeaponName(hData[houseid][hWeapon][listitem]));

				hData[houseid][hWeapon][listitem] = 0;
				hData[houseid][hAmmo][listitem] = 0;

				House_Save(houseid);
				House_WeaponStorageverySmall(playerid, houseid);
			}
			else
			{
				new
					weaponid = GetPlayerWeaponEx(playerid),
					ammo = GetPlayerAmmoEx(playerid);

				if(!weaponid)
					return ErrorMsg(playerid, "You are not holding any weapon!");

				/*if(weaponid == 23 && pData[playerid][pTazer])
					return ErrorMsg(playerid, "You can't store a tazer into your safe.");

				if(weaponid == 25 && pData[playerid][pBeanBag])
					return ErrorMsg(playerid, "You can't store a beanbag shotgun into your safe.");*/

				ResetWeapon(playerid, weaponid);
				SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has stored a \"%s\" into their weapon storage.", ReturnName(playerid), ReturnWeaponName(weaponid));

				hData[houseid][hWeapon][listitem] = weaponid;
				hData[houseid][hAmmo][listitem] = ammo;

				House_Save(houseid);
				House_WeaponStorageverySmall(playerid, houseid);
			}
		}
		return 1;
	}
	if(dialogid == HOUSE_WEAPONSMEDIUM)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse]))
			if(pData[playerid][pFaction] != 1)
				return ErrorMsg(playerid, "You don't own this house.");

		if(response)
		{
			if(hData[houseid][hWeapon][listitem] != 0)
			{
				GivePlayerWeaponEx(playerid, hData[houseid][hWeapon][listitem], hData[houseid][hAmmo][listitem]);

				SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has taken a \"%s\" from their weapon storage.", ReturnName(playerid), ReturnWeaponName(hData[houseid][hWeapon][listitem]));

				hData[houseid][hWeapon][listitem] = 0;
				hData[houseid][hAmmo][listitem] = 0;

				House_Save(houseid);
				House_WeaponStorage(playerid, houseid);
			}
			else
			{
				new
					weaponid = GetPlayerWeaponEx(playerid),
					ammo = GetPlayerAmmoEx(playerid);

				if(!weaponid)
					return ErrorMsg(playerid, "You are not holding any weapon!");

				/*if(weaponid == 23 && pData[playerid][pTazer])
					return ErrorMsg(playerid, "You can't store a tazer into your safe.");

				if(weaponid == 25 && pData[playerid][pBeanBag])
					return ErrorMsg(playerid, "You can't store a beanbag shotgun into your safe.");*/

				ResetWeapon(playerid, weaponid);
				SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has stored a \"%s\" into their weapon storage.", ReturnName(playerid), ReturnWeaponName(weaponid));

				hData[houseid][hWeapon][listitem] = weaponid;
				hData[houseid][hAmmo][listitem] = ammo;

				House_Save(houseid);
				House_WeaponStorage(playerid, houseid);
			}
		}
		return 1;
	}
	if(dialogid == HOUSE_WEAPONSHIGH)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse]))
			if(pData[playerid][pFaction] != 1)
				return ErrorMsg(playerid, "You don't own this house.");

		if(response)
		{
			if(hData[houseid][hWeapon][listitem] != 0)
			{
				GivePlayerWeaponEx(playerid, hData[houseid][hWeapon][listitem], hData[houseid][hAmmo][listitem]);

				SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has taken a \"%s\" from their weapon storage.", ReturnName(playerid), ReturnWeaponName(hData[houseid][hWeapon][listitem]));

				hData[houseid][hWeapon][listitem] = 0;
				hData[houseid][hAmmo][listitem] = 0;

				House_Save(houseid);
				House_WeaponStorageLarge(playerid, houseid);
			}
			else
			{
				new
					weaponid = GetPlayerWeaponEx(playerid),
					ammo = GetPlayerAmmoEx(playerid);

				if(!weaponid)
					return ErrorMsg(playerid, "You are not holding any weapon!");

				/*if(weaponid == 23 && pData[playerid][pTazer])
					return ErrorMsg(playerid, "You can't store a tazer into your safe.");

				if(weaponid == 25 && pData[playerid][pBeanBag])
					return ErrorMsg(playerid, "You can't store a beanbag shotgun into your safe.");*/

				ResetWeapon(playerid, weaponid);
				SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has stored a \"%s\" into their weapon storage.", ReturnName(playerid), ReturnWeaponName(weaponid));

				hData[houseid][hWeapon][listitem] = weaponid;
				hData[houseid][hAmmo][listitem] = ammo;

				House_Save(houseid);
				House_WeaponStorageLarge(playerid, houseid);
			}
		}
		return 1;
	}
	if(dialogid == HOUSE_WEAPONSVERYHIGH)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse]))
			if(pData[playerid][pFaction] != 1)
				return ErrorMsg(playerid, "You don't own this house.");

		if(response)
		{
			if(hData[houseid][hWeapon][listitem] != 0)
			{
				GivePlayerWeaponEx(playerid, hData[houseid][hWeapon][listitem], hData[houseid][hAmmo][listitem]);

				SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has taken a \"%s\" from their weapon storage.", ReturnName(playerid), ReturnWeaponName(hData[houseid][hWeapon][listitem]));

				hData[houseid][hWeapon][listitem] = 0;
				hData[houseid][hAmmo][listitem] = 0;

				House_Save(houseid);
				House_WeaponStorageVeryLarge(playerid, houseid);
			}
			else
			{
				new
					weaponid = GetPlayerWeaponEx(playerid),
					ammo = GetPlayerAmmoEx(playerid);

				if(!weaponid)
					return ErrorMsg(playerid, "You are not holding any weapon!");

				/*if(weaponid == 23 && pData[playerid][pTazer])
					return ErrorMsg(playerid, "You can't store a tazer into your safe.");

				if(weaponid == 25 && pData[playerid][pBeanBag])
					return ErrorMsg(playerid, "You can't store a beanbag shotgun into your safe.");*/

				ResetWeapon(playerid, weaponid);
				SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has stored a \"%s\" into their weapon storage.", ReturnName(playerid), ReturnWeaponName(weaponid));

				hData[houseid][hWeapon][listitem] = weaponid;
				hData[houseid][hAmmo][listitem] = ammo;

				House_Save(houseid);
				House_WeaponStorageVeryLarge(playerid, houseid);
			}
		}
		return 1;
	}
	if(dialogid == HOUSE_MONEY)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, houseid)) return ErrorMsg(playerid, "You don't own this house.");
		if(response)
		{
			switch (listitem)
			{
				case 0:
				{
					ShowPlayerDialog(playerid, HOUSE_REALMONEY, DIALOG_STYLE_LIST, "Money Safe", "Withdraw from safe\nDeposit into safe", "Pilih", "Kembali");
				}
				case 1:
				{
					ShowPlayerDialog(playerid, HOUSE_REDMONEY, DIALOG_STYLE_LIST, "RedMoney Safe", "Withdraw from safe\nDeposit into safe", "Pilih", "Kembali");
				}
			}
		}
		else House_OpenLemari(playerid, houseid);
		return 1;
	}
	if(dialogid == HOUSE_REALMONEY)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "You don't own this house.");
		if(response)
		{
			switch (listitem)
			{
				case 0:
				{
					new str[128];
					format(str, sizeof(str), "Safe Balance: %s\n\nPlease enter how much money you wish to withdraw from the safe:", FormatMoney(hData[houseid][hMoney]));
					ShowPlayerDialog(playerid, HOUSE_WITHDRAW_REALMONEY, DIALOG_STYLE_INPUT, "Withdraw from safe", str, "Withdraw", "Kembali");
				}
				case 1:
				{
					new str[128];
					format(str, sizeof(str), "Safe Balance: %s\n\nPlease enter how much money you wish to deposit into the safe:", FormatMoney(hData[houseid][hMoney]));
					ShowPlayerDialog(playerid, HOUSE_DEPOSIT_REALMONEY, DIALOG_STYLE_INPUT, "Deposit into safe", str, "Deposit", "Kembali");
				}
			}
		}
		else House_OpenLemari(playerid, houseid);
		return 1;
	}
	if(dialogid == HOUSE_WITHDRAW_REALMONEY)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "You don't own this house.");

		if(response)
		{
			new amount = strval(inputtext);

			if(isnull(inputtext))
			{
				new str[128];
				format(str, sizeof(str), "Safe Balance: %s\n\nPlease enter how much money you wish to withdraw from the safe:", FormatMoney(hData[houseid][hMoney]));
				ShowPlayerDialog(playerid, HOUSE_WITHDRAW_REALMONEY, DIALOG_STYLE_INPUT, "Withdraw from safe", str, "Withdraw", "Kembali");
				return 1;
			}
			if(amount < 1 || amount > hData[houseid][hMoney])
			{
				new str[128];
				format(str, sizeof(str), "Error: Insufficient funds.\n\nSafe Balance: %s\n\nPlease enter how much money you wish to withdraw from the safe:", FormatMoney(hData[houseid][hMoney]));
				ShowPlayerDialog(playerid, HOUSE_WITHDRAW_REALMONEY, DIALOG_STYLE_INPUT, "Withdraw from safe", str, "Withdraw", "Kembali");
				return 1;
			}
			hData[houseid][hMoney] -= amount;
			GiveMoney(playerid, amount);

			House_Save(houseid);
			House_OpenLemari(playerid, houseid);

			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has withdrawn %s from their house safe.", ReturnName(playerid), FormatMoney(amount));
		}
		else ShowPlayerDialog(playerid, HOUSE_REALMONEY, DIALOG_STYLE_LIST, "Money Safe", "Withdraw from safe\nDeposit into safe", "Pilih", "Kembali");
		return 1;
	}
	if(dialogid == HOUSE_DEPOSIT_REALMONEY)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "You don't own this house.");
		if(response)
		{
			new amount = strval(inputtext);

			if(isnull(inputtext))
			{
				new str[128];
				format(str, sizeof(str), "Safe Balance: %s\n\nPlease enter how much money you wish to deposit into the safe:", FormatMoney(hData[houseid][hMoney]));
				ShowPlayerDialog(playerid, HOUSE_DEPOSIT_REALMONEY, DIALOG_STYLE_INPUT, "Deposit into safe", str, "Deposit", "Kembali");
				return 1;
			}
			if(amount < 1 || amount > GetMoney(playerid))
			{
				new str[128];
				format(str, sizeof(str), "Error: Insufficient funds.\n\nSafe Balance: %s\n\nPlease enter how much money you wish to deposit into the safe:", FormatMoney(hData[houseid][hMoney]));
				ShowPlayerDialog(playerid, HOUSE_DEPOSIT_REALMONEY, DIALOG_STYLE_INPUT, "Deposit into safe", str, "Deposit", "Kembali");
				return 1;
			}
			hData[houseid][hMoney] += amount;
			TakeMoney(playerid, amount);

			House_Save(houseid);
			House_OpenLemari(playerid, houseid);

			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has deposited %s into their house safe.", ReturnName(playerid), FormatMoney(amount));
		}
		else ShowPlayerDialog(playerid, HOUSE_REALMONEY, DIALOG_STYLE_LIST, "Money Safe", "Withdraw from safe\nDeposit into safe", "Pilih", "Kembali");
		return 1;
	}
	//////////////////////////////////////////////////////
	if(dialogid == HOUSE_REDMONEY)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "You don't own this house.");
		if(response)
		{
			switch (listitem)
			{
				case 0:
				{
					new str[128];
					format(str, sizeof(str), "Safe Balance: %s\n\nPlease enter how much money you wish to withdraw from the safe:", FormatMoney(hData[houseid][hRedMoney]));
					ShowPlayerDialog(playerid, HOUSE_WITHDRAW_REDMONEY, DIALOG_STYLE_INPUT, "Withdraw from safe", str, "Withdraw", "Kembali");
				}
				case 1:
				{
					new str[128];
					format(str, sizeof(str), "Safe Balance: %s\n\nPlease enter how much money you wish to deposit into the safe:", FormatMoney(hData[houseid][hRedMoney]));
					ShowPlayerDialog(playerid, HOUSE_DEPOSIT_REDMONEY, DIALOG_STYLE_INPUT, "Deposit into safe", str, "Deposit", "Kembali");
				}
			}
		}
		else House_OpenLemari(playerid, houseid);
		return 1;
	}
	if(dialogid == HOUSE_WITHDRAW_REDMONEY)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "You don't own this house.");

		if(response)
		{
			new amount = strval(inputtext);

			if(isnull(inputtext))
			{
				new str[128];
				format(str, sizeof(str), "Safe Balance: %s\n\nPlease enter how much money you wish to withdraw from the safe:", FormatMoney(hData[houseid][hRedMoney]));
				ShowPlayerDialog(playerid, HOUSE_WITHDRAW_REDMONEY, DIALOG_STYLE_INPUT, "Withdraw from safe", str, "Withdraw", "Kembali");
				return 1;
			}
			if(amount < 1 || amount > hData[houseid][hRedMoney])
			{
				new str[128];
				format(str, sizeof(str), "Error: Insufficient funds.\n\nSafe Balance: %s\n\nPlease enter how much money you wish to withdraw from the safe:", FormatMoney(hData[houseid][hRedMoney]));
				ShowPlayerDialog(playerid, HOUSE_WITHDRAW_REDMONEY, DIALOG_STYLE_INPUT, "Withdraw from safe", str, "Withdraw", "Kembali");
				return 1;
			}
			hData[houseid][hRedMoney] -= amount;
			Inventory_Add(playerid, "Dirty Money", 1212, amount);

			House_Save(houseid);
			House_OpenLemari(playerid, houseid);

			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has withdrawn %s from their house safe.", ReturnName(playerid), FormatMoney(amount));
		}
		else ShowPlayerDialog(playerid, HOUSE_REDMONEY, DIALOG_STYLE_LIST, "Money Safe", "Withdraw from safe\nDeposit into safe", "Pilih", "Kembali");
		return 1;
	}
	if(dialogid == HOUSE_DEPOSIT_REDMONEY)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "You don't own this house.");
		if(response)
		{
			new amount = strval(inputtext);

			if(isnull(inputtext))
			{
				new str[128];
				format(str, sizeof(str), "Safe Balance: %s\n\nPlease enter how much money you wish to deposit into the safe:", FormatMoney(hData[houseid][hRedMoney]));
				ShowPlayerDialog(playerid, HOUSE_DEPOSIT_REDMONEY, DIALOG_STYLE_INPUT, "Deposit into safe", str, "Deposit", "Kembali");
				return 1;
			}
			if(amount < 1 || amount > GetDirtyMoney(playerid))
			{
				new str[128];
				format(str, sizeof(str), "Error: Insufficient funds.\n\nSafe Balance: %s\n\nPlease enter how much money you wish to deposit into the safe:", FormatMoney(hData[houseid][hRedMoney]));
				ShowPlayerDialog(playerid, HOUSE_DEPOSIT_REDMONEY, DIALOG_STYLE_INPUT, "Deposit into safe", str, "Deposit", "Kembali");
				return 1;
			}
			hData[houseid][hRedMoney] += amount;
			Inventory_Add(playerid, "Dirty Money", 1212, amount);

			House_Save(houseid);
			House_OpenLemari(playerid, houseid);

			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s has deposited %s into their house safe.", ReturnName(playerid), FormatMoney(amount));
		}
		else ShowPlayerDialog(playerid, HOUSE_REDMONEY, DIALOG_STYLE_LIST, "Money Safe", "Withdraw from safe\nDeposit into safe", "Pilih", "Kembali");
		return 1;
	}
	// //======================================================[ FOOD HOME STORAGE ]=============================================================//
	// if(dialogid == HOUSE_FOODDRINK)
	// {
	// 	new houseid = pData[playerid][pInHouse];
	// 	if(!Player_OwnsHouse(playerid, houseid)) return ErrorMsg(playerid, "Ini bukan rumah anda!.");
	// 	if(response)
	// 	{
	// 		switch (listitem)
	// 		{
	// 			case 0:
	// 			{
	// 				ShowPlayerDialog(playerid, HOUSE_FOOD, DIALOG_STYLE_LIST, "Snack Storage", "Ambil Snack dari penyimpanan\nSimpan Snack ke penyimpanan", "Pilih", "Kembali");
	// 			}
	// 			case 1:
	// 			{
	// 				ShowPlayerDialog(playerid, HOUSE_DRINK, DIALOG_STYLE_LIST, "Sprunk Storage", "Ambil Sprunk dari penyimpanan\nSimpan Sprunk dari penyimpanan", "Pilih", "Kembali");
	// 			}
	// 		}
	// 	}
	// 	else House_OpenLemari(playerid, houseid);
	// 	return 1;
	// }
	// if(dialogid == HOUSE_FOOD)
	// {
	// 	new houseid = pData[playerid][pInHouse];
	// 	if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");
	// 	if(response)
	// 	{
	// 		switch (listitem)
	// 		{
	// 			case 0:
	// 			{
	// 				new str[128];
	// 				format(str, sizeof(str), "Snack yang tersedia: %d\n\nSilakan masukkan berapa banyak Snack yang ingin Anda ambil dari penyimpanan:", hData[houseid][hSnack]);
	// 				ShowPlayerDialog(playerid, HOUSE_FOOD_WITHDRAW, DIALOG_STYLE_INPUT, "Snack Storage", str, "Ambil", "Kembali");
	// 			}
	// 			case 1:
	// 			{
	// 				new str[128];
	// 				format(str, sizeof(str), "Snack yang anda bawa: %d\n\nSilakan masukkan berapa banyak Snack yang ingin Anda simpan ke dalam penyimpanan rumah:", pData[playerid][pSnack]);
	// 				ShowPlayerDialog(playerid, HOUSE_FOOD_DEPOSIT, DIALOG_STYLE_INPUT, "Snack Storage", str, "Simpan", "Kembali");
	// 			}
	// 		}
	// 	}
	// 	else
	// 	{
	// 		new string[200];
	// 		format(string, sizeof(string), "Food\t({3BBD44}%d{ffffff}/%d)\nDrink\t({3BBD44}%d{ffffff}/%d)", hData[houseid][hSnack], GetHouseStorage(houseid, LIMIT_SNACK), hData[houseid][hSprunk], GetHouseStorage(houseid, LIMIT_SPRUNK));
	// 		ShowPlayerDialog(playerid, HOUSE_FOODDRINK, DIALOG_STYLE_TABLIST, "Food & Drink", string, "Pilih", "Kembali");
	// 	}
	// 	return 1;
	// }
	// if(dialogid == HOUSE_FOOD_WITHDRAW)
	// {
	// 	new houseid = pData[playerid][pInHouse];
	// 	if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");

	// 	if(response)
	// 	{
	// 		new amount = strval(inputtext);

	// 		if(isnull(inputtext))
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Snack yang tersedia: %d\n\nSilakan masukkan berapa banyak Snack yang ingin Anda ambil dari penyimpanan:", hData[houseid][hSnack]);
	// 			ShowPlayerDialog(playerid, HOUSE_FOOD_WITHDRAW, DIALOG_STYLE_INPUT, "Snack Storage", str, "Ambil", "Kembali");
	// 			return 1;
	// 		}
	// 		if(amount < 1 || amount > hData[houseid][hSnack])
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Error: Snack tidak mencukupi!.\n\nSnack yang tersedia: %d\n\nSilakan masukkan berapa banyak Snack yang ingin Anda ambil dari penyimpanan:", hData[houseid][hSnack]);
	// 			ShowPlayerDialog(playerid, HOUSE_FOOD_WITHDRAW, DIALOG_STYLE_INPUT, "Snack Storage", str, "Ambil", "Kembali");
	// 			return 1;
	// 		}
	// 		hData[houseid][hSnack] -= amount;
	// 		pData[playerid][pSnack] += amount;

	// 		House_Save(houseid);
	// 		House_OpenLemari(playerid, houseid);

	// 		SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah mengambil %d snack dari penyimpanan rumah.", ReturnName(playerid), amount);
	// 	}
	// 	else ShowPlayerDialog(playerid, HOUSE_FOOD, DIALOG_STYLE_LIST, "Snack Storage", "Ambil Snack dari penyimpanan\nSimpan Snack ke penyimpanan", "Pilih", "Kembali");
	// 	return 1;
	// }
	// if(dialogid == HOUSE_FOOD_DEPOSIT)
	// {
	// 	new houseid = pData[playerid][pInHouse];
	// 	if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");
	// 	if(response)
	// 	{
	// 		new amount = strval(inputtext);

	// 		if(isnull(inputtext))
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Snack yang anda bawa: %d\n\nSilakan masukkan berapa banyak Snack yang ingin Anda simpan ke dalam penyimpanan:", pData[playerid][pSnack]);
	// 			ShowPlayerDialog(playerid, HOUSE_FOOD_DEPOSIT, DIALOG_STYLE_INPUT, "Snack Storage", str, "Simpan", "Kembali");
	// 			return 1;
	// 		}
	// 		if(amount < 1 || amount > pData[playerid][pSnack])
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Error: Snack tidak mencukupi!.\n\nSnack yang anda bawa: %d\n\nSilakan masukkan berapa banyak Snack yang ingin Anda simpan ke dalam penyimpanan:", pData[playerid][pSnack]);
	// 			ShowPlayerDialog(playerid, HOUSE_FOOD_DEPOSIT, DIALOG_STYLE_INPUT, "Snack Storage", str, "Simpan", "Kembali");
	// 			return 1;
	// 		}
	// 		if(GetHouseStorage(houseid, LIMIT_SNACK) < hData[houseid][hSnack] + amount)
	// 		{
	// 			new str[200];
	// 			format(str, sizeof(str), "Error: Storage tidak bisa menampung lebih dari %d Snack!.\n\nSnack yang anda bawa: %d\n\nSilakan masukkan berapa banyak Snack yang ingin Anda simpan ke dalam penyimpanan:", GetHouseStorage(houseid, LIMIT_SNACK), pData[playerid][pSnack]);
	// 			ShowPlayerDialog(playerid, HOUSE_FOOD_DEPOSIT, DIALOG_STYLE_INPUT, "Snack Storage", str, "Simpan", "Kembali");
	// 			return 1;
	// 		}

	// 		hData[houseid][hSnack] += amount;
	// 		pData[playerid][pSnack] -= amount;

	// 		House_Save(houseid);
	// 		House_OpenLemari(playerid, houseid);

	// 		SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah menyimpan %d snack ke penyimpanan rumah.", ReturnName(playerid), amount);
	// 	}
	// 	else ShowPlayerDialog(playerid, HOUSE_FOOD, DIALOG_STYLE_LIST, "Snack Storage", "Ambil Snack dari penyimpanan\nSimpan Snack ke penyimpanan", "Pilih", "Kembali");
	// 	return 1;
	// }
	// //======================================================[ SPRUNK HOME STORAGE ]==============================================//
	// if(dialogid == HOUSE_DRINK)
	// {
	// 	new houseid = pData[playerid][pInHouse];
	// 	if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");
	// 	if(response)
	// 	{
	// 		switch (listitem)
	// 		{
	// 			case 0:
	// 			{
	// 				new str[128];
	// 				format(str, sizeof(str), "Sprunk yang tersedia: %d\n\nSilakan masukkan berapa banyak Sprunk yang ingin Anda ambil dari penyimpanan:", hData[houseid][hSprunk]);
	// 				ShowPlayerDialog(playerid, HOUSE_DRINK_WITHDRAW, DIALOG_STYLE_INPUT, "Sprunk Storage", str, "Ambil", "Kembali");
	// 			}
	// 			case 1:
	// 			{
	// 				new str[128];
	// 				format(str, sizeof(str), "Sprunk yang anda bawa: %d\n\nSilakan masukkan berapa banyak Sprunk yang ingin Anda simpan ke dalam penyimpanan rumah:", pData[playerid][pSprunk]);
	// 				ShowPlayerDialog(playerid, HOUSE_DRINK_DEPOSIT, DIALOG_STYLE_INPUT, "Sprunk Storage", str, "Simpan", "Kembali");
	// 			}
	// 		}
	// 	}
	// 	else
	// 	{
	// 		new string[200];
	// 		format(string, sizeof(string), "Food\t({3BBD44}%d{ffffff}/%d)\nDrink\t({3BBD44}%d{ffffff}/%d)", hData[houseid][hSnack], GetHouseStorage(houseid, LIMIT_SNACK), hData[houseid][hSprunk], GetHouseStorage(houseid, LIMIT_SPRUNK));
	// 		ShowPlayerDialog(playerid, HOUSE_FOODDRINK, DIALOG_STYLE_TABLIST, "Food & Drink", string, "Pilih", "Kembali");
	// 	}
	// 	return 1;
	// }
	// if(dialogid == HOUSE_DRINK_WITHDRAW)
	// {
	// 	new houseid = pData[playerid][pInHouse];
	// 	if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");

	// 	if(response)
	// 	{
	// 		new amount = strval(inputtext);

	// 		if(isnull(inputtext))
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Sprunk yang tersedia: %d\n\nSilakan masukkan berapa banyak Sprunk yang ingin Anda ambil dari penyimpanan:", hData[houseid][hSprunk]);
	// 			ShowPlayerDialog(playerid, HOUSE_DRINK_WITHDRAW, DIALOG_STYLE_INPUT, "Sprunk Storage", str, "Ambil", "Kembali");
	// 			return 1;
	// 		}
	// 		if(amount < 1 || amount > hData[houseid][hSprunk])
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Error: Sprunk tidak mencukupi!.\n\nSprunk yang tersedia: %d\n\nSilakan masukkan berapa banyak Sprunk yang ingin Anda ambil dari penyimpanan:", hData[houseid][hSprunk]);
	// 			ShowPlayerDialog(playerid, HOUSE_DRINK_WITHDRAW, DIALOG_STYLE_INPUT, "Sprunk Storage", str, "Ambil", "Kembali");
	// 			return 1;
	// 		}
	// 		hData[houseid][hSprunk] -= amount;
	// 		pData[playerid][pSprunk] += amount;

	// 		House_Save(houseid);
	// 		House_OpenLemari(playerid, houseid);

	// 		SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah mengambil %d sprunk dari penyimpanan rumah.", ReturnName(playerid), amount);
	// 	}
	// 	else ShowPlayerDialog(playerid, HOUSE_DRINK, DIALOG_STYLE_LIST, "Sprunk Storage", "Ambil Sprunk dari penyimpanan\nSimpan Sprunk ke penyimpanan", "Pilih", "Kembali");
	// 	return 1;
	// }
	// if(dialogid == HOUSE_DRINK_DEPOSIT)
	// {
	// 	new houseid = pData[playerid][pInHouse];
	// 	if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");
	// 	if(response)
	// 	{
	// 		new amount = strval(inputtext);

	// 		if(isnull(inputtext))
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Sprunk yang anda bawa: %d\n\nSilakan masukkan berapa banyak Sprunk yang ingin Anda simpan ke dalam penyimpanan:", pData[playerid][pSprunk]);
	// 			ShowPlayerDialog(playerid, HOUSE_DRINK_DEPOSIT, DIALOG_STYLE_INPUT, "Sprunk Storage", str, "Simpan", "Kembali");
	// 			return 1;
	// 		}
	// 		if(amount < 1 || amount > pData[playerid][pSprunk])
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Error: Sprunk tidak mencukupi!.\n\nSprunk yang anda bawa: %d\n\nSilakan masukkan berapa banyak Sprunk yang ingin Anda simpan ke dalam penyimpanan:", pData[playerid][pSprunk]);
	// 			ShowPlayerDialog(playerid, HOUSE_DRINK_DEPOSIT, DIALOG_STYLE_INPUT, "Sprunk Storage", str, "Simpan", "Kembali");
	// 			return 1;
	// 		}
	// 		if(GetHouseStorage(houseid, LIMIT_SPRUNK) < hData[houseid][hSprunk] + amount)
	// 		{
	// 			new str[200];
	// 			format(str, sizeof(str), "Error: Storage tidak bisa menampung lebih dari %d Sprunk!.\n\nSprunk yang anda bawa: %d\n\nSilakan masukkan berapa banyak Sprunk yang ingin Anda simpan ke dalam penyimpanan:", GetHouseStorage(houseid, LIMIT_SPRUNK), pData[playerid][pSprunk]);
	// 			ShowPlayerDialog(playerid, HOUSE_DRINK_DEPOSIT, DIALOG_STYLE_INPUT, "Sprunk Storage", str, "Simpan", "Kembali");
	// 			return 1;
	// 		}
	// 		hData[houseid][hSprunk] += amount;
	// 		pData[playerid][pSprunk] -= amount;

	// 		House_Save(houseid);
	// 		House_OpenLemari(playerid, houseid);

	// 		SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah menyimpan %d sprunk ke penyimpanan rumah.", ReturnName(playerid), amount);
	// 	}
	// 	else ShowPlayerDialog(playerid, HOUSE_DRINK, DIALOG_STYLE_LIST, "Sprunk Storage", "Ambil Sprunk dari penyimpanan\nSimpan Sprunk ke penyimpanan", "Pilih", "Kembali");
	// 	return 1;
	// }
	// //=====================================================[ DRUGS HOME STORAGE ]=================================================//
	// if(dialogid == HOUSE_DRUGS)
	// {
	// 	new houseid = pData[playerid][pInHouse];
	// 	if(!Player_OwnsHouse(playerid, houseid)) return ErrorMsg(playerid, "Ini bukan rumah anda!.");
	// 	if(response)
	// 	{
	// 		switch (listitem)
	// 		{
	// 			case 0:
	// 			{
	// 				ShowPlayerDialog(playerid, HOUSE_MEDICINE, DIALOG_STYLE_LIST, "Medicine Storage", "Ambil Medicine dari penyimpanan\nSimpan Medicine ke penyimpanan", "Pilih", "Kembali");
	// 			}
	// 			case 1:
	// 			{
	// 				ShowPlayerDialog(playerid, HOUSE_MEDKIT, DIALOG_STYLE_LIST, "Medkit Storage", "Ambil Medkit dari penyimpanan\nSimpan Medkit dari penyimpanan", "Pilih", "Kembali");
	// 			}
	// 			case 2:
	// 			{
	// 				ShowPlayerDialog(playerid, HOUSE_BANDAGE, DIALOG_STYLE_LIST, "Bandage Storage", "Ambil Bandage dari penyimpanan\nSimpan Bandage dari penyimpanan", "Pilih", "Kembali");
	// 			}
	// 		}
	// 	}
	// 	else House_OpenLemari(playerid, houseid);
	// 	return 1;
	// }
	// //=======================================================[ MEDICINE HOME STORAGE]===============================================//
	// if(dialogid == HOUSE_MEDICINE)
	// {
	// 	new houseid = pData[playerid][pInHouse];
	// 	if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");
	// 	if(response)
	// 	{
	// 		switch (listitem)
	// 		{
	// 			case 0:
	// 			{
	// 				new str[128];
	// 				format(str, sizeof(str), "Medicine yang tersedia: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Medicine yang ingin Anda ambil dari penyimpanan:", hData[houseid][hMedicine]);
	// 				ShowPlayerDialog(playerid, HOUSE_MEDICINE_WITHDRAW, DIALOG_STYLE_INPUT, "Medicine Storage", str, "Ambil", "Kembali");
	// 			}
	// 			case 1:
	// 			{
	// 				new str[128];
	// 				format(str, sizeof(str), "Medicine yang anda bawa: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Medicine yang ingin Anda simpan ke dalam penyimpanan rumah:", pData[playerid][pMedicine]);
	// 				ShowPlayerDialog(playerid, HOUSE_MEDICINE_DEPOSIT, DIALOG_STYLE_INPUT, "Medicine Storage", str, "Simpan", "Kembali");
	// 			}
	// 		}
	// 	}
	// 	else
	// 	{
	// 		new string[200];
	// 		format(string, sizeof(string), "Medicine\t({3BBD44}%d{ffffff}/%d)\nMedkit\t({3BBD44}%d{ffffff}/%d)\nBandage\t({3BBD44}%d{ffffff}/%d)", hData[houseid][hMedicine], GetHouseStorage(houseid, LIMIT_MEDICINE), hData[houseid][hMedkit], GetHouseStorage(houseid, LIMIT_MEDKIT), hData[houseid][hBandage], GetHouseStorage(houseid, LIMIT_BANDAGE));
	// 		ShowPlayerDialog(playerid, HOUSE_DRUGS, DIALOG_STYLE_TABLIST, "Drugs Storage", string, "Pilih", "Kembali");
	// 	}
	// 	return 1;
	// }
	// if(dialogid == HOUSE_MEDICINE_WITHDRAW)
	// {
	// 	new houseid = pData[playerid][pInHouse];
	// 	if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");

	// 	if(response)
	// 	{
	// 		new amount = strval(inputtext);

	// 		if(isnull(inputtext))
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Medicine yang tersedia: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Medicine yang ingin Anda ambil dari penyimpanan:", hData[houseid][hMedicine]);
	// 			ShowPlayerDialog(playerid, HOUSE_MEDICINE_WITHDRAW, DIALOG_STYLE_INPUT, "Medicine Storage", str, "Ambil", "Kembali");
	// 			return 1;
	// 		}
	// 		if(amount < 1 || amount > hData[houseid][hMedicine])
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Error: {ff0000}Medicine tidak mencukupi!{ffffff}.\n\nMedicine yang tersedia: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Medicine yang ingin Anda ambil dari penyimpanan:", hData[houseid][hMedicine]);
	// 			ShowPlayerDialog(playerid, HOUSE_MEDICINE_WITHDRAW, DIALOG_STYLE_INPUT, "Medicine Storage", str, "Ambil", "Kembali");
	// 			return 1;
	// 		}
	// 		hData[houseid][hMedicine] -= amount;
	// 		pData[playerid][pMedicine] += amount;

	// 		House_Save(houseid);
	// 		House_OpenLemari(playerid, houseid);

	// 		SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah mengambil %d medicine dari penyimpanan rumah.", ReturnName(playerid), amount);
	// 	}
	// 	else ShowPlayerDialog(playerid, HOUSE_MEDICINE, DIALOG_STYLE_LIST, "Medicine Storage", "Ambil Medicine dari penyimpanan\nSimpan Medicine ke penyimpanan", "Pilih", "Kembali");
	// 	return 1;
	// }
	// if(dialogid == HOUSE_MEDICINE_DEPOSIT)
	// {
	// 	new houseid = pData[playerid][pInHouse];
	// 	if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");
	// 	if(response)
	// 	{
	// 		new amount = strval(inputtext);

	// 		if(isnull(inputtext))
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Medicine yang anda bawa: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Medicine yang ingin Anda simpan ke dalam penyimpanan:", pData[playerid][pMedicine]);
	// 			ShowPlayerDialog(playerid, HOUSE_MEDICINE_DEPOSIT, DIALOG_STYLE_INPUT, "Medicine Storage", str, "Simpan", "Kembali");
	// 			return 1;
	// 		}
	// 		if(amount < 1 || amount > pData[playerid][pMedicine])
	// 		{
	// 			new str[200];
	// 			format(str, sizeof(str), "Error: {ff0000}Medicine anda tidak mencukupi!{ffffff}.\n\nMedicine yang anda bawa: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Medicine yang ingin Anda simpan ke dalam penyimpanan:", pData[playerid][pMedicine]);
	// 			ShowPlayerDialog(playerid, HOUSE_MEDICINE_DEPOSIT, DIALOG_STYLE_INPUT, "Medicine Storage", str, "Simpan", "Kembali");
	// 			return 1;
	// 		}
	// 		if(GetHouseStorage(houseid, LIMIT_MEDICINE) < hData[houseid][hMedicine] + amount)
	// 		{
	// 			new str[200];
	// 			format(str, sizeof(str), "Error: Storage tidak bisa menampung lebih dari %d Medicine!.\n\nMedicine yang anda bawa: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Medicine yang ingin Anda simpan ke dalam penyimpanan:", GetHouseStorage(houseid, LIMIT_MEDICINE), pData[playerid][pMedicine]);
	// 			ShowPlayerDialog(playerid, HOUSE_MEDICINE_DEPOSIT, DIALOG_STYLE_INPUT, "Medicine Storage", str, "Simpan", "Kembali");
	// 			return 1;
	// 		}

	// 		hData[houseid][hMedicine] += amount;
	// 		pData[playerid][pMedicine] -= amount;

	// 		House_Save(houseid);
	// 		House_OpenLemari(playerid, houseid);

	// 		SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah menyimpan %d medicine ke penyimpanan rumah.", ReturnName(playerid), amount);
	// 	}
	// 	else ShowPlayerDialog(playerid, HOUSE_MEDICINE, DIALOG_STYLE_LIST, "Medicine Storage", "Ambil Medicine dari penyimpanan\nSimpan Medicine ke penyimpanan", "Pilih", "Kembali");
	// 	return 1;
	// }
	// //=======================================================[ MEDKIT HOME STORAGE]===============================================//
	// if(dialogid == HOUSE_MEDKIT)
	// {
	// 	new houseid = pData[playerid][pInHouse];
	// 	if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");
	// 	if(response)
	// 	{
	// 		switch (listitem)
	// 		{
	// 			case 0:
	// 			{
	// 				new str[128];
	// 				format(str, sizeof(str), "Medkit yang tersedia: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Medkit yang ingin Anda ambil dari penyimpanan:", hData[houseid][hMedkit]);
	// 				ShowPlayerDialog(playerid, HOUSE_MEDKIT_WITHDRAW, DIALOG_STYLE_INPUT, "Medkit Storage", str, "Ambil", "Kembali");
	// 			}
	// 			case 1:
	// 			{
	// 				new str[128];
	// 				format(str, sizeof(str), "Medkit yang anda bawa: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Medkit yang ingin Anda simpan ke dalam penyimpanan rumah:", pData[playerid][pMedkit]);
	// 				ShowPlayerDialog(playerid, HOUSE_MEDKIT_DEPOSIT, DIALOG_STYLE_INPUT, "Medkit Storage", str, "Simpan", "Kembali");
	// 			}
	// 		}
	// 	}
	// 	else
	// 	{
	// 		new string[200];
	// 		format(string, sizeof(string), "Medicine\t({3BBD44}%d{ffffff}/%d)\nMedkit\t({3BBD44}%d{ffffff}/%d)\nBandage\t({3BBD44}%d{ffffff}/%d)", hData[houseid][hMedicine], GetHouseStorage(houseid, LIMIT_MEDICINE), hData[houseid][hMedkit], GetHouseStorage(houseid, LIMIT_MEDKIT), hData[houseid][hBandage], GetHouseStorage(houseid, LIMIT_BANDAGE));
	// 		ShowPlayerDialog(playerid, HOUSE_DRUGS, DIALOG_STYLE_TABLIST, "Drugs Storage", string, "Pilih", "Kembali");
	// 	}
	// 	return 1;
	// }
	// if(dialogid == HOUSE_MEDKIT_WITHDRAW)
	// {
	// 	new houseid = pData[playerid][pInHouse];
	// 	if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");

	// 	if(response)
	// 	{
	// 		new amount = strval(inputtext);

	// 		if(isnull(inputtext))
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Medkit yang tersedia: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Medkit yang ingin Anda ambil dari penyimpanan:", hData[houseid][hMedkit]);
	// 			ShowPlayerDialog(playerid, HOUSE_MEDKIT_WITHDRAW, DIALOG_STYLE_INPUT, "Medkit Storage", str, "Ambil", "Kembali");
	// 			return 1;
	// 		}
	// 		if(amount < 1 || amount > hData[houseid][hMedkit])
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Error: {ff0000}Medkit tidak mencukupi!{ffffff}.\n\nMedkit yang tersedia: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Medkit yang ingin Anda ambil dari penyimpanan:", hData[houseid][hMedkit]);
	// 			ShowPlayerDialog(playerid, HOUSE_MEDKIT_WITHDRAW, DIALOG_STYLE_INPUT, "Medkit Storage", str, "Ambil", "Kembali");
	// 			return 1;
	// 		}
	// 		hData[houseid][hMedkit] -= amount;
	// 		pData[playerid][pMedkit] += amount;

	// 		House_Save(houseid);
	// 		House_OpenLemari(playerid, houseid);

	// 		SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah mengambil %d medkit dari penyimpanan rumah.", ReturnName(playerid), amount);
	// 	}
	// 	else ShowPlayerDialog(playerid, HOUSE_MEDKIT, DIALOG_STYLE_LIST, "Medkit Storage", "Ambil Medkit dari penyimpanan\nSimpan Medkit ke penyimpanan", "Pilih", "Kembali");
	// 	return 1;
	// }
	// if(dialogid == HOUSE_MEDKIT_DEPOSIT)
	// {
	// 	new houseid = pData[playerid][pInHouse];
	// 	if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");
	// 	if(response)
	// 	{
	// 		new amount = strval(inputtext);

	// 		if(isnull(inputtext))
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Medkit yang anda bawa: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Medkit yang ingin Anda simpan ke dalam penyimpanan:", pData[playerid][pMedkit]);
	// 			ShowPlayerDialog(playerid, HOUSE_MEDKIT_DEPOSIT, DIALOG_STYLE_INPUT, "Medkit Storage", str, "Simpan", "Kembali");
	// 			return 1;
	// 		}
	// 		if(amount < 1 || amount > pData[playerid][pMedkit])
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Error: {ff0000}Medkit anda tidak mencukupi!{ffffff}.\n\nMedkit yang anda bawa: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Medkit yang ingin Anda simpan ke dalam penyimpanan:", pData[playerid][pMedkit]);
	// 			ShowPlayerDialog(playerid, HOUSE_MEDKIT_DEPOSIT, DIALOG_STYLE_INPUT, "Medkit Storage", str, "Simpan", "Kembali");
	// 			return 1;
	// 		}
	// 		if(GetHouseStorage(houseid, LIMIT_MEDKIT) < hData[houseid][hMedkit] + amount)
	// 		{
	// 			new str[200];
	// 			format(str, sizeof(str), "Error: Storage tidak bisa menampung lebih dari %d Medkit!.\n\nMedkit yang anda bawa: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Medkit yang ingin Anda simpan ke dalam penyimpanan:", GetHouseStorage(houseid, LIMIT_MEDKIT), pData[playerid][pMedkit]);
	// 			ShowPlayerDialog(playerid, HOUSE_MEDKIT_DEPOSIT, DIALOG_STYLE_INPUT, "Medkit Storage", str, "Simpan", "Kembali");
	// 			return 1;
	// 		}

	// 		hData[houseid][hMedkit] += amount;
	// 		pData[playerid][pMedkit] -= amount;

	// 		House_Save(houseid);
	// 		House_OpenLemari(playerid, houseid);

	// 		SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah menyimpan %d medkit ke penyimpanan rumah.", ReturnName(playerid), amount);
	// 	}
	// 	else ShowPlayerDialog(playerid, HOUSE_MEDKIT, DIALOG_STYLE_LIST, "Medkit Storage", "Ambil Medkit dari penyimpanan\nSimpan Medkit ke penyimpanan", "Pilih", "Kembali");
	// 	return 1;
	// }
	// //=======================================================[ BANDAGE HOME STORAGE]===============================================//
	// if(dialogid == HOUSE_BANDAGE)
	// {
	// 	new houseid = pData[playerid][pInHouse];
	// 	if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");
	// 	if(response)
	// 	{
	// 		switch (listitem)
	// 		{
	// 			case 0:
	// 			{
	// 				new str[128];
	// 				format(str, sizeof(str), "Bandage yang tersedia: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Bandage yang ingin Anda ambil dari penyimpanan:", hData[houseid][hBandage]);
	// 				ShowPlayerDialog(playerid, HOUSE_BANDAGE_WITHDRAW, DIALOG_STYLE_INPUT, "Bandage Storage", str, "Ambil", "Kembali");
	// 			}
	// 			case 1:
	// 			{
	// 				new str[128];
	// 				format(str, sizeof(str), "Bandage yang anda bawa: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Bandage yang ingin Anda simpan ke dalam penyimpanan rumah:", pData[playerid][pBandage]);
	// 				ShowPlayerDialog(playerid, HOUSE_BANDAGE_DEPOSIT, DIALOG_STYLE_INPUT, "Bandage Storage", str, "Simpan", "Kembali");
	// 			}
	// 		}
	// 	}
	// 	else
	// 	{
	// 		new string[200];
	// 		format(string, sizeof(string), "Medicine\t({3BBD44}%d{ffffff}/%d)\nMedkit\t({3BBD44}%d{ffffff}/%d)\nBandage\t({3BBD44}%d{ffffff}/%d)", hData[houseid][hMedicine], GetHouseStorage(houseid, LIMIT_MEDICINE), hData[houseid][hMedkit], GetHouseStorage(houseid, LIMIT_MEDKIT), hData[houseid][hBandage], GetHouseStorage(houseid, LIMIT_BANDAGE));
	// 		ShowPlayerDialog(playerid, HOUSE_DRUGS, DIALOG_STYLE_TABLIST, "Drugs Storage", string, "Pilih", "Kembali");
	// 	}
	// 	return 1;
	// }
	// if(dialogid == HOUSE_BANDAGE_WITHDRAW)
	// {
	// 	new houseid = pData[playerid][pInHouse];
	// 	if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");

	// 	if(response)
	// 	{
	// 		new amount = strval(inputtext);

	// 		if(isnull(inputtext))
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Bandage yang tersedia: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Bandage yang ingin Anda ambil dari penyimpanan:", hData[houseid][hBandage]);
	// 			ShowPlayerDialog(playerid, HOUSE_BANDAGE_WITHDRAW, DIALOG_STYLE_INPUT, "Bandage Storage", str, "Ambil", "Kembali");
	// 			return 1;
	// 		}
	// 		if(amount < 1 || amount > hData[houseid][hBandage])
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Error: {ff0000}Bandage tidak mencukupi!{ffffff}.\n\nBandage yang tersedia: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Bandage yang ingin Anda ambil dari penyimpanan:", hData[houseid][hBandage]);
	// 			ShowPlayerDialog(playerid, HOUSE_BANDAGE_WITHDRAW, DIALOG_STYLE_INPUT, "Bandage Storage", str, "Ambil", "Kembali");
	// 			return 1;
	// 		}
	// 		hData[houseid][hBandage] -= amount;
	// 		pData[playerid][pBandage] += amount;

	// 		House_Save(houseid);
	// 		House_OpenLemari(playerid, houseid);

	// 		SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah mengambil %d bandage dari penyimpanan rumah.", ReturnName(playerid), amount);
	// 	}
	// 	else ShowPlayerDialog(playerid, HOUSE_BANDAGE, DIALOG_STYLE_LIST, "Bandage Storage", "Ambil Bandage dari penyimpanan\nSimpan Bandage ke penyimpanan", "Pilih", "Kembali");
	// 	return 1;
	// }
	// if(dialogid == HOUSE_BANDAGE_DEPOSIT)
	// {
	// 	new houseid = pData[playerid][pInHouse];
	// 	if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");
	// 	if(response)
	// 	{
	// 		new amount = strval(inputtext);

	// 		if(isnull(inputtext))
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Bandage yang anda bawa: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Bandage yang ingin Anda simpan ke dalam penyimpanan:", pData[playerid][pBandage]);
	// 			ShowPlayerDialog(playerid, HOUSE_BANDAGE_DEPOSIT, DIALOG_STYLE_INPUT, "Bandage Storage", str, "Simpan", "Kembali");
	// 			return 1;
	// 		}
	// 		if(amount < 1 || amount > pData[playerid][pBandage])
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Error: {ff0000}Bandage anda tidak mencukupi!{ffffff}.\n\nBandage yang anda bawa: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Bandage yang ingin Anda simpan ke dalam penyimpanan:", pData[playerid][pBandage]);
	// 			ShowPlayerDialog(playerid, HOUSE_BANDAGE_DEPOSIT, DIALOG_STYLE_INPUT, "Bandage Storage", str, "Simpan", "Kembali");
	// 			return 1;
	// 		}
	// 		if(GetHouseStorage(houseid, LIMIT_BANDAGE) < hData[houseid][hBandage] + amount)
	// 		{
	// 			new str[200];
	// 			format(str, sizeof(str), "Error: Storage tidak bisa menampung lebih dari %d Bandage!.\n\nBandage yang anda bawa: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Bandage yang ingin Anda simpan ke dalam penyimpanan:", GetHouseStorage(houseid, LIMIT_BANDAGE), pData[playerid][pBandage]);
	// 			ShowPlayerDialog(playerid, HOUSE_BANDAGE_DEPOSIT, DIALOG_STYLE_INPUT, "Bandage Storage", str, "Simpan", "Kembali");
	// 			return 1;
	// 		}

	// 		hData[houseid][hBandage] += amount;
	// 		pData[playerid][pBandage] -= amount;

	// 		House_Save(houseid);
	// 		House_OpenLemari(playerid, houseid);

	// 		SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah menyimpan %d bandage ke penyimpanan rumah.", ReturnName(playerid), amount);
	// 	}
	// 	else ShowPlayerDialog(playerid, HOUSE_BANDAGE, DIALOG_STYLE_LIST, "Bandage Storage", "Ambil Bandage dari penyimpanan\nSimpan Bandage ke penyimpanan", "Pilih", "Kembali");
	// 	return 1;
	// }
	//=====================================================[ OTHER HOME STORAGE ]=================================================//
	if(dialogid == HOUSE_OTHER)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, houseid)) return ErrorMsg(playerid, "Ini bukan rumah anda!.");
		if(response)
		{
			switch (listitem)
			{
				// case 0:
				// {
				// 	ShowPlayerDialog(playerid, HOUSE_SEED, DIALOG_STYLE_LIST, "Seed Storage", "Ambil Seed dari penyimpanan\nSimpan Seed ke penyimpanan", "Pilih", "Kembali");
				// }
				case 0:
				{
					ShowPlayerDialog(playerid, HOUSE_MATERIAL, DIALOG_STYLE_LIST, "Material Storage", "Ambil Material dari penyimpanan\nSimpan Material dari penyimpanan", "Pilih", "Kembali");
				}
				case 1:
				{
					ShowPlayerDialog(playerid, HOUSE_COMPONENT, DIALOG_STYLE_LIST, "Component Storage", "Ambil Component dari penyimpanan\nSimpan Component dari penyimpanan", "Pilih", "Kembali");
				}
				case 2:
				{
					ShowPlayerDialog(playerid, HOUSE_MARIJUANA, DIALOG_STYLE_LIST, "Marijuana Storage", "Ambil Marijuana dari penyimpanan\nSimpan Marijuana dari penyimpanan", "Pilih", "Kembali");
				}
			}
		}
		else House_OpenLemari(playerid, houseid);
		return 1;
	}
	//=======================================================[ SEED HOME STORAGE]===============================================//
	// if(dialogid == HOUSE_SEED)
	// {
	// 	new houseid = pData[playerid][pInHouse];
	// 	if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");
	// 	if(response)
	// 	{
	// 		switch (listitem)
	// 		{
	// 			case 0:
	// 			{
	// 				new str[128];
	// 				format(str, sizeof(str), "Seed yang tersedia: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Seed yang ingin Anda ambil dari penyimpanan:", hData[houseid][hSeed]);
	// 				ShowPlayerDialog(playerid, HOUSE_SEED_WITHDRAW, DIALOG_STYLE_INPUT, "Seed Storage", str, "Ambil", "Kembali");
	// 			}
	// 			case 1:
	// 			{
	// 				new str[128];
	// 				format(str, sizeof(str), "Seed yang anda bawa: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Seed yang ingin Anda simpan ke dalam penyimpanan rumah:", pData[playerid][pSeed]);
	// 				ShowPlayerDialog(playerid, HOUSE_SEED_DEPOSIT, DIALOG_STYLE_INPUT, "Seed Storage", str, "Simpan", "Kembali");
	// 			}
	// 		}
	// 	}
	// 	else
	// 	{
	// 		new string[200];
	// 		format(string, sizeof(string), "Material\t({3BBD44}%d{ffffff}/%d)\nComponent\t({3BBD44}%d{ffffff}/%d)\n{FF0000}Marijuana\t(%d{ffffff}/%d)", hData[houseid][hMaterial], GetHouseStorage(houseid, LIMIT_MATERIAL),  hData[houseid][hComponent], GetHouseStorage(houseid, LIMIT_COMPONENT), hData[houseid][hMarijuana], GetHouseStorage(houseid, LIMIT_MARIJUANA));
	// 		ShowPlayerDialog(playerid, HOUSE_OTHER, DIALOG_STYLE_TABLIST, "Other Storage", string, "Pilih", "Kembali");
	// 	}
	// 	return 1;
	// }
	// if(dialogid == HOUSE_SEED_WITHDRAW)
	// {
	// 	new houseid = pData[playerid][pInHouse];
	// 	if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");

	// 	if(response)
	// 	{
	// 		new amount = strval(inputtext);

	// 		if(isnull(inputtext))
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Seed yang tersedia: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Seed yang ingin Anda ambil dari penyimpanan:", hData[houseid][hSeed]);
	// 			ShowPlayerDialog(playerid, HOUSE_SEED_WITHDRAW, DIALOG_STYLE_INPUT, "Seed Storage", str, "Ambil", "Kembali");
	// 			return 1;
	// 		}
	// 		if(amount < 1 || amount > hData[houseid][hSeed])
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Error: {ff0000}Seed tidak mencukupi!{ffffff}.\n\nSeed yang tersedia: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Seed yang ingin Anda ambil dari penyimpanan:", hData[houseid][hSeed]);
	// 			ShowPlayerDialog(playerid, HOUSE_SEED_WITHDRAW, DIALOG_STYLE_INPUT, "Seed Storage", str, "Ambil", "Kembali");
	// 			return 1;
	// 		}
	// 		hData[houseid][hSeed] -= amount;
	// 		pData[playerid][pSeed] += amount;

	// 		House_Save(houseid);
	// 		House_OpenLemari(playerid, houseid);

	// 		SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah mengambil %d seed dari penyimpanan rumah.", ReturnName(playerid), amount);
	// 	}
	// 	else ShowPlayerDialog(playerid, HOUSE_SEED, DIALOG_STYLE_LIST, "Seed Storage", "Ambil Seed dari penyimpanan\nSimpan Seed ke penyimpanan", "Pilih", "Kembali");
	// 	return 1;
	// }
	// if(dialogid == HOUSE_SEED_DEPOSIT)
	// {
	// 	new houseid = pData[playerid][pInHouse];
	// 	if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");
	// 	if(response)
	// 	{
	// 		new amount = strval(inputtext);

	// 		if(isnull(inputtext))
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Seed yang anda bawa: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Seed yang ingin Anda simpan ke dalam penyimpanan:", pData[playerid][pSeed]);
	// 			ShowPlayerDialog(playerid, HOUSE_SEED_DEPOSIT, DIALOG_STYLE_INPUT, "Seed Storage", str, "Simpan", "Kembali");
	// 			return 1;
	// 		}
	// 		if(amount < 1 || amount > pData[playerid][pSeed])
	// 		{
	// 			new str[128];
	// 			format(str, sizeof(str), "Error: {ff0000}Seed anda tidak mencukupi!{ffffff}.\n\nSeed yang anda bawa: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Seed yang ingin Anda simpan ke dalam penyimpanan:", pData[playerid][pSeed]);
	// 			ShowPlayerDialog(playerid, HOUSE_SEED_DEPOSIT, DIALOG_STYLE_INPUT, "Seed Storage", str, "Simpan", "Kembali");
	// 			return 1;
	// 		}
	// 		if(GetHouseStorage(houseid, LIMIT_SEED) < hData[houseid][hSeed] + amount)
	// 		{
	// 			new str[200];
	// 			format(str, sizeof(str), "Error: Storage tidak bisa menampung lebih dari %d Seed!.\n\nSeed yang anda bawa: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Seed yang ingin Anda simpan ke dalam penyimpanan:", GetHouseStorage(houseid, LIMIT_SEED), pData[playerid][pSeed]);
	// 			ShowPlayerDialog(playerid, HOUSE_SEED_DEPOSIT, DIALOG_STYLE_INPUT, "Seed Storage", str, "Simpan", "Kembali");
	// 			return 1;
	// 		}

	// 		hData[houseid][hSeed] += amount;
	// 		pData[playerid][pSeed] -= amount;

	// 		House_Save(houseid);
	// 		House_OpenLemari(playerid, houseid);

	// 		SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah menyimpan %d seed ke penyimpanan rumah.", ReturnName(playerid), amount);
	// 	}
	// 	else ShowPlayerDialog(playerid, HOUSE_SEED, DIALOG_STYLE_LIST, "Seed Storage", "Ambil Seed dari penyimpanan\nSimpan Seed ke penyimpanan", "Pilih", "Kembali");
	// 	return 1;
	// }
	//=======================================================[ MATERIAL HOME STORAGE]===============================================//
	if(dialogid == HOUSE_MATERIAL)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");
		if(response)
		{
			switch (listitem)
			{
				case 0:
				{
					new str[128];
					format(str, sizeof(str), "Material yang tersedia: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Material yang ingin Anda ambil dari penyimpanan:", hData[houseid][hMaterial]);
					ShowPlayerDialog(playerid, HOUSE_MATERIAL_WITHDRAW, DIALOG_STYLE_INPUT, "Material Storage", str, "Ambil", "Kembali");
				}
				case 1:
				{
					new str[128];
					format(str, sizeof(str), "Silakan masukkan berapa banyak Material yang ingin Anda simpan ke dalam penyimpanan rumah");
					ShowPlayerDialog(playerid, HOUSE_MATERIAL_DEPOSIT, DIALOG_STYLE_INPUT, "Material Storage", str, "Simpan", "Kembali");
				}
			}
		}
		else
		{
			new string[200];
			format(string, sizeof(string), "Material\t({3BBD44}%d{ffffff}/%d)\nComponent\t({3BBD44}%d{ffffff}/%d)\n{FF0000}Marijuana\t(%d{ffffff}/%d)", hData[houseid][hMaterial], GetHouseStorage(houseid, LIMIT_MATERIAL),  hData[houseid][hComponent], GetHouseStorage(houseid, LIMIT_COMPONENT), hData[houseid][hMarijuana], GetHouseStorage(houseid, LIMIT_MARIJUANA));
			ShowPlayerDialog(playerid, HOUSE_OTHER, DIALOG_STYLE_TABLIST, "Other Storage", string, "Pilih", "Kembali");
		}
		return 1;
	}
	if(dialogid == HOUSE_MATERIAL_WITHDRAW)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");

		if(response)
		{
			new amount = strval(inputtext);

			if(isnull(inputtext))
			{
				new str[128];
				format(str, sizeof(str), "Material yang tersedia: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Material yang ingin Anda ambil dari penyimpanan:", hData[houseid][hMaterial]);
				ShowPlayerDialog(playerid, HOUSE_MATERIAL_WITHDRAW, DIALOG_STYLE_INPUT, "Material Storage", str, "Ambil", "Kembali");
				return 1;
			}
			if(amount < 1 || amount > hData[houseid][hMaterial])
			{
				new str[128];
				format(str, sizeof(str), "Error: {ff0000}Material tidak mencukupi!{ffffff}.\n\nMaterial yang tersedia: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Material yang ingin Anda ambil dari penyimpanan:", hData[houseid][hMaterial]);
				ShowPlayerDialog(playerid, HOUSE_MATERIAL_WITHDRAW, DIALOG_STYLE_INPUT, "Material Storage", str, "Ambil", "Kembali");
				return 1;
			}
			hData[houseid][hMaterial] -= amount;
			Inventory_Add(playerid, "Material", 1158, amount);

			House_Save(houseid);
			House_OpenLemari(playerid, houseid);

			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah mengambil %d material dari penyimpanan rumah.", ReturnName(playerid), amount);
		}
		else ShowPlayerDialog(playerid, HOUSE_MATERIAL, DIALOG_STYLE_LIST, "Material Storage", "Ambil Material dari penyimpanan\nSimpan Material ke penyimpanan", "Pilih", "Kembali");
		return 1;
	}
	if(dialogid == HOUSE_MATERIAL_DEPOSIT)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");
		if(response)
		{
			new amount = strval(inputtext);

			if(isnull(inputtext))
			{
				new str[128];
				format(str, sizeof(str), "Silakan masukkan berapa banyak Material yang ingin Anda simpan ke dalam penyimpanan:");
				ShowPlayerDialog(playerid, HOUSE_MATERIAL_DEPOSIT, DIALOG_STYLE_INPUT, "Material Storage", str, "Simpan", "Kembali");
				return 1;
			}
			if(Inventory_Count(playerid, "Material") < amount)
			{
				new str[128];
				format(str, sizeof(str), "Error: Material yang anda bawa: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Material yang ingin Anda simpan ke dalam penyimpanan");
				ShowPlayerDialog(playerid, HOUSE_MATERIAL_DEPOSIT, DIALOG_STYLE_INPUT, "Material Storage", str, "Simpan", "Kembali");
				return 1;
			}
			if(GetHouseStorage(houseid, LIMIT_MATERIAL) < hData[houseid][hMaterial] + amount)
			{
				new str[200];
				format(str, sizeof(str), "Error: Storage tidak bisa menampung lebih dari %d Material!.\n\nSilakan masukkan berapa banyak Material yang ingin Anda simpan ke dalam penyimpanan:", GetHouseStorage(houseid, LIMIT_MATERIAL));
				ShowPlayerDialog(playerid, HOUSE_MATERIAL_DEPOSIT, DIALOG_STYLE_INPUT, "Material Storage", str, "Simpan", "Kembali");
				return 1;
			}

			hData[houseid][hMaterial] += amount;
			Inventory_Remove(playerid, "Material", amount);

			House_Save(houseid);
			House_OpenLemari(playerid, houseid);

			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah menyimpan %d material ke penyimpanan rumah.", ReturnName(playerid), amount);
		}
		else ShowPlayerDialog(playerid, HOUSE_MATERIAL, DIALOG_STYLE_LIST, "Material Storage", "Ambil Material dari penyimpanan\nSimpan Material ke penyimpanan", "Pilih", "Kembali");
		return 1;
	}
	//=======================================================[ COMPONENT HOME STORAGE]===============================================//
	if(dialogid == HOUSE_COMPONENT)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");
		if(response)
		{
			switch (listitem)
			{
				case 0:
				{
					new str[128];
					format(str, sizeof(str), "Component yang tersedia: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Component yang ingin Anda ambil dari penyimpanan:", hData[houseid][hComponent]);
					ShowPlayerDialog(playerid, HOUSE_COMPONENT_WITHDRAW, DIALOG_STYLE_INPUT, "Component Storage", str, "Ambil", "Kembali");
				}
				case 1:
				{
					new str[128];
					format(str, sizeof(str), "Silakan masukkan berapa banyak Component yang ingin Anda simpan ke dalam penyimpanan rumah");
					ShowPlayerDialog(playerid, HOUSE_COMPONENT_DEPOSIT, DIALOG_STYLE_INPUT, "Component Storage", str, "Simpan", "Kembali");
				}
			}
		}
		else
		{
			new string[200];
			format(string, sizeof(string), "Material\t({3BBD44}%d{ffffff}/%d)\nComponent\t({3BBD44}%d{ffffff}/%d)\n{FF0000}Marijuana\t(%d{ffffff}/%d)", hData[houseid][hMaterial], GetHouseStorage(houseid, LIMIT_MATERIAL),  hData[houseid][hComponent], GetHouseStorage(houseid, LIMIT_COMPONENT), hData[houseid][hMarijuana], GetHouseStorage(houseid, LIMIT_MARIJUANA));
			ShowPlayerDialog(playerid, HOUSE_OTHER, DIALOG_STYLE_TABLIST, "Other Storage", string, "Pilih", "Kembali");
		}
		return 1;
	}
	if(dialogid == HOUSE_COMPONENT_WITHDRAW)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");

		if(response)
		{
			new amount = strval(inputtext);

			if(isnull(inputtext))
			{
				new str[128];
				format(str, sizeof(str), "Component yang tersedia: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Component yang ingin Anda ambil dari penyimpanan:", hData[houseid][hComponent]);
				ShowPlayerDialog(playerid, HOUSE_COMPONENT_WITHDRAW, DIALOG_STYLE_INPUT, "Component Storage", str, "Ambil", "Kembali");
				return 1;
			}
			if(amount < 1 || amount > hData[houseid][hComponent])
			{
				new str[128];
				format(str, sizeof(str), "Error: {ff0000}Component tidak mencukupi!{ffffff}.\n\nComponent yang tersedia: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Component yang ingin Anda ambil dari penyimpanan:", hData[houseid][hComponent]);
				ShowPlayerDialog(playerid, HOUSE_COMPONENT_WITHDRAW, DIALOG_STYLE_INPUT, "Component Storage", str, "Ambil", "Kembali");
				return 1;
			}
			hData[houseid][hComponent] -= amount;
			Inventory_Add(playerid, "Component", 3096, amount);

			House_Save(houseid);
			House_OpenLemari(playerid, houseid);

			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah mengambil %d component dari penyimpanan rumah.", ReturnName(playerid), amount);
		}
		else ShowPlayerDialog(playerid, HOUSE_COMPONENT, DIALOG_STYLE_LIST, "Component Storage", "Ambil Component dari penyimpanan\nSimpan Component ke penyimpanan", "Pilih", "Kembali");
		return 1;
	}
	if(dialogid == HOUSE_COMPONENT_DEPOSIT)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");
		if(response)
		{
			new amount = strval(inputtext);

			if(isnull(inputtext))
			{
				new str[128];
				format(str, sizeof(str), "Silakan masukkan berapa banyak Component yang ingin Anda simpan ke dalam penyimpanan:");
				ShowPlayerDialog(playerid, HOUSE_COMPONENT_DEPOSIT, DIALOG_STYLE_INPUT, "Component Storage", str, "Simpan", "Kembali");
				return 1;
			}

			if(Inventory_Count(playerid, "Component") < amount)
			{
				new str[128];
				format(str, sizeof(str), "Error: Silakan masukkan berapa banyak Component yang ingin Anda simpan ke dalam penyimpanan");
				ShowPlayerDialog(playerid, HOUSE_COMPONENT_DEPOSIT, DIALOG_STYLE_INPUT, "Component Storage", str, "Simpan", "Kembali");
				return 1;
			}
			if(GetHouseStorage(houseid, LIMIT_COMPONENT) < hData[houseid][hComponent] + amount)
			{
				new str[200];
				format(str, sizeof(str), "Error: Storage tidak bisa menampung lebih dari %d Component!.\n\nSilakan masukkan berapa banyak Component yang ingin Anda simpan ke dalam penyimpanan:", GetHouseStorage(houseid, LIMIT_COMPONENT));
				ShowPlayerDialog(playerid, HOUSE_COMPONENT_DEPOSIT, DIALOG_STYLE_INPUT, "Component Storage", str, "Simpan", "Kembali");
				return 1;
			}

			hData[houseid][hComponent] += amount;
			Inventory_Remove(playerid, "Component", amount);

			House_Save(houseid);
			House_OpenLemari(playerid, houseid);

			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah menyimpan %d component ke penyimpanan rumah.", ReturnName(playerid), amount);
		}
		else ShowPlayerDialog(playerid, HOUSE_COMPONENT, DIALOG_STYLE_LIST, "Component Storage", "Ambil Component dari penyimpanan\nSimpan Component ke penyimpanan", "Pilih", "Kembali");
		return 1;
	}
	//=======================================================[ MARIJUANA HOME STORAGE]===============================================//
	if(dialogid == HOUSE_MARIJUANA)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");
		if(response)
		{
			switch (listitem)
			{
				case 0:
				{
					new str[128];
					format(str, sizeof(str), "Marijuana yang tersedia: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Marijuana yang ingin Anda ambil dari penyimpanan:", hData[houseid][hMarijuana]);
					ShowPlayerDialog(playerid, HOUSE_MARIJUANA_WITHDRAW, DIALOG_STYLE_INPUT, "Marijuana Storage", str, "Ambil", "Kembali");
				}
				case 1:
				{
					new str[128];
					format(str, sizeof(str), "Silakan masukkan berapa banyak Marijuana yang ingin Anda simpan ke dalam penyimpanan rumah");
					ShowPlayerDialog(playerid, HOUSE_MARIJUANA_DEPOSIT, DIALOG_STYLE_INPUT, "Marijuana Storage", str, "Simpan", "Kembali");
				}
			}
		}
		else
		{
			new string[200];
			format(string, sizeof(string), "Material\t({3BBD44}%d{ffffff}/%d)\nComponent\t({3BBD44}%d{ffffff}/%d)\n{FF0000}Marijuana\t(%d{ffffff}/%d)", hData[houseid][hMaterial], GetHouseStorage(houseid, LIMIT_MATERIAL),  hData[houseid][hComponent], GetHouseStorage(houseid, LIMIT_COMPONENT), hData[houseid][hMarijuana], GetHouseStorage(houseid, LIMIT_MARIJUANA));
			ShowPlayerDialog(playerid, HOUSE_OTHER, DIALOG_STYLE_TABLIST, "Other Storage", string, "Pilih", "Kembali");
		}
		return 1;
	}
	if(dialogid == HOUSE_MARIJUANA_WITHDRAW)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");

		if(response)
		{
			new amount = strval(inputtext);

			if(isnull(inputtext))
			{
				new str[128];
				format(str, sizeof(str), "Marijuana yang tersedia: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Marijuana yang ingin Anda ambil dari penyimpanan:", hData[houseid][hMarijuana]);
				ShowPlayerDialog(playerid, HOUSE_MARIJUANA_WITHDRAW, DIALOG_STYLE_INPUT, "Marijuana Storage", str, "Ambil", "Kembali");
				return 1;
			}
			if(amount < 1 || amount > hData[houseid][hMarijuana])
			{
				new str[128];
				format(str, sizeof(str), "Error: {ff0000}Marijuana tidak mencukupi!{ffffff}.\n\nMarijuana yang tersedia: {3BBD44}%d{ffffff}\n\nSilakan masukkan berapa banyak Marijuana yang ingin Anda ambil dari penyimpanan:", hData[houseid][hMarijuana]);
				ShowPlayerDialog(playerid, HOUSE_MARIJUANA_WITHDRAW, DIALOG_STYLE_INPUT, "Marijuana Storage", str, "Ambil", "Kembali");
				return 1;
			}
			hData[houseid][hMarijuana] -= amount;
			Inventory_Add(playerid, "Marijuana", 1578, amount);

			House_Save(houseid);
			House_OpenLemari(playerid, houseid);

			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah mengambil %d marijuana dari penyimpanan rumah.", ReturnName(playerid), amount);
		}
		else ShowPlayerDialog(playerid, HOUSE_MARIJUANA, DIALOG_STYLE_LIST, "Marijuana Storage", "Ambil Marijuana dari penyimpanan\nSimpan Marijuana ke penyimpanan", "Pilih", "Kembali");
		return 1;
	}
	if(dialogid == HOUSE_MARIJUANA_DEPOSIT)
	{
		new houseid = pData[playerid][pInHouse];
		if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse])) return ErrorMsg(playerid, "Ini bukan rumah anda!.");
		if(response)
		{
			new amount = strval(inputtext);

			if(isnull(inputtext))
			{
				new str[128];
				format(str, sizeof(str), "Silakan masukkan berapa banyak Marijuana yang ingin Anda simpan ke dalam penyimpanan:");
				ShowPlayerDialog(playerid, HOUSE_MARIJUANA_DEPOSIT, DIALOG_STYLE_INPUT, "Marijuana Storage", str, "Simpan", "Kembali");
				return 1;
			}
			if(Inventory_Count(playerid, "Marijuana") < amount)
			{
				new str[128];
				format(str, sizeof(str), "Error: {ff0000}Marijuana anda tidak mencukupi!{ffffff}.\n\nMarijuana yang anda bawa tidak cukup{ffffff}\n\nSilakan masukkan berapa banyak Marijuana yang ingin Anda simpan ke dalam penyimpanan:");
				ShowPlayerDialog(playerid, HOUSE_MARIJUANA_DEPOSIT, DIALOG_STYLE_INPUT, "Marijuana Storage", str, "Simpan", "Kembali");
				return 1;
			}
			if(GetHouseStorage(houseid, LIMIT_MARIJUANA) < hData[houseid][hMarijuana] + amount)
			{
				new str[200];
				format(str, sizeof(str), "Error: Storage tidak bisa menampung lebih dari %d Marijuana!.\n\nMarijuana yang anda bawa tidak cukup{ffffff}\n\nSilakan masukkan berapa banyak Marijuana yang ingin Anda simpan ke dalam penyimpanan:", GetHouseStorage(houseid, LIMIT_MARIJUANA));
				ShowPlayerDialog(playerid, HOUSE_MARIJUANA_DEPOSIT, DIALOG_STYLE_INPUT, "Marijuana Storage", str, "Simpan", "Kembali");
				return 1;
			}

			hData[houseid][hMarijuana] += amount;
			Inventory_Remove(playerid, "Marijuana", amount);

			House_Save(houseid);
			House_OpenLemari(playerid, houseid);

			SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah menyimpan %d marijuana ke penyimpanan rumah.", ReturnName(playerid), amount);
		}
		else ShowPlayerDialog(playerid, HOUSE_MARIJUANA, DIALOG_STYLE_LIST, "Marijuana Storage", "Ambil Marijuana dari penyimpanan\nSimpan Marijuana ke penyimpanan", "Pilih", "Kembali");
		return 1;
	}
	if(dialogid == DIALOG_HOUSELIST)
	{
	    if(response)
	    {
	        SetPVarInt(playerid, "ClickedHouse", ReturnPlayerHousesID(playerid, (listitem + 1)));
	        new hid = GetPVarInt(playerid, "ClickedHouse");
	        if(hData[hid][hType] == 1)
	        {
	            SetPlayerPositionEx(playerid, hData[playerid][hExtposX], hData[playerid][hExtposY], hData[playerid][hExtposZ] +0.2);
	            Info(playerid, "You Lay Your Eggs In A Private Home");

	            SetPlayerVirtualWorld(playerid, 0);
	            pData[playerid][pInHouse] = hid;
	            SetPlayerInterior(playerid, hData[hid][hInt]);
	            SetPlayerWeather(playerid, 0);
	        }
	        else if(hData[hid][hType] == 2)
	        {
	            SetPlayerPositionEx(playerid, hData[playerid][hExtposX], hData[playerid][hExtposY], hData[playerid][hExtposZ] +0.2);

	            Info(playerid, "You Lay Your Eggs In A Private Home");

	            SetPlayerVirtualWorld(playerid, 0);
	            pData[playerid][pInHouse] = hid;
	            SetPlayerInterior(playerid, hData[hid][hInt]);
	            SetPlayerWeather(playerid, 0);
	        }
	        else if(hData[hid][hType] == 3)
	        {
	            SetPlayerPositionEx(playerid, hData[playerid][hExtposX], hData[playerid][hExtposY], hData[playerid][hExtposZ] +0.2);

	            Info(playerid, "You Lay Your Eggs In A Private Home");
	            SetPlayerVirtualWorld(playerid, 0);
	            pData[playerid][pInHouse] = hid;
	            SetPlayerInterior(playerid, hData[hid][hInt]);
	            SetPlayerWeather(playerid, 0);
	        }
	        else if(hData[hid][hType] == 4)
	        {
	            SetPlayerPositionEx(playerid, hData[playerid][hExtposX], hData[playerid][hExtposY], hData[playerid][hExtposZ] +0.2);

	            Info(playerid, "You Lay Your Eggs In A Private Home");
	            SetPlayerVirtualWorld(playerid, hid);
	            pData[playerid][pInHouse] = 0;
	            SetPlayerInterior(playerid, hData[hid][hInt]);
	            SetPlayerWeather(playerid, 0);
	        }
	        else if(hData[hid][hType] == 5)
	        {
	            SetPlayerPositionEx(playerid, hData[playerid][hExtposX], hData[playerid][hExtposY], hData[playerid][hExtposZ] +0.2);

	            Info(playerid, "You Lay Your Eggs In A Private Home");
	            SetPlayerVirtualWorld(playerid, hid);
	            pData[playerid][pInHouse] = 0;
	            SetPlayerInterior(playerid, hData[hid][hInt]);
	            SetPlayerWeather(playerid, 0);
	        }
	        CancelSelectTextDraw(playerid);
			forex(i, 42) PlayerTextDrawHide(playerid, CroireSpawn[playerid][i]);
	    }
	}
	if(dialogid == DIALOG_HOUSEPHONE)
	{
		if(response)
		{
			switch(listitem)
			{
				case 0:
				{
					if(GetOwnedHouses(playerid) == -1) return ErrorMsg(playerid, "Kamu tidak memiliki rumah.");
					//if(!Player_OwnsBusiness(playerid, id)) return Error(playerid, "You don't own this business.");
					new hid, _tmpstring[128], count = GetOwnedHouses(playerid), CMDSString[1024];
					CMDSString = "";
					new lock[128];
					Loop(itt, (count + 1), 1)
					{
					    hid = ReturnPlayerHousesID(playerid, itt);
						if(hData[hid][hLocked] == 0)
						{
							lock = ""GREEN_E"Terbuka"WHITE_E"";
						}
						else if(hData[hid][hLocked] == 1)
						{
							lock = ""RED_E"Dikunci"WHITE_E"";
						}
						else
						{
							lock = ""RED_E"Sealed"WHITE_E"";
						}
						if(itt == count)
						{
						    format(_tmpstring, sizeof(_tmpstring), ""LB_E"%d.\t{FFFF2A}%s   (%s)\n", itt, hData[hid][hAddress], lock);
						}
						else format(_tmpstring, sizeof(_tmpstring), ""LB_E"%d.\t{FFFF2A}%s  (%s)\n", itt, hData[hid][hAddress], lock);
						strcat(CMDSString, _tmpstring);
					}
					ShowPlayerDialog(playerid, DIALOG_MY_HOUSES, DIALOG_STYLE_LIST, ""SERVER_NAME" - House", CMDSString, "Pilih", "Batal");
				}
				// case 1:
				// {
					// if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse]))
					// 	if(pData[playerid][pFaction] != 1)
					// 		return ErrorMsg(playerid, "Kamu bukan pemilik rumah.");
					// House_OpenStorage(playerid, pData[playerid][pInHouse]);
				// }
				case 1:
				{
					foreach(new hid : Houses)
					{
						if(IsPlayerInRangeOfPoint(playerid, 2.5, hData[hid][hExtposX], hData[hid][hExtposY], hData[hid][hExtposZ]))
						{
							new locked;
							if(hData[hid][hLocked] >= 2)
				        		return Error(playerid, "Rumah ini sedang disegel pemerintah");
							if(!Player_OwnsHouse(playerid, hid)) return Error(playerid, "You don't own this house.");
							if(!hData[hid][hLocked])
							{
								hData[hid][hLocked] = 1;

								new query[128];
								mysql_format(g_SQL, query, sizeof(query), "UPDATE houses SET locked='%d' WHERE ID='%d'", locked, hid);
								mysql_tquery(g_SQL, query);

								House_Refresh(hid);

								ShowDiplay(playerid, "House Locked", sprintf("You have ~r~locked~w~ your house!", 4));
								PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
							}
							else
							{
								hData[hid][hLocked] = 0;

								new query[128];
								mysql_format(g_SQL, query, sizeof(query), "UPDATE houses SET locked='%d' WHERE ID='%d'", locked, hid);
								mysql_tquery(g_SQL, query);

								House_Refresh(hid);

								ShowDiplay(playerid, "House UnLocked", sprintf("You have ~g~unlocked~w~ your house!", 4));
								PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
							}
						}
					}
				}
			}
		}
		return 1;
	}

	//ws
	if(dialogid == DIALOG_MY_WS)
	{
		if(!response) return true;
		new id = ReturnPlayerWorkshopID(playerid, (listitem + 1));
		SetPlayerRaceCheckpoint(playerid,1, wsData[id][wX], wsData[id][wY], wsData[id][wZ], 0.0, 0.0, 0.0, 3.5);
		SuccesMsg(playerid, "Ikuti checkpoint untuk menemukan workshop anda!");
		return 1;
	}
	if(dialogid == WS_MENU)
	{
		if(response)
		{
			new id = pData[playerid][pInWs];
			switch(listitem)
			{
				case 0:
				{
					if(!IsWorkshopOwner(playerid, id))
						return Error(playerid, "Only Workshop Owner who can use this");

					new str[256];
					format(str, sizeof str,"Current Workshop Name:\n%s\n\nInput new name to Change Workshop Name", wsData[id][wName]);
					ShowPlayerDialog(playerid, WS_SETNAME, DIALOG_STYLE_INPUT, "Change Workshop Name", str,"Change","Cancel");
				}
				case 1:
				{
					foreach(new Wsid : Workshop)
					{
						if(IsPlayerInRangeOfPoint(playerid, 3.5, wsData[Wsid][wX], wsData[Wsid][wY], wsData[Wsid][wZ]))
						{
							if(!IsWorkshopOwner(playerid, Wsid) && !IsWorkshopEmploye(playerid, Wsid)) return Error(playerid, "Kamu bukan pengurus Workshop ini.");
							if(!wsData[Wsid][wStatus])
							{
								wsData[Wsid][wStatus] = 1;
								Workshop_Save(Wsid);
								ShowWorkshopMenu(playerid, Wsid);

								InfoTD_MSG(playerid, 4000, "Workshop anda berhasil ~g~Dibuka!");
								PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
							}
							else
							{
								wsData[Wsid][wStatus] = 0;
								Workshop_Save(Wsid);
								ShowWorkshopMenu(playerid, Wsid);

								InfoTD_MSG(playerid, 4000,"Workshop anda berhasil ~r~Ditutup");
								PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
							}
							Workshop_Refresh(Wsid);
						}
					}
					return 1;
				}
				case 2:
				{
					new str[556];
					format(str, sizeof str,"Name\tRank\n(%s)\tOwner\n",wsData[id][wOwner]);
					for(new z = 0; z < MAX_WORKSHOP_EMPLOYEE; z++)
					{
						format(str, sizeof str,"%s(%s)\tEmploye\n", str, wsEmploy[id][z]);
					}
					ShowPlayerDialog(playerid, WS_SETEMPLOYE, DIALOG_STYLE_TABLIST_HEADERS, "Employe Menu", str, "Change","Cancel");
				}
				case 3:
				{
					ShowPlayerDialog(playerid, WS_COMPONENT, DIALOG_STYLE_LIST, "Workshop Component", "Withdraw\nDeposit", "Select","Cancel");
				}
				case 4:
				{
					ShowPlayerDialog(playerid, WS_MATERIAL, DIALOG_STYLE_LIST, "Workshop Material", "Withdraw\nDeposit", "Select","Cancel");
				}
				case 5:
				{
					ShowPlayerDialog(playerid, WS_MONEY, DIALOG_STYLE_LIST, "Workshop Money", "Withdraw\nDeposit", "Select","Cancel");
				}
			}
		}
	}
	if(dialogid == WS_SETNAME)
	{
		if(response)
		{
			new id = pData[playerid][pInWs];

			if(!IsWorkshopOwner(playerid, id))
				return Error(playerid, "Only Workshop Owner who can use this");

			if(strlen(inputtext) > 24)
				return Error(playerid, "Maximal 24 Character");

			if(strfind(inputtext, "'", true) != -1)
				return Error(playerid, "You can't put ' in Workshop Name");

			SendClientMessageEx(playerid, ARWIN, "WORKSHOP: {ffffff}You've successfully set Workshop Name from {ffff00}%s{ffffff} to {2c3e50}%s", wsData[id][wName], inputtext);
			format(wsData[id][wName], 24, inputtext);
			Workshop_Save(id);
			Workshop_Refresh(id);
		}
	}
	if(dialogid == WS_SETEMPLOYE)
	{
		if(response)
		{
			new id = pData[playerid][pInWs], str[256];

			if(!IsWorkshopOwner(playerid, id))
				return Error(playerid, "Only Workshop Owner who can use this");

			switch(listitem)
			{
				case 0:
				{
					pData[playerid][pMenuType] = 0;
					format(str, sizeof str, "Current Owner:\n%s\n\nInput Player ID/Name to Change Ownership", wsData[id][wOwner]);
				}
				case 1:
				{
					pData[playerid][pMenuType] = 1;
					format(str, sizeof str, "Current Employe:\n%s\n\nInput Player ID/Name to Change", wsEmploy[id][0]);
				}
				case 2:
				{
					pData[playerid][pMenuType] = 2;
					format(str, sizeof str, "Current Employe:\n%s\n\nInput Player ID/Name to Change", wsEmploy[id][1]);
				}
				case 3:
				{
					pData[playerid][pMenuType] = 3;
					format(str, sizeof str, "Current Employe:\n%s\n\nInput Player ID/Name to Change", wsEmploy[id][2]);
				}
			}
			ShowPlayerDialog(playerid, WS_SETEMPLOYEE, DIALOG_STYLE_INPUT, "Employe Menu", str, "Change", "Cancel");
		}
	}
	if(dialogid == WS_SETEMPLOYEE)
	{
		if(response)
		{
			new otherid, id = pData[playerid][pInWs], eid = pData[playerid][pMenuType];
			if(!strcmp(inputtext, "-", true))
			{
				SendClientMessageEx(playerid, ARWIN, "WORKSHOP: {ffffff}You've successfully removed %s from Workshop", wsEmploy[id][(eid - 1)]);
				format(wsEmploy[id][(eid - 1)], MAX_PLAYER_NAME, "-");
				Workshop_Save(id);
				return 1;
			}

			if(sscanf(inputtext,"u", otherid))
				return Error(playerid, "You must put Player ID/Name");

			if(!IsWorkshopOwner(playerid, id))
				return Error(playerid, "Only Workshop Owner who can use this");

			if(otherid == INVALID_PLAYER_ID || !NearPlayer(playerid, otherid, 5.0))
				return Error(playerid, "Player itu Disconnect or not near you.");

			if(otherid == playerid)
				return Error(playerid, "You can't set to yourself as owner.");

			if(eid == 0)
			{
				new str[128];
				pData[playerid][pTransferWS] = otherid;
				format(str, sizeof str,"Are you sure want to transfer ownership to %s?", ReturnName(otherid));
				ShowPlayerDialog(playerid, WS_SETOWNERCONFIRM, DIALOG_STYLE_MSGBOX, "Transfer Ownership", str,"Confirm","Cancel");
			}
			else if(eid > 0 && eid < 4)
			{
				format(wsEmploy[id][(eid - 1)], MAX_PLAYER_NAME, pData[otherid][pName]);
				SendClientMessageEx(playerid, ARWIN, "WORKSHOP: {ffffff}You've successfully add %s to Workshop", pData[otherid][pName]);
				SendClientMessageEx(otherid, ARWIN, "WORKSHOP: {ffffff}You've been hired in Workshop %s by %s", wsData[id][wName], pData[playerid][pName]);
				Workshop_Save(id);
			}
			Workshop_Save(id);
			Workshop_Refresh(id);
		}
	}
	if(dialogid == WS_SETOWNERCONFIRM)
	{
		if(!response)
			pData[playerid][pTransferWS] = INVALID_PLAYER_ID;

		new otherid = pData[playerid][pTransferWS], id = pData[playerid][pInWs];
		if(response)
		{
			if(otherid == INVALID_PLAYER_ID || !NearPlayer(playerid, otherid, 5.0))
				return Error(playerid, "Player itu Disconnect or not near you.");

			SendClientMessageEx(playerid, ARWIN, "WORKSHOP: {ffffff}You've successfully transfered %s Workshop to %s",wsData[id][wName], pData[otherid][pName]);
			SendClientMessageEx(otherid, ARWIN, "WORKSHOP: {ffffff}You've been transfered to owner in %s Workshop by %s", wsData[id][wName], pData[playerid][pName]);
			format(wsData[id][wOwner], MAX_PLAYER_NAME, pData[otherid][pName]);
			Workshop_Save(id);
			Workshop_Refresh(id);
		}
	}
	if(dialogid == WS_COMPONENT)
	{
		if(response)
		{
			new str[256], id = pData[playerid][pInWs];
			switch(listitem)
			{
				case 0:
				{
					pData[playerid][pMenuType] = 1;
					format(str, sizeof str,"Current Component: %d\n\nPlease Input amount to Withdraw", wsData[id][wComp]);
				}
				case 1:
				{
					pData[playerid][pMenuType] = 2;
					format(str, sizeof str,"Current Component: %d\n\nPlease Input amount to Deposit", wsData[id][wComp]);
				}
			}
			ShowPlayerDialog(playerid, WS_COMPONENT2, DIALOG_STYLE_INPUT, "Component Menu", str, "Input","Cancel");
		}
	}
	if(dialogid == WS_COMPONENT2)
	{
		if(response)
		{
			new amount = strval(inputtext), id = pData[playerid][pInWs];
			if(pData[playerid][pMenuType] == 1)
			{
				if(amount < 1)
					return Error(playerid, "Minimum amount is 1");

				if(wsData[id][wComp] < amount) return Error(playerid, "Not Enough Workshop Component");

				Inventory_Add(playerid, "Component", 3096, amount);
				wsData[id][wComp] -= amount;
				Workshop_Save(id);
				Info(playerid, "You've successfully withdraw %d Component from Workshop", amount);
			}
			else if(pData[playerid][pMenuType] == 2)
			{
				if(amount < 1)
					return Error(playerid, "Minimum amount is 1");

				if(Inventory_Count(playerid, "Component") < amount) return Error(playerid, "Not Enough Component");

				if((wsData[id][wComp] + amount) >= MAX_WORKSHOP_INT)
					return Error(playerid, "You've reached maximum of Component");

				Inventory_Remove(playerid, "Component", amount);
				wsData[id][wComp] += amount;
				Workshop_Save(id);
				Info(playerid, "You've successfully deposit %d Component to Workshop", amount);
			}
		}
	}
	if(dialogid == WS_MATERIAL)
	{
		if(response)
		{
			new str[256], id = pData[playerid][pInWs];
			switch(listitem)
			{
				case 0:
				{
					pData[playerid][pMenuType] = 1;
					format(str, sizeof str,"Current Material: %d\n\nPlease Input amount to Withdraw", wsData[id][wMat]);
				}
				case 1:
				{
					pData[playerid][pMenuType] = 2;
					format(str, sizeof str,"Current Material: %d\n\nPlease Input amount to Deposit", wsData[id][wMat]);
				}
			}
			ShowPlayerDialog(playerid, WS_MATERIAL2, DIALOG_STYLE_INPUT, "Material Menu", str, "Input","Cancel");
		}
	}
	if(dialogid == WS_MATERIAL2)
	{
		if(response)
		{
			new amount = strval(inputtext), id = pData[playerid][pInWs];
			if(pData[playerid][pMenuType] == 1)
			{
				if(amount < 1)
					return Error(playerid, "Minimum amount is 1");

				if(wsData[id][wMat] < amount) return Error(playerid, "Not Enough Workshop Material");

				Inventory_Add(playerid, "Material", 1158, amount);
				wsData[id][wMat] -= amount;
				Workshop_Save(id);
				Info(playerid, "You've successfully withdraw %d Material from Workshop", amount);
			}
			else if(pData[playerid][pMenuType] == 2)
			{
				if(amount < 1)
					return Error(playerid, "Minimum amount is 1");

				if(Inventory_Count(playerid, "Material") < amount) return Error(playerid, "Not Enough Material");

				if((wsData[id][wMat] + amount) >= MAX_WORKSHOP_INT)
					return Error(playerid, "You've reached maximum of Material");

				Inventory_Remove(playerid, "Material", amount);
				wsData[id][wMat] += amount;
				Workshop_Save(id);
				Info(playerid, "You've successfully deposit %d Material to Workshop", amount);
			}
		}
	}
	if(dialogid == WS_MONEY)
	{
		if(response)
		{
			new str[264], id = pData[playerid][pInWs];
			switch(listitem)
			{
				case 0:
				{
					if(!IsWorkshopOwner(playerid, id))
						return Error(playerid, "Only Workshop Owner who can use this");

					format(str, sizeof str, "Current Money:\n{7fff00}%s\n\n{ffffff}Input Amount to Withdraw", FormatMoney(wsData[id][wMoney]));
					ShowPlayerDialog(playerid, WS_WITHDRAWMONEY, DIALOG_STYLE_INPUT, "Withdraw Workshop Money",str,"Withdraw","Cancel");
				}
				case 1:
				{
					format(str, sizeof str, "Current Money:\n{7fff00}%s\n\n{ffffff}Input Amount to Deposit", FormatMoney(wsData[id][wMoney]));
					ShowPlayerDialog(playerid, WS_DEPOSITMONEY, DIALOG_STYLE_INPUT, "Deposit Workshop Money",str,"Deposit","Cancel");
				}
			}
		}
	}
	if(dialogid == WS_WITHDRAWMONEY)
	{
		if(response)
		{
			new amount = strval(inputtext), id = pData[playerid][pInWs];

			if(amount < 1)
				return Error(playerid, "Minimum amount is $1");

			if(wsData[id][wMoney] < amount)
				return Error(playerid, "Not Enough Workshop Money");

			GiveMoney(playerid, amount);
			wsData[id][wMoney] -= amount;
			Workshop_Save(id);
		}
	}
	if(dialogid == WS_DEPOSITMONEY)
	{
		if(response)
		{
			new amount = strval(inputtext), id = pData[playerid][pInWs];

			if(amount < 1)
				return Error(playerid, "Minimum amount is $1");

			if(GetMoney(playerid) < amount)
				return Error(playerid, "Not Enough Money");

			TakeMoney(playerid, amount);
			wsData[id][wMoney] += amount;
			Workshop_Save(id);
		}
	}
	if(dialogid == DIALOG_AIRDROP)
	{
	    if(!response) return 1;
    	new p2 = GetPlayerListitemValue(playerid, listitem), gstr[250];

		if(!Inventory_HasItem(p2, "Phone 15 Max")) return ErrorMsg(playerid, "Target yang kamu tuju tidak memiliki handphone");
		SetPVarInt(p2, "Airdrop", playerid);
		SetPVarInt(playerid, "Airdrop", p2);

        Info(playerid, "Anda telah berhasil meminta persetujuan untuk bertukar kontak dengan %s.", pData[p2][pName]);

        format(gstr,sizeof(gstr),"Anda menerima penukaran penyimpanan kontak dari:\nNama: %s\nNomor HP: %d\nApakah Anda yakin ingin menambah kontak tersebut?", pData[playerid][pName], pData[playerid][pPhone]);
		return ShowPlayerDialog(p2, DIALOG_AIRDROP1, DIALOG_STYLE_MSGBOX, ""SERVER_NAME" - Airdrop", gstr, "Iya", "Tidak");
	}
	if(dialogid == DIALOG_AIRDROP1)
	{
	    if(!response) return 1;
    	new player = GetPVarInt(playerid, "Airdrop"), string[250];
    	SetPVarInt(playerid, "Airdrop", -1);
    	SetPVarInt(player, "Airdrop", -1);

		for (new i = 0; i != MAX_PHONECONTACTS; i ++)
		{
			if (!PhoneContacts[playerid][i][ContactExists])
			{
            	PhoneContacts[playerid][i][ContactExists] = true;
            	PhoneContacts[playerid][i][ContactNumber] = pData[player][pPhone];

				format(PhoneContacts[playerid][i][ContactNumber], 50, pData[player][pName]);

				mysql_format(g_SQL, string, sizeof(string), "INSERT INTO phonecontacts (PhoneNumber, ContactNumber, ContactName) VALUES (%i, %i, '%e')", AccountData[playerid][pPhone], PhoneContacts[playerid][i][ContactNumber], PhoneContacts[playerid][i][ContactName]);
				mysql_tquery(g_SQL, string, "InsetNewPhoneContact", "dd", playerid, i);

				Info(playerid, "You have added \"%s\" to your contacts.", pData[player][pName]);
				Info(player, "Permintaan Airdrop kamu telah diterima oleh \"%s\".", pData[playerid][pName]);
                return 1;
			}
	    }
	    Error(playerid, "There is no room left for anymore contacts.");
	}
    return 1;
}