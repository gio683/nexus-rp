//=========[ Anticheat ]
#include <YSI_Coding\y_hooks.inc>
#include <YSI\y_iterate>
new AntiCheatKontol = 1;
new SilentAimCount[MAX_PLAYERS],ProAimCount[MAX_PLAYERS],TintaApasata[MAX_PLAYERS];
#define MAX_ANTICHEAT_WARNINGS   	3

public OnPlayerTeleport(playerid, Float:distance)
{
	if((AntiCheatKontol) && pData[playerid][pAdmin] < 2)
	{
	    if(!IsPlayerInRangeOfPoint(playerid, 3.0, pData[playerid][pPosX], pData[playerid][pPosY], pData[playerid][pPosZ]))
	    {
		    pData[playerid][pACWarns]++;

		    if(pData[playerid][pACWarns] < MAX_ANTICHEAT_WARNINGS)
		    {
	    	    SendAnticheat(COLOR_YELLOW, ""RED_E"%s"WHITE_E"[%i] is possibly teleport hacking (distance: %.1f).", ReturnName(playerid), playerid, distance);
			}
			else
			{
			    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "Teleport hacks");
			    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
			    forex(i, 24)
			    {
			        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
			    }
			    SelectTextDraw(playerid, COLOR_BLUE);	
			    TogglePlayerControllable(playerid, 0);			
		    	SendClientMessageToAllEx(COLOR_RED, "[ANTICHEAT]: %s"WHITE_E" telah dikick otomatis oleh %s, Alasan: Teleport hacks", ReturnName(playerid), SERVER_BOT);
		    	KickEx(playerid, 500);
			}
		}
	}

	return 1;
}

public OnPlayerAirbreak(playerid)
{
	if((AntiCheatKontol) && pData[playerid][pAdmin] < 2)
	{
	    pData[playerid][pACWarns]++;

	    if(pData[playerid][pACWarns] < MAX_ANTICHEAT_WARNINGS)
	    {
	        SendAnticheat(COLOR_YELLOW, ""RED_E"%s"WHITE_E"[%i] is possibly using airbreak hacks.", ReturnName(playerid), playerid);
		}
		else
		{
			new PlayerIP[16], giveplayer[24];
	
			GetPlayerName(playerid, giveplayer, sizeof(giveplayer));
			GetPlayerIp(playerid, PlayerIP, sizeof(PlayerIP));

		    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "Airbreak");
		    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
		    forex(i, 24)
		    {
		        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
		    }
		    SelectTextDraw(playerid, COLOR_BLUE);	
		    TogglePlayerControllable(playerid, 0);
		    KickEx(playerid, 500);
		    SendClientMessageToAllEx(COLOR_RED, ""RED_E"[ANTICHEAT]: %s"WHITE_E" telah dibanned otomatis oleh %s, Alasan: Airbreak", ReturnName(playerid), SERVER_BOT);

			new query[248];
			mysql_format(g_SQL, query, sizeof(query), "INSERT INTO banneds(name, ip, admin, reason, ban_date, ban_expire) VALUES ('%s', '%s', '%s', '%s', %i, %d)", giveplayer, PlayerIP, SERVER_BOT, "Airbreak", gettime(), 0);
			mysql_tquery(g_SQL, query);
		}
	}
	return 1;
}

stock NgecekCiter(playerid)
{
	if(gettime() > pData[playerid][pACTime])
	{
	    // Speedhacking
		if((AntiCheatKontol) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER && GetVehicleSpeed(GetPlayerVehicleID(playerid)) > 350 && pData[playerid][pAdmin] < 2)
		{
		    pData[playerid][pACWarns]++;

		    if(pData[playerid][pACWarns] < MAX_ANTICHEAT_WARNINGS)
		    {
                SendAnticheat(COLOR_YELLOW, ""RED_E"%s"WHITE_E"[%i] is possibly speedhacking, speed: %.1f km/h.", ReturnName(playerid), playerid, GetVehicleSpeed(GetPlayerVehicleID(playerid)));
			}
			else
			{
                SendClientMessageToAllEx(COLOR_RED, "[ANTICHEAT]: %s"WHITE_E" telah dikick otomatis oleh %s, Alasan: Speed hacks", ReturnName(playerid), SERVER_BOT);
			    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "Speed hacks");
			    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
			    forex(i, 24)
			    {
			        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
			    }
			    SelectTextDraw(playerid, COLOR_BLUE);
			    TogglePlayerControllable(playerid, 0);
			    KickEx(playerid, 500);	
			}
		}

		// Jetpack
		if(GetPlayerSpecialAction(playerid) == SPECIAL_ACTION_USEJETPACK && pData[playerid][pAdmin] < 2 && !pData[playerid][pJetpack])
		{
            SendClientMessageToAllEx(COLOR_RED, "[ANTICHEAT]: %s"WHITE_E" telah dikick otomatis oleh %s, Alasan: Jetpack hacks", ReturnName(playerid), SERVER_BOT);
		    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "Jetpack hacks");
		    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
		    forex(i, 24)
		    {
		        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
		    }
		    SelectTextDraw(playerid, COLOR_BLUE);	
		    TogglePlayerControllable(playerid, 0);
		    KickEx(playerid, 500);
		}

		// Flying hacks
		if((AntiCheatKontol) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
		{
			switch(GetPlayerAnimationIndex(playerid))
			{
			    case 958, 1538, 1539, 1543:
			    {
			        new
			            Float:z,
			            Float:vx,
			            Float:vy,
			            Float:vz;

					GetPlayerPos(playerid, z, z, z);
                    GetPlayerVelocity(playerid, vx, vy, vz);

                    if((z > 20.0) && (0.9 <= floatsqroot((vx * vx) + (vy * vy) + (vz * vz)) <= 1.9) && pData[playerid][pAdmin] < 2)
                    {
                        SendClientMessageToAllEx(COLOR_RED, "[ANTICHEAT]: %s"WHITE_E" telah dikick otomatis oleh %s, Alasan: Flying hacks", ReturnName(playerid), SERVER_BOT);
					    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "Flying hacks");
					    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
					    forex(i, 24)
					    {
					        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
					    }
					    SelectTextDraw(playerid, COLOR_BLUE);
					    TogglePlayerControllable(playerid, 0);
					    KickEx(playerid, 500);	
					}
				}
			}
		}

			// Armor hacks
		if(IsPlayerInEvent(playerid))
		{
		    new
   				Float:armor;

			GetPlayerArmour(playerid, armor);

  			if(!(gettime() - pData[playerid][pLastUpdate] > 5))
  			{
				if(floatround(armor) > floatround(pData[playerid][pArmour]) && gettime() > pData[playerid][pACTime] && gettime() > pData[playerid][pArmorTime] && pData[playerid][pAdmin] < 2)
				{
		            pData[playerid][pACWarns]++;
	    	        pData[playerid][pArmorTime] = gettime() + 10;

				    if(pData[playerid][pACWarns] < MAX_ANTICHEAT_WARNINGS)
				    {
                        SendAnticheat(COLOR_YELLOW, ""RED_E"%s"WHITE_E"[%i] is possibly Armor hacks, (old: %.2f, new: %.2f)", ReturnName(playerid), playerid, pData[playerid][pArmour], armor);
					}
					else
					{
                        SendClientMessageToAllEx(COLOR_RED, "[ANTICHEAT]: %s"WHITE_E" telah dikick otomatis oleh %s, Alasan: Armor hacks", ReturnName(playerid), SERVER_BOT);
					    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "Armor hacks");
					    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
					    forex(i, 24)
					    {
					        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
					    }
					    SelectTextDraw(playerid, COLOR_BLUE);
					    TogglePlayerControllable(playerid, 0);	
					    KickEx(playerid, 500);
					}
				}
			}

			pData[playerid][pArmour] = armor;
		}
	}

	// Ammo hacks
	if(!IsPlayerInEvent(playerid))
	{
	    new
			weapon,
			ammo;

		GetPlayerWeaponData(playerid, 8, weapon, ammo);

		if((16 <= weapon <= 18) && ammo <= 0)
		{
			RemovePlayerWeapon(playerid, weapon);
		}
	}

	// Warping into vehicles while locked
	/*if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER && GetVehicleParams(GetPlayerVehicleID(playerid), VEHICLE_DOORS) && (!IsVehicleOwner(playerid, GetPlayerVehicleID(playerid)) && pData[playerid][pVehicleKeys] != GetPlayerVehicleID(playerid)))
    {
        new
            Float:x,
            Float:y,
            Float:z;
        GetPlayerPos(playerid, x, y, z);
        SetPlayerPos(playerid, x, y, z + 1.0);
        GameTextForPlayer(playerid, "~r~This vehicle is locked!", 3000, 3);
    }*/
}

stock RemovePlayerWeapon(playerid, weaponid)
{
	// Reset the player's weapons.
	ResetPlayerWeapons(playerid);
	// Set the armed slot to zero.
	SetPlayerArmedWeapon(playerid, 0);
	// Set the weapon in the slot to zero.
	pData[playerid][pACTime] = gettime() + 2;
	pData[playerid][pGuns][g_aWeaponSlots[weaponid]] = 0;
	// Set the player's weapons.
	SetWeapons(playerid);
}

enum ac_info {
	acID,
	acName[60],
	acValue
};

new AntiCheat[53][ac_info];
new player_warning_ac[MAX_PLAYERS];

function load_anticheat() 
{
	new Cache:result, rows;
	result = mysql_query(g_SQL, "SELECT * FROM `anticheats`");
	rows = cache_num_rows();
	for(new i = 0; i < rows; i++) {
		AntiCheat[i][acID] = i;

		cache_get_value_name(i, "cheatname", AntiCheat[i][acName]);
		cache_get_value_int(i, "cheatvalue", AntiCheat[i][acValue]);
	}
	cache_delete(result);
	printf("[Anti-cheat]: berhasil dimuat: %i", rows);
	return 1;
}

stock dialog_anticheat(playerid)
{

	new str[750];
	new String[750];

	new ac_params[3][50] = {"{EB7C02}Disable","{008000}Kick","{71E00B}Warn"};

	for(new i; i<53; i++)
	{
		format(str, 750, "%d\t%s\t%s\n",AntiCheat[i][acID],AntiCheat[i][acName],ac_params[AntiCheat[i][acValue]]);
		strcat(String, str);
	}
	return ShowPlayerDialog(playerid, DIALOG_ANTICHEATDAYSAMP ,DIALOG_STYLE_TABLIST,"Anti-cheat",String,"Edit","Tutup");
}

epublic: OnCheatDetected(playerid, const ip_address[], type, code)
{		
		player_warning_ac[playerid]++;
		SendAnticheat(COLOR_YELLOW, ""RED_E"%s"WHITE_E"[%i] is possibly use %s[%i]",
		ReturnName(playerid), playerid, AntiCheat[code][acName], code);
		switch(code) {
			case 38: {
				SendClientMessage(playerid, COLOR_GREY, "{ffffff}PERINGATAN! Koneksi internet anda buruk, Memungkinkan anda dikeluarkan dari server!");
				SendClientMessage(playerid, COLOR_GREY, "{ffffff}Agar bermain lebih nyaman, Anda perlu mengoptimalkan resolusi layar anda.");
				SendClientMessage(playerid, COLOR_GREY, "{ffffff}Kami sangat menyarankan anda untuk memeriksa jika PC anda tidak ada virus yang berbahaya.");
			    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "Check your PC/Android");
			    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
			    forex(i, 24)
			    {
			        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
			    }
			    SelectTextDraw(playerid, COLOR_BLUE);
			    TogglePlayerControllable(playerid, 0);	
			    KickEx(playerid, 500);			
				return true;
			}
			case 40: {
				SendClientMessage(playerid, COLOR_GREY, MAX_CONNECTS_MSG);
				AntiCheatKickWithDesync(playerid, 40);
				return true;
			}
			case 41: {
				//SendClientMessage(playerid, COLOR_GREY, UNKNOWN_CLIENT_MSG);
				AntiCheatKickWithDesync(playerid, 41);
				return true;
			}
			case 15: {
				Info(playerid, "Anti-Cheat | Weapon-Hack Deteced");
			    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "Weapon-Hack Deteced");
			    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
			    forex(i, 24)
			    {
			        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
			    }
			    SelectTextDraw(playerid, COLOR_BLUE);
			    TogglePlayerControllable(playerid, 0);
			    KickEx(playerid, 500);
			}
			case 16: {
				Info(playerid, "Anti-Cheat | Weapon-Hack (SpawnGun) Deteced");
			    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "Weapon-Hack (SpawnGun) Deteced");
			    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
			    forex(i, 24)
			    {
			        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
			    }
			    SelectTextDraw(playerid, COLOR_BLUE);
			    TogglePlayerControllable(playerid, 0);	
			    KickEx(playerid, 500);
			}
			case 17: {
				Info(playerid, "Anti-Cheat | Weapon-Hack (Infinity Ammo) Deteced");
			    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "Weapon-Hack (Infinity Ammo) Deteced");
			    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
			    forex(i, 24)
			    {
			        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
			    }
			    SelectTextDraw(playerid, COLOR_BLUE);
			    TogglePlayerControllable(playerid, 0);	
			    KickEx(playerid, 500);
			}
		}
		if(player_warning_ac[playerid] >= 3)
		{
			player_warning_ac[playerid] = 0;
			SendAnticheat(COLOR_YELLOW, ""RED_E"%s"WHITE_E"[%i] Kicked by using %s[%i]",
			ReturnName(playerid), playerid, AntiCheat[code][acName], code);
		    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][20], "%s [%i]", AntiCheat[code][acName], code);
		    PlayerTextDrawSetString(playerid, KickPlayerRules[playerid][19], sprintf("Your Kick (Admin %s)", SERVER_BOT));
		    forex(i, 24)
		    {
		        PlayerTextDrawShow(playerid, KickPlayerRules[playerid][i]);
		    }
		    SelectTextDraw(playerid, COLOR_BLUE);
		    TogglePlayerControllable(playerid, 0);
		    KickEx(playerid, 500);	
		}
	return 1;
}

CMD:anticheatac(playerid,params[])
{
	if(pData[playerid][pAdmin] < 10)
		return PermissionError(playerid);
	return dialog_anticheat(playerid);
}