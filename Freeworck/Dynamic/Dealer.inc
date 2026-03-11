new ViewingMicksCarID[MAX_PLAYERS];
new ViewingMicksCar[MAX_PLAYERS];
new ViewDealer[MAX_PLAYERS];

new MicksVehicleData[34][2] =
{
    //motor
    {462, 3000}, //Faggio
    {586, 11500}, //Wayfarer    
    {461, 12000}, //PCJ-600
    {463, 14000}, //Freeway
    {468, 7500}, //Sanchez
    {521, 12500}, //FCR
    {581, 12000}, //BF-400
    //mobil
    {400, 28500}, //Landstalker
    {567, 28000}, //Savanna
    {536, 29000}, //Blade
    {534, 30000}, //Remington
    {412, 28200}, //Voodoo
    {445, 35450}, //Admiral
    {419, 28250}, //Esperanto
    {576, 32400}, //Tornado
    {426, 38500}, //Premier
    {436, 35750}, //Previon
    {466, 32250}, //Glendale
    {467, 33500}, //Oceanic
    {474, 34150}, //Hermes
    {475, 29750}, //Sabre
    {579, 38250}, //Huntley
    {421, 35800}, //Washington
    {602, 59650}, //Alpha
    {492, 34750}, //Greenwood
    {546, 38750}, //Intruder
    {526, 35200}, //Fortune
    {489, 43200}, //Rancher
    {405, 28750}, //Sentinel
    {580, 30500}, //Stafford
    {600, 33750},  //Picador
    {507, 36250}, //Elegant
    {560, 65650}, //Sultan
    {422, 25250} //Bobcat
};

new arr_dealer_truck[3][2] =
{
    {403, 24000}, 
    {514, 22000},
    {515, 20000}
};

new arr_dealer_boat[5][2] =
{
	{453, 6000},
    {446, 7000}, 
    {452, 73000},
    {454, 79000},
	{493, 84000}
};

stock ShowPlayerDealer(playerid, show = true)
{
	if(show)
	{
		forex(i, 27)
		{
			PlayerTextDrawShow(playerid, VEHCILEBUY[playerid][i]);
		}
		SelectTextDraw(playerid, COLOR_LBLUE);
	}
	else
	{
		forex(i, 27)
		{
			PlayerTextDrawHide(playerid, VEHCILEBUY[playerid][i]);
		}
		CancelSelectTextDraw(playerid);
	}
	return 1;
}


// Dialog:ViewCars(playerid, response, listitem, inputtext[])//Kang View
// {
//     new sgstr[400];
// 	if(response == 1)
// 	{

// 		SetPlayerVirtualWorldEx(playerid, (playerid + 1000));
// 		SetPlayerCameraPos(playerid, 2001.1915, -2027.3405, 19.8656);
// 		SetPlayerCameraLookAt(playerid, 2001.9618, -2027.9945, 19.8653);
// 		TogglePlayerControllable(playerid, 0);

// 		ViewingMicksCar[playerid] ++;
// 		if(ViewingMicksCar[playerid] >= sizeof(MicksVehicleData))
// 		{
// 			ViewingMicksCar[playerid] = 0;
// 		}

// 		format(sgstr, sizeof(sgstr), "Model Kendaraan: %s\nHarga: $%d\n\ntekan F6 atau /exit untuk keluar dari dealer", GetVehicleNameEx(MicksVehicleData[ViewingMicksCar[playerid]][0]), MicksVehicleData[ViewingMicksCar[playerid]][1]);

// 		if(ViewingMicksCarID[playerid] != INVALID_VEHICLE_ID)
// 			DestroyVehicle(ViewingMicksCarID[playerid]), ViewingMicksCarID[playerid] = INVALID_VEHICLE_ID;

// 		ViewingMicksCarID[playerid] = CreateVehicle(MicksVehicleData[ViewingMicksCar[playerid]][0], 2008.6487,-2034.8458,19.2831,0.6666, -1, -1, -1); //CarSelection

// 		SetVehicleVirtualWorld(ViewingMicksCarID[playerid], (playerid + 1000));

// 		Dialog_Show(playerid, ViewCars, DIALOG_STYLE_MSGBOX, ""LIGHTBLUE""SERVER_NAME""WHITE" - Dealer Kendaraan", sgstr, "Selanjutnya", "Beli");
// 	}

// 	else if(response == 0)
// 	{
// 		if(MicksVehicleData[ViewingMicksCar[playerid]][1] > GetMoney(playerid))
//         {
//             SendErrorTD(playerid, "Uang di dompet mu tidak cukup untuk membeli kendaran ini");

// 			if(ViewingMicksCarID[playerid] != INVALID_VEHICLE_ID)
// 				DestroyVehicle(ViewingMicksCarID[playerid]), ViewingMicksCarID[playerid] = INVALID_VEHICLE_ID;
// 			ViewingMicksCar[playerid] = -1;


// 			SetPlayerVirtualWorldEx(playerid, 0);
// 			SetCameraBehindPlayer(playerid);
// 			TogglePlayerControllable(playerid, 1);

// 			DeletePVar(playerid, "ViewingStock");
//             return 1;
//         }

// 		format(sgstr, sizeof(sgstr), "Kamu akan membeli kendaraan ini.\nApakah Kamu yakin?\n\nUntuk membelinya tekan 'Ya' atau tekan 'Tidak' untuk membatalkan.\n\nModel Kendaraan: %s\nHarga: $%d", GetVehicleNameEx(MicksVehicleData[ViewingMicksCar[playerid]][0]), MicksVehicleData[ViewingMicksCar[playerid]][1]);
// 		Dialog_Show(playerid, BuyCar, DIALOG_STYLE_MSGBOX, ""LIGHTBLUE""SERVER_NAME""WHITE" - Dealer Kendaraan", sgstr, "Ya", "Tidak");
// 	}
// 	return true;
// }

// Dialog:BuyCar(playerid, response, listitem, inputtext[])
// {
// 	if(response == 1) //Buy
// 	{
// 		new arrayPos = ViewingMicksCar[playerid];


// 		TakeMoney(playerid,MicksVehicleData[playerid][1], sprintf("Membeli mobil: %s dari dealer", GetVehicleNameEx(MicksVehicleData[arrayPos][0])));

// 		SetPlayerVirtualWorldEx(playerid, 0);
// 		SetCameraBehindPlayer(playerid);
// 		TogglePlayerControllable(playerid, 1);

//         Vehicle_Create(playerid, PlayerData[playerid][pID], MicksVehicleData[arrayPos][0], 1988.8501,-2062.3335,13.1619,88.6402, RandomEx(1, 100), RandomEx(1, 100), true);
// 		if(ViewingMicksCarID[playerid] != INVALID_VEHICLE_ID)
// 			DestroyVehicle(ViewingMicksCarID[playerid]), ViewingMicksCarID[playerid] = INVALID_VEHICLE_ID;
// 		DeletePVar(playerid, "ViewingStock");
// 		ViewingMicksCar[playerid] = -1;
// 	}
// 	else if(response == 0)  //Cancel
// 	{
// 		if(ViewingMicksCarID[playerid] != INVALID_VEHICLE_ID)
// 			DestroyVehicle(ViewingMicksCarID[playerid]), ViewingMicksCarID[playerid] = INVALID_VEHICLE_ID;
		
// 		ViewingMicksCar[playerid] = -1;

// 		SetPlayerVirtualWorldEx(playerid, 0);
// 		SetCameraBehindPlayer(playerid);
// 		TogglePlayerControllable(playerid, 1);

// 		DeletePVar(playerid, "ViewingStock");
// 	}
// 	return true;
// }

// Dialog:DIALOG_BUY_TRUCK(playerid, response, listitem, inputtext[])
// {
//     if(!response) return 1;
//     if(GetMoney(playerid) < arr_dealer_truck[listitem][1]) return SendErrorTD(playerid, "Uang kami tidak cukup untuk membeli truck");

//   	if(Vehicle_GetCount(playerid) >= 4 && PlayerData[playerid][pVIP] == 0)
// 		return SendErrorTD(playerid, "Kamu hanya dapat memiliki 4 kendaraan");

// 	if(Vehicle_GetCount(playerid) >= 5 && PlayerData[playerid][pVIP] == 1)
// 		return SendErrorTD(playerid, "Kamu hanya dapat memiliki 5 kendaraan");

// 	if(Vehicle_GetCount(playerid) >= 6 && PlayerData[playerid][pVIP] == 2)
// 		return SendErrorTD(playerid, "Kamu hanya dapat memiliki 6 kendaraan");

// 	if(Vehicle_GetCount(playerid) >= 7 && PlayerData[playerid][pVIP] == 3)
// 		return SendErrorTD(playerid, "Kamu hanya dapat memiliki 7 kendaraan");

//     TakeMoney(playerid, arr_dealer_truck[listitem][1], "Beli Truck");
//     Vehicle_Create(playerid, PlayerData[playerid][pID], arr_dealer_truck[listitem][0], 689.8582,1719.8461,8.0031,310.6157, RandomEx(1, 100), RandomEx(1, 100), true);
//     return 1;
// }

// Dialog:DIALOG_BUY_BOAT(playerid, response, listitem, inputtext[])
// {
//     if(!response) return 1;
//     if(GetMoney(playerid) < arr_dealer_boat[listitem][1]) return SendErrorTD(playerid, "Uang kami tidak cukup untuk membeli boat");

//     if(Vehicle_GetCount(playerid) >= 3 && PlayerData[playerid][pVIP] == 0)
// 		return SendErrorTD(playerid, "Target only can own 2 vehicle at the time.");

// 	if(Vehicle_GetCount(playerid) >= 4 && PlayerData[playerid][pVIP] == 1)
// 		return SendErrorTD(playerid, "Target only can own 3 vehicle at the time.");

// 	if(Vehicle_GetCount(playerid) >= 5 && PlayerData[playerid][pVIP] == 2)
// 		return SendErrorTD(playerid, "Target only can own 4 vehicle at the time.");

// 	if(Vehicle_GetCount(playerid) >= 6 && PlayerData[playerid][pVIP] == 3)
// 		return SendErrorTD(playerid, "Target only can own 5 vehicle at the time.");

//     TakeMoney(playerid, arr_dealer_boat[listitem][1], "Beli Boat");
//     Vehicle_Create(playerid, PlayerData[playerid][pID], arr_dealer_boat[listitem][0], 103.6599,-1840.4935,-0.1307,92.1328, RandomEx(1, 100), RandomEx(1, 100), true);
//     return 1;
// }