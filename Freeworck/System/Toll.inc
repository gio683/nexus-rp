new PayTolls[16][2], PaytollCloseTimer[16];
new Float:PaytollPos[16][3] =
{
    {615.0630,342.4164,18.6735}, // pos toll 1
    {428.7189,598.5307,18.6272}, // pos toll 2
    {-16.7537,-1376.7476,10.6601}, // pos toll 3
    {633.0460,-1192.0665,17.8735}, // pos toll 4
    {-85.2728,-902.1095,16.7238}, // pos toll 5
    {-90.0530,-930.0700,19.1087}, // pos toll 6
    {-968.9327,-366.6066,35.8655}, // pos toll 7
    {-964.6702,-312.0375,36.0805}, // pos toll 8
    {-142.0502,477.0621,11.7827}, // pos toll 9
    {-193.2263,260.3406,11.7824}, // pos toll 10
    {34.4117,-1537.8259,4.8936}, // pos toll 11
    {69.1335,-1525.3595,4.5825}, // pos toll 12
    {1740.3113,541.8391,26.5455}, // pos toll 13
    {1729.7839,545.0874,26.5563}, // pos toll 14
    {1738.9103,508.6534,28.3956}, // pos toll 15
    {1749.2650,505.2724,28.3838} // pos toll 16
};

CreatePointToll()
{
	//toll
	PayTolls[0][0] = 0;
	PayTolls[1][0] = 0;
	PayTolls[2][0] = 0;
	PayTolls[3][0] = 0;
	PayTolls[4][0] = 0;
	PayTolls[5][0] = 0;
	PayTolls[6][0] = 0;
	PayTolls[7][0] = 0;
	PayTolls[8][0] = 0;
	PayTolls[9][0] = 0;
	PayTolls[10][0] = 0;
	PayTolls[11][0] = 0;
	PayTolls[12][0] = 0;
	PayTolls[13][0] = 0;
	PayTolls[14][0] = 0;
	PayTolls[15][0] = 0;

	//Toll Booth Stuff
	PayTolls[0][0] = CreateDynamicObject(968, 616.3015, 347.9776, 19.0661, 0.0000, 89.8240, 212.7331); // Montgomery Toll Gate LS - LV Close //4
	PayTolls[1][0] = CreateDynamicObject(968, 427.992675, 592.523193, 19.127010, 0.000000, 90.000000, 33.000000, -1, -1, -1, 150.00, 150.00); // Montgomery Toll Gate LV - LS Close
	PayTolls[2][0] = CreateDynamicObject(968, -16.239044, -1370.635864, 11.060753, 0.000000, 90.099945, -51.899940, -1, -1, -1, 150.00, 150.00); // Flint Highway Toll Gate Close
	PayTolls[3][0] = CreateDynamicObject(968, 627.044494, -1189.777465, 18.744855, 2.499995, 90.100013, 28.900007, -1, -1, -1, 150.00, 150.00); //\\\ Rodeo Highway Toll Gate Close
	PayTolls[4][0] = CreateDynamicObject(968, -83.661506, -907.613281, 17.512802, 8.086462, 88.583740, 148.810119, -1, -1, -1, 150.00, 150.00); //\\\ Toll Gate BB - Flint Close
	PayTolls[5][0] = CreateDynamicObject(968, -91.693466, -923.621093, 18.964569, -3.399996, 89.499969, -28.700000, -1, -1, -1, 150.00, 150.00);//\\\ Toll Gate Flint - BB Close
	PayTolls[6][0] = CreateDynamicObject(968, -970.785217, -362.517425, 36.443572, 0.000000, 90.499977, -10.599987, -1, -1, -1, 150.00, 150.00); //\\\ Toll Gate SF - Trucker Close
	PayTolls[7][0] = CreateDynamicObject(968, -962.756347, -317.946746, 36.463520, -0.091982, 89.291534, 166.200073, -1, -1, -1, 150.00, 150.00);// \\\ Toll Gate Trucker - SF Close
	PayTolls[8][0] = CreateDynamicObject(968, -140.9890, 471.1980, 12.1639, 0.0000, 90.5740, -195.7573);  //\\\ Blueberry Toll Gate LV - LS Close //2
	PayTolls[9][0] = CreateDynamicObject(968, -194.4296, 265.9064, 12.1430, 0.0000, 90.3501, -16.6769); //\\\ Blueberry Toll Gate LS - LV Close //3
	PayTolls[10][0] = CreateDynamicObject(968, 40.372421, -1535.357177, 5.346676, 0.000000, 88.699897, -99.899986, -1, -1, -1, 150.00, 150.00);// \\\ Toll Gate Flint - SMB Close
	PayTolls[11][0] = CreateDynamicObject(968, 63.2587, -1528.2726, 5.1144, 0.0000, 89.0000, 84.0000);  //\\\ Toll Gate SMB - Flint Close // 1
	PayTolls[12][0] = CreateDynamicObject(968, 1742.4866, 535.5326, 27.3165, 0.0000, 90.2236, -200.0647);  // Toll Gate LV - LS Gate 1 Close //6
	PayTolls[13][0] = CreateDynamicObject(968, 1731.5570, 538.8299, 27.2964, 0.0000, 89.8706, -200.1294);  //\\\ Toll Gate LV - LS Gate 2 Close //5
	PayTolls[14][0] = CreateDynamicObject(968, 1736.177856, 514.039062, 28.620672, 0.000000, 90.299949, -18.000019, -1, -1, -1, 150.00, 150.00); // \\\ Toll Gate LS - LV Gate 1 Close
	PayTolls[15][0] = CreateDynamicObject(968, 1747.502563, 511.063842, 28.621076, 0.000000, 89.499916, -18.000019, -1, -1, -1, 150.00, 150.00); //\\\ Toll Gate LS - LV Gate 2 Close	
}

stock QualifiesForFreeToll(playerid)
{
	if(pData[playerid][pFaction] == 1 || pData[playerid][pFaction] == 2 || pData[playerid][pFaction] == 3)
	{
		if(AccountData[playerid][pOnDuty])
		{
			return true;
		}
	}
	return false;
}

stock OpenGateToll(playerid)
{
	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "Kamu belum login.");

	new vehicleid = GetPlayerVehicleID(playerid);
	new trailer = IsATruck(vehicleid);

	new Float:rot[3];

	for(new pt = 0; pt < sizeof(PaytollPos); pt++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 7.0, PaytollPos[pt][0], PaytollPos[pt][1], PaytollPos[pt][2])) // RC-BC 1
		{
			new Float:pos[3];
			GetDynamicObjectPos(PayTolls[pt][0], pos[0], pos[1], pos[2]);
			GetDynamicObjectRot(PayTolls[pt][0], rot[0], rot[1], rot[2]);
			if(vehicleid == 0) return ErrorMsg(playerid, "Hanya kendaraan yang harus membayar toll.");
			if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return ErrorMsg(playerid, "Hanya pengemudi yang bisa membayar toll.");
			if(PayTolls[pt][1] == 1) return ErrorMsg(playerid, "Gerbang tol sudah terbuka.");

			if(trailer > 0)
			{
				if(GetMoney(playerid) < 10) return ErrorMsg(playerid, "Kamu tidak punya cukup uang to pay the toll. ($10)");
				TakeMoney(playerid, -10);
				SendCustomMessage(playerid, "Toll Gates", ""GREEN"$10"WHITE" | Welcome to "YELLOW"%s"WHITE" Please Drive Safely. [Trailer/towing fee was $5]", GetLocation(PaytollPos[pt][0], PaytollPos[pt][1], PaytollPos[pt][2]));
			}
			else
			{
				if(!QualifiesForFreeToll(playerid))
				{
					if(GetMoney(playerid) < 5) return ErrorMsg(playerid, "Kamu tidak punya cukup uang to pay the toll. ($5)");
					TakeMoney(playerid, 5);
					SendCustomMessage(playerid, "Toll Gates", "Welcome to "YELLOW"%s"WHITE" Please Drive Safely. ", GetLocation(PaytollPos[pt][0], PaytollPos[pt][1], PaytollPos[pt][2]));
				}
				else
				{
					SendCustomMessage(playerid, "Toll Gates", "Welcome to "YELLOW"%s"WHITE" Please Drive Safely. ", GetLocation(PaytollPos[pt][0], PaytollPos[pt][1], PaytollPos[pt][2]));
				}
			}
			MoveDynamicObject(PayTolls[pt][0], pos[0], pos[1], pos[2]+0.001, 0.0005, rot[0], 0.0, rot[2]);
			PayTolls[pt][1] = 1;
			PaytollCloseTimer[pt] = SetTimerEx("CloseTollGate", 4000, false, "df", pt, 90.0);
		}
	}
	return 1;
}
Function:CloseTollGate(objectid, Float:rotty)
{
	new Float:pos[3], Float:rot[3];
	GetDynamicObjectPos(PayTolls[objectid][0], pos[0], pos[1], pos[2]);
	GetDynamicObjectRot(PayTolls[objectid][0], rot[0], rot[1], rot[2]);
	MoveDynamicObject(PayTolls[objectid][0], pos[0], pos[1], pos[2]-0.001, 0.0005, rot[0], rotty, rot[2]);
	PayTolls[objectid][1] = 0;
	return true;
}
