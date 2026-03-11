//CMD PEMERIH
CMD:changename(playerid, params[])
{
    if(pData[playerid][pFaction] != 2)
        return Error(playerid, "You must be a sags officer.");
        
	if(pData[playerid][pFactionRank] < 5)
		return Error(playerid, "Kamu Harus Berpangkat 5 sebagai Pemerintah!");
		
    new otherid, tmp[20];
	if(sscanf(params, "is[20]", otherid, tmp))
	{
	   	Usage(playerid, "/changename <ID/Name> <newname>");
	    return 1;
	}

	if(otherid == playerid)
		return Error(playerid, "Kamu tidak bisa mengubah nama kamu!");
		

 	if(!NearPlayer(playerid, otherid, 4.0))
        return Error(playerid, "The specified player is disconnected or not near you.");
        

	if(!IsPlayerConnected(otherid)) return Error(playerid, "Player Tidak Tersambung ke server!");
	if(pData[otherid][IsLoggedIn] == false)	return Error(playerid, "Player Tersebut tidak masuk ke server.");

	if(strlen(tmp) < 4) return Error(playerid, "Nama baru tidak bisa di bawah 4 characters!");
	if(strlen(tmp) > 20) return Error(playerid, "NAma Baru tidak bisa di atas 20 characters!");

	if(!IsValidName(tmp)) return Error(playerid, "Nama mengandung karakter yang tidak valid, harap periksa kembali!");
	new query[248];
	mysql_format(g_SQL, query, sizeof(query), "SELECT username FROM players WHERE username='%s'", tmp);
	mysql_tquery(g_SQL, query, "SetNameFaction", "iis", otherid, playerid, tmp);
	return 1;
}

// setname faction  todd
function SetNameFaction(otherplayer, playerid, nname[])
{
	if(!cache_num_rows())
	  {
		new oldname[24], newname[24], query[248];
		GetPlayerName(otherplayer, oldname, sizeof(oldname));

		mysql_format(g_SQL, query, sizeof(query), "UPDATE players SET username='%s' WHERE reg_id=%d", nname, pData[otherplayer][pID]);
		mysql_tquery(g_SQL, query);

		Servers(otherplayer, "Pemerintah %s telah mengganti nickname anda menjadi (%s)", ReturnName(playerid), nname);
		Info(otherplayer, "Pastikan anda mengingat dan mengganti nickname anda pada saat login kembali!");
		SendStaffMessage(COLOR_RED, "Pemerintah %s telah mengganti nickname player %s(%d) menjadi %s", ReturnName(playerid), oldname, otherplayer, nname);

		SetPlayerName(otherplayer, nname);
		GetPlayerName(otherplayer, newname, sizeof(newname));
		pData[otherplayer][pName] = newname;
	  }
	else
	{
	    // Name Exists
		Error(playerid, "Nama ini "DARK_E"'%s' "WHITE_E"sudah ada di database, silakan gunakan nama yang berbeda!", nname);
	}
    return 1;
}

CMD:sagsonline(playerid, params[])
{
	if(pData[playerid][pFaction] != 2)
        return Error(playerid, "Kamu harus menjadi sags officer.");
	if(pData[playerid][pFactionRank] < 1)
		return Error(playerid, "Kamu harus memiliki peringkat tertinggi!");
		
	new duty[16], lstr[1024];
	format(lstr, sizeof(lstr), "Name\tRank\tStatus\tDuty Time\n");
	foreach(new i: Player)
	{
		if(pData[i][pFaction] == 2)
		{
			switch(pData[i][pOnDuty])
			{
				case 0:
				{
					duty = "Off Duty";
				}
				case 1:
				{
					duty = ""BLUE_E"On Duty";
				}
			}
			format(lstr, sizeof(lstr), "%s%s(%d)\t%s(%d)\t%s\t%d detik", lstr, pData[i][pName], i, GetFactionRank(i), pData[i][pFactionRank], duty, pData[i][pOnDutyTime]);
			format(lstr, sizeof(lstr), "%s\n", lstr);
		}
	}
	format(lstr, sizeof(lstr), "%s\n", lstr);
	ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "SAGS Online", lstr, "Close", "");
	return 1;
}