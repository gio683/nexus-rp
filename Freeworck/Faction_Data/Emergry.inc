#define MAX_EMERGENCY (400)

enum emergencyData {
    emergencyExists,
    emergencyFaction,
    emergencyPlayer,
    emergencyText[128 char],
    Float:emergencyX,
    Float:emergencyY,
    Float:emergencyZ
};

new EmergencyData[MAX_EMERGENCY][emergencyData];

Emergency_GetCount(playerid)
{
    new count = 0;

    for (new i = 0; i != MAX_EMERGENCY; i ++) if(EmergencyData[i][emergencyExists] && EmergencyData[i][emergencyPlayer] == playerid) {
        count++;
    }
    return count;
}

/*Emergency_Count()
{
    new count = 0;

    for (new i = 0; i != MAX_EMERGENCY; i ++) if(EmergencyData[i][emergencyExists]) {
        count++;
    }
    return count;
}*/

Emergency_Count2(factiontype)
{
    new count = 0;

    for (new i = 0; i != MAX_EMERGENCY; i ++) if(EmergencyData[i][emergencyExists] && EmergencyData[i][emergencyFaction] == factiontype) {
        count++;
    }
    return count;
}

Emergency_Clear(playerid)
{
    for (new i = 0; i != MAX_EMERGENCY; i ++) if(EmergencyData[i][emergencyExists] && EmergencyData[i][emergencyPlayer] == playerid)
    {
        Emergency_Remove(i);
    }
    return 1;
}

Emergency_Add(playerid, const text[], type = 1)
{
    for (new i = 0; i != MAX_EMERGENCY; i ++)
    {
        if(!EmergencyData[i][emergencyExists])
        {
            EmergencyData[i][emergencyExists] = true;
            EmergencyData[i][emergencyFaction] = type;
            EmergencyData[i][emergencyPlayer] = playerid;
            GetPlayerPos(playerid, EmergencyData[i][emergencyX],EmergencyData[i][emergencyY],EmergencyData[i][emergencyZ]);

            strpack(EmergencyData[i][emergencyText], text, 128 char);
            return i;
        }
    }
    return -1;
}

Emergency_Remove(emergencyid)
{
    if(emergencyid != -1 && EmergencyData[emergencyid][emergencyExists])
    {
        EmergencyData[emergencyid][emergencyExists] = false;
        EmergencyData[emergencyid][emergencyPlayer] = INVALID_PLAYER_ID;
    }
    return 1;
}

stock ShowEmergency(playerid)
{
    if(!Emergency_Count2(GetFactionType(playerid))) return Error(playerid, "Tidak ada laporan.");

    new
        dialog[900],
        text[128];

    format(dialog, sizeof(dialog),"Nomor\tNama (Phone)\tPesan\n");
    for (new i = 0; i != MAX_EMERGENCY; i ++) if(EmergencyData[i][emergencyExists] && EmergencyData[i][emergencyFaction] == GetFactionType(playerid)) {
        strunpack(text, EmergencyData[i][emergencyText]);

        if(strlen(text) > 32)
            format(dialog, sizeof(dialog), "%s#%d\t%s (%d)\t%.32s ...\n", dialog, i, ReturnName(EmergencyData[i][emergencyPlayer]), AccountData[EmergencyData[i][emergencyPlayer]][pPhone], text);
        else
            format(dialog, sizeof(dialog), "%s#%d\t%s (%d)\t%s\n", dialog, i, ReturnName(EmergencyData[i][emergencyPlayer]), AccountData[EmergencyData[i][emergencyPlayer]][pPhone], text);
    }
    Dialog_Show(playerid, DialogEmergencyResult, DIALOG_STYLE_TABLIST_HEADERS,"Daftar Laporan", dialog,"Tanggapi","Keluar");
    return 1;
}

stock AcceptEmergency(playerid, emergencyid)
{
    if((emergencyid < 0 || emergencyid >= MAX_EMERGENCY) || !EmergencyData[emergencyid][emergencyExists])
        return Error(playerid, "Nomor laporan tidak tersedia. daftar emergency dari nomor 0 sampai %d.", MAX_EMERGENCY);

    DisplayNewsMessage(playerid, sprintf("Telah Menanggapi Panggilan Di Area %s.", GetLocation(EmergencyData[emergencyid][emergencyX],EmergencyData[emergencyid][emergencyY],EmergencyData[emergencyid][emergencyZ])));
    Info(EmergencyData[emergencyid][emergencyPlayer], "%s telah menerima laporan milik mu.", ReturnName(playerid));
 
    SetPlayerWaypoint(playerid, sprintf("Call Response ~y~%s", EmergencyData[emergencyid][emergencyPlayer]), EmergencyData[emergencyid][emergencyX],EmergencyData[emergencyid][emergencyY],EmergencyData[emergencyid][emergencyZ]);
    Succes(playerid, "Lokasi terakhir pelapor telah di tandai di peta");
    Emergency_Remove(emergencyid);
    return 1;
}

CMD:ae(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if	(!AccountData[playerid][pOnDuty])
		return Error(playerid, "Tidak bisa saat tidak bertugas");

    if(isnull(params)) return Usage(playerid, "/ae [emergency id] (/emergencys for a list)");

    AcceptEmergency(playerid, strval(params));
    return 1;
}

CMD:emergencys(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if  (!AccountData[playerid][pOnDuty])
        return Error(playerid, "Tidak bisa saat tidak bertugas");

    ShowEmergency(playerid);
    return 1;
}

CMD:clearallemergencys(playerid, params[])
{
    if(pData[playerid][pInjured] == 1)  return Error(playerid, "You injured at the moment.");
    if(pData[playerid][pAdmin] < 6)
        return PermissionError(playerid);

    if	(!AccountData[playerid][pAdminDuty])
		return Error(playerid, "Tidak bisa menggunakan perintah admin saat tidak bertugas");

    new
        count;

    for (new i = 0; i != MAX_EMERGENCY; i ++)
    {
        if(EmergencyData[i][emergencyExists]) {
            Emergency_Remove(i);
            count++;
        }
    }
    if(!count)
        return Error(playerid, "Tidak ada laporan darurat aktif untuk ditampilkan.");
    return 1;
}

Dialog:DialogEmergencyResult(playerid, response, listitem, inputtext[]) {
    if(response) {
        new string[225];

        new
            text[128],
            count = 0,
            header[25];

        
        for (new i = 0; i != MAX_EMERGENCY; i ++)
        {
            if(EmergencyData[i][emergencyExists] && EmergencyData[i][emergencyFaction] == GetFactionType(playerid) && count++ == listitem)
            {
                strunpack(text, EmergencyData[i][emergencyText]);
                format(header, sizeof(header), ""YELLOW_E"Nomor Laporan: #%d", i);
                format(string,sizeof(string),""WHITE"Pelapor: "YELLOW_E"%s\n"WHITE"Pesan: "YELLOW_E"%s.", ReturnName(EmergencyData[i][emergencyPlayer]), text);
                Dialog_Show(playerid, DialogAcceptEmergency, DIALOG_STYLE_MSGBOX,header,string,"Tanggapi","Kembali"), SetPVarInt(playerid, "holdingEmergencyID", i);
            }
        }

    }
    return 1;
}

Dialog:DialogAcceptEmergency(playerid, response, listitem, inputtext[]) {
    if (response) {
        new emergencyid = GetPVarInt(playerid, "holdingEmergencyID");

        AcceptEmergency(playerid, emergencyid);
    } else ShowEmergency(playerid), DeletePVar(playerid, "holdingEmergencyID");
    return 1;
}