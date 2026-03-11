#include <YSI_Coding\y_hooks>

// #define ShowPlayerMenuShop(%0,%1, \
//     Internal_ShowPlayerMenuShop(%0, #%1,

// #define SMENU:%0(%1) \
//     forward smenu_%0(%1); public smenu_%0(%1)

// #define Smenu:%0(%1) \
//     SMENU:%0(%1)

// #define MAX_LIST_ITEM_MENU 8

// enum E_PLAYER_MENU
// {
//     E_PLAYER_MENU_SHOP[32],
//     E_PLAYER_MENU_ITEM
// };
// new playerMenu[MAX_PLAYERS][E_PLAYER_MENU];
// enum E_ITEM_LISTs
// {
//     E_PLAYER_MENU_MODEL,
//     E_PLAYER_MENU_HARGA
// }
// new ShopMenuaMenu[MAX_PLAYERS][E_ITEM_LISTs][8];
// new MANA_LIST_ITEM[MAX_LIST_ITEM_MENU][64];


// hook OnPlayerConnect(playerid)
// {
//     menushop[playerid] = 0;
//     return 1;
// }


// stock Internal_ShowPlayerMenuShop(playerid, menuid[], caption[] = "Menu Shop")
// {
//     if (playerid < 0 || playerid >= MAX_PLAYERS)
//     {
//         return 0;
//     }

//     menushop[playerid] = 1;
//     // reset item yang kosong
//     forex(ai, 8)
//     {
//         PlayerTextDrawShow(playerid, INFOINVE2[playerid][ai]);
//     }
//     forex(aii, 10)
//     {
//         PlayerTextDrawShow(playerid, INDEXINVE2[playerid][aii]);
//     }

//     for (new aa = 0; aa < MAX_INVENTORY; aa++)
//     {
//         PlayerTextDrawShow(playerid, GARISBAWAHINVE2[playerid][aa]);
//         PlayerTextDrawSetString(playerid, BERATINVE2[playerid][aa], "");
//     }

//     playerMenu[playerid][E_PLAYER_MENU_ITEM] = 0;
//     playerMenu[playerid][E_PLAYER_MENU_SHOP][0] = EOS;
//     format(playerMenu[playerid][E_PLAYER_MENU_SHOP], 32, menuid);

//     SetTimerEx("ShowInven", 300, false, "d", playerid);

//     PlayerTextDrawSetString(playerid, INFOINVE2[playerid][6], caption);
//     PlayerTextDrawSetString(playerid, INFOINVE2[playerid][7], "Ground Market");
//     return 1;
// }

// CMD:menuea(playerid, params[])
// {
//     // if(menushop[playerid]) return ErrorMsg(playerid, "Menu Toko Sedang ditampilkan");
//     ShowPlayerMenuShop(playerid, Menua, "Test");
//     AddPlayerMenuItemShop(playerid,  2769, "Farhan", 500);
//     AddPlayerMenuItemShop(playerid,  2769, "Kebab", 500);
//     AddPlayerMenuItemShop(playerid,  19564, "Jus", 500);
//     AddPlayerMenuItemShop(playerid,  19564, "Jus", 500);
//     AddPlayerMenuItemShop(playerid,  19564, "Jus", 500);
//     AddPlayerMenuItemShop(playerid,  19564, "Jus", 500);
//     AddPlayerMenuItemShop(playerid,  19564, "Jus", 500);
//     return 1;
// }

// SMENU:Menua(playerid, listitem, nama[] ,model, harga)
// {
//     switch(listitem)
//     {
//         case 0:
//         {
//             if(GetMoney(playerid) < harga) return ErrorMsg(playerid, "Kamu tidak memiliki uang sebanyak itu");
//             if(IsInventoryFull(playerid, nama, 1)) return ErrorMsg(playerid, "Inventory mu penuh");
//             new id = Inventory_Add(playerid, nama, model);
//             if (id == -1) return ErrorMsg(playerid, "Kamu tidak memiliki slot yang tersisa.");
//             TakeMoney(playerid, harga);
//         }
//     }
//     return 1;
// }

// stock AddPlayerMenuItemShop(playerid,  model, text[], harga)
// {
//     if (playerid < 0 || playerid >= MAX_PLAYERS)
//     {
//         return 0;
//     }

//     if (playerMenu[playerid][E_PLAYER_MENU_ITEM] >= MAX_LIST_ITEM_MENU)
//     {
//         return 0;
//     }

//     if (!playerMenu[playerid][E_PLAYER_MENU_SHOP][0])
//     {
//         return 0;
//     }

//     new str[300], strnama[245];
//     format(str, sizeof str, "$%d", harga);
//     format(strnama, sizeof strnama, "%s",text);
//     PlayerTextDrawSetPreviewModel(playerid, MODELINVEINVE2[playerid][playerMenu[playerid][E_PLAYER_MENU_ITEM]], model);
//     PlayerTextDrawSetString(playerid, NAMEINVE2[playerid][playerMenu[playerid][E_PLAYER_MENU_ITEM]], strnama);
//     PlayerTextDrawSetString(playerid, JUMLHBRANGINV2[playerid][playerMenu[playerid][E_PLAYER_MENU_ITEM]], str);
//     PlayerTextDrawSetString(playerid, BERATINVE2[playerid][playerMenu[playerid][E_PLAYER_MENU_ITEM]]);

//     PlayerTextDrawShow(playerid, MODELINVEINVE2[playerid][playerMenu[playerid][E_PLAYER_MENU_ITEM]]);
//     PlayerTextDrawShow(playerid, NAMEINVE2[playerid][playerMenu[playerid][E_PLAYER_MENU_ITEM]]);
//     PlayerTextDrawShow(playerid, JUMLHBRANGINV2[playerid][playerMenu[playerid][E_PLAYER_MENU_ITEM]]);
//     PlayerTextDrawShow(playerid, BERATINVE2[playerid][playerMenu[playerid][E_PLAYER_MENU_ITEM]]);

//     PlayerTextDrawShow(playerid, INDEXINVE2[playerid][playerMenu[playerid][E_PLAYER_MENU_ITEM]+1]);

//     format(MANA_LIST_ITEM[playerMenu[playerid][E_PLAYER_MENU_ITEM]], 64, strnama);

//     ShopMenuaMenu[playerid][E_PLAYER_MENU_MODEL][playerMenu[playerid][E_PLAYER_MENU_ITEM]] = model;
//     ShopMenuaMenu[playerid][E_PLAYER_MENU_HARGA][playerMenu[playerid][E_PLAYER_MENU_ITEM]] = harga;


//     playerMenu[playerid][E_PLAYER_MENU_ITEM] ++;
//     return 1;
// }


CreateTextdrawInventoryKnn(playerid)
{
    INFOINVE2[playerid][0] = CreatePlayerTextDraw(playerid, 355.000, 175.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, INFOINVE2[playerid][0], 1.000, 178.000);
    PlayerTextDrawAlignment(playerid, INFOINVE2[playerid][0], 1);
    PlayerTextDrawColor(playerid, INFOINVE2[playerid][0], 100);
    PlayerTextDrawSetShadow(playerid, INFOINVE2[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, INFOINVE2[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, INFOINVE2[playerid][0], 255);
    PlayerTextDrawFont(playerid, INFOINVE2[playerid][0], 4);
    PlayerTextDrawSetProportional(playerid, INFOINVE2[playerid][0], 1);

    INFOINVE2[playerid][1] = CreatePlayerTextDraw(playerid, 355.000, 264.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, INFOINVE2[playerid][1], 1.000, 89.000);
    PlayerTextDrawAlignment(playerid, INFOINVE2[playerid][1], 1);
    PlayerTextDrawColor(playerid, INFOINVE2[playerid][1], 877223679);
    PlayerTextDrawSetShadow(playerid, INFOINVE2[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, INFOINVE2[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, INFOINVE2[playerid][1], 255);
    PlayerTextDrawFont(playerid, INFOINVE2[playerid][1], 4);
    PlayerTextDrawSetProportional(playerid, INFOINVE2[playerid][1], 1);
    PlayerTextDrawSetSelectable(playerid, INFOINVE2[playerid][1], 1);

    INFOINVE2[playerid][2] = CreatePlayerTextDraw(playerid, 387.000, 162.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, INFOINVE2[playerid][2], 139.000, 11.000);
    PlayerTextDrawAlignment(playerid, INFOINVE2[playerid][2], 1);
    PlayerTextDrawColor(playerid, INFOINVE2[playerid][2], 100);
    PlayerTextDrawSetShadow(playerid, INFOINVE2[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, INFOINVE2[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, INFOINVE2[playerid][2], 255);
    PlayerTextDrawFont(playerid, INFOINVE2[playerid][2], 4);
    PlayerTextDrawSetProportional(playerid, INFOINVE2[playerid][2], 1);

    INFOINVE2[playerid][3] = CreatePlayerTextDraw(playerid, 388.000, 163.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, INFOINVE2[playerid][3], 137.000, 9.000);
    PlayerTextDrawAlignment(playerid, INFOINVE2[playerid][3], 1);
    PlayerTextDrawColor(playerid, INFOINVE2[playerid][3], 877223679);
    PlayerTextDrawSetShadow(playerid, INFOINVE2[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, INFOINVE2[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, INFOINVE2[playerid][3], 255);
    PlayerTextDrawFont(playerid, INFOINVE2[playerid][3], 4);
    PlayerTextDrawSetProportional(playerid, INFOINVE2[playerid][3], 1);

    INFOINVE2[playerid][4] = CreatePlayerTextDraw(playerid, 368.000, 166.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, INFOINVE2[playerid][4], 16.000, 7.000);
    PlayerTextDrawAlignment(playerid, INFOINVE2[playerid][4], 1);
    PlayerTextDrawColor(playerid, INFOINVE2[playerid][4], -1);
    PlayerTextDrawSetShadow(playerid, INFOINVE2[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, INFOINVE2[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, INFOINVE2[playerid][4], 255);
    PlayerTextDrawFont(playerid, INFOINVE2[playerid][4], 4);
    PlayerTextDrawSetProportional(playerid, INFOINVE2[playerid][4], 1);

    INFOINVE2[playerid][5] = CreatePlayerTextDraw(playerid, 376.000, 169.000, "U");
    PlayerTextDrawLetterSize(playerid, INFOINVE2[playerid][5], 0.388, -1.200);
    PlayerTextDrawAlignment(playerid, INFOINVE2[playerid][5], 2);
    PlayerTextDrawColor(playerid, INFOINVE2[playerid][5], -1);
    PlayerTextDrawSetShadow(playerid, INFOINVE2[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, INFOINVE2[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, INFOINVE2[playerid][5], 150);
    PlayerTextDrawFont(playerid, INFOINVE2[playerid][5], 1);
    PlayerTextDrawSetProportional(playerid, INFOINVE2[playerid][5], 1);

    INFOINVE2[playerid][6] = CreatePlayerTextDraw(playerid, 387.000, 152.000, "Lival_Johnson");
    PlayerTextDrawLetterSize(playerid, INFOINVE2[playerid][6], 0.128, 0.898);
    PlayerTextDrawAlignment(playerid, INFOINVE2[playerid][6], 1);
    PlayerTextDrawColor(playerid, INFOINVE2[playerid][6], -1);
    PlayerTextDrawSetShadow(playerid, INFOINVE2[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, INFOINVE2[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, INFOINVE2[playerid][6], 150);
    PlayerTextDrawFont(playerid, INFOINVE2[playerid][6], 1);
    PlayerTextDrawSetProportional(playerid, INFOINVE2[playerid][6], 1);

    INFOINVE2[playerid][7] = CreatePlayerTextDraw(playerid, 526.000, 152.000, "50.0/85.0KG");
    PlayerTextDrawLetterSize(playerid, INFOINVE2[playerid][7], 0.128, 0.898);
    PlayerTextDrawAlignment(playerid, INFOINVE2[playerid][7], 3);
    PlayerTextDrawColor(playerid, INFOINVE2[playerid][7], -1);
    PlayerTextDrawSetShadow(playerid, INFOINVE2[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, INFOINVE2[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, INFOINVE2[playerid][7], 150);
    PlayerTextDrawFont(playerid, INFOINVE2[playerid][7], 1);
    PlayerTextDrawSetProportional(playerid, INFOINVE2[playerid][7], 1);

    INDEXINVE2[playerid][0] = CreatePlayerTextDraw(playerid, 360.000, 175.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, INDEXINVE2[playerid][0], 29.000, 41.000);
    PlayerTextDrawAlignment(playerid, INDEXINVE2[playerid][0], 1);
    PlayerTextDrawColor(playerid, INDEXINVE2[playerid][0], 100);
    PlayerTextDrawSetShadow(playerid, INDEXINVE2[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, INDEXINVE2[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, INDEXINVE2[playerid][0], 255);
    PlayerTextDrawFont(playerid, INDEXINVE2[playerid][0], 4);
    PlayerTextDrawSetProportional(playerid, INDEXINVE2[playerid][0], 1);
    PlayerTextDrawSetSelectable(playerid, INDEXINVE2[playerid][0], 1);

    INDEXINVE2[playerid][1] = CreatePlayerTextDraw(playerid, 395.000, 175.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, INDEXINVE2[playerid][1], 29.000, 41.000);
    PlayerTextDrawAlignment(playerid, INDEXINVE2[playerid][1], 1);
    PlayerTextDrawColor(playerid, INDEXINVE2[playerid][1], 100);
    PlayerTextDrawSetShadow(playerid, INDEXINVE2[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, INDEXINVE2[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, INDEXINVE2[playerid][1], 255);
    PlayerTextDrawFont(playerid, INDEXINVE2[playerid][1], 4);
    PlayerTextDrawSetProportional(playerid, INDEXINVE2[playerid][1], 1);
    PlayerTextDrawSetSelectable(playerid, INDEXINVE2[playerid][1], 1);

    INDEXINVE2[playerid][2] = CreatePlayerTextDraw(playerid, 430.000, 175.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, INDEXINVE2[playerid][2], 29.000, 41.000);
    PlayerTextDrawAlignment(playerid, INDEXINVE2[playerid][2], 1);
    PlayerTextDrawColor(playerid, INDEXINVE2[playerid][2], 100);
    PlayerTextDrawSetShadow(playerid, INDEXINVE2[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, INDEXINVE2[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, INDEXINVE2[playerid][2], 255);
    PlayerTextDrawFont(playerid, INDEXINVE2[playerid][2], 4);
    PlayerTextDrawSetProportional(playerid, INDEXINVE2[playerid][2], 1);
    PlayerTextDrawSetSelectable(playerid, INDEXINVE2[playerid][2], 1);

    INDEXINVE2[playerid][3] = CreatePlayerTextDraw(playerid, 464.000, 175.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, INDEXINVE2[playerid][3], 29.000, 41.000);
    PlayerTextDrawAlignment(playerid, INDEXINVE2[playerid][3], 1);
    PlayerTextDrawColor(playerid, INDEXINVE2[playerid][3], 100);
    PlayerTextDrawSetShadow(playerid, INDEXINVE2[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, INDEXINVE2[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, INDEXINVE2[playerid][3], 255);
    PlayerTextDrawFont(playerid, INDEXINVE2[playerid][3], 4);
    PlayerTextDrawSetProportional(playerid, INDEXINVE2[playerid][3], 1);
    PlayerTextDrawSetSelectable(playerid, INDEXINVE2[playerid][3], 1);

    INDEXINVE2[playerid][4] = CreatePlayerTextDraw(playerid, 497.000, 175.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, INDEXINVE2[playerid][4], 29.000, 41.000);
    PlayerTextDrawAlignment(playerid, INDEXINVE2[playerid][4], 1);
    PlayerTextDrawColor(playerid, INDEXINVE2[playerid][4], 100);
    PlayerTextDrawSetShadow(playerid, INDEXINVE2[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, INDEXINVE2[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, INDEXINVE2[playerid][4], 255);
    PlayerTextDrawFont(playerid, INDEXINVE2[playerid][4], 4);
    PlayerTextDrawSetProportional(playerid, INDEXINVE2[playerid][4], 1);
    PlayerTextDrawSetSelectable(playerid, INDEXINVE2[playerid][4], 1);

    INDEXINVE2[playerid][5] = CreatePlayerTextDraw(playerid, 360.000, 220.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, INDEXINVE2[playerid][5], 29.000, 41.000);
    PlayerTextDrawAlignment(playerid, INDEXINVE2[playerid][5], 1);
    PlayerTextDrawColor(playerid, INDEXINVE2[playerid][5], 100);
    PlayerTextDrawSetShadow(playerid, INDEXINVE2[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, INDEXINVE2[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, INDEXINVE2[playerid][5], 255);
    PlayerTextDrawFont(playerid, INDEXINVE2[playerid][5], 4);
    PlayerTextDrawSetProportional(playerid, INDEXINVE2[playerid][5], 1);
    PlayerTextDrawSetSelectable(playerid, INDEXINVE2[playerid][5], 1);

    INDEXINVE2[playerid][6] = CreatePlayerTextDraw(playerid, 395.000, 220.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, INDEXINVE2[playerid][6], 29.000, 41.000);
    PlayerTextDrawAlignment(playerid, INDEXINVE2[playerid][6], 1);
    PlayerTextDrawColor(playerid, INDEXINVE2[playerid][6], 100);
    PlayerTextDrawSetShadow(playerid, INDEXINVE2[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, INDEXINVE2[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, INDEXINVE2[playerid][6], 255);
    PlayerTextDrawFont(playerid, INDEXINVE2[playerid][6], 4);
    PlayerTextDrawSetProportional(playerid, INDEXINVE2[playerid][6], 1);
    PlayerTextDrawSetSelectable(playerid, INDEXINVE2[playerid][6], 1);

    INDEXINVE2[playerid][7] = CreatePlayerTextDraw(playerid, 430.000, 220.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, INDEXINVE2[playerid][7], 29.000, 41.000);
    PlayerTextDrawAlignment(playerid, INDEXINVE2[playerid][7], 1);
    PlayerTextDrawColor(playerid, INDEXINVE2[playerid][7], 100);
    PlayerTextDrawSetShadow(playerid, INDEXINVE2[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, INDEXINVE2[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, INDEXINVE2[playerid][7], 255);
    PlayerTextDrawFont(playerid, INDEXINVE2[playerid][7], 4);
    PlayerTextDrawSetProportional(playerid, INDEXINVE2[playerid][7], 1);
    PlayerTextDrawSetSelectable(playerid, INDEXINVE2[playerid][7], 1);

    INDEXINVE2[playerid][8] = CreatePlayerTextDraw(playerid, 464.000, 220.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, INDEXINVE2[playerid][8], 29.000, 41.000);
    PlayerTextDrawAlignment(playerid, INDEXINVE2[playerid][8], 1);
    PlayerTextDrawColor(playerid, INDEXINVE2[playerid][8], 100);
    PlayerTextDrawSetShadow(playerid, INDEXINVE2[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, INDEXINVE2[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, INDEXINVE2[playerid][8], 255);
    PlayerTextDrawFont(playerid, INDEXINVE2[playerid][8], 4);
    PlayerTextDrawSetProportional(playerid, INDEXINVE2[playerid][8], 1);
    PlayerTextDrawSetSelectable(playerid, INDEXINVE2[playerid][8], 1);

    INDEXINVE2[playerid][9] = CreatePlayerTextDraw(playerid, 497.000, 220.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, INDEXINVE2[playerid][9], 29.000, 41.000);
    PlayerTextDrawAlignment(playerid, INDEXINVE2[playerid][9], 1);
    PlayerTextDrawColor(playerid, INDEXINVE2[playerid][9], 100);
    PlayerTextDrawSetShadow(playerid, INDEXINVE2[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, INDEXINVE2[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, INDEXINVE2[playerid][9], 255);
    PlayerTextDrawFont(playerid, INDEXINVE2[playerid][9], 4);
    PlayerTextDrawSetProportional(playerid, INDEXINVE2[playerid][9], 1);
    PlayerTextDrawSetSelectable(playerid, INDEXINVE2[playerid][9], 1);

    GARISBAWAHINVE2[playerid][0] = CreatePlayerTextDraw(playerid, 360.000, 215.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, GARISBAWAHINVE2[playerid][0], 29.000, 2.000);
    PlayerTextDrawAlignment(playerid, GARISBAWAHINVE2[playerid][0], 1);
    PlayerTextDrawColor(playerid, GARISBAWAHINVE2[playerid][0], 877223679);
    PlayerTextDrawSetShadow(playerid, GARISBAWAHINVE2[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, GARISBAWAHINVE2[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, GARISBAWAHINVE2[playerid][0], 255);
    PlayerTextDrawFont(playerid, GARISBAWAHINVE2[playerid][0], 4);
    PlayerTextDrawSetProportional(playerid, GARISBAWAHINVE2[playerid][0], 1);

    GARISBAWAHINVE2[playerid][1] = CreatePlayerTextDraw(playerid, 395.000, 215.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, GARISBAWAHINVE2[playerid][1], 29.000, 2.000);
    PlayerTextDrawAlignment(playerid, GARISBAWAHINVE2[playerid][1], 1);
    PlayerTextDrawColor(playerid, GARISBAWAHINVE2[playerid][1], 877223679);
    PlayerTextDrawSetShadow(playerid, GARISBAWAHINVE2[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, GARISBAWAHINVE2[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, GARISBAWAHINVE2[playerid][1], 255);
    PlayerTextDrawFont(playerid, GARISBAWAHINVE2[playerid][1], 4);
    PlayerTextDrawSetProportional(playerid, GARISBAWAHINVE2[playerid][1], 1);

    GARISBAWAHINVE2[playerid][2] = CreatePlayerTextDraw(playerid, 430.000, 215.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, GARISBAWAHINVE2[playerid][2], 29.000, 2.000);
    PlayerTextDrawAlignment(playerid, GARISBAWAHINVE2[playerid][2], 1);
    PlayerTextDrawColor(playerid, GARISBAWAHINVE2[playerid][2], 877223679);
    PlayerTextDrawSetShadow(playerid, GARISBAWAHINVE2[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, GARISBAWAHINVE2[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, GARISBAWAHINVE2[playerid][2], 255);
    PlayerTextDrawFont(playerid, GARISBAWAHINVE2[playerid][2], 4);
    PlayerTextDrawSetProportional(playerid, GARISBAWAHINVE2[playerid][2], 1);

    GARISBAWAHINVE2[playerid][3] = CreatePlayerTextDraw(playerid, 464.000, 215.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, GARISBAWAHINVE2[playerid][3], 29.000, 2.000);
    PlayerTextDrawAlignment(playerid, GARISBAWAHINVE2[playerid][3], 1);
    PlayerTextDrawColor(playerid, GARISBAWAHINVE2[playerid][3], 877223679);
    PlayerTextDrawSetShadow(playerid, GARISBAWAHINVE2[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, GARISBAWAHINVE2[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, GARISBAWAHINVE2[playerid][3], 255);
    PlayerTextDrawFont(playerid, GARISBAWAHINVE2[playerid][3], 4);
    PlayerTextDrawSetProportional(playerid, GARISBAWAHINVE2[playerid][3], 1);

    GARISBAWAHINVE2[playerid][4] = CreatePlayerTextDraw(playerid, 497.000, 215.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, GARISBAWAHINVE2[playerid][4], 29.000, 2.000);
    PlayerTextDrawAlignment(playerid, GARISBAWAHINVE2[playerid][4], 1);
    PlayerTextDrawColor(playerid, GARISBAWAHINVE2[playerid][4], 877223679);
    PlayerTextDrawSetShadow(playerid, GARISBAWAHINVE2[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, GARISBAWAHINVE2[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, GARISBAWAHINVE2[playerid][4], 255);
    PlayerTextDrawFont(playerid, GARISBAWAHINVE2[playerid][4], 4);
    PlayerTextDrawSetProportional(playerid, GARISBAWAHINVE2[playerid][4], 1);

    GARISBAWAHINVE2[playerid][5] = CreatePlayerTextDraw(playerid, 360.000, 260.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, GARISBAWAHINVE2[playerid][5], 29.000, 2.000);
    PlayerTextDrawAlignment(playerid, GARISBAWAHINVE2[playerid][5], 1);
    PlayerTextDrawColor(playerid, GARISBAWAHINVE2[playerid][5], 877223679);
    PlayerTextDrawSetShadow(playerid, GARISBAWAHINVE2[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, GARISBAWAHINVE2[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, GARISBAWAHINVE2[playerid][5], 255);
    PlayerTextDrawFont(playerid, GARISBAWAHINVE2[playerid][5], 4);
    PlayerTextDrawSetProportional(playerid, GARISBAWAHINVE2[playerid][5], 1);

    GARISBAWAHINVE2[playerid][6] = CreatePlayerTextDraw(playerid, 395.000, 260.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, GARISBAWAHINVE2[playerid][6], 29.000, 2.000);
    PlayerTextDrawAlignment(playerid, GARISBAWAHINVE2[playerid][6], 1);
    PlayerTextDrawColor(playerid, GARISBAWAHINVE2[playerid][6], 877223679);
    PlayerTextDrawSetShadow(playerid, GARISBAWAHINVE2[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, GARISBAWAHINVE2[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, GARISBAWAHINVE2[playerid][6], 255);
    PlayerTextDrawFont(playerid, GARISBAWAHINVE2[playerid][6], 4);
    PlayerTextDrawSetProportional(playerid, GARISBAWAHINVE2[playerid][6], 1);

    GARISBAWAHINVE2[playerid][7] = CreatePlayerTextDraw(playerid, 430.000, 260.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, GARISBAWAHINVE2[playerid][7], 29.000, 2.000);
    PlayerTextDrawAlignment(playerid, GARISBAWAHINVE2[playerid][7], 1);
    PlayerTextDrawColor(playerid, GARISBAWAHINVE2[playerid][7], 877223679);
    PlayerTextDrawSetShadow(playerid, GARISBAWAHINVE2[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, GARISBAWAHINVE2[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, GARISBAWAHINVE2[playerid][7], 255);
    PlayerTextDrawFont(playerid, GARISBAWAHINVE2[playerid][7], 4);
    PlayerTextDrawSetProportional(playerid, GARISBAWAHINVE2[playerid][7], 1);

    GARISBAWAHINVE2[playerid][8] = CreatePlayerTextDraw(playerid, 464.000, 260.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, GARISBAWAHINVE2[playerid][8], 29.000, 2.000);
    PlayerTextDrawAlignment(playerid, GARISBAWAHINVE2[playerid][8], 1);
    PlayerTextDrawColor(playerid, GARISBAWAHINVE2[playerid][8], 877223679);
    PlayerTextDrawSetShadow(playerid, GARISBAWAHINVE2[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, GARISBAWAHINVE2[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, GARISBAWAHINVE2[playerid][8], 255);
    PlayerTextDrawFont(playerid, GARISBAWAHINVE2[playerid][8], 4);
    PlayerTextDrawSetProportional(playerid, GARISBAWAHINVE2[playerid][8], 1);

    GARISBAWAHINVE2[playerid][9] = CreatePlayerTextDraw(playerid, 497.000, 260.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, GARISBAWAHINVE2[playerid][9], 29.000, 2.000);
    PlayerTextDrawAlignment(playerid, GARISBAWAHINVE2[playerid][9], 1);
    PlayerTextDrawColor(playerid, GARISBAWAHINVE2[playerid][9], 877223679);
    PlayerTextDrawSetShadow(playerid, GARISBAWAHINVE2[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, GARISBAWAHINVE2[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, GARISBAWAHINVE2[playerid][9], 255);
    PlayerTextDrawFont(playerid, GARISBAWAHINVE2[playerid][9], 4);
    PlayerTextDrawSetProportional(playerid, GARISBAWAHINVE2[playerid][9], 1);

    MODELINVEINVE2[playerid][0] = CreatePlayerTextDraw(playerid, 357.000, 178.000, "_");
    PlayerTextDrawTextSize(playerid, MODELINVEINVE2[playerid][0], 35.000, 36.000);
    PlayerTextDrawAlignment(playerid, MODELINVEINVE2[playerid][0], 1);
    PlayerTextDrawColor(playerid, MODELINVEINVE2[playerid][0], -1);
    PlayerTextDrawSetShadow(playerid, MODELINVEINVE2[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, MODELINVEINVE2[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, MODELINVEINVE2[playerid][0], 0);
    PlayerTextDrawFont(playerid, MODELINVEINVE2[playerid][0], 5);
    PlayerTextDrawSetProportional(playerid, MODELINVEINVE2[playerid][0], 0);
    PlayerTextDrawSetPreviewModel(playerid, MODELINVEINVE2[playerid][0], 1212);
    PlayerTextDrawSetPreviewRot(playerid, MODELINVEINVE2[playerid][0], 0.000, 0.000, 0.000, 1.000);
    PlayerTextDrawSetPreviewVehCol(playerid, MODELINVEINVE2[playerid][0], 0, 0);
    PlayerTextDrawSetSelectable(playerid, MODELINVEINVE2[playerid][0], 1);

    MODELINVEINVE2[playerid][1] = CreatePlayerTextDraw(playerid, 392.000, 178.000, "_");
    PlayerTextDrawTextSize(playerid, MODELINVEINVE2[playerid][1], 35.000, 36.000);
    PlayerTextDrawAlignment(playerid, MODELINVEINVE2[playerid][1], 1);
    PlayerTextDrawColor(playerid, MODELINVEINVE2[playerid][1], -1);
    PlayerTextDrawSetShadow(playerid, MODELINVEINVE2[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, MODELINVEINVE2[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, MODELINVEINVE2[playerid][1], 0);
    PlayerTextDrawFont(playerid, MODELINVEINVE2[playerid][1], 5);
    PlayerTextDrawSetProportional(playerid, MODELINVEINVE2[playerid][1], 0);
    PlayerTextDrawSetPreviewModel(playerid, MODELINVEINVE2[playerid][1], 1212);
    PlayerTextDrawSetPreviewRot(playerid, MODELINVEINVE2[playerid][1], 0.000, 0.000, 0.000, 1.000);
    PlayerTextDrawSetPreviewVehCol(playerid, MODELINVEINVE2[playerid][1], 0, 0);
    PlayerTextDrawSetSelectable(playerid, MODELINVEINVE2[playerid][1], 1);

    MODELINVEINVE2[playerid][2] = CreatePlayerTextDraw(playerid, 427.000, 178.000, "_");
    PlayerTextDrawTextSize(playerid, MODELINVEINVE2[playerid][2], 35.000, 36.000);
    PlayerTextDrawAlignment(playerid, MODELINVEINVE2[playerid][2], 1);
    PlayerTextDrawColor(playerid, MODELINVEINVE2[playerid][2], -1);
    PlayerTextDrawSetShadow(playerid, MODELINVEINVE2[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, MODELINVEINVE2[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, MODELINVEINVE2[playerid][2], 0);
    PlayerTextDrawFont(playerid, MODELINVEINVE2[playerid][2], 5);
    PlayerTextDrawSetProportional(playerid, MODELINVEINVE2[playerid][2], 0);
    PlayerTextDrawSetPreviewModel(playerid, MODELINVEINVE2[playerid][2], 1212);
    PlayerTextDrawSetPreviewRot(playerid, MODELINVEINVE2[playerid][2], 0.000, 0.000, 0.000, 1.000);
    PlayerTextDrawSetPreviewVehCol(playerid, MODELINVEINVE2[playerid][2], 0, 0);
    PlayerTextDrawSetSelectable(playerid, MODELINVEINVE2[playerid][2], 1);

    MODELINVEINVE2[playerid][3] = CreatePlayerTextDraw(playerid, 461.000, 178.000, "_");
    PlayerTextDrawTextSize(playerid, MODELINVEINVE2[playerid][3], 35.000, 36.000);
    PlayerTextDrawAlignment(playerid, MODELINVEINVE2[playerid][3], 1);
    PlayerTextDrawColor(playerid, MODELINVEINVE2[playerid][3], -1);
    PlayerTextDrawSetShadow(playerid, MODELINVEINVE2[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, MODELINVEINVE2[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, MODELINVEINVE2[playerid][3], 0);
    PlayerTextDrawFont(playerid, MODELINVEINVE2[playerid][3], 5);
    PlayerTextDrawSetProportional(playerid, MODELINVEINVE2[playerid][3], 0);
    PlayerTextDrawSetPreviewModel(playerid, MODELINVEINVE2[playerid][3], 1212);
    PlayerTextDrawSetPreviewRot(playerid, MODELINVEINVE2[playerid][3], 0.000, 0.000, 0.000, 1.000);
    PlayerTextDrawSetPreviewVehCol(playerid, MODELINVEINVE2[playerid][3], 0, 0);
    PlayerTextDrawSetSelectable(playerid, MODELINVEINVE2[playerid][3], 1);

    MODELINVEINVE2[playerid][4] = CreatePlayerTextDraw(playerid, 494.000, 178.000, "_");
    PlayerTextDrawTextSize(playerid, MODELINVEINVE2[playerid][4], 35.000, 36.000);
    PlayerTextDrawAlignment(playerid, MODELINVEINVE2[playerid][4], 1);
    PlayerTextDrawColor(playerid, MODELINVEINVE2[playerid][4], -1);
    PlayerTextDrawSetShadow(playerid, MODELINVEINVE2[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, MODELINVEINVE2[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, MODELINVEINVE2[playerid][4], 0);
    PlayerTextDrawFont(playerid, MODELINVEINVE2[playerid][4], 5);
    PlayerTextDrawSetProportional(playerid, MODELINVEINVE2[playerid][4], 0);
    PlayerTextDrawSetPreviewModel(playerid, MODELINVEINVE2[playerid][4], 1212);
    PlayerTextDrawSetPreviewRot(playerid, MODELINVEINVE2[playerid][4], 0.000, 0.000, 0.000, 1.000);
    PlayerTextDrawSetPreviewVehCol(playerid, MODELINVEINVE2[playerid][4], 0, 0);
    PlayerTextDrawSetSelectable(playerid, MODELINVEINVE2[playerid][4], 1);

    MODELINVEINVE2[playerid][5] = CreatePlayerTextDraw(playerid, 357.000, 221.000, "_");
    PlayerTextDrawTextSize(playerid, MODELINVEINVE2[playerid][5], 35.000, 36.000);
    PlayerTextDrawAlignment(playerid, MODELINVEINVE2[playerid][5], 1);
    PlayerTextDrawColor(playerid, MODELINVEINVE2[playerid][5], -1);
    PlayerTextDrawSetShadow(playerid, MODELINVEINVE2[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, MODELINVEINVE2[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, MODELINVEINVE2[playerid][5], 0);
    PlayerTextDrawFont(playerid, MODELINVEINVE2[playerid][5], 5);
    PlayerTextDrawSetProportional(playerid, MODELINVEINVE2[playerid][5], 0);
    PlayerTextDrawSetPreviewModel(playerid, MODELINVEINVE2[playerid][5], 1212);
    PlayerTextDrawSetPreviewRot(playerid, MODELINVEINVE2[playerid][5], 0.000, 0.000, 0.000, 1.000);
    PlayerTextDrawSetPreviewVehCol(playerid, MODELINVEINVE2[playerid][5], 0, 0);
    PlayerTextDrawSetSelectable(playerid, MODELINVEINVE2[playerid][5], 1);

    MODELINVEINVE2[playerid][6] = CreatePlayerTextDraw(playerid, 392.000, 221.000, "_");
    PlayerTextDrawTextSize(playerid, MODELINVEINVE2[playerid][6], 35.000, 36.000);
    PlayerTextDrawAlignment(playerid, MODELINVEINVE2[playerid][6], 1);
    PlayerTextDrawColor(playerid, MODELINVEINVE2[playerid][6], -1);
    PlayerTextDrawSetShadow(playerid, MODELINVEINVE2[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, MODELINVEINVE2[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, MODELINVEINVE2[playerid][6], 0);
    PlayerTextDrawFont(playerid, MODELINVEINVE2[playerid][6], 5);
    PlayerTextDrawSetProportional(playerid, MODELINVEINVE2[playerid][6], 0);
    PlayerTextDrawSetPreviewModel(playerid, MODELINVEINVE2[playerid][6], 1212);
    PlayerTextDrawSetPreviewRot(playerid, MODELINVEINVE2[playerid][6], 0.000, 0.000, 0.000, 1.000);
    PlayerTextDrawSetPreviewVehCol(playerid, MODELINVEINVE2[playerid][6], 0, 0);
    PlayerTextDrawSetSelectable(playerid, MODELINVEINVE2[playerid][6], 1);

    MODELINVEINVE2[playerid][7] = CreatePlayerTextDraw(playerid, 427.000, 221.000, "_");
    PlayerTextDrawTextSize(playerid, MODELINVEINVE2[playerid][7], 35.000, 36.000);
    PlayerTextDrawAlignment(playerid, MODELINVEINVE2[playerid][7], 1);
    PlayerTextDrawColor(playerid, MODELINVEINVE2[playerid][7], -1);
    PlayerTextDrawSetShadow(playerid, MODELINVEINVE2[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, MODELINVEINVE2[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, MODELINVEINVE2[playerid][7], 0);
    PlayerTextDrawFont(playerid, MODELINVEINVE2[playerid][7], 5);
    PlayerTextDrawSetProportional(playerid, MODELINVEINVE2[playerid][7], 0);
    PlayerTextDrawSetPreviewModel(playerid, MODELINVEINVE2[playerid][7], 1212);
    PlayerTextDrawSetPreviewRot(playerid, MODELINVEINVE2[playerid][7], 0.000, 0.000, 0.000, 1.000);
    PlayerTextDrawSetPreviewVehCol(playerid, MODELINVEINVE2[playerid][7], 0, 0);
    PlayerTextDrawSetSelectable(playerid, MODELINVEINVE2[playerid][7], 1);

    MODELINVEINVE2[playerid][8] = CreatePlayerTextDraw(playerid, 461.000, 221.000, "_");
    PlayerTextDrawTextSize(playerid, MODELINVEINVE2[playerid][8], 35.000, 36.000);
    PlayerTextDrawAlignment(playerid, MODELINVEINVE2[playerid][8], 1);
    PlayerTextDrawColor(playerid, MODELINVEINVE2[playerid][8], -1);
    PlayerTextDrawSetShadow(playerid, MODELINVEINVE2[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, MODELINVEINVE2[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, MODELINVEINVE2[playerid][8], 0);
    PlayerTextDrawFont(playerid, MODELINVEINVE2[playerid][8], 5);
    PlayerTextDrawSetProportional(playerid, MODELINVEINVE2[playerid][8], 0);
    PlayerTextDrawSetPreviewModel(playerid, MODELINVEINVE2[playerid][8], 1212);
    PlayerTextDrawSetPreviewRot(playerid, MODELINVEINVE2[playerid][8], 0.000, 0.000, 0.000, 1.000);
    PlayerTextDrawSetPreviewVehCol(playerid, MODELINVEINVE2[playerid][8], 0, 0);
    PlayerTextDrawSetSelectable(playerid, MODELINVEINVE2[playerid][8], 1);

    MODELINVEINVE2[playerid][9] = CreatePlayerTextDraw(playerid, 494.000, 221.000, "_");
    PlayerTextDrawTextSize(playerid, MODELINVEINVE2[playerid][9], 35.000, 36.000);
    PlayerTextDrawAlignment(playerid, MODELINVEINVE2[playerid][9], 1);
    PlayerTextDrawColor(playerid, MODELINVEINVE2[playerid][9], -1);
    PlayerTextDrawSetShadow(playerid, MODELINVEINVE2[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, MODELINVEINVE2[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, MODELINVEINVE2[playerid][9], 0);
    PlayerTextDrawFont(playerid, MODELINVEINVE2[playerid][9], 5);
    PlayerTextDrawSetProportional(playerid, MODELINVEINVE2[playerid][9], 0);
    PlayerTextDrawSetPreviewModel(playerid, MODELINVEINVE2[playerid][9], 1212);
    PlayerTextDrawSetPreviewRot(playerid, MODELINVEINVE2[playerid][9], 0.000, 0.000, 0.000, 1.000);
    PlayerTextDrawSetPreviewVehCol(playerid, MODELINVEINVE2[playerid][9], 0, 0);
    PlayerTextDrawSetSelectable(playerid, MODELINVEINVE2[playerid][9], 1);

    NAMEINVE2[playerid][0] = CreatePlayerTextDraw(playerid, 361.000, 176.000, "Money");
    PlayerTextDrawLetterSize(playerid, NAMEINVE2[playerid][0], 0.108, 0.597);
    PlayerTextDrawAlignment(playerid, NAMEINVE2[playerid][0], 1);
    PlayerTextDrawColor(playerid, NAMEINVE2[playerid][0], -1);
    PlayerTextDrawSetShadow(playerid, NAMEINVE2[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, NAMEINVE2[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, NAMEINVE2[playerid][0], 150);
    PlayerTextDrawFont(playerid, NAMEINVE2[playerid][0], 1);
    PlayerTextDrawSetProportional(playerid, NAMEINVE2[playerid][0], 1);

    NAMEINVE2[playerid][1] = CreatePlayerTextDraw(playerid, 396.000, 176.000, "Money");
    PlayerTextDrawLetterSize(playerid, NAMEINVE2[playerid][1], 0.108, 0.597);
    PlayerTextDrawAlignment(playerid, NAMEINVE2[playerid][1], 1);
    PlayerTextDrawColor(playerid, NAMEINVE2[playerid][1], -1);
    PlayerTextDrawSetShadow(playerid, NAMEINVE2[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, NAMEINVE2[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, NAMEINVE2[playerid][1], 150);
    PlayerTextDrawFont(playerid, NAMEINVE2[playerid][1], 1);
    PlayerTextDrawSetProportional(playerid, NAMEINVE2[playerid][1], 1);

    NAMEINVE2[playerid][2] = CreatePlayerTextDraw(playerid, 431.000, 176.000, "Money");
    PlayerTextDrawLetterSize(playerid, NAMEINVE2[playerid][2], 0.108, 0.597);
    PlayerTextDrawAlignment(playerid, NAMEINVE2[playerid][2], 1);
    PlayerTextDrawColor(playerid, NAMEINVE2[playerid][2], -1);
    PlayerTextDrawSetShadow(playerid, NAMEINVE2[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, NAMEINVE2[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, NAMEINVE2[playerid][2], 150);
    PlayerTextDrawFont(playerid, NAMEINVE2[playerid][2], 1);
    PlayerTextDrawSetProportional(playerid, NAMEINVE2[playerid][2], 1);

    NAMEINVE2[playerid][3] = CreatePlayerTextDraw(playerid, 465.000, 176.000, "Money");
    PlayerTextDrawLetterSize(playerid, NAMEINVE2[playerid][3], 0.108, 0.597);
    PlayerTextDrawAlignment(playerid, NAMEINVE2[playerid][3], 1);
    PlayerTextDrawColor(playerid, NAMEINVE2[playerid][3], -1);
    PlayerTextDrawSetShadow(playerid, NAMEINVE2[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, NAMEINVE2[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, NAMEINVE2[playerid][3], 150);
    PlayerTextDrawFont(playerid, NAMEINVE2[playerid][3], 1);
    PlayerTextDrawSetProportional(playerid, NAMEINVE2[playerid][3], 1);

    NAMEINVE2[playerid][4] = CreatePlayerTextDraw(playerid, 498.000, 176.000, "Money");
    PlayerTextDrawLetterSize(playerid, NAMEINVE2[playerid][4], 0.108, 0.597);
    PlayerTextDrawAlignment(playerid, NAMEINVE2[playerid][4], 1);
    PlayerTextDrawColor(playerid, NAMEINVE2[playerid][4], -1);
    PlayerTextDrawSetShadow(playerid, NAMEINVE2[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, NAMEINVE2[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, NAMEINVE2[playerid][4], 150);
    PlayerTextDrawFont(playerid, NAMEINVE2[playerid][4], 1);
    PlayerTextDrawSetProportional(playerid, NAMEINVE2[playerid][4], 1);

    NAMEINVE2[playerid][5] = CreatePlayerTextDraw(playerid, 361.000, 221.000, "Money");
    PlayerTextDrawLetterSize(playerid, NAMEINVE2[playerid][5], 0.108, 0.597);
    PlayerTextDrawAlignment(playerid, NAMEINVE2[playerid][5], 1);
    PlayerTextDrawColor(playerid, NAMEINVE2[playerid][5], -1);
    PlayerTextDrawSetShadow(playerid, NAMEINVE2[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, NAMEINVE2[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, NAMEINVE2[playerid][5], 150);
    PlayerTextDrawFont(playerid, NAMEINVE2[playerid][5], 1);
    PlayerTextDrawSetProportional(playerid, NAMEINVE2[playerid][5], 1);

    NAMEINVE2[playerid][6] = CreatePlayerTextDraw(playerid, 396.000, 221.000, "Money");
    PlayerTextDrawLetterSize(playerid, NAMEINVE2[playerid][6], 0.108, 0.597);
    PlayerTextDrawAlignment(playerid, NAMEINVE2[playerid][6], 1);
    PlayerTextDrawColor(playerid, NAMEINVE2[playerid][6], -1);
    PlayerTextDrawSetShadow(playerid, NAMEINVE2[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, NAMEINVE2[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, NAMEINVE2[playerid][6], 150);
    PlayerTextDrawFont(playerid, NAMEINVE2[playerid][6], 1);
    PlayerTextDrawSetProportional(playerid, NAMEINVE2[playerid][6], 1);

    NAMEINVE2[playerid][7] = CreatePlayerTextDraw(playerid, 431.000, 221.000, "Money");
    PlayerTextDrawLetterSize(playerid, NAMEINVE2[playerid][7], 0.108, 0.597);
    PlayerTextDrawAlignment(playerid, NAMEINVE2[playerid][7], 1);
    PlayerTextDrawColor(playerid, NAMEINVE2[playerid][7], -1);
    PlayerTextDrawSetShadow(playerid, NAMEINVE2[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, NAMEINVE2[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, NAMEINVE2[playerid][7], 150);
    PlayerTextDrawFont(playerid, NAMEINVE2[playerid][7], 1);
    PlayerTextDrawSetProportional(playerid, NAMEINVE2[playerid][7], 1);

    NAMEINVE2[playerid][8] = CreatePlayerTextDraw(playerid, 465.000, 221.000, "Money");
    PlayerTextDrawLetterSize(playerid, NAMEINVE2[playerid][8], 0.108, 0.597);
    PlayerTextDrawAlignment(playerid, NAMEINVE2[playerid][8], 1);
    PlayerTextDrawColor(playerid, NAMEINVE2[playerid][8], -1);
    PlayerTextDrawSetShadow(playerid, NAMEINVE2[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, NAMEINVE2[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, NAMEINVE2[playerid][8], 150);
    PlayerTextDrawFont(playerid, NAMEINVE2[playerid][8], 1);
    PlayerTextDrawSetProportional(playerid, NAMEINVE2[playerid][8], 1);

    NAMEINVE2[playerid][9] = CreatePlayerTextDraw(playerid, 498.000, 221.000, "Money");
    PlayerTextDrawLetterSize(playerid, NAMEINVE2[playerid][9], 0.108, 0.597);
    PlayerTextDrawAlignment(playerid, NAMEINVE2[playerid][9], 1);
    PlayerTextDrawColor(playerid, NAMEINVE2[playerid][9], -1);
    PlayerTextDrawSetShadow(playerid, NAMEINVE2[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, NAMEINVE2[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, NAMEINVE2[playerid][9], 150);
    PlayerTextDrawFont(playerid, NAMEINVE2[playerid][9], 1);
    PlayerTextDrawSetProportional(playerid, NAMEINVE2[playerid][9], 1);

    JUMLHBRANGINV2[playerid][0] = CreatePlayerTextDraw(playerid, 361.000, 209.000, "100x");
    PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV2[playerid][0], 0.079, 0.499);
    PlayerTextDrawAlignment(playerid, JUMLHBRANGINV2[playerid][0], 1);
    PlayerTextDrawColor(playerid, JUMLHBRANGINV2[playerid][0], -1);
    PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV2[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV2[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV2[playerid][0], 150);
    PlayerTextDrawFont(playerid, JUMLHBRANGINV2[playerid][0], 1);
    PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV2[playerid][0], 1);

    JUMLHBRANGINV2[playerid][1] = CreatePlayerTextDraw(playerid, 396.000, 209.000, "100x");
    PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV2[playerid][1], 0.079, 0.499);
    PlayerTextDrawAlignment(playerid, JUMLHBRANGINV2[playerid][1], 1);
    PlayerTextDrawColor(playerid, JUMLHBRANGINV2[playerid][1], -1);
    PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV2[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV2[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV2[playerid][1], 150);
    PlayerTextDrawFont(playerid, JUMLHBRANGINV2[playerid][1], 1);
    PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV2[playerid][1], 1);

    JUMLHBRANGINV2[playerid][2] = CreatePlayerTextDraw(playerid, 431.000, 209.000, "100x");
    PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV2[playerid][2], 0.079, 0.499);
    PlayerTextDrawAlignment(playerid, JUMLHBRANGINV2[playerid][2], 1);
    PlayerTextDrawColor(playerid, JUMLHBRANGINV2[playerid][2], -1);
    PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV2[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV2[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV2[playerid][2], 150);
    PlayerTextDrawFont(playerid, JUMLHBRANGINV2[playerid][2], 1);
    PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV2[playerid][2], 1);

    JUMLHBRANGINV2[playerid][3] = CreatePlayerTextDraw(playerid, 465.000, 209.000, "100x");
    PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV2[playerid][3], 0.079, 0.499);
    PlayerTextDrawAlignment(playerid, JUMLHBRANGINV2[playerid][3], 1);
    PlayerTextDrawColor(playerid, JUMLHBRANGINV2[playerid][3], -1);
    PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV2[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV2[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV2[playerid][3], 150);
    PlayerTextDrawFont(playerid, JUMLHBRANGINV2[playerid][3], 1);
    PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV2[playerid][3], 1);

    JUMLHBRANGINV2[playerid][4] = CreatePlayerTextDraw(playerid, 498.000, 209.000, "100x");
    PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV2[playerid][4], 0.079, 0.499);
    PlayerTextDrawAlignment(playerid, JUMLHBRANGINV2[playerid][4], 1);
    PlayerTextDrawColor(playerid, JUMLHBRANGINV2[playerid][4], -1);
    PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV2[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV2[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV2[playerid][4], 150);
    PlayerTextDrawFont(playerid, JUMLHBRANGINV2[playerid][4], 1);
    PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV2[playerid][4], 1);

    JUMLHBRANGINV2[playerid][5] = CreatePlayerTextDraw(playerid, 361.000, 253.000, "100x");
    PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV2[playerid][5], 0.079, 0.499);
    PlayerTextDrawAlignment(playerid, JUMLHBRANGINV2[playerid][5], 1);
    PlayerTextDrawColor(playerid, JUMLHBRANGINV2[playerid][5], -1);
    PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV2[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV2[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV2[playerid][5], 150);
    PlayerTextDrawFont(playerid, JUMLHBRANGINV2[playerid][5], 1);
    PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV2[playerid][5], 1);

    JUMLHBRANGINV2[playerid][6] = CreatePlayerTextDraw(playerid, 396.000, 253.000, "100x");
    PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV2[playerid][6], 0.079, 0.499);
    PlayerTextDrawAlignment(playerid, JUMLHBRANGINV2[playerid][6], 1);
    PlayerTextDrawColor(playerid, JUMLHBRANGINV2[playerid][6], -1);
    PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV2[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV2[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV2[playerid][6], 150);
    PlayerTextDrawFont(playerid, JUMLHBRANGINV2[playerid][6], 1);
    PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV2[playerid][6], 1);

    JUMLHBRANGINV2[playerid][7] = CreatePlayerTextDraw(playerid, 431.000, 253.000, "100x");
    PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV2[playerid][7], 0.079, 0.499);
    PlayerTextDrawAlignment(playerid, JUMLHBRANGINV2[playerid][7], 1);
    PlayerTextDrawColor(playerid, JUMLHBRANGINV2[playerid][7], -1);
    PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV2[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV2[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV2[playerid][7], 150);
    PlayerTextDrawFont(playerid, JUMLHBRANGINV2[playerid][7], 1);
    PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV2[playerid][7], 1);

    JUMLHBRANGINV2[playerid][8] = CreatePlayerTextDraw(playerid, 465.000, 253.000, "100x");
    PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV2[playerid][8], 0.079, 0.499);
    PlayerTextDrawAlignment(playerid, JUMLHBRANGINV2[playerid][8], 1);
    PlayerTextDrawColor(playerid, JUMLHBRANGINV2[playerid][8], -1);
    PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV2[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV2[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV2[playerid][8], 150);
    PlayerTextDrawFont(playerid, JUMLHBRANGINV2[playerid][8], 1);
    PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV2[playerid][8], 1);

    JUMLHBRANGINV2[playerid][9] = CreatePlayerTextDraw(playerid, 498.000, 253.000, "100x");
    PlayerTextDrawLetterSize(playerid, JUMLHBRANGINV2[playerid][9], 0.079, 0.499);
    PlayerTextDrawAlignment(playerid, JUMLHBRANGINV2[playerid][9], 1);
    PlayerTextDrawColor(playerid, JUMLHBRANGINV2[playerid][9], -1);
    PlayerTextDrawSetShadow(playerid, JUMLHBRANGINV2[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, JUMLHBRANGINV2[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, JUMLHBRANGINV2[playerid][9], 150);
    PlayerTextDrawFont(playerid, JUMLHBRANGINV2[playerid][9], 1);
    PlayerTextDrawSetProportional(playerid, JUMLHBRANGINV2[playerid][9], 1);

    BERATINVE2[playerid][0] = CreatePlayerTextDraw(playerid, 388.000, 209.000, "(0.00)");
    PlayerTextDrawLetterSize(playerid, BERATINVE2[playerid][0], 0.079, 0.499);
    PlayerTextDrawAlignment(playerid, BERATINVE2[playerid][0], 3);
    PlayerTextDrawColor(playerid, BERATINVE2[playerid][0], -1);
    PlayerTextDrawSetShadow(playerid, BERATINVE2[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, BERATINVE2[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, BERATINVE2[playerid][0], 150);
    PlayerTextDrawFont(playerid, BERATINVE2[playerid][0], 1);
    PlayerTextDrawSetProportional(playerid, BERATINVE2[playerid][0], 1);

    BERATINVE2[playerid][1] = CreatePlayerTextDraw(playerid, 423.000, 209.000, "(0.00)");
    PlayerTextDrawLetterSize(playerid, BERATINVE2[playerid][1], 0.079, 0.499);
    PlayerTextDrawAlignment(playerid, BERATINVE2[playerid][1], 3);
    PlayerTextDrawColor(playerid, BERATINVE2[playerid][1], -1);
    PlayerTextDrawSetShadow(playerid, BERATINVE2[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, BERATINVE2[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, BERATINVE2[playerid][1], 150);
    PlayerTextDrawFont(playerid, BERATINVE2[playerid][1], 1);
    PlayerTextDrawSetProportional(playerid, BERATINVE2[playerid][1], 1);

    BERATINVE2[playerid][2] = CreatePlayerTextDraw(playerid, 458.000, 209.000, "(0.00)");
    PlayerTextDrawLetterSize(playerid, BERATINVE2[playerid][2], 0.079, 0.499);
    PlayerTextDrawAlignment(playerid, BERATINVE2[playerid][2], 3);
    PlayerTextDrawColor(playerid, BERATINVE2[playerid][2], -1);
    PlayerTextDrawSetShadow(playerid, BERATINVE2[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, BERATINVE2[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, BERATINVE2[playerid][2], 150);
    PlayerTextDrawFont(playerid, BERATINVE2[playerid][2], 1);
    PlayerTextDrawSetProportional(playerid, BERATINVE2[playerid][2], 1);

    BERATINVE2[playerid][3] = CreatePlayerTextDraw(playerid, 492.000, 209.000, "(0.00)");
    PlayerTextDrawLetterSize(playerid, BERATINVE2[playerid][3], 0.079, 0.499);
    PlayerTextDrawAlignment(playerid, BERATINVE2[playerid][3], 3);
    PlayerTextDrawColor(playerid, BERATINVE2[playerid][3], -1);
    PlayerTextDrawSetShadow(playerid, BERATINVE2[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, BERATINVE2[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, BERATINVE2[playerid][3], 150);
    PlayerTextDrawFont(playerid, BERATINVE2[playerid][3], 1);
    PlayerTextDrawSetProportional(playerid, BERATINVE2[playerid][3], 1);

    BERATINVE2[playerid][4] = CreatePlayerTextDraw(playerid, 525.000, 209.000, "(0.00)");
    PlayerTextDrawLetterSize(playerid, BERATINVE2[playerid][4], 0.079, 0.499);
    PlayerTextDrawAlignment(playerid, BERATINVE2[playerid][4], 3);
    PlayerTextDrawColor(playerid, BERATINVE2[playerid][4], -1);
    PlayerTextDrawSetShadow(playerid, BERATINVE2[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, BERATINVE2[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, BERATINVE2[playerid][4], 150);
    PlayerTextDrawFont(playerid, BERATINVE2[playerid][4], 1);
    PlayerTextDrawSetProportional(playerid, BERATINVE2[playerid][4], 1);

    BERATINVE2[playerid][5] = CreatePlayerTextDraw(playerid, 388.000, 254.000, "(0.00)");
    PlayerTextDrawLetterSize(playerid, BERATINVE2[playerid][5], 0.079, 0.499);
    PlayerTextDrawAlignment(playerid, BERATINVE2[playerid][5], 3);
    PlayerTextDrawColor(playerid, BERATINVE2[playerid][5], -1);
    PlayerTextDrawSetShadow(playerid, BERATINVE2[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, BERATINVE2[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, BERATINVE2[playerid][5], 150);
    PlayerTextDrawFont(playerid, BERATINVE2[playerid][5], 1);
    PlayerTextDrawSetProportional(playerid, BERATINVE2[playerid][5], 1);

    BERATINVE2[playerid][6] = CreatePlayerTextDraw(playerid, 423.000, 254.000, "(0.00)");
    PlayerTextDrawLetterSize(playerid, BERATINVE2[playerid][6], 0.079, 0.499);
    PlayerTextDrawAlignment(playerid, BERATINVE2[playerid][6], 3);
    PlayerTextDrawColor(playerid, BERATINVE2[playerid][6], -1);
    PlayerTextDrawSetShadow(playerid, BERATINVE2[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, BERATINVE2[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, BERATINVE2[playerid][6], 150);
    PlayerTextDrawFont(playerid, BERATINVE2[playerid][6], 1);
    PlayerTextDrawSetProportional(playerid, BERATINVE2[playerid][6], 1);

    BERATINVE2[playerid][7] = CreatePlayerTextDraw(playerid, 458.000, 254.000, "(0.00)");
    PlayerTextDrawLetterSize(playerid, BERATINVE2[playerid][7], 0.079, 0.499);
    PlayerTextDrawAlignment(playerid, BERATINVE2[playerid][7], 3);
    PlayerTextDrawColor(playerid, BERATINVE2[playerid][7], -1);
    PlayerTextDrawSetShadow(playerid, BERATINVE2[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, BERATINVE2[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, BERATINVE2[playerid][7], 150);
    PlayerTextDrawFont(playerid, BERATINVE2[playerid][7], 1);
    PlayerTextDrawSetProportional(playerid, BERATINVE2[playerid][7], 1);

    BERATINVE2[playerid][8] = CreatePlayerTextDraw(playerid, 492.000, 254.000, "(0.00)");
    PlayerTextDrawLetterSize(playerid, BERATINVE2[playerid][8], 0.079, 0.499);
    PlayerTextDrawAlignment(playerid, BERATINVE2[playerid][8], 3);
    PlayerTextDrawColor(playerid, BERATINVE2[playerid][8], -1);
    PlayerTextDrawSetShadow(playerid, BERATINVE2[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, BERATINVE2[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, BERATINVE2[playerid][8], 150);
    PlayerTextDrawFont(playerid, BERATINVE2[playerid][8], 1);
    PlayerTextDrawSetProportional(playerid, BERATINVE2[playerid][8], 1);

    BERATINVE2[playerid][9] = CreatePlayerTextDraw(playerid, 525.000, 254.000, "(0.00)");
    PlayerTextDrawLetterSize(playerid, BERATINVE2[playerid][9], 0.079, 0.499);
    PlayerTextDrawAlignment(playerid, BERATINVE2[playerid][9], 3);
    PlayerTextDrawColor(playerid, BERATINVE2[playerid][9], -1);
    PlayerTextDrawSetShadow(playerid, BERATINVE2[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, BERATINVE2[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, BERATINVE2[playerid][9], 150);
    PlayerTextDrawFont(playerid, BERATINVE2[playerid][9], 1);
    PlayerTextDrawSetProportional(playerid, BERATINVE2[playerid][9], 1);
	return 1;
}