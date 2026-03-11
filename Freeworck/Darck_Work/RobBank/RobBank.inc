#include <YSI_Coding\y_hooks>
hook OnGameModeInit()
{
	RobBank_Init();
	return 1;
}

enum Rob_Bank
{
	bool:BankDoorStatus,
	bool:BankVaultStatus,
	BankGold[28],
	BankArea[2],
	BankKeypad,
	BankDetect,
	BankDoor,
	BankVault,
	BankShop,
	Text3D:BankLabel,

	//Bom
	C4Object,
	C4Timer,
	C4BombTimer,
	Text3D:C4Label
}
new RobBank[Rob_Bank];

Reset_RobBank()
{
	if(IsValidDynamicObject(RobBank[BankDoor]))
		DestroyDynamicObject(RobBank[BankDoor]);

	if(IsValidDynamicObject(RobBank[BankVault]))
		DestroyDynamicObject(RobBank[BankVault]);

	for(new i = 0; i<2; i++)
	{
		if(IsValidDynamicArea(RobBank[BankArea][i]))
			DestroyDynamicArea(RobBank[BankArea][i]);
	}

	if(IsValidDynamicArea(RobBank[BankKeypad]))
		DestroyDynamicArea(RobBank[BankKeypad]);

	if(IsValidDynamicArea(RobBank[BankShop]))
		DestroyDynamicArea(RobBank[BankShop]);

	for(new i = 0; i<28; i++)
	{
		if(IsValidDynamicObject(RobBank[BankGold][i]))
		   DestroyDynamicObject(RobBank[BankGold][i]);
	}
	RobBank_Init();
	return 1;
}
RobBank_Init()
{
	RobBank[BankDoor] = CreateDynamicObject(19799, 2816.782958, -1169.324584, 38.673873, 0.000000, 0.000000, 89.000015, -1, -1, -1, 300.00, 300.00); //buka
	RobBank[BankVault] = CreateDynamicObject(19799, 2814.645263, -1171.645629, 38.673873, 0.000000, 0.000000, -175.899948, -1, -1, -1, 300.00, 300.00);  //pintu tutup
	RobBank[BankDoorStatus] = false;

	RobBank[BankVaultStatus] = false;

	RobBank[BankArea][0] = CreateDynamicSphere(2821.5933,-1164.0023,38.1925, 3.0, 0, 0);
	RobBank[BankArea][1] = CreateDynamicSphere(2821.8325,-1165.5220,38.1925, 3.0, 0, 0);
	RobBank[BankKeypad] = CreateDynamicSphere(2817.0579,-1172.4424,38.1925, 3.0, 0, 0);

	RobBank_CreateGold();

	return 1;
}

RobBank_CreateGold()
{
	RobBank[BankGold][0] = CreateDynamicObject(19941, 2821.032714, -1163.210571, 38.002456,   0.00000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][1] = CreateDynamicObject(19941, 2821.112548, -1163.205688, 38.002456,   0.00000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][2] = CreateDynamicObject(19941, 2821.192871, -1163.200805,  38.002456, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][3] = CreateDynamicObject(19941, 2821.272705, -1163.195922, 38.002456,   0.00000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][4] = CreateDynamicObject(19941, 2821.243164, -1163.207763, 38.042446,   0.00000, 0.00000, 90.00000, -1, -1);

	RobBank[BankGold][5] = CreateDynamicObject(19941, 2821.143310, -1163.213867, 38.042446,   0.00000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][6] = CreateDynamicObject(19941, 2821.063476, -1163.218750, 38.042446,   0.00000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][7] = CreateDynamicObject(19941, 2821.853515, -1163.210571, 38.002456,   0.00000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][8] = CreateDynamicObject(19941, 2821.933349, -1163.205688, 38.002456,   0.00000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][9] = CreateDynamicObject(19941, 2822.013671, -1163.200805, 38.002456,   0.00000, 0.00000, 90.00000, -1, -1);

	RobBank[BankGold][10] = CreateDynamicObject(19941, 2822.093505, -1163.195922, 38.002456,   0.00000, 35.00000, 357.85931, -1, -1);
	RobBank[BankGold][25] = CreateDynamicObject(19941, 2822.063964, -1163.207763, 38.042446,   0.00000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][24] = CreateDynamicObject(19941, 2821.964111, -1163.213867, 38.042446,   0.00000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][23] = CreateDynamicObject(19941, 2821.884277, -1163.218750, 38.042446,   0.00000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][22] = CreateDynamicObject(19941, 2822.013671, -1166.341430, 38.002456,   0.00000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][21] = CreateDynamicObject(19941, 2822.093505, -1166.336547, 38.002456,   0.00000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][20] = CreateDynamicObject(19941, 2822.173828, -1166.331665, 38.002456,   0.00000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][19] = CreateDynamicObject(19941, 2822.253662, -1166.326782, 38.002456,   0.00000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][18] = CreateDynamicObject(19941, 2822.224121, -1166.338623, 38.042446,   0.00000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][17] = CreateDynamicObject(19941, 2822.124267, -1166.344726, 38.042446,   0.00000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][16] = CreateDynamicObject(19941, 2822.044433, -1166.349609, 38.042446,   0.00000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][15] = CreateDynamicObject(19941, 2821.423095, -1166.341430, 38.002456,   0.00000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][14] = CreateDynamicObject(19941, 2821.502929, -1166.336547, 38.002456,   0.00000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][13] = CreateDynamicObject(19941, 2821.583251, -1166.331665, 38.002456,   0.00000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][12] = CreateDynamicObject(19941, 2821.663085, -1166.326782, 38.002456,   0.10000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][11] = CreateDynamicObject(19941, 2821.633544, -1166.338623, 38.042446,   0.00000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][26] = CreateDynamicObject(19941, 2821.533691, -1166.344726, 38.042446,   0.10000, 0.00000, 90.00000, -1, -1);
	RobBank[BankGold][27] = CreateDynamicObject(19941, 2821.453857, -1166.349609, 38.042446,   0.00000, 0.00000, 90.00000, -1, -1);
	return 1;
}

RobBank_Refresh()
{

	for(new i = 0; i<28; i++)
		if(IsValidDynamicObject(RobBank[BankGold][i]))
		    DestroyDynamicObject(RobBank[BankGold][i]);
	RobBank_CreateGold();

	return 1;
}
RobBank_Open(type=0)
{
	printf("Pintu Berangkas di buka %d", type);
	if(type == 1)
	{
		MoveDynamicObject(RobBank[BankDoor], 2816.782958, -1169.324584, 38.673873, 0.000000, 0.000000, 89.000015, -1, -1, -1, 300.00, 300.00);
		RobBank[BankDoor] = CreateDynamicObject(19799, 2816.782958, -1169.324584, 38.673873, 0.000000, 0.000000, 89.000015, -1, -1, -1, 300.00, 300.00);
	}
	// if(type == 2)
	// {
		
    //     RobBank[BankDoor] = CreateDynamicObject(19799, 2816.782958, -1169.324584, 38.673873, 0.000000, 0.000000, 89.000015, -1, -1, -1, 300.00, 300.00); 
	// }
	return 1;
}

Function:RobBank_RemoveGold(playerid, area)
{
	AccountData[playerid][pRobBankArea] = -1;
	if(area == 0)
	{
		for(new i = 0; i<10; i++)
		{
			if(IsValidDynamicObject(RobBank[BankGold][i]))
			{
				DestroyDynamicObject(RobBank[BankGold][i]);
				if(i == 4)
					DestroyDynamicArea(RobBank[BankArea][area]);
				break;
			}
		}
	}
	else if(area == 1)
	{
		for(new i = 10; i<28; i++)
		{
			if(IsValidDynamicObject(RobBank[BankGold][i]))
			{
				DestroyDynamicObject(RobBank[BankGold][i]);
				if(i == 9)
					DestroyDynamicArea(RobBank[BankArea][area]);
				break;
			}
		}
	}
	return 1;
}

CMD:resetrobbank(playerid)
{
	if(pData[playerid][pAdmin] < 6) return PermissionError(playerid);
	Reset_RobBank();
	return 1;
}

Function:TakingGold(playerid)
{
	if(AccountData[playerid][pRobBankArea] > -1)
    {
		pData[playerid][pBladder] += 1;
		pData[playerid][pHunger] -= 1;
		pData[playerid][pEnergy] -= 1;    	
        RobBank_RemoveGold(playerid, AccountData[playerid][pRobBankArea]);
        Inventory_Add(playerid, "Gold", 19941, RandomEx(1,5));
    }
    return 1;
}	


hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
	if(PRESSED(KEY_YES) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{
		if(IsPlayerInDynamicArea(playerid, RobBank[BankArea][0]))
		{
			AccountData[playerid][pRobBankArea] = 0;
			if(pData[playerid][pProgress] == 0)
			{
				ShowProgressbar(playerid, "Taking Gold Bars..", 10);			
				SetTimerEx("TakingGold", 10000, false, "d", playerid);
				ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 1, 0, 0, 0, 0, 1);
			}
		}
		if(IsPlayerInDynamicArea(playerid, RobBank[BankArea][1]))
		{
			AccountData[playerid][pRobBankArea] = 1;
			if(pData[playerid][pProgress] == 0)
			{
				ShowProgressbar(playerid, "Taking Gold Bars..", 10);			
				SetTimerEx("TakingGold", 10000, false, "d", playerid);
				ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 1, 0, 0, 0, 0, 1);
			}
		}
		if(IsPlayerInDynamicArea(playerid, RobBank[BankKeypad]))
		{
			if(Inventory_Count(playerid, "Lockpick") < 4) return Error(playerid, "You don't have a Lockpick (Min:5)");	
			{		
				AccountData[playerid][pRobBankArea] = 3;
			    ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, 1, 0, 0, 0, 0, 1);
			    HackingData[HackWave] = 0;
			    Hack_Init(playerid);		    
			    SelectTextDraw(playerid, COLOR_LBLUE);
			}		
		}
		return 1;
    }  	
	return 1;
}

CMD:sellgold(playerid, params[])
{
    new total_gold = Inventory_Count(playerid, "Gold");
    if(AccountData[playerid][pVip] > 0)
    {
        if(AccountData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are doing something, please wait!");
        if(Inventory_Count(playerid, "Gold") < 1)
            return ErrorMsg(playerid, "Anda tidak memiliki Gold!");

        new pay = gold * total_gold;
        Inventory_Add(playerid, "Dirty Money", 1212, pay);
        

        new str[500];
        format(str, sizeof(str), "Received_%dx", pay);
        ShowItemBox(playerid, "Uang", str, 1212, 4);
        
        Inventory_Remove(playerid, "Gold", total_gold);
    }
    else
    {
        if(AccountData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You are doing something, please wait!");
        if(Inventory_Count(playerid, "Gold") < 1)
            return ErrorMsg(playerid, "Anda tidak memiliki Gold!");

        new pay = gold * total_gold;
        Inventory_Add(playerid, "Dirty Money", 1212, pay);

        new str[500];
        format(str, sizeof(str), "Received_%dx", pay);
        ShowItemBox(playerid, "Uang", str, 1212, 4);

        Inventory_Remove(playerid, "Gold", total_gold);
    }
    return 1;
}
