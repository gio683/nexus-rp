static const MenuKacamata[] = 
{
    19006, 19007, 19008, 19009, 19010, 19011, 19012, 19013, 19014, 19015, 19016, 19017, 19018, 19019, 19020, 19021, 19022,
    19023, 19024, 19025, 19026, 19027, 19028, 19029, 19030, 19031, 19032, 19033, 19034, 19035
};

static const MenuTas[] =
{
    19424, 19274, 19518, 19077, 19517, 19317, 19318, 19319, 19520, 1550, 19592, 19621, 19622, 19623, 19624, 19625, 19626,
    19555, 19556, 19469, 19085, 19559, 19904, 19942, 19944, 11745, 19773, 18639, 18640, 18641, 18635, 18633, 3028, 11745, 19142
};

static const MenuTopi[] =
{
    11704, 19472, 18974, 19163, 19064, 19160, 19352, 19528, 19330, 19331, 18921, 18922, 18923, 18924, 18925, 18926, 18927,
    18928, 18929, 18930, 18931, 18932, 18933, 18934, 18935, 18939, 18940, 18941, 18942, 18943, 18944, 18945, 18946, 18947,
    18948, 18949, 18950, 18951, 18953, 18954, 18960, 18961, 19098, 19096, 18964, 18967, 18968, 18969, 19106, 19113, 19114,
    19115, 18970, 18638, 19553, 19558, 19554, 18971, 18972, 18973, 19101, 19116, 19117, 19118, 19119, 19120, 18952, 18645
};

static const MenuAksesoris[] =
{
    19801, 18891, 18892, 18893, 18894, 18895, 18896, 18897, 18898, 18899, 18900, 18901, 18902, 18903, 18904, 18905, 18906,
    18907, 18908, 18909, 18910, 18911, 18912, 18913, 18914, 18915, 18916, 18917, 18918, 18919, 18920, 19036, 19037, 19038,
    19557, 19039, 19040, 19041, 19042, 19043, 19044, 19045, 19046, 19047
};


stock ShowSkinSelectorTD(playerid, bool:showingSkinStore)
{
	if(showingSkinStore)
	{
        callcmd::clearchat(playerid, "");

        PlayerClothes[playerid][pClickSkin] = 0;
        PlayerClothes[playerid][pClickTopi] = 0;
        PlayerClothes[playerid][pClickKacamata] = 0;
        PlayerClothes[playerid][pClickAksesoris] = 0;
        PlayerClothes[playerid][pClickTas] = 0;

		forex(am, 64)
		{
			PlayerTextDrawShow(playerid, ClothresGrand[playerid][am]);
		}
        HideAllHbe(playerid);
        
		SelectTextDraw(playerid, COLOR_LBLUE);
		SetClothingCamera(playerid);

        // AccountData[playerid][pOnSelectPakaian] = 1;
        if(AccountData[playerid][pGender] == 1)
        {
            PlayerTextDrawSetString(playerid, ClothresGrand[playerid][12], sprintf("%02d/185", PlayerClothes[playerid][pClickSkin]));
            PlayerTextDrawSetString(playerid, ClothresGrand[playerid][13], sprintf("%02d", PlayerClothes[playerid][pClickSkin]));
        }
        else
        {
            PlayerTextDrawSetString(playerid, ClothresGrand[playerid][12], sprintf("%02d/77", PlayerClothes[playerid][pClickSkin]));
            PlayerTextDrawSetString(playerid, ClothresGrand[playerid][13], sprintf("%02d", PlayerClothes[playerid][pClickSkin]));
        }

        // AccountData[playerid][pOnSelectTopi] = 1;
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][21], sprintf("%02d/68", PlayerClothes[playerid][pClickTopi]));
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][22], sprintf("%02d", PlayerClothes[playerid][pClickTopi]));

        // AccountData[playerid][pOnSelectKacamata] = 1;
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][30], sprintf("%02d/30", PlayerClothes[playerid][pClickKacamata]));
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][31], sprintf("%02d", PlayerClothes[playerid][pClickKacamata]));

        // AccountData[playerid][pOnSelectAksesoris] = 1;
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][39], sprintf("%02d/35", PlayerClothes[playerid][pClickAksesoris]));
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][40], sprintf("%02d", PlayerClothes[playerid][pClickAksesoris]));

        // AccountData[playerid][pOnSelectTas] = 1;
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][48], sprintf("%02d/68", PlayerClothes[playerid][pClickTas]));
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][49], sprintf("%02d", PlayerClothes[playerid][pClickTas]));

	}
	else
	{
		AccountData[playerid][pOnSelectPakaian] = 0;
		AccountData[playerid][pOnSelectTopi] = 0;
		AccountData[playerid][pOnSelectKacamata] = 0;
		AccountData[playerid][pOnSelectAksesoris] = 0;
		AccountData[playerid][pOnSelectTas] = 0;

        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickTopi], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickKacamata], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickAksesoris], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickTas], 9);  

		forex(am, 64)
		{
			PlayerTextDrawHide(playerid, ClothresGrand[playerid][am]);
		}
        SetCameraBehindPlayer(playerid);
        TogglePlayerControllable(playerid, 1);        
        ShowHbeAll(playerid);
        CancelSelectTextDraw(playerid);
	}
	return 1;
}


Dialog:D_BUYTOPI(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		listitem++;
		new price = 150;
		PlayerToys[playerid][0][toy_model] = MenuTopi[PlayerClothes[playerid][pClickTopi]];
		PlayerToys[playerid][0][toy_bone] = listitem;
		PlayerToys[playerid][0][toy_status] = 1;
		SetPlayerAttachedObject(playerid, 0, PlayerToys[playerid][0][toy_model], listitem);
	           
	   	SuccesMsg(playerid, sprintf("Berhasil membeli Topi seharga: %s", FormatNumber(price)));
	}
	return 1;
}

Dialog:D_BUYKACAMATA(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		listitem++;
		new price = 150;
		PlayerToys[playerid][1][toy_model] = MenuKacamata[PlayerClothes[playerid][pClickKacamata]];
		PlayerToys[playerid][1][toy_bone] = listitem;
		PlayerToys[playerid][1][toy_status] = 1;
		SetPlayerAttachedObject(playerid, 1, PlayerToys[playerid][1][toy_model], listitem);
	           
	   	SuccesMsg(playerid, sprintf("Berhasil membeli Kacamata seharga: %s", FormatNumber(price)));
	}
	return 1;
}

Dialog:D_BUYAKSESORIS(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		listitem++;
		new price = 150;
		PlayerToys[playerid][2][toy_model] = MenuAksesoris[PlayerClothes[playerid][pClickAksesoris]];
		PlayerToys[playerid][2][toy_bone] = listitem;
		PlayerToys[playerid][2][toy_status] = 1;
		SetPlayerAttachedObject(playerid, 2, PlayerToys[playerid][2][toy_model], listitem);
	           
	   	SuccesMsg(playerid, sprintf("Berhasil membeli Aksesoris seharga: %s", FormatNumber(price)));
	}
	return 1;
}

Dialog:D_BUYTAS(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		listitem++;
		new price = 150;
		PlayerToys[playerid][3][toy_model] = MenuTas[PlayerClothes[playerid][pClickTas]];
		PlayerToys[playerid][3][toy_bone] = listitem;
		PlayerToys[playerid][3][toy_status] = 1;
		SetPlayerAttachedObject(playerid, 3, PlayerToys[playerid][3][toy_model], listitem);
	           
	   	SuccesMsg(playerid, sprintf("Berhasil membeli Tas seharga: %s", FormatNumber(price)));
	}
	return 1;
}