CMD:resetkompensasi(playerid, params[])
{
    if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "Kamu belum login.");

    if(CheckAdmin(playerid, 6)) return PermissionError(playerid);
    if	(!AccountData[playerid][pAdminDuty])
		return ErrorMsg(playerid, "Tidak bisa menggunakan perintah admin saat tidak bertugas");

    foreach(new i : Player)
    {
        if(IsPlayerConnected(i))
        {
            AccountData[playerid][pKompensasi] = false;
            AccountData[playerid][pKompensasiDuration] = 0;
            AccountData[playerid][pKompensasiAmmount] = 0;
        }
    }
    new query[256];
    mysql_format(g_SQL, query,sizeof(query),"UPDATE `accounts` SET `kompensasi` = '0', `kompensasiduration` = '0', `kompensasiammount` = '0' WHERE `kompensasi` = '1'");
    mysql_tquery(g_SQL, query);

    SendAdminMessage(X11_LIGHTBLUE,"[AdmCmd] "RED"%s"LIGHTBLUE" mereset semua kompensasi untuk warga menjadi 0 = false", AccountData[playerid][pAdminname]);
    return 1;
}

CMD:createkompensasi(playerid, params[])
{
    if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "Kamu belum login.");

    if(CheckAdmin(playerid, 6)) return PermissionError(playerid);
    new
		jumlah, day;

    if	(!AccountData[playerid][pAdminDuty])
		return ErrorMsg(playerid, "Tidak bisa menggunakan perintah admin saat tidak bertugas");

	if(sscanf(params, "ddd", jumlah, day))
	    return SyntaxMsg(playerid, "/createkompensasi [jumlah] [hari]");

    foreach(new i : Player)
    {
        if(IsPlayerConnected(i))
        {
            AccountData[i][pKompensasi] = true;
            AccountData[i][pKompensasiDuration] = (gettime() + (day * 86400));
            AccountData[i][pKompensasiAmmount] = jumlah;

            SendCustomMessage(i, "SERVER", "Kamu mendapatkan kompensasi dari pemerintah Aesthetic, gunakan '"YELLOW"/kompensasi"WHITE"'");
        }
    }
    new query[256];
    mysql_format(g_SQL, query,sizeof(query),"UPDATE `players` SET `kompensasi` = '1', `kompensasiduration` = '%d', `kompensasiammount` = '%d' WHERE `kompensasi` = '0'", (gettime() + (day * 86400)), jumlah);
    mysql_tquery(g_SQL, query);

    SendAdminMessage(X11_LIGHTBLUE,"[AdmCmd] "RED"%s"LIGHTBLUE" memberikan kompensasi dengan jumlah $%d dengan expired sampai %s", AccountData[playerid][pAdminname], jumlah, GetDuration(gettime() - (gettime() + (day * 86400))));
    return 1;
}

CMD:kompensasi(playerid, params[])
{
    if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "Kamu belum login.");

    if(!AccountData[playerid][pKompensasi]) return ErrorMsg(playerid, "Tidak ada kompensasi yang dapat di klaim");
    if(AccountData[playerid][pKompensasiDuration] <= gettime()) return ErrorMsg(playerid, "Masa berlaku kompensasi telah berakhir %s", GetDuration(gettime() - AccountData[playerid][pKompensasiDuration]));


    GiveMoney(playerid, AccountData[playerid][pKompensasiAmmount]);
    Dialog_Show(playerid, DIALOG_SHOW, DIALOG_STYLE_MSGBOX, ""YELLOW_E""SERVER_NAME""WHITE_E" - Claim Kompensasi", ""WHITE_E"Jumlah Kompensasi: "GREEN_E"$%d\n"WHITE"Berhasil mengambil kompensasi dari pemerintah Nexus", AccountData[playerid][pKompensasiAmmount], "Close", "");

    MySQLUpdateInt(AccountData[playerid][pID], "kompensasi", AccountData[playerid][pKompensasi], "players");
    AccountData[playerid][pKompensasi] = false;
    AccountData[playerid][pKompensasiDuration] = 0;
    AccountData[playerid][pKompensasiAmmount] = 0;
    return 1;
}