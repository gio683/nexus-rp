Dialog:TestSurgey(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        new player = pData[playerid][pSurgeyID];

        pData[player][pStartSurgey] = 1;
        pData[player][pSurgeryTimer] = SetTimerEx("Treatment", 60000, false, "d", player);
        SendCustomMessage(player, "SURGERY", ""YELLOW_E"%s "WHITE_E"memulai operasi pada Anda.", ReturnName(playerid));
        SendCustomMessage(player, "SURGERY", "Anda diharuskan menunggu sekitar "GREEN_E"2 menit "WHITE_E"untuk menyelesaikan operasi.");
        SendCustomMessage(playerid, "SURGERY", "Anda melakukan operasi untuk "YELLOW_E"%s.", ReturnName(player));
    }
    return 1;
}
