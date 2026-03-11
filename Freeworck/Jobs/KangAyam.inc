#include <YSI\y_hooks>
CreateCheckPointTukangAyam()
{
	new str[150];
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Ambil Ayam");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -2090.9690,-2427.4111,30.6722, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Ambil Ayam");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -2089.6389,-2425.5234,30.6722, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Ambil Ayam");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -2088.2913,-2423.6482,30.6722, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Ambil Ayam");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -2086.9387,-2421.7048,30.6722, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Ambil Ayam");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -2085.4993,-2419.6348,30.6722, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Ambil Ayam");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -2084.2012,-2417.8049,30.6712, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);			

  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Cuci Ayam");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -2072.7849,-2436.6892,30.6722, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);

  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Potong Ayam");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -2084.4988,-2430.5623,30.6722, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Potong Ayam");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -2080.9436,-2433.2085,30.6722, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Potong Ayam");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -2086.3445,-2433.0464,30.6722, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Potong Ayam");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -2082.9480,-2435.5737,30.6722, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Potong Ayam");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -2088.4565,-2435.9622,30.6722, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);	
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Potong Ayam");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -2085.0366,-2438.5068,30.6722, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);							

  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Kemas Ayam");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -2060.9822,-2439.8237,30.6712, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Kemas Ayam");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -2062.3196,-2441.6174,30.6712, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Kemas Ayam");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -2063.8164,-2443.6084,30.6712, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
  	format(str, sizeof(str), ""LG_E"[ALT] {ffffff}Kemas Ayam");
	CreateDynamic3DTextLabel(str, COLOR_WHITE, -2065.4377,-2445.7554,30.6662, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);			
}

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
    if(newkeys & KEY_WALK)
    {
        //AYAM
        if(IsPlayerInRangeOfPoint(playerid, 2, -2090.9690,-2427.4111,30.6722))
        {
            if(AccountData[playerid][pKangAyam] == 0)
            {
                AccountData[playerid][pKangAyam] += 1;
                callcmd::ambilayamdaysamp(playerid, "");
            }        	
        }
        else  if(IsPlayerInRangeOfPoint(playerid, 2, -2089.6389,-2425.5234,30.6722))
        {
            if(AccountData[playerid][pKangAyam] == 1)
            {
                AccountData[playerid][pKangAyam] += 1;
                callcmd::ambilayamdaysamp(playerid, "");
            } 
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2088.2913,-2423.6482,30.6722))
        {
            if(AccountData[playerid][pKangAyam] == 2)
            {
                AccountData[playerid][pKangAyam] += 1;
                callcmd::ambilayamdaysamp(playerid, "");
            } 
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2086.9387,-2421.7048,30.6722))
        {
            if(AccountData[playerid][pKangAyam] == 3)
            {
                AccountData[playerid][pKangAyam] += 1;
                callcmd::ambilayamdaysamp(playerid, "");
            } 
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2085.4993,-2419.6348,30.6722))
        {
            if(AccountData[playerid][pKangAyam] == 4)
            {
                AccountData[playerid][pKangAyam] += 1;
                callcmd::ambilayamdaysamp(playerid, "");
            } 
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2084.2012,-2417.8049,30.6712))
        {
            if(AccountData[playerid][pKangAyam] == 5)
            {
                AccountData[playerid][pKangAyam] = 0;
                callcmd::ambilayamdaysamp(playerid, "");
                Info(playerid, "Kembali ke tempat sebelum mulai agar melakukan lagi");
            } 
        }                 
  
        else if(IsPlayerInRangeOfPoint(playerid, 2.5, -2072.7849,-2436.6892,30.6722))
        {
            return callcmd::cuciayamday(playerid, "");
        }

        else if(IsPlayerInRangeOfPoint(playerid, 2, -2084.4988,-2430.5623,30.6722))
        {
            return callcmd::potongayamdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2080.9436,-2433.2085,30.6722))
        {
            return callcmd::potongayamdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2086.3445,-2433.0464,30.6722))
        {
            return callcmd::potongayamdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2082.9480,-2435.5737,30.6722))
        {
            return callcmd::potongayamdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2088.4565,-2435.9622,30.6722))
        {
            return callcmd::potongayamdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2085.0366,-2438.5068,30.6722))
        {
            return callcmd::potongayamdaysamp(playerid, "");
        }

        else if(IsPlayerInRangeOfPoint(playerid, 2, -2060.9822,-2439.8237,30.6712))
        {
            return callcmd::packingayamdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2062.3196,-2441.6174,30.6712))
        {
            return callcmd::packingayamdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2063.8164,-2443.6084,30.6712))
        {
            return callcmd::packingayamdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2065.4377,-2445.7554,30.6662))
        {
            return callcmd::packingayamdaysamp(playerid, "");
        } 
    }
    return 1;
}

CMD:ambilayamdaysamp(playerid, params[])
{
	if(pData[playerid][pBladder] > 95) return ErrorMsg(playerid, "Anda Sedang Stress.");
    if(Inventory_Count(playerid, "Ayam Hidup") == 100) return Error(playerid, "Kamu tidak ambil Ayam Hidup lagi (Max:100)");
    if(pData[playerid][pProgress] == 0)
    {
        ShowProgressbar(playerid, "Mengambil Ayam", 6);
        SetTimerEx("getchicken", 6000, false, "d", playerid); 
        ApplyAnimation(playerid, "BOMBER", "BOM_Plant", 4.1, 0, 0, 0, 0, 0, 1);
    }    
    return 1;
}

Function:getchicken(playerid)
{
    if(IsPlayerConnected(playerid))
	{
		new rand = RandomEx(1,4);
	    if(rand == 1)
	    {
	        InfoMsg(playerid, "Anda gagal mendapatkan ayam, coba lagi.");
			pData[playerid][pEnergy] -= 1;	
		}
		else if(rand == 2)
		{
		    SuccesMsg(playerid, "Anda telah mengambil Ayam Hidup.");
		  	Inventory_Add(playerid, "Ayam Hidup", 16776, 1);
			pData[playerid][pEnergy] -= 1;
			pData[playerid][pBladder] += 1;	
		}
		else if(rand == 3)
		{
		    SuccesMsg(playerid, "Anda telah mengambil Ayam Hidup.");
		  	Inventory_Add(playerid, "Ayam Hidup", 16776, 1);
			pData[playerid][pEnergy] -= 1;
				
		}
		else if(rand == 4)
		{
		    InfoMsg(playerid, "Anda gagal mendapatkan ayam, coba lagi.");
			pData[playerid][pEnergy] -= 1;
				
		}
	}
	return 1;
}

CMD:potongayamdaysamp(playerid, params[])
{
	if(GetPlayerWeapon(playerid) != WEAPON_KNIFE) return Error(playerid, "Anda butuh Pisau.");
	if(pData[playerid][pBladder] > 95) return ErrorMsg(playerid, "Anda Sedang Stress.");	
    if(Inventory_Count(playerid, "Ayam Hidup") < 1) return Error(playerid, "Kamu tidak memiliki Ayam Hidup (Min:1)");
    if(Inventory_Count(playerid, "Ayam Potong") == 200) return Error(playerid, "Anda sudah membawa Ayam Potong lagi (Max:200)");
    if(pData[playerid][pProgress] == 0)
    {
        ShowProgressbar(playerid, "Memotong Ayam", 7);
        ApplyAnimation(playerid,"INT_HOUSE","wash_up",4.1, 1, 0, 0, 0, 0,1);
        SetTimerEx("frychicken", 7000, false, "dd", playerid); 
        SetPlayerArmedWeapon(playerid, 	WEAPON_KNIFE);
    }   
    return 1;
}

Function:frychicken(playerid)
{
	SuccesMsg(playerid, "Anda telah berhasil Memotong.");
  	Inventory_Add(playerid, "Ayam Potong", 2806, 5);
  	Inventory_Add(playerid, "Wool", 19274, RandomEx(1,5));
  	Inventory_Remove(playerid, "Ayam Hidup", 1);
    pData[playerid][pEnergy] -= 1;	
    return 1;
}

CMD:cuciayamday(playerid, params[])
{
	if(pData[playerid][pBladder] > 95) return ErrorMsg(playerid, "Anda Sedang Stress.");	
    if(Inventory_Count(playerid, "Ayam Potong") < 4) return Error(playerid, "Kamu tidak memiliki Ayam Potong (Min:5)");
    if(Inventory_Count(playerid, "Ayam Cuci") == 150) return Error(playerid, "Kamu tidak ambil Ayam Cuci lagi (Max:150)");
    if(pData[playerid][pProgress] == 0)
    {
        ShowProgressbar(playerid, "Cuci Ayam", 10);
        SetTimerEx("cucichicken", 10000, false, "dd", playerid); 
        ApplyAnimation(playerid,"INT_HOUSE","wash_up",4.1, 1, 0, 0, 0, 0,1);
    }    
    return 1;
}

Function:cucichicken(playerid)
{
	SuccesMsg(playerid, "Anda telah berhasil memcuci Ayam.");
  	Inventory_Add(playerid, "Ayam Cuci", 2805, 5);
  	Inventory_Remove(playerid, "Ayam Potong", 5);
    pData[playerid][pEnergy] -= 1;
    return 1;
}

CMD:packingayamdaysamp(playerid, params[])
{
	if(pData[playerid][pBladder] > 95) return ErrorMsg(playerid, "Anda Sedang Stress.");	
    if(Inventory_Count(playerid, "Ayam Cuci") < 1) return Error(playerid, "Kamu tidak memiliki Ayam Cuci (Min:1)");
    if(Inventory_Count(playerid, "Ayam Kemas") == 200) return Error(playerid, "Kamu tidak ambil Ayam Kemas lagi (Max:200)");
    if(pData[playerid][pProgress] == 0)
    {
        SetTimerEx("packingchicken", 10000, false, "dd", playerid); 
        ShowProgressbar(playerid, "Membungkus Ayam", 10);
        ApplyAnimation(playerid,"INT_HOUSE","wash_up",4.1, 1, 0, 0, 0, 0,1);
    }
    return 1;
}

Function:packingchicken(playerid)
{
	SuccesMsg(playerid, "Anda telah berhasil membungkus Ayam Potong.");
  	Inventory_Add(playerid, "Ayam Kemas", 2768, 1);
  	Inventory_Remove(playerid, "Ayam Cuci", 3);
    pData[playerid][pEnergy] -= 1;
    return 1;
}