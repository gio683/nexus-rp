#include <YSI_Coding\y_hooks>

/* Variable */
#define Restart:: restart_

enum restart_stuff{
    bool:restartExists
}
new RestartVars[restart_stuff];

enum player_restart_stuff{
    timerPlayer
}
new PlayerRestartVars[MAX_PLAYERS][player_restart_stuff];

new Text: ServerInfoTD[1];

/* Callback */
hook OnGameModeInit(){
    RestartVars[restartExists] = false;
	ServerInfoTD[0] = TextDrawCreate(22.005966, 209.766693, "~r~Restart Server:~w~ ");
	TextDrawLetterSize(ServerInfoTD[0], 0.263191, 1.156665);
	TextDrawTextSize(ServerInfoTD[0], 1280.000000, 1280.000000);
	TextDrawAlignment(ServerInfoTD[0], 1);
	TextDrawColor(ServerInfoTD[0], 0xFFFFFFFF);
	TextDrawUseBox(ServerInfoTD[0], 0);
	TextDrawBoxColor(ServerInfoTD[0], 0x80808080);
	TextDrawSetShadow(ServerInfoTD[0], 0);
	TextDrawSetOutline(ServerInfoTD[0], 1);
	TextDrawBackgroundColor(ServerInfoTD[0], 0x000000FF);
	TextDrawFont(ServerInfoTD[0], 3);
	TextDrawSetProportional(ServerInfoTD[0], 1);
	TextDrawSetSelectable(ServerInfoTD[0], 0);    
    return true;
}

/* Function */
stock Restart::ConvertMenit(time){
    // http://forum.sa-mp.com/showpost.php?p=3223897&postcount=11
    new string[15];//-2000000000:00 could happen, so make the string 15 chars to avoid any errors
    format(string, sizeof(string), "%02d:%02d", time / 60, time % 60);
    return string;    
}

/* Command */
CMD:restart(playerid, params[])
{
	static
        timeSecond; 

    if(AccountData[playerid][pAdmin] < 10)
       return PermissionError(playerid);
   
    if(!AccountData[playerid][pAdminDuty])
        return ErrorMsg(playerid, "Tidak bisa menggunakan perintah admin saat tidak bertugas");

	if(sscanf(params, "d", timeSecond)) // Jika Kalian Input 1 Maka akan Menjadi 10 detik.
		return Usage(playerid, "/restart [time]");    

    foreach(new i : Player){
        PlayerRestartVars[i][timerPlayer] = timeSecond * 10; // Anda Yang Di Input Akan Di Kali 10.
        TextDrawShowForPlayer(i, ServerInfoTD[0]);
        RestartVars[restartExists] = true;
    }
    return 1;
}

/* Timer */
task TimerRestart[1000](){
    foreach(new i : Player){
        if(RestartVars[restartExists]){
            if(PlayerRestartVars[i][timerPlayer] > 0){
                PlayerRestartVars[i][timerPlayer]--;

                if(PlayerRestartVars[i][timerPlayer]-60 < 1){
                    TextDrawSetString(ServerInfoTD[0], sprintf("~r~Restart Server:~w~ 00:0%d", PlayerRestartVars[i][timerPlayer]));
                }
                else{
                    TextDrawSetString(ServerInfoTD[0], sprintf("~r~Restart Server:~w~ %s", Restart::ConvertMenit(PlayerRestartVars[i][timerPlayer])));
                }
            }
            else if(PlayerRestartVars[i][timerPlayer] <= 0){
                TextDrawHideForPlayer(i, ServerInfoTD[0]);
                RestartVars[restartExists] = false;
                SendClientMessageToAll(-1, "Server Telah Di Restart.");
                SendRconCommand("0001000100");
                // TODO: Masukan Script Save Player Data Anda. Contoh: SaveCharacter(i); 
                KickEx(i);
                #if defined DEBUG_MODE
                    print("[DEBUG] Server Telah Berhasil Di Restart.");
                #endif
            } 
        }
    }
    return 1;
}