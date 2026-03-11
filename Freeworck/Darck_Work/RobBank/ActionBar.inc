enum BarData
{
	Float:BarGreen,
	bool:BarShow,
	Float:BarSpeed,
	Float:BarPos,
	Float:BarMax,
	bool:BarMoveTo,
};
new ActionBar[MAX_PLAYERS][BarData];

new PlayerText:BarBg[MAX_PLAYERS];
new PlayerText:BarZone[MAX_PLAYERS];
new PlayerText:BarMove[MAX_PLAYERS];
ShowActionBar(playerid, Float:speed = 0.5, bool:showText = true, Float:greenzone = 18.0000)
{
	new Float:rand = RandomEx(266, 349);

	BarBg[playerid] = CreatePlayerTextDraw(playerid, 266.000000, 252.000000, "ld_bum:blkdot");
	PlayerTextDrawFont(playerid, BarBg[playerid], 4);
	PlayerTextDrawLetterSize(playerid, BarBg[playerid], 0.600000, 2.000000);
	PlayerTextDrawTextSize(playerid, BarBg[playerid], 106.500000, 17.000000);
	PlayerTextDrawSetOutline(playerid, BarBg[playerid], 1);
	PlayerTextDrawSetShadow(playerid, BarBg[playerid], 0);
	PlayerTextDrawAlignment(playerid, BarBg[playerid], 1);
	PlayerTextDrawColor(playerid, BarBg[playerid], -61);
	PlayerTextDrawBackgroundColor(playerid, BarBg[playerid], 155);
	PlayerTextDrawBoxColor(playerid, BarBg[playerid], 50);
	PlayerTextDrawUseBox(playerid, BarBg[playerid], 1);
	PlayerTextDrawSetProportional(playerid, BarBg[playerid], 1);
	PlayerTextDrawSetSelectable(playerid, BarBg[playerid], 0);

	BarZone[playerid] = CreatePlayerTextDraw(playerid, rand, 252.000000, "ld_bum:blkdot");
	PlayerTextDrawFont(playerid, BarZone[playerid], 4);
	PlayerTextDrawLetterSize(playerid, BarZone[playerid], 0.600000, 2.000000);
	PlayerTextDrawTextSize(playerid, BarZone[playerid], greenzone, 17.000000);
	PlayerTextDrawSetOutline(playerid, BarZone[playerid], 1);
	PlayerTextDrawSetShadow(playerid, BarZone[playerid], 0);
	PlayerTextDrawAlignment(playerid, BarZone[playerid], 1);
	PlayerTextDrawColor(playerid, BarZone[playerid], 2094792899);
	PlayerTextDrawBackgroundColor(playerid, BarZone[playerid], 255);
	PlayerTextDrawBoxColor(playerid, BarZone[playerid], 50);
	PlayerTextDrawUseBox(playerid, BarZone[playerid], 1);
	PlayerTextDrawSetProportional(playerid, BarZone[playerid], 1);
	PlayerTextDrawSetSelectable(playerid, BarZone[playerid], 0);

	BarMove[playerid] = CreatePlayerTextDraw(playerid, ActionBar[playerid][BarPos], 252.000000, "ld_bum:blkdot");
	PlayerTextDrawFont(playerid, BarMove[playerid], 4);
	PlayerTextDrawLetterSize(playerid, BarMove[playerid], 0.600000, 2.000000);
	PlayerTextDrawTextSize(playerid, BarMove[playerid], 12.500000, 17.000000);
	PlayerTextDrawSetOutline(playerid, BarMove[playerid], 1);
	PlayerTextDrawSetShadow(playerid, BarMove[playerid], 0);
	PlayerTextDrawAlignment(playerid, BarMove[playerid], 1);
	PlayerTextDrawColor(playerid, BarMove[playerid], 1370746111);
	PlayerTextDrawBackgroundColor(playerid, BarMove[playerid], 255);
	PlayerTextDrawBoxColor(playerid, BarMove[playerid], 50);
	PlayerTextDrawUseBox(playerid, BarMove[playerid], 1);
	PlayerTextDrawSetProportional(playerid, BarMove[playerid], 1);
	PlayerTextDrawSetSelectable(playerid, BarMove[playerid], 0);
	PlayerTextDrawShow(playerid, BarMove[playerid]);
	
	ActionBar[playerid][BarShow] = true;
	ActionBar[playerid][BarMoveTo] = true;
	ActionBar[playerid][BarGreen] = rand;
	ActionBar[playerid][BarSpeed] = speed;
	ActionBar[playerid][BarPos] = 266;
	ActionBar[playerid][BarMax] = 361.00;

	PlayerTextDrawShow(playerid, BarBg[playerid]);
	PlayerTextDrawShow(playerid, BarZone[playerid]);
	PlayerTextDrawShow(playerid, BarMove[playerid]);
	if(showText) Servers(playerid, "Silahkan tekan {ffff00}Y {ffffff}Jika Warna Biru berada di Warna Hijau");
	return 1;
}

Test_BarUpdate(playerid)
{
	PlayerTextDrawSetPos(playerid, BarMove[playerid], ActionBar[playerid][BarPos], 252.000000);
	PlayerTextDrawShow(playerid, BarMove[playerid]);
}

HideActionBar(playerid)
{
	PlayerTextDrawDestroy(playerid, BarBg[playerid]);
	PlayerTextDrawDestroy(playerid, BarZone[playerid]);
	PlayerTextDrawDestroy(playerid, BarMove[playerid]);
	ActionBar[playerid][BarShow] = false;
	return 1;
}



/*SuccesActionBar(playerid)
{
	HideActionBar(playerid);
	SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
	if(pData[playerid][pRobBank])
	{
		pData[playerid][pValueAction] -= 2.0;
		if(pData[playerid][pValueAction] >= 14.0)
		{
			ShowActionBar(playerid, 0.5, false, pData[playerid][pValueAction]);
			return 1;
		}
		ApplyAnimation(playerid,"INT_HOUSE","wash_up",4.0, 1, 0, 0, 0, 0,1);
		pData[playerid][pRobBank]=0;
		pData[playerid][pValueAction] = 0.0;

		new duet[500];
		new value = Random(10, 30);			
		pData[playerid][pEmasbatangan] += value;
		format(duet, sizeof(duet), "Received_$%s", FormatMoney(value));
		ShowItemBox(playerid, "Emas", duet, 1212, 2);	
	}
	return 1;
}*/

SuccesActionBar(playerid)
{
	HideActionBar(playerid);
	SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
	if(pData[playerid][pRobBank])
	{
		pData[playerid][pValueAction] -= 2.0;
		if(pData[playerid][pValueAction] >= 14.0)
		{
			ShowActionBar(playerid, 0.5, false, pData[playerid][pValueAction]);
			return 1;
		}
		ApplyAnimation(playerid, "POLICE", "Door_Kick", 4.1, 0,  0, 0, 0, 0);
		RobBank_Open(pData[playerid][pRobBank]);
		pData[playerid][pRobBank]=0;
		pData[playerid][pValueAction] = 0.0;
		pData[playerid][pLockpick]--;
	}
	return 1;
}

FailedActionBar(playerid)
{
	HideActionBar(playerid);
	return 1;
}

