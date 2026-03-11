#define MAX_NSBOARD 2

enum E_BNSPACKAGE
{
	Float: FNSboard[6],
	nsBoardID,
	NSboardTimer
}
new
	NSBData[MAX_NSBOARD][E_BNSPACKAGE],
	Iterator: NSboards<MAX_NSBOARD>;

IsPlayerInNewbieSchool(playerid)
{
    if(IsPlayerInRangeOfPoint(playerid, 80.0, 767.7925, -38.3947, 1004.2186))
    	return 1;
	return 0;
}

new
	DB: ScriptDBHandle;

new
	DBStatement: LoadNSboard,
	DBStatement: AddNSboard,
	DBStatement: UpdateNSboard,
	DBStatement: RemoveNSboard;

LoadNSOPackageData()
{
	for(new i; i < MAX_NSBOARD; i++)
	{
	    NSBData[i][nsBoardID] = NSBData[i][NSboardTimer] = -1;
	}

	//bukan db dan buat db
	ScriptDBHandle = db_open("NSPACKAGE.db");
	db_query(ScriptDBHandle, "CREATE TABLE IF NOT EXISTS BoardNS (ID INTEGER, PosX FLOAT, PosY FLOAT, PosZ FLOAT, RotX FLOAT, RotY FLOAT, RotZ FLOAT)");
	db_query(ScriptDBHandle, "CREATE TABLE IF NOT EXISTS BoardSNS (ID INTEGER, PosX FLOAT, PosY FLOAT, PosZ FLOAT, RotX FLOAT, RotY FLOAT, RotZ FLOAT)");

	//Board select
	LoadNSboard = db_prepare(ScriptDBHandle, "SELECT * FROM BoardNS");
	AddNSboard = db_prepare(ScriptDBHandle, "INSERT INTO BoardNS (ID, PosX, PosY, PosZ, RotX, RotY, RotZ) VALUES (?, ?, ?, ?, ?, ?, ?)");
    UpdateNSboard = db_prepare(ScriptDBHandle, "UPDATE BoardNS SET PosX=?, PosY=?, PosZ=?, RotX=?, RotY=?, RotZ=? WHERE ID=?");
	RemoveNSboard = db_prepare(ScriptDBHandle, "DELETE FROM BoardNS WHERE ID=?");
	//sboard select

	// load Board
	new id, Float: pos[3], Float: rot[3];
	stmt_bind_result_field(LoadNSboard, 0, DB::TYPE_INTEGER, id);
	stmt_bind_result_field(LoadNSboard, 1, DB::TYPE_FLOAT, pos[0]);
	stmt_bind_result_field(LoadNSboard, 2, DB::TYPE_FLOAT, pos[1]);
	stmt_bind_result_field(LoadNSboard, 3, DB::TYPE_FLOAT, pos[2]);
	stmt_bind_result_field(LoadNSboard, 4, DB::TYPE_FLOAT, rot[0]);
	stmt_bind_result_field(LoadNSboard, 5, DB::TYPE_FLOAT, rot[1]);
	stmt_bind_result_field(LoadNSboard, 6, DB::TYPE_FLOAT, rot[2]);

	if(stmt_execute(LoadNSboard))
	{
	    while(stmt_fetch_row(LoadNSboard))
	    {
            NSBData[id][FNSboard][0] = pos[0];
		 	NSBData[id][FNSboard][1] = pos[1];
		  	NSBData[id][FNSboard][2] = pos[2];
	        NSBData[id][FNSboard][3] = rot[0];
		 	NSBData[id][FNSboard][4] = rot[1];
		  	NSBData[id][FNSboard][5] = rot[2];

		    NSBData[id][nsBoardID] = CreateDynamicObject(7901, NSBData[id][FNSboard][0], NSBData[id][FNSboard][1], NSBData[id][FNSboard][2], NSBData[id][FNSboard][3], NSBData[id][FNSboard][4], NSBData[id][FNSboard][5]);
		    SetDynamicObjectMaterialText(NSBData[id][nsBoardID], 0, " ", 130, "Ariel", 27, 1, -1, -16777216, 1);
			Iter_Add(NSboards, id);
		}

		printf("[Newbie School Package] Loaded %d object.", Iter_Count(NSboards));
	}

	return 1;
}

NSB_BeingEdited(id)
{
	if(!Iter_Contains(NSboards, id)) return 0;
	foreach(new i : Player) if(EditingnsbID[i] == id) return 1;
	return 0;
}

CMD:creatensb(playerid, params[])
{
	if(pData[playerid][pAdmin] < 5) return PermissionError(playerid);
	new id = Iter_Free(NSboards);
	if(id == -1) return Error(playerid, "Can't add any more Object.");
 	new Float: x, Float: y, Float: z, Float: a;
 	GetPlayerPos(playerid, x, y, z);
 	GetPlayerFacingAngle(playerid, a);
 	x += (3.0 * floatsin(-a, degrees));
	y += (3.0 * floatcos(-a, degrees));
	z -= 1.0;

	NSBData[id][FNSboard][0] = x;
	NSBData[id][FNSboard][1] = y;
	NSBData[id][FNSboard][2] = z;
	NSBData[id][FNSboard][3] = NSBData[id][FNSboard][4] = NSBData[id][FNSboard][5] = 0.0;

	NSBData[id][nsBoardID] = CreateDynamicObject(7901, NSBData[id][FNSboard][0], NSBData[id][FNSboard][1], NSBData[id][FNSboard][2], NSBData[id][FNSboard][3], NSBData[id][FNSboard][4], NSBData[id][FNSboard][5]);
	SetDynamicObjectMaterialText(NSBData[id][nsBoardID], 0, " ", 130, "Ariel", 27, 1, -1, -16777216, 1);
	Iter_Add(NSboards, id);

	stmt_bind_value(AddNSboard, 0, DB::TYPE_INTEGER, id);
    stmt_bind_value(AddNSboard, 1, DB::TYPE_FLOAT, NSBData[id][FNSboard][0]);
    stmt_bind_value(AddNSboard, 2, DB::TYPE_FLOAT, NSBData[id][FNSboard][1]);
    stmt_bind_value(AddNSboard, 3, DB::TYPE_FLOAT, NSBData[id][FNSboard][2]);
    stmt_bind_value(AddNSboard, 4, DB::TYPE_FLOAT, NSBData[id][FNSboard][3]);
    stmt_bind_value(AddNSboard, 5, DB::TYPE_FLOAT, NSBData[id][FNSboard][4]);
    stmt_bind_value(AddNSboard, 6, DB::TYPE_FLOAT, NSBData[id][FNSboard][5]);

    if(stmt_execute(AddNSboard))
    {
        EditingnsbID[playerid] = id;
        EditDynamicObject(playerid, NSBData[id][nsBoardID]);

        SendClientMessage(playerid, COLOR_GREY, "Newbie School: {FFFFFF}Board created.");
        SendClientMessage(playerid, COLOR_GREY, "Newbie School: {FFFFFF}You can edit it right now, or cancel editing and edit it some other time.");
	}

	return 1;
}

CMD:editnsb(playerid, params[])
{
	if(pData[playerid][pAdmin] < 5) return PermissionError(playerid);
    if(EditingnsbID[playerid] != -1) return Error(playerid, "You're already editing a Board.");
	new id;
	if(sscanf(params, "i", id)) return Usage(playerid, "/editnsboard [board id (Default 0)]");
	if(!Iter_Contains(NSboards, id)) return Error(playerid, "ERROR: Invalid ID.");
	if(!IsPlayerInRangeOfPoint(playerid, 30.0, NSBData[id][FNSboard][0], NSBData[id][FNSboard][1], NSBData[id][FNSboard][2])) return SendClientMessage(playerid, COLOR_RED, "ERROR: You're not near the board object you want to edit.");
	EditingnsbID[playerid] = id;
	EditDynamicObject(playerid, NSBData[id][nsBoardID]);
	return 1;
}

CMD:removensb(playerid, params[])
{
	if(pData[playerid][pAdmin] < 5) return PermissionError(playerid);
	new id;
	if(sscanf(params, "i", id)) return Usage(playerid, "/removensboard [board id (Default 0)]");
	if(!Iter_Contains(NSboards, id)) return Error(playerid, "Invalid ID.");
	if(NSB_BeingEdited(id)) return Error(playerid, "Can't remove specified board object because its being edited.");
	DestroyDynamicObject(NSBData[id][nsBoardID]);

	NSBData[id][nsBoardID] = NSBData[id][NSboardTimer] = -1;
	Iter_Remove(NSboards, id);

	stmt_bind_value(RemoveNSboard, 0, DB::TYPE_INTEGER, id);
	if(stmt_execute(RemoveNSboard)) SendClientMessage(playerid, COLOR_GREY, "Newbie School: {FFFFFF}NS BOARD removed.");
	return 1;
}

CMD:boardns(playerid, params[])
{
    new str[200];

    if(pData[playerid][pAdmin] < 1) 
    	return PermissionError(playerid);

    if(!IsPlayerInNewbieSchool(playerid))
        return Error(playerid, "You're not in newbie school.");

    format(str, sizeof(str), ""WHITE_E"Masukan text di bawah untuk memasukan text di board newbie school");
    ShowPlayerDialog(playerid, DIALOG_NEWBIE, DIALOG_STYLE_INPUT, "Newbie School", str, "Input", "Cancel");

    /*if(sscanf(params, "s[128]", text))
        return Usage(playerid, "/boardns [text]");

    if(strlen(text) > 128)
        return Error(playerid, "Text terlalu panjang.");

	for(new i; i < MAX_NSBOARD; i++)
	{
    	FixText(text);
    	format(string,sizeof(string),"%s",ColouredText(text));
    	SetDynamicObjectMaterialText(NSBData[i][nsBoardID], 0, string, 130, "Ariel", 27, 1, -1, -16777216, 1);
	}*/
    return 1;
}