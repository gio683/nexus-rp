forward DCC_DM(str[]);
public DCC_DM(str[])
{
    new DCC_Channel:PM;
	PM = DCC_GetCreatedPrivateChannel();
	DCC_SendChannelMessage(PM, str);
	return 1;
}

forward DCC_DM_EMBED(str[], pin, id[]);
public DCC_DM_EMBED(str[], pin, id[])
{
    new DCC_Channel:PM, query[200];
	PM = DCC_GetCreatedPrivateChannel();

	new DCC_Embed:embed = DCC_CreateEmbed(.title="Nexus Roleplay", .image_url="https://cdn.discordapp.com/attachments/130704664012g?ex=68fe921756008971173949/IMG-202510209ac44ceac5925625d083539e3692ed17bdb51fef9f23f77095099&4ceac5925625d083539e3692ed17bdb51fef9f23f77095099&");
	new str1[100], str2[100];

	format(str1, sizeof str1, "```\nHalo!\nUCP kamu berhasil terverifikasi,\nGunakan PIN dibawah ini untuk login ke Game```");
	DCC_SetEmbedDescription(embed, str1);
	format(str1, sizeof str1, "UCP");
	format(str2, sizeof str2, "\n```%s```", str);
	DCC_AddEmbedField(embed, str1, str2, bool:1);
	format(str1, sizeof str1, "PIN");
	format(str2, sizeof str2, "\n```%d```", pin);
	DCC_AddEmbedField(embed, str1, str2, bool:1);

	DCC_SendChannelEmbedMessage(PM, embed);

	mysql_format(g_SQL, query, sizeof query, "INSERT INTO `playerucp` (`ucp`, `verifycode`, `DiscordID`) VALUES ('%e', '%d', '%e')", str, pin, id);
	mysql_tquery(g_SQL, query);
	return 1;
}

forward CheckDiscordUCP(DiscordID[], Nama_UCP[]);
public CheckDiscordUCP(DiscordID[], Nama_UCP[])
{
	new rows = cache_num_rows();
	new DCC_Role: WARGA, DCC_Guild: guild, DCC_User: user, dc[100];
	new verifycode = RandomEx(111111, 988888);
	if(rows > 0)
	{
		return SendDiscordMessage(7, "```\n[INFO]: Nama UCP account tersebut sudah terdaftar```");
	}
	else
	{
		new ns[32];
		guild = DCC_FindGuildById("1307018915188178964");
		WARGA = DCC_FindRoleById("1307018915188178965");
		user = DCC_FindUserById(DiscordID);
		format(ns, sizeof(ns), "%s ", Nama_UCP);
		DCC_SetGuildMemberNickname(guild, user, ns);
		DCC_AddGuildMemberRole(guild, user, WARGA);

		format(dc, sizeof(dc),  "```\n[UCP]: %s is now Verified .```", Nama_UCP);
		SendDiscordMessage(7, dc);
		DCC_CreatePrivateChannel(user, "DCC_DM_EMBED", "sds", Nama_UCP, verifycode, DiscordID);
	}
	return 1;
}

forward CheckDiscordID(DiscordID[], Nama_UCP[]);
public CheckDiscordID(DiscordID[], Nama_UCP[])
{
	new rows = cache_num_rows(), ucp[20], dc[100];
	if(rows > 0)
	{
		cache_get_value_name(0, "ucp", ucp);

		format(dc, sizeof(dc),  "```\n[INFO]: Kamu sudah mendaftar UCP sebelumnya dengan nama %s```", ucp);
		return SendDiscordMessage(7, dc);
	}
	else 
	{
		new characterQuery[178];
		mysql_format(g_SQL, characterQuery, sizeof(characterQuery), "SELECT * FROM `playerucp` WHERE `ucp` = '%s'", Nama_UCP);
		mysql_tquery(g_SQL, characterQuery, "CheckDiscordUCP", "ss", DiscordID, Nama_UCP);
	}
	return 1;
}

DCMD:ucp(user, channel, params[])
{
	new id[21];
    if(channel != DCC_FindChannelById("1431764121157894255"))
		return 1;
    if(isnull(params)) 
		return DCC_SendChannelMessage(channel, "```\n[USAGE]: !ucp [UCP NAME]```");
	if(!IsValidNameUCP(params))
		return DCC_SendChannelMessage(channel, "```\nGunakan nama UCP bukan nama IC!```");
//	DCC_SendChannelMessage(channel, "**Accept Silahkan Cek PM Bot Discord HamZyy!**);
	
	DCC_GetUserId(user, id, sizeof id);
	new uname[33];
	DCC_GetUserName(user, uname);

	new zQuery[256];
	mysql_format(g_SQL, zQuery, sizeof(zQuery), "SELECT * FROM `playerucp` WHERE `discordID` = '%e' LIMIT 1", id);
	new Cache:ex = mysql_query(g_SQL, zQuery, true);
	new count = cache_num_rows();
	if(count > 0)
	{
		new str[256];
		format(str, sizeof(str), ":x: Hi [%s], Anda sudah pernah mengambil karcis dan sudah tidak bisa mengambil lagi terimakasih", uname);
		DCC_SendChannelMessage(channel, str);
	}
	else
	{
    	new characterQuery[178];
		mysql_format(g_SQL, characterQuery, sizeof(characterQuery), "SELECT * FROM `playerucp` WHERE `DiscordID` = '%s'", id);
		mysql_tquery(g_SQL, characterQuery, "CheckDiscordID", "ss", id, params);
		DCC_SendChannelMessage(channel, ":white_check_mark: Anda berhasil mengambil karcis dan terverifikasi silahkan cek pesan dm dari bot Nexus.");
	}
    cache_delete(ex);
	return 1;
}

DCMD:reffucp(user, channel, params[])
{
	new id[21];
    if(channel != DCC_FindChannelById("1431764121157894255"))
		return 1;
    if(isnull(params))
		return DCC_SendChannelMessage(channel, "```\n[USAGE]: !reffucp ucp name```");
	if(!IsValidNameUCP(params))
		return DCC_SendChannelMessage(channel, "```\nGunakan nama UCP bukan nama IC!```");
//	DCC_SendChannelMessage(channel, "**Accept Silahkan Cek PM Bot Discord HamZyy!**);

	DCC_GetUserId(user, id, sizeof id);
	new uname[33];
	DCC_GetUserName(user, uname);

	DCC_SendChannelMessage(channel, "Perintah berhasil disubmit, mohon tunggu hasil pemeriksaan dari kami!");
	new zQuery[256];
	mysql_format(g_SQL, zQuery, sizeof(zQuery), "SELECT * FROM `playerucp` WHERE `discordID` = '%e' LIMIT 1", id);
	new Cache:ex = mysql_query(g_SQL, zQuery, true);
	new count = cache_num_rows();
	if(count > 0)
	{
		new str[256];
		format(str, sizeof(str), "```:x: Hai %s, anda sudah pernah mendaftar dan tidak bisa lagi mengambil Karcis.Silahkan ke channel  untuk refund role dan di cek oleh staff!```", uname);
		DCC_SendChannelMessage(channel, str);
	}
	else
	{
    	new characterQuery[178];
		mysql_format(g_SQL, characterQuery, sizeof(characterQuery), "SELECT * FROM `playerucp` WHERE `DiscordID` = '%s'", id);
		mysql_tquery(g_SQL, characterQuery, "CheckDiscordID", "ss", id, params);
		DCC_SendChannelMessage(channel, ":white_check_mark: ```Ucp anda berhasil diverifikasi,silahkan cek pm dari Nexus Bot!```");
	}
    cache_delete(ex);
	return 1;
}
//command discord jail
forward ReffundUcp(DiscordID[], params[]);
public ReffundUcp(DiscordID[], params[])
{
	new rows = cache_num_rows(), ucp[200], DCC_User:user, DCC_Guild:guild, DCC_Role:WARGA;
	if(rows > 0)
	{
		new ns[32];
	    cache_get_value_name(0, "ucp", ucp);
		guild = DCC_FindGuildById("1307018915188178964");
		WARGA = DCC_FindRoleById("1307018915188178965");
		user = DCC_FindUserById(DiscordID);
		format(ns, sizeof(ns), "%s ", ucp);
		DCC_SetGuildMemberNickname(guild, user, ns);
		DCC_AddGuildMemberRole(guild, user, WARGA);

	    new DCC_Channel:ASU;
	    ASU = DCC_FindChannelById("1431764121157894255");
	    new DCC_Embed:embed = DCC_CreateEmbed(.title="ROLE REFFUND");
		new str1[1000];

		format(str1, sizeof str1, "\n[ROLE]: Halo **%s** Role citizen kamu saat ini sudah kembali\nSelamat datang kembali di Nexus Roleplay\n\nTerima kasih.", ucp);
		DCC_SetEmbedDescription(embed, str1);
		DCC_SetEmbedColor(embed, 0x004BFFFF);
	    DCC_SetEmbedFooter(embed, "Nexus Roleplay");
		DCC_SendChannelEmbedMessage(ASU, embed);
		return 1;
	}
	else
	{
	    cache_get_value_name(0, "ucp", ucp);
		guild = DCC_FindGuildById("1307018915188178964");
		WARGA = DCC_FindRoleById("1307018915188178965");

	    new DCC_Channel:ASU;
	    ASU = DCC_FindChannelById("1431764121157894255");
	    new DCC_Embed:embed = DCC_CreateEmbed(.title="ROLE DENIED");
		new str1[1000];

		format(str1, sizeof str1, "\n[ERROR]: Kamu belum pernah mendaftar diserver ini\nGunakan !register dichannel **createucp** untuk mendaftar");
		DCC_SetEmbedDescription(embed, str1);
		DCC_SetEmbedColor(embed, 0x004BFFFF);
	    DCC_SetEmbedFooter(embed, "Nexus Roleplay");
		DCC_SendChannelEmbedMessage(ASU, embed);
	}
	return 1;
}


DCMD:ojail(user, channel, params[])
{
    if(channel != DCC_FindChannelById("1217957551333707796"))
		return 1;
	new player[24], datez, tmp[50], PlayerName[MAX_PLAYER_NAME];
	if(sscanf(params, "s[24]ds[50]", player, datez, tmp))
		return DCC_SendChannelMessage(channel, "`USAGE: !ojail <name> <time in minutes)> <reason>`");

	if(strlen(tmp) > 50) return DCC_SendChannelMessage(channel, "`[NexusBOT]: Reason must be shorter than 50 characters.`");
	if(datez < 1 || datez > 60) return DCC_SendChannelMessage(channel, "`[NexusBOT]: Jail time must remain between 1 and 60 minutes`");

	foreach(new ii : Player)
	{
		GetPlayerName(ii, PlayerName, MAX_PLAYER_NAME);

	    if(strfind(PlayerName, player, true) != -1)
		{
			DCC_SendChannelMessage(channel, "`[NexusBOT]: Player tersebut online, gunakan !jail`");
	  		return 1;
	  	}
	}
	new query[512];
	mysql_format(g_SQL, query, sizeof(query), "SELECT reg_id FROM players WHERE username='%e'", player);
	mysql_tquery(g_SQL, query, "OJailPlayerDiscord", "ssi", player, tmp, datez);
	return 1;
}

//function ojail discord
function OJailPlayerDiscord(adminid, NameToJail[], jailReason[], jailTime, channel)
{
	if(cache_num_rows() < 1)
	{
		return Error(adminid, "Account {ffff00}'%s' "WHITE_E"does not exist.", NameToJail);
	}
	else
	{
	    new RegID, JailMinutes = jailTime * 60;
		cache_get_value_index_int(0, 0, RegID);
		SendClientMessageToAllEx(COLOR_RED, "Server: {ffff00}Admin %s telah menjail(offline) player %s selama %d menit. [Reason: %s]", pData[adminid][pAdminname], NameToJail, jailTime, jailReason);
		new query[512];
		mysql_format(g_SQL, query, sizeof(query), "UPDATE players SET jail=%d WHERE reg_id=%d", JailMinutes, RegID);
		mysql_tquery(g_SQL, query);
	}
	return 1;
}

//function jail discord dari discord
function JailPlayerDiscord(adminid, NameToJail[], jailReason[], jailTime)
{
	if(cache_num_rows() < 1)
	{
		return Error(adminid, "Account {ffff00}'%s' "WHITE_E"does not exist.", NameToJail);
	}
	else
	{
	    new RegID, JailMinutes = jailTime * 60;
		cache_get_value_index_int(0, 0, RegID);
		SendStaffMessage(COLOR_RED, "[%s] Succeeded Offline Jail with time %d From Discord with reason %s", NameToJail, JailMinutes, jailReason);
		new query[512];
		mysql_format(g_SQL, query, sizeof(query), "UPDATE players SET jail = '1', jail_time = '%d' WHERE reg_id = '%d'", JailMinutes, RegID);
		mysql_query(g_SQL, query);
	}
	return 1;
}

//command jail player dari discord
DCMD:jail(user, channel, params[])
{
	if(channel != DCC_FindChannelById("1217957551333707796"))
	return 1;
	if(channel != DCC_FindChannelById("1217957551333707796")) return DCC_SendChannelMessage(channel, "`Error you are not part of the admin team`");
	new player[24], datez, tmp[50];
	if(sscanf(params, "s[24]ds[50]", player, datez, tmp))
		return DCC_SendChannelMessage(channel, "`USAGE: !jail <name> <time in minutes> <reason>`");

	if(strlen(tmp) > 50) return DCC_SendChannelMessage(channel, "`Reason must be shorter than 50 characters.`");
	if(datez < 1 || datez > 60) return DCC_SendChannelMessage(channel, "`Jail time must remain between 1 and 60 minutes`");
	
	new query[512];
	mysql_format(g_SQL, query, sizeof(query), "SELECT reg_id FROM players WHERE username='%e'", player);
	mysql_tquery(g_SQL, query, "JailPlayerDiscord", "ssi", player, tmp, datez);
	return 1;
}

//pengumuman ke discord announcement
DCMD:pengumuman(user, channel, params[])
{
    if(channel != DCC_FindChannelById("1392412932624875602"))
		return 1;

	new DCC_Channel:Info;
   	Info = DCC_FindChannelById("1392412932624875602");
	if(isnull(params)) return DCC_SendChannelMessage(channel, "```PAKAI : !pengumuman [Text]```");

    new str[50000];
	format(str, sizeof(str), "%s", params);
	DCC_SendChannelMessage(Info, str);
	DCC_SendChannelMessage(channel, "```Pengumuman anda berhasil dikirimkan oleh Nexus Bot!```");
	return 1;
}


DCMD:admins(user, channel, params[])
{
	new count = 0, line3[1200];
	foreach(new i:Player)
	{
		if(pData[i][pAdmin] > 0)
		{
			format(line3, sizeof(line3), "%s\n%s(%s)\n", line3, pData[i][pName], pData[i][pAdminname], GetStaffRank(i));
			count++;
		}
	}
	if(count > 0)
	{
		new DCC_Embed:msgEmbed, msgField[256];
		format(msgField, sizeof(msgField), "```%s```", line3);
		msgEmbed = DCC_CreateEmbed("", "", "", "", 0x00ff00, "Admin online list", "", "", "");
		DCC_AddEmbedField(msgEmbed, "Admin Online In Nexus", msgField);
		DCC_SendChannelEmbedMessage(channel, msgEmbed);
	}
	else return DCC_SendChannelMessage(channel, "Tidak ada administrator di kota!");
	return 1;
}

//command discord kirim pesan ke dalam kota Nexus
DCMD:pesan(user, channel, params[])
{
    if(channel != DCC_FindChannelById("1360954728061862109"))
		return 1;
	new string[256];

	if(isnull(params)) return DCC_SendChannelMessage(channel, "/pesan [text]");
	format(string, sizeof(string), "{ffffff}[Discord] : %s ", params);
	SendClientMessageToAll(COLOR_YELLOW, string);
	DCC_SendChannelMessage(channel, "```Pesan anda berhasil dikirim ke dalam kota oleh Nexus Bot!```");
	return 1;
}

DCMD:ann(user, channel, params[])
{
	if(channel != DCC_FindChannelById("1392412932624875602"))
		return 1;

	if(isnull(params)) return DCC_SendChannelMessage(channel, "```!ann [text]```");

	new str[512];
	format(str, sizeof(str), "~w~%s", params);
	GameTextForAll(str, 7000, 3);

	new msgAnn[256];
	format(msgAnn, sizeof(msgAnn), "`[NexusBOT]: '%s' Berhasil ditampilkan`", params);
	DCC_SendChannelMessage(channel, msgAnn);
	return 1;
}


DCMD:setucp(user, channel, params[])
{
	new DCC_Channel:channelSetUCP;
	channelSetUCP = DCC_FindChannelById("1431764121157894255");

	if(channel != channelSetUCP) return DCC_SendChannelMessage(channel, "`[NexusBOT]: Error you are not part of the admin team`");
	new getNameIC[256], getNameUCP[12];
	if(sscanf(params, "s[256]s[12]", getNameIC, getNameUCP)) return DCC_SendChannelMessage(channel, "`[NexusBOT]: Usage !setucpuser [Name IC] [Name UCP]`");

	new setUCPQuery[178];
	mysql_format(g_SQL, setUCPQuery, sizeof setUCPQuery, "SELECT * FROM `playerucp` WHERE `uUserUcp` = '%s' LIMIT 1", getNameUCP);
	mysql_tquery(g_SQL, setUCPQuery, "CheckPlayerUCPex", "ss", getNameIC, getNameUCP);
	return 1;
}

DCMD:id(use, channel, params[])
{
	new otherid;
	new str[356];
	if(sscanf(params, "u", otherid))
	{
	    DCC_SendChannelMessage(channel, "USAGE: !id [ID/Name]");
 		return 1;
 	}
	//Servers(playerid, "Name: %s(ID: %d) | UCP Name: %s | Level: %d", pData[otherid][pName], otherid, pData[otherid][pUCP], pData[otherid][pLevel]);
	format(str, sizeof(str), "%sName: %s(ID: %d) | UCP Name: %s | Level: %d\n", str, pData[otherid][pName], otherid, pData[otherid][pUCP], pData[otherid][pLevel]);
	//format(str,sizeof(str),"Name: %s(ID: %d) | UCP Name: %s | Level: %d", pData[otherid][pName], otherid, pData[otherid][pUCP], pData[otherid][pLevel]);
	DCC_SendChannelMessage(channel, str);
	return 1;
}
