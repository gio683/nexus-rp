#include <YSI_Coding\y_hooks>

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
    if(PRESSED(KEY_WALK) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {    
        //jual barang
        if(IsPlayerInRangeOfPoint(playerid, 1, 1114.2081,-981.8385,43.7847))
        {
            Dialog_Show(playerid, SellPlant, DIALOG_STYLE_LIST, ""LIGHT_BLUE""SERVER_NAME""WHITE" - Sell Farmer", "Garam\nBeras\nTepung\nSambal\nGula", "Pilih", "Kembali");
        }  
        else if(IsPlayerInRangeOfPoint(playerid, 1, 1139.0760,-991.3610,43.7847))
        {
            Dialog_Show(playerid, DIALOG_JUALOILMAN, DIALOG_STYLE_LIST, ""LIGHT_BLUE""SERVER_NAME""WHITE" - Sell OilMan", "Essence", "Pilih", "Kembali");
        }          
        else if(IsPlayerInRangeOfPoint(playerid, 1, 1137.0594,-991.4447,43.7847))
        {
            Dialog_Show(playerid, DIALOG_JUALBUTCHER, DIALOG_STYLE_LIST, ""LIGHT_BLUE""SERVER_NAME""WHITE" - Sell Butcher", "Paket Ayam", "Pilih", "Kembali");
        } 
        else if(IsPlayerInRangeOfPoint(playerid, 1, 1134.9763,-991.5973,43.7847))
        {
            Dialog_Show(playerid, DIALOG_JUALMILK, DIALOG_STYLE_LIST, ""LIGHT_BLUE""SERVER_NAME""WHITE" - Sell Milk", "Susu Muda", "Pilih", "Kembali");
        } 
        else if(IsPlayerInRangeOfPoint(playerid, 1, 1114.0857,-992.9511,43.7847))
        {
            Dialog_Show(playerid, DIALOG_JUALRECLYE, DIALOG_STYLE_LIST, ""LIGHT_BLUE""SERVER_NAME""WHITE" - Sell Reclye", "Aluminium\nPlastic\nBaja\nKaret\nKaca", "Pilih", "Kembali");
        }                 
        else if(IsPlayerInRangeOfPoint(playerid, 1, 1113.3087,-985.9955,47.8347))
        {
            Dialog_Show(playerid, DIALOG_JUALTAILOR, DIALOG_STYLE_LIST, ""LIGHT_BLUE""SERVER_NAME""WHITE" - Sell Tailor", "Pakaian", "Pilih", "Kembali");
        } 
        else if(IsPlayerInRangeOfPoint(playerid, 1, 1132.4392,-992.2335,47.8347))
        {
            Dialog_Show(playerid, DIALOG_JUALMINER, DIALOG_STYLE_LIST, ""LIGHT_BLUE""SERVER_NAME""WHITE" - Sell Miner", "Emas\nBesi\nTembaga", "Pilih", "Kembali");
        }         
        else if(IsPlayerInRangeOfPoint(playerid, 1, 1114.2571,-995.5453,43.7847))
        {
            Dialog_Show(playerid, DIALOG_JUALKAYU, DIALOG_STYLE_LIST, ""LIGHT_BLUE""SERVER_NAME""WHITE" - Sell LumberJack", "Kayu Kemas", "Pilih", "Kembali");
        }
    }    
    return 1;
}

//FARMER
CMD:jualberasdentot(playerid, params[])
{
    new total_beras = Inventory_Count(playerid, "Beras");
    if(AccountData[playerid][pProgress] == 0)
    {
        if(Inventory_Count(playerid, "Beras") < 1)
            return ErrorMsg(playerid, "Anda tidak memiliki beras!");

        new pay = beras * total_beras;
        GiveMoney(playerid, pay);

        Inventory_Remove(playerid, "Beras", total_beras);
        ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, 0, 0, 0, 0, 0, 1);
    }
    return 1;
}

CMD:jualsambaldentot(playerid, params[])
{
    new total_sambal = Inventory_Count(playerid, "Sambal");
    if(AccountData[playerid][pProgress] == 0)
    {
        if(Inventory_Count(playerid, "Sambal") < 1)
            return ErrorMsg(playerid, "Anda tidak memiliki sambal!");

        new pay = sambal * total_sambal;
        GiveMoney(playerid, pay);
        
        Inventory_Remove(playerid, "Sambal", total_sambal);
        ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, 0, 0, 0, 0, 0, 1);
    }
    return 1;
}
CMD:jualtepungdentot(playerid, params[])
{
    new total_tepung = Inventory_Count(playerid, "Tepung");
    if(AccountData[playerid][pProgress] == 0)
    {
        if(Inventory_Count(playerid, "Tepung") < 1)
            return ErrorMsg(playerid, "Anda tidak memiliki tepung!");

        new pay = tepung * total_tepung;
        GiveMoney(playerid, pay);
        
        Inventory_Remove(playerid, "Tepung", total_tepung);
        ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, 0, 0, 0, 0, 0, 1);
    }
    return 1;
}
CMD:jualguladentot(playerid, params[])
{
    new total_gula = Inventory_Count(playerid, "Gula");
    if(AccountData[playerid][pProgress] == 0)
    {
        if(Inventory_Count(playerid, "Gula") < 1)
            return ErrorMsg(playerid, "Anda tidak memiliki gula!");

        new pay = gula * total_gula;
        GiveMoney(playerid, pay);
        
        Inventory_Remove(playerid, "Gula", total_gula);
        ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, 0, 0, 0, 0, 0, 1);
    }
    return 1;
}

CMD:sellgaramda(playerid, params[])
{
    new total_garam = Inventory_Count(playerid, "Garam");
    if(AccountData[playerid][pProgress] == 0)
    {
        if(Inventory_Count(playerid, "Garam") < 1)
            return ErrorMsg(playerid, "Anda tidak memiliki Garam!");

        new pay = garam * total_garam;
        GiveMoney(playerid, pay);
        
        Inventory_Remove(playerid, "Garam", total_garam);
        ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, 0, 0, 0, 0, 0, 1);
    }
    return 1;
}

//AYAM
CMD:jualayam(playerid, params[])
{
  	if(pData[playerid][pBladder] > 95) return ErrorMsg(playerid, "Anda Sedang Stress.");
	new total_paketayam = Inventory_Count(playerid, "Ayam Kemas");
    if(AccountData[playerid][pProgress] == 0)
    {
	    if(Inventory_Count(playerid, "Ayam Kemas") < 1)
			return ErrorMsg(playerid, "Anda tidak memiliki Ayam Kemas!");

		new pay = paketayam * total_paketayam;
		GiveMoney(playerid, pay);

		Inventory_Remove(playerid, "Ayam Kemas", total_paketayam);
        ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, 0, 0, 0, 0, 0, 1);
	}
	return 1;
}

//LUMBERJACK
CMD:jualkayu(playerid, params[])
{
	new total_kayu = Inventory_Count(playerid, "Kayu Kemas");
    if(AccountData[playerid][pProgress] == 0)
    {
	    if(Inventory_Count(playerid, "Kayu Kemas") < 1)
			return ErrorMsg(playerid, "Anda tidak memiliki Kayu Kemas!");

		new pay = paketkayu * total_kayu;
		GiveMoney(playerid, pay);

		Inventory_Remove(playerid, "Kayu Kemas", total_kayu);
        ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, 0, 0, 0, 0, 0, 1);
	}
	return 1;
}

//MILK
CMD:sellsusumahwa(playerid, params[])
{
    new total_milk = Inventory_Count(playerid, "Canned Milk");
    if(AccountData[playerid][pProgress] == 0)
    {
        if(Inventory_Count(playerid, "Canned Milk") < 1)
            return ErrorMsg(playerid, "Anda tidak memiliki Canned Milk!");

        new pay = susuolah * total_milk;
        GiveMoney(playerid, pay);


        Inventory_Remove(playerid, "Canned Milk", total_milk);
        ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, 0, 0, 0, 0, 0, 1);
    }
    return 1;
}


//MINER
CMD:sellemas(playerid, params[])
{
    new total_emas = Inventory_Count(playerid, "Emas");
    if(AccountData[playerid][pProgress] == 0)
    {
        if(Inventory_Count(playerid, "Emas") < 1)
            return ErrorMsg(playerid, "Anda tidak memiliki Emas!");

        new pay = emass * total_emas;
        GiveMoney(playerid, pay);

        Inventory_Remove(playerid, "Emas", total_emas);
        ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, 0, 0, 0, 0, 0, 1);
    }
    return 1;
}

CMD:sellbesi(playerid, params[])
{
    new total_Besi = Inventory_Count(playerid, "Besi");
    if(AccountData[playerid][pProgress] == 0)
    {
        if(Inventory_Count(playerid, "Besi") < 1)
            return ErrorMsg(playerid, "Anda tidak memiliki Besi!");

        new pay = besi * total_Besi;
        GiveMoney(playerid, pay);


        Inventory_Remove(playerid, "Besi", total_Besi);
        ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, 0, 0, 0, 0, 0, 1);
    }
    return 1;
}

CMD:selltembaga(playerid, params[])
{
    new total_tembaga = Inventory_Count(playerid, "Tembaga");
    if(AccountData[playerid][pProgress] == 0)
    {
        if(Inventory_Count(playerid, "Tembaga") < 1)
            return ErrorMsg(playerid, "Anda tidak memiliki Tembaga!");

        new pay = tembaga * total_tembaga;
        GiveMoney(playerid, pay);

        Inventory_Remove(playerid, "Tembaga", total_tembaga);
        ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, 0, 0, 0, 0, 0, 1);
    }
    return 1;
}

CMD:sellberlian(playerid, params[])
{
    new total_Berlian = Inventory_Count(playerid, "Berlian");
    if(AccountData[playerid][pProgress] == 0)
    {
        if(Inventory_Count(playerid, "Berlian") < 1)
            return ErrorMsg(playerid, "Anda tidak memiliki Berlian!");

        new pay = berlian * total_Berlian;
        Inventory_Add(playerid, "Dirty Money", 1212, pay);

        Inventory_Remove(playerid, "Berlian", total_Berlian);
        ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, 0, 0, 0, 0, 0, 1);
    }
    return 1;
}

//OIL MAN
CMD:jualminyakdayehrl(playerid, params[])
{
  	if(pData[playerid][pBladder] > 95) return ErrorMsg(playerid, "Anda Sedang Stress.");
	new total_essence = Inventory_Count(playerid, "Essence");
    if(AccountData[playerid][pProgress] == 0)
    {
	    if(Inventory_Count(playerid, "Essence") < 1)
			return ErrorMsg(playerid, "Anda tidak memiliki Essence!");

		new pay = essence * total_essence;
		GiveMoney(playerid, pay);

		Inventory_Remove(playerid, "Essence", total_essence);
		Inventory_Update(playerid);		
        ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, 0, 0, 0, 0, 0, 1);
	}
	return 1;
}

//RECYLE
CMD:sellkaret(playerid, params[])
{
	new total_karet = Inventory_Count(playerid, "Karet");
    if(AccountData[playerid][pProgress] == 0)
    {
	    if(Inventory_Count(playerid, "Karet") < 1)
			return ErrorMsg(playerid, "Anda tidak memiliki Karet!");

		new pay = karet * total_karet;
		GiveMoney(playerid, pay);


		Inventory_Remove(playerid, "Karet", total_karet);
        ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, 0, 0, 0, 0, 0, 1);
	}
	return 1;
}

CMD:sellbaja(playerid, params[])
{
	new total_baja = Inventory_Count(playerid, "Baja");
    if(AccountData[playerid][pProgress] == 0)
    {
	    if(Inventory_Count(playerid, "Baja") < 1)
			return ErrorMsg(playerid, "Anda tidak memiliki Baja!");

		new pay = baja * total_baja;
		GiveMoney(playerid, pay);


		Inventory_Remove(playerid, "Baja", total_baja);
        ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, 0, 0, 0, 0, 0, 1);
	}
	return 1;
}

CMD:sellalum(playerid, params[])
{
	new total_aluminium = Inventory_Count(playerid, "Aluminium");
    if(AccountData[playerid][pProgress] == 0)
    {
	    if(Inventory_Count(playerid, "Aluminium") < 1)
			return ErrorMsg(playerid, "Anda tidak memiliki Aluminium!");

		new pay = aluminium * total_aluminium;
		GiveMoney(playerid, pay);

		Inventory_Remove(playerid, "Aluminium", total_aluminium);
        ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, 0, 0, 0, 0, 0, 1);
	}
	return 1;
}

CMD:sellplastik(playerid, params[])
{
	new total_plastik = Inventory_Count(playerid, "Plastik");
    if(AccountData[playerid][pProgress] == 0)
    {
	    if(Inventory_Count(playerid, "Plastik") < 1)
			return ErrorMsg(playerid, "Anda tidak memiliki Plastik!");

		new pay = plastik * total_plastik;
		GiveMoney(playerid, pay);

		Inventory_Remove(playerid, "Plastik", total_plastik);
        ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, 0, 0, 0, 0, 0, 1);
	}
	return 1;
}

CMD:sellkaca(playerid, params[])
{
	new total_kaca = Inventory_Count(playerid, "Kaca");
    if(AccountData[playerid][pProgress] == 0)
    {
	    if(Inventory_Count(playerid, "Kaca") < 1)
			return ErrorMsg(playerid, "Anda tidak memiliki Kaca!");

		new pay = kaca * total_kaca;
		GiveMoney(playerid, pay);

		Inventory_Remove(playerid, "Kaca", total_kaca);
        ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, 0, 0, 0, 0, 0, 1);
	}
	return 1;
}

//TAILOR
CMD:sellbajuadad(playerid, params[])
{
    new total_pakaian = Inventory_Count(playerid, "Pakaian");
    if(AccountData[playerid][pProgress] == 0)
    {
        if(Inventory_Count(playerid, "Pakaian") < 1)
            return ErrorMsg(playerid, "Anda tidak memiliki Pakaian!");

        new pay = pakaian * total_pakaian;
        GiveMoney(playerid, pay);

        Inventory_Remove(playerid, "Pakaian", total_pakaian);
        ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, 0, 0, 0, 0, 0, 1);
    }
    return 1;
}


//MENU IKEA