// ------------------------------------------------------------------------------
#include <YSI_Coding\y_hooks>

// ------------------------------------------------------------------------------
static
    playerWaypoint[MAX_PLAYERS],
    waypointName[MAX_PLAYERS][24],
    Float:waypointLoc[MAX_PLAYERS][3],
    PlayerText:waypointTD[MAX_PLAYERS][2];

// ------------------------------------------------------------------------------
IsPlayerShowWaypoint(playerid)
{
    if(!playerWaypoint[playerid]) return 0;
    return 1;
}

SetPlayerWaypoint(playerid, name[], Float:x, Float:y, Float:z)
{
    format(waypointName[playerid], 24, name);

    playerWaypoint[playerid] = true;

    waypointLoc[playerid][0] = x;
    waypointLoc[playerid][1] = y;
    waypointLoc[playerid][2] = z;

    SetPlayerRaceCheckpoint(playerid, 1, x, y, z, -1, -1, -1, 3);

    return 1;
}

DisableWaypoint(playerid)
{
    if(!IsPlayerShowWaypoint(playerid)) return 0;

    DisablePlayerRaceCheckpoint(playerid);

    playerWaypoint[playerid] = false;
    return 1;
}

// ------------------------------------------------------------------------------
hook OnPlayerDisconnect(playerid, reason)
{
    DisableWaypoint(playerid);
}

hook OnPlayerEnterRaceCP(playerid)
{
    if(IsPlayerShowWaypoint(playerid))
    {
        DisableWaypoint(playerid);
        ShowDiplay(playerid, "GPS", "~b~~h~You are now arrived!", 2);
    }
}

//faction map name
new gListedItems[MAX_PLAYERS][100];
new const PublicName[][2560] =
{
    "Balai Kota",
	"Police Nexus",
    "Hospital Nexus",
    "Lounge",
    "SaNews",
    "Insurance",
    "Impounded",
    "Bank Nexus",
    "Mekanic"
};

new const PublicName1[][2560] =
{
    "Component Shopt",
	"Dealership",
    "Bar Girl(Healing)",
	"Wahana Los Santos(Healing)",
	"City Warehouse",
	"Casino (Dragon)",
    "Ikea"
};

new const JobLocName[][2560] =
{
    "Wood Processing (Carpenter)",
    "Oil Miner's Locker",
    "Oil Extraction",
    "Oil Processing",
    "Mining Site",
    "Stone Washing Place",
    "Melting Ground",
    "Recyle",
    "Recycle Recycling",
    "Chicken Shop",
    "Farmer Buy Seeds",
    "Farmer Plant",
    "Farmer Process",
    "Mlik",
    "Driver Bus",
    "Multi Electric",
    "Tailor"
};

new Float:JobPoint[][] =
{
	{-551.9297,-194.0379,78.4063},//Pengolahan Kayu (Tukang Kayu)
	{253.6719,1452.0332,10.5859},//Locker Penambang Minyak
	{267.1110,1344.5775,10.5859},//Pengambilan Minyak
	{245.9491,1385.8496,23.3703},//Pengolahan Minyak
	{638.6649,851.1948,-42.9609},//Tempat Penambangan
    {170.1507,640.1053,-0.0524},//Tempat Mencuci Batu
    {685.251, 834.89, -42.9609},//Tempat Peleburan
    {-16.0587,1339.1948,9.1719}, //recyle
    {17.7390,1359.5496,9.1719}, //daur ulang
    {-2090.9690,-2427.4111,30.6722}, //lokasi ayam
    {-1061.6097,-1195.5486,129.8281}, //FARMER buy
    {-382.5040,-1430.7963,25.7266}, //farmer plant
    {860.8218,-1245.3116,14.7578}, //proses farmer
    {-370.5181,-1050.6816,59.2941}, //milk
    {2154.5239,-2129.9746,13.3123}, //BUSDRIVE
    {-2521.2703,-624.9352,132.7835}, //PLN
    {1982.8616,-2069.6113,13.5352} //TAILOR
};

new Float:PublicPoint[][] =
{
	{1130.4077,-2036.7030,69.0078},// Balai Kota
    {1041.03,-2011.55,12.95,175.88},// Kantor Polisi
    {1173.5833,-1323.2025,15.1954},// Rumah Sakit
    {2294.65,947.84,10.82}, // Lounge
    {640.2252,-1358.3782,12.9754}, //Sanews
    {1020.5152,-1953.6028,13.1335}, // Ansurasi
    {-58.5128,-1589.3042,2.6107}, //Impounded
    {2168.44,954.76,10.82,39.00},//Bank Kota
    {2432.829101,124.453147,26.514705} //Mekanic
};

new Float:PublicPoint1[][] =
{
    {854.5056,-605.2024,18.4219}, // Toko Component
    {1724.4940,-1129.0198,24.1931}, //Dealership
    {-2649.2998,1410.0579,906.2734}, // Bar +18
    {378.6098,-2083.0393,8.6034}, // Wahana Los Santos
    {395.6922,-1912.4735,7.8359}, //gudang
    {2019.3342,1007.8108,10.8203}, //casino
    {1120.4847,-975.1923,43.7847} //ikea
};

Dialog:DIALOG_GPS_PUBLIC(playerid, response, listitem, inputtext[])
{
    if (response)
    {
        new id = listitem;

        SetPlayerWaypoint(playerid, "Public GPS", PublicPoint[id][0], PublicPoint[id][1], PublicPoint[id][2]);
        SuccesMsg(playerid, sprintf("Rute ke Public GPS %s, lanjutkan ke waypoint", GetLocation(PublicPoint[id][0], PublicPoint[id][1], PublicPoint[id][2])));
    }
}

Dialog:DIALOG_GPS_PUBLIC1(playerid, response, listitem, inputtext[])
{
    if (response)
    {
        new id = listitem;

        SetPlayerWaypoint(playerid, "Public GPS", PublicPoint1[id][0], PublicPoint1[id][1], PublicPoint1[id][2]);
        SuccesMsg(playerid, sprintf("Rute ke Public GPS %s, lanjutkan ke waypoint", GetLocation(PublicPoint1[id][0], PublicPoint1[id][1], PublicPoint1[id][2])));
    }
}

Dialog:DIALOG_GPS_JOB(playerid, response, listitem, inputtext[])
{
    if (response)
    {
        new id = listitem;

        SetPlayerWaypoint(playerid, "Public GPS", JobPoint[id][0], JobPoint[id][1], JobPoint[id][2]);
        SuccesMsg(playerid, sprintf("Rute ke Jobs GPS %s, lanjutkan ke waypoint", GetLocation(JobPoint[id][0], JobPoint[id][1], JobPoint[id][2])));
    }
}

stock ShowPublicLocation(playerid)
{
	new str[2560];
	format(str, sizeof(str), "Nama\tLokasi\tJarak\n");
	forex(i, sizeof(PublicName))
	{
		format(str, sizeof(str), "%s%s\t%s\t"YELLOW_E"%.2f Meter\n", str, PublicName[i], GetLocation(PublicPoint[i][0], PublicPoint[i][1], PublicPoint[i][2]), GetPlayerDistanceFromPoint(playerid, PublicPoint[i][0], PublicPoint[i][1], PublicPoint[i][2]));
	}
	Dialog_Show(playerid, DIALOG_GPS_PUBLIC, DIALOG_STYLE_TABLIST_HEADERS, "{2c3e50}Nexus{ffffff} - GPS", str, "Select", "Close");
	return 1;
}

stock ShowPublicLocation1(playerid)
{
	new str[2560];
	format(str, sizeof(str), "Nama\tLokasi\tJarak\n");
	forex(i, sizeof(PublicName1))
	{
		format(str, sizeof(str), "%s%s\t%s\t"YELLOW_E"%.2f Meter\n", str, PublicName1[i], GetLocation(PublicPoint1[i][0], PublicPoint1[i][1], PublicPoint1[i][2]), GetPlayerDistanceFromPoint(playerid, PublicPoint1[i][0], PublicPoint1[i][1], PublicPoint1[i][2]));
	}
	Dialog_Show(playerid, DIALOG_GPS_PUBLIC1, DIALOG_STYLE_TABLIST_HEADERS, "{2c3e50}ModernCity{ffffff} - GPS", str, "Select", "Close");
	return 1;
}

stock ShowJobLocation(playerid)
{
	new str[2560];
	format(str, sizeof(str), "Nama\tLokasi\tJarak\n");
	forex(i, sizeof(JobLocName))
	{
		format(str, sizeof(str), "%s%s\t%s\t"YELLOW_E"%.2f Meter\n", str, JobLocName[i], GetLocation(JobPoint[i][0], JobPoint[i][1], JobPoint[i][2]), GetPlayerDistanceFromPoint(playerid, JobPoint[i][0], JobPoint[i][1], JobPoint[i][2]));
	}
	Dialog_Show(playerid, DIALOG_GPS_JOB, DIALOG_STYLE_TABLIST_HEADERS, "Job Location", str, "Select", "Close");
	return 1;
}
