stock ShowListMenu(playerid)
{

    if(pData[playerid][pFaction] != 5)
        return Error(playerid, "Kamu harus menjadi lounge.");

    new menu[1300];
    strcat(menu, "Makanan\tMembutuhkan\n");
    strcat(menu, ""YELLOW_E"1. Paket A\t3 Gula + 2 Sambal + 1 Ayam Kemas\n");
    strcat(menu, ""YELLOW_E"2. Paket B\t5 Gula + 3 Water + 3 Baking Soda + 5 Cabai\n");
    strcat(menu, ""YELLOW_E"3. Paket C\t8 Gula + 2 Daging + 2 Ayam Kemas + 4 Baking Soda");
    Dialog_Show(playerid, DIALOG_MENU_PEDAGANG, DIALOG_STYLE_TABLIST_HEADERS, ""LIGHTBLUE"CityStars"WHITE" - Menu Pedagang", menu, "Pilih", "Keluar");
    return 1;
}

Dialog:DIALOG_MENU_PEDAGANG(playerid, response, listitem, inputtext[])
{
    switch(listitem)
    {
        // Paket A
        case 1:
        {
            if(Inventory_Count(playerid, "Gula") < 3) return Error(playerid, "Bahan yang diperlukan untuk membuat Paket A kurang");
            if(Inventory_Count(playerid, "Sambal") < 2) return Error(playerid, "Bahan yang diperlukan untuk membuat Paket A kurang");
            if(Inventory_Count(playerid, "Ayam Kemas") < 1) return Error(playerid, "Bahan yang diperlukan untuk membuat Paket A kurang");
            if(Inventory_Count(playerid, "Paket A") == 20) return Error(playerid, "Kamu tidak membuat makanan lagi (Max:20)");

            paketa(playerid);
            ShowProgressbar(playerid, "Membuat Paket A..", 10);
            ApplyAnimation(playerid,"INT_HOUSE","wash_up",4.0, 1, 0, 0, 0, 0,1);

            pData[playerid][pBladder] += 1;
        }
        // Paket B
        case 2:
        {
            if(Inventory_Count(playerid, "Gula") < 5) return Error(playerid, "Bahan yang diperlukan untuk membuat Paket B kurang");
            if(Inventory_Count(playerid, "Water") < 3) return Error(playerid, "Bahan yang diperlukan untuk membuat Paket B kurang");
            if(Inventory_Count(playerid, "Baking Soda") < 3) return Error(playerid, "Bahan yang diperlukan untuk membuat Paket B kurang");
            if(Inventory_Count(playerid, "Cabai") < 2) return Error(playerid, "Bahan yang diperlukan untuk membuat Paket B kurang");
            if(Inventory_Count(playerid, "Paket B") == 20) return Error(playerid, "Kamu tidak membuat makanan lagi (Max:20)");

            paketb(playerid);
            ShowProgressbar(playerid, "Membuat Paket B..", 13);
            ApplyAnimation(playerid,"INT_HOUSE","wash_up",4.0, 1, 0, 0, 0, 0,1);

            pData[playerid][pBladder] += 1;
        }
        // Paket C
        case 3:
        {
            if(Inventory_Count(playerid, "Gula") < 8) return Error(playerid, "Bahan yang diperlukan untuk membuat Paket C kurang");
            if(Inventory_Count(playerid, "Daging") < 2) return Error(playerid, "Bahan yang diperlukan untuk membuat Paket C kurang");
            if(Inventory_Count(playerid, "Ayam Kemas") < 2) return Error(playerid, "Bahan yang diperlukan untuk membuat Paket C kurang");
            if(Inventory_Count(playerid, "Baking Soda") < 4) return Error(playerid, "Bahan yang diperlukan untuk membuat Paket C kurang");
            if(Inventory_Count(playerid, "Paket C") == 20) return Error(playerid, "Kamu tidak membuat makanan lagi (Max:20)");

            paketc(playerid);
            ShowProgressbar(playerid, "Membuat Paket C..", 17);
            ApplyAnimation(playerid,"INT_HOUSE","wash_up",4.0, 1, 0, 0, 0, 0,1);

            pData[playerid][pBladder] += 1;
        }
    }
    return 1;
}

paketa(playerid)
{
    Inventory_Remove(playerid, "Gula", 3);
    Inventory_Remove(playerid, "Sambal", 2);
    Inventory_Remove(playerid, "Ayam Kemas", 1);
    Inventory_Add(playerid, "Paket A", 2768, 1);
    return 1;
}

paketb(playerid)
{
    Inventory_Remove(playerid, "Gula", 5);
    Inventory_Remove(playerid, "Water", 3);
    Inventory_Remove(playerid, "Baking Soda", 3);
    Inventory_Remove(playerid, "Cabai", 2);
    Inventory_Add(playerid, "Paket B", 19811, 1);
    return 1;
}

paketc(playerid)
{
    Inventory_Remove(playerid, "Gula", 8);
    Inventory_Remove(playerid, "Ayam Kemas", 2);
    Inventory_Remove(playerid, "Baking Soda", 4);
    Inventory_Remove(playerid, "Daging", 2);
    Inventory_Add(playerid, "Paket C", 19568, 1);
}