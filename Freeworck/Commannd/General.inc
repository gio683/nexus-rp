//------------------[ Bisnis and Buy Commands ]-------
CMD:buy(playerid, params[])
{
	if(IsPlayerInRangeOfPoint(playerid, 50, 2184.32, -1023.32, 1018.68))
		return Error(playerid, "Anda tidak dapat melakukan ini jika sedang berada di OOC Zone");
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");

	static
		id = -1;

	//Material
	if(IsPlayerInRangeOfPoint(playerid, 2.5, 844.8806,-603.5136,18.4219))
	{
		if(Inventory_Count(playerid, "Material") >= 500) return Error(playerid, "Anda sudah membawa 500 Material!");
		new mstr[128];
		format(mstr, sizeof(mstr), ""WHITE_E"Masukan jumlah material:\nMaterial Stock: "GREEN_E"%d\n"WHITE_E"Material Price"GREEN_E"%s / item", Material, FormatMoney(MaterialPrice));
		ShowPlayerDialog(playerid, DIALOG_MATERIAL, DIALOG_STYLE_INPUT, "Buy Material", mstr, "Buy", "Cancel");
	}
	//Component
	if(IsPlayerInRangeOfPoint(playerid, 2.5, 854.5056,-605.2024,18.4219))
	{
		if(Inventory_Count(playerid, "Component") >= 500) return Error(playerid, "Anda sudah membawa 500 Component!");
		new mstr[128];
		format(mstr, sizeof(mstr), ""WHITE_E"Masukan jumlah component:\nComponent Stock: "GREEN_E"%d\n"WHITE_E"Component Price"GREEN_E"%s / item", Component, FormatMoney(ComponentPrice));
		ShowPlayerDialog(playerid, DIALOG_COMPONENT, DIALOG_STYLE_INPUT, "Buy Component", mstr, "Buy", "Cancel");
	}
	//Apotek
	if(IsPlayerInRangeOfPoint(playerid, 2.5, 1435.34, -23.91, 1000.92))
	{
		if(pData[playerid][pFaction] != 3)
			return Error(playerid, "Medical only!");

		new mstr[128];
		format(mstr, sizeof(mstr), "Product\tPrice\n\
		Medicine\t"GREEN_E"%s\n\
		Medkit\t"GREEN_E"%s\n\
		Bandage\t"GREEN_E"$100\n\
		", FormatMoney(MedicinePrice), FormatMoney(MedkitPrice));
		ShowPlayerDialog(playerid, DIALOG_APOTEK, DIALOG_STYLE_TABLIST_HEADERS, "Apotek", mstr, "Buy", "Cancel");
	}
	//Food and Seed
	if(IsPlayerInRangeOfPoint(playerid, 2.5, -381.44, -1426.13, 25.93))
	{
		new mstr[128];
		format(mstr, sizeof(mstr), "Product\tPrice\n\
		Food\t"GREEN_E"%s\n\
		Seed\t"GREEN_E"%s\n\
		", FormatMoney(FoodPrice), FormatMoney(SeedPrice));
		ShowPlayerDialog(playerid, DIALOG_FOOD, DIALOG_STYLE_TABLIST_HEADERS, "Food", mstr, "Buy", "Cancel");
	}
	//Drugs
	if(IsPlayerInRangeOfPoint(playerid, 2.5, -772.1067,2420.2019,157.1581))
	{
		if(Inventory_Count(playerid, "Marijuana") >= 100) return Error(playerid, "Anda sudah membawa 100 kg Marijuana!");

		new mstr[128];
		format(mstr, sizeof(mstr), ""WHITE_E"Masukan jumlah marijuana:\nMarijuana Stock: "GREEN_E"%d\n"WHITE_E"Marijuana Price"GREEN_E"%s / item", Marijuana, FormatMoney(MarijuanaPrice));
		ShowPlayerDialog(playerid, DIALOG_DRUGS, DIALOG_STYLE_INPUT, "Buy Drugs", mstr, "Buy", "Cancel");
	}
	// Obat Myr
	if(IsPlayerInRangeOfPoint(playerid, 2.5, 1449.57, -11.44, 1000.92))
	{
		if(pData[playerid][pObat] >= 5) return Error(playerid, "Anda sudah membawa 5 Obat Myr!");

		new mstr[128];
		format(mstr, sizeof(mstr), ""WHITE_E"Masukan jumlah Obat:\nObat Stock: "GREEN_E"%d\n"WHITE_E"Obat Price"GREEN_E"%s / item", ObatMyr, FormatMoney(ObatPrice));
		ShowPlayerDialog(playerid, DIALOG_OBAT, DIALOG_STYLE_INPUT, "Buy Obat", mstr, "Buy", "Cancel");
	}

	// //Buy Bisnis
	// foreach(new bid : Bisnis)
	// {
	// 	if(IsPlayerInRangeOfPoint(playerid, 2.5, bData[bid][bExtposX], bData[bid][bExtposY], bData[bid][bExtposZ]))
	// 	{
	// 	    // if(pData[playerid][pBizLic] <= 0)
	// 		// 	return Error(playerid, "Anda tidak memiliki License Business.");

	// 		if(bData[bid][bPrice] > GetMoney(playerid)) return Error(playerid, "Not enough money, you can't afford this bisnis.");
	// 		if(strcmp(bData[bid][bOwner], "-") || bData[bid][bOwnerID] != 0) return Error(playerid, "Someone already owns this bisnis.");
	// 		if(pData[playerid][pVip] == 1)
	// 		{
	// 		    #if LIMIT_PER_PLAYER > 0
	// 			if(Player_BisnisCount(playerid) + 1 > 2) return Error(playerid, "Anda tidak dapat membeli bisnis lagi.");
	// 			#endif
	// 		}
	// 		else if(pData[playerid][pVip] == 2)
	// 		{
	// 		    #if LIMIT_PER_PLAYER > 0
	// 			if(Player_BisnisCount(playerid) + 1 > 3) return Error(playerid, "Anda tidak dapat membeli bisnis lagi.");
	// 			#endif
	// 		}
	// 		else if(pData[playerid][pVip] == 3)
	// 		{
	// 		    #if LIMIT_PER_PLAYER > 0
	// 			if(Player_BisnisCount(playerid) + 1 > 4) return Error(playerid, "Anda tidak dapat membeli bisnis lagi.");
	// 			#endif
	// 		}
	// 		else if(pData[playerid][pVip] == 4)
	// 		{
	// 		    #if LIMIT_PER_PLAYER > 0
	// 			if(Player_BisnisCount(playerid) + 1 > 5) return Error(playerid, "Anda tidak dapat membeli bisnis lagi.");
	// 			#endif
	// 		}
	// 		else
	// 		{
	// 			#if LIMIT_PER_PLAYER > 0
	// 			if(Player_BisnisCount(playerid) + 1 > 1) return Error(playerid, "Anda tidak dapat membeli bisnis lagi.");
	// 			#endif
	// 		}
	// 		TakeMoney(playerid, bData[bid][bPrice]);
	// 		Server_AddMoney(-bData[bid][bPrice]);
	// 		GetPlayerName(playerid, bData[bid][bOwner], MAX_PLAYER_NAME);
	// 		bData[bid][bOwnerID] = pData[playerid][pID];
	// 		bData[bid][bVisit] = gettime();
	// 		new str[150];
	// 		format(str,sizeof(str),"[BIZ]: %s membeli bisnis id %d seharga %s!", GetRPName(playerid), bid, FormatMoney(bData[bid][bPrice]));
	// 		// LogServer("Property", str);

	// 		new query[128];
	// 		mysql_format(g_SQL, query, sizeof(query), "UPDATE bisnis SET owner='%s', ownerid='%d', visit='%d' WHERE ID='%d'", bData[bid][bOwner], bData[bid][bOwnerID], bData[bid][bVisit], bid);
	// 		mysql_tquery(g_SQL, query);

	// 		Bisnis_Refresh(bid);
	// 	}
	// }

	return 1;
}

CMD:enter(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
	if(pData[playerid][pInjured] == 0)
    {
		foreach(new did : Doors)
		{
			if(IsPlayerInRangeOfPoint(playerid, 2.8, dData[did][dExtposX], dData[did][dExtposY], dData[did][dExtposZ]))
			{
				if(dData[did][dGarage] == 1 && GetPlayerState(playerid) == PLAYER_STATE_DRIVER && IsPlayerInAnyVehicle(playerid))
				{
					if(dData[did][dIntposX] == 0.0 && dData[did][dIntposY] == 0.0 && dData[did][dIntposZ] == 0.0)
						return Error(playerid, "Interior entrance masih kosong, atau tidak memiliki interior.");

					if(dData[did][dLocked])
						return Error(playerid, "Bangunan ini di Kunci untuk sementara.");

					if(dData[did][dFaction] > 0)
					{
						if(dData[did][dFaction] != pData[playerid][pFaction])
							return Error(playerid, "Pintu ini hanya untuk fraksi.");
					}
					if(dData[did][dFamily] > 0)
					{
						if(dData[did][dFamily] != pData[playerid][pFamily])
							return Error(playerid, "Pintu ini hanya untuk Family.");
					}

					if(dData[did][dVip] > pData[playerid][pVip])
						return Error(playerid, "VIP Level mu tidak cukup.");

					if(dData[did][dAdmin] > pData[playerid][pAdmin])
						return Error(playerid, "Admin level mu tidak cukup.");

					if(strlen(dData[did][dPass]))
					{
						if(sscanf(params, "s[256]", params)) return Usage(playerid, "/enter [password]");
						if(strcmp(params, dData[did][dPass])) return Error(playerid, "Password Salah.");

						if(dData[did][dCustom])
						{
							SetVehiclePositionEx(playerid, GetPlayerVehicleID(playerid), dData[did][dIntposX], dData[did][dIntposY], dData[did][dIntposZ], dData[did][dIntposA]);
						}
						else
						{
							SetVehiclePosition(playerid, GetPlayerVehicleID(playerid), dData[did][dIntposX], dData[did][dIntposY], dData[did][dIntposZ], dData[did][dIntposA]);
						}
						pData[playerid][pInDoor] = did;
						SetPlayerInterior(playerid, dData[did][dIntint]);
						SetPlayerVirtualWorld(playerid, dData[did][dIntvw]);
						SetCameraBehindPlayer(playerid);
						SetPlayerWeather(playerid, 0);
					}
					else
					{
						if(dData[did][dCustom])
						{
							SetVehiclePositionEx(playerid, GetPlayerVehicleID(playerid), dData[did][dIntposX], dData[did][dIntposY], dData[did][dIntposZ], dData[did][dIntposA]);
						}
						else
						{
							SetVehiclePosition(playerid, GetPlayerVehicleID(playerid), dData[did][dIntposX], dData[did][dIntposY], dData[did][dIntposZ], dData[did][dIntposA]);
						}
						pData[playerid][pInDoor] = did;
						SetPlayerInterior(playerid, dData[did][dIntint]);
						SetPlayerVirtualWorld(playerid, dData[did][dIntvw]);
						SetCameraBehindPlayer(playerid);
						SetPlayerWeather(playerid, 0);
					}
				}
				else
				{
					if(dData[did][dIntposX] == 0.0 && dData[did][dIntposY] == 0.0 && dData[did][dIntposZ] == 0.0)
						return Error(playerid, "Interior entrance masih kosong, atau tidak memiliki interior.");

					if(dData[did][dLocked])
						return Error(playerid, "Pintu ini ditutup sementara");

					if(dData[did][dFaction] > 0)
					{
						if(dData[did][dFaction] != pData[playerid][pFaction])
							return Error(playerid, "Pintu ini hanya untuk faction.");
					}
					if(dData[did][dFamily] > 0)
					{
						if(dData[did][dFamily] != pData[playerid][pFamily])
							return Error(playerid, "Pintu ini hanya untuk family.");
					}

					if(dData[did][dVip] > pData[playerid][pVip])
						return Error(playerid, "Your VIP level not enough to enter this door.");

					if(dData[did][dAdmin] > pData[playerid][pAdmin])
						return Error(playerid, "Your admin level not enough to enter this door.");

					if(strlen(dData[did][dPass]))
					{
						if(sscanf(params, "s[256]", params)) return Usage(playerid, "/enter [password]");
						if(strcmp(params, dData[did][dPass])) return Error(playerid, "Invalid door password.");

						if(dData[did][dCustom])
						{
							SetPlayerPositionEx(playerid, dData[did][dIntposX], dData[did][dIntposY], dData[did][dIntposZ], dData[did][dIntposA]);
						}
						else
						{
							SetPlayerPosition(playerid, dData[did][dIntposX], dData[did][dIntposY], dData[did][dIntposZ], dData[did][dIntposA]);
						}
						pData[playerid][pInDoor] = did;
						SetPlayerInterior(playerid, dData[did][dIntint]);
						SetPlayerVirtualWorld(playerid, dData[did][dIntvw]);
						SetCameraBehindPlayer(playerid);
						SetPlayerWeather(playerid, 0);
					}
					else
					{
						if(dData[did][dCustom])
						{
							SetPlayerPositionEx(playerid, dData[did][dIntposX], dData[did][dIntposY], dData[did][dIntposZ], dData[did][dIntposA]);
						}
						else
						{
							SetPlayerPosition(playerid, dData[did][dIntposX], dData[did][dIntposY], dData[did][dIntposZ], dData[did][dIntposA]);
						}
						pData[playerid][pInDoor] = did;
						SetPlayerInterior(playerid, dData[did][dIntint]);
						SetPlayerVirtualWorld(playerid, dData[did][dIntvw]);
						SetCameraBehindPlayer(playerid);
						SetPlayerWeather(playerid, 0);
					}
				}
			}
			if(IsPlayerInRangeOfPoint(playerid, 2.8, dData[did][dIntposX], dData[did][dIntposY], dData[did][dIntposZ]))
			{
				if(dData[did][dGarage] == 1 && GetPlayerState(playerid) == PLAYER_STATE_DRIVER && IsPlayerInAnyVehicle(playerid))
				{
					if(dData[did][dFaction] > 0)
					{
						if(dData[did][dFaction] != pData[playerid][pFaction])
							return Error(playerid, "Pintu ini hanya untuk faction.");
					}

					if(dData[did][dCustom])
					{
						SetVehiclePositionEx(playerid, GetPlayerVehicleID(playerid), dData[did][dExtposX], dData[did][dExtposY], dData[did][dExtposZ], dData[did][dExtposA]);
					}
					else
					{
						SetVehiclePosition(playerid, GetPlayerVehicleID(playerid), dData[did][dExtposX], dData[did][dExtposY], dData[did][dExtposZ], dData[did][dExtposA]);
					}
					pData[playerid][pInDoor] = -1;
					SetPlayerInterior(playerid, dData[did][dExtint]);
					SetPlayerVirtualWorld(playerid, dData[did][dExtvw]);
					SetCameraBehindPlayer(playerid);
					SetPlayerWeather(playerid, WorldWeather);
				}
				else
				{
					if(dData[did][dFaction] > 0)
					{
						if(dData[did][dFaction] != pData[playerid][pFaction])
							return Error(playerid, "Pintu ini hanya untuk faction.");
					}

					if(dData[did][dCustom])
						SetPlayerPositionEx(playerid, dData[did][dExtposX], dData[did][dExtposY], dData[did][dExtposZ], dData[did][dExtposA]);

					else
						SetPlayerPositionEx(playerid, dData[did][dExtposX], dData[did][dExtposY], dData[did][dExtposZ], dData[did][dExtposA]);

					pData[playerid][pInDoor] = -1;
					SetPlayerInterior(playerid, dData[did][dExtint]);
					SetPlayerVirtualWorld(playerid, dData[did][dExtvw]);
					SetCameraBehindPlayer(playerid);
					SetPlayerWeather(playerid, WorldWeather);
				}
			}
        }
		//Family
		foreach(new fid : FAMILYS)
		{
			if(IsPlayerInRangeOfPoint(playerid, 2.8, fData[fid][fExtposX], fData[fid][fExtposY], fData[fid][fExtposZ]))
			{
				if(fData[fid][fIntposX] == 0.0 && fData[fid][fIntposY] == 0.0 && fData[fid][fIntposZ] == 0.0)
					return Error(playerid, "Interior masih kosong, atau tidak memiliki interior.");

				if(pData[playerid][pFaction] == 0)
					if(pData[playerid][pFamily] == -1)
						return Error(playerid, "You dont have registered for this door!");

				SetPlayerPositionEx(playerid, fData[fid][fIntposX], fData[fid][fIntposY], fData[fid][fIntposZ], fData[fid][fIntposA]);

				SetPlayerInterior(playerid, fData[fid][fInt]);
				SetPlayerVirtualWorld(playerid, fid);
				SetCameraBehindPlayer(playerid);
				//pData[playerid][pInBiz] = fid;
				SetPlayerWeather(playerid, 0);
			}
			if(IsPlayerInRangeOfPoint(playerid, 2.8, fData[fid][fIntposX], fData[fid][fIntposY], fData[fid][fIntposZ]))
			{
				SetPlayerPositionEx(playerid, fData[fid][fExtposX], fData[fid][fExtposY], fData[fid][fExtposZ], fData[fid][fExtposA]);

				SetPlayerInterior(playerid, 0);
				SetPlayerVirtualWorld(playerid, 0);
				SetCameraBehindPlayer(playerid);
				SetPlayerWeather(playerid, WorldWeather);
				//pData[playerid][pInBiz] = -1;
			}
        }
	}
	return 1;
}

//-------------[ Player Commands ]-------------//

CMD:bbhelp(playerid)
{
	Usage(playerid, "/use boombox /setbb /pickupbb");
	return 1;
}

CMD:setbb(playerid, params[])
{
    if(pData[playerid][pBoombox] == 0)
	    return Error(playerid, "you dont have boombox");

	if(GetPVarType(playerid, "PlacedBB"))
	{
		if(IsPlayerInRangeOfPoint(playerid, 3.0, GetPVarFloat(playerid, "BBX"), GetPVarFloat(playerid, "BBY"), GetPVarFloat(playerid, "BBZ")))
		{
			ShowPlayerDialog(playerid,DIALOG_BOOMBOX,DIALOG_STYLE_LIST,"Boombox","Turn Off Boombox\nInput URL","Select", "Cancel");
		}
		else
		{
   			return Error(playerid, "You're not near from your boombox");
		}
    }
    else
    {
        Error(playerid, "you didnt place boombox before");
	}
	return 1;
}

CMD:pickupbb(playerid, params [])
{
    if(pData[playerid][pBoombox] == 0)
	    return Error(playerid, "you dont have boombox");

	if(!GetPVarInt(playerid, "PlacedBB"))
    {
        Error(playerid, "you dont have placedboombox to take");
    }
	if(IsPlayerInRangeOfPoint(playerid, 3.0, GetPVarFloat(playerid, "BBX"), GetPVarFloat(playerid, "BBY"), GetPVarFloat(playerid, "BBZ")))
    {
        PickUpBoombox(playerid);
    }
    return 1;
}

CMD:belijerigen(playerid, params[])
{
    if(Inventory_Count(playerid, "Jerigen") > 5) return ErrorMsg(playerid, "Anda Tidak Bisa Membawa Jerigen Lebih dari 5");
    Inventory_Add(playerid, "Jerigen", 1650, 1);
    InfoMsg(playerid, "Anda Sedang Membeli Jerigen mohon tunggu!");
	TakeMoney(playerid, -50);
	ShowProgressbar(playerid, "Sedang Mengisi..", 8);
	ApplyAnimation(playerid,"BD_FIRE","wash_up",4.0, 1, 0, 0, 0, 0, 1);
    Inventory_Update(playerid);
	return 1;
}

CMD:help(playerid, params[])
{
    new str[512], info[512];
    format(str, sizeof(str), "Information\tExplanation\nButton\t-> Contains the Functions of Each Button\nHunger and Thirst Indicator\t-> About HBE System\nBasic Command\t-> Information Basic Command Player\nVehicle Command\t-> Information Vehicle Command Player\nFaction/Family Command\t-> Information Faction/Family Command Player\nHouse Command\t-> Information House Command Player\nBiz Command\t-> Information Biz Command Player\nCredits\t-> Contains About Creating Gamemode And Server Mapping As Well As Helping The Server");
    strcat(info, str);
    ShowPlayerDialog(playerid, DIALOG_HELP, DIALOG_STYLE_TABLIST_HEADERS, "Nexus Projects - Help For Playing", info, "Select", "Close");
    return 1;
}

alias:clearchat("cc")
CMD:clearchat(playerid)
{
    for(new i = 0; i < 20; i++)
	{
		SendClientMessage(playerid, -1, "");
	}
	return 1;
}

CMD:cursor(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
	SelectTextDraw(playerid, COLOR_BLUE);
	SuccesMsg(playerid, "cursor Anda Kembali Aktif");
	return 1;
}

CMD:fixvisu(playerid, params[])
{
   SetPlayerInterior(playerid, 0);
   SetPlayerVirtualWorld(playerid, 0);
   SuccesMsg(playerid, "Visual Anda Kembali Normal");
   return 1;
}

CMD:id(playerid, params[])
{
	new otherid;
	if(sscanf(params, "u", otherid))
        return Usage(playerid, "/id [playerid/PartOfName]");

	if(!IsPlayerConnected(otherid))
		return Error(playerid, "No player online or name is not found!");

	new string[128];
	GetPlayerVersion(otherid, string, sizeof string);

	Servers(playerid, "(ID: %d) - (UCP:%s) - Name: %s - (Level:%d) - (Ping:%d) - (Packetloss:%.2f) - Version: %s", otherid, pData[otherid][pUCP], GetRPName(otherid), pData[otherid][pLevel], GetPlayerPing(otherid), NetStats_PacketLossPercent(otherid), string);
	return 1;
}

CMD:destroycp(playerid, params[])
{

	if(pData[playerid][pSideJob] > 1 || pData[playerid][pCP] > 1)
		return Error(playerid, "Harap selesaikan Pekerjaan mu terlebih dahulu");

	DisablePlayerCheckpoint(playerid);
	DisablePlayerRaceCheckpoint(playerid);
	Servers(playerid, "Menghapus Checkpoint Sukses");
	return 1;
}

CMD:credits(playerid)
{
	if(pData[playerid][pFreeze] == 1)
	return ErrorMsg(playerid, "Anda sedang di Freeze oleh staff, tidak dapat menggunakan ini");

	if(pData[playerid][pCuffed] == 1)
	return ErrorMsg(playerid, "Anda sedang di borgol oleh kepolisian, tidak dapat menggunakan ini");

    new line1[1200], line2[300], line3[500];
    strcat(line3, "Owner Server: "YELLOW_E"Chenellgeo\n");
    strcat(line3, "{FFFFFF}Assistant Owner: "YELLOW_E"Co | David/Fuvker\n");
    strcat(line3, "{FFFFFF}Developer Server: "YELLOW_E"Private\n");
    strcat(line3, "{FFFFFF}Developer Discord Server: "YELLOW_E"Chenellgeo\n");
    // strcat(line3, "{FFFFFF}Mapper: "YELLOW_E"Need.\n");
    strcat(line3, "{FFFFFF}Gamemode Creator: "YELLOW_E"-\n\n");
    strcat(line3, ""GREEN_E"Terima Kasih Telah Bergabung Ke Server Kami! Copyright © 2026.");
    format(line1, sizeof(line1), "%s%s", line3, line2);
    ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "Nexus Projects: "WHITE_E"Server Credits", line1, "CLOSE", "");

	return 1;
}

alias:email("mail")
CMD:email(playerid)
{
    if(pData[playerid][IsLoggedIn] == false)
		return Error(playerid, "Kamu harus login!");

	ShowPlayerDialog(playerid, DIALOG_EMAIL, DIALOG_STYLE_INPUT, ""WHITE_E"Set Email", ""WHITE_E"Masukkan Email.\nIni akan digunakan sebagai ganti kata sandi.\n\n"RED_E"* "WHITE_E"Email mu tidak akan termunculkan untuk Publik\n"RED_E"* "WHITE_E"Email hanya berguna untuk verifikasi Password yang terlupakan dan berita lainnya\n\
	"RED_E"* "WHITE_E"Be sure to double-check and enter a valid email address!", "Enter", "Exit");
	return 1;
}

CMD:changepass(playerid)
{
    if(pData[playerid][IsLoggedIn] == false)
		return Error(playerid, "Kamu harus login sebelum menggantinya!");

	ShowPlayerDialog(playerid, DIALOG_PASSWORD, DIALOG_STYLE_INPUT, ""WHITE_E"Change your password", "Masukkan Password untuk menggantinya!", "Change", "Exit");
	ShowDiplay(playerid, "Change Password", sprintf("~g~~h~Masukkan password yang sebelum nya anda pakai!", 4));
	return 1;
}

CMD:saveme(playerid, params[])
{
	if(pData[playerid][IsLoggedIn] == false)
		return Error(playerid, "Kamu belum login!");

	UpdatePlayerData(playerid);
	Servers(playerid, "Statistik Anda sukses disimpan kedalam Database!");
	return 1;
}

CMD:mypos(playerid, params[])
{
	new int, Float:px,Float:py,Float:pz, Float:a;
	GetPlayerPos(playerid, px, py, pz);
	GetPlayerFacingAngle(playerid, a);
	int = GetPlayerInterior(playerid);
	new zone[MAX_ZONE_NAME];
	GetPlayer3DZone(playerid, zone, sizeof(zone));
	SendClientMessageEx(playerid, COLOR_WHITE, "Lokasi Anda Saat Ini: %s (%0.2f, %0.2f, %0.2f, %0.2f) Int = %d", zone, px, py, pz, a, int);
	return 1;
}

CMD:delay(playerid)
{
	if(pData[playerid][IsLoggedIn] == false)
		return Error(playerid, "Kamu harus login!");

	new line2[3000];
	new paycheck = 3600 - pData[playerid][pPaycheck];
	if(paycheck < 1)
	{
		paycheck = 0;
	}

	format(line2, sizeof(line2), ""WHITE_E"Paycheck Time: "YELLOW_E"%d remaining\n"WHITE_E"Delay Job: "RED_E"%d Detik\n"WHITE_E"Delay Side Job: "RED_E"%d Detik\n"WHITE_E"Arrest Time: "RED_E"%d Detik\n"WHITE_E"Jail Time: "RED_E"%d Detik\n", paycheck, pData[playerid][pJobTime], pData[playerid][pSideJobTime], pData[playerid][pArrestTime], pData[playerid][pJailTime]);
   	ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""ORANGE_E"Nexus RP: "WHITE_E"Time", line2, "Oke", "");
	return 1;
}

CMD:newidcard(playerid, params[])
{
	if(!IsPlayerInRangeOfPoint(playerid, 3.0, 1126.0707,-2030.0176,-16.6710)) return Error(playerid, "Anda harus berada di Balkot!");
	if(pData[playerid][pIDCard] != 0) return Error(playerid, "Anda sudah memiliki ID Card!");
	if(GetMoney(playerid) < 50) return Error(playerid, "Anda butuh $50 untuk membuat ID Card");
	new sext[40], mstr[128];
	if(pData[playerid][pGender] == 1) { sext = "Laki-Laki"; } else { sext = "Perempuan"; }
	format(mstr, sizeof(mstr), "{FFFFFF}Nama: %s\nNegara: San Andreas\nTgl Lahir: %s\nJenis Kelamin: %s\nBerlaku hingga 14 hari!", pData[playerid][pName], pData[playerid][pAge], sext);
	ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "ID-Card", mstr, "Tutup", "");
	pData[playerid][pIDCard] = 1;
	pData[playerid][pIDCardTime] = gettime() + (15 * 86400);
	TakeMoney(playerid, 50);
	Server_AddMoney(25);
	return 1;
}

CMD:newage(playerid, params[])
{
	if(!IsPlayerInRangeOfPoint(playerid, 3.0, 1126.0707,-2030.0176,-16.6710)) return Error(playerid, "Anda harus berada di City Hall!");
	//if(pData[playerid][pIDCard] != 0) return Error(playerid, "Anda sudah memiliki ID Card!");
	if(GetMoney(playerid) < 300) return Error(playerid, "Anda butuh $300 untuk mengganti tgl lahir anda!");
	if(pData[playerid][IsLoggedIn] == false) return Error(playerid, "Anda harus login terlebih dahulu!");
	ShowPlayerDialog(playerid, DIALOG_CHANGEAGE, DIALOG_STYLE_INPUT, "Tanggal Lahir", "Masukan tanggal lahir (Tgl/Bulan/Tahun): 15/04/1998", "Change", "Cancel");
	return 1;
}

// CMD:pay(playerid, params[])
// {
// 	// if(eventJoin[playerid] == 1)
// 	// 	return Error(playerid, "Anda sedang mengikuti event & tidak bisa melakukan ini");
//     if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");

// 	new money, otherid, mstr[128];
// 	if(sscanf(params, "ud", otherid, money))
// 	{
// 	    Usage(playerid, "/pay <ID/Name> <amount>");
// 	    return true;
// 	}

// 	if(!IsPlayerConnected(otherid) || !NearPlayer(playerid, otherid, 4.0))
//         return Error(playerid, "Player disconnect atau tidak berada didekat anda.");

//  	if(otherid == playerid)
// 		return Error(playerid, "You can't send yourself money!");
// 	if(GetMoney(playerid) < money)
// 		return Error(playerid, "You don't have enough money to send!");
// 	if(money > 1000000 && pData[playerid][pAdmin] == 0)
// 		return Error(playerid, "You can't send more than $1,000,000 at once!");
// 	if(money < 1)
// 		return Error(playerid, "You can't send anyone less than $1!");

// 	/*GiveMoney(otherid, money);
// 	GiveMoney(playerid, -money);

// 	format(mstr, sizeof(mstr), "Server: "YELLOW_E"You have sent %s(%i) "GREEN_E"%s", pName[otherid], otherid, FormatMoney(money));
// 	SendClientMessage(playerid, COLOR_GREY, mstr);
// 	format(mstr, sizeof(mstr), "Server: "YELLOW_E"%s(%i) has sent you "GREEN_E"%s", pName[playerid], playerid, FormatMoney(money));
// 	SendClientMessage(otherid, COLOR_GREY, mstr);
// 	InfoTD_MSG(playerid, 3500, "~g~~h~Money Sent!");
// 	InfoTD_MSG(otherid, 3500, "~g~~h~Money received!");
// 	ApplyAnimation(playerid, "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0);
// 	ApplyAnimation(otherid, "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0);

// 	new OtherIP[16];
// 	GetPlayerIp(playerid, PlayerIP, sizeof(PlayerIP));
// 	GetPlayerIp(otherid, OtherIP, sizeof(OtherIP));
// 	SendStaffMessage(COLOR_RED, "[PAYINFO] "WHITE_E"%s(%d)[IP: %d] pay to %s(%d)[IP: %d] ammount "GREEN_E"%s", pName[playerid], playerid, PlayerIP, pName[otherid], otherid, OtherIP, FormatMoney(money));*/
// 	format(mstr, sizeof(mstr), ""WHITEP_E"Are you sure you want to send %s(%d) "GREEN_E"%s?", GetRPName(otherid), otherid, FormatMoney(money));
// 	ShowPlayerDialog(playerid, DIALOG_PAY, DIALOG_STYLE_MSGBOX, ""GREEN_E"Send Money", mstr, "Send", "Cancel");

// 	SetPVarInt(playerid, "gcAmount", money);
// 	SetPVarInt(playerid, "gcPlayer", otherid);
// 	return 1;
// }

CMD:stats(playerid, params[])
{
	if(pData[playerid][IsLoggedIn] == false)
	{
	    Error(playerid, "You must be logged in to check statistics!");
	    return 1;
	}
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");

	DisplayStats(playerid, playerid);
	return 1;
}


CMD:settings(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");

	if(pData[playerid][IsLoggedIn] == false)
	{
	    ErrorMsg(playerid, "You must be logged in to check statistics!");
	    return 1;
	}

	new str[500], configobject[64], toglog[64], togwt[64], togpm[64], togfps[64];

	if(AccountData[playerid][ConfigObject] == 1)
	{
		configobject = ""RED_E"Verry Low";
	}
	else if(AccountData[playerid][ConfigObject] == 2)
	{
		configobject = "{FF8C00}Low";
	}
	else if(AccountData[playerid][ConfigObject] == 3)
	{
		configobject = "{87CEEB}Medium";
	}
	else if(AccountData[playerid][ConfigObject] == 4)
	{
		configobject = ""LG_E"High";
	}

	if(pData[playerid][pTogWT] == 0)
	{
		togwt = ""RED_E"Disable";
	}
	else
	{
		togwt = ""LG_E"Enable";
	}

	if(pData[playerid][pTogLog] == 0)
	{
		toglog = ""RED_E"Disable";
	}
	else
	{
		toglog = ""LG_E"Enable";
	}

	if(pData[playerid][pTogPM] == 0)
	{
		togpm = ""RED_E"Disable";
	}
	else
	{
		togpm = ""LG_E"Enable";
	}

	if(pData[playerid][pFPSDisplay] == 0)
	{
		togfps = ""RED_E"Disable";
	}
	else
	{
		togfps = ""LG_E"Enable";
	}

	format(str, 500	,
	"Settings\tStatus\t\t\nUID\t{FFFF00}%d\t\t\n{FFFFFF}Name:\t{FFFF00}%s\t\t\n{FFFFFF}UCP:\t{FFFF00}%s\t\t\nDiscord ID\t{FFFF00}%s\t\t\n\n{FFFFFF}Ganti Password\t<!> $300\t\t\n{FFFFFF}Dynamic Object Render\t{00FF00}%s\n{FFFFFF}Credits Server\n{FFFFFF}Hbe\t{00FF00}%d\n\n{FFFFFF}Toggle WT\t{00FF00}%s\n{FFFFFF}Toggle Log Server\t{00FF00}%s\n{FFFFFF}Toggle PM\t{00FF00}%s\n{FFFFFF}Toggle FPS\t{00FF00}%s",
	AccountData[playerid][pID], AccountData[playerid][pName], AccountData[playerid][pUCP], AccountData[playerid][pDiscordID], configobject, AccountData[playerid][pHBEMode], togwt, toglog, togpm, togfps);
	Dialog_Show(playerid, DIALOG_MENUSETTNGS, DIALOG_STYLE_TABLIST_HEADERS, "{56A4E4}Nexus Roleplay {FFFFFF}- Settings", str, "Pilih", "Batal");
	return 1;
}

Dialog:DIALOG_CHANGEPASS(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(!(3 < strlen(inputtext) < 20))
		{
			ErrorMsg(playerid, "Please insert a valid password! Must be between 4-20 characters.");
			Dialog_Show(playerid, DIALOG_CHANGEPASS, DIALOG_STYLE_INPUT, "{56A4E4}Nexus Roleplay {FFFFFF}- Ubah Password", "Mohon masukkan kata sandi baru yang ingin anda terapkan:", "Change", "Cancel");
			return 1;
		}
		if(!IsValidPassword(inputtext))
		{
			Error(playerid, "Password can contain only A-Z, a-z, 0-9, _, [ ], ( )");
			Dialog_Show(playerid, DIALOG_CHANGEPASS, DIALOG_STYLE_INPUT, "{56A4E4}Nexus Roleplay {FFFFFF}- Ubah Password", "Mohon masukkan kata sandi baru yang ingin anda terapkan:", "Change", "Cancel");
			return 1;
		}
		new query[512];
		for (new i = 0; i < 16; i++) pData[playerid][pSalt][i] = random(94) + 33;
		SHA256_PassHash(inputtext, pData[playerid][pSalt], pData[playerid][pPassword], 65);

		mysql_format(g_SQL, query, sizeof(query), "UPDATE playerucp SET password='%s', salt='%e' WHERE ucp='%e'", pData[playerid][pPassword], pData[playerid][pSalt], pData[playerid][pUCP]);
		mysql_tquery(g_SQL, query);
		Servers(playerid, "Your password has been updated to "YELLOW_E"'%s'", inputtext);
		TakeMoney(playerid, 300);
		Server_AddMoney(300);
	}
	return 1;
}

Dialog:DIALOG_SETRENDER(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				Streamer_SetVisibleItems(STREAMER_TYPE_OBJECT, 250, playerid);
				Info(playerid, "You have successfully changed dynamic render object to {00FF00}Very Low");
				Streamer_Update(playerid, STREAMER_TYPE_OBJECT);
				AccountData[playerid][ConfigObject] = 1;
			}
			case 1:
			{
				Streamer_SetVisibleItems(STREAMER_TYPE_OBJECT, 500, playerid);
				Info(playerid, "You have successfully changed dynamic render object to {00FF00}Low");
				Streamer_Update(playerid, STREAMER_TYPE_OBJECT);
				AccountData[playerid][ConfigObject] = 2;
			}
			case 2:
			{
				Streamer_SetVisibleItems(STREAMER_TYPE_OBJECT, 750, playerid);
				Info(playerid, "You have successfully changed dynamic render object to {00FF00}Medium");
				Streamer_Update(playerid, STREAMER_TYPE_OBJECT);
				AccountData[playerid][ConfigObject] = 3;
			}
			case 3:
			{
				Streamer_SetVisibleItems(STREAMER_TYPE_OBJECT, 1000, playerid);
				Info(playerid, "You have successfully changed dynamic render object to {00FF00}High");
				Streamer_Update(playerid, STREAMER_TYPE_OBJECT);
				AccountData[playerid][ConfigObject] = 4;
			}
		}
	}
	return 1;
}

Dialog:DIALOG_FPS(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				SuccesMsg(playerid, "Anda berhasil mengubah FPS ke Enable");
				AccountData[playerid][pFPSDisplay] = 1;

			    forex(i, 5)
				{
					TextDrawShowForPlayer(playerid, SHOWFPS[i]);
				}
			    forex(i, 3)
				{
					PlayerTextDrawShow(playerid,  SHOWFPSDISPLAY[playerid][i]);
				}
			}
			case 1:
			{
				SuccesMsg(playerid, "Anda berhasil mengubah FPS Ke hide");
				AccountData[playerid][pFPSDisplay] = 0;

			    forex(i, 5)
				{
					TextDrawHideForPlayer(playerid, SHOWFPS[i]);
				}
			    forex(i, 3)
				{
					PlayerTextDrawHide(playerid,  SHOWFPSDISPLAY[playerid][i]);
				}
			}
		}
	}
	return 1;
}

Dialog:DIALOG_HBEMODE(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				SuccesMsg(playerid, "Anda berhasil mengubah HBE ke Modern");
				AccountData[playerid][pHBEMode] = 1;

				ShowHbeAll(playerid);
			}
			case 1:
			{
				SuccesMsg(playerid, "Anda berhasil mengubah HBE ke Old");
				AccountData[playerid][pHBEMode] = 2;

				HideAllHbe(playerid);
			}
		}
	}
	return 1;
}

Dialog:DIALOG_MENUSETTNGS(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				return 0;
			}
			case 1:
			{
				return 0;
			}
			case 2:
			{
				return 0;
			}
			case 3:
			{
				return 0;
			}
			case 4:
			{
				Dialog_Show(playerid, DIALOG_CHANGEPASS, DIALOG_STYLE_INPUT, "{56A4E4}Nexus Roleplay {FFFFFF}- Ubah Password", "Mohon masukkan kata sandi baru yang ingin anda terapkan:", "Change", "Cancel");
			}
			case 5:
			{
				Dialog_Show(playerid, DIALOG_SETRENDER, DIALOG_STYLE_TABLIST_HEADERS, "{56A4E4}Nexus Roleplay {FFFFFF}- Setting Render", "Priority\tRendered Object\tRadius Multiplayer\t\t\t\t\nVery Low\t250\t0.2\t\t\t\t\n{BEBEBE}Low\t500\t0.5\t\t\t\t\nMedium\t750\t1.0\t\t\t\t\n{BEBEBE}High\t1000\t2.0", "Set", "Batal");
			}
			case 6:
			{
				callcmd::credits(playerid, "");
			}
			case 7:
			{
				Dialog_Show(playerid, DIALOG_HBEMODE, DIALOG_STYLE_TABLIST_HEADERS, "{56A4E4}Nexus Roleplay {FFFFFF}- Setting Hbe", "Hbe Bertema\tNumber Hbe\t\t\t\t\nHBE Nexus 1\tModern\t\t\t\t\nHBE Hide\tHide", "Set", "Batal");
			}
			case 8:
			{
				return callcmd::togwt(playerid);
			}
			case 9:
			{
				return callcmd::toglog(playerid);
			}
			case 10:
			{
				return callcmd::togpm(playerid);
			}
			case 11:
			{
				Dialog_Show(playerid, DIALOG_FPS, DIALOG_STYLE_TABLIST_HEADERS, "{56A4E4}Nexus Roleplay {FFFFFF}- Setting FPS", "FPS Bertema\tNumber Hbe\t\t\t\t\nFPS\tEnable\t\t\t\t\nFPS\tHide", "Set", "Batal");
			}
		}
	}
	return 1;
}

CMD:shareloc(playerid, params[])
{
	new otherid;
	if(sscanf(params, "u", otherid))
        return SyntaxMsg(playerid, "/shareloc [playerid/PartOfName]");

    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");

    if(pData[playerid][pPhone] < 1)
    	return ErrorMsg(playerid, "Anda tidak memiliki Handphone");

    if(pData[otherid][pPhone] < 1)
    	return ErrorMsg(playerid, "Pemain yang dituju tidak memiliki Handphone");

    if(pData[playerid][pUsePhone] == 0)
    	return Error(playerid, "Ponsel anda masih offline");

    if(pData[otherid][pUsePhone] == 0)
    	return Error(playerid, "Ponsel teman anda masih offline");

    if(otherid == playerid)
        return ErrorMsg(playerid, "Kamu tidak bisa meminta lokasi kepada anda sendiri.");

    pData[otherid][pLocOffer] = playerid;

    new Float:sX, Float:sY, Float:sZ;
	GetPlayerPos(playerid, sX, sY, sZ);
	SetPlayerCheckpoint(otherid, sX, sY, sZ, 5.0);
	SuccesMsg(playerid, "Berhasil mengirimkan lokasi");
	new lstr[500];
	format(lstr,sizeof(lstr), "Anda telah dikirimkan Lokasi oleh ~y~%s.", pData[playerid][pName]);
	InfoMsg(otherid, lstr);
	return 1;
}

CMD:frisk(playerid, params[])
{
	new otherid;
	if(sscanf(params, "u", otherid))
        return Usage(playerid, "/frisk [playerid/PartOfName]");

    if(otherid == INVALID_PLAYER_ID || !NearPlayer(playerid, otherid, 5.0))
        return Error(playerid, "Player tidak berada didekat mu.");

    if(otherid == playerid)
        return Error(playerid, "Kamu tidak bisa memeriksa dirimu sendiri.");

    pData[otherid][pFriskOffer] = playerid;

    Info(otherid, "%s has offered to frisk you (type \"/accept frisk or /deny frisk\").", GetRPName(playerid));
    Info(playerid, "You have offered to frisk %s.", GetRPName(otherid));
	return 1;
}

CMD:drag(playerid, params[])
{
	new otherid;
    if(sscanf(params, "u", otherid))
        return Usage(playerid, "/drag [playerid/PartOfName] || /undrag [playerid]");

    if(otherid == INVALID_PLAYER_ID)
        return Error(playerid, "Player itu Disconnect.");

    if(otherid == playerid)
        return Error(playerid, "Kamu tidak bisa menarik diri mu sendiri.");

    if(!NearPlayer(playerid, otherid, 5.0))
        return Error(playerid, "Kamu harus didekat Player.");

    if(!pData[otherid][pInjured])
        return Error(playerid, "kamu tidak bisa drag orang yang tidak mati.");

    SetPVarInt(otherid, "DragBy", playerid);
    Info(otherid, "%s Telah menawari drag kepada anda, /accept drag untuk menerimanya /deny drag untuk membatalkannya.", GetRPName(playerid));
	Info(playerid, "Anda berhasil menawari drag kepada player %s", GetRPName(otherid));
    return 1;
}

CMD:undrag(playerid, params[])
{
	new otherid;
    if(sscanf(params, "u", otherid)) return Usage(playerid, "/undrag [playerid]");
	if(pData[otherid][pDragged])
    {
        DeletePVar(playerid, "DragBy");
        DeletePVar(otherid, "DragBy");
        pData[otherid][pDragged] = 0;
        pData[otherid][pDraggedBy] = INVALID_PLAYER_ID;

        KillTimer(pData[otherid][pDragTimer]);
        SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s releases %s from their grip.", GetRPName(playerid), GetRPName(otherid));
    }
    return 1;
}

CMD:accept(playerid, params[])
{
	if(IsPlayerConnected(playerid))
	{
        if(isnull(params))
		{
            Usage(playerid, "USAGE: /accept [name]");
            Info(playerid, "Names: faction, family, drag, frisk, inspect, job, reqloc, rob");
            return 1;
        }
		if(strcmp(params,"faction",true) == 0)
		{
            if(IsPlayerConnected(pData[playerid][pFacOffer]))
			{
                if(pData[playerid][pFacInvite] > 0)
				{
                    pData[playerid][pFaction] = pData[playerid][pFacInvite];
					pData[playerid][pFactionRank] = 1;
					Info(playerid, "Anda telah menerima invite faction dari %s", pData[pData[playerid][pFacOffer]][pName]);
					Info(pData[playerid][pFacOffer], "%s telah menerima invite faction yang anda tawari", pData[playerid][pName]);
					pData[playerid][pFacInvite] = 0;
					pData[playerid][pFacOffer] = -1;
				}
				else
				{
					Error(playerid, "Invalid faction id!");
					return 1;
				}
            }
            else
			{
                Error(playerid, "Tidak ada player yang menawari anda!");
                return 1;
            }
        }
		if(strcmp(params,"family",true) == 0)
		{
            if(IsPlayerConnected(pData[playerid][pFamOffer]))
			{
                if(pData[playerid][pFamInvite] > -1)
				{
                    pData[playerid][pFamily] = pData[playerid][pFamInvite];
					pData[playerid][pFamilyRank] = 1;
					Info(playerid, "Anda telah menerima invite family dari %s", pData[pData[playerid][pFamOffer]][pName]);
					Info(pData[playerid][pFamOffer], "%s telah menerima invite family yang anda tawari", pData[playerid][pName]);
					pData[playerid][pFamInvite] = 0;
					pData[playerid][pFamOffer] = -1;
				}
				else
				{
					Error(playerid, "Invalid family id!");
					return 1;
				}
            }
            else
			{
                Error(playerid, "Tidak ada player yang menawari anda!");
                return 1;
            }
        }
		else if(strcmp(params,"drag",true) == 0)
		{
			new dragby = GetPVarInt(playerid, "DragBy");
			if(dragby == INVALID_PLAYER_ID || dragby == playerid)
				return Error(playerid, "Player itu Disconnect.");

			if(!NearPlayer(playerid, dragby, 5.0))
				return Error(playerid, "Kamu harus didekat Player.");

			pData[playerid][pDragged] = 1;
			pData[playerid][pDraggedBy] = dragby;

			pData[playerid][pDragTimer] = SetTimerEx("DragUpdate", 1000, true, "ii", dragby, playerid);
			SendNearbyMessage(dragby, 30.0, COLOR_PURPLE, "* %s grabs %s and starts dragging them, (/undrag).", GetRPName(dragby), GetRPName(playerid));
			return true;
		}
		else if(strcmp(params,"frisk",true) == 0)
		{
			new otherid;
			if(pData[playerid][pFriskOffer] == INVALID_PLAYER_ID || !IsPlayerConnected(pData[playerid][pFriskOffer]))
				return Error(playerid, "Player tersebut belum masuk!");

			if(!NearPlayer(playerid, pData[playerid][pFriskOffer], 5.0))
				return Error(playerid, "Kamu harus didekat Player.");

			FriskInventory(pData[playerid][pFriskOffer], otherid, false);
			Servers(playerid, "Anda telah berhasil menaccept tawaran frisk kepada %s.", GetRPName(pData[playerid][pFriskOffer]));
			pData[playerid][pFriskOffer] = INVALID_PLAYER_ID;
		}
		else if(strcmp(params,"inspect",true) == 0)
		{
			new otherid;
			if(pData[playerid][pInsOffer] == INVALID_PLAYER_ID || !IsPlayerConnected(pData[playerid][pFriskOffer]))
				return Error(playerid, "Player tersebut belum masuk!");

			if(!NearPlayer(playerid, pData[playerid][pInsOffer], 5.0))
				return Error(playerid, "Kamu harus didekat Player.");

    		Health_Show(pData[playerid][pInsOffer], otherid);
			Servers(playerid, "Anda telah berhasil menaccept tawaran Inspect kepada %s.", GetRPName(pData[playerid][pInsOffer]));
			pData[playerid][pInsOffer] = INVALID_PLAYER_ID;
		}
		else if(strcmp(params,"job",true) == 0)
		{
			if(pData[playerid][pGetJob] > 0)
			{
				pData[playerid][pJob] = pData[playerid][pGetJob];
				Info(playerid, "Anda telah berhasil mendapatkan pekerjaan baru. gunakan /help untuk informasi.");
				pData[playerid][pGetJob] = 0;
				pData[playerid][pExitJob] = gettime() + (1 * 86400);
			}
			else if(pData[playerid][pGetJob2] > 0)
			{
				pData[playerid][pJob2] = pData[playerid][pGetJob2];
				Info(playerid, "Anda telah berhasil mendapatkan pekerjaan baru. gunakan /help untuk informasi.");
				pData[playerid][pGetJob2] = 0;
				pData[playerid][pExitJob] = gettime() + (1 * 86400);
			}
		}
		else if(strcmp(params,"reqloc",true) == 0)
		{
			if(pData[playerid][pLocOffer] == INVALID_PLAYER_ID || !IsPlayerConnected(pData[playerid][pLocOffer]))
				return Error(playerid, "Player tersebut belum masuk!");

			new Float:sX, Float:sY, Float:sZ;
			GetPlayerPos(playerid, sX, sY, sZ);
			SetPlayerCheckpoint(pData[playerid][pLocOffer], sX, sY, sZ, 5.0);
			Servers(playerid, "Anda telah berhasil menaccept tawaran Share Lokasi kepada %s.", GetRPName(pData[playerid][pLocOffer]));
			Servers(pData[playerid][pLocOffer], "Lokasi %s telah tertandai.", GetRPName(playerid));
			pData[playerid][pLocOffer] = INVALID_PLAYER_ID;
		}
		else if(strcmp(params,"rob",true) == 0)
		{
			if(pData[playerid][pRobOffer] == INVALID_PLAYER_ID || !IsPlayerConnected(pData[playerid][pRobOffer]))
				return Error(playerid, "Player tersebut belum masuk!");

			Servers(playerid, "Anda telah berhasil menaccept tawaran bergabung kedalam Robbery %s.", GetRPName(pData[playerid][pRobOffer]));
			Servers(pData[playerid][pRobOffer], "%s Menerima ajakan Robbing anda.", GetRPName(playerid));
			pData[playerid][pRobOffer] = INVALID_PLAYER_ID;
			pData[playerid][pMemberRob] = 1;
			pData[pData[playerid][pRobOffer]][pRobMember] += 1;
			RobMember += 1;
		}
	}
	return 1;
}

alias:deny("cancel")
CMD:deny(playerid, params[])
{

	if(IsPlayerConnected(playerid))
	{
        if(isnull(params))
		{
            Usage(playerid, "USAGE: /deny [name]");
            Info(playerid, "Names: faction, drag, frisk, inspect, job1, job2, reqloc, rob");
            return 1;
        }
		if(strcmp(params,"faction",true) == 0)
		{
            if(pData[playerid][pFacOffer] > -1)
			{
                if(pData[playerid][pFacInvite] > 0)
				{
					Info(playerid, "Anda telah menolak faction dari %s", GetRPName(pData[playerid][pFacOffer]));
					Info(pData[playerid][pFacOffer], "%s telah menolak invite faction yang anda tawari", GetRPName(playerid));
					pData[playerid][pFacInvite] = 0;
					pData[playerid][pFacOffer] = -1;
				}
				else
				{
					Error(playerid, "Invalid faction id!");
					return 1;
				}
            }
            else
			{
                Error(playerid, "Tidak ada player yang menawari anda!");
                return 1;
            }
        }
		else if(strcmp(params,"drag",true) == 0)
		{
			new dragby = GetPVarInt(playerid, "DragBy");
			if(dragby == INVALID_PLAYER_ID || dragby == playerid)
				return Error(playerid, "Player itu Disconnect.");

			Info(playerid, "Anda telah menolak drag.");
			Info(dragby, "Player telah menolak drag yang anda tawari.");

			DeletePVar(playerid, "DragBy");
			pData[playerid][pDragged] = 0;
			pData[playerid][pDraggedBy] = INVALID_PLAYER_ID;
			return 1;
		}
		else if(strcmp(params,"frisk",true) == 0)
		{
			if(pData[playerid][pFriskOffer] == INVALID_PLAYER_ID || !IsPlayerConnected(pData[playerid][pFriskOffer]))
				return Error(playerid, "Player tersebut belum masuk!");

			Info(playerid, "Anda telah menolak tawaran frisk kepada %s.", GetRPName(pData[playerid][pFriskOffer]));
			pData[playerid][pFriskOffer] = INVALID_PLAYER_ID;
			return 1;
		}
		else if(strcmp(params,"inspect",true) == 0)
		{
			if(pData[playerid][pInsOffer] == INVALID_PLAYER_ID || !IsPlayerConnected(pData[playerid][pInsOffer]))
				return Error(playerid, "Player tersebut belum masuk!");

			Info(playerid, "Anda telah menolak tawaran Inspect kepada %s.", GetRPName(pData[playerid][pInsOffer]));
			pData[playerid][pInsOffer] = INVALID_PLAYER_ID;
			return 1;
		}
		else if(strcmp(params,"job1",true) == 0)
		{
			if(pData[playerid][pJob] == 0) return Error(playerid, "Anda tidak memiliki job apapun.");
			if(pData[playerid][pJob] != 0)
			{
				pData[playerid][pJob] = 0;
				Info(playerid, "Anda berhasil keluar dari pekerjaan anda.");
				return 1;
			}
		}
		else if(strcmp(params,"job2",true) == 0)
		{
			if(pData[playerid][pJob2] == 0) return Error(playerid, "Anda tidak memiliki job apapun.");
			if(pData[playerid][pJob2] != 0)
			{
				pData[playerid][pJob2] = 0;
				Info(playerid, "Anda berhasil keluar dari pekerjaan anda.");
				return 1;
			}
		}
		else if(strcmp(params,"reqloc",true) == 0)
		{
			if(pData[playerid][pLocOffer] == INVALID_PLAYER_ID || !IsPlayerConnected(pData[playerid][pLocOffer]))
				return Error(playerid, "Player tersebut belum masuk!");

			Info(playerid, "Anda telah menolak tawaran Share Lokasi kepada %s.", GetRPName(pData[playerid][pLocOffer]));
			pData[playerid][pLocOffer] = INVALID_PLAYER_ID;
		}
		else if(strcmp(params,"rob",true) == 0)
		{
			if(pData[playerid][pRobOffer] == INVALID_PLAYER_ID || !IsPlayerConnected(pData[playerid][pRobOffer]))
				return Error(playerid, "Player tersebut belum masuk!");

			Info(playerid, "Anda telah menolak tawaran Rob kepada %s.", GetRPName(pData[playerid][pRobOffer]));
			pData[playerid][pRobOffer] = INVALID_PLAYER_ID;
		}
	}
	return 1;
}

CMD:use(playerid, params[])
{

	if(IsPlayerConnected(playerid))
	{
        if(isnull(params))
		{
            Usage(playerid, "USAGE: /use [name]");
            Info(playerid, "Names: boombox");
            return 1;
        }
		if(strcmp(params,"boombox",true) == 0)
		{
			if(pData[playerid][pBoombox] < 1)
				return Error(playerid, "You dont have boombox");

			new string[128], Float:BBCoord[4];
		    GetPlayerPos(playerid, BBCoord[0], BBCoord[1], BBCoord[2]);
		    GetPlayerFacingAngle(playerid, BBCoord[3]);
		    SetPVarFloat(playerid, "BBX", BBCoord[0]);
		    SetPVarFloat(playerid, "BBY", BBCoord[1]);
		    SetPVarFloat(playerid, "BBZ", BBCoord[2]);
		    BBCoord[0] += (2 * floatsin(-BBCoord[3], degrees));
		   	BBCoord[1] += (2 * floatcos(-BBCoord[3], degrees));
		   	BBCoord[2] -= 1.0;
			if(GetPVarInt(playerid, "PlacedBB")) return Error(playerid,  "Kamu Sudah Memasang Boombox");
			foreach(new i : Player)
			{
		 		if(GetPVarType(i, "PlacedBB"))
		   		{
		  			if(IsPlayerInRangeOfPoint(playerid, 30.0, GetPVarFloat(i, "BBX"), GetPVarFloat(i, "BBY"), GetPVarFloat(i, "BBZ")))
					{
		   				Error(playerid, "Kamu Tidak Dapat Memasang Boombox Disini, Karena Orang Sudah Lain Sudah Memasang Boombox Disini");
					    return 1;
					}
				}
			}
			SendNearbyMessage(playerid, 15, COLOR_PURPLE, "** %s Telah memasang Boombox.", GetRPName(playerid));
			SetPVarInt(playerid, "PlacedBB", CreateDynamicObject(2102, BBCoord[0], BBCoord[1], BBCoord[2], 0.0, 0.0, 0.0, .worldid = GetPlayerVirtualWorld(playerid), .interiorid = GetPlayerInterior(playerid)));
			format(string, sizeof(string), "Creator "WHITE_E"%s\n["LBLUE"/bbhelp for info"WHITE_E"]", GetRPName(playerid));
			SetPVarInt(playerid, "BBLabel", _:CreateDynamic3DTextLabel(string, COLOR_YELLOW, BBCoord[0], BBCoord[1], BBCoord[2]+0.6, 5, .worldid = GetPlayerVirtualWorld(playerid), .interiorid = GetPlayerInterior(playerid)));
			SetPVarInt(playerid, "BBArea", CreateDynamicSphere(BBCoord[0], BBCoord[1], BBCoord[2], 30.0, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid)));
			SetPVarInt(playerid, "BBInt", GetPlayerInterior(playerid));
			SetPVarInt(playerid, "BBVW", GetPlayerVirtualWorld(playerid));
			ApplyAnimation(playerid,"BOMBER","BOM_Plant",4.0,0,0,0,0,0);
		    ApplyAnimation(playerid,"BOMBER","BOM_Plant",4.0,0,0,0,0,0);
		}
	}
	return 1;
}

CMD:mask(playerid, params[])
{

	UseMask(playerid);
	return 1;
}

//Text and Chat Commands
CMD:try(playerid, params[])
{
	if(IsPlayerInRangeOfPoint(playerid, 50, 2184.32, -1023.32, 1018.68))
		return Error(playerid, "Anda tidak dapat melakukan ini jika sedang berada di OOC Zone");

    if(isnull(params))
        return Usage(playerid, "/try [action]");

	if(GetPVarType(playerid, "Caps")) UpperToLower(params);
    if(strlen(params) > 64)
	{
        SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, "* %s %.64s ..", GetRPName(playerid), params);
        SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, ".. %s, %s", params[64], (random(2) == 0) ? ("and success") : ("but fail"));
    }
    else {
        SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, "* %s %s, %s", GetRPName(playerid), params, (random(2) == 0) ? ("and success") : ("but fail"));
    }
	printf("[TRY] %s(%d) : %s", pData[playerid][pName], playerid, params);
    return 1;
}

CMD:ado(playerid, params[])
{
	if(IsPlayerInRangeOfPoint(playerid, 50, 2184.32, -1023.32, 1018.68))
		return Error(playerid, "Anda tidak dapat melakukan ini jika sedang berada di OOC Zone");

    new flyingtext[164], Float:x, Float:y, Float:z;

    if(isnull(params))
	{
        Usage(playerid, "/ado [text]");
		Info(playerid, "Use /ado off to disable or delete the ado tag.");
		return 1;
	}
    if(strlen(params) > 128)
        return Error(playerid, "Max text can only maximmum 128 characters.");

    if (!strcmp(params, "off", true))
    {
        if (!pData[playerid][pAdoActive])
            return Error(playerid, "You're not actived your 'ado' text.");

        if (IsValidDynamic3DTextLabel(pData[playerid][pAdoTag]))
            DestroyDynamic3DTextLabel(pData[playerid][pAdoTag]);

        Servers(playerid, "You're removed your ado text.");
        pData[playerid][pAdoActive] = false;
        return 1;
    }

    FixText(params);
    format(flyingtext, sizeof(flyingtext), "* %s *\n(( %s ))", GetRPName(playerid), params);

	if(GetPVarType(playerid, "Caps")) UpperToLower(params);
    if(strlen(params) > 64)
	{
        SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, "* [ADO]: %.64s ..", params);
        SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, ".. %s", params[64]);
    }
    else
	{
        SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, "* [ADO]: %s", params);
    }

    GetPlayerPos(playerid, x, y, z);
    if(pData[playerid][pAdoActive])
    {
        if (IsValidDynamic3DTextLabel(pData[playerid][pAdoTag]))
            UpdateDynamic3DTextLabelText(pData[playerid][pAdoTag], COLOR_PURPLE, flyingtext);
        else
            pData[playerid][pAdoTag] = CreateDynamic3DTextLabel(flyingtext, COLOR_PURPLE, x, y, z, 15, _, _, 1, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid));
    }
    else
    {
        pData[playerid][pAdoActive] = true;
        pData[playerid][pAdoTag] = CreateDynamic3DTextLabel(flyingtext, COLOR_PURPLE, x, y, z, 15, _, _, 1, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid));
    }
	printf("[ADO] %s(%d) : %s", pData[playerid][pName], playerid, params);
    return 1;
}

CMD:ab(playerid, params[])
{
	if(IsPlayerInRangeOfPoint(playerid, 50, 2184.32, -1023.32, 1018.68))
		return Error(playerid, "Anda tidak dapat melakukan ini jika sedang berada di OOC Zone");

    new flyingtext[164], Float:x, Float:y, Float:z;

    if(isnull(params))
	{
        Usage(playerid, "/ab [text]");
		Info(playerid, "Use /ab off to disable or delete the ado tag.");
		return 1;
	}
    if(strlen(params) > 128)
        return Error(playerid, "Max text can only maximmum 128 characters.");

    if (!strcmp(params, "off", true))
    {
        if (!pData[playerid][pBActive])
            return Error(playerid, "You're not actived your 'ab' text.");

        if (IsValidDynamic3DTextLabel(pData[playerid][pBTag]))
            DestroyDynamic3DTextLabel(pData[playerid][pBTag]);

        Servers(playerid, "You're removed your ab text.");
        pData[playerid][pBActive] = false;
        return 1;
    }

    FixText(params);
    format(flyingtext, sizeof(flyingtext), "* %s *\n(( OOC : %s ))", GetRPName(playerid), params);

	if(GetPVarType(playerid, "Caps")) UpperToLower(params);
    if(strlen(params) > 64)
	{
        SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, "* [AB]: %.64s ..", params);
        SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, ".. %s", params[64]);
    }
    else
	{
        SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, "* [AB]: %s", params);
    }

    GetPlayerPos(playerid, x, y, z);
    if(pData[playerid][pBActive])
    {
        if (IsValidDynamic3DTextLabel(pData[playerid][pBTag]))
            UpdateDynamic3DTextLabelText(pData[playerid][pBTag], COLOR_PURPLE, flyingtext);
        else
            pData[playerid][pBTag] = CreateDynamic3DTextLabel(flyingtext, COLOR_PURPLE, x, y, z, 15, _, _, 1, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid));
    }
    else
    {
        pData[playerid][pBActive] = true;
        pData[playerid][pBTag] = CreateDynamic3DTextLabel(flyingtext, COLOR_PURPLE, x, y, z, 15, _, _, 1, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid));
    }
	printf("[AB] %s(%d) : %s", pData[playerid][pName], playerid, params);
    return 1;
}

CMD:ame(playerid, params[])
{
	if(IsPlayerInRangeOfPoint(playerid, 50, 2184.32, -1023.32, 1018.68))
		return Error(playerid, "Anda tidak dapat melakukan ini jika sedang berada di OOC Zone");

    new flyingtext[164];

    if(isnull(params))
        return Usage(playerid, "/ame [action]");

    if(strlen(params) > 128)
        return Error(playerid, "Max action can only maximmum 128 characters.");

	if(GetPVarType(playerid, "Caps")) UpperToLower(params);
    format(flyingtext, sizeof(flyingtext), "* %s %s*", GetRPName(playerid), params);
    SetPlayerChatBubble(playerid, flyingtext, COLOR_PURPLE, 10.0, 10000);
	printf("[AME] %s(%d) : %s", pData[playerid][pName], playerid, params);
    return 1;
}

CMD:parasut(playerid, params[])
{
    GivePlayerWeapon(playerid, 46, 1); 
    return 1;
}

CMD:me(playerid, params[])
{
	if(IsPlayerInRangeOfPoint(playerid, 50, 2184.32, -1023.32, 1018.68))
		return Error(playerid, "Anda tidak dapat melakukan ini jika sedang berada di OOC Zone");

    if(isnull(params))
        return Usage(playerid, "/me [action]");

	if(GetPVarType(playerid, "Caps")) UpperToLower(params);
    if(strlen(params) > 64)
	{
        SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, "* %s %.64s ..", GetRPName(playerid), params);
        SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, ".. %s", params[64]);
    }
    else
	{
        SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, "* %s %s", GetRPName(playerid), params);
    }
	printf("[ME] %s(%d) : %s", pData[playerid][pName], playerid, params);
    return 1;
}

CMD:do(playerid, params[])
{
	if(IsPlayerInRangeOfPoint(playerid, 50, 2184.32, -1023.32, 1018.68))
		return Error(playerid, "Anda tidak dapat melakukan ini jika sedang berada di OOC Zone");

    if(isnull(params))
        return Usage(playerid, "/do [description]");

	if(GetPVarType(playerid, "Caps")) UpperToLower(params);
    if(strlen(params) > 64)
	{
        SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, "* %.64s ..", params);
        SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, ".. %s (( %s ))", params[64], GetRPName(playerid));
    }
    else
	{
        SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, "* %s (( %s ))", params, GetRPName(playerid));
    }
	printf("[DO] %s(%d) : %s", pData[playerid][pName], playerid, params);
    return 1;
}

CMD:whisper(playerid, params[])
{
	if(IsPlayerInRangeOfPoint(playerid, 50, 2184.32, -1023.32, 1018.68))
		return Error(playerid, "Anda tidak dapat melakukan ini jika sedang berada di OOC Zone");

	new text[128], otherid;
    if(sscanf(params, "us[128]", otherid, text))
        return Usage(playerid, "/(w)hisper [playerid/PartOfName] [text]");

    if(otherid == INVALID_PLAYER_ID || !NearPlayer(playerid, otherid, 5.0))
        return Error(playerid, "Player itu Disconnect or not near you.");

    if(otherid == playerid)
        return Error(playerid, "You can't whisper yourself.");

	if(GetPVarType(playerid, "Caps")) UpperToLower(params);
    if(strlen(text) > 64)
	{
        SendClientMessageEx(otherid, COLOR_YELLOW, "** Whisper from %s (%d): %.64s", GetRPName(playerid), playerid, text);
        SendClientMessageEx(otherid, COLOR_YELLOW, "...%s **", text[64]);

        SendClientMessageEx(playerid, COLOR_YELLOW, "** Whisper to %s (%d): %.64s", GetRPName(otherid), otherid, text);
        SendClientMessageEx(playerid, COLOR_YELLOW, "...%s **", text[64]);
    }
    else
	{
        SendClientMessageEx(otherid, COLOR_YELLOW, "** Whisper from %s (%d): %s **", GetRPName(playerid), playerid, text);
        SendClientMessageEx(playerid, COLOR_YELLOW, "** Whisper to %s (%d): %s **", GetRPName(otherid), otherid, text);
    }
    SendNearbyMessage(playerid, 10.0, COLOR_PURPLE, "* %s mutters something in %s's ear.", GetRPName(playerid), GetRPName(otherid));

	foreach(new i : Player) if((pData[i][pAdmin]) && pData[i][pSPY] > 0)
    {
        SendClientMessageEx(i, COLOR_YELLOW2, "[SPY Whisper] %s (%d) to %s (%d): %s", pData[playerid][pName], playerid, pData[otherid][pName], otherid, text);
    }
    return 1;
}

CMD:b(playerid, params[])
{
    if(pData[playerid][pInjured] != 0)
        return Error(playerid, "You cant do that in this time.");

    if(isnull(params))
        return Usage(playerid, "/b [local OOC]");

    if(pData[playerid][pAdminDuty] == 1)
    {
        if(strlen(params) > 124)
        {
            if(pData[playerid][pMaskOn] == 1)
            {
                new name[52];
                format(name, sizeof(name), "Mask %d", pData[playerid][pMaskID]);
                SendNearbyMessage(playerid, 20.0, COLOR_RED, "%s:"WHITE_E" (( %.64s ..",name, params);
                SendNearbyMessage(playerid, 20.0, COLOR_WHITE, ".. %s ))", params[124]);
            }
            else
            {
                SendNearbyMessage(playerid, 20.0, COLOR_RED, "%s:"WHITE_E" (( %.64s ..", GetRPName(playerid), params);
                SendNearbyMessage(playerid, 20.0, COLOR_WHITE, ".. %s ))", params[124]);
            }
        }
        else
        {
            if(pData[playerid][pMaskOn] == 1)
            {
                new name[52];
                format(name, sizeof(name), "Mask %d", pData[playerid][pMaskID]);
                SendNearbyMessage(playerid, 20.0, COLOR_RED, "%s:"WHITE_E" (( %s ))", name, params);
            }
            else
            {
                SendNearbyMessage(playerid, 20.0, COLOR_RED, "%s:"WHITE_E" (( %s ))", ReturnName2(playerid), params);
            }
            return 1;
        }
    }
	else
	{
		if(strlen(params) > 124)
		{
			SendNearbyMessage(playerid, 20.0, COLOR_WHITE, "%s :"WHITE_E" (( %.64s ))", GetRPName(playerid), params);
            SendNearbyMessage(playerid, 20.0, COLOR_WHITE, "%s", params[124]);
		}
		else
        {
		    SendNearbyMessage(playerid, 20.0, COLOR_WHITE, "%s :"WHITE_E" (( %s ))", GetRPName(playerid), params);
            return 1;
        }
	}
	new str[256];
	format(str,sizeof(str),"[OOC] %s: %s", GetRPName(playerid), params);
	SendDiscordMessage(2, str);
	return 1;
}

CMD:adssssss(playerid, params[])
{
	if(!IsPlayerInRangeOfPoint(playerid, 3.0, 2461.21, 2270.42, 91.67)) return Error(playerid, "You must in SANA Station!");
	if(pData[playerid][pPhone] == 0) return Error(playerid, "You dont have phone!");

	if(isnull(params))
	{
		Usage(playerid, "/ads [text] | 1 character pay $10");
		return 1;
	}
	if(strlen(params) >= 50 ) return Error(playerid, "Maximum character is 50 text." );
	new payout = strlen(params) * 10;
	if(GetMoney(playerid) < payout) return Error(playerid, "Not enough money.");

	TakeMoney(playerid, payout);
	SendClientMessageToAllEx(COLOR_ORANGE2, "[ADS] "GREEN_E"%s.", params);
	SendClientMessageToAllEx(COLOR_ORANGE2, "Contact Info: ["GREEN_E"%s"ORANGE_E2"] Ph: ["GREEN_E"%d"ORANGE_E2"] Bank Rek: ["GREEN_E"%d"ORANGE_E2"]", pData[playerid][pName], pData[playerid][pPhone], pData[playerid][pBankRek]);
	return 1;
}

CMD:inspect(playerid, params[])
{
    new String[500], giveplayerid;

    if(sscanf(params, "u", giveplayerid))
        return Usage(playerid, "/inspect [playerid/PartOfName]");

    if(giveplayerid == INVALID_PLAYER_ID)
        return Error(playerid, "Invalid playerid!");

    if(!NearPlayer(playerid, giveplayerid, 5.0)) return Error(playerid, "Invalid playerid!");

    format(String, sizeof(String), "INSPECT: {FF0000}%s {FFFFFF}want to inspect you, use the command {FFFF00}'/accept inspect' {FFFFFF}to give permission to inspect you", ReturnName2(playerid));
    SendClientMessageEx(giveplayerid, COLOR_ARWIN, String);
    format(String, sizeof(String), "INSPECT: {FFFFFF}You have submitted a request to inspect {FF0000}%s please wait.", ReturnName2(giveplayerid));
    SendClientMessageEx(playerid, COLOR_ARWIN, String);
    pData[giveplayerid][pInsOffer] = playerid;

    return 1;
}

CMD:dokterlokal(playerid, params[])
{
    if(pData[playerid][pInjured] == 0)
        return ErrorMsg(playerid, "Anda belum injured.");

	if(pData[playerid][pJail] > 0)
		return ErrorMsg(playerid, "Anda tidak dapat menggunakan ini saat diJail!");

	if(pData[playerid][pArrest] > 0)
		return ErrorMsg(playerid, "Kamu tidak dapat melakukan ini saat tertangkap polisi!");

	if(pData[playerid][pFaction] == 3 && pData[playerid][pOnDuty])
		return ErrorMsg(playerid, "Masih ada Medic di kota, gunakan ~y~H");

	if(Inventory_Count(playerid, "Money") < 499)
	    return ErrorMsg(playerid, "Anda tidak dapat melakukan ini karena uang tidak cukup");


	ShowProgressbar(playerid, "Reviving...", 1);
	SetTimerEx("mediclocal", 1000, false, "d", playerid);

	SendClientMessageToAllEx(COLOR_WHITE, "DokterLokal Info: "LIGHT_BLUE"%s Telah Menggunakan "RED_E"/dokterlokal", pData[playerid][pName]);

	return 1;
}