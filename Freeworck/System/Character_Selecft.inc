#define MAX_CHARS 1

new PlayerChar[MAX_PLAYERS][MAX_CHARS][MAX_PLAYER_NAME + 1];
new LevelChar[MAX_PLAYERS][MAX_CHARS];
new CharMoney[MAX_PLAYERS][MAX_CHARS];
new CharBankMoney[MAX_PLAYERS][MAX_CHARS];
new CharSkin[MAX_PLAYERS][MAX_CHARS];
new PlayerSelect[MAX_PLAYERS];
new PlayerSpawn[MAX_PLAYERS];

function CheckPlayerChar(playerid)
{
	cache_get_value_name_int(0, "extrac", AccountData[playerid][pExtraChar]);

	new query[256];
	format(query, sizeof(query), "SELECT `username`, `skin` FROM `players` WHERE `ucp`='%s' LIMIT %d;", AccountData[playerid][pUCP], MAX_CHARS + AccountData[playerid][pExtraChar]);
	mysql_tquery(g_SQL, query, "LoadCharacter", "d", playerid);
	return 1;
}
function LoadCharacter(playerid)
{
	for (new i = 0; i < MAX_CHARS; i ++)
	{
		PlayerChar[playerid][i][0] = EOS;
	}
	for (new i = 0; i < cache_num_rows(); i ++)
	{
		cache_get_value_name(i, "username", PlayerChar[playerid][i]);
		// cache_get_value_name_int(i, "level", LevelChar[playerid][i]);
		// cache_get_value_name_int(i, "money", CharMoney[playerid][i]);
		// cache_get_value_name_int(i, "bmoney", CharBankMoney[playerid][i]);
		cache_get_value_name_int(i, "skin", CharSkin[playerid][i]);
	}
  	ShowCharacterList(playerid);
  	return 1;
}

ShowCharacterList(playerid)
{
	SetSpawnInfo(playerid, NO_TEAM, CharSkin[playerid][PlayerSelect[playerid]], -1078.3149,660.6628,20.0922+0.1,271.3737, 0, 0, 0, 0, 0, 0);
	SpawnPlayer(playerid);

	PlayerSelect[playerid] = 0;
	
	// new str[32];

	if(PlayerChar[playerid][PlayerSelect[playerid]][0] != EOS)
	{
		new str[32];
		PlayerTextDrawSetString(playerid, LoginUi[playerid][35], "Spawn");
		
		format(str, sizeof(str), "%s", PlayerChar[playerid][PlayerSelect[playerid]]);
		PlayerTextDrawSetString(playerid, LoginUi[playerid][33], str);

		// format(str, sizeof(str), "Level : ~y~%d", LevelChar[playerid][PlayerSelect[playerid]]);
		// PlayerTextDrawSetString(playerid, PilihanKarakter[playerid][5], str);

		// format(str, sizeof(str), "Bank Money : ~g~%s", FormatMoney(CharBankMoney[playerid][PlayerSelect[playerid]]));
		// PlayerTextDrawSetString(playerid, PilihanKarakter[playerid][4], str);

		// format(str, sizeof(str), "Money : ~g~%s", FormatMoney(CharMoney[playerid][PlayerSelect[playerid]]));
		// PlayerTextDrawSetString(playerid, PilihanKarakter[playerid][1], str);
		ApplyAnimation(playerid, "Attractors", "Stepsit_in", 4.0, 0, 0, 0, 1, 0, 1);
	}
	else
	{
		PlayerTextDrawSetString(playerid, LoginUi[playerid][35], "Create");
		// PlayerTextDrawSetString(playerid, PilihanKarakter[playerid][5], "Level: ~y~-");
		// PlayerTextDrawSetString(playerid, PilihanKarakter[playerid][4], "Bank Money: ~g~-");
		// PlayerTextDrawSetString(playerid, PilihanKarakter[playerid][1], "Money: ~g~-");
        new randomskin = RandomEx(1, 255);
        SetPlayerSkin(playerid, randomskin);
        ApplyAnimation(playerid, "Attractors", "Stepsit_in", 4.0, 0, 0, 0, 1, 0, 1);
	}

    forex(ai, 4) 
    {
        PlayerTextDrawHide(playerid, PlayerConnect[playerid][ai]);
    }

	SetPlayerVirtualWorld(playerid, (playerid + 100));
	ShowCharter(playerid);	
	SelectTextDraw(playerid, COLOR_BLUE);
	return 1;
}

