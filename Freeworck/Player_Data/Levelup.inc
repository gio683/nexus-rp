CMD:levels(playerid, params[])
{
    new output[1000];

    format(output,sizeof(output),"Level\tHours\n");
    for(new i = pData[playerid][pLevel]; i <= 100; i++)
    {
        strcat(output, sprintf("%d\t%d\n", i, GetHoursLevel(i)));
    }
    Dialog_Show(playerid, ShowOnly, DIALOG_STYLE_TABLIST_HEADERS, "Level Requirement", output, "Close", "", "");
    return 1;
}

ptask PlayerLevelsUP[1000](playerid) {
	if(pData[playerid][pHours] > GetHoursLevel(pData[playerid][pLevel])) {
		pData[playerid][pLevel]++;
		SetPlayerScore(playerid, pData[playerid][pLevel]);
		ShowDiplay(playerid, "EXP", sprintf("~g~New level unlocked~n~~w~Now you're level ~r~%d", AccountData[playerid][pLevel]), 4);
	}
}

GetHoursLevel(Levels) {
	new level;
	switch(Levels)
	{
		case 1: {
			level = 4;
		}
		case 2: {
			level = 5;
		}
		case 3: {
			level = 10;
		}
		case 4: {
			level = 25;
		}
		case 5: {
			level = 50;
		}
		case 6: {
			level = 75;
		}
		case 7: {
			level = 150;
		}
		case 8: {
			level = 255;
		}
		case 9: {
			level = 300;
		}
		case 10: {
			level = 400;
		}
		case 11: {
			level = 500;
		}
		case 12: {
			level = 600;
		}
		case 13: {
			level = 700;
		}
		case 14: {
			level = 800;
		}
		case 15: {
			level = 900;
		}
		case 16: {
			level = 1000;
		}
		case 17: {
			level = 1100;
		}
		case 18: {
			level = 1200;
		}
		case 19: {
			level = 1300;
		}
		case 20: {
			level = 1400;
		}
		case 21: {
			level = 1500;
		}
		case 22: {
			level = 1600;
		}
		case 23: {
			level = 1700;
		}
		case 24: {
			level = 1800;
		}
		case 25: {
			level = 1900;
		}
		case 26: {
			level = 2000;
		}
		case 27: {
			level = 2100;
		}
		case 28: {
			level = 2200;
		}
		case 29: {
			level = 2300;
		}
		case 30: {
			level = 2400;
		}
		case 31: {
			level = 2500;
		}
		case 32: {
			level = 2600;
		}
		case 33: {
			level = 2700;
		}
		case 34: {
			level = 2800;
		}
		case 35: {
			level = 2900;
		}
		case 36: {
			level = 3000;
		}
		case 37: {
			level = 3100;
		}
		case 38: {
			level = 3200;
		}
		case 39: {
			level = 3300;
		}
		case 40: {
			level = 3400;
		}
		case 41: {
			level = 3500;
		}
		case 42: {
			level = 3600;
		}
		case 43: {
			level = 3700;
		}
		case 44: {
			level = 3800;
		}
		case 45: {
			level = 3900;
		}
		case 46: {
			level = 4000;
		}
		case 47: {
			level = 4100;
		}
		case 48: {
			level = 4200;
		}
		case 49: {
			level = 4300;
		}
		case 50: {
			level = 4400;
		}
		case 51: {
			level = 4500;
		}
		case 52: {
			level = 4600;
		}
		case 53: {
			level = 4700;
		}
		case 54: {
			level = 4800;
		}
		case 55: {
			level = 4900;
		}
		case 56: {
			level = 5000;
		}
		case 57: {
			level = 5100;
		}
		case 58: {
			level = 5200;
		}
		case 59: {
			level = 5300;
		}
		case 60: {
			level = 5400;
		}
		case 61: {
			level = 5500;
		}
		case 62: {
			level = 5600;
		}
		case 63: {
			level = 5700;
		}
		case 64: {
			level = 5800;
		}
		case 65: {
			level = 5900;
		}
		case 66: {
			level = 6000;
		}
		case 67: {
			level = 6100;
		}
		case 68: {
			level = 6200;
		}
		case 69: {
			level = 6300;
		}
		case 70: {
			level = 6400;
		}
		case 71: {
			level = 6500;
		}
		case 72: {
			level = 6600;
		}
		case 73: {
			level = 6700;
		}
		case 74: {
			level = 6800;
		}
		case 75: {
			level = 6900;
		}
		case 76: {
			level = 7000;
		}
		case 77: {
			level = 7100;
		}
		case 78: {
			level = 7200;
		}
		case 79: {
			level = 7300;
		}
		case 80: {
			level = 7400;
		}
		case 81: {
			level = 7500;
		}
		case 82: {
			level = 7600;
		}
		case 83: {
			level = 7700;
		}
		case 84: {
			level = 7800;
		}
		case 85: {
			level = 7900;
		}
		case 86: {
			level = 8000;
		}
		case 87: {
			level = 8100;
		}
		case 88: {
			level = 8200;
		}
		case 89: {
			level = 8300;
		}
		case 90: {
			level = 8400;
		}
		case 91: {
			level = 8500;
		}
		case 92: {
			level = 8600;
		}
		case 93: {
			level = 8700;
		}
		case 94: {
			level = 8900;
		}
		case 95: {
			level = 9000;
		}
		case 96: {
			level = 9100;
		}
		case 97: {
			level = 9200;
		}
		case 98: {
			level = 9300;
		}
		case 99: {
			level = 9400;
		}
		case 100: {
			level = 9500;
		}
	}
	return level;
}