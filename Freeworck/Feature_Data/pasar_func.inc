new besi,
    emass,
    aluminium,
    paketkayu,
    gas,
    karet,
    beras,
    sambal,
    tepung,
    gula,
    paketayam,
    pakaian,
    susuolah,
    baja,
    plastik,
    kaca,
    tembaga,
    berlian,
    gold,
    garam,
    essence;

Pasar_Save()
{
    new str[3048];
    format(str, sizeof(str), "UPDATE pasar SET besi='%d', emas='%d', aluminium='%d', kayu='%d', gas='%d', karet='%d', beras='%d', sambal='%d', tepung='%d', gula='%d', paketayam='%d', susuolah='%d', pakaian='%d', baja='%d', plastik='%d', kaca='%d', tembaga='%d', berlian='%d', gold='%d', garam='%d', essence='%d' WHERE id=0",
    besi, emass, aluminium, paketkayu, gas, karet, beras, sambal, tepung, gula, paketayam, susuolah, pakaian, baja, plastik, kaca, tembaga, berlian, gold, garam, essence);
    return mysql_tquery(g_SQL, str);
}

function LoadPasar()
{
    cache_get_value_name_int(0, "berlian", berlian); 
    cache_get_value_name_int(0, "gold", gold); 
	printf("[Pasar Modern] Harga barang pasar berhasil dimuat");
}

CMD:pasardays(playerid, params)
{
    if(AccountData[playerid][pAdmin] < 9)
        return ErrorMsg(playerid, "Anda tidak bisa akses perintah ini!");

    SendClientMessageToAll(-1, "[Market]: The market price of the item has changed, use "YELLOW_E"'/mprice' {FFFFFF}to see the latest price");
    new harga_besi = RandomEx(12, 24),
        harga_emas = RandomEx(14, 37),
        harga_aluminium = RandomEx(25, 38),
        harga_tembaga = RandomEx(13, 25),
        harga_kayu = RandomEx(15, 27),
        harga_gas = RandomEx(7, 16),
        harga_karet = RandomEx(8, 16),
        harga_beras = RandomEx(5, 10),
        harga_sambal = RandomEx(4, 11),
        harga_tepung = RandomEx(3, 13),
        harga_gula = RandomEx(7, 16),
        harga_ayam = RandomEx(22, 34),
        harga_pakaian = RandomEx(25, 50),
        harga_susu = RandomEx(7, 15),
        harga_baja = RandomEx(33, 48),
        harga_plastik = RandomEx(2, 6),
        harga_kaca = RandomEx(12, 24),
        harga_berlian = RandomEx(700, 800),
        harga_gold = RandomEx(750, 950),
        harga_garam = RandomEx(4, 15),
        harga_essence = RandomEx(33, 47);

    //pasar di refresh
    besi = harga_besi;
    emass = harga_emas;
    aluminium = harga_aluminium;
    paketkayu = harga_kayu;
    gas = harga_gas;
    karet = harga_karet;
    beras = harga_beras;
    sambal = harga_sambal;
    tepung = harga_tepung;
    gula = harga_gula;
    paketayam = harga_ayam;
    susuolah = harga_susu;
    pakaian = harga_pakaian;
    baja = harga_baja; 
    plastik = harga_plastik;
    kaca = harga_kaca;
    tembaga = harga_tembaga;
    berlian = harga_berlian;
    gold = harga_gold;
    garam = harga_garam; 
    essence = harga_essence;
    Pasar_Save();
    return 1;
}


CMD:mprice(playerid)
{
    new str[1000];
    format(str, sizeof(str), ""YELLOW_E"========== [Employment Department City CityStars] ==========\n\n");
    format(str, sizeof(str), "%s{FFFFFF}-----[Mining Results] -----\n", str);
    format(str, sizeof(str), "%s{FFFFFF}~> Price Iron: "LG_E"$%d/pcs\n", str, besi);
    format(str, sizeof(str), "%s{FFFFFF}~> Gold Price: "LG_E"$%d/pcs\n", str, emass);
    format(str, sizeof(str), "%s{FFFFFF}~> Price Copper: "LG_E"$%d/pcs\n\n", str, tembaga);
    format(str, sizeof(str), "%s{FFFFFF}----- [Reclye Results] -----\n", str);
    format(str, sizeof(str), "%s{FFFFFF}~> Price Aluminium: "LG_E"$%d/pcs\n", str, aluminium);
    format(str, sizeof(str), "%s{FFFFFF}~> Price Plastic: "LG_E"$%d/pcs\n", str, plastik);
    format(str, sizeof(str), "%s{FFFFFF}~> Price Rubber: "LG_E"$%d/pcs\n", str, karet);
    format(str, sizeof(str), "%s{FFFFFF}~> Steel Price: "LG_E"$%d/pcs\n", str, baja);
    format(str, sizeof(str), "%s{FFFFFF}~> Price Glass: "LG_E"$%d/pcs\n\n", str, kaca);
    format(str, sizeof(str), "%s{FFFFFF}----- [Agricultural Products] -----\n", str);
    format(str, sizeof(str), "%s{FFFFFF}~> Price Rice: "LG_E"$%d/pcs\n", str, beras);
    format(str, sizeof(str), "%s{FFFFFF}~> Price Sambal: "LG_E"$%d/pcs\n", str, sambal);
    format(str, sizeof(str), "%s{FFFFFF}~> Sugar Price: "LG_E"$%d/pcs\n", str, gula);
    format(str, sizeof(str), "%s{FFFFFF}~> Price Flour: "LG_E"$%d/pcs\n", str, tepung);    
    format(str, sizeof(str), "%s{FFFFFF}~> Price Of Salt: "LG_E"$%d/pcs\n\n", str, garam);   
    // format(str, sizeof(str), "%s{FFFFFF}----- [Hasil Gold Panning] -----\n", str);
    // format(str, sizeof(str), "%s{FFFFFF}~> Price Gold Ore: "LG_E"$%d/pcs\n", str, goldore);
    // format(str, sizeof(str), "%s{FFFFFF}~> Price Silver Ore: "LG_E"$%d/pcs\n\n", str, silverore);
    // format(str, sizeof(str), "%s{FFFFFF}----- [Hasil Nelayan] -----\n", str);   
    // format(str, sizeof(str), "%s{FFFFFF}~> Price Ikan Markel: "LG_E"$%d/Ekor\n", str, marakel);
    // format(str, sizeof(str), "%s{FFFFFF}~> Price Penyu: "LG_E"$%d/Ekor\n", str, penyu);
    // format(str, sizeof(str), "%s{FFFFFF}~> Price Ikan Nemo: "LG_E"$%d/Ekor\n", str, nemo);
    // format(str, sizeof(str), "%s{FFFFFF}~> Price Ikan Blue Fish: "LG_E"$%d/Ekor\n\n", str, bluefish);         
    format(str, sizeof(str), "%s{FFFFFF}----- [Other] -----\n", str);
    format(str, sizeof(str), "%s{FFFFFF}~> Price Wood Package: "LG_E"$%d/pcs\n", str, paketkayu);
    format(str, sizeof(str), "%s{FFFFFF}~> Price Chicken Package: "LG_E"$%d/pcs\n", str, paketayam);
    format(str, sizeof(str), "%s{FFFFFF}~> Price of Processed Milk: "LG_E"$%d/pcs\n", str, susuolah);
    format(str, sizeof(str), "%s{FFFFFF}~> Clothing Price: "LG_E"$%d/pcs\n", str, pakaian);
    format(str, sizeof(str), "%s{FFFFFF}~> Price Essence: "LG_E"$%d/pcs\n", str, essence);
    ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "CityStars Price Sale", str, "Tutup", "");
    return 1;
}

CMD:cprice(playerid)
{
    if(pData[playerid][pFamily] == 0 || pData[playerid][pFamily] == 1 || pData[playerid][pFamily] == 2 || pData[playerid][pFamily] == 3 || pData[playerid][pFamily] == 4 || pData[playerid][pFamily] == 5 || pData[playerid][pFamily] == 6 || pData[playerid][pFamily] == 7 || pData[playerid][pFamily] == 8 || pData[playerid][pFamily] == 9 || pData[playerid][pFamily] == 10 || pData[playerid][pFamily] == 11 || pData[playerid][pFamily] == 12 || pData[playerid][pFamily] == 13 || pData[playerid][pFamily] == 14 || pData[playerid][pFamily] == 15 || pData[playerid][pFamily] == 16 || pData[playerid][pFamily] == 17 || pData[playerid][pFamily] == 18 || pData[playerid][pFamily] == 19 || pData[playerid][pFamily] == 20)
    {
        new str[1000];
        format(str, sizeof(str), ""YELLOW_E"========== [Goods Ilegal City CityStars] ==========\n\n");
        format(str, sizeof(str), "%s{FFFFFF}----- [Hasil Pertambangan] -----\n", str);
        format(str, sizeof(str), "%s{FFFFFF}~> Price Berlian: "LG_E"$%d/pcs\n", str, berlian);
        format(str, sizeof(str), "%s{FFFFFF}~> Price Gold: "LG_E"$%d/pcs\n", str, gold);
        ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, "CityStars Price Sale", str, "Tutup", "");
    }
    else
    {
        InfoMsg(playerid, "you are not a Hero");
    }    
    return 1;
}