#include <YSI\y_hooks>
stock CreateRecyclerLabel()
{
	// DAUR ULANG
    Create3DTextLabel(""LG_E"[ALT]{FFFFFF} Daur Ulang", -1, 26.5372, 1372.1495, 9.1719, 15.0, 0, 0);	
    Create3DTextLabel(""LG_E"[ALT]{FFFFFF} Daur Ulang", -1, 26.6328, 1384.8903, 9.1719, 15.0, 0, 0);	
    Create3DTextLabel(""LG_E"[ALT]{FFFFFF} Daur Ulang", -1, 26.6388, 1345.7849, 9.1719, 15.0, 0, 0);
	Create3DTextLabel(""LG_E"[ALT]{FFFFFF} Daur Ulang", -1, 26.6867, 1359.7604, 9.1719, 15.0, 0, 0);	  	   
    Recycler_Vars[daurulang][0] = CreateDynamicSphere(26.5372, 1372.1495, 9.1719, 1.2);
    Recycler_Vars[daurulang][1] = CreateDynamicSphere(26.6328, 1384.8903, 9.1719, 1.2);
    Recycler_Vars[daurulang][2] = CreateDynamicSphere(26.6388, 1345.7849, 9.1719, 1.2);
	Recycler_Vars[daurulang][3] = CreateDynamicSphere(26.6867, 1359.7604, 9.1719, 1.2);	
}

hook OnGameModeInit()
{
    CreateRecyclerLabel();
    return 1;
}

hook OnPlayerConnect(playerid)
{
	for(new BOX = 0; BOX < 6; BOX++)
	{
		AreaBOX[playerid][BOX] = 0;
	}
	for(new SOR = 0; SOR < 4; SOR++)
	{
		AreaSOR[playerid][SOR] = 0;
	}
	return 1;
}

function RecyclerAttached(playerid)
{
	SetPlayerAttachedObject(playerid, 0, 2912, 1,  0.223999, 0.209000, -0.023000,  -93.099914, 7.100001, 97.200004,  0.585000, 0.654999, 0.595000);
	//ApplyAnimation(playerid, "CARRY", "crry_prtial", 4.1, 1, 1, 1, 1, 1);
	SetPlayerSpecialAction(playerid, SPECIAL_ACTION_CARRY);
	return 1;
}

function Sortir(playerid)
{
	pData[playerid][pTakebox] -= 1;
	Inventory_Add(playerid, "Boxmats", 2912, 1);
	RemovePlayerAttachedObject(playerid, 0);
 	RemoveLabel(playerid);
	RandomBox(playerid);
}

CMD:takerecyclerbox(playerid, params[])
{
	if(pData[playerid][pDutyBox] == 0) return ErrorMsg(playerid, "Anda belum Mulai Pekerjaan!");
	if(pData[playerid][pTakebox] != 0) return ErrorMsg(playerid, "Anda Tidak Bisa Membawa Lebih Dari 1 Box");
    if(pData[playerid][pProgress] == 0)
    {
		ShowProgressbar(playerid, "Ambil Box..", 6);
		ApplyAnimation(playerid,"INT_HOUSE","wash_up",4.0, 1, 0, 0, 0, 0,1);
		SetTimerEx("RecyclerAttached", 6000, false, "d", playerid);
		pData[playerid][pTakebox] ++;
	 	RemoveLabel(playerid);
		RandomSor(playerid);
	}	
	return 1;
}

CMD:sortirboxmats(playerid, params[])
{
	if(pData[playerid][pDutyBox] == 0) return ErrorMsg(playerid, "Anda belum Mulai Pekerjaan!");
    if(Inventory_Count(playerid, "Boxmats") > 199)
		return ErrorMsg(playerid, "Anda Tidak Bisa Membawa Lebih Dari 200 Box!");

	if(pData[playerid][pTakebox] < 1)
		return InfoMsg(playerid, "Anda tidak memiliki Box");
    if(pData[playerid][pProgress] == 0)
    {
		ShowProgressbar(playerid, "Menyortir..", 10);
		ApplyAnimation(playerid,"INT_HOUSE","wash_up",4.0, 1, 0, 0, 0, 0,1);
		SetTimerEx("Sortir", 10000, false, "d", playerid);
		RemovePlayerAttachedObject(playerid, 0);
		pData[playerid][pEnergy] -= 2;
		pData[playerid][pBladder] += 1;
	}	
	return 1;
}

CMD:daurulangbox(playerid, params[])
{
	if(Inventory_Count(playerid, "Boxmats") < 9) return ErrorMsg(playerid, "Anda perlu 10 boxmats");
    if(pData[playerid][pProgress] == 0)
    {
		SetTimerEx("MendaurUlang", 10000, false, "d", playerid);
	 	ShowProgressbar(playerid, "Daur Ulang", 10);
		ApplyAnimation(playerid,"INT_HOUSE","wash_up",4.0, 1, 0, 0, 0, 0,1);
		pData[playerid][pEnergy] -= 2;
		pData[playerid][pBladder] += 1;
	}	
	return 1;
}

function MendaurUlang(playerid)
{
    if(IsPlayerConnected(playerid))
	{
		new rand = RandomEx(1,5);
	    if(rand == 1)
	    {
	    	Inventory_Add(playerid, "Material", 1158, RandomEx(1,2));
	        Inventory_Add(playerid, "Karet", 19587, 5);
		    Inventory_Add(playerid, "Plastik", 1264, 6);	
		    Inventory_Add(playerid, "Botol Bekas", 2683, 3);	    
			Inventory_Remove(playerid, "Boxmats", 10);
			
		}
		else if(rand == 2)
		{
		    Inventory_Add(playerid, "Baja", 2040, 2);
		    Inventory_Add(playerid, "Kaca", 1649, 4);
		    Inventory_Add(playerid, "Karung", 2060, 3);
			Inventory_Remove(playerid, "Boxmats", 10);
			
		}
		else if(rand == 3)
		{
	        Inventory_Add(playerid, "Aluminium", 19809, 3);
	        Inventory_Add(playerid, "Kaca", 1649, 4);
	        Inventory_Add(playerid, "Karung", 2060, 2);
			Inventory_Remove(playerid, "Boxmats", 10);
			
		}
		else if(rand == 4)
		{
			Inventory_Add(playerid, "Material", 1158, RandomEx(1,2));
			Inventory_Add(playerid, "Aluminium", 19809, 3);
			Inventory_Add(playerid, "Baja", 2040, 2);
			Inventory_Add(playerid, "Botol Bekas", 2683, 2);
			Inventory_Remove(playerid, "Boxmats", 10);
		}
		else if(rand == 5)
		{
	        Inventory_Add(playerid, "Karet", 19587, 5);
		    Inventory_Add(playerid, "Plastik", 1264, 6);
		    Inventory_Add(playerid, "Aluminium", 19809, 3);
			Inventory_Remove(playerid, "Boxmats", 10);
			
		}		
	}
	return 1;
}	


function RandomBox(playerid)
{
	//disarankan untuk zona text nya di perbesar supaya lebih enak untuk di cari
	switch(random(6))
	{    
	    case 0:
	    { 
		    AreaBOX[playerid][0] = 1;
		    Label3DBOX[0] = CreatePlayer3DTextLabel(playerid,""LG_E"[ALT]{FFFFFF} Mengambil", -1, -1446.7307, 2623.3508, 28.9015, 70.0);
		}
	    case 1:{
		    AreaBOX[playerid][1] = 1;
		    Label3DBOX[1] = CreatePlayer3DTextLabel(playerid,""LG_E"[ALT]{FFFFFF} Mengambil", -1,-1468.0809, 2632.4773, 28.9015, 70.0);
	    }
	    case 2:{
		    AreaBOX[playerid][2] = 1;
		    Label3DBOX[2] = CreatePlayer3DTextLabel(playerid,""LG_E"[ALT]{FFFFFF} Mengambil", -1, -1495.9531, 2618.5857, 28.9015, 70.0);
	    }
		case 3:{
		    AreaBOX[playerid][3] = 1;
		    Label3DBOX[3] = CreatePlayer3DTextLabel(playerid,""LG_E"[ALT]{FFFFFF} Mengambil", -1, -1484.6500, 2626.7891, 28.9015, 70.0);
		}
		case 4:{
		    AreaBOX[playerid][4] = 1;
		    Label3DBOX[4] = CreatePlayer3DTextLabel(playerid,""LG_E"[ALT]{FFFFFF} Mengambil", -1,  -1431.7952, 2613.8110, 28.9015, 70.0);
		}
		case 5:{
		    AreaBOX[playerid][5] = 1;
		    Label3DBOX[5] = CreatePlayer3DTextLabel(playerid,""LG_E"[ALT]{FFFFFF} Mengambil", -1,  -1435.1506, 2631.1768, 28.9015, 70.0);
		}
	}
}


function RandomSor(playerid)
{
	//disarankan untuk zona text nya di perbesar supaya lebih enak untuk di cari
	switch(random(4))
	{    
	    case 0:
	    { 
			AreaSOR[playerid][0] = 1;
		    Label3DSOR[0] = CreatePlayer3DTextLabel(playerid,""LG_E"[ALT]{FFFFFF} Menyortir", -1, -1461.0154,2583.7986,28.9015, 50.0);
		}
	    case 1:{
			AreaSOR[playerid][1] = 1;
		    Label3DSOR[1] = CreatePlayer3DTextLabel(playerid,""LG_E"[ALT]{FFFFFF} Menyortir", -1, -1471.6279,2583.7410,28.9015, 50.0);
	    }
	    case 2:{
			AreaSOR[playerid][2] = 1;
		    Label3DSOR[2] = CreatePlayer3DTextLabel(playerid,""LG_E"[ALT]{FFFFFF} Menyortir", -1, -1484.9822,2583.9338,28.9015, 50.0);
	    }
		case 3:{
			AreaSOR[playerid][3] = 1;
		    Label3DSOR[3] = CreatePlayer3DTextLabel(playerid,""LG_E"[ALT]{FFFFFF} Menyortir", -1, -1447.6682,2583.7825,28.9015, 50.0);
		}
	}
}

function RemoveLabel(playerid)
{
	for(new BOX = 0; BOX < 6; BOX++)
	{
		AreaBOX[playerid][BOX] = 0;
		DeletePlayer3DTextLabel(playerid, Label3DBOX[BOX]);
	}
	for(new SOR = 0; SOR < 4; SOR++)
	{
		AreaSOR[playerid][SOR] = 0;
		DeletePlayer3DTextLabel(playerid, Label3DSOR[SOR]);
	}
}