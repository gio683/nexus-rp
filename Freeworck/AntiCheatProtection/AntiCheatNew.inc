// NEW FUNCTIONS
forward OnPlayerFakeKill(playerid, spoofedid, spoofedreason, faketype);
public OnPlayerFakeKill(playerid, spoofedid, spoofedreason, faketype)
{
	if(AccountData[playerid][pAdmin] >= 6 && AccountData[playerid][pAdminDuty]) return 0;
	new code[50];
	code = "fake-kill";
	
	SendAdminMessage(X11_LIGHTGREY,"AntiCheat | %s[%d] (%s) terdeteksi hack code", ReturnName(playerid), ReturnAdminName(playerid), playerid, code);

    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "%s!", code);
    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
    forex(i, 24)
    {
        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
    }
    SelectTextDraw(playerid, COLOR_BLUE);
    TogglePlayerControllable(playerid, 0);	
    KickEx(playerid, 500);
	return 1;
}

forward OnPlayerFakeConnect(playerid);
public OnPlayerFakeConnect(playerid)
{
	if(AccountData[playerid][pAdmin] >= 6 && AccountData[playerid][pAdminDuty]) return 0;
	new code[50];
	code = "fake-connect";
	
	SendAdminMessage(X11_LIGHTGREY,"AntiCheat | %s[%d] (%s) terdeteksi hack code", ReturnName(playerid), ReturnAdminName(playerid), playerid, code);

    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "%s!", code);
    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
    forex(i, 24)
    {
        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
    }
    SelectTextDraw(playerid, COLOR_BLUE);
    TogglePlayerControllable(playerid, 0);	
    KickEx(playerid, 500);
	return 1;
}

forward OnPlayerJetpackCheat(playerid);
public OnPlayerJetpackCheat(playerid)
{
	if(AccountData[playerid][pAdmin] >= 6 && AccountData[playerid][pAdminDuty]) return 0;
	new code[50];
	code = "jetpack";
	
	SendAdminMessage(X11_LIGHTGREY,"AntiCheat | %s[%d] (%s) terdeteksi hack code", ReturnName(playerid), ReturnAdminName(playerid), playerid, code);

    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "%s!", code);
    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
    forex(i, 24)
    {
        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
    }
    SelectTextDraw(playerid, COLOR_BLUE);
    TogglePlayerControllable(playerid, 0);
    KickEx(playerid, 500);	
	return 1;
}

forward OnPlayerGodmode(playerid, gmtype);
public OnPlayerGodmode(playerid, gmtype)
{
	if(AccountData[playerid][pAdmin] >= 6 && AccountData[playerid][pAdminDuty]) return 0;
	new code[50];
	code = "god-mode";
	
	SendAdminMessage(X11_LIGHTGREY,"AntiCheat | %s[%d] (%s) terdeteksi hack code", ReturnName(playerid), ReturnAdminName(playerid), playerid, code);

    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "%s!", code);
    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
    forex(i, 24)
    {
        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
    }
    SelectTextDraw(playerid, COLOR_BLUE);
    TogglePlayerControllable(playerid, 0);	
    KickEx(playerid, 500);
	return 1;
}


forward OnPlayerGunCheat(playerid, weaponid, ammo, hacktype);
public OnPlayerGunCheat(playerid, weaponid, ammo, hacktype)
{
	if(AccountData[playerid][pAdmin] >= 6 && AccountData[playerid][pAdminDuty]) return 0;
	if(weaponid == 25 && ammo == 5 && (hacktype == 1 || hacktype == 2)) {
		for (new i = 0; i <= 12; i++)
		{
			new wWepId, aAmmo;
			GetPlayerWeaponData(playerid, i, wWepId, aAmmo);
			if(wWepId == WEAPON_SHOTGUN) {
				if(aAmmo >= 5) SetPlayerAmmo(playerid, WEAPON_SHOTGUN, aAmmo - 5);
				else SetPlayerAmmo(playerid, WEAPON_SHOTGUN, 0);
			}
		}
		return 0;
	}
	new code[50];
	code = "weapon hack";
	
	SendAdminMessage(X11_LIGHTGREY,"AntiCheat | %s[%d] (%s) terdeteksi hack code", ReturnName(playerid), ReturnAdminName(playerid), playerid, code);

	///wepHack[playerid] = true;
	ResetPlayerWeapons(playerid);

    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "%s!", code);
    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
    forex(i, 24)
    {
        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
    }
    SelectTextDraw(playerid, COLOR_BLUE);
    TogglePlayerControllable(playerid, 0);	
    KickEx(playerid, 500);
	return 1;
}

forward OnPlayerSpeedCheat(playerid, speedtype);
public OnPlayerSpeedCheat(playerid, speedtype)
{
	if(AccountData[playerid][pAdmin] >= 6 && AccountData[playerid][pAdminDuty]) return 0;
	new code[50];
	code = "speed hack";
	
	SendAdminMessage(X11_LIGHTGREY,"AntiCheat | %s[%d] (%s) terdeteksi hack code", ReturnName(playerid), ReturnAdminName(playerid), playerid, code);

    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "%s!", code);
    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
    forex(i, 24)
    {
        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
    }
    SelectTextDraw(playerid, COLOR_BLUE);
    TogglePlayerControllable(playerid, 0);	
    KickEx(playerid, 500);
	return 1;
}

forward OnPlayerBreakAir(playerid, breaktype);
public OnPlayerBreakAir(playerid, breaktype)
{
	if(AccountData[playerid][pAdmin] >= 6 && AccountData[playerid][pAdminDuty]) return 0;
	new code[50];
	code = "airbreak/teleport";
	
	SendAdminMessage(X11_LIGHTGREY,"AntiCheat | %s[%d] (%s) terdeteksi hack code", ReturnName(playerid), ReturnAdminName(playerid), playerid, code);

    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "%s!", code);
    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
    forex(i, 24)
    {
        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
    }
    SelectTextDraw(playerid, COLOR_BLUE);
    TogglePlayerControllable(playerid, 0);	
    KickEx(playerid, 500);
	return 1;
}

forward OnPlayerSpamCars(playerid, number);
public OnPlayerSpamCars(playerid, number)
{
	if(AccountData[playerid][pAdmin] >= 6 && AccountData[playerid][pAdminDuty]) return 0;
	new code[50];
	code = "car spammer";
	
	SendAdminMessage(X11_LIGHTGREY,"AntiCheat | %s[%d] (%s) terdeteksi hack code", ReturnName(playerid), ReturnAdminName(playerid), playerid, code);

    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "%s!", code);
    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
    forex(i, 24)
    {
        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
    }
    SelectTextDraw(playerid, COLOR_BLUE);
    TogglePlayerControllable(playerid, 0);	
    KickEx(playerid, 500);
	return 1;
}

forward OnPlayerCarTroll(playerid, vehicleid, trolledid, trolltype);
public OnPlayerCarTroll(playerid, vehicleid, trolledid, trolltype)
{
	if(trolledid == INVALID_PLAYER_ID) return 0;
	if(AccountData[playerid][pAdmin] >= 6 && AccountData[playerid][pAdminDuty]) return 0;
	new code[50];
	code = "car troller";
	
	SendAdminMessage(X11_LIGHTGREY,"AntiCheat | %s[%d] (%s) terdeteksi hack code", ReturnName(playerid), ReturnAdminName(playerid), playerid, code);

    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "%s!", code);
    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
    forex(i, 24)
    {
        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
    }
    SelectTextDraw(playerid, COLOR_BLUE);
    TogglePlayerControllable(playerid, 0);
    KickEx(playerid, 500);	
	return 1;
}

forward OnPlayerCashCheat(playerid, oldcash, newcash, amount);
public OnPlayerCashCheat(playerid, oldcash, newcash, amount)
{
	if(AccountData[playerid][pAdmin] >= 6 && AccountData[playerid][pAdminDuty]) return 0;
	new code[50];
	code = "money hack";
	
	SendAdminMessage(X11_LIGHTGREY,"AntiCheat | %s[%d] (%s) terdeteksi hack code", ReturnName(playerid), ReturnAdminName(playerid), playerid, code);

    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "%s!", code);
    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
    forex(i, 24)
    {
        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
    }
    SelectTextDraw(playerid, COLOR_BLUE);
    TogglePlayerControllable(playerid, 0);
    KickEx(playerid, 500);	
	return 1;
}

forward OnPlayerCarSwing(playerid, vehicleid);
public OnPlayerCarSwing(playerid, vehicleid)
{
	if(AccountData[playerid][pAdmin] >= 6 && AccountData[playerid][pAdminDuty]) return 0;
	new code[50];
	code = "car swinger";
	
	SendAdminMessage(X11_LIGHTGREY,"AntiCheat | %s[%d] (%s) terdeteksi hack code", ReturnName(playerid), ReturnAdminName(playerid), playerid, code);

    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "%s!", code);
    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
    forex(i, 24)
    {
        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
    }
    SelectTextDraw(playerid, COLOR_BLUE);
    TogglePlayerControllable(playerid, 0);	
    KickEx(playerid, 500);
	return 1;
}

forward OnPlayerParticleSpam(playerid, vehicleid);
public OnPlayerParticleSpam(playerid, vehicleid)
{
	if(AccountData[playerid][pAdmin] >= 6 && AccountData[playerid][pAdminDuty]) return 0;
	new code[50];
	code = "car particle spammer";
	
	SendAdminMessage(X11_LIGHTGREY,"AntiCheat | %s[%d] (%s) terdeteksi hack code", ReturnName(playerid), ReturnAdminName(playerid), playerid, code);

    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "%s!", code);
    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
    forex(i, 24)
    {
        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
    }
    SelectTextDraw(playerid, COLOR_BLUE);
    TogglePlayerControllable(playerid, 0);	
    KickEx(playerid, 500);
	return 1;
}

// forward OnVehicleModEx(playerid, vehicleid, componentid, illegal);
// public OnVehicleModEx(playerid, vehicleid, componentid, illegal)
// {
// 	if(AccountData[playerid][pAdmin] >= 6 && AccountData[playerid][pAdminDuty]) return 0;
// 	new code[50];
// 	code = "car mod hack";
	
// 	SendAdminMessage(X11_LIGHTGREY,"AntiCheat | %s[%d] (%s) terdeteksi hack code", ReturnName(playerid), ReturnAdminName(playerid), playerid, code);

// 	SendClientMessageEx(playerid, X11_LIGHTGREY, "AntiCheat | Kamu terdeteksi hack code:  %s!", code);
// 	KickEx(playerid, 400);
// 	return 1;
// }

forward OnPlayerSlide(playerid, weaponid, Float:speed);
public OnPlayerSlide(playerid, weaponid, Float:speed)
{
	if(AccountData[playerid][pAdmin] >= 6 && AccountData[playerid][pAdminDuty]) return 0;
	new code[50];
	code = "slide bugging weapon";
	
	SendAdminMessage(X11_LIGHTGREY,"AntiCheat | %s[%d] (%s) terdeteksi hack code", ReturnName(playerid), ReturnAdminName(playerid), playerid, code);

    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "%s!", code);
    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
    forex(i, 24)
    {
        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
    }
    SelectTextDraw(playerid, COLOR_BLUE);
    TogglePlayerControllable(playerid, 0);	
    KickEx(playerid, 500);
	return 1;
}

forward OnPlayerLagout(playerid, lagtype, ping);
public OnPlayerLagout(playerid, lagtype, ping)
{
	if(AccountData[playerid][pAdmin] >= 6 && AccountData[playerid][pAdminDuty]) return 0;
	new code[50];
	code = "lagout/lagger";
	
	SendAdminMessage(X11_LIGHTGREY,"AntiCheat | %s[%d] (%s) terdeteksi hack code", ReturnName(playerid), ReturnAdminName(playerid), playerid, code);

    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "%s!", code);
    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
    forex(i, 24)
    {
        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
    }
    SelectTextDraw(playerid, COLOR_BLUE);
    TogglePlayerControllable(playerid, 0);	
    KickEx(playerid, 500);
	return 1;
}

forward OnPlayerBugAttempt(playerid, bugcode);
public OnPlayerBugAttempt(playerid, bugcode)
{
	if(AccountData[playerid][pAdmin] >= 6 && AccountData[playerid][pAdminDuty]) return 0;
	new code[50];
	code = "bug cheats";
	
	SendAdminMessage(X11_LIGHTGREY,"AntiCheat | %s[%d] (%s) terdeteksi hack code", ReturnName(playerid), ReturnAdminName(playerid), playerid, code);

    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "%s!", code);
    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
    forex(i, 24)
    {
        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
    }
    SelectTextDraw(playerid, COLOR_BLUE);
    TogglePlayerControllable(playerid, 0);	
    KickEx(playerid, 500);
	return 1;
}