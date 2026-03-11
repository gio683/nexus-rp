#include <YSI_Coding\y_hooks>

static LoadCustomModels()
{
	//LSPD
	AddCharModel(281, 20003, "skins/LSPD/sfpd1.dff", "skins/LSPD/sfpd1.txd");  //seragam pd
    AddCharModel(300, 20008, "skins/LSPD/lapdna.dff", "skins/LSPD/lapdna.txd");  //seragam pd leath 1
    AddCharModel(285, 20002, "skins/LSPD/swat.dff", "skins/LSPD/swat.txd");  //seragam pd swat
    AddCharModel(307, 20004, "skins/LSPD/vbfycpd.dff", "skins/LSPD/vbfycpd.txd");  //seragam pd cwek swat
    AddCharModel(306, 20005, "skins/LSPD/wfyclpd.dff", "skins/LSPD/wfyclpd.txd");  //seragam pd cwek

	//SAMD
	AddCharModel(70, 20001, "skins/SAMD/wmosci.dff", "skins/SAMD/wmosci.txd");  //DOKTER CWOK
    AddCharModel(274, 20006, "skins/SAMD/laemt1.dff", "skins/SAMD/laemt1.txd");  //MAGANG CWOK
    AddCharModel(275, 20007, "skins/SAMD/lvemt1.dff", "skins/SAMD/lvemt1.txd");  //JUNIOR CWOK
    AddCharModel(276, 20009, "skins/SAMD/sfemt1.dff", "skins/SAMD/sfemt1.txd");  //SENIOR
    AddCharModel(308, 20010, "skins/SAMD/wfyclem.dff", "skins/SAMD/wfyclem.txd");  //CWEK

	print("SkinPack: Custom Models Loaded.");
	return 1;
}

public OnPlayerRequestDownload(playerid, type, crc)
{
    return 1;
}

public OnPlayerFinishedDownloading(playerid, virtualworld)
{
	return 1;
}

hook OnGameModeInit()
{
	LoadCustomModels();
	return 1;
}
