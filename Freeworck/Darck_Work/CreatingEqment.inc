CMD:creategundday(playerid, params[])
{
	if(!IsPlayerInRangeOfPoint(playerid, 2.0, -771.5418,2417.7898,157.1581)) return 1;
	if(pData[playerid][pLevel] < 5) return ErrorMsg(playerid, "Kamu Tidak Cukup Level Minimal level 5");

	if(pData[playerid][pFamily] > -1)
    {
		Dialog_Show(playerid, DIALOG_ARMS_GUN, DIALOG_STYLE_LIST, "{2c3e50}Nexus {FFFFFF}- Crafting", "Desert Eagle\nAK-47\nKevlar\nShotgun\nSawn-off Shotgun\nColt-45\nMagazine", "Create", "Cancel");
    }
    else return ErrorMsg(playerid, "Kamu bukan bagian dari family!");
	return 1;
}

Function:BuatDE(playerid)
{
	Inventory_Add(playerid, "Desert Eagle", 348, 1);
	Inventory_Add(playerid, "Magazine", 2039, RandomEx(1,2));
	Inventory_Remove(playerid, "Material", 100);
	return 1;
}

Function:BuatAK(playerid)
{
	pData[playerid][pBladder] += RandomEx(1,5);
	Inventory_Add(playerid, "AK-47", 355, 1);
	Inventory_Add(playerid, "Magazine", 2039, RandomEx(1,5));
	Inventory_Remove(playerid, "Material", 250);
	return 1;
}

Function:BuatKevlar(playerid)
{
	pData[playerid][pBladder] += RandomEx(1,3);
	Inventory_Add(playerid, "Kevlar", 1242, 1);
	Inventory_Remove(playerid, "Material", 50);
	Inventory_Remove(playerid, "Dirty Money", 50);
	return 1;
}

Function:BuatSG(playerid)
{
	pData[playerid][pBladder] += RandomEx(1,2);
	Inventory_Add(playerid, "Shotgun", 349, 1);
	Inventory_Add(playerid, "Magazine", 2039, RandomEx(1,3));
	Inventory_Remove(playerid, "Material", 30);
	return 1;
}

Function:BuatSOS(playerid)
{
	pData[playerid][pBladder] += RandomEx(5,15);
	Inventory_Add(playerid, "Sawn-off Shotgun", 350, 1);
	Inventory_Add(playerid, "Magazine", 2039, RandomEx(1,5));
	Inventory_Remove(playerid, "Material", 120);
	return 1;
}

Function:BuatColt(playerid)
{
	Inventory_Add(playerid, "Magazine", 2039, RandomEx(1));
	Inventory_Add(playerid, "Colt 45", 346, 1);
	Inventory_Remove(playerid, "Material", 80);
}

Function:BuatMagazine(playerid)
{
	pData[playerid][pBladder] += RandomEx(2,4);
	Inventory_Add(playerid, "Magazine", 2039, 5);
	Inventory_Remove(playerid, "Material", 65);
	Inventory_Remove(playerid, "Dirty Money", 230);
}

Dialog:DIALOG_ARMS_GUN(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				Dialog_Show(playerid, BUATDESR, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus {FFFFFF}-Crafting","{FFFFFF}Anda akan membuat {FF0000}2 Desert Eagle {FFFFFF}Dengan bahan sebagai berikut:\n\nMaterial :{BE8005}100\n\n{FBF703}(Apakah Anda yakin ingin membuat barang tersebut?)", "Iya", "Tidak");
			}
			case 1:
			{
				Dialog_Show(playerid, BUATAK47, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus {FFFFFF}-Crafting","{FFFFFF}Anda akan membuat {FF0000}1 AK-47 {FFFFFF}Dengan bahan sebagai berikut:\n\nMaterial:{BE8005}250\n\n{FBF703}(Apakah Anda yakin ingin membuat barang tersebut?)", "Iya", "Tidak");
			}
			case 2:
			{
				Dialog_Show(playerid, BUATKEVLAR, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus {FFFFFF}-Crafting","{FFFFFF}Anda akan membuat {FF0000}Kevlar {FFFFFF}Dengan bahan sebagai berikut:\n\nMaterial:{BE8005}50\n{FFFFFF}Dirty Money:{BE8005}50\n\n{FBF703}(Apakah Anda yakin ingin membuat barang tersebut?)", "Iya", "Tidak");
			}
			case 3:
			{
				Dialog_Show(playerid, BUATSG, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus {FFFFFF}-Crafting","{FFFFFF}Anda akan membuat {FF0000}1 Shotgun {FFFFFF}Dengan bahan sebagai berikut:\n\nMaterial:{BE8005}30\n\n{FBF703}(Apakah Anda yakin ingin membuat barang tersebut?)", "Iya", "Tidak");
			}
			case 4:
			{
				Dialog_Show(playerid, BUATSOS, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus {FFFFFF}-Crafting","{FFFFFF}Anda akan membuat {FF0000}1 Sawn-off Shotgun {FFFFFF}Dengan bahan sebagai berikut:\n\nMaterial:{BE8005}120\n\n{FBF703}(Apakah Anda yakin ingin membuat barang tersebut?)", "Iya", "Tidak");
			}
			case 5:
			{
				Dialog_Show(playerid, BUATCOLT, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus {FFFFFF}-Crafting","{FFFFFF}Anda akan membuat {FF0000}1 Colt 49 {FFFFFF}Dengan bahan sebagai berikut:\n\nMaterial:{BE8005}80\n\n{FBF703}(Apakah Anda yakin ingin membuat barang tersebut?)", "Iya", "Tidak");
			}
			case 6:
			{
				Dialog_Show(playerid, BUATMAGAZINE, DIALOG_STYLE_MSGBOX, "{2c3e50}Nexus {FFFFFF}-Crafting","{FFFFFF}Anda akan membuat {FF0000}5 Magazine {FFFFFF}Dengan bahan sebagai berikut:\n\nMaterial:{BE8005}65\n{FFFFFF}Dirty Money:{BE8005}230\n\n{FBF703}(Apakah Anda yakin ingin membuat barang tersebut?)", "Iya", "Tidak");
			}
		}
	}
	return 1;
}

Dialog:BUATMAGAZINE(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(GetDirtyMoney(playerid) < 230) return ErrorMsg(playerid, "Kamu tidak punya cukup kotor uang. ($230)");
		if(Inventory_Count(playerid, "Material") < 65) return ErrorMsg(playerid, "Anda perlu 65 Material");

		SetTimerEx("BuatMagazine", 13000, false, "dd", playerid);
		ShowProgressbar(playerid, "Membuat Magazine", 13);
		ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 1, 1, 1, 1, 0, 1);
		pData[playerid][pBladder] += 2;
	}
	else
	{
		ErrorMsg(playerid, "Anda membatalkan pilihan");
	}
	return 1;
}

Dialog:BUATDESR(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(Inventory_Count(playerid, "Material") < 100) return ErrorMsg(playerid, "Anda perlu 100 Material");

		SetTimerEx("BuatDE", 14000, false, "dd", playerid);
		ShowProgressbar(playerid, "Membuat Desert", 14);
		ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 1, 1, 1, 1, 0, 1);
		pData[playerid][pBladder] += 2;
	}
	else
	{
		ErrorMsg(playerid, "Anda membatalkan pilihan");
	}
	return 1;
}

Dialog:BUATAK47(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(Inventory_Count(playerid, "Material") < 250) return ErrorMsg(playerid, "Anda perlu 250 Material");

		SetTimerEx("BuatAK", 20000, false, "dd", playerid);
		ShowProgressbar(playerid, "Membuat AK-47", 20);
		ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 1, 1, 1, 1, 0, 1);
	}
	else
	{
		ErrorMsg(playerid, "Anda membatalkan pilihan");
	}
	return 1;
}

Dialog:BUATKEVLAR(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(GetDirtyMoney(playerid) < 50) return ErrorMsg(playerid, "Kamu tidak punya cukup kotor uang. ($50)");
		if(Inventory_Count(playerid, "Material") < 50) return ErrorMsg(playerid, "Anda perlu 50 Material");

	 	SetTimerEx("BuatKevlar", 12000, false, "dd", playerid);
		ShowProgressbar(playerid, "Membuat Kevlar", 12);
		ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 1, 1, 1, 1, 0, 1);
	}
	else
	{
		ErrorMsg(playerid, "Anda membatalkan pilihan");
	}
	return 1;
}

Dialog:BUATSG(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(Inventory_Count(playerid, "Material") < 30) return ErrorMsg(playerid, "Anda perlu 30 Material");

		SetTimerEx("BuatSG", 15000, false, "dd", playerid);
		ShowProgressbar(playerid, "Membuat SG Panjang", 15);
		ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 1, 1, 1, 1, 0, 1);
	}
	else
	{
		ErrorMsg(playerid, "Anda membatalkan pilihan");
	}
	return 1;
}

Dialog:BUATSOS(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(Inventory_Count(playerid, "Material") < 120) return ErrorMsg(playerid, "Anda perlu 120 Material");

		SetTimerEx("BuatSOS", 25000, false, "dd", playerid);
		ShowProgressbar(playerid, "Membuat Sawn-off Shotgun", 25);
		ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 1, 1, 1, 1, 0, 1);
	}
	else
	{
		ErrorMsg(playerid, "Anda membatalkan pilihan");
	}
	return 1;
}


Dialog:BUATCOLT(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(Inventory_Count(playerid, "Material") < 80) return ErrorMsg(playerid, "Anda perlu 80 Material");

		SetTimerEx("BuatColt", 10000, false, "dd", playerid);
		ShowProgressbar(playerid, "Membuat Colt-45", 10);
		ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 1, 1, 1, 1, 0, 1);
	}
	else
	{
		ErrorMsg(playerid, "Anda membatalkan pilihan");
	}
	return 1;
}