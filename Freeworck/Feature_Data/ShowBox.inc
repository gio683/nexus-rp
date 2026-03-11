/*

    UI SYSTEM SHOW ITEMS BOX

*/

enum eItemBox
{
	ItemBoxIcon,
	ItemBoxMessage[320],
	ItemBoxJumlahMessage[200],
	ItemBoxLoading,
	ItemBoxSize
}
new InfoItemBox[MAX_PLAYERS][7][eItemBox];
new MaxPlayerItemBox[MAX_PLAYERS];
new PlayerText: td_infoitembox[MAX_PLAYERS][5*10];
new IndexItemBox[MAX_PLAYERS];

function HideItemBox(playerid)
{
	if(!IndexItemBox[playerid]) return 1;
	--IndexItemBox[playerid];
	MaxPlayerItemBox[playerid]--;
	for(new i=-1;++i<10;) PlayerTextDrawDestroy(playerid, td_infoitembox[playerid][(IndexItemBox[playerid]*10)+i]);
	return 1;
}

stock ShowItemBox(playerid, string[], total[], model, time)
{
	if(MaxPlayerItemBox[playerid] == 5) return 1;
	MaxPlayerItemBox[playerid]++;
	new validtime = time*1000;
	for(new x=-1; ++x <IndexItemBox[playerid];)
	{
		for(new i=-1;++i<9;) PlayerTextDrawDestroy(playerid, td_infoitembox[playerid][(x*10) + i]);
		InfoItemBox[playerid][IndexItemBox[playerid]-x] = InfoItemBox[playerid][(IndexItemBox[playerid]-x)-1];
	}
    PlayerPlaySound(playerid, 1150, 0.0, 0.0, 0.0);
	format(InfoItemBox[playerid][0][ItemBoxMessage], 320, "%s", string);
	format(InfoItemBox[playerid][0][ItemBoxJumlahMessage], 200, "%s", total);
	InfoItemBox[playerid][0][ItemBoxIcon] = model;

	++IndexItemBox[playerid];
	new Float:new_x=0.0;
	for(new x=-1;++x<IndexItemBox[playerid];)
	{
		CreateItemBox(playerid, x, x * 10, new_x);
		new_x += (InfoItemBox[playerid][x][ItemBoxSize]*7.25)+55.0;
	}
	SetTimerEx("HideItemBox", validtime, false, "d", playerid);
	return 1;
}

stock CreateItemBox(const playerid, index, i, const Float:new_x)
{
	new lines = InfoItemBox[playerid][index][ItemBoxSize];
	new Float:x = (lines * 10) + new_x;
	new Float:posisibaru = x+11.0;

	//
    td_infoitembox[playerid][++i] = CreatePlayerTextDraw(playerid, 2.000+posisibaru, 200.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, td_infoitembox[playerid][i], 38.000, 41.000);
    PlayerTextDrawAlignment(playerid, td_infoitembox[playerid][i], 1);
    PlayerTextDrawColor(playerid, td_infoitembox[playerid][i], 572863689);
    PlayerTextDrawSetShadow(playerid, td_infoitembox[playerid][i], 0);
    PlayerTextDrawSetOutline(playerid, td_infoitembox[playerid][i], 0);
    PlayerTextDrawBackgroundColor(playerid, td_infoitembox[playerid][i], 255);
    PlayerTextDrawFont(playerid, td_infoitembox[playerid][i], 4);
    PlayerTextDrawSetProportional(playerid, td_infoitembox[playerid][i], 1);
    PlayerTextDrawShow(playerid, td_infoitembox[playerid][i]);

    td_infoitembox[playerid][++i] = CreatePlayerTextDraw(playerid, 2.000+posisibaru, 241.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, td_infoitembox[playerid][i], 38.000, 2.000);
    PlayerTextDrawAlignment(playerid, td_infoitembox[playerid][i], 1);
    PlayerTextDrawColor(playerid, td_infoitembox[playerid][i], 281255423);
    PlayerTextDrawSetShadow(playerid, td_infoitembox[playerid][i], 0);
    PlayerTextDrawSetOutline(playerid, td_infoitembox[playerid][i], 0);
    PlayerTextDrawBackgroundColor(playerid, td_infoitembox[playerid][i], 255);
    PlayerTextDrawFont(playerid, td_infoitembox[playerid][i], 4);
    PlayerTextDrawSetProportional(playerid, td_infoitembox[playerid][i], 1);
    PlayerTextDrawShow(playerid, td_infoitembox[playerid][i]);

    td_infoitembox[playerid][++i] = CreatePlayerTextDraw(playerid, 21.000+posisibaru, 201.000, InfoItemBox[playerid][index][ItemBoxJumlahMessage]);
    PlayerTextDrawLetterSize(playerid, td_infoitembox[playerid][i], 0.097, 0.699);
    PlayerTextDrawAlignment(playerid, td_infoitembox[playerid][i], 2);
    PlayerTextDrawColor(playerid, td_infoitembox[playerid][i], -1);
    PlayerTextDrawSetShadow(playerid, td_infoitembox[playerid][i], 0);
    PlayerTextDrawSetOutline(playerid, td_infoitembox[playerid][i], 0);
    PlayerTextDrawBackgroundColor(playerid, td_infoitembox[playerid][i], 150);
    PlayerTextDrawFont(playerid, td_infoitembox[playerid][i], 1);
    PlayerTextDrawSetProportional(playerid, td_infoitembox[playerid][i], 1);
    PlayerTextDrawShow(playerid, td_infoitembox[playerid][i]);

    td_infoitembox[playerid][++i] = CreatePlayerTextDraw(playerid, 3.000+posisibaru, 234.000,  InfoItemBox[playerid][index][ItemBoxMessage]);
    PlayerTextDrawLetterSize(playerid, td_infoitembox[playerid][i], 0.097, 0.699);
    PlayerTextDrawAlignment(playerid, td_infoitembox[playerid][i], 1);
    PlayerTextDrawColor(playerid, td_infoitembox[playerid][i], -1);
    PlayerTextDrawSetShadow(playerid, td_infoitembox[playerid][i], 0);
    PlayerTextDrawSetOutline(playerid, td_infoitembox[playerid][i], 0);
    PlayerTextDrawBackgroundColor(playerid, td_infoitembox[playerid][i], 150);
    PlayerTextDrawFont(playerid, td_infoitembox[playerid][i], 1);
    PlayerTextDrawSetProportional(playerid, td_infoitembox[playerid][i], 1);
    PlayerTextDrawShow(playerid, td_infoitembox[playerid][i]);

    td_infoitembox[playerid][++i] = CreatePlayerTextDraw(playerid, -24.000+posisibaru, 176.000, "_");
    PlayerTextDrawTextSize(playerid, td_infoitembox[playerid][i], 90.000, 90.000);
    PlayerTextDrawAlignment(playerid, td_infoitembox[playerid][i], 1);
    PlayerTextDrawColor(playerid, td_infoitembox[playerid][i], -1);
    PlayerTextDrawSetShadow(playerid, td_infoitembox[playerid][i], 0);
    PlayerTextDrawSetOutline(playerid, td_infoitembox[playerid][i], 0);
    PlayerTextDrawBackgroundColor(playerid, td_infoitembox[playerid][i], 0);
    PlayerTextDrawFont(playerid, td_infoitembox[playerid][i], 5);
    PlayerTextDrawSetProportional(playerid, td_infoitembox[playerid][i], 0);
    PlayerTextDrawSetPreviewModel(playerid, td_infoitembox[playerid][i], InfoItemBox[playerid][index][ItemBoxIcon]);
    PlayerTextDrawSetPreviewRot(playerid, td_infoitembox[playerid][i], 0.000, 0.000, 0.000, 2.098);
    PlayerTextDrawSetPreviewVehCol(playerid, td_infoitembox[playerid][i], 0, 0);
    PlayerTextDrawShow(playerid, td_infoitembox[playerid][i]);
	return true;
}