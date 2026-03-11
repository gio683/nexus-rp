new PlayerText:PullDraw[MAX_PLAYERS][12];

function CalculateCasinoWinning(playerid, amount, rand0, rand1, rand2)
{
	new prize, calc;
	if(rand0 != rand1 && rand0 != rand2 && rand1 != rand2)
	{
		return 0;
	}
	else if(rand0 == rand1 && rand1 != rand2)
	{
		switch(rand0)
		{
			case 1:
			{
				calc = amount / 100 * 5;
				prize = amount + calc;
			}
			case 2:
			{
				calc = amount / 100 * 10;
				prize = amount + calc;
			}
			case 3:
			{
				calc = amount / 100 * 20;
				prize = amount + calc;
			}
			case 4:
			{
				calc = amount / 100 * 30;
				prize = amount + calc;
			}
			case 5:
			{
				calc = amount / 100 * 40;
				prize = amount + calc;
			}
			case 6:
			{
				calc = amount / 100 * 50;
				prize = amount + calc;
			}
			case 7:
			{
				calc = amount / 100 * 60;
				prize = amount + calc;
			}
		}
	}
	else if(rand1 == rand2 && rand1 != rand0)
	{
		switch(rand1)
		{
			case 1:
			{
				calc = amount / 100 * 20;
				prize = amount + calc;
			}
			case 2:
			{
				calc = amount / 100 * 30;
				prize = amount + calc;
			}
			case 3:
			{
				calc = amount / 100 * 40;
				prize = amount + calc;
			}
			case 4:
			{
				calc = amount / 100 * 50;
				prize = amount + calc;
			}
			case 5:
			{
				calc = amount / 100 * 60;
				prize = amount + calc;
			}
			case 6:
			{
				calc = amount / 100 * 80;
				prize = amount + calc;
			}
			case 7:
			{
				calc = amount / 100 * 90;
				prize = amount + calc;
			}
		}
	}
	else if(rand0 == rand1 && rand1 == rand2)
	{
		switch(rand2)
		{
			case 1:
			{
				calc = amount / 100 * 92;
				prize = amount + calc;
			}
			case 2:
			{
				calc = amount / 100 * 262;
				prize = amount + calc;
			}
			case 3:
			{
				calc = amount / 100 * 146;
				prize = amount + calc;
			}
			case 4:
			{
				calc = amount / 100 * 223;
				prize = amount + calc;
			}
			case 5:
			{
				calc = amount / 100 * 300;
				prize = amount + calc;
			}
			case 6:
			{
				calc = amount / 100 * 222;
				prize = amount + calc;
			}
			case 7:
			{
				calc = amount / 100 * 112;
				prize = amount + calc;
			}
		}
	}
	return prize;
}

CasinoPullLoad(playerid)
{
	PullDraw[playerid][0] = CreatePlayerTextDraw(playerid,247.000000, 244.000000, "LD_SPAC:white");
	PlayerTextDrawAlignment(playerid,PullDraw[playerid][0], 2);
	PlayerTextDrawBackgroundColor(playerid,PullDraw[playerid][0], -65281);
	PlayerTextDrawFont(playerid,PullDraw[playerid][0], 4);
	PlayerTextDrawLetterSize(playerid,PullDraw[playerid][0], 0.500000, 1.000000);
	PlayerTextDrawColor(playerid,PullDraw[playerid][0], 255);
	PlayerTextDrawSetOutline(playerid,PullDraw[playerid][0], 1);
	PlayerTextDrawSetProportional(playerid,PullDraw[playerid][0], 1);
	PlayerTextDrawUseBox(playerid,PullDraw[playerid][0], 1);
	PlayerTextDrawBoxColor(playerid,PullDraw[playerid][0], 255);
	PlayerTextDrawTextSize(playerid,PullDraw[playerid][0], 140.000000, 29.000000);
	PlayerTextDrawSetSelectable(playerid,PullDraw[playerid][0], 0);

	PullDraw[playerid][1] = CreatePlayerTextDraw(playerid,211.000000, 272.000000, "LD_SPAC:white");
	PlayerTextDrawAlignment(playerid,PullDraw[playerid][1], 2);
	PlayerTextDrawBackgroundColor(playerid,PullDraw[playerid][1], 255);
	PlayerTextDrawFont(playerid,PullDraw[playerid][1], 4);
	PlayerTextDrawLetterSize(playerid,PullDraw[playerid][1], 0.500000, 1.000000);
	PlayerTextDrawColor(playerid,PullDraw[playerid][1], -65281);
	PlayerTextDrawSetOutline(playerid,PullDraw[playerid][1], 0);
	PlayerTextDrawSetProportional(playerid,PullDraw[playerid][1], 1);
	PlayerTextDrawSetShadow(playerid,PullDraw[playerid][1], 1);
	PlayerTextDrawUseBox(playerid,PullDraw[playerid][1], 1);
	PlayerTextDrawBoxColor(playerid,PullDraw[playerid][1], 255);
	PlayerTextDrawTextSize(playerid,PullDraw[playerid][1], 208.000000, 76.000000);
	PlayerTextDrawSetSelectable(playerid,PullDraw[playerid][1], 0);

	PullDraw[playerid][2] = CreatePlayerTextDraw(playerid,212.000000, 273.000000, "LD_SPAC:white");
	PlayerTextDrawAlignment(playerid,PullDraw[playerid][2], 2);
	PlayerTextDrawBackgroundColor(playerid,PullDraw[playerid][2], 255);
	PlayerTextDrawFont(playerid,PullDraw[playerid][2], 4);
	PlayerTextDrawLetterSize(playerid,PullDraw[playerid][2], 0.500000, 1.000000);
	PlayerTextDrawColor(playerid,PullDraw[playerid][2], -16776961);
	PlayerTextDrawSetOutline(playerid,PullDraw[playerid][2], 0);
	PlayerTextDrawSetProportional(playerid,PullDraw[playerid][2], 1);
	PlayerTextDrawSetShadow(playerid,PullDraw[playerid][2], 1);
	PlayerTextDrawUseBox(playerid,PullDraw[playerid][2], 1);
	PlayerTextDrawBoxColor(playerid,PullDraw[playerid][2], 255);
	PlayerTextDrawTextSize(playerid,PullDraw[playerid][2], 206.000000, 74.000000);
	PlayerTextDrawSetSelectable(playerid,PullDraw[playerid][2], 0);

	PullDraw[playerid][3] = CreatePlayerTextDraw(playerid,213.000000, 274.000000, "LD_SPAC:white");
	PlayerTextDrawAlignment(playerid,PullDraw[playerid][3], 2);
	PlayerTextDrawBackgroundColor(playerid,PullDraw[playerid][3], 255);
	PlayerTextDrawFont(playerid,PullDraw[playerid][3], 4);
	PlayerTextDrawLetterSize(playerid,PullDraw[playerid][3], 0.500000, 1.000000);
	PlayerTextDrawColor(playerid,PullDraw[playerid][3], 65535);
	PlayerTextDrawSetOutline(playerid,PullDraw[playerid][3], 0);
	PlayerTextDrawSetProportional(playerid,PullDraw[playerid][3], 1);
	PlayerTextDrawSetShadow(playerid,PullDraw[playerid][3], 1);
	PlayerTextDrawUseBox(playerid,PullDraw[playerid][3], 1);
	PlayerTextDrawBoxColor(playerid,PullDraw[playerid][3], 255);
	PlayerTextDrawTextSize(playerid,PullDraw[playerid][3], 204.000000, 72.000000);
	PlayerTextDrawSetSelectable(playerid,PullDraw[playerid][3], 0);

	PullDraw[playerid][4] = CreatePlayerTextDraw(playerid,214.000000, 275.000000, "LD_SPAC:white");
	PlayerTextDrawAlignment(playerid,PullDraw[playerid][4], 2);
	PlayerTextDrawBackgroundColor(playerid,PullDraw[playerid][4], 255);
	PlayerTextDrawFont(playerid,PullDraw[playerid][4], 4);
	PlayerTextDrawLetterSize(playerid,PullDraw[playerid][4], 0.500000, 1.000000);
	PlayerTextDrawColor(playerid,PullDraw[playerid][4], 255);
	PlayerTextDrawSetOutline(playerid,PullDraw[playerid][4], 0);
	PlayerTextDrawSetProportional(playerid,PullDraw[playerid][4], 1);
	PlayerTextDrawSetShadow(playerid,PullDraw[playerid][4], 1);
	PlayerTextDrawUseBox(playerid,PullDraw[playerid][4], 1);
	PlayerTextDrawBoxColor(playerid,PullDraw[playerid][4], 255);
	PlayerTextDrawTextSize(playerid,PullDraw[playerid][4], 202.000000, 70.000000);
	PlayerTextDrawSetSelectable(playerid,PullDraw[playerid][4], 0);

	PullDraw[playerid][5] = CreatePlayerTextDraw(playerid,280.000000, 275.000000, "LD_SPAC:white");
	PlayerTextDrawAlignment(playerid,PullDraw[playerid][5], 2);
	PlayerTextDrawBackgroundColor(playerid,PullDraw[playerid][5], 255);
	PlayerTextDrawFont(playerid,PullDraw[playerid][5], 4);
	PlayerTextDrawLetterSize(playerid,PullDraw[playerid][5], 0.500000, 1.000000);
	PlayerTextDrawColor(playerid,PullDraw[playerid][5], -65281);
	PlayerTextDrawSetOutline(playerid,PullDraw[playerid][5], 0);
	PlayerTextDrawSetProportional(playerid,PullDraw[playerid][5], 1);
	PlayerTextDrawSetShadow(playerid,PullDraw[playerid][5], 1);
	PlayerTextDrawUseBox(playerid,PullDraw[playerid][5], 1);
	PlayerTextDrawBoxColor(playerid,PullDraw[playerid][5], 255);
	PlayerTextDrawTextSize(playerid,PullDraw[playerid][5], 2.000000, 70.000000);
	PlayerTextDrawSetSelectable(playerid,PullDraw[playerid][5], 0);

	PullDraw[playerid][6] = CreatePlayerTextDraw(playerid,354.000000, 275.000000, "LD_SPAC:white");
	PlayerTextDrawAlignment(playerid,PullDraw[playerid][6], 2);
	PlayerTextDrawBackgroundColor(playerid,PullDraw[playerid][6], 255);
	PlayerTextDrawFont(playerid,PullDraw[playerid][6], 4);
	PlayerTextDrawLetterSize(playerid,PullDraw[playerid][6], 0.500000, 1.000000);
	PlayerTextDrawColor(playerid,PullDraw[playerid][6], -65281);
	PlayerTextDrawSetOutline(playerid,PullDraw[playerid][6], 0);
	PlayerTextDrawSetProportional(playerid,PullDraw[playerid][6], 1);
	PlayerTextDrawSetShadow(playerid,PullDraw[playerid][6], 1);
	PlayerTextDrawUseBox(playerid,PullDraw[playerid][6], 1);
	PlayerTextDrawBoxColor(playerid,PullDraw[playerid][6], 255);
	PlayerTextDrawTextSize(playerid,PullDraw[playerid][6], 2.000000, 70.000000);
	PlayerTextDrawSetSelectable(playerid,PullDraw[playerid][6], 0);

	PullDraw[playerid][7] = CreatePlayerTextDraw(playerid,247.000000, 281.000000, "7");
	PlayerTextDrawAlignment(playerid,PullDraw[playerid][7], 2);
	PlayerTextDrawBackgroundColor(playerid,PullDraw[playerid][7], 65535);
	PlayerTextDrawFont(playerid,PullDraw[playerid][7], 3);
	PlayerTextDrawLetterSize(playerid,PullDraw[playerid][7], 1.190000, 6.000000);
	PlayerTextDrawColor(playerid,PullDraw[playerid][7], -1);
	PlayerTextDrawSetOutline(playerid,PullDraw[playerid][7], 1);
	PlayerTextDrawSetProportional(playerid,PullDraw[playerid][7], 1);
	PlayerTextDrawSetSelectable(playerid,PullDraw[playerid][7], 0);

	PullDraw[playerid][8] = CreatePlayerTextDraw(playerid,319.000000, 281.000000, "7");
	PlayerTextDrawAlignment(playerid,PullDraw[playerid][8], 2);
	PlayerTextDrawBackgroundColor(playerid,PullDraw[playerid][8], 65535);
	PlayerTextDrawFont(playerid,PullDraw[playerid][8], 3);
	PlayerTextDrawLetterSize(playerid,PullDraw[playerid][8], 1.190000, 6.000000);
	PlayerTextDrawColor(playerid,PullDraw[playerid][8], -1);
	PlayerTextDrawSetOutline(playerid,PullDraw[playerid][8], 1);
	PlayerTextDrawSetProportional(playerid,PullDraw[playerid][8], 1);
	PlayerTextDrawSetSelectable(playerid,PullDraw[playerid][8], 0);

	PullDraw[playerid][9] = CreatePlayerTextDraw(playerid,389.000000, 281.000000, "7");
	PlayerTextDrawAlignment(playerid,PullDraw[playerid][9], 2);
	PlayerTextDrawBackgroundColor(playerid,PullDraw[playerid][9], 65535);
	PlayerTextDrawFont(playerid,PullDraw[playerid][9], 3);
	PlayerTextDrawLetterSize(playerid,PullDraw[playerid][9], 1.190000, 6.000000);
	PlayerTextDrawColor(playerid,PullDraw[playerid][9], -1);
	PlayerTextDrawSetOutline(playerid,PullDraw[playerid][9], 1);
	PlayerTextDrawSetProportional(playerid,PullDraw[playerid][9], 1);
	PlayerTextDrawSetSelectable(playerid,PullDraw[playerid][9], 0);

	PullDraw[playerid][10] = CreatePlayerTextDraw(playerid,319.000000, 249.000000, "ROTHSCHILD INC");
	PlayerTextDrawAlignment(playerid,PullDraw[playerid][10], 2);
	PlayerTextDrawBackgroundColor(playerid,PullDraw[playerid][10], -1);
	PlayerTextDrawFont(playerid,PullDraw[playerid][10], 2);
	PlayerTextDrawLetterSize(playerid,PullDraw[playerid][10], 0.410000, 2.099999);
	PlayerTextDrawColor(playerid,PullDraw[playerid][10], 65535);
	PlayerTextDrawSetOutline(playerid,PullDraw[playerid][10], 0);
	PlayerTextDrawSetProportional(playerid,PullDraw[playerid][10], 1);
	PlayerTextDrawSetShadow(playerid,PullDraw[playerid][10], 0);
	PlayerTextDrawSetSelectable(playerid,PullDraw[playerid][10], 0);

	PullDraw[playerid][11] = CreatePlayerTextDraw(playerid,318.000000, 247.000000, "ROTHSCHILD INC");
	PlayerTextDrawAlignment(playerid,PullDraw[playerid][11], 2);
	PlayerTextDrawBackgroundColor(playerid,PullDraw[playerid][11], -1);
	PlayerTextDrawFont(playerid,PullDraw[playerid][11], 2);
	PlayerTextDrawLetterSize(playerid,PullDraw[playerid][11], 0.410000, 2.099999);
	PlayerTextDrawColor(playerid,PullDraw[playerid][11], -1);
	PlayerTextDrawSetOutline(playerid,PullDraw[playerid][11], 0);
	PlayerTextDrawSetProportional(playerid,PullDraw[playerid][11], 1);
	PlayerTextDrawSetShadow(playerid,PullDraw[playerid][11], 0);
	PlayerTextDrawSetSelectable(playerid,PullDraw[playerid][11], 0);

}

CMD:slotsdayy(playerid, params[])
{
	new rand[3], randsymbol[3], winPrize, string[126];
	if(GetMoney(playerid) < 1000) return Error(playerid, "Kamu tidak memiliki $1000 untuk slot");
	TakeMoney(playerid, 1000);
	DisplayPullDraws(playerid);

	rand[0] = random(128);
	rand[1] = random(128);
	rand[2] = random(128);
	switch(rand[0])
	{
		case 1 .. 73: randsymbol[0] = 1;
		case 74 .. 78: randsymbol[0] = 2;
		case 79 .. 94: randsymbol[0] = 3;
		case 95 .. 107: randsymbol[0] = 4;
		case 108 .. 118: randsymbol[0] = 5;
		case 119 .. 126: randsymbol[0] = 6;
		case 127 .. 128: randsymbol[0] = 7;
	}
	switch(rand[1])
	{
		case 1 .. 73: randsymbol[1] = 1;
		case 74 .. 78: randsymbol[1] = 2;
		case 79 .. 94: randsymbol[1] = 3;
		case 95 .. 107: randsymbol[1] = 4;
		case 108 .. 118: randsymbol[1] = 5;
		case 119 .. 126: randsymbol[1] = 6;
		case 127 .. 128: randsymbol[1] = 7;
	}
	switch(rand[2])
	{
		case 1 .. 73: randsymbol[2] = 1;
		case 74 .. 78: randsymbol[2] = 2;
		case 79 .. 94: randsymbol[2] = 3;
		case 95 .. 107: randsymbol[2] = 4;
		case 108 .. 118: randsymbol[2] = 5;
		case 119 .. 126: randsymbol[2] = 6;
		case 127 .. 128: randsymbol[2] = 7;
	}
	
	format(string, sizeof(string), "%d", randsymbol[0]);
	PlayerTextDrawSetString(playerid, PullDraw[playerid][7], string);
	format(string, sizeof(string), "%d", randsymbol[1]);
	PlayerTextDrawSetString(playerid, PullDraw[playerid][8], string);
	format(string, sizeof(string), "%d", randsymbol[2]);
	PlayerTextDrawSetString(playerid, PullDraw[playerid][9], string);
	if(randsymbol[0] == randsymbol[1] == randsymbol[2])
	{
		format(string, sizeof(string), "Congratulations, you won $%s", FormatMoney(1000*5));
		GiveMoney(playerid, 1000*5);
		SendClientMessage(playerid, COLOR_GREEN, string);
		
		return 1;
	}
	else
	{
		SendClientMessage(playerid, COLOR_RED, "You lose! Better luck, next time!");
	}
	
	return 1;
}

forward DisplayPullDraws(playerid);
public DisplayPullDraws(playerid)
{
	PlayerTextDrawShow(playerid, PullDraw[playerid][0]);
	PlayerTextDrawShow(playerid, PullDraw[playerid][1]);
	PlayerTextDrawShow(playerid, PullDraw[playerid][2]);
	PlayerTextDrawShow(playerid, PullDraw[playerid][3]);
	PlayerTextDrawShow(playerid, PullDraw[playerid][4]);
	PlayerTextDrawShow(playerid, PullDraw[playerid][5]);
	PlayerTextDrawShow(playerid, PullDraw[playerid][6]);
	PlayerTextDrawShow(playerid, PullDraw[playerid][7]);
	PlayerTextDrawShow(playerid, PullDraw[playerid][8]);
	PlayerTextDrawShow(playerid, PullDraw[playerid][9]);
	PlayerTextDrawShow(playerid, PullDraw[playerid][10]);
	PlayerTextDrawShow(playerid, PullDraw[playerid][11]);
	return 1;
}

forward RemovePullDraws(playerid);
public RemovePullDraws(playerid)
{

	PlayerTextDrawHide(playerid, PullDraw[playerid][0]);
	PlayerTextDrawHide(playerid, PullDraw[playerid][1]);
	PlayerTextDrawHide(playerid, PullDraw[playerid][2]);
	PlayerTextDrawHide(playerid, PullDraw[playerid][3]);
	PlayerTextDrawHide(playerid, PullDraw[playerid][4]);
	PlayerTextDrawHide(playerid, PullDraw[playerid][5]);
	PlayerTextDrawHide(playerid, PullDraw[playerid][6]);
	PlayerTextDrawHide(playerid, PullDraw[playerid][7]);
	PlayerTextDrawHide(playerid, PullDraw[playerid][8]);
	PlayerTextDrawHide(playerid, PullDraw[playerid][9]);
	PlayerTextDrawHide(playerid, PullDraw[playerid][10]);
	PlayerTextDrawHide(playerid, PullDraw[playerid][11]);
	return 1;
}