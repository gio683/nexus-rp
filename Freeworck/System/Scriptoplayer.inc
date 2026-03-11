#include <YSI_Coding\y_hooks>

#define MAX_TOP 3

new TopName[MAX_TOP][25];
new TopLevel[MAX_TOP];
new TopSkin[MAX_TOP];
new TopActor[MAX_TOP];
new Text3D:TopLabel[MAX_TOP];

hook OnGameModeInit()
{
    for (new i = 0; i < MAX_TOP; i++)
    {
        TopActor[i] = INVALID_ACTOR_ID;
    }

    LoadTopLevel();
    SetTimer("LoadTopLevel", 60000, true);
    return 1;
}

forward LoadTopLevel();
public LoadTopLevel()
{
    mysql_tquery(g_SQL,"SELECT username, level, skin FROM players ORDER BY level DESC LIMIT 3", "OnLoadTopLevel");
    return 1;
}

forward OnLoadTopLevel();
public OnLoadTopLevel()
{
    new rows = cache_num_rows();
    if (rows == 0) return 1;

    for (new i = 0; i < MAX_TOP; i++)
    {
        cache_get_value(i, "username", TopName[i]);
        cache_get_value_int(i, "level", TopLevel[i]);
        cache_get_value_int(i, "skin", TopSkin[i]);

        if (TopSkin[i] < 1 || TopSkin[i] > 311) TopSkin[i] = 1;
        if (TopActor[i] != INVALID_ACTOR_ID)
        {
            DestroyActor(TopActor[i]);
            Delete3DTextLabel(TopLabel[i]);
        }

        new Float:x, Float:y, Float:z, Float:a;

        switch (i)
        {
            case 0: { x = 1687.8314; y = -2267.3870; z = 13.4803; a = 87.7310; } // TOP NEXUS 1
            case 1: { x = 1688.0408; y = -2265.5518; z = 13.4776; a = 83.1760; } // TOP NEXUS 2
            case 2: { x = 1687.7308; y = -2268.9429; z = 13.4826; a = 97.9028; } // TOP NEXUS 3
        }

        TopActor[i] = CreateActor(TopSkin[i], x, y, z, a);
        SetActorVirtualWorld(TopActor[i], 0);
        SetActorInvulnerable(TopActor[i], true);
        SetActorHealth(TopActor[i], 999999);


        new msg[128];
        format(msg, sizeof msg, "{FFD700}TOP %d\n{FFFFFF}%s\n{00C0FF}Level: %d", i + 1, TopName[i], TopLevel[i]);
        TopLabel[i] = Create3DTextLabel(msg, 0xFFFFFFFF, x, y, z + 1.0, 25.0, 0, 0);
    }
    return 1;
}

stock SavePlayerSkin(playerid)
{
    new query[128];
    mysql_format(g_SQL, query, sizeof query, "UPDATE players SET skin='%d' WHERE username='%e'", GetPlayerSkin(playerid), pData[playerid][pUsername]);
    mysql_tquery(g_SQL, query);
}

stock UpdateTopSystem()
{
    LoadTopLevel();
}
