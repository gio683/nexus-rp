
function OnBisnisCreated(bid)
{
	Bisnis_Save(bid);
	return 1;
}

Bisnis_Save(id)
{
	new cQuery[2248];
	format(cQuery, sizeof(cQuery), "UPDATE bisnis SET owner='%s', name='%s', price='%d', type='%d', locked='%d', money='%d', prod='%d', bprice0='%s', bprice1='%s', bprice2='%s', bprice3='%s', bprice4='%s', bprice5='%s', bprice6='%s', bprice7='%s', bprice8='%s', bprice9='%s', bprice10='%s', bint='%d', extposx='%f', extposy='%f', extposz='%f', extposa='%f', intposx='%f', intposy='%f', intposz='%f', intposa='%f', pointx='%f', pointy='%f', pointz='%f', visit='%d', restock='%d', segel='%d', stream='%s', extvw='%d', extint='%d'",
	bData[id][bOwner],
	bData[id][bName],
	bData[id][bPrice],
	bData[id][bType],
	bData[id][bLocked],
	bData[id][bMoney],
	bData[id][bProd],
	bData[id][bP][0],
	bData[id][bP][1],
	bData[id][bP][2],
	bData[id][bP][3],
	bData[id][bP][4],
	bData[id][bP][5],
	bData[id][bP][6],
	bData[id][bP][7],
	bData[id][bP][8],
	bData[id][bP][9],
	bData[id][bP][10],
	bData[id][bInt],
	bData[id][bExtposX],
	bData[id][bExtposY],
	bData[id][bExtposZ],
	bData[id][bExtposA],
	bData[id][bIntposX],
	bData[id][bIntposY],
	bData[id][bIntposZ],
	bData[id][bIntposA],
	bData[id][bPointX],
	bData[id][bPointY],
	bData[id][bPointZ],
	bData[id][bLastVisited],
	bData[id][bRestock],
	bData[id][bSegel],
	bData[id][bStream],
	bData[id][bExtVw],
	bData[id][bExtInt]);

	format(cQuery, sizeof(cQuery), "%s, vehiclemodel='%d|%d|%d|%f|%d|%d|%d|%f|%d|%d', vehiclepos='%.2f|%.2f|%.2f|%.2f', vehiclepos1='%.2f|%.2f|%.2f|%.2f'", 
	cQuery,
	bData[id][bVehicleModel][0],
	bData[id][bVehicleModel][1],
	bData[id][bVehicleFuel][0],
	bData[id][bVehicleHealth][0],
	bData[id][bVehicleStatus][0],
	bData[id][bVehicleProduct][0],
	bData[id][bVehicleFuel][1],
	bData[id][bVehicleHealth][1],
	bData[id][bVehicleStatus][1],
	bData[id][bVehicleProduct][1],
	bData[id][bVehiclePos][0],
	bData[id][bVehiclePos][1],
	bData[id][bVehiclePos][2],
	bData[id][bVehiclePos][3],
	bData[id][bVehiclePos1][0],
	bData[id][bVehiclePos1][1],
	bData[id][bVehiclePos1][2],
	bData[id][bVehiclePos1][3]
	);

	format(cQuery, sizeof(cQuery), "%s, garagepos='%.2f|%.2f|%.2f|%d' WHERE ID='%d'", 
	cQuery,
	BussinesGarage[id][ExtPos][0],
	BussinesGarage[id][ExtPos][1],
	BussinesGarage[id][ExtPos][2],
	BussinesGarage[id][BizGarage],
	id
	);
	return mysql_tquery(g_SQL, cQuery);
}
	
Player_OwnsBisnis(playerid, id)
{
	if(!IsPlayerConnected(playerid)) return 0;
	if(id == -1) return 0;
	if(!strcmp(bData[id][bOwner], pData[playerid][pName], true)) return 1;
	return 0;
}

// Player_BisnisCount(playerid)
// {
// 	#if LIMIT_PER_PLAYER != 0
//     new count;
// 	foreach(new i : Bisnis)
// 	{
// 		if(Player_OwnsBisnis(playerid, i)) count++;
// 	}

// 	return count;
// 	#else
// 	return 0;
// 	#endif
// }

Bisnis_Reset(id)
{
	format(bData[id][bOwner], MAX_PLAYER_NAME, "-");
	bData[id][bLocked] = 1;
    bData[id][bMoney] = 0;
	bData[id][bProd] = 0;
	bData[id][bLastVisited] = 0;
	bData[id][bRestock] = 0;
	Bisnis_Refresh(id);
}

GetOwnedBisnis(playerid)
{
	new tmpcount;
	foreach(new bid : Bisnis)
	{
	    if(!strcmp(bData[bid][bOwner], ReturnName(playerid), true))
	    {
     		tmpcount++;
		}
	}
	return tmpcount;
}

ReturnPlayerBisnisID(playerid, hslot)
{
	new tmpcount;
	if(hslot < 1 && hslot > LIMIT_PER_PLAYER) return -1;
	foreach(new bid : Bisnis)
	{
	    if(!strcmp(ReturnName(playerid), bData[bid][bOwner], true))
	    {
     		tmpcount++;
       		if(tmpcount == hslot)
       		{
        		return bid;
  			}
	    }
	}
	return -1;
}

Bisnis_BuyMenu(playerid, bizid)
{
    if(bizid <= -1 )
        return 0;

    static
        string[999];

    switch(bData[bizid][bType])
    {
		case 1:
        {
            format(string, sizeof(string), "Fried Chicken (Menu +12)  - $%s\nPizza Stack (Menu +45)  - $%s\nPatty Burger (Menu +60)  - $%s\nSprunk (Energy Drink) - $%s",
				FormatMoney(bData[bizid][bP][0]),
                FormatMoney(bData[bizid][bP][1]),
                FormatMoney(bData[bizid][bP][2]),
                FormatMoney(bData[bizid][bP][3])
            );
            Dialog_Show(playerid, BisnisPlayerBuyProd, DIALOG_STYLE_LIST, ReplaceString(bData[bizid][bName]), string, "Buy", "Cancel");
        }
        case 2:
        {
            format(string, sizeof(string), "(Snack) - $%s\n(Water) - $%s\n(Bandage) - $%s\n(Gas Fuel) - $%s",
				FormatMoney(bData[bizid][bP][0]),
                FormatMoney(bData[bizid][bP][1]),
                FormatMoney(bData[bizid][bP][2]),
                FormatMoney(bData[bizid][bP][3])
            );
            Dialog_Show(playerid, BisnisPlayerBuyProd, DIALOG_STYLE_LIST, ReplaceString(bData[bizid][bName]), string, "Buy", "Cancel");
        }
        case 3:
        {
            format(string, sizeof(string), "(Clothes) - $%s\n(Accessory) - $%s\n(Bandana) - $%s\n(Helmet) - $%s",
				FormatMoney(bData[bizid][bP][0]),
                FormatMoney(bData[bizid][bP][1]),
                FormatMoney(bData[bizid][bP][2]),
                FormatMoney(bData[bizid][bP][3])
            );
            Dialog_Show(playerid, BisnisPlayerBuyProd, DIALOG_STYLE_LIST, ReplaceString(bData[bizid][bName]), string, "Buy", "Cancel");
        }
        case 4:
        {
            format(string, sizeof(string), "(Baseball bat) - $%s\n(Shovel) - $%s\n(Cane) - $%s\n(Fish Tool)- $%s\n(Umpan)- $%s",
				FormatMoney(bData[bizid][bP][0]),
                FormatMoney(bData[bizid][bP][1]),
                FormatMoney(bData[bizid][bP][2]),
                FormatMoney(bData[bizid][bP][3]),
                FormatMoney(bData[bizid][bP][4])
            );
            Dialog_Show(playerid, BisnisPlayerBuyProd, DIALOG_STYLE_LIST, ReplaceString(bData[bizid][bName]), string, "Buy", "Cancel");
        }
		case 5:
        {
            format(string, sizeof(string), "(Handphone) - $%s\n(Boombox) - $%s\n(Phone Credit (1000)) - $%s\n(Portable Radio)- $%s\n(Kouta 10GB)- $%s",
				FormatMoney(bData[bizid][bP][0]),
                FormatMoney(bData[bizid][bP][1]),
                FormatMoney(bData[bizid][bP][2]),
                FormatMoney(bData[bizid][bP][3]),
                FormatMoney(bData[bizid][bP][4])
            );
            Dialog_Show(playerid, BisnisPlayerBuyProd, DIALOG_STYLE_LIST, ReplaceString(bData[bizid][bName]), string, "Buy", "Cancel");
        }
		case 6:
        {
            format(string, sizeof(string), "(GYM Membership) - $%s\n(Fight Style) - $%s",
				FormatMoney(bData[bizid][bP][0]),
				FormatMoney(bData[bizid][bP][1]) 
            );
            Dialog_Show(playerid, BisnisPlayerBuyProd, DIALOG_STYLE_LIST, ReplaceString(bData[bizid][bName]), string, "Buy", "Cancel");
        }
		// case 7:
        // {
        //     format(string, sizeof(string), "%s (Weapon AK47) - $%s\n%s (Weapon MP5) - $%s\n%s (Weapon Desert Eagle) - $%s\n%s (Weapon Shotgun) - $%s",
        //         ReplaceString(bData[bizid][bPName0]),
		// 		FormatMoney(bData[bizid][bP][0]),
		// 		ReplaceString(bData[bizid][bPName1]),
        //         FormatMoney(bData[bizid][bP][1]),
		// 		ReplaceString(bData[bizid][bPName2]),
        //         FormatMoney(bData[bizid][bP][2]),
		// 		ReplaceString(bData[bizid][bPName3]),
        //         FormatMoney(bData[bizid][bP][3])
        //     );
        //     Dialog_Show(playerid, BisnisPlayerBuyProd, DIALOG_STYLE_LIST, ReplaceString(bData[bizid][bName]), string, "Buy", "Cancel");
        // }
    }
    return 1;
}

Bisnis_ProductMenu(playerid, bizid)
{
    if(bizid <= -1)
        return 0;

    static
        string[512];

    switch (bData[bizid][bType])
    {
        case 1:
        {
            format(string, sizeof(string), "Fried Chicken (Menu +12)  - $%s\nPizza Stack (Menu +45)  - $%s\nPatty Burger (Menu +60)  - $%s\nSprunk (Energy Drink) - $%s",
				FormatMoney(bData[bizid][bP][0]),
                FormatMoney(bData[bizid][bP][1]),
                FormatMoney(bData[bizid][bP][2]),
                FormatMoney(bData[bizid][bP][3])
            );
            Dialog_Show(playerid, BisnisSetProd, DIALOG_STYLE_LIST, ReplaceString(bData[bizid][bName]), string, "Change", "Cancel");
        }
        case 2:
        {
            format(string, sizeof(string), "(Snack) - $%s\n(Water) - $%s\n(Bandage) - $%s\n(Gas Fuel) - $%s",
				FormatMoney(bData[bizid][bP][0]),
                FormatMoney(bData[bizid][bP][1]),
                FormatMoney(bData[bizid][bP][2]),
                FormatMoney(bData[bizid][bP][3])
            );
            Dialog_Show(playerid, BisnisSetProd, DIALOG_STYLE_LIST, ReplaceString(bData[bizid][bName]), string, "Change", "Cancel");
        }
        case 3:
        {
            format(string, sizeof(string), "(Clothes) - $%s\n(Accessory) - $%s\n(Bandana) - $%s\n(Helmet) - $%s",
				FormatMoney(bData[bizid][bP][0]),
                FormatMoney(bData[bizid][bP][1]),
                FormatMoney(bData[bizid][bP][2]),
                FormatMoney(bData[bizid][bP][3])
            );
            Dialog_Show(playerid, BisnisSetProd, DIALOG_STYLE_LIST, ReplaceString(bData[bizid][bName]), string, "Change", "Cancel");
        }
        case 4:
        {
            format(string, sizeof(string), "(Baseball bat) - $%s\n(Shovel) - $%s\n(Cane) - $%s\n(Fish Tool)- $%s\n(Umpan)- $%s",
				FormatMoney(bData[bizid][bP][0]),
                FormatMoney(bData[bizid][bP][1]),
                FormatMoney(bData[bizid][bP][2]),
                FormatMoney(bData[bizid][bP][3]),
                FormatMoney(bData[bizid][bP][4])
            );
            Dialog_Show(playerid, BisnisSetProd, DIALOG_STYLE_LIST, ReplaceString(bData[bizid][bName]), string, "Change", "Cancel");
        }
		case 5:
        {
            format(string, sizeof(string), "(Handphone) - $%s\n(Boombox) - $%s\n(Phone Credit (1000)) - $%s\n(Portable Radio)- $%s\n(Kouta 10GB)- $%s",
				FormatMoney(bData[bizid][bP][0]),
                FormatMoney(bData[bizid][bP][1]),
                FormatMoney(bData[bizid][bP][2]),
                FormatMoney(bData[bizid][bP][3]),
                FormatMoney(bData[bizid][bP][4])
            );
            Dialog_Show(playerid, BisnisSetProd, DIALOG_STYLE_LIST, ReplaceString(bData[bizid][bName]), string, "Change", "Cancel");
        }
		case 6:
        {
            format(string, sizeof(string), "(GYM Membership) - $%s\n(Fight Style) - $%s",
				FormatMoney(bData[bizid][bP][0]),
				FormatMoney(bData[bizid][bP][1]) 
            );
            Dialog_Show(playerid, BisnisSetProd, DIALOG_STYLE_LIST, ReplaceString(bData[bizid][bName]), string, "Change", "Cancel");
        }
		// case 7:
        // {
        //     format(string, sizeof(string), "%s (Weapon AK47) - $%s\n%s (Weapon MP5) - $%s\n%s (Weapon Desert Eagle) - $%s\n%s (Weapon Shotgun) - $%s",
        //         ReplaceString(bData[bizid][bPName0]),
		// 		FormatMoney(bData[bizid][bP][0]),
		// 		ReplaceString(bData[bizid][bPName1]),
        //         FormatMoney(bData[bizid][bP][1]),
		// 		ReplaceString(bData[bizid][bPName2]),
        //         FormatMoney(bData[bizid][bP][2]),
		// 		ReplaceString(bData[bizid][bPName3]),
        //         FormatMoney(bData[bizid][bP][3])
        //     );
        //     Dialog_Show(playerid, BisnisSetProd, DIALOG_STYLE_LIST, ReplaceString(bData[bizid][bName]), string, "Change", "Cancel");
        // }
    }
    return 1;
}

Bisnis_ProductMenuName(playerid, bizid)
{
    if(bizid <= -1)
        return 0;

    static
        string[512];

    switch (bData[bizid][bType])
    {
        case 1:
        {
            format(string, sizeof(string), "Fried Chicken (Menu +12)  - $%s\nPizza Stack (Menu +45)  - $%s\nPatty Burger (Menu +60)  - $%s\nSprunk (Energy Drink) - $%s",
				FormatMoney(bData[bizid][bP][0]),
                FormatMoney(bData[bizid][bP][1]),
                FormatMoney(bData[bizid][bP][2]),
                FormatMoney(bData[bizid][bP][3])
            );
            Dialog_Show(playerid, BizEditProdName, DIALOG_STYLE_LIST, ReplaceString(bData[bizid][bName]), string, "Change", "Cancel");
        }
        case 2:
        {
            format(string, sizeof(string), "(Snack) - $%s\n(Water) - $%s\n(Bandage) - $%s\n(Gas Fuel) - $%s",
				FormatMoney(bData[bizid][bP][0]),
                FormatMoney(bData[bizid][bP][1]),
                FormatMoney(bData[bizid][bP][2]),
                FormatMoney(bData[bizid][bP][3])
            );
            Dialog_Show(playerid, BizEditProdName, DIALOG_STYLE_LIST, ReplaceString(bData[bizid][bName]), string, "Change", "Cancel");
        }
        case 3:
        {
            format(string, sizeof(string), "(Clothes) - $%s\n(Accessory) - $%s\n(Bandana) - $%s\n(Helmet) - $%s",
				FormatMoney(bData[bizid][bP][0]),
                FormatMoney(bData[bizid][bP][1]),
                FormatMoney(bData[bizid][bP][2]),
                FormatMoney(bData[bizid][bP][3])
            );
            Dialog_Show(playerid, BizEditProdName, DIALOG_STYLE_LIST, ReplaceString(bData[bizid][bName]), string, "Change", "Cancel");
        }
        case 4:
        {
            format(string, sizeof(string), "(Baseball bat) - $%s\n(Shovel) - $%s\n(Cane) - $%s\n(Fish Tool)- $%s\n(Umpan)- $%s",
				FormatMoney(bData[bizid][bP][0]),
                FormatMoney(bData[bizid][bP][1]),
                FormatMoney(bData[bizid][bP][2]),
                FormatMoney(bData[bizid][bP][3]),
                FormatMoney(bData[bizid][bP][4])
            );
            Dialog_Show(playerid, BizEditProdName, DIALOG_STYLE_LIST, ReplaceString(bData[bizid][bName]), string, "Change", "Cancel");
        }
		case 5:
        {
            format(string, sizeof(string), "(Handphone) - $%s\n(Boombox) - $%s\n(Phone Credit (1000)) - $%s\n(Portable Radio)- $%s\n(Kouta 10GB)- $%s",
				FormatMoney(bData[bizid][bP][0]),
                FormatMoney(bData[bizid][bP][1]),
                FormatMoney(bData[bizid][bP][2]),
                FormatMoney(bData[bizid][bP][3]),
                FormatMoney(bData[bizid][bP][4])
            );
            Dialog_Show(playerid, BizEditProdName, DIALOG_STYLE_LIST, ReplaceString(bData[bizid][bName]), string, "Change", "Cancel");
        }
		case 6:
        {
            format(string, sizeof(string), "(GYM Membership) - $%s\n(Fight Style) - $%s",
				FormatMoney(bData[bizid][bP][0]),
				FormatMoney(bData[bizid][bP][1]) 
            );
            Dialog_Show(playerid, BizEditProdName, DIALOG_STYLE_LIST, ReplaceString(bData[bizid][bName]), string, "Change", "Cancel");
        }
		// case 7:
        // {
        //     format(string, sizeof(string), "%s (Weapon AK47) - $%s\n%s (Weapon MP5) - $%s\n%s (Weapon Desert Eagle) - $%s\n%s (Weapon Shotgun) - $%s",
        //         ReplaceString(bData[bizid][bPName0]),
		// 		FormatMoney(bData[bizid][bP][0]),
		// 		ReplaceString(bData[bizid][bPName1]),
        //         FormatMoney(bData[bizid][bP][1]),
		// 		ReplaceString(bData[bizid][bPName2]),
        //         FormatMoney(bData[bizid][bP][2]),
		// 		ReplaceString(bData[bizid][bPName3]),
        //         FormatMoney(bData[bizid][bP][3])
        //     );
        //     Dialog_Show(playerid, BizEditProdName, DIALOG_STYLE_LIST, ReplaceString(bData[bizid][bName]), string, "Change", "Cancel");
        // }
    }
    return 1;
}

// Bisnis_ProductNameRefresh(id)
// {
//     if(id != -1)
//     {
// 		switch(bData[id][bType])
// 		{
// 			case 1:
// 			{
// 				if(strcmp(bData[id][bPName0], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName0], 128, "Fried Chicken(+25)");
// 				}
// 				if(strcmp(bData[id][bPName1], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName1], 128, "Pizza Stack(+45)");
// 				}
// 				if(strcmp(bData[id][bPName2], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName2], 128, "Patty Burger(+60)");
// 				}
// 				if(strcmp(bData[id][bPName3], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName3], 128, "Sprunk(+45)");
// 				}
// 			}
// 			case 2:
// 			{
// 				if(strcmp(bData[id][bPName0], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName0], 128, "Snack");
// 				}
// 				if(strcmp(bData[id][bPName1], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName1], 128, "Sprunk");
// 				}
// 				if(strcmp(bData[id][bPName2], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName2], 128, "Bandage");
// 				}
// 				if(strcmp(bData[id][bPName3], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName3], 128, "Gas Fuel");
// 				}
// 			}	
// 			case 3:
// 			{
// 				if(strcmp(bData[id][bPName0], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName0], 128, "Clothes");
// 				}
// 				if(strcmp(bData[id][bPName1], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName1], 128, "Accessory");
// 				}
// 				if(strcmp(bData[id][bPName2], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName2], 128, "Bandana");
// 				}
// 				if(strcmp(bData[id][bPName3], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName3], 128, "Helm");
// 				}
// 			}
// 			case 4:
// 			{	
// 				if(strcmp(bData[id][bPName0], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName0], 128, "Baseball Bat");
// 				}
// 				if(strcmp(bData[id][bPName1], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName1], 128, "Shovel");
// 				}
// 				if(strcmp(bData[id][bPName2], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName2], 128, "Cane");
// 				}
// 				if(strcmp(bData[id][bPName3], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName3], 128, "Fishing Tools");
// 				}
// 				if(strcmp(bData[id][bPName3], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName3], 128, "Umpan");
// 				}
// 			}
// 			case 5:
// 			{	
// 				if(strcmp(bData[id][bPName0], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName0], 128, "Handphone");
// 				}
// 				if(strcmp(bData[id][bPName1], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName1], 128, "boombox");
// 				}
// 				if(strcmp(bData[id][bPName2], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName2], 128, "Phone credit");
// 				}
// 				if(strcmp(bData[id][bPName3], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName3], 128, "Walkie talkie");
// 				}
// 				if(strcmp(bData[id][bPName3], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName3], 128, "Kouta 10GB");
// 				}
// 			}
// 			case 6:
// 			{	
// 				if(strcmp(bData[id][bPName0], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName0], 128, "GYM Membership");
// 				}
// 				if(strcmp(bData[id][bPName1], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName1], 128, "Fight Style");
// 				}
// 			}
// 			case 7:
// 			{	
// 				if(strcmp(bData[id][bPName0], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName0], 128, "AK47");
// 				}
// 				if(strcmp(bData[id][bPName1], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName1], 128, "MP5");
// 				}
// 				if(strcmp(bData[id][bPName2], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName2], 128, "Desert Eagle");
// 				}
// 				if(strcmp(bData[id][bPName3], "-"))
// 				{
// 				}
// 				else
// 				{
// 					format(bData[id][bPName3], 128, "Shotgun");
// 				}
// 			}
// 		}	
        
//     }
//     return 1;
// }

Bisnis_Type(bisid)
{
	if(bData[bisid][bType] == 1) // Fast Food
	{
	    switch(random(2))
		{
			case 0:
			{
				bData[bisid][bIntposX] = 363.22;
				bData[bisid][bIntposY] = -74.86;
				bData[bisid][bIntposZ] = 1001.50;
				bData[bisid][bIntposA] = 319.72;
				bData[bisid][bInt] = 10;
				bData[bisid][bPointX] = 376.8142;
				bData[bisid][bPointY] = -68.0401;
				bData[bisid][bPointZ] = 1001.5151;
			}
			case 1: // ,,
			{
				bData[bisid][bIntposX] = 372.34;
				bData[bisid][bIntposY] = -133.25;
				bData[bisid][bIntposZ] = 1001.49;
				bData[bisid][bIntposA] = 4.80;
				bData[bisid][bInt] = 5;
				bData[bisid][bPointX] = 375.4402;
				bData[bisid][bPointY] = -119.9117;
				bData[bisid][bPointZ] = 1001.4995;
			} 
		}
	}
	if(bData[bisid][bType] == 2) //Market
	{
	    switch(random(2))
		{
			case 0: // 1.9983,-29.0117,1003.5494
			{
				bData[bisid][bIntposX] = 5.73;
				bData[bisid][bIntposY] = -31.04;
				bData[bisid][bIntposZ] = 1003.54;
				bData[bisid][bIntposA] = 355.73;
				bData[bisid][bInt] = 10;
				bData[bisid][bPointX] = 1.9983;
				bData[bisid][bPointY] = -29.0117;
				bData[bisid][bPointZ] = 1003.5494;
			}
			case 1: //-23.4406,-55.6324,1003.5469
			{
				bData[bisid][bIntposX] = -26.68;
				bData[bisid][bIntposY] = -57.92;
				bData[bisid][bIntposZ] = 1003.54;
				bData[bisid][bIntposA] = 357.58;
				bData[bisid][bInt] = 6;
				bData[bisid][bPointX] = -23.4406;
				bData[bisid][bPointY] = -55.6324;
				bData[bisid][bPointZ] = 1003.5469;
			}
		}
	}
	if(bData[bisid][bType] == 3) //Clothes
	{
	    switch(random(2))
		{
			case 0: // 207.5234,-100.7358,1005.2578
			{
				bData[bisid][bIntposX] = 207.55;
				bData[bisid][bIntposY] = -110.67;
				bData[bisid][bIntposZ] = 1005.13;
				bData[bisid][bIntposA] = 0.16;
				bData[bisid][bInt] = 15;
				bData[bisid][bPointX] = 207.5234;
				bData[bisid][bPointY] = -100.7358;
				bData[bisid][bPointZ] = 1005.2578;
			}
			case 1: // 204.3724,-159.6976,1000.5234
			{
				bData[bisid][bIntposX] = 204.49;
				bData[bisid][bIntposY] = -168.26;
				bData[bisid][bIntposZ] = 1000.52;
				bData[bisid][bIntposA] = 358.74;
				bData[bisid][bInt] = 14;
				bData[bisid][bPointX] = 204.3724;
				bData[bisid][bPointY] = -159.6976;
				bData[bisid][bPointZ] = 1000.5234;
			}
		}
	}
	if(bData[bisid][bType] == 4) // Sportshop
	{ //203.7197,-50.0292,1001.8047,5.1475
		bData[bisid][bIntposX] = 203.7197;
		bData[bisid][bIntposY] = -50.0292;
		bData[bisid][bIntposZ] = 1001.8047;
		bData[bisid][bIntposA] = 5.1475;
		bData[bisid][bInt] = 1;
		bData[bisid][bPointX] = 203.8431;
		bData[bisid][bPointY] = -43.2778;
		bData[bisid][bPointZ] = 1001.8047;
	}
	if(bData[bisid][bType] == 5) // Electronic
	{ //-2240.468505,137.060440,1035.414062	
		bData[bisid][bIntposX] = -2240.3938;
		bData[bisid][bIntposY] = 137.3993;
		bData[bisid][bIntposZ] = 1035.4141;
		bData[bisid][bIntposA] = 270.2590;
		bData[bisid][bInt] = 6;
		bData[bisid][bPointX] = -2235.4143;
		bData[bisid][bPointY] = 130.1577;
		bData[bisid][bPointZ] = 1035.4141;
	}
	if(bData[bisid][bType] == 6) // GYM
	{ //-2240.468505,137.060440,1035.414062	
		bData[bisid][bIntposX] = 773.9973;
		bData[bisid][bIntposY] = -78.0601;
		bData[bisid][bIntposZ] = 1000.6616;
		bData[bisid][bIntposA] = 356.1021;
		bData[bisid][bInt] = 7;
		bData[bisid][bPointX] = 758.8568;
		bData[bisid][bPointY] = -77.8820;
		bData[bisid][bPointZ] = 1000.6514;
	}
	if(bData[bisid][bType] == 7) // Ammunation
	{ //286.148986,-40.644397,1001.515625
		bData[bisid][bIntposX] = 286.148986;
		bData[bisid][bIntposY] = -40.644397;
		bData[bisid][bIntposZ] = 1001.515625;
		bData[bisid][bIntposA] = 0;
		bData[bisid][bInt] = 1;
		bData[bisid][bPointX] = 295.4464;
		bData[bisid][bPointY] = -38.0804;
		bData[bisid][bPointZ] = 1001.5156;
	}
}

Bisnis_Refresh(id)
{
    if(id != -1)
    {
        if(IsValidDynamic3DTextLabel(bData[id][bLabel]))
            DestroyDynamic3DTextLabel(bData[id][bLabel]);

        if(IsValidDynamicPickup(bData[id][bPickup]))
            DestroyDynamicPickup(bData[id][bPickup]);
			
		if(IsValidDynamic3DTextLabel(bData[id][bLabelPoint]))
            DestroyDynamic3DTextLabel(bData[id][bLabelPoint]);

        if(IsValidDynamicPickup(bData[id][bPickPoint]))
            DestroyDynamicPickup(bData[id][bPickPoint]);
		
		if(IsValidDynamicCP(bData[id][bCP]))
			DestroyDynamicCP(bData[id][bCP]);

		if(IsValidDynamic3DTextLabel(BussinesGarage[id][GarageText]))
            DestroyDynamic3DTextLabel(BussinesGarage[id][GarageText]);

        if(IsValidDynamicPickup(BussinesGarage[id][GaragePick]))
            DestroyDynamicPickup(BussinesGarage[id][GaragePick]);

        static
        string[255], tstr[128];
		
		new type[128];
		if(bData[id][bType] == 1)
		{
			type= "Fast Food";
		}
		else if(bData[id][bType] == 2)
		{
			type= "Market";
		}
		else if(bData[id][bType] == 3)
		{
			type= "Clothes";
		}
		else if(bData[id][bType] == 4)
		{
			type= "Sportshop";
		}
		else if(bData[id][bType] == 5)
		{
			type= "Electronic";
		}
		else if(bData[id][bType] == 6)
		{
			type= "GYM";
		}
		else if(bData[id][bType] == 7)
		{
			type= "Ammunation";
		}
		else
		{
			type= "Unknow";
		}
        if(strcmp(bData[id][bOwner], "-"))
		{
			format(string, sizeof(string), "{00FFFF}[id:%d]\n{00FF00}%s{FFFFFF}\nOwner: {FFFF00}%s", id, ReplaceString(bData[id][bName]), bData[id][bOwner]);
			bData[id][bPickup] = CreateDynamicPickup(19133, 23, bData[id][bExtposX], bData[id][bExtposY], bData[id][bExtposZ]+0.2, 0, 0, _, 8.0);
        }
        else
        {
            format(string, sizeof(string), "{00FFFF}[id:%d]\n{00D900}this businesses for sale!\n{FFFF00}Type: {FFFFFF}%s\n{FFFFFF}Price: {00FF00}$%s\n{00D900}use '/buy' for buy this businesess", id, type, FormatMoney(bData[id][bPrice]), type);
            bData[id][bPickup] = CreateDynamicPickup(19133, 23, bData[id][bExtposX], bData[id][bExtposY], bData[id][bExtposZ]+0.2, 0, 0, _, 8.0);
        }
		if(bData[id][bSegel] == 1)
		{
			format(string, sizeof(string), "{00FFFF}[id:%d]\n{FF0000}This businesses sealed by authority\nOwner: {FFFF00}%s", id, bData[id][bOwner]);
			bData[id][bPickup] = CreateDynamicPickup(19133, 23, bData[id][bExtposX], bData[id][bExtposY], bData[id][bExtposZ]+0.2, 0, 0, _, 8.0);
		}
		bData[id][bPickPoint] = CreateDynamicPickup(1274, 23, bData[id][bPointX], bData[id][bPointY], bData[id][bPointZ]+0.2, id, bData[id][bInt], _, 4);
		if(BussinesGarage[id][BizGarage] > 0)
		{
			new str[212];
			format(str, sizeof(str), "{00FFFF}[ID:%d]\n"GREEN_E"Bussines Garage\n"WHITE_E"Use '/storeveh' to store vehicle\nUse '/takeveh' to take vehicle", id);
			BussinesGarage[id][GarageText] = CreateDynamic3DTextLabel(str, COLOR_GREEN, BussinesGarage[id][ExtPos][0], BussinesGarage[id][ExtPos][1], BussinesGarage[id][ExtPos][2]+0.5, 2.5, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0);
			BussinesGarage[id][GaragePick] = CreateDynamicPickup(1239, 23, BussinesGarage[id][ExtPos][0], BussinesGarage[id][ExtPos][1], BussinesGarage[id][ExtPos][2], -1, -1);
		}
		format(tstr, 128, "{00FFFF}[id:%d]\n"RED_E"Bisnis Point\n"LG_E"use '/buy' here", id);
		bData[id][bLabelPoint] = CreateDynamic3DTextLabel(tstr, COLOR_YELLOW, bData[id][bPointX], bData[id][bPointY], bData[id][bPointZ]+0.5, 3.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, id, bData[id][bInt]);
		bData[id][bCP] = CreateDynamicCP(bData[id][bExtposX], bData[id][bExtposY], bData[id][bExtposZ], 1, _, _, _, 3);
		bData[id][bLabel] = CreateDynamic3DTextLabel(string, COLOR_GREEN, bData[id][bExtposX], bData[id][bExtposY], bData[id][bExtposZ]+0.5, 2.5, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0);
	
		if(IsValidVehicle(bData[id][bVehicle][0])) DestroyVehicle(bData[id][bVehicle][0]);
		if(IsValidVehicle(bData[id][bVehicle][1])) DestroyVehicle(bData[id][bVehicle][1]);
		if(bData[id][bVehicleModel][0] != 0)
		{
			bData[id][bVehicle][0] = CreateVehicle(bData[id][bVehicleModel][0], bData[id][bVehiclePos][0], bData[id][bVehiclePos][1], bData[id][bVehiclePos][2], bData[id][bVehiclePos][3], -1, -1, VEHICLE_RESPAWN);
			CoreVehicles[bData[id][bVehicle][0]][vehBiz] = id;
			new str[52];
			format(str, sizeof(str), ""GREEN_E"BIZ-%d", id);
			SetVehicleNumberPlate(bData[id][bVehicle][0], str);
			if(bData[id][bVehicleStatus][0] == 1) {
				new rand = RandomEx(0, 1000);
				SetVehicleVirtualWorld(bData[id][bVehicle][0], rand);
			}
		}
		if(bData[id][bVehicleModel][1] != 0)
		{
			bData[id][bVehicle][1] = CreateVehicle(bData[id][bVehicleModel][1], bData[id][bVehiclePos1][0], bData[id][bVehiclePos1][1], bData[id][bVehiclePos1][2], bData[id][bVehiclePos1][3], -1, -1, VEHICLE_RESPAWN);
			CoreVehicles[bData[id][bVehicle][1]][vehBiz] = id;
			new str[52];
			format(str, sizeof(str), ""GREEN_E"BIZ-%d", id);
			SetVehicleNumberPlate(bData[id][bVehicle][1], str);
			if(bData[id][bVehicleStatus][1] == 1) {
				new rand = RandomEx(0, 1000);
				SetVehicleVirtualWorld(bData[id][bVehicle][1], rand);
			}
		}
	}
    return 1;
}

function LoadBisnis()
{
    static bid;
	new str[128];
	
	new rows = cache_num_rows(), owner[128], name[128], stream[128];
 	if(rows)
  	{
		for(new i; i < rows; i++)
		{
			cache_get_value_name_int(i, "ID", bid);
			cache_get_value_name(i, "owner", owner);
			format(bData[bid][bOwner], 128, owner);
			cache_get_value_name(i, "name", name);
			format(bData[bid][bName], 128, name);
			cache_get_value_name_int(i, "type", bData[bid][bType]);
			cache_get_value_name_int(i, "price", bData[bid][bPrice]);
			cache_get_value_name_float(i, "extposx", bData[bid][bExtposX]);
			cache_get_value_name_float(i, "extposy", bData[bid][bExtposY]);
			cache_get_value_name_float(i, "extposz", bData[bid][bExtposZ]);
			cache_get_value_name_float(i, "extposa", bData[bid][bExtposA]);
			cache_get_value_name_float(i, "intposx", bData[bid][bIntposX]);
			cache_get_value_name_float(i, "intposy", bData[bid][bIntposY]);
			cache_get_value_name_float(i, "intposz", bData[bid][bIntposZ]);
			cache_get_value_name_float(i, "intposa", bData[bid][bIntposA]);
			cache_get_value_name_int(i, "bint", bData[bid][bInt]);
			cache_get_value_name_int(i, "money", bData[bid][bMoney]);
			cache_get_value_name_int(i, "locked", bData[bid][bLocked]);
			cache_get_value_name_int(i, "prod", bData[bid][bProd]);
			cache_get_value_name_int(i, "bprice0", bData[bid][bP][0]);
			cache_get_value_name_int(i, "bprice1", bData[bid][bP][1]);
			cache_get_value_name_int(i, "bprice2", bData[bid][bP][2]);
			cache_get_value_name_int(i, "bprice3", bData[bid][bP][3]);
			cache_get_value_name_int(i, "bprice4", bData[bid][bP][4]);
			cache_get_value_name_int(i, "bprice5", bData[bid][bP][5]);
			cache_get_value_name_int(i, "bprice6", bData[bid][bP][6]);
			cache_get_value_name_int(i, "bprice7", bData[bid][bP][7]);
			cache_get_value_name_int(i, "bprice8", bData[bid][bP][8]);
			cache_get_value_name_int(i, "bprice9", bData[bid][bP][9]);
			cache_get_value_name_int(i, "bprice10", bData[bid][bP][10]);
			cache_get_value_name_float(i, "pointx", bData[bid][bPointX]);
			cache_get_value_name_float(i, "pointy", bData[bid][bPointY]);
			cache_get_value_name_float(i, "pointz", bData[bid][bPointZ]);
			cache_get_value_name_int(i, "visit", bData[bid][bLastVisited]);
			cache_get_value_name_int(i, "restock", bData[bid][bRestock]);
			cache_get_value_name_int(i, "segel", bData[bid][bSegel]);
			cache_get_value_name(i, "stream", stream);
			format(bData[bid][bStream], 128, stream);
			cache_get_value_name_int(i, "extvw", bData[bid][bExtVw]);
			cache_get_value_name_int(i, "extint", bData[bid][bExtInt]);
			cache_get_value(i, "vehiclemodel", str);
      		sscanf(str, "p<|>dddfdddfdd", bData[bid][bVehicleModel][0], bData[bid][bVehicleModel][1], bData[bid][bVehicleFuel][0], bData[bid][bVehicleHealth][0], bData[bid][bVehicleStatus][0], bData[bid][bVehicleProduct][0], bData[bid][bVehicleFuel][1], bData[bid][bVehicleHealth][1], bData[bid][bVehicleStatus][1], bData[bid][bVehicleProduct][1]);

			cache_get_value(i, "vehiclepos", str);
      		sscanf(str, "p<|>ffff", bData[bid][bVehiclePos][0], bData[bid][bVehiclePos][1], bData[bid][bVehiclePos][2], bData[bid][bVehiclePos][3]);

			cache_get_value(i, "vehiclepos1", str);
      		sscanf(str, "p<|>ffff", bData[bid][bVehiclePos1][0], bData[bid][bVehiclePos1][1], bData[bid][bVehiclePos1][2], bData[bid][bVehiclePos1][3]);
			
			cache_get_value(i, "garagepos", str);
      		sscanf(str, "p<|>fffd", BussinesGarage[bid][ExtPos][0], BussinesGarage[bid][ExtPos][1], BussinesGarage[bid][ExtPos][2], BussinesGarage[bid][BizGarage]);

			bData[bid][BiznisID] = bid;
			Bisnis_Refresh(bid);
			Iter_Add(Bisnis, bid);
		}
		printf("[Dynamic bisnis] %d Load.", rows);
	}
}

IsBizCar1(playerid, carid)
{
	foreach(new biz : Bisnis)
	{
		if(carid == bData[biz][bVehicle][0] && !Player_OwnsBisnis(playerid, biz) && !Business_IsEmployee(playerid, biz)) return 1;
	}
	return 0;
}

IsBizCar2(playerid, carid)
{
	foreach(new biz : Bisnis)
	{
		if(carid == bData[biz][bVehicle][1] && !Player_OwnsBisnis(playerid, biz) && !Business_IsEmployee(playerid, biz)) return 1;
	}
	return 0;
}

IsBizCarID(carid)
{
	for (new i = 0; i != MAX_BISNIS; i ++) if(bData[i][bVehicle][0] == carid || bData[i][bVehicle][1] == carid)
	    return i;
    return -1;
}

Business_IsEmployee(playerid, bizid) {
	new str[128], Cache: cache;
	format(str, sizeof(str), "SELECT * FROM `business_employee` WHERE `Name`='%s' AND `Biz`='%d'", ReturnName(playerid), bData[bizid][BiznisID]);
	cache = mysql_query(g_SQL, str);
	new result = cache_num_rows();
	cache_delete(cache);
	return result;
}

BusinessEmployee_Add(playerid, bizid)
{
	new str[128];
	format(str, sizeof(str), "INSERT INTO `business_employee` SET `Name`='%s', `Biz`='%d', `Time`=UNIX_TIMESTAMP()", ReturnName(playerid), bData[bizid][BiznisID]);
	mysql_tquery(g_SQL, str);
	return 1;
}

BusinessEmployee_Remove(id)
{
	new query[200];
	format(query,sizeof(query),"DELETE FROM `business_employee` WHERE `ID`='%d'", id);
	mysql_tquery(g_SQL, query);
	return 1;
}

BusinessEmployee_RemoveAll(bizid)
{
	new query[200];
	format(query,sizeof(query),"DELETE FROM `business_employee` WHERE `Biz`='%d'", bData[bizid][BiznisID]);
	mysql_tquery(g_SQL, query);
	return 1;
}

BusinessEmployee_GetCount(bizid)
{
	new query[144], Cache: check, count;
	mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM `business_employee` WHERE `Biz` = '%d'", bData[bizid][BiznisID]);
	check = mysql_query(g_SQL, query);
	new result = cache_num_rows();
	if(result) {
		for(new i; i != result; i++) {
			count++;
		}
	}
	cache_delete(check);
	return count;
}

Business_ShowEmployee(playerid, id, type = 0)
{
	new query[255], Cache: cache;
	format(query, sizeof(query), "SELECT * FROM `business_employee` WHERE `Biz`='%d'", bData[id][BiznisID]);
	cache = mysql_query(g_SQL, query);

	if(!cache_num_rows()) return Error(playerid, "There are no one employee for this business.");
	
	format(query, sizeof(query), "#\tName\tDate Added\n");
	for(new i; i < cache_num_rows(); i++) {
		new biz,
            time,
			name[24];

        cache_get_value_int(i, "ID", biz);
		cache_get_value_int(i, "Time", time);
		cache_get_value(i, "Name", name, sizeof(name));
		format(query, sizeof(query), "%s%d\t%s\t%s\n", query, biz, name, experieddate(time,3));
	}
	if (!type)
		Dialog_Show(playerid, ShowOnly, DIALOG_STYLE_TABLIST_HEADERS, "Business Employee", query, "Close", "");
	else
		Dialog_Show(playerid, Business_RemoveEmployee, DIALOG_STYLE_TABLIST_HEADERS, "Remove Employee", query, "Remove", "Close");

	cache_delete(cache);
	return 1;
}
