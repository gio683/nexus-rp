Dialog:DIALOG_MENUFLEECA(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				if(GetMoney(playerid) < 150) return Error(playerid, "Not enough money!");
				new query[128], rand = RandomEx(111111, 999999);
				new rek = rand+pData[playerid][pID];
				mysql_format(g_SQL, query, sizeof(query), "SELECT brek FROM players WHERE brek='%d'", rek);
				mysql_tquery(g_SQL, query, "BankRek", "id", playerid, rek);
				TakeMoney(playerid, 150);
				Server_AddMoney(150);
				ShowDiplay(playerid, "Banking", "You Regitser Account Visa", 4);
				return 1;
			}
			case 1:
			{
				HideAllHbe(playerid);
				SetTimerEx("ShowFleeca", 300, false, "dd", playerid);
			}
		}
	}
	return 1;
}


Dialog:DIALOG_EMOTELIST(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || pData[playerid][pInjured] == 1 || pData[playerid][pCuffed] == 1)
					return Error(playerid, "You can't do at this moment.");
				ApplyAnimation(playerid, "SHOP", "SHP_HandsUp_Scr", 4.1, 0, 0, 0, 1, 0);
			}
			case 1:
			{
				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || pData[playerid][pInjured] == 1 || pData[playerid][pCuffed] == 1)
					return Error(playerid, "You can't do at this moment.");
				ApplyAnimation(playerid, "ON_LOOKERS", "point_loop", 4.1, 1, 0, 0, 0, 0, 1);
			}
			case 2:
			{
				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || pData[playerid][pInjured] == 1 || pData[playerid][pCuffed] == 1)
					return Error(playerid, "You can't do at this moment.");
				ApplyAnimation(playerid, "ON_LOOKERS", "wave_loop", 4.1, 1, 0, 0, 0, 0, 1);
			}
			case 3:
			{
				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || pData[playerid][pInjured] == 1 || pData[playerid][pCuffed] == 1)
					return Error(playerid, "You can't do at this moment.");
				ApplyAnimation(playerid, "GANGS", "prtial_gngtlkD", 4.1, 1, 1, 1, 1, 1, 1);
			}
			case 4:
			{
				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || pData[playerid][pInjured] == 1 || pData[playerid][pCuffed] == 1)
					return Error(playerid, "You can't do at this moment.");
				ApplyAnimation(playerid, "DEALER", "DEALER_IDLE", 4.1, 1, 0, 0, 0, 0, 1);
			}
			case 5:
			{
				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || pData[playerid][pInjured] == 1 || pData[playerid][pCuffed] == 1)
					return Error(playerid, "You can't do at this moment.");
				SetPlayerAttachedObject(playerid, 3, 19317, 1, -0.131, 0.230, 0.117, -8.899, 30.900, 177.399, 0.74, 1, 0.717);
				ApplyAnimation(playerid, "CRACK", "Bbalbat_Idle_01", 4.0, 1, 0, 0, 0, 0, 1);
			}
			case 6:
			{
				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || pData[playerid][pInjured] == 1 || pData[playerid][pCuffed] == 1)
					return Error(playerid, "You can't do at this moment.");
				SetPlayerAttachedObject(playerid, 3, 367, 6, 0.000000, -0.025000, 0.066000, 0.000000, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000);
			}
			case 7:
			{
				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || pData[playerid][pInjured] == 1 || pData[playerid][pCuffed] == 1)
					return Error(playerid, "You can't do at this moment.");

				SetPlayerAttachedObject(playerid, 3, 1562, 1, -0.072, 0.000, 0.015, -54.299, 99.699, -131.399, 1,1,1);
				ApplyAnimation(playerid, "Attractors", "Stepsit_in", 4.0, 0, 0, 0, 1, 0, 1);
			}
			case 8:
			{
				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || pData[playerid][pInjured] == 1 || pData[playerid][pCuffed] == 1)
					return Error(playerid, "You can't do at this moment.");
				SetPlayerAttachedObject(playerid, 3, 19610, 6, -0.159, 0.444, 0.426, 0.000, -47.499, -56.200, 1,1,1);
				ApplyAnimation(playerid,"ped","Jetpack_Idle",4.0, 1, 0, 0, 0, 0, 1);
			}
			case 9:
			{
				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || pData[playerid][pInjured] == 1 || pData[playerid][pCuffed] == 1)
					return Error(playerid, "You can't do at this moment.");
				ApplyAnimation(playerid, "RAPPING", "Laugh_01", 4.0, 1, 0, 0, 0, 0, 1);
			}
			case 10:
			{
				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || pData[playerid][pInjured] == 1 || pData[playerid][pCuffed] == 1)
					return Error(playerid, "You can't do at this moment.");
				ApplyAnimation(playerid, "POLICE","Door_Kick",4.0,0,0,0,0,0);
			}
			case 11:
			{
				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || pData[playerid][pInjured] == 1 || pData[playerid][pCuffed] == 1)
					return Error(playerid, "You can't do at this moment.");
				ApplyAnimation(playerid, "GRAVEYARD", "mrnF_loop", 4.0, 1, 0, 0, 0, 0, 1);
			}
			case 12:
			{
				callcmd::animlist(playerid, "");
			}
			case 13:
			{
				callcmd::eprop(playerid, "");
			}
			case 14:
			{
				callcmd::astop(playerid, "");
			}
		}
	}
	return 1;
}

Dialog:DIALOG_ACTIONLIST(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
			    Dialog_Show(playerid, DIALOG_EMOTELIST, DIALOG_STYLE_LIST, "{2c3e50}Nexus {ffffff}- Emote Menu", "Angkat Tangan\nMenunjuk\nMelambaikan tangan\nBerbicara\nMelipatkan Tangan\nMain Gitar\nDuduk\nPegang Kamera\nPegang Mic\nKetawa\nTendang Orang\nNangis\nAnim List\nprop List\nStop Animation", "Pilih", "Batal");
			}
			case 1:
			{
			    ShowFactionMenu(playerid);
			}
		}
	}
	return 1;
}

Dialog:JUAL_DRACKWORK(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
			    callcmd::sellberlian(playerid, "");
			}
			case 1:
			{
			    callcmd::sellgold(playerid, "");
			}
		}
	}
	return 1;
}

//pasar
Dialog:DIALOG_JUALOILMAN(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				callcmd::jualminyakdayehrl(playerid, "");
			}
		}
	}
	return 1;
}

Dialog:DIALOG_JUALBUTCHER(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				callcmd::jualayam(playerid, "");
			}
		}
	}
	return 1;
}

Dialog:DIALOG_JUALMILK(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				callcmd::sellsusumahwa(playerid, "");
			}
		}
	}
	return 1;
}

Dialog:DIALOG_JUALTAILOR(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				callcmd::sellbajuadad(playerid, "");
			}
		}
	}
	return 1;
}

Dialog:DIALOG_JUALRECLYE(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				callcmd::sellalum(playerid, "");
			}
			case 1:
			{
				callcmd::sellplastik(playerid, "");
			}
			case 2:
			{
				callcmd::sellbaja(playerid, "");
			}
			case 3:
			{
				callcmd::sellkaret(playerid, "");
			}
			case 4:
			{
				callcmd::sellkaca(playerid, "");
			}
		}
	}
	return 1;
}

Dialog:DIALOG_JUALKAYU(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				callcmd::jualkayu(playerid, "");
			}
		}
	}
	return 1;
}

Dialog:DIALOG_JUALMINER(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
			    callcmd::sellemas(playerid, "");
			}
			case 1:
			{
			    callcmd::sellbesi(playerid, "");
			}
			case 2:
			{
				callcmd::selltembaga(playerid, "");
			}
		}
	}
	return 1;
}
//radial vehicle menu
Dialog:RadialVehicle(playerid, response, listitem, inputtext[])
{
    new
		vehicleid = GetPlayerVehicleID(playerid), id;

    if(response)
    {
        switch(listitem)
        {
            case 1:
            {
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {

                    if(!IsEngineVehicle(vehicleid))
                        return Error(playerid, "You're not inside of any engine vehicle!");

                    callcmd::engine(playerid, "");
                }
            }
            case 3:
            {
                new vvehicleid = GetNearestVehicle2(playerid);

                if(vvehicleid == INVALID_VEHICLE_ID)
                    return Error(playerid, "Kamu tidak berada dalam jangkauan kendaraan apa pun.");

                callcmd::hood(playerid, "");
            }
            case 4:
            {
                callcmd::lock(playerid, "");
            }
            case 5:
            {
                new vvehicleid = GetNearestVehicle2(playerid);

                if(vvehicleid == INVALID_VEHICLE_ID)
                    return Error(playerid, "Kamu tidak berada di belakang kendaraan apa pun!");

                callcmd::trunk(playerid, "");
            }
            case 6:
            {
                if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
                {
                    if(!IsEngineVehicle(vehicleid))
                        return Error(playerid, "Kendaraan ini tidak memiliki mesin!");

                    callcmd::light(playerid, "");
                }
            }
            case 7:
            {
                if(IsPlayerInAnyVehicle(playerid) && Helmet[playerid] == 0 && IsABike(vehicleid))
                {
                    Helmet[playerid] = 1;
                    SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s takes out a helmet and puts it on.", ReturnName(playerid));
                }
                else if(IsPlayerInAnyVehicle(playerid) && Helmet[playerid] == 1 && IsABike(vehicleid))
                {
                    Helmet[playerid] = 0;
                    SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s takes their seatbelt off and puts it away.", ReturnName(playerid));
                }
            }
            case 8:
            {
                if(IsPlayerInAnyVehicle(playerid) && Seatbelt{playerid} == 0 && !IsABike(GetPlayerVehicleID(playerid)))
                {
                    Seatbelt{playerid} = 1;
                    SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s takes out a seatbelt and puts it on.", ReturnName(playerid));

                }
                else if(IsPlayerInAnyVehicle(playerid) && Seatbelt{playerid} == 1 && !IsABike(GetPlayerVehicleID(playerid)))
                {
                    Seatbelt{playerid} = 0;
                    SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s takes their seatbelt off and puts it away.", ReturnName(playerid));
                }
            }
        }
    }
    return 1;
}

//spotify
Dialog:DIALOG_SPOTIFY(playerid, response, listitem, inputtext[])
{
	if(!response)
 	{
        SendClientMessage(playerid, COLOR_WHITE, " Anda membatalkan menggunakan Spotify");
    	return 1;
    }
	switch(listitem)
	{
		case 0:
  		{
  		    Dialog_Show(playerid,DIALOG_SPOTIFYOFICAL,DIALOG_STYLE_LIST,"Offical Nexus","Tresno liyane x dril\nYali yali x dril\nI Sad Back Nexus\n2019/2020","Pilih","Batal");
        }
		case 1:
  		{
  		    Dialog_Show(playerid,DIALOG_SPOTIFY1,DIALOG_STYLE_LIST,"Campur","minang 1\nminang 2\nAnother love\nNight Changes","Pilih","Batal");
        }
        case 2:
        {
            Dialog_Show(playerid,DIALOG_SPOTIFY2,DIALOG_STYLE_LIST,"Senang","Cupid\nIce On My Baby\nI'M Beggin","Pilih","Batal");
        }
        case 3:
        {
            Dialog_Show(playerid,DIALOG_SPOTIFY3,DIALOG_STYLE_LIST,"Healing","Reckles\nParty Favor\nAkon - Lonely\nLove Nwantiti","Pilih","Batal");
        }
        case 4:
        {
            Dialog_Show(playerid,DIALOG_SPOTIFY4,DIALOG_STYLE_LIST,"Hampa","Doin Time\nSweater Weather\nLittle Dark Age\nAfter Dark","Pilih","Batal");
		}
		case 5:
		{
		    Dialog_Show(playerid,DIALOG_SPOTIFY5,DIALOG_STYLE_LIST,"Tenang","Big Boys\nTwisted Nerve\nMiddle Of The Night","Pilih","Batal");
		}
		case 6:
		{
		    Dialog_Show(playerid,DIALOG_SPOTIFY6,DIALOG_STYLE_LIST,"DJ Indo","DJ Family Friendly\nPlay Date","Pilih","Batal");
		}
		case 7:
		{
		    Dialog_Show(playerid,DIALOG_SPOTIFY7,DIALOG_STYLE_LIST,"Musik 2020","DJ Family Friendly\nPlay Date","Pilih","Batal");
		}
		case 8:
		{
		    Dialog_Show(playerid,DIALOG_SPOTIFY8,DIALOG_STYLE_LIST,"Musik 2021","Infinity\nHeat Waves\nNight Changes\nWhy Don't We\nHappier\nHeres Your Perfect\nGhost\nEasy On Me\nKnow Me Too Well\nLet Me Down Slowly\nIndustry Baby\nToxic\nDouble Take","Pilih","Batal");
		}
		case 9:
		{
		    Dialog_Show(playerid,DIALOG_SPOTIFYSPECIAL,DIALOG_STYLE_LIST,"Special Music","Spesial 1\nSpesial 2[Creepy]","Pilih","Batal");
		}
		case 10:
		{
			Dialog_Show(playerid, DIALOG_LINK_SPO, DIALOG_STYLE_INPUT, "Name Youtube","Carilah lagu sesukan kamu lewat sini dengan tulis nama yang ada di yt","Pilih","Batal");

		}
		case 11:
		{
			TitleSpotify(playerid, "No Title.", 9999999);
			StopAudioStreamForPlayer(playerid);
		}
    }
	return 1;
}

Dialog:DIALOG_LINK_SPO(playerid, response, listitem, inputtext[]) // link
{
	if(response)
	{
		TitleSpotify(playerid, inputtext, 9999999);
		PlayOnlineAudio(playerid, inputtext);
	}
}

Dialog:DIALOG_SPOTIFYOFICAL(playerid, response, listitem, inputtext[]) // SEDIH
{
	if(!response)
    {
 		Dialog_Show(playerid, DIALOG_SPOTIFY, DIALOG_STYLE_LIST,"Spotify TOP Music","Offical Nexus\nSedih\nSenang\nHealing\nHampa\nSantai\nDJ Indo\nMusic 2020\nMusic 2021\nSpecial\nMasukan Nama Music\nStop Music","Pilih", "Batal");
	}
	if(response)
    {
        if(listitem == 0)
        {
			{

				TitleSpotify(playerid, "Tresno liyane x dril", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://a.top4top.io/m_3583c2alo1.mp3");
			}
		}
	 	if(listitem == 1)
        {
			{

				TitleSpotify(playerid, "Yalal yali yali x dril", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://l.top4top.io/m_3184wdda70.mp3");
			}
		}
	 	if(listitem == 2)
        {
			{

				TitleSpotify(playerid, "Penjaga hati x dril", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://k.top4top.io/m_3235k4q910.mp3");
			}
		}
	 	if(listitem == 3)
        {
			{

				TitleSpotify(playerid, "full album vibes", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://g.top4top.io/m_350949eql1.mp3");
			}
		}
	}
	return 1;
}

Dialog:DIALOG_SPOTIFY1(playerid, response, listitem, inputtext[]) // SEDIH
{
	if(!response)
    {
 		Dialog_Show(playerid, DIALOG_SPOTIFY, DIALOG_STYLE_LIST,"Spotify TOP Music","Offical Song\nSedih\nSenang\nHealing\nHampa\nSantai\nDJ Indo\nMusic 2020\nMusic 2021\nSpecial\nMasukan Nama Music\nStop Music","Pilih", "Batal");

	}
	if(response)
    {
        if(listitem == 0)
        {
			{

				TitleSpotify(playerid, "Minang 1", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://c.top4top.io/m_3589ey5eh1.mp3");
			}
		}
	 	if(listitem == 1)
        {
			{

				TitleSpotify(playerid, "Minang 2", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://h.top4top.io/m_35890wsjq1.mp3");
			}
		}
	 	if(listitem == 2)
        {
			{

				TitleSpotify(playerid, "Another love (slowed)😔", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://i.top4top.io/m_3593ykdu21.mp3");
			}
		}
	 	if(listitem == 3)
        {
			{

				TitleSpotify(playerid, "Night Changes ", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://b.top4top.io/m_3593v8jcw1.mp3");
			}
		}
	}
	return 1;
}

Dialog:DIALOG_SPOTIFY2(playerid, response, listitem, inputtext[]) // SENANG
{
    if(!response)
    {
        Dialog_Show(playerid, DIALOG_SPOTIFY, DIALOG_STYLE_LIST,"Spotify TOP Music","Offical Song\nSedih\nSenang\nHealing\nHampa\nSantai\nDJ Indo\nMusic 2020\nMusic 2021\nSpecial\nMasukan Nama Music\nStop Music","Pilih", "Batal");
	}
	if(response)
    {
        if(listitem == 0)
        {
			{

				TitleSpotify(playerid, "FIFTY FIFTY - Cupid", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/904EjX6qZXNwGrSsFrVacoEII97SuTLB");
			}
		}
		if(listitem == 1)
        {
			{

				TitleSpotify(playerid, "Yung Bleu - Ice On My Baby", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/AkSPMUW5wBdTVvJJpiVOC5Mbk2EBgVGK");
			}
		}
		if(listitem == 2)
        {
			{

				TitleSpotify(playerid, "Maneskin - I'm Beggin", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/XuTG9O6a8BYNNDpAyZoTqljPG1UX9J3E");
			}
		}
	}
	return 1;
}

Dialog:DIALOG_SPOTIFY3(playerid, response, listitem, inputtext[]) // Healing
{
    if(!response)
    {
 		Dialog_Show(playerid, DIALOG_SPOTIFY, DIALOG_STYLE_LIST,"Spotify TOP Music","Offical Song\nSedih\nSenang\nHealing\nHampa\nSantai\nDJ Indo\nMusic 2020\nMusic 2021\nSpecial\nMasukan Nama Music\nStop Music","Pilih", "Batal");
	}
	if(response)
    {
        if(listitem == 0)
        {
			{

				TitleSpotify(playerid, "Madison Beer - Reckles", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/MpIkrRMgKeKbd35L43V1CZ1QrfshL8Of");
			}
		}
		if(listitem == 1)
        {
			{

				TitleSpotify(playerid, "Billie Elish - Party Favor", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/6Ak10QvQgY5BtLRkCguCQLSr6ooHpFKj");
			}
		}
		if(listitem == 2)
        {
			{

				TitleSpotify(playerid, "Akon - Lonely", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/VqY511Y2TLtsVh0rSAq2Y4pgq809qzIb");
			}
		}
		if(listitem == 3)
        {
			{

				TitleSpotify(playerid, "CKay - Love Nwantiti", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/J6Yhp02pLnccbAkneLNg0ZyPppL1lLkz");
			}
		}
	}
	return 1;
}

Dialog:DIALOG_SPOTIFY4(playerid, response, listitem, inputtext[]) // HAMPA
{
    if(!response)
    {
 		Dialog_Show(playerid, DIALOG_SPOTIFY, DIALOG_STYLE_LIST,"Spotify TOP Music","Offical Song\nSedih\nSenang\nHealing\nHampa\nSantai\nDJ Indo\nMusic 2020\nMusic 2021\nSpecial\nMasukan Nama Music\nStop Music","Pilih", "Batal");
	}
	if(response)
    {
        if(listitem == 0)
        {
			{

				TitleSpotify(playerid, "Lana Del Rey - Doin Time", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/vudRRv7HJhgIFpGRVkcGWzoktHcPaF15");
			}
		}
		if(listitem == 1)
        {
			{

				TitleSpotify(playerid, "The Neigh - Sweater Weather", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/wBDS8N6rav26YS9ljP1cn7qFy1EJOv5W");
			}
		}
		if(listitem == 2)
        {
			{

				TitleSpotify(playerid, "MGMT - Little Dark Age", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/I2RCovJQCgpxoIKq4WHyvwOlOhmBoX7j");
			}
		}
		if(listitem == 3)
        {
			{

				TitleSpotify(playerid, "Mr.Kitty - After Dark", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/qCO24PtQU5R2wdPm3ediDRqJa6jHIfdM");
			}
		}
	}
	return 1;
}

Dialog:DIALOG_SPOTIFY5(playerid, response, listitem, inputtext[]) // TENANG / SANTAI
{
    if(!response)
    {
 		Dialog_Show(playerid, DIALOG_SPOTIFY, DIALOG_STYLE_LIST,"Spotify TOP Music","Offical Song\nSedih\nSenang\nHealing\nHampa\nSantai\nDJ Indo\nMusic 2020\nMusic 2021\nSpecial\nMasukan Nama Music\nStop Music","Pilih", "Batal");
	}
	if(response)
    {
        if(listitem == 0)
        {
			{

				TitleSpotify(playerid, "SZA - Big Boys", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/hqGatSxfi419Fcpsb3R99jTy4zbAorhW");
			}
		}
			if(listitem == 1)
        {
			{

				TitleSpotify(playerid, "Bernard Herrmann - Twisted Nerve", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/3nEBohB1ArIiRLwvMQHmdyajr5bC6XDw");
			}
		}
			if(listitem == 2)
        {
			{

				TitleSpotify(playerid, "Elley - Middle Of The Night", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/J87x5j0iZfhep6OOgudVtJh9FcwTiSIL");
			}
		}
	}
	return 1;
}

Dialog:DIALOG_SPOTIFY6(playerid, response, listitem, inputtext[]) // DJ INDO
{
    if(!response)
    {
       Dialog_Show(playerid, DIALOG_SPOTIFY, DIALOG_STYLE_LIST,"Spotify TOP Music","Offical Song\nSedih\nSenang\nHealing\nHampa\nSantai\nDJ Indo\nMusic 2020\nMusic 2021\nSpecial\nMasukan Nama Music\nStop Music","Pilih", "Batal");
    }
	if(response)
    {
        if(listitem == 0)
        {
			{

				TitleSpotify(playerid, "DJ Opus - DJ Family Friendly", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/pNlvLoSt5XFAXu9AL76JITvirvtUK7Ap");
			}
		}
			if(listitem == 1)
        {
			{

				TitleSpotify(playerid, "Melanie Martinez - Play Date", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/3ezpBBDZvAWFGxmLmP5nhYljdjpJtJMM");
		  	}
		}
	}
	return 1;
}

Dialog:DIALOG_SPOTIFY7(playerid, response, listitem, inputtext[]) // MUSIK 2020
{
    if(!response)
    {
       Dialog_Show(playerid, DIALOG_SPOTIFY, DIALOG_STYLE_LIST,"Spotify TOP Music","Offical Song\nSedih\nSenang\nHealing\nHampa\nSantai\nDJ Indo\nMusic 2020\nMusic 2021\nSpecial\nMasukan Nama Music\nStop Music","Pilih", "Batal");
	}
	if(response)
    {
        if(listitem == 0)
        {
			{

				TitleSpotify(playerid, "Belum Tersedia", 9999999);
				PlayAudioStreamForPlayer(playerid, "");
			}
		}
			if(listitem == 1)
        {
			{

				TitleSpotify(playerid, "Belum Tersedia", 9999999);
				PlayAudioStreamForPlayer(playerid, "");
		  	}
		}
	}
	return 1;
}

Dialog:DIALOG_SPOTIFY8(playerid, response, listitem, inputtext[]) // MUSIK 2021
{
    if(!response)
    {
       Dialog_Show(playerid, DIALOG_SPOTIFY, DIALOG_STYLE_LIST,"Spotify TOP Music","Offical Song\nSedih\nSenang\nHealing\nHampa\nSantai\nDJ Indo\nMusic 2020\nMusic 2021\nSpecial\nMasukan Nama Music\nStop Music","Pilih", "Batal");
	}
	if(response)
    {
        if(listitem == 0)
        {
			{

				TitleSpotify(playerid, "Jamymes Young - Infinity", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/tcWCRlUeTMQpmPA1l7JBRhqRmJjJuEt5");
			}
		}
			if(listitem == 1)
        {
			{

				TitleSpotify(playerid, "Glass Animals - Heat Waves", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/BoCmc5pWTTir29j14lvzA5A27Xw06aeI");
		  	}
		}
			if(listitem == 2)
        {
			{

				TitleSpotify(playerid, "8 Letter - Why Don't We", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/46iZLJ0fIxcUWvKj0zSYOmQy7jXPuNsq");
		  	}
		}
			if(listitem == 3)
        {
			{

				TitleSpotify(playerid, "Olivia Rodrigo - Happier", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/nZ5d23dbGXX2BxwkRWlGJSm24YxvczIe");
		  	}
		}
			if(listitem == 4)
        {
			{

				TitleSpotify(playerid, "Jamies Miller - Heres Your Perfect", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/H8byF6StQchtM7TUHa0a5gLSpugadugF");
		  	}
		}
			if(listitem == 5)
        {
			{

				TitleSpotify(playerid, "Justin Bieber - Ghost", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/s0uQ6XMkHgCUWwdsjp4NVJ0PbG0rwYkP");
		  	}
		}
			if(listitem == 6)
        {
			{

				TitleSpotify(playerid, "Adele - Easy On Me", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/WDgG3nJ5LEFMaPDdggFXsVy4zSSc49Nt");
		  	}
		}
			if(listitem == 7)
        {
			{

				TitleSpotify(playerid, "NHC - Know Me Too Well", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/i5VJQW6DqWaYZcPNLBNMGKKyp6DvJgow");
		  	}
		}
			if(listitem == 8)
        {
			{

				TitleSpotify(playerid, "Alec Benjamin - Lay Me Down Slowly", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/IAe0iGEQW1cxnrrvZX5ZU8Rg4QYBjc0g");
		  	}
		}
			if(listitem == 9)
        {
			{

				TitleSpotify(playerid, "Lil NasXJack Harlow - Industry Baby", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/qMmbdlBG9XFg7Do2HGDUJ4ewmYTFWNGc");
		  	}
		}
			if(listitem == 10)
        {
			{

				TitleSpotify(playerid, "Boy With Uke - Toxic", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/GboSPCZi4WEdcy5UlmLNGWD1a53pR4Lr");
		  	}
		}
			if(listitem == 11)
        {
			{

				TitleSpotify(playerid, "Dhruv - Double Take", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/PkbKrWQf67hTnn61XU9vAS5ItWRfpLwd");
		  	}
		}
	}
	return 1;
}

Dialog:DIALOG_SPOTIFYSPECIAL(playerid, response, listitem, inputtext[]) // JUMPSCARE MUSIC
{
    if(!response)
    {
       Dialog_Show(playerid, DIALOG_SPOTIFY, DIALOG_STYLE_LIST,"Spotify TOP Music","Offical Song\nSedih\nSenang\nHealing\nHampa\nSantai\nDJ Indo\nMusic 2020\nMusic 2021\nSpecial\nMasukan Nama Music\nStop Music","Pilih", "Batal");
	}
	if(response)
    {
        if(listitem == 0)
        {
			{

				TitleSpotify(playerid, "Spesial 1", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/ykcxTGWY0Hn2SD0PGGQRJybWuXbc6g1C");
			}
		}
			if(listitem == 1)
        {
			{

				TitleSpotify(playerid, "Spesial 2 [Creepy]", 9999999);
				PlayAudioStreamForPlayer(playerid, "http://audio.jukehost.co.uk/wrJIYCsJU3MjL2MN2FR0D8DElNuO9t1G");
		  	}
		}
	}
	return 1;
}


//IDTIITAS
Dialog:DIALOG_DOCMNT(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
    switch(listitem)
	{
		case 0:
		{
			Dialog_Show(playerid, DIALOG_SIMCEK, DIALOG_STYLE_LIST, "Nexus {ffffff}- SIM", "Cek Sim A\nCek Sim B\nCek Sim C\nCek Sim D", "Pilih", "Kembali");
		}
		case 1:
		{
			Dialog_Show(playerid, DIALOG_SIMKASIH, DIALOG_STYLE_LIST, "Nexus {ffffff}- SIM", "Kasih Sim A\nKasih Sim B\nKasih Sim C\nKasih Sim D", "Pilih", "Kembali");
		}
		case 2:
		{
			if(pData[playerid][pIDCard] == 0) return ErrorMsg(playerid, "Anda tidak memiliki id card!");
			callcmd::ktpdaysamp(playerid, "");
		}
		case 3:
		{
			callcmd::bpjslihat(playerid, "");
		}
		case 4:
		{
			callcmd::sksday(playerid, "");
		}
		case 5:
		{
			callcmd::skckday(playerid, "");
		}
		case 6:
		{
			 callcmd::bpjsday(playerid, "");
		}
		case 7:
		{
			callcmd::givesksday(playerid, "");
		}
		case 8:
		{
			if(pData[playerid][pIDCard] == 0) return Error(playerid, "Anda tidak memiliki id card!");
			{
				callcmd::givektpdaysamp(playerid, "");
			}
		}
		case 9:
		{
			callcmd::giveskckday(playerid, "");
		}
		case 10:
		{

			callcmd::mypvdayehtl(playerid, "");
		}
	}
	return 1;
}

Dialog:DIALOG_SIMCEK(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				callcmd::showlicensecard(playerid, "");
			}
			case 1:
			{
				callcmd::showlicenseb(playerid, "");
			}
			case 2:
			{
				callcmd::showlicensec(playerid, "");
			}
			case 3:
			{
				callcmd::showlicensed(playerid, "");
			}
		}
	}
}

Dialog:DIALOG_SIMKASIH(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				callcmd::givedrivedaysamp(playerid, "");
			}
			case 1:
			{
				callcmd::givedriveb(playerid, "");
			}
			case 2:
			{
				callcmd::givedrivec(playerid, "");
			}
			case 3:
			{
				callcmd::givedrived(playerid, "");
			}
		}
	}
}

Dialog:DIALOG_PUBLICSERVIC(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				Dialog_Show(playerid, EMERGRY, DIALOG_STYLE_LIST, "Nexus {FFFFFF}- Panggilan Darurat", "San Andress Police Department\nEmergency Medical Service", "Call", "Cancel");
			}
			case 1:
			{
				Dialog_Show(playerid, DISKANR, DIALOG_STYLE_LIST, "Nexus {FFFFFF}- Jobs", "Driver Uber\n"RED_E"Quit Jobs", "Select", "Cancel");
			}
			case 2:
			{
				ShowPlayerDialog(playerid, DIALOG_TOGGLEPHONE, DIALOG_STYLE_LIST, "Settings", "Tentang Ponsel", "Select", "Back");
			}
			case 3:
			{
				ShowPlayerDialog(playerid, DIALOG_HOUSEPHONE, DIALOG_STYLE_LIST, "Nexus {FFFFFF}- House", "My House\nMy Lock House", "Pilih", "Kembali");
			}
		}
	}
	return 1;
}

Dialog:DISKANR(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				SuccesMsg(playerid, "You Complate Join ~y~Driver Uber");
				pData[playerid][pJob] = 1;
			}
			case 1:
			{
				SuccesMsg(playerid, "You Complate Lelf ~y~Driver Uber");
				pData[playerid][pJob] = 0;
			}
		}
	}
	return 1;
}

Dialog:EMERGRY(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				Dialog_Show(playerid, DIALOG_POLICE_MESSAGE, DIALOG_STYLE_INPUT, ""LIGHTBLUE"Nexus"WHITE" - Police", ""RED_E"PERHATIAN: "WHITE"Membuat laporan palsu atau melakukan penghinaan kepada institusi dapat dikenakan pidana\nTuliskan pesan yang ingin kamu kirim ke polisi di bawah ini:", "Pilih", "Keluar");
			}
			case 1:
			{
				Dialog_Show(playerid, DIALOG_EMS_MESSAGE, DIALOG_STYLE_INPUT, ""LIGHTBLUE"Nexus"WHITE" - Medical", ""RED_E"PERHATIAN: "WHITE"Membuat laporan palsu atau melakukan penghinaan kepada institusi dapat dikenakan pidana\nTuliskan pesan yang ingin kamu kirim ke ems di bawah ini:", "Pilih", "Keluar");
			}
		}
	}
	return 1;
}

Dialog:DIALOG_EMS_MESSAGE(playerid, response, listitem, inputtext[])
{
	if(GetFactionType(playerid) != FACTION_MEDIC) return 1;
    if(!response) return 1;
    if(isnull(inputtext)) return 1;

	if(Emergency_GetCount(playerid) > 0) return Error(playerid, "Kamu sudah memiliki laporan aktif!");
    if(AccountData[playerid][pEmergencyTime] >= gettime()) return Error(playerid, "Kamu harus menunggu %d menit sebelum mengirim laporan lain.", AccountData[playerid][pEmergencyTime] - gettime());

	new Float:x, Float:y, Float:z;
	GetPlayerPos(playerid, Float:x, Float:y, Float:z);

	SendFactionMessage(2, X11_YELLOW, "( Caller: %s(%d) | Location: %s )", ReturnName(playerid), AccountData[playerid][pPhone], GetLocation(x, y, z));
	SendFactionMessage(2, X11_YELLOW, "[Message]:"WHITE" %s", inputtext);

	new emergencyid = Emergency_Add(playerid, inputtext, FACTION_MEDIC);

    if(emergencyid != -1)
    {
        Info(playerid, "Pesan berhasil dikirim");
        AccountData[playerid][pEmergencyTime] = gettime() + 5;
    }
    return 1;
}

Dialog:DIALOG_POLICE_MESSAGE(playerid, response, listitem, inputtext[])
{

    if(GetFactionType(playerid) != FACTION_POLICE) return 1;
	if(!response) return 1;
    if(isnull(inputtext)) return 1;

	if(Emergency_GetCount(playerid) > 0) return Error(playerid, "Kamu sudah memiliki pesan aktif!");
    if(AccountData[playerid][pEmergencyTime] >= gettime()) return Error(playerid, "Kamu harus menunggu %d menit sebelum mengirim pesan lain.", AccountData[playerid][pEmergencyTime] - gettime());

	new Float:x, Float:y, Float:z;
	GetPlayerPos(playerid, Float:x, Float:y, Float:z);

	SendFactionMessage(1, X11_YELLOW, "( Caller: %s(%d) | Location: %s )", ReturnName(playerid), AccountData[playerid][pPhone], GetLocation(x, y, z));
	SendFactionMessage(1, X11_YELLOW, "[Message]:"WHITE" %s", inputtext);

    new emergencyid = Emergency_Add(playerid, inputtext, FACTION_POLICE);

    if(emergencyid != -1)
    {
        Info(playerid, "Pesan berhasil dikirim");
        AccountData[playerid][pEmergencyTime] = gettime() + 5;
    }
    return 1;
}

// Dialog_Show(playerid, DIALOG_GPS_MORE, DIALOG_STYLE_LIST, "Nexus {FFFFFF}- GPS Umum", "Component Shop\nList Garkot\nDealership Nexus\nNearest Atm\nNearest Bisnis\nWahana (Healing)\nTaman Kota (Healing)", "Select", "Close");
// Dialog:DIALOG_GPS_MORE(playerid, response, listitem, inputtext[])
// {
// 	if(response)
// 	{
// 		switch(listitem)
// 		{
// 			case 1:
// 			{
// 				if(GetAnyPark() <= 0) return Error(playerid, "Tidak ada Custom Park yang terbuka.");
// 				new id, count = GetAnyPark(), location[4096], lstr[596];
// 				strcat(location,"No\tLocation\tDistance\n",sizeof(location));
// 				Loop(itt, (count + 1), 1)
// 				{
// 					id = ReturnAnyPark(itt);
// 					if(itt == count)
// 					{
// 						format(lstr,sizeof(lstr), "%d\t%s\t%0.2fm\n", itt, GetLocation(ppData[id][parkX], ppData[id][parkY], ppData[id][parkZ]), GetPlayerDistanceFromPoint(playerid, ppData[id][parkX], ppData[id][parkY], ppData[id][parkZ]));
// 					}
// 					else format(lstr,sizeof(lstr), "%d\t%s\t%0.2fm\n", itt, GetLocation(ppData[id][parkX], ppData[id][parkY], ppData[id][parkZ]), GetPlayerDistanceFromPoint(playerid, ppData[id][parkX], ppData[id][parkY], ppData[id][parkZ]));
// 					strcat(location,lstr,sizeof(location));
// 				}
// 				ShowPlayerDialog(playerid, DIALOG_TRACKPARK, DIALOG_STYLE_TABLIST_HEADERS,"Track Park",location,"Track","Cancel");
// 			}
// 			// case 2:
// 			// {
// 			// 	if(GetAnyWorkshop() <= 0) return Error(playerid, "Tidak ada Workshop.");
// 			// 	new id, count = GetAnyWorkshop(), location[4096], lstr[596], lock[64];
// 			// 	strcat(location,"No\tName(Status)\tDistance\n",sizeof(location));
// 			// 	Loop(itt, (count + 1), 1)
// 			// 	{
// 			// 		id = ReturnWorkshopID(itt);
// 			// 		if(wsData[id][wStatus] == 1)
// 			// 		{
// 			// 			lock = "{00FF00}Open{ffffff}";
// 			// 		}
// 			// 		else
// 			// 		{
// 			// 			lock = "{FF0000}Closed{ffffff}";
// 			// 		}
// 			// 		if(itt == count)
// 			// 		{
// 			// 			format(lstr,sizeof(lstr), "%d\t%s{ffffff}(%s)\t%0.2fm\n", itt, wsData[id][wName], lock, GetPlayerDistanceFromPoint(playerid, wsData[id][wX], wsData[id][wY], wsData[id][wZ]));
// 			// 		}
// 			// 		else format(lstr,sizeof(lstr), "%d\t%s{ffffff}(%s)\t%0.2fm\n", itt, wsData[id][wName], lock, GetPlayerDistanceFromPoint(playerid, wsData[id][wX], wsData[id][wY], wsData[id][wZ]));
// 			// 		strcat(location,lstr,sizeof(location));
// 			// 	}
// 			// 	ShowPlayerDialog(playerid, DIALOG_TRACKWS, DIALOG_STYLE_TABLIST_HEADERS,"Track Workshop",location,"Track","Cancel");
// 			// }
// 			case 3:
// 			{
// 				return callcmd::findatm(playerid);
// 			}
// 			case 4:
// 			{
// 				return callcmd::gpsbis(playerid);
// 			}
// 		}
// 	}
// 	return 1;
// }

Dialog:SPAWNDAY(playerid, response, listitem, inputtext[])
{
	if(!response) return pilihanspawn(playerid);
	if (response)
	{
		switch(listitem)
		{
			case 0:
			{
				CancelSelectTextDraw(playerid);
			    SetPlayerPos(playerid, -1421.2574,-287.0407,14.1600);
			    SetPlayerFacingAngle(playerid, 141.3224);
			    SuccesMsg(playerid, "Anda Spawn Di Bandara San Fiero Nexus");
			    TogglePlayerControllable(playerid, 1);
				SetCameraBehindPlayer(playerid);
				SetPlayerVirtualWorld(playerid, 0);
	   			SetPlayerInterior(playerid, 0);
				TeleportCam(playerid, 1, -1421.2574,-287.0407,14.1600, 0.5);
				SpawnPlayer(playerid);
			}
			case 1:
			{
				CancelSelectTextDraw(playerid);
			    SetPlayerPos(playerid,-2245.5247,2322.3479,4.9701);
			    SetPlayerFacingAngle(playerid, 90.5411);
			    SuccesMsg(playerid, "Anda Spawn Di Dermaga Nexus");
			    TogglePlayerControllable(playerid, 1);
				SetCameraBehindPlayer(playerid);
				SetPlayerVirtualWorld(playerid, 0);
	   			SetPlayerInterior(playerid, 0);
				TeleportCam(playerid, 1, -2245.5247,2322.3479,4.9701, 0.5);
				SpawnPlayer(playerid);
			}
		}
	}
	return 1;
}

Dialog:DIALOG_ACMDS(playerid, response, listitem, inputtext[])
{
	new str[3500];
	if(!response) return 1;
	switch(listitem)
	{
		case 0:
		{
			if(pData[playerid][pAdmin] >= 1)
			{
				strcat(str, "Command\t\tExplanation\n");
				strcat(str, "{BABABA}/aod\t\t{ffffff}On/Off Duty Admin\n");
				strcat(str, "{ffffff}/a\t\t{BABABA}Chat Admin Only\n");
				strcat(str, "{ffffff}/o\t\t{BABABA}Chat For Everyone\n");
				strcat(str, "{ffffff}/spec\t\t{BABABA}Spectation Player\n");
				strcat(str, "{ffffff}/unspec\t\t{BABABA}Out From Spectation Player\n");
				strcat(str, "{BABABA}/ans\t\t{ffffff}Answer Question From Player\n");
				strcat(str, "{BABABA}/asks\t\t{ffffff}View List Ask From Player\n");
                strcat(str, "{ffffff}/unstuck\t\t{BABABA}Accept Stuck From Player\n");
				strcat(str, "{ffffff}/fixcj\t\t{BABABA}Fix Bug Char CJ Player\n");
				strcat(str, "{ffffff}/gotols\t\t{BABABA}Goto To Mansion City Los Santos\n");
				strcat(str, "{ffffff}/gotosf\t\t{BABABA}Goto To Mansion City San Fierro\n");
				strcat(str, "{ffffff}/gotolv\t\t{BABABA}Goto To Mansion City Las Venturas\n");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "{2c3e50}Nexus{FFFFFF} - "RED_E"Volunteer", str, "Close", "");
			}
		}
		case 1:
        {
			if(pData[playerid][pAdmin] >= 2)
			{
            	strcat(str, "Command\t\tExplanation\n");
				strcat(str, "{BABABA}/togooc\t\t{ffffff}To Enable Everyone's Ooc Chat\n");
				strcat(str, "{BABABA}/reports\t\t{ffffff}View List Report From Player\n");
				strcat(str, "{ffffff}/respond\t\t{BABABA}Accept Report From Player\n");
				strcat(str, "{ffffff}/dr\t\t{BABABA}Denied Report From Player\n");
			    strcat(str, "{BABABA}/jail\t\t{ffffff}Jail Player With Reason\n");
				strcat(str, "{BABABA}/unjail\t\t{ffffff}UnJail Player With Reason\n");
				strcat(str, "{BABABA}/ojail\t\t{ffffff}Jail Offline Player With Reason\n");
				strcat(str, "{BABABA}/adminjail\t\t{ffffff}View List Jail Player\n");
			    strcat(str, "{BABABA}/warn\t\t{ffffff}Give Warn To Player Wiht Reason\n");
				strcat(str, "{BABABA}/unwarn\t\t{ffffff}Remove Warn To Player Wiht Reason\n");
				strcat(str, "{BABABA}/owarn\t\t{ffffff}Give Warn Offline To Player Wiht Reason\n");
				strcat(str, "{BABABA}/freeze\t\t{ffffff}Freeze Player\n");
				strcat(str, "{BABABA}/unfreeze\t\t{ffffff}Unfreeze Player\n");
				strcat(str, "{BABABA}/astats\t\t{ffffff}View Stats Player\n");
			    strcat(str, "{BABABA}/ostats\t\t{ffffff}View Stats Player Offline\n");
				strcat(str, "{BABABA}/kick\t\t{ffffff}Kick Plyer From Server With Reason\n");
				strcat(str, "{ffffff}/goto\t\t{BABABA}Teleport To Player\n");
				strcat(str, "{BABABA}/gethere\t\t{ffffff}Get Player To You\n");
				strcat(str, "{BABABA}/p2p\t\t{ffffff}Teleport Player To Specific Location\n");
			    strcat(str, "{BABABA}/saveall\t\t{ffffff}For Savedatabase All Player\n");
				strcat(str, "{BABABA}/jetpack\t\t{ffffff}Use Jetpack For Fly\n");
				strcat(str, "{BABABA}/up\t\t{ffffff}Up Yourself/Remove Jetpack\n");
				strcat(str, "{FFFFFF}/alert\t\t{ffffff}Give Warning Player\n");
				strcat(str, "{FFFFFF}/cd\t\t{ffffff}Colldown Second\n");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "{2c3e50}Nexus{FFFFFF} - "RED_E"Junior Helper", str, "Close", "");
			}
		}
   		case 2:
        {
			if(pData[playerid][pAdmin] >= 3)
			{
            	strcat(str, "Command\t\tExplanation\n");
				strcat(str, "{ffffff}/mypv\t\t{BABABA}View List Owned Vehicle Player\n");
				strcat(str, "{ffffff}/getcar\t\t{BABABA}Get Car To You\n");
				strcat(str, "{ffffff}/sendcar\t\t{BABABA}Send Car To Player\n");
				strcat(str, "{ffffff}/revive\t\t{BABABA}Revive Player\n");
				strcat(str, "{ffffff}/ptp\t\t{BABABA}For Teleport Player To Player\n");
				strcat(str, "{BABABA}/ban\t\t{ffffff}Banned Player With Reason\n");
				strcat(str, "{BABABA}/unban\t\t{ffffff}UnBanned Player With Reason\n");
				strcat(str, "{BABABA}/oban\t\t{ffffff}Banned Player Offline With Reason\n");
				strcat(str, "{BABABA}/banucp\t\t{ffffff}Banned UCP Player Reason\n");
				strcat(str, "{BABABA}/unbanucp\t\t{ffffff}UnBanned UCP Player With Reason\n");
				strcat(str, "{ffffff}/vote\t\t{BABABA}Vote With All Player Given For Admin\n");
				strcat(str, "{BABABA}/fine\t\t{ffffff}Take Money Player With Reason\n");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "{2c3e50}Nexus{FFFFFF} - "RED_E"Senior Helper", str, "Close", "");
			}
		}
        case 3:
        {
			if(pData[playerid][pAdmin] >= 4)
			{
            	strcat(str, "Command\t\tExplanation\n");
				strcat(str, "{ffffff}/v\t\t{BABABA}Spawn Vehicle Admin\n");
				strcat(str, "{ffffff}/dv\t\t{BABABA}Destroy all Vehicles Spawned By Admin\n");
    			strcat(str, "{FFFFFF}/setvw\t\t{ffffff}Set Virtual World Player\n");
				strcat(str, "{ffffff}/setint\t\t{BABABA}Set Interior Player\n");
				strcat(str, "{BABABA}/mark\t\t{ffffff}Create Mark For Teleport\n");
			    strcat(str, "{BABABA}/gotomark\t\t{ffffff}Teleport To Mark\n");
				strcat(str, "{BABABA}/aheatlh\t\t{ffffff}Check Status Health Player\n");
				strcat(str, "{BABABA}/reviveall\t\t{ffffff}Revive All Player\n");
				strcat(str, "{BABABA}/slap\t\t{ffffff}Flying Player\n");
			    strcat(str, "{BABABA}/quiz\t\t{ffffff}Create Quiz For All Player\n");
				strcat(str, "{BABABA}/getip\t\t{ffffff}Get Ip Player\n");
				strcat(str, "{BABABA}/banip\t\t{ffffff}Banned Ip Player With Reason\n");
    			strcat(str, "{FFFFFF}/unbanip\t\t{ffffff}UnBanned Ip Player With Reason\n");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "{2c3e50}Nexus{FFFFFF} - "RED_E"Admin Level 1", str, "Close", "");
			}
		}
        case 4:
        {
			if(pData[playerid][pAdmin] >= 5)
			{
            	strcat(str, "Command\t\tExplanation\n");
				strcat(str, "{BABABA}/sethp\t\t{ffffff}Untuk menambah darah player\n");
				strcat(str, "{BABABA}/resetstress\t\t{ffffff}Reset Stress Player\n");
				strcat(str, "{BABABA}/resetstressall\t\t{ffffff}Reset Stress All Player\n");
				strcat(str, "{BABABA}/resetdamage\t\t{ffffff}Reset Damage Log Player\n");
				strcat(str, "{BABABA}/createdoor\t\t{ffffff}Creating Door\n");
				strcat(str, "{BABABA}/editdoor\t\t{ffffff}Editing Door\n");
				strcat(str, "{BABABA}/gotodoor\t\t{ffffff}Teleport To Door\n");
				strcat(str, "{BABABA}/gotoco\t\t{ffffff}Teleport To Coordinat\n");
				strcat(str, "{BABABA}/bizinterior\t\t{ffffff}View List Inteior And Teleport\n");
				strcat(str, "{FFFFFF}/afix\t\t{ffffff}Instant Repair All Vehicle\n");
				strcat(str, "{FFFFFF}/afuel\t\t{ffffff}Fill Fuel All Vehicle\n");
				strcat(str, "{BABABA}/flipcar\t\t{ffffff}Reversing an Overturned Vehicle\n");
				strcat(str, "{FFFFFF}/acuff\t\t{ffffff}Cuff Player By Admin\n");
				strcat(str, "{FFFFFF}/auncuff\t\t{ffffff}Unccuff Player By Admin\n");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "{2c3e50}Nexus{FFFFFF} - "RED_E"Admin Level 2", str, "Close", "");
			}
		}
		case 5:
		{
			if(pData[playerid][pAdmin] >= 6)
			{
				strcat(str, "Command\t\tExplanation\n");
				strcat(str, "{BABABA}/heal\t\t{ffffff}Healing For Player\n");
				strcat(str, "{BABABA}/setstreamer\t\t{ffffff}Set Player To Streamer\n");
				strcat(str, "{BABABA}/setfg\t\t{ffffff}Settings Fight Style Player\n");
				strcat(str, "{BABABA}/creategate\t\t{ffffff}Creating Gate\n");
				strcat(str, "{BABABA}/gedit\t\t{ffffff}Editing Gate\n");
				strcat(str, "{BABABA}/gotogate\t\t{ffffff}Teleport To Gate\n");
		 	 	strcat(str, "{FFFFFF}/createhouse\t\t{ffffff}Creating House\n");
			   	strcat(str, "{BABABA}/edithouse\t\t{ffffff}Editing House\n");
				strcat(str, "{BABABA}/gotohouse\t\t{ffffff}Editing House\n");
				strcat(str, "{FFFFFF}/setstock\t\t{ffffff}Set Stock Ingredient\n");
				strcat(str, "{BABABA}/arelease\t\t{ffffff}Exiting Player From Arrest SAPD\n");
				strcat(str, "{FFFFFF}/setam\t\t{ffffff}Set Armour Player\n");
		 	 	strcat(str, "{FFFFFF}/sethbe\t\t{ffffff}Set HBE Player\n");
		 	 	strcat(str, "{FFFFFF}/sethbeall\t\t{ffffff}Set HBE All Player\n");
			   	strcat(str, "{FFFFFF}/deletepv\t\t{ffffff}Removing Private Vehicles Player\n");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "{2c3e50}Nexus{FFFFFF} - "RED_E"Admin Level 3", str, "Close", "");
	 		}
	 	}
		case 6:
		{
			if(pData[playerid][pAdmin] >= 7)
			{

				strcat(str, "Command\t\tExplanation\n");
				strcat(str, "{BABABA}/aarmour\t\t{ffffff}Refill Full Armour Player\n");
				strcat(str, "{BABABA}/createatm\t\t{ffffff}Creating ATM\n");
				strcat(str, "{BABABA}/editatm\t\t{ffffff}Editing ATM\n");
			    strcat(str, "{BABABA}/setgender\t\t{ffffff}Set Gender Player\n");
			 	strcat(str, "{BABABA}/setprice\t\t{ffffff}Set Price Ingredient\n");
			    strcat(str, "{FFFFFF}/healall\t\t{ffffff}Heal All HP Player\n");
		   	 	strcat(str, "{BABABA}/fcreate\t\t{ffffff}Creating Family\n");
			    strcat(str, "{BABABA}/fedit\t\t{ffffff}Editing Family\n");
			    strcat(str, "{BABABA}/setfam\t\t{ffffff}Set Player From Family\n");
			 	strcat(str, "{FFFFFF}/additem\t\t{ffffff}Add Item To Player\n");
			   	strcat(str, "{BABABA}/itemlist\t\t{ffffff}View List Name Item For Add Item\n");
			   	strcat(str, "{FFFFFF}/createpv\t\t{ffffff}Give Vehicle Player\n");
			 	strcat(str, "{ffffff}/giveweap\t\t{BABABA}Give Weapon Player\n");
				strcat(str, "{ffffff}/resetweap\t\t{BABABA}Reset Weapon Player\n");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "{2c3e50}Nexus{FFFFFF} - "RED_E"Admin Level 4", str, "Close", "");
	 		}
	 	}
		case 7:
		{
			if(pData[playerid][pAdmin] >= 8)
			{
				strcat(str, "Command\t\tExplanation\n");
			    strcat(str, "{FFFFFF}/givebankmoney\t\t{ffffff}Give Bank Money To Player\n");
    			strcat(str, "{FFFFFF}/setgold\t\t{ffffff}Set Gold Player\n");
    			strcat(str, "{FFFFFF}/givegold\t\t{ffffff}Give Gold Player\n");
				strcat(str, "{FFFFFF}/createlocker\t\t{ffffff}Creating Locker Faction\n");
				strcat(str, "{FFFFFF}/editlocker\t\t{ffffff}Editing Locker Faction\n");
				strcat(str, "{FFFFFF}/gotolocker\t\t{ffffff}Teleport To Locker Faction\n");
				strcat(str, "{BABABA}/setname\t\t{ffffff}Untuk mengubah nama player\n");
    			strcat(str, "{FFFFFF}/explode\t\t{ffffff}Explode YourSelf\n");
			    strcat(str, "{BABABA}/setlevel\t\t{ffffff}Set Level Player\n");
			    strcat(str, "{FFFFFF}/time\t\t{ffffff}Change Time Server\n");
			    strcat(str, "{BABABA}/weather\t\t{ffffff}Change Weather Server\n");
				strcat(str, "{FFFFFF}/setadminname\t\t{ffffff}Change Name Admin\n");
				strcat(str, "{BABABA}/setpassword\t\t{ffffff}Reset Password UCP\n");
		 		strcat(str, "{FFFFFF}/setadminlevel\t\t{ffffff}Set Admin Level\n");
		 		strcat(str, "{BABABA}/setadmindiv\t\t{ffffff}Provide Admin Division Role\n");
		 		strcat(str, "{FFFFFF}/mix\t\t{ffffff}memberikan akses tutup mic kepada player\n");
		 		strcat(str, "{BABABA}/unmix\t\t{ffffff}memberikan akses buka mic kembali\n");
				ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "{2c3e50}Nexus{FFFFFF} - "RED_E"Management", str, "Close", "");
			}
	 	}
		case 8:
		{
			if(pData[playerid][pAdmin] >= 9)
			{
				strcat(str, "Command\t\tExplanation\n");
    			strcat(str, "{FFFFFF}/createvoucher\t\t{ffffff}Create Voucher For Player\n");
		 		strcat(str, "{ffffff}/setvip\t\t{BABABA}Set VIP Player\n");
				strcat(str, "{BABABA}/createbiz\t\t{ffffff}Creating Biz\n");
				strcat(str, "{BABABA}/editbiz\t\t{ffffff}Editing Biz\n");
				strcat(str, "{BABABA}/gotobiz\t\t{ffffff}Teleport To Biz\n");
			    strcat(str, "{BABABA}/setbankmoney\t\t{ffffff}Set Bank Money Player\n");
			    strcat(str, "{FFFFFF}/anticheatac\t\t{ffffff}View And Setting Anti Cheat Server\n");
			    strcat(str, "{BABABA}/offsetadmin\t\t{ffffff}Set Admin Off\n");
                ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "{2c3e50}Nexus{FFFFFF} - "RED_E"Deputy H.Admin", str, "Close", "");
        	}
        }
		case 9:
		{
			if(pData[playerid][pAdmin] >= 10)
			{
				strcat(str, "Command\t\tExplanation\n");
				strcat(str, "{BABABA}/kickall\t\t{ffffff}Kick All Player From Server\n");
			    strcat(str, "{FFFFFF}/setadmin\t\t{ffffff}Set Admin 1-9\n");
			    strcat(str, "{FFFFFF}All Command\t\t{ffffff}Head Admin Can Access All Command\n");
                ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "{2c3e50}Nexus{FFFFFF} - "RED_E"Head Admin", str, "Close", "");
        	}
        }
	}
	return 1;
}