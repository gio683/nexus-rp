enum _:E_AREA_TYPE {
	STONE_AREA_INDEX
}

stock Register(playerid)
{
    forex(i, 55) 
    {
        PlayerTextDrawShow(playerid, RegisterPixel[playerid][i]);
    }
    SelectTextDraw(playerid, 461004191);
   	return 1;
}

stock pilihanspawn(playerid)
{
	pData[playerid][pSpawned] = 1;
    /*forex(i, 96) 
	{
		PlayerTextDrawShow(playerid, SpawnTd[playerid][i]);
		PlayerTextDrawHide(playerid, SpawnTd[playerid][74]);
		PlayerTextDrawHide(playerid, SpawnTd[playerid][75]);
	}	
	SelectTextDraw(playerid, COLOR_BLUE);*/
	forex(i, 42) PlayerTextDrawShow(playerid, CroireSpawn[playerid][i]);
	SelectTextDraw(playerid, -1);
    // new string[2000];
    // format(string, sizeof(string), "Titik Spawn\tDetail\tLokasi\n{ffffff}Bandara San Fiero\tAnda Akan Spawn Di Bandara CityStars\tSan Fiero International\n{ffffff}Dermaga San Fiero\tAnda Akan Spawn Di Dermaga San Fiero Nexus\tSan Fiero");
	// Dialog_Show(playerid, SPAWNDAY, DIALOG_STYLE_TABLIST_HEADERS, "Nexus {FFFFFF}- Pilih Lokasi Spawn", string, "Spawn", "Cancel");	
	return 1;
}

CreateCheckPointSphere()
{
	new strings[500];
	format(strings, sizeof(strings), "{BABABA}Tekan "LG_E" ALT {BABABA}Buy stress medication");
	CreateDynamic3DTextLabel(strings, COLOR_LBLUE, 1256.1146,-1280.8726,1061.1492, 5.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);

	format(strings, sizeof(strings), "{BABABA}Tekan "LG_E" ALT {BABABA}Sell Goods");
	CreateDynamic3DTextLabel(strings, COLOR_LBLUE,  -772.0991,2425.4258,157.1581, 5.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);

	CreateDynamicPickup(1080, 23, 1020.5152,-1953.6028,13.1335, -1);
  	format(strings, sizeof(strings), ""LG_E"ALT {ffffff}Take Car\n"LG_E"/SellPv {ffffff}Sell vehicle\n"LG_E"/BuyInsu {ffffff}Buy Insurance");
	CreateDynamic3DTextLabel(strings, COLOR_WHITE, 1020.5152,-1953.6028,13.1335, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	

	CreateDynamicPickup(1239, 23, 1126.0707,-2030.0176,-16.6710, -1);
	format(strings, sizeof(strings), "{FFFFFF}/newidcard - create new ID Card\n/newage - Change Birthday\n/sellhouse - sell your house\n/sellbisnis - sell your bisnis");
	CreateDynamic3DTextLabel(strings, COLOR_LBLUE, 1126.0707,-2030.0176,-16.6710, 3.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1); // ID Card

	CreateDynamicPickup(1080, 23, -53.8484,-1574.5654,2.2073, -1);
	format(strings, sizeof(strings), "{FFFFFF}/impound - To confiscate the vehicle");
	CreateDynamic3DTextLabel(strings, COLOR_LBLUE, -53.8484,-1574.5654,2.2073, 3.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1); // ID Card

	//robbank
	format(strings, sizeof(strings), "{BABABA}Tekan "LG_E" ALT {BABABA}To install c4");
	CreateDynamic3DTextLabel(strings, COLOR_LBLUE, 1435.2909,-980.8229,983.6462, 5.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
	format(strings, sizeof(strings), "{BABABA}Tekan "LG_E" ALT {BABABA}To Perform Hacking");
	CreateDynamic3DTextLabel(strings, COLOR_LBLUE, 1436.7318,-1001.1346,983.5264, 5.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
	format(strings, sizeof(strings), "{BABABA}Tekan "LG_E" ALT {BABABA}To Take Gold");
	CreateDynamic3DTextLabel(strings, COLOR_LBLUE, 1433.1854, -978.9148, 983.5342, 5.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
	format(strings, sizeof(strings), "{BABABA}Tekan "LG_E" ALT {BABABA}To Take Gold");
	CreateDynamic3DTextLabel(strings, COLOR_LBLUE, 1437.5697,-978.9531,983.5342, 5.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
	format(strings, sizeof(strings), "{BABABA}Tekan "LG_E" ALT {BABABA}To Take Gold");
	CreateDynamic3DTextLabel(strings, COLOR_LBLUE, 1435.4408,-965.3235,983.5342, 5.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
	

	// format(strings, sizeof(strings), "{BABABA}Tekan "LG_E" ALT {BABABA}Run slot");
	// CreateDynamic3DTextLabel(strings, COLOR_LBLUE, 1962.3385,1025.4390,992.4688, 5.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
	// format(strings, sizeof(strings), "{BABABA}Tekan "LG_E" ALT {BABABA}Run slot");
	// CreateDynamic3DTextLabel(strings, COLOR_LBLUE, 1958.0303,1025.3348,992.4688, 5.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
	// format(strings, sizeof(strings), "{BABABA}Tekan "LG_E" ALT {BABABA}Run slot");
	// CreateDynamic3DTextLabel(strings, COLOR_LBLUE, 1958.0219,1009.8270,992.4688, 5.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
	// format(strings, sizeof(strings), "{BABABA}Tekan "LG_E" ALT {BABABA}Run slot");
	// CreateDynamic3DTextLabel(strings, COLOR_LBLUE, 1962.3309,1009.8734,992.4688, 5.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);		

	//house system
  	format(strings, sizeof(strings), "{BABABA}Tekan "LG_E" ALT {BABABA}Lemari");
	CreateDynamic3DTextLabel(strings, COLOR_WHITE, 1816.1577,1408.2871,2022.4224, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1); //kosong

  	format(strings, sizeof(strings), "{BABABA}Tekan "LG_E" ALT {BABABA}Lemari");
	CreateDynamic3DTextLabel(strings, COLOR_WHITE, -2901.8762,2190.1040,27.7491, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1); //very small

  	format(strings, sizeof(strings), "{BABABA}Tekan "LG_E" ALT {BABABA}Lemari");
	CreateDynamic3DTextLabel(strings, COLOR_WHITE, 2501.1758,-1065.4625,1070.2188, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1); //high	

  	format(strings, sizeof(strings), "{BABABA}Tekan "LG_E" ALT {BABABA}Lemari");
	CreateDynamic3DTextLabel(strings, COLOR_WHITE, 2046.6123,1267.1412,-90.7281, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1); //medium

  	format(strings, sizeof(strings), "{BABABA}Tekan "LG_E" ALT {BABABA}Lemari");
	CreateDynamic3DTextLabel(strings, COLOR_WHITE, 910.8777,-1023.5876,16.0647, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1); //Small

  	// format(strings, sizeof(strings), "{BABABA}Tekan "LG_E" Y {BABABA}Lemari Senjata");
	// CreateDynamic3DTextLabel(strings, COLOR_WHITE, 1816.2446,1404.3403,2022.4224, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1); //kosong

  	// format(strings, sizeof(strings), "{BABABA}Tekan "LG_E" Y {BABABA}Lemari Senjata");
	// CreateDynamic3DTextLabel(strings, COLOR_WHITE, 2499.2063,-1065.4611,1070.2188, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1); //high

  	// format(strings, sizeof(strings), "{BABABA}Tekan "LG_E" Y {BABABA}Lemari Senjata");
	// CreateDynamic3DTextLabel(strings, COLOR_WHITE, 2045.5198,1267.1421,-90.7281, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);		

  	// format(strings, sizeof(strings), "{BABABA}Tekan "LG_E" Y {BABABA}Lemari Senjata");
	// CreateDynamic3DTextLabel(strings, COLOR_WHITE, -2906.4309,2189.5259,27.7491, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);

  	// format(strings, sizeof(strings), "{BABABA}Tekan "LG_E" Y {BABABA}Lemari Senjata");
	// CreateDynamic3DTextLabel(strings, COLOR_WHITE, 907.5393,-1023.2919,16.0647, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	

	return 1;
}	

new Float:Random_Insu[][] = {
    { 1017.9955,-1940.8490,12.6681,270.9539 },
    { 1028.1190,-1940.6801,12.6684,270.9594 },
    { 1035.2827,-1941.5085,12.6677,180.3994 },
    { 1035.3369,-1949.3805,12.6688,180.3813 }
};

stock ShowSpec(playerid)
{
    forex(txd, 19)
    {
        PlayerTextDrawHide(playerid, SpecGrand[playerid][txd]);
    }	
	return 1;
}

stock HideSpec(playerid)
{
    forex(txd, 19)
    {
        PlayerTextDrawHide(playerid, SpecGrand[playerid][txd]);
    }	
	return 1;
}

stock ShowGrandPom(playerid)
{
	TextDrawShowForPlayer(playerid, XenoPom[0]);
	TextDrawShowForPlayer(playerid, XenoPom[1]);
	TextDrawShowForPlayer(playerid, XenoPom[2]);
	TextDrawShowForPlayer(playerid, XenoPom[3]);
	TextDrawShowForPlayer(playerid, XenoPom[4]);
	TextDrawShowForPlayer(playerid, XenoPom[5]);
	TextDrawShowForPlayer(playerid, XenoPom[6]);
	TextDrawShowForPlayer(playerid, XenoPom[7]);
	TextDrawShowForPlayer(playerid, XenoPom[8]);
	TextDrawShowForPlayer(playerid, XenoPom[9]);
	TextDrawShowForPlayer(playerid, XenoPom[10]);
	TextDrawShowForPlayer(playerid, XenoPom[11]);
	TextDrawShowForPlayer(playerid, XenoPom[12]);
	TextDrawShowForPlayer(playerid, XenoPom[13]);
	TextDrawShowForPlayer(playerid, XenoPom[14]);
	TextDrawShowForPlayer(playerid, XenoPom[15]);
	TextDrawShowForPlayer(playerid, XenoPom[16]);
	TextDrawShowForPlayer(playerid, XenoPom[17]);
	TextDrawShowForPlayer(playerid, XenoPom[18]);
	TextDrawShowForPlayer(playerid, XenoPom[19]);
	TextDrawShowForPlayer(playerid, XenoPom[20]);
	TextDrawShowForPlayer(playerid, XenoPom[21]);
	TextDrawShowForPlayer(playerid, BeliFuel);
	TextDrawShowForPlayer(playerid, Input);
	TextDrawShowForPlayer(playerid, CloseTD);
	PlayerTextDrawShow(playerid, XenoPomTD[playerid][0]);
	PlayerTextDrawShow(playerid, XenoPomTD[playerid][1]);
	PlayerTextDrawShow(playerid, XenoPomTD[playerid][2]);
	PlayerTextDrawShow(playerid, XenoPomTD[playerid][3]);
	PlayerTextDrawShow(playerid, XenoPomTD[playerid][4]);
	PlayerTextDrawShow(playerid, XenoPomTD[playerid][5]);
	SelectTextDraw(playerid, COLOR_BLUE);
	return 1;
}

stock HideGrandPom(playerid)
{
	TextDrawHideForPlayer(playerid, XenoPom[0]);
	TextDrawHideForPlayer(playerid, XenoPom[1]);
	TextDrawHideForPlayer(playerid, XenoPom[2]);
	TextDrawHideForPlayer(playerid, XenoPom[3]);
	TextDrawHideForPlayer(playerid, XenoPom[4]);
	TextDrawHideForPlayer(playerid, XenoPom[5]);
	TextDrawHideForPlayer(playerid, XenoPom[6]);
	TextDrawHideForPlayer(playerid, XenoPom[7]);
	TextDrawHideForPlayer(playerid, XenoPom[8]);
	TextDrawHideForPlayer(playerid, XenoPom[9]);
	TextDrawHideForPlayer(playerid, XenoPom[10]);
	TextDrawHideForPlayer(playerid, XenoPom[11]);
	TextDrawHideForPlayer(playerid, XenoPom[12]);
	TextDrawHideForPlayer(playerid, XenoPom[13]);
	TextDrawHideForPlayer(playerid, XenoPom[14]);
	TextDrawHideForPlayer(playerid, XenoPom[15]);
	TextDrawHideForPlayer(playerid, XenoPom[16]);
	TextDrawHideForPlayer(playerid, XenoPom[17]);
	TextDrawHideForPlayer(playerid, XenoPom[18]);
	TextDrawHideForPlayer(playerid, XenoPom[19]);
	TextDrawHideForPlayer(playerid, XenoPom[20]);
	TextDrawHideForPlayer(playerid, XenoPom[21]);
	TextDrawHideForPlayer(playerid, BeliFuel);
	TextDrawHideForPlayer(playerid, Input);
	TextDrawHideForPlayer(playerid, CloseTD);
	PlayerTextDrawHide(playerid, XenoPomTD[playerid][0]);
	PlayerTextDrawHide(playerid, XenoPomTD[playerid][1]);
	PlayerTextDrawHide(playerid, XenoPomTD[playerid][2]);
	PlayerTextDrawHide(playerid, XenoPomTD[playerid][3]);
	PlayerTextDrawHide(playerid, XenoPomTD[playerid][4]);
	PlayerTextDrawHide(playerid, XenoPomTD[playerid][5]);
	CancelSelectTextDraw(playerid);
	return 1;
}

stock HideRadial(playerid)
{
    forex(txd, 55)
    {
        PlayerTextDrawHide(playerid, RadialTD[playerid][txd]);
    }	
}

stock ShowRadial(playerid)
{
    forex(txd, 55)
    {
        PlayerTextDrawShow(playerid, RadialTD[playerid][txd]);
    }
	SelectTextDraw(playerid, COLOR_BLUE);
}

stock HideRadialVehicle(playerid)
{
    forex(txd, 30)
    {
        PlayerTextDrawHide(playerid, RadialMenu2[playerid][txd]);
    }	
}

stock ShowRadialVehicle(playerid)
{
	new vehicleid;
	if(IsPlayerInAnyVehicle(playerid))
	{
		vehicleid = GetPlayerVehicleID(playerid);
	}
	else
	{
		vehicleid = GetNearestVehicle2(playerid);
	}

	if(vehicleid == INVALID_VEHICLE_ID)
	{
 		Error(playerid, "Invalid Vehicle ID");	
	}

    forex(txd, 30)
    {
        PlayerTextDrawShow(playerid, RadialMenu2[playerid][txd]);
    }
	SelectTextDraw(playerid, COLOR_BLUE);
	return 1;
}

stock ShowphonemenuLock(playerid)
{
    forex(i, 68) 
	{
		PlayerTextDrawShow(playerid, PHONRBAR[playerid][i]);
	}
}

stock Showphonw(playerid)
{
    if(Inventory_Count(playerid, "Phone 15 Max") < 1) return ErrorMsg(playerid, "Anda tidak memiliki Phone 15 Max");
    if(pData[playerid][pArrest] == 1 || pData[playerid][pJail] == 1 || pData[playerid][pInjured] == 1 || pData[playerid][pCuffed] == 1) return ErrorMsg(playerid, "You are doing something, please wait");
    SetPlayerChatBubble(playerid,"> Membuka Handphone..",COLOR_PURPLE,30.0,10000);
	PlayerTextDrawShow(playerid, ButtonHidup[playerid]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][23]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][24]);	
	SelectTextDraw(playerid, COLOR_LBLUE);    	
    if(pData[playerid][pUsePhone] == 0)
    {   	
        ShowHpMatiLayar(playerid);
    }        
    else if(pData[playerid][pUsePhone] == 1)
    {  
	    forex(a, 68) 
		{
			PlayerTextDrawShow(playerid, PHONRBAR[playerid][a]);
		}
    }
    if(IsPlayerInAnyVehicle(playerid))
    {
        SetPlayerAttachedObject(playerid, 3, 18866, 6, 0.0795, 0.015, 0.0295, 180.0, 118.8998, 0.0);
    }
    else
    {
        ApplyAnimation(playerid, "ped", "Jetpack_Idle", 4.1, 1, 1, 1, 1, 1, 1);
        SetPlayerAttachedObject(playerid, 3, 18866, 5, 0.074999, 0.010998, -0.026000, -125.400001, -49.700000, -38.500000, 1.299999, 1.200000, 1.000000);
    }     			
	return 1;
}

stock ShowHpMauMatikan(playerid)
{
    forex(aa, 39) 
	{
		PlayerTextDrawShow(playerid, MatikanHp[playerid][aa]);
	}	
	HidephoneMatikanAll(playerid);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][0]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][1]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][2]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][3]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][4]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][5]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][6]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][7]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][8]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][9]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][10]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][11]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][12]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][13]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][14]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][15]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][16]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][17]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][18]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][19]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][20]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][21]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][22]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][23]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][24]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][25]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][26]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][27]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][28]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][29]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][30]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][31]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][32]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][33]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][34]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][35]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][36]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][37]);
	PlayerTextDrawShow(playerid, MatikanHp[playerid][38]);
}

stock ShowHpMatiLayar(playerid)
{
    forex(aa, 23) 
	{
		PlayerTextDrawShow(playerid, LayarMati[playerid][aa]);
	}	
	PlayerTextDrawShow(playerid, LayarMati[playerid][0]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][1]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][2]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][3]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][4]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][5]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][6]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][7]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][8]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][9]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][10]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][11]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][12]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][13]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][14]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][15]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][16]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][17]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][18]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][19]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][20]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][21]);
	PlayerTextDrawShow(playerid, LayarMati[playerid][22]);
}

stock ShowHpX(playerid)
{
    forex(aa, 45) 
	{
		PlayerTextDrawShow(playerid, XHP[playerid][aa]);
	}	
    forex(i, 68) 
	{
		PlayerTextDrawHide(playerid, PHONRBAR[playerid][i]);
	}
	PlayerTextDrawShow(playerid, XHP[playerid][0]);
	PlayerTextDrawShow(playerid, XHP[playerid][1]);
	PlayerTextDrawShow(playerid, XHP[playerid][2]);
	PlayerTextDrawShow(playerid, XHP[playerid][3]);
	PlayerTextDrawShow(playerid, XHP[playerid][4]);
	PlayerTextDrawShow(playerid, XHP[playerid][5]);
	PlayerTextDrawShow(playerid, XHP[playerid][6]);
	PlayerTextDrawShow(playerid, XHP[playerid][7]);
	PlayerTextDrawShow(playerid, XHP[playerid][8]);
	PlayerTextDrawShow(playerid, XHP[playerid][9]);
	PlayerTextDrawShow(playerid, XHP[playerid][10]);
	PlayerTextDrawShow(playerid, XHP[playerid][11]);
	PlayerTextDrawShow(playerid, XHP[playerid][12]);
	PlayerTextDrawShow(playerid, XHP[playerid][13]);
	PlayerTextDrawShow(playerid, XHP[playerid][14]);
	PlayerTextDrawShow(playerid, XHP[playerid][15]);
	PlayerTextDrawShow(playerid, XHP[playerid][16]);
	PlayerTextDrawShow(playerid, XHP[playerid][17]);
	PlayerTextDrawShow(playerid, XHP[playerid][18]);
	PlayerTextDrawShow(playerid, XHP[playerid][19]);
	PlayerTextDrawShow(playerid, XHP[playerid][20]);
	PlayerTextDrawShow(playerid, XHP[playerid][21]);
	PlayerTextDrawShow(playerid, XHP[playerid][22]);
	PlayerTextDrawShow(playerid, XHP[playerid][23]);
	PlayerTextDrawShow(playerid, XHP[playerid][24]);
	PlayerTextDrawShow(playerid, XHP[playerid][25]);
	PlayerTextDrawShow(playerid, XHP[playerid][26]);
	PlayerTextDrawShow(playerid, XHP[playerid][27]);
	PlayerTextDrawShow(playerid, XHP[playerid][28]);
	PlayerTextDrawShow(playerid, XHP[playerid][29]);
	PlayerTextDrawShow(playerid, XHP[playerid][30]);
	PlayerTextDrawShow(playerid, XHP[playerid][31]);
	PlayerTextDrawShow(playerid, XHP[playerid][32]);
	PlayerTextDrawShow(playerid, XHP[playerid][33]);
	PlayerTextDrawShow(playerid, XHP[playerid][34]);
	PlayerTextDrawShow(playerid, XHP[playerid][35]);
	PlayerTextDrawShow(playerid, XHP[playerid][36]);
	PlayerTextDrawShow(playerid, XHP[playerid][37]);
	PlayerTextDrawShow(playerid, XHP[playerid][38]);
	PlayerTextDrawShow(playerid, XHP[playerid][39]);
	PlayerTextDrawShow(playerid, XHP[playerid][40]);
	PlayerTextDrawShow(playerid, XHP[playerid][41]);
	PlayerTextDrawShow(playerid, XHP[playerid][42]);
	PlayerTextDrawShow(playerid, XHP[playerid][43]);
	PlayerTextDrawShow(playerid, XHP[playerid][44]);	
}

stock ShowHpBank(playerid)
{
    forex(aa, 49) 
	{
		PlayerTextDrawShow(playerid, BankHp[playerid][aa]);
	}	
    forex(i, 68) 
	{
		PlayerTextDrawHide(playerid, PHONRBAR[playerid][i]);
	}
	PlayerTextDrawShow(playerid, BankHp[playerid][0]);
	PlayerTextDrawShow(playerid, BankHp[playerid][1]);
	PlayerTextDrawShow(playerid, BankHp[playerid][2]);
	PlayerTextDrawShow(playerid, BankHp[playerid][3]);
	PlayerTextDrawShow(playerid, BankHp[playerid][4]);
	PlayerTextDrawShow(playerid, BankHp[playerid][5]);
	PlayerTextDrawShow(playerid, BankHp[playerid][6]);
	PlayerTextDrawShow(playerid, BankHp[playerid][7]);
	PlayerTextDrawShow(playerid, BankHp[playerid][8]);
	PlayerTextDrawShow(playerid, BankHp[playerid][9]);
	PlayerTextDrawShow(playerid, BankHp[playerid][10]);
	PlayerTextDrawShow(playerid, BankHp[playerid][11]);
	PlayerTextDrawShow(playerid, BankHp[playerid][12]);
	PlayerTextDrawShow(playerid, BankHp[playerid][13]);
	PlayerTextDrawShow(playerid, BankHp[playerid][14]);
	PlayerTextDrawShow(playerid, BankHp[playerid][15]);
	PlayerTextDrawShow(playerid, BankHp[playerid][16]);
	PlayerTextDrawShow(playerid, BankHp[playerid][17]);
	PlayerTextDrawShow(playerid, BankHp[playerid][18]);
	PlayerTextDrawShow(playerid, BankHp[playerid][19]);
	PlayerTextDrawShow(playerid, BankHp[playerid][20]);
	PlayerTextDrawShow(playerid, BankHp[playerid][21]);
	PlayerTextDrawShow(playerid, BankHp[playerid][22]);
	PlayerTextDrawShow(playerid, BankHp[playerid][23]);
	PlayerTextDrawShow(playerid, BankHp[playerid][24]);
	PlayerTextDrawShow(playerid, BankHp[playerid][25]);
	PlayerTextDrawShow(playerid, BankHp[playerid][26]);
	PlayerTextDrawShow(playerid, BankHp[playerid][27]);
	PlayerTextDrawShow(playerid, BankHp[playerid][28]);
	PlayerTextDrawShow(playerid, BankHp[playerid][29]);
	PlayerTextDrawShow(playerid, BankHp[playerid][30]);
	PlayerTextDrawShow(playerid, BankHp[playerid][31]);
	PlayerTextDrawShow(playerid, BankHp[playerid][32]);
	PlayerTextDrawShow(playerid, BankHp[playerid][33]);
	PlayerTextDrawShow(playerid, BankHp[playerid][34]);
	PlayerTextDrawShow(playerid, BankHp[playerid][35]);
	PlayerTextDrawShow(playerid, BankHp[playerid][36]);
	PlayerTextDrawShow(playerid, BankHp[playerid][37]);
	PlayerTextDrawShow(playerid, BankHp[playerid][38]);
	PlayerTextDrawShow(playerid, BankHp[playerid][39]);
	PlayerTextDrawShow(playerid, BankHp[playerid][40]);
	PlayerTextDrawShow(playerid, BankHp[playerid][41]);
	PlayerTextDrawShow(playerid, BankHp[playerid][42]);
	PlayerTextDrawShow(playerid, BankHp[playerid][43]);
	PlayerTextDrawShow(playerid, BankHp[playerid][44]);	 
	PlayerTextDrawShow(playerid, BankHp[playerid][45]);
	PlayerTextDrawShow(playerid, BankHp[playerid][46]);
	PlayerTextDrawShow(playerid, BankHp[playerid][47]);
	PlayerTextDrawShow(playerid, BankHp[playerid][48]);
}

stock ShowHpMaxim(playerid)
{
    forex(aa, 55) 
	{
		PlayerTextDrawShow(playerid, MaximHp[playerid][aa]);
	}	
    forex(i, 68) 
	{
		PlayerTextDrawHide(playerid, PHONRBAR[playerid][i]);
	}
	PlayerTextDrawShow(playerid, MaximHp[playerid][0]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][1]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][2]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][3]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][4]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][5]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][6]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][7]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][8]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][9]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][10]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][11]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][12]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][13]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][14]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][15]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][16]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][17]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][18]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][19]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][20]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][21]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][22]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][23]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][24]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][25]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][26]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][27]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][28]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][29]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][30]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][31]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][32]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][33]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][34]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][35]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][36]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][37]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][38]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][39]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][40]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][41]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][42]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][43]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][44]);	 
	PlayerTextDrawShow(playerid, MaximHp[playerid][45]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][46]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][47]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][48]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][49]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][50]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][51]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][52]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][53]);
	PlayerTextDrawShow(playerid, MaximHp[playerid][54]);
}

stock ShowHpStats(playerid)
{
    forex(aa, 69) 
	{
		PlayerTextDrawShow(playerid, StatsPhone[playerid][aa]);
	}	
    forex(i, 68) 
	{
		PlayerTextDrawHide(playerid, PHONRBAR[playerid][i]);
	}
	PlayerTextDrawShow(playerid, StatsPhone[playerid][0]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][1]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][2]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][3]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][4]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][5]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][6]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][7]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][8]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][9]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][10]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][11]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][12]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][13]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][14]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][15]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][16]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][17]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][18]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][19]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][20]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][21]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][22]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][23]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][24]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][25]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][26]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][27]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][28]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][29]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][30]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][31]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][32]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][33]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][34]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][35]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][36]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][37]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][38]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][39]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][40]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][41]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][42]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][43]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][44]);	 
	PlayerTextDrawShow(playerid, StatsPhone[playerid][45]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][46]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][47]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][48]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][49]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][50]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][51]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][52]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][53]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][54]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][55]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][56]);	
	PlayerTextDrawShow(playerid, StatsPhone[playerid][57]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][58]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][59]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][60]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][61]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][62]);	
	PlayerTextDrawShow(playerid, StatsPhone[playerid][63]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][64]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][65]);
	PlayerTextDrawShow(playerid, StatsPhone[playerid][66]);	
	PlayerTextDrawShow(playerid, StatsPhone[playerid][67]);	
	PlayerTextDrawShow(playerid, StatsPhone[playerid][68]);	
}

stock ShowHpSpotify(playerid)
{
    forex(aa, 50) 
	{
		PlayerTextDrawShow(playerid, SpotyfHp[playerid][aa]);
	}	
    forex(i, 68) 
	{
		PlayerTextDrawHide(playerid, PHONRBAR[playerid][i]);
	}
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][0]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][1]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][2]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][3]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][4]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][5]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][6]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][7]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][8]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][9]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][10]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][11]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][12]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][13]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][14]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][15]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][16]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][17]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][18]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][19]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][20]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][21]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][22]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][23]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][24]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][25]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][26]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][27]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][28]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][29]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][30]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][31]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][32]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][33]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][34]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][35]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][36]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][37]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][38]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][39]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][40]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][41]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][42]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][43]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][44]);	 
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][45]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][46]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][47]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][48]);
	PlayerTextDrawShow(playerid, SpotyfHp[playerid][49]);
}

stock ShowHpKontak(playerid)
{
    forex(aa, 41) 
	{
		PlayerTextDrawShow(playerid, KontakHp[playerid][aa]);
	}	
    forex(i, 68) 
	{
		PlayerTextDrawHide(playerid, PHONRBAR[playerid][i]);
	}
	PlayerTextDrawShow(playerid, KontakHp[playerid][0]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][1]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][2]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][3]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][4]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][5]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][6]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][7]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][8]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][9]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][10]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][11]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][12]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][13]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][14]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][15]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][16]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][17]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][18]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][19]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][20]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][21]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][22]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][23]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][24]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][25]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][26]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][27]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][28]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][29]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][30]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][31]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][32]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][33]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][34]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][35]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][36]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][37]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][38]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][39]);
	PlayerTextDrawShow(playerid, KontakHp[playerid][40]);
}


stock HideHpMatikan(playerid)
{
    forex(aa, 39) 
	{
		PlayerTextDrawHide(playerid, MatikanHp[playerid][aa]);
	}	
    forex(a, 68) 
	{
		PlayerTextDrawShow(playerid, PHONRBAR[playerid][a]);
	}	
}

stock HideHpLayarMati(playerid)
{
    forex(aa, 23) 
	{
		PlayerTextDrawHide(playerid, LayarMati[playerid][aa]);
	}	
    forex(a, 29) 
    {
        PlayerTextDrawShow(playerid, LoadingHp[playerid][a]);
    } 
    PlayerTextDrawShow(playerid, LoadingHp[playerid][0]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][1]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][2]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][3]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][4]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][5]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][6]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][7]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][8]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][9]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][10]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][11]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][12]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][13]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][14]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][15]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][16]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][17]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][18]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][19]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][20]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][21]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][22]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][23]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][24]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][25]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][26]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][27]);
    PlayerTextDrawShow(playerid, LoadingHp[playerid][28]);  
    forex(aa, 68) 
    {
        PlayerTextDrawHide(playerid, PHONRBAR[playerid][aa]);
    }	
}

stock HideHpX(playerid)
{
    forex(aa, 45) 
	{
		PlayerTextDrawHide(playerid, XHP[playerid][aa]);
	}	
    forex(a, 68) 
	{
		PlayerTextDrawShow(playerid, PHONRBAR[playerid][a]);
	}	
}

stock HideHpKontak(playerid)
{
    forex(aa, 41) 
	{
		PlayerTextDrawHide(playerid, KontakHp[playerid][aa]);
	}	
    forex(a, 68) 
	{
		PlayerTextDrawShow(playerid, PHONRBAR[playerid][a]);
	}	
}

stock HideHpBank(playerid)
{
    forex(aa, 49) 
	{
		PlayerTextDrawHide(playerid, BankHp[playerid][aa]);
	}	
    forex(a, 68) 
	{
		PlayerTextDrawShow(playerid, PHONRBAR[playerid][a]);
	}	
}

stock HideHpMaxim(playerid)
{
    forex(aa, 55) 
	{
		PlayerTextDrawHide(playerid, MaximHp[playerid][aa]);
	}	
    forex(a, 68) 
	{
		PlayerTextDrawShow(playerid, PHONRBAR[playerid][a]);
	}	
}

stock HideHpspotyf(playerid)
{
    forex(aa, 50) 
	{
		PlayerTextDrawHide(playerid, SpotyfHp[playerid][aa]);
	}	
    forex(a, 68) 
	{
		PlayerTextDrawShow(playerid, PHONRBAR[playerid][a]);
	}	
}

stock HideHpStats(playerid)
{
    forex(aa, 69) 
	{
		PlayerTextDrawHide(playerid, StatsPhone[playerid][aa]);
	}	
    forex(a, 68) 
	{
		PlayerTextDrawShow(playerid, PHONRBAR[playerid][a]);
	}	
}

stock HidephonemenuLock(playerid)
{
    forex(i, 68) 
	{
		PlayerTextDrawHide(playerid, PHONRBAR[playerid][i]);
	}  
	PlayerTextDrawHide(playerid, ButtonHidup[playerid]);  
	PlayerTextDrawHide(playerid, MatikanHp[playerid][23]);
	PlayerTextDrawHide(playerid, MatikanHp[playerid][24]);		
}

stock HidephonemenuLockAll(playerid)
{
    forex(i, 68) 
	{
		PlayerTextDrawHide(playerid, PHONRBAR[playerid][i]);
	} 
    forex(aa, 50) 
	{
		PlayerTextDrawHide(playerid, SpotyfHp[playerid][aa]);
	}	
    forex(aa, 55) 
	{
		PlayerTextDrawHide(playerid, MaximHp[playerid][aa]);
	}
    forex(aa, 49) 
	{
		PlayerTextDrawHide(playerid, BankHp[playerid][aa]);
	}
    forex(aa, 41) 
	{
		PlayerTextDrawHide(playerid, KontakHp[playerid][aa]);
	}
    forex(aa, 45) 
	{
		PlayerTextDrawHide(playerid, XHP[playerid][aa]);
	}					
    forex(a, 69) 
	{
		PlayerTextDrawHide(playerid, StatsPhone[playerid][a]);
	}	
    forex(aa, 39) 
	{
		PlayerTextDrawHide(playerid, MatikanHp[playerid][aa]);
	}		
    forex(aa, 23) 
	{
		PlayerTextDrawHide(playerid, LayarMati[playerid][aa]);
	}	
	PlayerTextDrawHide(playerid, ButtonHidup[playerid]);  
	PlayerTextDrawHide(playerid, MatikanHp[playerid][23]);
	PlayerTextDrawHide(playerid, MatikanHp[playerid][24]);		   	
}

stock HideCall(playerid)
{
    forex(i, 52) 
    {
        PlayerTextDrawHide(playerid, SaatTelepon[playerid][i]);
    }	
	forex(ii, 56) 
    {
        PlayerTextDrawHide(playerid, PanggilanMasuk[playerid][ii]);
    }   
    HidephoneMatikanAll(playerid); 
}


stock HidephoneMatikanAll(playerid)
{
    forex(i, 68) 
	{
		PlayerTextDrawHide(playerid, PHONRBAR[playerid][i]);
	} 
    forex(aa, 50) 
	{
		PlayerTextDrawHide(playerid, SpotyfHp[playerid][aa]);
	}	
    forex(aa, 55) 
	{
		PlayerTextDrawHide(playerid, MaximHp[playerid][aa]);
	}
    forex(aa, 49) 
	{
		PlayerTextDrawHide(playerid, BankHp[playerid][aa]);
	}
    forex(aa, 41) 
	{
		PlayerTextDrawHide(playerid, KontakHp[playerid][aa]);
	}
    forex(aa, 45) 
	{
		PlayerTextDrawHide(playerid, XHP[playerid][aa]);
	}					
    forex(a, 69) 
	{
		PlayerTextDrawHide(playerid, StatsPhone[playerid][a]);
	}	  	
}

stock ShowCharter(playerid)
{
    forex(i, 36) 
    {
        PlayerTextDrawHide(playerid, LoginUi[playerid][i]);
    }	
    forex(i, 36) 
    {
        PlayerTextDrawShow(playerid, LoginUi[playerid][i]);
    }
}

stock HideCharater(playerid)
{
	pData[playerid][pSpawned] = 1;
    forex(i, 36) 
    {
        PlayerTextDrawHide(playerid, LoginUi[playerid][i]);
    }
}

new const sapdwar[] =
{
	1,
    2,
    3,
    4,
    5,
    6,
    7,
    8,
    14,
    15,
    16,
    17,
    18,
    19,
    20,
    21,
    22,
    23,
    24,
    25,
    26,
    27,
    28,
    29,
    30,
    32,
    33,
    34,
    35,
    36,
    37,
    42,
    43,
    44,
    45,
    46,
    47,
    48,
    49,
    50,
    51,
    52,
    57,
    58,
    59,
    60,
    61,
    62,
    66,
    68,
    72,
    73,
    78,
    79,
    80,
    81,
    82,
    83,
    84,
    94,
    95,
    96,
    97,
    98,
    99,
    100,
    101,
    111,
    112,
    113,
    117,
    118,
    119,
    120,
    121,
    122,
    123,
    124,
    125,
    126,
    127,
    128,
    132,
    133,
    135,
    136,
    137,
    142,
    143,
    144,
    146,
    147,
    153,
    154,
    155,
    156,
    158,
    159,
    160,
    161,
    162,
    168,
    170,
    171,
    176,
    177,
    179,
    180,
    181,
    182,
    183,
    184,
    185,
    186,
    187,
    188,
    189,
    190,
    200,
    202,
    203,
    204,
    206,
    208,
    209,
    210,
    212,
    213,
    217,
    220,
    221,
    223,
    228,
    229,
    230,
    235,
    236,
    239,
    240,
    241,
    242,
    247,
    248,
    249,
    250,
    253,
    254,
    255,
    258,
    259,
    260,
    261,
    262,
    268,
    272,
    273,
    289,
    290,
    291,
    292,
    293,
    294,
    295,
    296,
    297,
    299
};

new const sapdfemale[] =
{
	9,
    10,
    11,
    12,
    13,
    31,
    38,
    39,
    40,
    41,
    53,
    54,
    55,
    56,
    63,
    64,
    65,
    69,
    75,
    76,
    77,
    85,
    88,
    89,
    90,
    91,
    92,
    93,
    129,
    130,
    131,
    138,
    140,
    141,
    145,
    148,
    150,
    151,
    152,
    157,
    169,
    178,
    190,
    191,
    192,
    193,
    194,
    195,
    196,
    197,
    198,
    199,
    201,
    205,
    207,
    211,
    214,
    215,
    216,
    219,
    224,
    225,
    226,
    231,
    232,
    233,
    237,
    238,
    243,
    244,
    245,
    246,
    251,
    256,
    257,
    263,
    298
};

new const sapdmaleunfifrom[] =
{
	281,
	282,
	283,
	284,
	285,	
	288,
	311
};	

new const sapdfemaleunforim[] =
{
	306,
	307
};

new const samdmale[]  =
{
	275,
	276,	
	70
};

new const samdfemale[] =
{
	308,
	150
};

new const loungemale[] =
{
	155,
	167,
	168,
	171,
	189,
	209

};

new const loungefemale[] =
{
	172,
	194,
	205

};

new const MekanikMale[] = 
{
	42,
	50,
	8,
	121
};

new const MekanikFemale[] =
{
	41,
	69
};

new const ModShop[] =
{
	1000,
	1001,
	1002,
	1003,
	1004,
	1005,
	1006,
	1007,
	1011,
	1012,
	1014,
	1015,
	1016,
	1017,
	1030,
	1031,
	1036,
	1039,
	1040,
	1041,
	1047,
	1048,
	1049,
	1050,
	1051,
	1052,
	1056,
	1057,
	1058,
	1060,
	1062,
	1063,
	1116,
	1115,
	1138,
	1139,
	1140,
	1141,
	1146,
	1147,
	1148,
	1149,
	1150,
	1151,
	1152,
	1153,
	1154,
	1155,
	1156,
	1157,
	1158,
	1159,
	1160,
	1161,
	1162,
	1163,
	1164,
	1165,
	1166,
	1167,
	1168,
	1169,
	1170,
	1171,
	1172,
	1173,
	1174,
	1175,
	1176,
	1177,
	1178,
	1179,
	1185,
	1188,
	1025,
	1066,
	1065,
	19314,
	1013,
	1024,
	1028,
	1032,
	1033,
	1034,
	1035,
	1038,
	1099,
	1042,
	1046,
	1053,
	1054,
	1055,
	1061,
	1067,
	1068,
	1088,
	1091,
	1101,
	1106,
	1109,
	1110,
	1121,
	1122,
	1123,
	1124,
	1125,
	1128,
	1130,
	1131,
	1080,
	1142,
	1143,
	1144,
	1145,
	1111,
	1112,
	1100,
	1019,
	1104,
	1018,
	18659,
	19310,
	19311,
	19309,
	19308,
	19419,
	19797,
	19917,
	18694
};

stock speddo1(playerid)
{
	for(new i = 0; i < 16; i++)
	{
		TextDrawShowForPlayer(playerid, SPEDONEW[i]);
	}
	for(new i = 0; i < 4; i++)
	{
		PlayerTextDrawShow(playerid, SPEDONEWTD[playerid][i]);
	}
	return 1;
}


stock SpeedHideAll(playerid)
{		
	for(new i = 0; i < 16; i++)
	{
		TextDrawHideForPlayer(playerid, SPEDONEW[i]);
	}
	for(new i = 0; i < 4; i++)
	{
		PlayerTextDrawHide(playerid, SPEDONEWTD[playerid][i]);
	}
	return 1;	
}

stock ShowHbeAll(playerid)
{
    if(AccountData[playerid][pHBEMode] == 1 && AccountData[playerid][IsLoggedIn] == true)
    {
        forex(i, 21)
        {
            TextDrawShowForPlayer(playerid, HBETAX[i]);
        }  
		forex(i, 5)
        {
            PlayerTextDrawShow(playerid, HBETAXTD[playerid][i]);
        }
		if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
		{	
			speddo1(playerid);
		}
		pData[playerid][pShowHbe] = 1;
    }
	return 1;
}

stock HideAllHbe(playerid)
{
    if(AccountData[playerid][pHBEMode] == 1 && AccountData[playerid][IsLoggedIn] == true)
    {	  
		forex(i, 21)
        {
            TextDrawHideForPlayer(playerid, HBETAX[i]);
        }  
		forex(i, 5)
        {
            PlayerTextDrawHide(playerid, HBETAXTD[playerid][i]);
        }
		SpeedHideAll(playerid);
		pData[playerid][pShowHbe] = 0;         	
    }
	return 1;	
}

Function:ShowFleeca(playerid)
{
	for(new i = 0; i < 94; i++)
	{
		PlayerTextDrawShow(playerid, FleecaBigGrand[playerid][i]);
	}
	SelectTextDraw(playerid, COLOR_BLUE); 
    return 1;
}