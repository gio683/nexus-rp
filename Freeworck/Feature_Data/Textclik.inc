static const PedMan[] = {
    1, 2, 3, 4, 5, 6, 7, 8, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 32, 33,
    34, 35, 36, 37, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 57, 58, 59, 60, 61, 62, 66, 68, 72, 73,
    78, 79, 80, 81, 82, 83, 84, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109,
    110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 132, 133,
    134, 135, 136, 137, 142, 143, 144, 146, 147, 153, 154, 155, 156, 158, 159, 160, 161, 162, 167, 168, 170,
    171, 173, 174, 175, 176, 177, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 200, 202, 203,
    204, 206, 208, 209, 210, 212, 213, 217, 220, 221, 222, 223, 228, 229, 230, 234, 235, 236, 239, 240, 241,
    242, 247, 248, 249, 250, 253, 254, 255, 258, 259, 260, 261, 262, 268, 272, 273, 289, 290, 291, 292, 293,
    294, 295, 296, 297, 299
};

static const PedMale[] =
{
    9, 10, 11, 12, 13, 31, 38, 39, 40, 41, 53, 54, 55, 56, 63, 64, 65, 69, 75, 76, 77, 85, 88, 89, 90, 91, 92,
    93, 129, 130, 131, 138, 140, 141, 145, 148, 150, 151, 152, 157, 169, 178, 190, 191, 192, 193, 194, 195, 196,
    197, 198, 199, 201, 205, 207, 211, 214, 215, 216, 219, 224, 225, 226, 231, 232, 233, 237, 238, 243, 244, 245,
    246, 251, 256, 257, 263, 298
};

static const MenuKacamata[] =
{
    19006, 19007, 19008, 19009, 19010, 19011, 19012, 19013, 19014, 19015, 19016, 19017, 19018, 19019, 19020, 19021, 19022,
    19023, 19024, 19025, 19026, 19027, 19028, 19029, 19030, 19031, 19032, 19033, 19034, 19035
};

static const MenuTas[] =
{
    19424, 19274, 19518, 19077, 19517, 19317, 19318, 19319, 19520, 1550, 19592, 19621, 19622, 19623, 19624, 19625, 19626,
    19555, 19556, 19469, 19085, 19559, 19904, 19942, 19944, 11745, 19773, 18639, 18640, 18641, 18635, 18633, 3028, 11745, 19142
};

static const MenuTopi[] =
{
    11704, 19472, 18974, 19163, 19064, 19160, 19352, 19528, 19330, 19331, 18921, 18922, 18923, 18924, 18925, 18926, 18927,
    18928, 18929, 18930, 18931, 18932, 18933, 18934, 18935, 18939, 18940, 18941, 18942, 18943, 18944, 18945, 18946, 18947,
    18948, 18949, 18950, 18951, 18953, 18954, 18960, 18961, 19098, 19096, 18964, 18967, 18968, 18969, 19106, 19113, 19114,
    19115, 18970, 18638, 19553, 19558, 19554, 18971, 18972, 18973, 19101, 19116, 19117, 19118, 19119, 19120, 18952, 18645
};

static const MenuAksesoris[] =
{
    19801, 18891, 18892, 18893, 18894, 18895, 18896, 18897, 18898, 18899, 18900, 18901, 18902, 18903, 18904, 18905, 18906,
    18907, 18908, 18909, 18910, 18911, 18912, 18913, 18914, 18915, 18916, 18917, 18918, 18919, 18920, 19036, 19037, 19038,
    19557, 19039, 19040, 19041, 19042, 19043, 19044, 19045, 19046, 19047
};


public OnCancelDynamicTextDraw(playerid)
{
    return 0;
}

public OnClickDynamicPlayerTextDraw(playerid, PlayerText:textid)
{
    //vehicle
    if(textid == RadialMenu2[playerid][0])//engine
    {
        callcmd::engine(playerid, "");
        //callcmd::light(playerid, "");
    }
    if(textid == RadialMenu2[playerid][2])//lock
    {
        callcmd::lock(playerid, "");
    }
    if(textid == RadialMenu2[playerid][14])//hood
    {
        callcmd::hood(playerid, "");
    }
    if(textid == RadialMenu2[playerid][21])//trunk
    {
        callcmd::trunk(playerid, "");
    }
    if(textid == RadialMenu2[playerid][27])//back radial awal
    {
        HideRadialVehicle(playerid);
        SetTimerEx("ShowPanel", 300, false, "d", playerid);
    }

    //new radial td
    if(textid == RadialTD[playerid][0])//klik dokumen
    {
        new str[400];
        strcat(str, ""WHITE"Surat Izin Mengemudi\n");
        strcat(str, ""GREY"Perlihatkan SIM\n");
        strcat(str, ""WHITE"Lihat KTP\n");
        strcat(str, ""GREY"Lihat BPJS\n");
        strcat(str, ""WHITE"Lihat SKS\n");
        strcat(str, ""GREY"Lihat SKCK\n");
        strcat(str, ""GREY"Perlihatkan BPJS\n");
        strcat(str, ""WHITE"Perlihatkan SKS\n");
        strcat(str, ""GREY"Perlihatkan KTP\n");
        strcat(str, ""WHITE"Perlihatkan SKCK\n");
        // strcat(str, ""GREY"Kepemilikaan Properti\n");
        strcat(str, ""WHITE"Kepemilikan Kendaraan\n");
        Dialog_Show(playerid, DIALOG_DOCMNT, DIALOG_STYLE_TABLIST, "{2c3e50}"SERVER_NAME""WHITE" - Menu Data Idetitas",str, "Select", "Close");
        CancelSelectTextDraw(playerid);
        HideRadial(playerid);
        ShowHbeAll(playerid);
    }
    if(textid == RadialTD[playerid][2])//klik vehicle
    {
        HideRadial(playerid);
        SetTimerEx("ShowVehicle", 300, false, "d", playerid);
    }
    if(textid == RadialTD[playerid][19])//klik inventory
    {
        SetTimerEx("ShowInven", 300, false, "d", playerid);
        HideAllHbe(playerid);
        HideRadial(playerid);
    }
    if(textid == RadialTD[playerid][21])//klik handphone
    {
        SetTimerEx("ShowHanphone", 300, false, "d", playerid);
        HideAllHbe(playerid);
        HideRadial(playerid);
    }
    if(textid == RadialTD[playerid][23])//klik actions
    {
        if(pData[playerid][pFaction] > 0)
        {
            Dialog_Show(playerid, DIALOG_ACTIONLIST, DIALOG_STYLE_LIST, "{2c3e50}Nexus {ffffff}- Action Menu", "Emote\nFaction", "Pilih", "Batal");
        }
        else if(pData[playerid][pFamily] > -1)
        {
            Dialog_Show(playerid, DIALOG_ACTIONLIST, DIALOG_STYLE_LIST, "{2c3e50}Nexus {ffffff}- Action Menu", "Emote\nFaction", "Pilih", "Batal");
        }
        else return Dialog_Show(playerid, DIALOG_ACTIONLIST, DIALOG_STYLE_LIST, "{2c3e50}Nexus {ffffff}- Action Menu", "Emote", "Pilih", "Batal");
        HideRadial(playerid);
        CancelSelectTextDraw(playerid);
        ShowHbeAll(playerid);
    }
    if(textid == RadialTD[playerid][40])//klik invoice
    {
        ShowHbeAll(playerid);
        HideRadial(playerid);
        CancelSelectTextDraw(playerid);
        new invStr[500];
        new count = 0;

        strcat(invStr, "Reason\tAmmount\tDate\tInvoice By\n");
        for (new i = 0; i < MAX_PLAYER_INVOICES; i ++)
        {
            if (InvoiceData[playerid][i][invoiceExists])
            {
                count ++;
                if(i % 2 == 0) strcat(invStr, sprintf(""GREY_E"%s\t"GREY_E"%s\t"GREY_E"%s\t"GREY_E"%s\n", InvoiceData[playerid][i][invoiceReason], FormatNumber(InvoiceData[playerid][i][invoiceFee]), InvoiceData[playerid][i][invoiceDate], GetSQLName(InvoiceData[playerid][i][invoiceBy])));
                else strcat(invStr, sprintf(""WHITE"%s\t"WHITE"%s\t"WHITE"%s\t"WHITE"%s\n", InvoiceData[playerid][i][invoiceReason], FormatNumber(InvoiceData[playerid][i][invoiceFee]), InvoiceData[playerid][i][invoiceDate], GetSQLName(InvoiceData[playerid][i][invoiceBy])));
            }
        }
        if(count == 0) return ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""LIGHTBLUE"Nexus"WHITE" - Invoice List", "There are no invoices to pay.", "Pay", "Close");
        else return Dialog_Show(playerid, DIALOG_INVOICE, DIALOG_STYLE_TABLIST_HEADERS, ""LIGHTBLUE"Nexus"WHITE" - Invoice List", invStr, "Pay", "Close");
    }
    if(textid == RadialTD[playerid][41])//klik toys
    {
        Dialog_Show(playerid, D_FASHION, DIALOG_STYLE_LIST, ""LIGHT_BLUE""SERVER_NAME""WHITE" - Edit Toys", "{FFFFFF}Hat/Helmet\n{BABABA}Kacamata\n{FFFFFF}Aksesoris\n{BABABA}Tas/Koper", "Pilih", "Batal");
        HideRadial(playerid);
        CancelSelectTextDraw(playerid);
    }
    if(textid == RadialTD[playerid][52])//klik exit
    {
        HideRadial(playerid);
        CancelSelectTextDraw(playerid);
        ShowHbeAll(playerid);
    }

    //NPCDIALOG
    if(textid == NpcDialogPixel[playerid][7])//Ys
    {
        //recyle
        if(IsPlayerInRangeOfPoint(playerid, 2.5, -1485.6719, 2594.7810, 28.90155))
        {
            ShowDiplay(playerid, "Recycle", "You have joined Recycle beep.", 4);
            if(pData[playerid][pDutyBox] == 1) return ErrorMsg(playerid, "you have worked beep");
            pData[playerid][pDutyBox] = 1;
            RandomBox(playerid);
            SetPlayerSkin(playerid, 16);
            SetTimerEx("CloseTalkingNpc", 3000, false, "dd", playerid);
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Thank you for wanting to work, have a good job beep.")); //talking sih npc
        }
        //milk
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, -354.0108,-1058.6599,59.8825))
        {
            ShowDiplay(playerid, "Milk Squeezer", "You have joined Milk Squeezer", 4);
            if(pData[playerid][pDutyMilk] == 1) return ErrorMsg(playerid, "You have accepted work from Mr. Adam");
            pData[playerid][pDutyMilk] = 1;
            SetPlayerSkin(playerid, 16);
            SetTimerEx("CloseTalkingNpc", 3000, false, "dd", playerid);
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Thank you for wanting to be my employee, happy work")); //talking sih npc
        }
        //Miner
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, 638.8296,851.9008,-42.9609))
        {
            ShowDiplay(playerid, "Miner", "You have joined Miner", 4);
            if(pData[playerid][pDutyMiner] == 1) return ErrorMsg(playerid, "You have accepted work from Drem Joh");
            pData[playerid][pDutyMiner] = 1;
            SetPlayerSkin(playerid, 16);
            SetTimerEx("CloseTalkingNpc", 3000, false, "dd", playerid);
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Thank you for wanting to be my employee, happy work")); //talking sih npc
        }
        //Tailor
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, 1938.33, -2111.35, 1017.69))
        {
            ShowDiplay(playerid, "Tailor", "You have joined Tailor", 4);
            if(pData[playerid][pDutyTailor] == 1) return ErrorMsg(playerid, "You have accepted work from Andres");
            pData[playerid][pDutyTailor] = 1;
            SetPlayerSkin(playerid, 16);
            SetTimerEx("CloseTalkingNpc", 3000, false, "dd", playerid);
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Thank you for wanting to be my employee, happy work")); //talking sih npc
        }
        //MulitPLN
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, -2521.2703,-624.9352,132.7835))
        {
            new string[1000];
            ShowDiplay(playerid, "Electrician", "You have joined Electrician", 4);
            if(pData[playerid][pDutyPLN] == 1) return ErrorMsg(playerid, "You have accepted work from Gung");
            pData[playerid][pDutyPLN] = 1;
            format(string, sizeof(string), "Create a new group\nInvite player to group\nKick member from group\nJoin Group\nLeave Group\nStart Job\nTake Vehicle");
            Dialog_Show(playerid, ElectricianJobs, DIALOG_STYLE_LIST, "{FFFFFF}Nexus - Electrician Jobs", string, "Select", "Back");
            SetTimerEx("CloseTalkingNpc", 3000, false, "dd", playerid);
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Thank you for wanting to be my employee, happy work")); //talking sih npc
        }
        //Minyak
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, 253.6719,1452.0332,10.5859))
        {
            ShowDiplay(playerid, "Oil Man", "You have joined Oil Man", 4);
            if(pData[playerid][pDutyMinyak] == 1) return ErrorMsg(playerid, "You have accepted work from Jack");
            pData[playerid][pDutyMinyak] = 1;
            SetPlayerSkin(playerid, 16);
            SetTimerEx("CloseTalkingNpc", 3000, false, "dd", playerid);
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Thank you for wanting to be my employee, happy work")); //talking sih npc
        }
        //LumberJACK
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, -551.8381,-194.0352,78.4063))
        {
            ShowDiplay(playerid, "LumberJack", "You have joined LumberJack", 4);
            if(pData[playerid][pDutyLumberJack] == 1) return ErrorMsg(playerid, "You have accepted work from Embas");
            pData[playerid][pDutyLumberJack] = 1;
            SetPlayerSkin(playerid, 16);
            SetTimerEx("CloseTalkingNpc", 3000, false, "dd", playerid);
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Thank you for wanting to be my employee, happy work")); //talking sih npc
        }
        //FARMER
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, -382.5040,-1430.7963,25.7266))
        {
            ShowDiplay(playerid, "Farmer", "You have joined Farmer", 4);
            if(pData[playerid][pDutyFarmer] == 1) return ErrorMsg(playerid, "You have accepted work from Jogn");
            pData[playerid][pDutyFarmer] = 1;
            SetPlayerSkin(playerid, 34);
            SetTimerEx("CloseTalkingNpc", 3000, false, "dd", playerid);
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Thank you for wanting to be my employee, happy work")); //talking sih npc
        }
    }

    if(textid == NpcDialogPixel[playerid][8])//no
    {
        //recyle
        if(IsPlayerInRangeOfPoint(playerid, 2.5, -1485.6719, 2594.7810, 28.9015))
        {
            ShowDiplay(playerid, "Recycle", "You exit the Recycle beep.", 4);
            pData[playerid][pDutyBox] = 0;
            RemoveLabel(playerid);
            SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
            SetTimerEx("CloseTalkingNpc", 3000, false, "dd", playerid);
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("beep beep, have a nice day")); //talking sih npc
        }
        //Milk
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, -354.0108,-1058.6599,59.8825))
        {
            ShowDiplay(playerid, "Milk Squeezer", "You exit the Milk Squeezer", 4);
            pData[playerid][pDutyMilk] = 0;
            SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
            SetTimerEx("CloseTalkingNpc", 3000, false, "dd", playerid);
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Well, if that's your choice, have a good day")); //talking sih npc
        }
        //Miner
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, 638.8296,851.9008,-42.9609))
        {
            ShowDiplay(playerid, "Miner", "You exit the Miner", 4);
            pData[playerid][pDutyMiner] = 0;
            SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
            SetTimerEx("CloseTalkingNpc", 3000, false, "dd", playerid);
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Well, if that's your choice, have a good day")); //talking sih npc
        }
        //Tailor
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, 1938.33, -2111.35, 1017.69))
        {
            ShowDiplay(playerid, "Tailor", "You exit the Tailor", 4);
            pData[playerid][pDutyTailor] = 0;
            SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
            SetTimerEx("CloseTalkingNpc", 3000, false, "dd", playerid);
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Well, if that's your choice, have a good day")); //talking sih npc
        }
        //MulitPLN
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, -2521.2703,-624.9352,132.7835))
        {
            new string[1000];
            ShowDiplay(playerid, "Electrician", "You exit the Electrician", 4);
            pData[playerid][pDutyPLN] = 0;
            format(string, sizeof(string), "Create a new group\nInvite player to group\nKick member from group\nJoin Group\nLeave Group\nStop Job");
            Dialog_Show(playerid, ElectricianJobs, DIALOG_STYLE_LIST, "{FFFFFF}Nexus - Electrician Jobs", string, "Select", "Back");
            SetTimerEx("CloseTalkingNpc", 3000, false, "dd", playerid);
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Well, if that's your choice, have a good day")); //talking sih npc
        }
        //Minyak
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, 253.6719,1452.0332,10.5859))
        {
            ShowDiplay(playerid, "Oil Man", "You exit the Oil Man", 4);
            pData[playerid][pDutyMinyak] = 0;
            SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
            SetTimerEx("CloseTalkingNpc", 3000, false, "dd", playerid);
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Well, if that's your choice, have a good day")); //talking sih npc
        }
        //LumberJack
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, -551.8381,-194.0352,78.4063))
        {
            ShowDiplay(playerid, "LumberJack", "You exit the LumberJack", 4);
            pData[playerid][pDutyLumberJack] = 0;
            SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
            SetTimerEx("CloseTalkingNpc", 3000, false, "dd", playerid);
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Well, if that's your choice, have a good day")); //talking sih npc
        }
        //Farmer
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, -382.5040,-1430.7963,25.7266))
        {
            ShowDiplay(playerid, "Farmer", "You exit the Farmer", 4);
            pData[playerid][pDutyFarmer] = 0;
            SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
            SetTimerEx("CloseTalkingNpc", 3000, false, "dd", playerid);
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Well, if that's your choice, have a good day")); //talking sih npc
        }
    }

    //NPCDIALOG 2
    if(textid == NPCDIALOG2[playerid][7])//button 1
    {
        //BUS DRIVER A
        if(IsPlayerInRangeOfPoint(playerid, 3, 2131.2510,-2170.4121,13.6303))
        {
            if(pData[playerid][pDutyBus] == 1) return ErrorMsg(playerid, "You have accepted work from Albert");
            ShowDiplay(playerid, "Bus Driver", "You have joined Bus Driver Rute A.", 4);
            SetTimerEx("RuteA", 3000, false, "dd", playerid);
            SetTimerEx("CloseTalkingNpc", 3000, false, "dd", playerid);
            PlayerTextDrawSetString(playerid, NPCDIALOG2[playerid][19], sprintf("Well, if that's your choice, have a good day")); //talking sih npc
        }
    }

    if(textid == NPCDIALOG2[playerid][8])//button 2
    {
        //BUS DRIVER B
        if(IsPlayerInRangeOfPoint(playerid, 3, 2131.2510,-2170.4121,13.6303))
        {
            if(pData[playerid][pDutyBus] == 1) return ErrorMsg(playerid, "You have accepted work from Albert");
            ShowDiplay(playerid, "Bus Driver", "You have joined Bus Driver Rute B.", 4);
            SetTimerEx("RuteB", 3000, false, "dd", playerid);
            SetTimerEx("CloseTalkingNpc", 3000, false, "dd", playerid);
            PlayerTextDrawSetString(playerid, NPCDIALOG2[playerid][19], sprintf("Well, if that's your choice, have a good day")); //talking sih npc
        }
    }

    if(textid == NPCDIALOG2[playerid][22])//button 3
    {
        //BUS DRIVER C
        if(IsPlayerInRangeOfPoint(playerid, 3, 2131.2510,-2170.4121,13.6303))
        {
            if(pData[playerid][pDutyBus] == 1) return ErrorMsg(playerid, "You have accepted work from Albert");
            ShowDiplay(playerid, "Bus Driver", "You have joined Bus Driver Rute C.", 4);
            SetTimerEx("RuteC", 3000, false, "dd", playerid);
            SetTimerEx("CloseTalkingNpc", 3000, false, "dd", playerid);
            PlayerTextDrawSetString(playerid, NPCDIALOG2[playerid][19], sprintf("Well, if that's your choice, have a good day")); //talking sih npc
        }
    }

    if(textid == NPCDIALOG2[playerid][23])//button 4
    {
        //BUS DRIVE CANCEL
        if(IsPlayerInRangeOfPoint(playerid, 2.5, 2131.2510,-2170.4121,13.6303))
        {
            ShowDiplay(playerid, "Bus Driver", "You exit the Bus Driver.", 4);
            pData[playerid][pDutyBus] = 0;
            SetTimerEx("CloseTalkingNpc", 3000, false, "dd", playerid);
            PlayerTextDrawSetString(playerid, NPCDIALOG2[playerid][19], sprintf("Well, if that's your choice, have a good day")); //talking sih npc
        }
    }

    //REGISTER
    if(textid == RegisterPixel[playerid][26])
    {
        if(pData[playerid][pMasukinNama] == 0) return ErrorMsg(playerid, "You have not entered a character name");
        if(pData[playerid][pAge] == 0) return ErrorMsg(playerid, "You have not entered your date of birth");
        if(pData[playerid][pTinggi] == 0) return ErrorMsg(playerid, "You have not entered your height");
        if(pData[playerid][pBerat] == 0) return ErrorMsg(playerid, "You have not entered your weight");
        if(pData[playerid][pGender] < 1) return ErrorMsg(playerid, "You haven't chosen a gender yet");
        if(pData[playerid][pAge] == 0) return ErrorMsg(playerid, "You have not entered your date of birth");
        if(pData[playerid][pAccent1] == -1) return ErrorMsg(playerid, "You have not entered Country of Origin");
        {

            forex(i, 55)
            {
                PlayerTextDrawHide(playerid, RegisterPixel[playerid][i]);
            }
            Inventory_Add(playerid, "Backpack", 3026, 1);
            pilihanspawn(playerid);
            if(pData[playerid][pGender] == 1)
            {
                pData[playerid][pSkin] = 59;
                pData[playerid][pGender] = 1;
                PlayerPlaySound(playerid, 1063, 0.0, 0.0, 0.0);
                SetPlayerSkin(playerid,pData[playerid][pSkin]);
                // InfoMsg(playerid, "Please read this first to start roleplaying");
            }
            else
            {
                pData[playerid][pSkin] = 41;
                pData[playerid][pGender] = 2;
                PlayerPlaySound(playerid, 1063, 0.0, 0.0, 0.0);
                SetPlayerSkin(playerid,pData[playerid][pSkin]);
                // InfoMsg(playerid, "Please read this first to start roleplaying");
            }
        }
    }
    if(textid == RegisterPixel[playerid][27])
    {
        forex(i, 55)
        {
            PlayerTextDrawHide(playerid, RegisterPixel[playerid][i]);
        }
        ShowCharter(playerid);
    }
    if(textid == RegisterPixel[playerid][17])
    {
        PlayerTextDrawHide(playerid, RegisterPixel[playerid][17]);
        PlayerTextDrawColor(playerid, RegisterPixel[playerid][17], 461004191);
        PlayerTextDrawShow(playerid, RegisterPixel[playerid][17]);
        PlayerTextDrawHide(playerid, RegisterPixel[playerid][18]);
        PlayerTextDrawColor(playerid, RegisterPixel[playerid][18], -125);
        PlayerTextDrawShow(playerid, RegisterPixel[playerid][18]);
        pData[playerid][pGender] = 1;
    }
    if(textid == RegisterPixel[playerid][18])
    {
        PlayerTextDrawHide(playerid, RegisterPixel[playerid][17]);
        PlayerTextDrawColor(playerid, RegisterPixel[playerid][17], -125);
        PlayerTextDrawShow(playerid, RegisterPixel[playerid][17]);
        PlayerTextDrawHide(playerid, RegisterPixel[playerid][18]);
        PlayerTextDrawColor(playerid, RegisterPixel[playerid][18], 461004191);
        PlayerTextDrawShow(playerid, RegisterPixel[playerid][18]);
        pData[playerid][pGender] = 2;
    }
    if(textid == RegisterPixel[playerid][21])
    {
        if(pData[playerid][IsLoggedIn] == true){
            pData[playerid][pMasukinNama] = 1;
            new AtmInfo[256];
            format(AtmInfo,1000,"%s", pData[playerid][pName]);
            PlayerTextDrawSetString(playerid, RegisterPixel[playerid][28], AtmInfo);
        }
        else
        {
            ShowPlayerDialog(playerid, DIALOG_MAKE_CHAR, DIALOG_STYLE_INPUT, "Create Character", "Insert your new Character Name\n\nExample: Lival_Johnson, Roy_Phillips, Elena_Ana, etc.", "Create", "Back");
        }
    }
    if(textid == RegisterPixel[playerid][25])
    {
        ShowPlayerDialog(playerid, DIALOG_AGE, DIALOG_STYLE_INPUT, "Date of birth", "Enter your date of birth (Day/Month/Year): 15/04/1998", "Pilih", "Batal");
    }
    if(textid == RegisterPixel[playerid][22])
    {
        ShowPlayerDialog(playerid, DIALOG_TINGGI, DIALOG_STYLE_INPUT, "Nexus - {ffffff}Height", "Enter a minimum height of 110 cm and a maximum of 200 cm", "Oke", "Batal");
    }
    if(textid == RegisterPixel[playerid][23])
    {
        ShowPlayerDialog(playerid, DIALOG_BERAT, DIALOG_STYLE_INPUT, "Nexus - {ffffff}Weight", "Enter a minimum body weight of 40 kg and a maximum of 150 kg", "Oke", "Batal");
    }
    if(textid == RegisterPixel[playerid][24])
    {
        ShowPlayerDialog(playerid, DIALOG_ORIGIN, DIALOG_STYLE_LIST, "Nexus  - {ffffff}Origin", "United States Of America\nSingapore\nIndonesia\nAfganistan\nAlbania\nPakistan\nPhillpines\nRussian\nQatar\nSpanish\nArgentina\nArabic\nAustralia\nBangladesh\nBrazil\nBulgaria\nCanada\nChina\nColombia\nCongo\nDenmark\nItalian\nGermany\nHongKong\nIndia\nIran\nIraq\nJamaica\nJapan\nKorea\nMexico", "Oke", "Batal");
        new AtmInfo[128];
        format(AtmInfo,1000,"%s", GetPlayerAccent(playerid));
        PlayerTextDrawSetString(playerid, RegisterPixel[playerid][31], AtmInfo);
    }

    //KICKTD
    if(textid == KickPlayerRules[playerid][18])
    {
        KickEx(playerid);
    }

    //Fleeca
    if(textid == FleecaBigGrand[playerid][57])//depo
    {
        PlayerPlaySound(playerid, 17001, 0.0, 0.0, 0.0);
        new mstr[512];
        format(mstr, sizeof(mstr), "Type in the amount you want to deposit below:");
        ShowPlayerDialog(playerid, DIALOG_BANKDEPOSIT, DIALOG_STYLE_INPUT, ""LB_E"Fleeca Bank", mstr, "Deposit", "Cancel");
    }
    if(textid == FleecaBigGrand[playerid][58])//withdraw
    {
        PlayerPlaySound(playerid, 17001, 0.0, 0.0, 0.0);
        ShowPlayerDialog(playerid, DIALOG_ATMWITHDRAW, DIALOG_STYLE_LIST, "Type in the amount you want to withdraw below", "$50\n$200\n$500\n$1.000\n$5.000", "Withdraw", "Cancel");
    }
    if(textid == FleecaBigGrand[playerid][59])//input tf
    {
        PlayerPlaySound(playerid, 17001, 0.0, 0.0, 0.0);
        ShowPlayerDialog(playerid, DIALOG_BANKREKENING, DIALOG_STYLE_INPUT, ""LB_E"Fleeca Bank", "Enter the amount you want to send:", "Transfer", "Cancel");
    }
    if(textid == FleecaBigGrand[playerid][79])//Paycheck
    {
        PlayerPlaySound(playerid, 17001, 0.0, 0.0, 0.0);
        DisplayPaycheck(playerid);
   }
    if(textid == FleecaBigGrand[playerid][73])//close
    {
        PlayerPlaySound(playerid, 17001, 0.0, 0.0, 0.0);
        for(new i = 0; i < 94; i++)
        {
            PlayerTextDrawHide(playerid, FleecaBigGrand[playerid][i]);
        }
        ShowHbeAll(playerid);
        CancelSelectTextDraw(playerid);
    }

    //ATM SYSTEM
    if(textid == ATMGrand[playerid][78])//depo
    {
        PlayerPlaySound(playerid, 17001, 0.0, 0.0, 0.0);
        new mstr[512];
        format(mstr, sizeof(mstr), "Type in the amount you want to deposit below:");
        ShowPlayerDialog(playerid, DIALOG_BANKDEPOSIT, DIALOG_STYLE_INPUT, ""LB_E"Visa Bank", mstr, "Deposit", "Cancel");
    }
    if(textid == ATMGrand[playerid][76])//withdraw
    {
        PlayerPlaySound(playerid, 17001, 0.0, 0.0, 0.0);
        ShowPlayerDialog(playerid, DIALOG_ATMWITHDRAW, DIALOG_STYLE_LIST, "Type in the amount you want to withdraw below", "$50\n$200\n$500\n$1.000\n$5.000", "Withdraw", "Cancel");
    }
    if(textid == ATMGrand[playerid][77])//input tf
    {
        PlayerPlaySound(playerid, 17001, 0.0, 0.0, 0.0);
        ShowPlayerDialog(playerid, DIALOG_BANKREKENING, DIALOG_STYLE_INPUT, ""LB_E"Visa Bank", "Enter the amount you want to send:", "Transfer", "Cancel");
    }
    if(textid == ATMGrand[playerid][79])//Paycheck
    {
        PlayerPlaySound(playerid, 17001, 0.0, 0.0, 0.0);
        DisplayPaycheck(playerid);
   }
    if(textid == ATMGrand[playerid][86])//close
    {
        PlayerPlaySound(playerid, 17001, 0.0, 0.0, 0.0);
        for(new i = 0; i < 88; i++)
        {
            PlayerTextDrawHide(playerid, ATMGrand[playerid][i]);
        }
        ShowHbeAll(playerid);
        CancelSelectTextDraw(playerid);
    }

    //dealer
    if(textid == VEHCILEBUY[playerid][9]) //CLOSE
    {
        ViewDealer[playerid] = 0;
        ShowPlayerDealer(playerid, false);

        DestroyVehicle(ViewingMicksCarID[playerid]);

        ViewingMicksCar[playerid] = -1;
        ViewingMicksCarID[playerid] = INVALID_VEHICLE_ID;

        SetCameraBehindPlayer(playerid);
        TogglePlayerControllable(playerid, 1);
    }

    if(textid ==  VEHCILEBUY[playerid][12]) //BUY VEHCILE
    {
        new count = 0, limit = MAX_PLAYER_VEHICLE + GetPlayerMaxVehicle(playerid);
        foreach(new ii : PVehicles)
        {
            if(pvData[ii][cOwner] == pData[playerid][pID])
            count++;
        }
        if(count >= limit)
        {
            ErrorMsg(playerid, "Your vehicle slot is full, please sell some of your vehicles first!");
            return 1;
        }

        if(MicksVehicleData[ViewingMicksCar[playerid]][1] > GetMoney(playerid)) return ErrorMsg(playerid, "You don't have enough money to buy this vehicle");
        new arrayPos = ViewingMicksCar[playerid];

        TakeMoney(playerid, MicksVehicleData[arrayPos][1], sprintf("Buying a car: %s from a dealer", GetVehicleModelName(MicksVehicleData[arrayPos][0])));

        if(ViewingMicksCarID[playerid] != INVALID_VEHICLE_ID)
            DestroyVehicle(ViewingMicksCarID[playerid]), ViewingMicksCarID[playerid] = INVALID_VEHICLE_ID;

        SetCameraBehindPlayer(playerid);
        TogglePlayerControllable(playerid, 1);
        SetPlayerPos(playerid, 1715.7498,-1110.1865,23.7141);
        new cQuery[1024], Float:x,Float:y,Float:z, Float:a;
        x = 1715.7498;
        y = -1110.1865;
        z = 23.7141;
        a = 270.1520;
        mysql_format(g_SQL, cQuery, sizeof(cQuery), "INSERT INTO `vehicle` (`owner`, `model`, `color1`, `color2`, `price`, `x`, `y`, `z`, `a`) VALUES (%d, %d, %d, %d, %d, '%f', '%f', '%f', '%f')", pData[playerid][pID], MicksVehicleData[arrayPos][0], RandomEx(1, 100), RandomEx(1, 100), MicksVehicleData[arrayPos][1], x, y, z, a);
        mysql_tquery(g_SQL, cQuery, "OnVehBuyPV", "ddddddffff", playerid, pData[playerid][pID], MicksVehicleData[arrayPos][0], RandomEx(1, 100), RandomEx(1, 100), MicksVehicleData[arrayPos][1], x, y, z, a);
        PutPlayerInVehicle(playerid, MicksVehicleData[arrayPos][0], 0);
        DeletePVar(playerid, "ViewingStock");
        ViewingMicksCar[playerid] = -1;
        ViewingMicksCarID[playerid] = -1;
        ShowPlayerDealer(playerid, false);
    }

    if(textid == VEHCILEBUY[playerid][18]) //KANAN VEHICLE
    {
        DestroyVehicle(ViewingMicksCarID[playerid]);
        ViewingMicksCarID[playerid] = INVALID_VEHICLE_ID;

        ViewingMicksCar[playerid] ++;
        if(ViewingMicksCar[playerid] >= sizeof(MicksVehicleData))
        {
            ViewingMicksCar[playerid] = 0;
        }

        ViewingMicksCarID[playerid] = CreateVehicle(MicksVehicleData[ViewingMicksCar[playerid]][0], 1728.3624,-1126.5073,28.0204,129.3938, 0, 0, 60000); //CarSelection

        static cstr[500];
        format(cstr, sizeof(cstr), sprintf("~y~%s - ~g~$%d", GetVehicleModelName(MicksVehicleData[ViewingMicksCar[playerid]][0]), MicksVehicleData[ViewingMicksCar[playerid]][1]));
        PlayerTextDrawSetString(playerid, VEHCILEBUY[playerid][24], cstr);
        PlayerTextDrawSetString(playerid, VEHCILEBUY[playerid][23], sprintf("~p~%.2f~y~ KG", GetVehicleMaxKillo(GetVehicleModel(ViewingMicksCarID[playerid]))));

    }

    if(textid == VEHCILEBUY[playerid][19]) //KIRI VEHICLLE
    {
        if(ViewingMicksCarID[playerid] != INVALID_VEHICLE_ID)
            DestroyVehicle(ViewingMicksCarID[playerid]), ViewingMicksCarID[playerid] = INVALID_VEHICLE_ID;

        ViewingMicksCar[playerid] -= 1;
        if(ViewingMicksCar[playerid] < 0)
        {
            ViewingMicksCar[playerid] = 0;
        }

        ViewingMicksCarID[playerid] = CreateVehicle(MicksVehicleData[ViewingMicksCar[playerid]][0], 1728.3624,-1126.5073,28.0204,129.3938, 0, 0, 60000); //CarSelection

        static cstr[500];
        format(cstr, sizeof(cstr), sprintf("~y~%s - ~g~$%d", GetVehicleModelName(MicksVehicleData[ViewingMicksCar[playerid]][0]), MicksVehicleData[ViewingMicksCar[playerid]][1]));
        PlayerTextDrawSetString(playerid, VEHCILEBUY[playerid][24], cstr);
        PlayerTextDrawSetString(playerid, VEHCILEBUY[playerid][23], sprintf("~p~%.2f~y~ KG", GetVehicleMaxKillo(GetVehicleModel(ViewingMicksCarID[playerid]))));
    }

    //Tempat Spawn
    if(textid == CroireSpawn[playerid][28])
	{ //last spawn
        if(gettime() < AccountData[playerid][LastSpawn]) return InfoMsg(playerid, "Tunggu beberapa saat untuk last spawn!");
        if(AccountData[playerid][pPosX] == 0.0 && AccountData[playerid][pPosY] == 0.0 && AccountData[playerid][pPosZ] == 0.0) return InfoMsg(playerid, "Pilih tempat spawn lainnya!");
        forex(i, 42) PlayerTextDrawHide(playerid, CroireSpawn[playerid][i]);
        CancelSelectTextDraw(playerid);
		
        SetPlayerPos(playerid, AccountData[playerid][pPosX], AccountData[playerid][pPosY], AccountData[playerid][pPosZ]);
	    SetPlayerFacingAngle(playerid, AccountData[playerid][pPosA]);
	    SetPlayerInterior(playerid, AccountData[playerid][pInt]);
	    SetPlayerVirtualWorld(playerid, AccountData[playerid][pWorld]);
    }
    if (textid == CroireSpawn[playerid][24])  // House Spawn
    {
        {
            forex(i, 42) PlayerTextDrawHide(playerid, CroireSpawn[playerid][i]);
            CancelSelectTextDraw(playerid);

            pData[playerid][PilihSpawn] = 3;
            CancelSelectTextDraw(playerid);
            if(GetOwnedHouses(playerid) < 1)
            {
                ErrorMsg(playerid, "Kamu tidak memiliki rumah!");
                pilihanspawn(playerid);
            }
            else
            {
                foreach(new hid : Houses)
                {
                    if(hData[hid][hOwnerID] == pData[playerid][pID])
                    {
                        if(GetOwnedHouses(playerid) > 1)
                        {
                            new rawr, _tmpstring[128], count = GetOwnedHouses(playerid), CMDSString[1024];
                            CMDSString = "";
                            new lock[128];
                            Loop(itt, (count + 1), 1)
                            {
                                rawr = ReturnPlayerHousesID(playerid, itt);
                                if(hData[rawr][hLocked] == 1)
                                {
                                    lock = "{FF0000}Dikunci";

                                }
                                else
                                {
                                    lock = "{00FF00}Dibuka";
                                }
                                if(itt == count)
                                {
                                    format(_tmpstring, sizeof(_tmpstring), "%d.%s(%s)\n", itt, hData[rawr][hAddress], lock);
                                }
                                else format(_tmpstring, sizeof(_tmpstring), "%d.%s(%s)\n", itt, hData[rawr][hAddress], lock);
                                strcat(CMDSString, _tmpstring);
                            }
                            ShowPlayerDialog(playerid, DIALOG_HOUSELIST, DIALOG_STYLE_LIST, ""SBLUE_E"Nexus"WHITE_E"- Pilih Lokasi Spawn", CMDSString, "Pilih", "Batal");
                        }
                        else
                        {
                            CancelSelectTextDraw(playerid);
                            forex(i, 42) PlayerTextDrawHide(playerid, CroireSpawn[playerid][i]);
                            if(hData[hid][hType] == 1)
                            {
                                SetPlayerPositionEx(playerid, hData[playerid][hExtposX], hData[playerid][hExtposY], hData[playerid][hExtposZ] +0.2);
                                Info(playerid, "You Lay Your Eggs In A Private Home");

                                SetPlayerVirtualWorld(playerid, 0);
                                pData[playerid][pInHouse] = hid;
                                SetPlayerInterior(playerid, hData[hid][hInt]);
                                SetPlayerWeather(playerid, 0);
                            }
                            else if(hData[hid][hType] == 2)
                            {
                                SetPlayerPositionEx(playerid, hData[playerid][hExtposX], hData[playerid][hExtposY], hData[playerid][hExtposZ] +0.2);

                                Info(playerid, "You Lay Your Eggs In A Private Home");

                                SetPlayerVirtualWorld(playerid, 0);
                                pData[playerid][pInHouse] = hid;
                                SetPlayerInterior(playerid, hData[hid][hInt]);
                                SetPlayerWeather(playerid, 0);
                            }
                            else if(hData[hid][hType] == 3)
                            {
                                SetPlayerPositionEx(playerid, hData[playerid][hExtposX], hData[playerid][hExtposY], hData[playerid][hExtposZ] +0.2);

                                Info(playerid, "You Lay Your Eggs In A Private Home");
                                SetPlayerVirtualWorld(playerid, 0);
                                pData[playerid][pInHouse] = hid;
                                SetPlayerInterior(playerid, hData[hid][hInt]);
                                SetPlayerWeather(playerid, 0);
                            }
                            else if(hData[hid][hType] == 4)
                            {
                                SetPlayerPositionEx(playerid, hData[playerid][hExtposX], hData[playerid][hExtposY], hData[playerid][hExtposZ] +0.2);

                                Info(playerid, "You Lay Your Eggs In A Private Home");
                                SetPlayerVirtualWorld(playerid, 0);
                                pData[playerid][pInHouse] = hid;
                                SetPlayerInterior(playerid, hData[hid][hInt]);
                                SetPlayerWeather(playerid, 0);
                            }
                            else if(hData[hid][hType] == 5)
                            {
                                SetPlayerPositionEx(playerid, hData[playerid][hExtposX], hData[playerid][hExtposY], hData[playerid][hExtposZ] +0.2);

                                Info(playerid, "You Lay Your Eggs In A Private Home");
                                SetPlayerVirtualWorld(playerid, 0);
                                pData[playerid][pInHouse] = hid;
                                SetPlayerInterior(playerid, hData[hid][hInt]);
                                SetPlayerWeather(playerid, 0);
                            }
                        }
                    }
                }
            }
        }
    }


    if(textid == CroireSpawn[playerid][23]) {  //carnaval
        forex(i, 42) PlayerTextDrawHide(playerid, CroireSpawn[playerid][i]);
        CancelSelectTextDraw(playerid);

		AccountData[playerid][pPosX] = 376.8560;
		AccountData[playerid][pPosY] = -2023.7041;
		AccountData[playerid][pPosZ] = 7.8301;
		AccountData[playerid][pPosA] = 0.0;
        SetPlayerInterior(playerid, 0);
        SetPlayerVirtualWorld(playerid, 0);
        AccountData[playerid][playerClickSpawn] = 1;
		SetPlayerPos(playerid, pData[playerid][pPosX], pData[playerid][pPosY], pData[playerid][pPosZ]);
		SetPlayerFacingAngle(playerid, pData[playerid][pPosA]);
    }

    if(textid == CroireSpawn[playerid][22]) { //bandara
    
        forex(i, 42) PlayerTextDrawHide(playerid, CroireSpawn[playerid][i]);
        CancelSelectTextDraw(playerid);

		AccountData[playerid][pPosX] = 1684.47;
		AccountData[playerid][pPosY] = -2242.21;
		AccountData[playerid][pPosZ] = 13.54;
		AccountData[playerid][pPosA] = 175.43;
        SetPlayerInterior(playerid, 0);
        SetPlayerVirtualWorld(playerid, 0);
        AccountData[playerid][playerClickSpawn] = 1;
        SetPlayerPos(playerid, pData[playerid][pPosX], pData[playerid][pPosY], pData[playerid][pPosZ]);
		SetPlayerFacingAngle(playerid, pData[playerid][pPosA]);
    }

    if(textid == CroireSpawn[playerid][25]) { //dermaga
    
        forex(i, 42) PlayerTextDrawHide(playerid, CroireSpawn[playerid][i]);
        CancelSelectTextDraw(playerid);
    
        AccountData[playerid][pPosX] = 2752.9951;
		AccountData[playerid][pPosY] = -2433.9668;
		AccountData[playerid][pPosZ] = 13.6484;
		AccountData[playerid][pPosA] = 85.07;
        SetPlayerInterior(playerid, 0);
        SetPlayerVirtualWorld(playerid, 0);
        AccountData[playerid][playerClickSpawn] = 1;
        SetPlayerPos(playerid, pData[playerid][pPosX], pData[playerid][pPosY], pData[playerid][pPosZ]);
		SetPlayerFacingAngle(playerid, pData[playerid][pPosA]);
    }

    if(textid == CroireSpawn[playerid][26]) { //motel
    
        forex(i, 42) PlayerTextDrawHide(playerid, CroireSpawn[playerid][i]);
        CancelSelectTextDraw(playerid);

		AccountData[playerid][pPosX] = 910.2739;
		AccountData[playerid][pPosY] = -1728.4115;
		AccountData[playerid][pPosZ] = 13.5469;
		AccountData[playerid][pPosA] = 0.0;
        SetPlayerInterior(playerid, 0);
        SetPlayerVirtualWorld(playerid, 0);
        AccountData[playerid][playerClickSpawn] = 1;
        SetPlayerPos(playerid, pData[playerid][pPosX], pData[playerid][pPosY], pData[playerid][pPosZ]);
		SetPlayerFacingAngle(playerid, pData[playerid][pPosA]);
    }
    
     if(textid == CroireSpawn[playerid][27]) { //stasiun kereta

        forex(i, 42) PlayerTextDrawHide(playerid, CroireSpawn[playerid][i]);
        CancelSelectTextDraw(playerid);
    
        AccountData[playerid][pPosX] = 1976.32;
		AccountData[playerid][pPosY] = -2032.77;
		AccountData[playerid][pPosZ] = 13.58;
		AccountData[playerid][pPosA] = 4.48;
        SetPlayerInterior(playerid, 0);
        SetPlayerVirtualWorld(playerid, 0);
        AccountData[playerid][playerClickSpawn] = 1;
        SetPlayerPos(playerid, pData[playerid][pPosX], pData[playerid][pPosY], pData[playerid][pPosZ]);
		SetPlayerFacingAngle(playerid, pData[playerid][pPosA]);
    }
    //=======[PHONE]========
    if(textid == PHONRBAR[playerid][30])//Close HP
    {
        HidephonemenuLockAll(playerid);
        CancelSelectTextDraw(playerid);
        if(IsPlayerInAnyVehicle(playerid))
        {
            RemovePlayerAttachedObject(playerid, 3);
        }
        else
        {
            SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
            ClearAnimations(playerid);
            RemovePlayerAttachedObject(playerid, 3);
        }
        ShowHbeAll(playerid);
    }

    if(textid == PHONRBAR[playerid][49])//Camera
    {
        callcmd::selfie(playerid, "");
    }

    if(textid == PHONRBAR[playerid][46])//Gojek
    {
        ShowHpMaxim(playerid);
    }
    if(textid == PHONRBAR[playerid][40])//Kontak
    {
        ShowHpKontak(playerid);
    }
    if(textid == PHONRBAR[playerid][41])//Airdrop
    {
        if(pData[playerid][pKuota] == 0)
        {
            return ErrorMsg(playerid, "Kouta Anda Habis");
        }

        new str[500], count = 0,String[500];
        String="";
        foreach(new i : Player) if(IsPlayerConnected(i) && NearPlayer(playerid, i, 5) &&i!= playerid)
            {
            format(str, sizeof(str), "Kantong - %s (%d)\n", pData[i][pName], i);
            strcat(String, str);
            SetPlayerListitemValue(playerid, count++, i);
        }
        if(!count) ErrorMsg(playerid, "Tidak ada player lain didekat mu!");
        else ShowPlayerDialog(playerid, DIALOG_AIRDROP, DIALOG_STYLE_LIST, ""SERVER_NAME" - AirDrop", String, "Pilih", "Tutup");

    }
    if(textid == PHONRBAR[playerid][39])//GPS
    {
        ShowPlayerDialog(playerid, DIALOG_GPS, DIALOG_STYLE_LIST, "GPS Menu", "Disable GPS\nGeneral GPS Govement\nPublic Location GPS\nJobs\nMarket Store "SERVER_NAME"\nWorkshop "SERVER_NAME"\nGarasi Kota "SERVER_NAME"", "Select", "Close");
    }
    if(textid == PHONRBAR[playerid][42])//Twitter
    {
        ShowHpX(playerid);
    }
    if(textid == PHONRBAR[playerid][44])//SMS
    {
        new mquery[500];
        mysql_format(g_SQL, mquery, sizeof(mquery), "SELECT * FROM sms WHERE TextTo = %i OR TextFrom = %i GROUP BY TextTo ORDER BY id ASC LIMIT 20 OFFSET 0", AccountData[playerid][pPhone], AccountData[playerid][pPhone]);
        mysql_pquery(g_SQL, mquery, "ShowSMSList", "i", playerid);
        // ShowPlayerDialog(playerid, DIALOG_WASSAP, DIALOG_STYLE_LIST, "Handphone - Message", "Shareloc\nKirim Pesan\nPesan Masuk", "Pilih", "Kembali");
    }
    if(textid == PHONRBAR[playerid][48]) // Settings
    {
        ShowHpStats(playerid);
    }
    if(textid == PHONRBAR[playerid][43]) // Public Service
    {
        new str[1500];
        format(str, 1500,
        "Pilihan\tKeteragan\t\t\n{FFFFFF}Panggilan Darutat\tUntuk melakukan Panggilan ke berbagai instansi kotaa\t\t\n{FFFFFF}Pekerjaan\tUntuk mengambil Pekerjaan (No Freelane)\t\t\n{FFFFFF}Settings\tUntuk Pengaturan Settings\t\t\n{FFFFFF}My House\tUntuk Membuka Pengaturan House");
        Dialog_Show(playerid, DIALOG_PUBLICSERVIC, DIALOG_STYLE_TABLIST_HEADERS, "{56A4E4}Nexus Roleplay {FFFFFF}- Public Service", str, "Pilih", "Batal");
    }
    if(textid == PHONRBAR[playerid][45])//spoty
    {
        ShowHpSpotify(playerid);
    }
    if(textid == PHONRBAR[playerid][47])//bri
    {
       ShowHpBank(playerid);
    }

    //stats phone
    if(textid == StatsPhone[playerid][30])//Close HP
    {
        HideHpStats(playerid);
    }

    //spotfy
    if(textid == SpotyfHp[playerid][44])//musik spoty
    {
        Dialog_Show(playerid, DIALOG_SPOTIFY, DIALOG_STYLE_LIST,"Spotify TOP Music","Offical Song\nSedih\nSenang\nHealing\nHampa\nSantai\nDJ Indo\nMusic 2020\nMusic 2021\nSpecial\nMasukan Nama Music\nStop Music","Pilih", "Batal");
    }
    if(textid == SpotyfHp[playerid][30])//close spoty
    {
        HideHpspotyf(playerid);
    }

    //call
    if(textid == PanggilanMasuk[playerid][48])
    {
        callcmd::ofhu(playerid, "");
    }
    if(textid == PanggilanMasuk[playerid][52])
    {
        callcmd::angkattelp(playerid, "");
    }
    if(textid == SaatTelepon[playerid][48])
    {
        callcmd::endcall(playerid, "");
        callcmd::ofhubatal(playerid, "");
        HideCall(playerid);
    }

    //maxim
    if(textid == MaximHp[playerid][40])//maxim order
    {
        ShowPlayerDialog(playerid, DIALOG_GOJEK, DIALOG_STYLE_INPUT, "Uber App - Pesan Uber", "Hi, you are going to order Uber. Where are you going today?", "Pesan", "Kembali");
    }
    if(textid == MaximHp[playerid][30])//close maxim
    {
        HideHpMaxim(playerid);
    }

    //bank
    if(textid == BankHp[playerid][40])//bank tf
    {
        ShowPlayerDialog(playerid, DIALOG_BANKREKENING, DIALOG_STYLE_INPUT, "Nexus Roleplay {ffffff}- Transfer", "Please enter the amount of money you want to transfer:", "Transfer", "Batal");
    }
    if(textid == BankHp[playerid][37])//bank invoice
    {
        new invStr[500];
        new count = 0;

        strcat(invStr, "Reason\tAmmount\tDate\tInvoice By\n");
        for (new i = 0; i < MAX_PLAYER_INVOICES; i ++)
        {
            if (InvoiceData[playerid][i][invoiceExists])
            {
                count ++;
                if(i % 2 == 0) strcat(invStr, sprintf(""GREY_E"%s\t"GREY_E"%s\t"GREY_E"%s\t"GREY_E"%s\n", InvoiceData[playerid][i][invoiceReason], FormatNumber(InvoiceData[playerid][i][invoiceFee]), InvoiceData[playerid][i][invoiceDate], GetSQLName(InvoiceData[playerid][i][invoiceBy])));
                else strcat(invStr, sprintf(""WHITE"%s\t"WHITE"%s\t"WHITE"%s\t"WHITE"%s\n", InvoiceData[playerid][i][invoiceReason], FormatNumber(InvoiceData[playerid][i][invoiceFee]), InvoiceData[playerid][i][invoiceDate], GetSQLName(InvoiceData[playerid][i][invoiceBy])));
            }
        }
        if(count == 0) return ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_MSGBOX, ""LIGHTBLUE"Nexus"WHITE" - Invoice List", "There are no invoices to pay.", "Pay", "Close");
        else return Dialog_Show(playerid, DIALOG_INVOICE, DIALOG_STYLE_TABLIST_HEADERS, ""LIGHTBLUE"Nexus"WHITE" - Invoice List", invStr, "Pay", "Close");
    }
    if(textid == BankHp[playerid][30])//close bank
    {
        HideHpBank(playerid);
    }

    //Kontak
    if(textid == KontakHp[playerid][34])//Kontak cek kontak
    {
        new lstr[1500], str[1500];
        strcat(lstr, "Contact Name\tStatus\tNumber\n");
        for(new i = 0; i < MAX_PHONECONTACTS; i++)
        {
            if(PhoneContacts[playerid][i][cID] != 0)
            {
                format(str, sizeof(str), "%s\t%s\t(#%i)\n", PhoneContacts[playerid][i][ContactName], IsNumberOnline(PhoneContacts[playerid][i][ContactNumber]) ? ""LIGHT_BLUE"(Online)"WHITE"" : ""RED"(Offline)"WHITE"", PhoneContacts[playerid][i][ContactNumber]);
                strcat(lstr, str);
            }
        }
        Dialog_Show(playerid, ContactsView, DIALOG_STYLE_TABLIST_HEADERS,  ""LIGHT_BLUE""SERVER_NAME""WHITE" - Daftar Kontak", lstr, "Select", "Back");
    }
    if(textid == KontakHp[playerid][35])//Kontak addcont
    {
        Dialog_Show(playerid, ContactsAdd1, DIALOG_STYLE_INPUT, ""LIGHT_BLUE""SERVER_NAME""WHITE" - Buat Kontak Baru", "Silakan masukkan NAMA kontak baru:", "Next", "Menu");
    }
    if(textid == KontakHp[playerid][30])//close Kontak
    {
        HideHpKontak(playerid);
    }

    //x
    if(textid == XHP[playerid][35])//BUAT AKUN
    {
        new str[200];
        format(str, sizeof (str), "Current Name: %s\nFill in the box below to change your X name.", pData[playerid][pTwittername]);
        ShowPlayerDialog(playerid, DIALOG_TWITTERNAME, DIALOG_STYLE_INPUT, "X Name", str, "Change", "Tutup");
    }
    if(textid == XHP[playerid][34])//CHAT X
    {
        ShowPlayerDialog(playerid, DIALOG_XCHAT, DIALOG_STYLE_INPUT, "X Chat", "Enter text for post", "Kirim", "Kembali");
    }
    if(textid == XHP[playerid][42])//x logs
    {
        DisplayTweetMenu(playerid);
    }
    if(textid == XHP[playerid][30])//close Kontak
    {
        HideHpX(playerid);
    }

    //hidupkanHp
    if(textid == ButtonHidup[playerid])//BUTTON ANJY
    {
        if(pData[playerid][pUsePhone] == 0)
        {
            HideHpLayarMati(playerid);
            ShowLoadingHpBar(playerid, "", 10);
        }
        else if(pData[playerid][pUsePhone] == 1)
        {
            ShowHpMauMatikan(playerid);
        }
    }

    //matikan Hp
    if(textid == MatikanHp[playerid][31])//Matikan Hp
    {
       HidephonemenuLockAll(playerid);
       pData[playerid][pUsePhone] = 0;
       CancelSelectTextDraw(playerid);
        if(IsPlayerInAnyVehicle(playerid))
        {
            RemovePlayerAttachedObject(playerid, 3);
        }
        else
        {
            ApplyAnimation(playerid, "CARRY", "crry_prtial", 4.0, 0, 0, 0, 0, 0, 1);
            RemovePlayerAttachedObject(playerid, 3);
        }
        ShowHbeAll(playerid);
    }
    if(textid == MatikanHp[playerid][26])//Cancel matikan
    {
        HideHpMatikan(playerid);
        pData[playerid][pUsePhone] = 1;
    }

    //SELECT CHAR
    if(textid == LoginUi[playerid][34])
    {
        HideCharater(playerid);
        PlayerSpawn[playerid] = 1;

        if(PlayerChar[playerid][PlayerSelect[playerid]][0] == EOS)
        {
            new randomskin = RandomEx(1, 255);
            SetPlayerSkin(playerid, randomskin);
            return Register(playerid);
        }

        SetPlayerName(playerid, PlayerChar[playerid][PlayerSelect[playerid]]);

        new cQuery[256];
        mysql_format(g_SQL, cQuery, sizeof(cQuery), "SELECT * FROM `players` WHERE `username` = '%s' LIMIT 1;", PlayerChar[playerid][pData[playerid][pChar]]);
        mysql_tquery(g_SQL, cQuery, "AssignPlayerData", "d", playerid);
    }

    //inventory
    for(new i = 0; i < MAX_INVENTORY; i++)
    {
        if(textid == MODELINVE[playerid][i])
        {
            if(InventoryData[playerid][i][invExists])
            {
                MenuStore_UnselectRow(playerid);
                MenuStore_SelectRow(playerid, i);
                new name[48];
                strunpack(name, InventoryData[playerid][pData[playerid][pSelectItem]][invItem]);
            }
        }
    }
    if(textid == INFOINVE[playerid][3])
    {
        new id = pData[playerid][pSelectItem];

        if(id == -1)
        {
            ErrorMsg(playerid,"[Inventory] There are no items in the slot");
        }
        else
        {
            if(pData[playerid][pProgress] == 1) return ErrorMsg(playerid, "You still have activity progress!");
            new string[64];
            strunpack(string, InventoryData[playerid][id][invItem]);

            if(!PlayerHasItem(playerid, string))
            {
                ErrorMsg(playerid,"[Inventory] You Don't Own These Items");
                Inventory_Show(playerid);
            }
            else
            {
                CallLocalFunction("OnPlayerUseItem", "dds", playerid, id, string);
            }
        }
    }
    if(textid == INFOINVE[playerid][4])
    {
        new
            itemid = pData[playerid][pSelectItem],
            string[64];

        strunpack(string, InventoryData[playerid][itemid][invItem]);

        if(!strcmp(string, "Phone 15 Max"))
            return ErrorMsg(playerid, sprintf("You cannot do this on this item! (%s)", string));

        if(!strcmp(string, "Sampah"))
            return ErrorMsg(playerid, sprintf("You cannot do this on this item! (%s)", string));


        pData[playerid][pSelectItem] = itemid;

        new Float:x,
            Float:y,
            Float:z,
            nearhim[855],
            count;

        GetPlayerPos(playerid, x, y, z);

        foreach(new i : Player) if(pData[i][IsLoggedIn] && i != playerid && IsPlayerInRangeOfPoint(i, 2.0, x, y, z))
        {
            if(count % 2 == 0) strcat(nearhim, sprintf(""WHITE"ID - "YELLOW_E"%s (%d)\n", ReturnName(i), i));
            else strcat(nearhim, sprintf(""GREY_E"ID - "YELLOW_E"%s (%d)\n", ReturnName(i), i));
            count ++;
        }

        if(count > 0) ShowPlayerDialog(playerid, DIALOG_GIVE, DIALOG_STYLE_LIST, ""LIGHTBLUE"Nexus Roleplay {FFFFFF}- Inventory", sprintf("%s", nearhim), "Pilih", "Batal");
            else ErrorMsg(playerid, "There is no one around you");
    }

    if(textid == INFOINVE[playerid][2])
    {
        new
            itemid = AccountData[playerid][pSelectItem],
            string[64];

        if(itemid == -1) return ErrorMsg(playerid, "You haven't selected any items yet");
        if(!InventoryData[playerid][itemid][invExists]) return ErrorMsg(playerid, "The item you selected is not available");

        strunpack(string, InventoryData[playerid][itemid][invItem]);
        ShowPlayerDialog(playerid, DIALOG_AMOUNT, DIALOG_STYLE_INPUT, ""LIGHTBLUE"Nexus"WHITE" - Amount", ""YELLOW_E"(Please enter the amount you want to give/give to people:", "Oke", "Back");
        return 1;
    }
    if(textid == INFOINVE[playerid][6])
    {
        ShowHbeAll(playerid);
        Inventory_Close(playerid);
    }
    if(textid == INFOINVE[playerid][5])
    {
        new itemid = pData[playerid][pSelectItem], id = -1, string[124], str[256];

        if(pData[playerid][pSelectItem] == -1) return 0;
        strunpack(string, InventoryData[playerid][itemid][invItem]);

        if (IsPlayerInAnyVehicle(playerid))
            return ErrorMsg(playerid, "You cannot drop items now.");

        switch (pData[playerid][pStorageSelect])
        {
            case 2:
            {

                if ((id = AccountData[playerid][pCar]) != -1)
                {
                    if (InventoryData[playerid][itemid][invQuantity] == 1)
                    {
                        if(!strcmp(string, "Sampah"))
                            return ErrorMsg(playerid, sprintf("Tidak dapat membuang %s sembarangan", string));

                        if(IsCarStorageFull(id, string, InventoryData[playerid][itemid][invQuantity])) return ErrorMsg(playerid, "Bagasi kendaraan kamu telah penuh");
                        Car_AddItem(id, string, InventoryData[playerid][itemid][invModel], 1);
                        Inventory_Remove(playerid, string);

                        SuccesMsg(playerid, sprintf("Successfully saved %s into the vehicle %s", InventoryData[playerid][itemid][invItem], GetVehicleModelName(GetVehicleModel(GetNearestVehicle2(playerid)))));
                        Car_ShowTrunk(playerid, id);
                        Inventory_Close(playerid);
                    }
                    else
                    {
                        new ztr[128];
                        format(ztr, sizeof(ztr), "Item: %s - Quantity: %d\n\n"YELLOW_E"Please specify how many of these items you wish to store in your luggage:", string, InventoryData[playerid][AccountData[playerid][pSelectItem]][invQuantity]);
                        ShowPlayerDialog(playerid, DIALOG_TRUNKPUT, DIALOG_STYLE_INPUT, ""LIGHTBLUE"Nexus"WHITE" - luggage", ztr, "Store", "Back");
                    }
                }
            }
            case 5:
            {
                if(IsPlayerInRangeOfPoint(playerid, 3.0, 395.6922,-1912.4735,7.8359))
                {
                    if (InventoryData[playerid][itemid][invQuantity] == 1)
                    {
                        if(!strcmp(string, "Sampah"))
                            return ErrorMsg(playerid, sprintf("Tidak dapat membuang %s sembarangan", string));

                        Warehouse_AddItem(playerid, string, InventoryData[playerid][itemid][invModel], 1);
                        Inventory_Remove(playerid, string);

                        SuccesMsg(playerid, sprintf("Successfully saved %s into warehouse", InventoryData[playerid][itemid][invItem]));
                        Inventory_Close(playerid);

                        // Warehouse_Show(playerid, playerid);
                    }
                    else
                    {
                        new ztr[128];
                        format(ztr, sizeof(ztr), "Item: %s - Quantity: %d\n\n"YELLOW_E"Please determine how much of this item you want to store in the warehouse:", string, InventoryData[playerid][itemid][invQuantity]);
                        Dialog_Show(playerid, WarehousePut, DIALOG_STYLE_INPUT, ""LIGHTBLUE"Nexus"WHITE" - GUDANG", ztr, "Store", "Back");
                    }
                }
                // else{
                //     ErrorMsg(playerid, "Kamu tidak dapat memasukkan brang ke gudang dengan jarak jauh (No Active).");
                //     AccountData[playerid][itemid] = -1;
                // }
            }
            default:
            {
                if (IsPlayerInAnyVehicle(playerid) || !IsPlayerSpawned(playerid))
                {
                    return ErrorMsg(playerid, "Kamu tidak dapat menjatuhkan item sekarang.");
                }
                else if ((id = Garbage_Nearest(playerid)) != -1)
                {
                    format(str, sizeof(str), "Barang: %s - Jumlah: %d\n\n"LIGHT_BLUE"Harap tentukan berapa banyak item ini yang ingin Kamu jatuhkan:", string, InventoryData[playerid][itemid][invQuantity]),
                    Dialog_Show(playerid, DIALOG_DROPITEM, DIALOG_STYLE_INPUT, ""LIGHT_BLUE""SERVER_NAME""WHITE" - DROP", str, "Drop", "Cancel");
                }
                else if(InventoryData[playerid][itemid][invQuantity] == 1)
                {
                    if(!strcmp(string, "Sampah"))
                        return ErrorMsg(playerid, sprintf("Tidak dapat membuang %s sembarangan", string));

                    DropPlayerItem(playerid, itemid);
                }
                else
                {
                    if(!strcmp(string, "Sampah"))
                        return ErrorMsg(playerid, sprintf("Tidak dapat membuang %s sembarangan", string));

                     Dialog_Show(playerid, DropItem, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - DROP", "Barang: %s - Jumlah: %d\n\n"YELLOW"Harap tentukan berapa banyak item ini yang ingin Kamu jatuhkan:", "Drop", "Cancel", string, InventoryData[playerid][itemid][invQuantity]);
                }
            }
        }
    }

    // // td dropitems / kanan
    // for(new ai = 0; ai < MAX_INVENTORY2; ai++)
    // {
    //     if(textid == INDEXINVE2[playerid][ai])
    //     {
    //         new itemid = Item_Nearest(playerid);
    //         if (itemid != -1)
    //         {
    //             new id = NearestItems[playerid][ai];
    //             {
    //                 if (id != -1 && DroppedItems[id][droppedExists])
    //                 {
    //                     if(PickupItem(playerid, id))
    //                     {

    //                         if(GetItemAllKG(playerid) + GetDropKG(DroppedItems[id][droppedItem], DroppedItems[id][droppedQuantity]) > GetPlayerMaxInventory(playerid)) return ErrorMsg(playerid, "Inventory mu sudah penuh");

    //                         SendActionMessage(playerid, sprintf("Mengambil %s dengan bantuan kedua tangan", DroppedItems[id][droppedItem]));
    //                         removetdkanan(playerid);
    //                     }
    //                     else
    //                         ErrorMsg(playerid, "Kamu tidak memiliki slot di inventaris Kamu.");
    //                 }
    //                 else ErrorMsg(playerid, "Item ini sudah diambil.");
    //                 removetdkanan(playerid);
    //             }
    //         }
    //         else
    //         {
    //             ErrorMsg(playerid, "Tidak ada item di sini.");
    //             removetdkanan(playerid);
    //         }
    //     }
    //     return 1;
    // }

    // Pemilihan
    if(textid == ClothresGrand[playerid][9]) //ganti kiri Pakaian
    {
        AccountData[playerid][pOnSelectPakaian] = 1;

        AccountData[playerid][pOnSelectTopi] = 0;
        AccountData[playerid][pOnSelectKacamata] = 0;
        AccountData[playerid][pOnSelectAksesoris] = 0;
        AccountData[playerid][pOnSelectTas] = 0;

        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickTopi], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickKacamata], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickAksesoris], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickTas], 9);

        PlayerClothes[playerid][pClickSkin]++;
        if(AccountData[playerid][pGender] == 1)
        {
            if(PlayerClothes[playerid][pClickSkin] >= sizeof PedMan) PlayerClothes[playerid][pClickSkin] = 0;
            SetPlayerSkin(playerid, PedMan[PlayerClothes[playerid][pClickSkin]]);
            PlayerTextDrawSetString(playerid, ClothresGrand[playerid][12], sprintf("%02d/185", PlayerClothes[playerid][pClickSkin]));
            PlayerTextDrawSetString(playerid, ClothresGrand[playerid][13], sprintf("%02d", PlayerClothes[playerid][pClickSkin]));
        }
        else
        {
            if(PlayerClothes[playerid][pClickSkin] >= sizeof PedMale) PlayerClothes[playerid][pClickSkin] = 0;
            SetPlayerSkin(playerid, PedMale[PlayerClothes[playerid][pClickSkin]]);
            PlayerTextDrawSetString(playerid, ClothresGrand[playerid][12], sprintf("%02d/77", PlayerClothes[playerid][pClickSkin]));
            PlayerTextDrawSetString(playerid, ClothresGrand[playerid][13], sprintf("%02d", PlayerClothes[playerid][pClickSkin]));
        }

    }
    if(textid == ClothresGrand[playerid][18]) //ganti kiri Topi/Helm
    {
        AccountData[playerid][pOnSelectTopi] = 1;

        AccountData[playerid][pOnSelectPakaian] = 0;
        AccountData[playerid][pOnSelectKacamata] = 0;
        AccountData[playerid][pOnSelectAksesoris] = 0;
        AccountData[playerid][pOnSelectTas] = 0;

        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickKacamata], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickAksesoris], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickTas], 9);
        SetPlayerSkin(playerid, AccountData[playerid][pSkin]);

        PlayerClothes[playerid][pClickTopi]++;
        if(PlayerClothes[playerid][pClickTopi] >= sizeof MenuTopi) PlayerClothes[playerid][pClickTopi] = 0;
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][21], sprintf("%02d/68", PlayerClothes[playerid][pClickTopi]));
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][22], sprintf("%02d", PlayerClothes[playerid][pClickTopi]));
        SetPlayerAttachedObject(playerid, 9, MenuTopi[PlayerClothes[playerid][pClickTopi]], 1, 0.882, 0.007, 0.005, 8.000, 179.900, -171.700, 1.000, 1.000, 1.000);

    }
    if(textid == ClothresGrand[playerid][27]) //ganti kiri Kacamata
    {
        AccountData[playerid][pOnSelectKacamata] = 1;

        AccountData[playerid][pOnSelectPakaian] = 0;
        AccountData[playerid][pOnSelectTopi] = 0;
        AccountData[playerid][pOnSelectAksesoris] = 0;
        AccountData[playerid][pOnSelectTas] = 0;

        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickTopi], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickAksesoris], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickTas], 9);
        SetPlayerSkin(playerid, AccountData[playerid][pSkin]);

        PlayerClothes[playerid][pClickKacamata]++;
        if(PlayerClothes[playerid][pClickKacamata] >= sizeof MenuKacamata) PlayerClothes[playerid][pClickKacamata] = 0;
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][30], sprintf("%02d/30", PlayerClothes[playerid][pClickKacamata]));
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][31], sprintf("%02d", PlayerClothes[playerid][pClickKacamata]));
        SetPlayerAttachedObject(playerid, 9, MenuKacamata[PlayerClothes[playerid][pClickKacamata]], 1, 0.479, 0.382, 0.000, 98.800, 90.800, -4.000, 1.000, 1.000, 1.000);
    }
    if(textid == ClothresGrand[playerid][36]) //ganti kiri Aksesoris
    {
        AccountData[playerid][pOnSelectAksesoris] = 1;

        AccountData[playerid][pOnSelectPakaian] = 0;
        AccountData[playerid][pOnSelectTopi] = 0;
        AccountData[playerid][pOnSelectKacamata] = 0;
        AccountData[playerid][pOnSelectTas] = 0;

        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickTopi], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickKacamata], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickTas], 9);
        SetPlayerSkin(playerid, AccountData[playerid][pSkin]);

        PlayerClothes[playerid][pClickAksesoris]++;
        if(PlayerClothes[playerid][pClickAksesoris] >= sizeof MenuAksesoris) PlayerClothes[playerid][pClickAksesoris] = 0;
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][39], sprintf("%02d/35", PlayerClothes[playerid][pClickAksesoris]));
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][40], sprintf("%02d", PlayerClothes[playerid][pClickAksesoris]));
        SetPlayerAttachedObject(playerid, 9, MenuAksesoris[PlayerClothes[playerid][pClickAksesoris]], 1, -0.302, 0.058, 0.416, 0.000, 0.000, 0.000, 1.000, 1.000, 1.000);

    }
    if(textid == ClothresGrand[playerid][45]) //ganti kiri Tas/Koper
    {
        AccountData[playerid][pOnSelectTas] = 1;

        AccountData[playerid][pOnSelectPakaian] = 0;
        AccountData[playerid][pOnSelectTopi] = 0;
        AccountData[playerid][pOnSelectKacamata] = 0;
        AccountData[playerid][pOnSelectAksesoris] = 0;

        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickTopi], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickKacamata], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickAksesoris], 9);
        SetPlayerSkin(playerid, AccountData[playerid][pSkin]);

        PlayerClothes[playerid][pClickTas]++;
        if(PlayerClothes[playerid][pClickTas] >= sizeof MenuTas) PlayerClothes[playerid][pClickTas] = 0;
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][48], sprintf("%02d/68", PlayerClothes[playerid][pClickTas]));
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][49], sprintf("%02d", PlayerClothes[playerid][pClickTas]));
        SetPlayerAttachedObject(playerid, 9, MenuTas[PlayerClothes[playerid][pClickTas]], 1, 0.079, -0.433, 0.000, 98.800, 90.800, -92.300, 1.000, 1.000, 1.000);
    }

    if(textid == ClothresGrand[playerid][8]) //ganti kanan Pakaian
    {
        AccountData[playerid][pOnSelectPakaian] = 1;

        AccountData[playerid][pOnSelectTopi] = 0;
        AccountData[playerid][pOnSelectKacamata] = 0;
        AccountData[playerid][pOnSelectAksesoris] = 0;
        AccountData[playerid][pOnSelectTas] = 0;

        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickTopi], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickKacamata], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickAksesoris], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickTas], 9);

        PlayerClothes[playerid][pClickSkin]--;
        if(AccountData[playerid][pGender] == 1)
        {
            if(PlayerClothes[playerid][pClickSkin] < 0) PlayerClothes[playerid][pClickSkin] = sizeof PedMan - 1;
            PlayerTextDrawSetString(playerid, ClothresGrand[playerid][12], sprintf("%02d/185", PlayerClothes[playerid][pClickSkin]));
            PlayerTextDrawSetString(playerid, ClothresGrand[playerid][13], sprintf("%02d", PlayerClothes[playerid][pClickSkin]));
            SetPlayerSkin(playerid, PedMan[PlayerClothes[playerid][pClickSkin]]);
        }
        else
        {
            if(PlayerClothes[playerid][pClickSkin] < 0) PlayerClothes[playerid][pClickSkin] = sizeof PedMale - 1;
            PlayerTextDrawSetString(playerid, ClothresGrand[playerid][12], sprintf("%02d/77", PlayerClothes[playerid][pClickSkin]));
            PlayerTextDrawSetString(playerid, ClothresGrand[playerid][13], sprintf("%02d", PlayerClothes[playerid][pClickSkin]));
            SetPlayerSkin(playerid, PedMale[PlayerClothes[playerid][pClickSkin]]);
        }
    }
    if(textid == ClothresGrand[playerid][17]) //ganti kanan Topi/Helm
    {
        AccountData[playerid][pOnSelectTopi] = 1;

        AccountData[playerid][pOnSelectPakaian] = 0;
        AccountData[playerid][pOnSelectKacamata] = 0;
        AccountData[playerid][pOnSelectAksesoris] = 0;
        AccountData[playerid][pOnSelectTas] = 0;


        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickKacamata], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickAksesoris], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickTas], 9);
        SetPlayerSkin(playerid, AccountData[playerid][pSkin]);

        PlayerClothes[playerid][pClickTopi]--;
        if(PlayerClothes[playerid][pClickTopi] < 0) PlayerClothes[playerid][pClickTopi] = sizeof MenuTopi - 1;
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][21], sprintf("%02d/68", PlayerClothes[playerid][pClickTopi]));
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][22], sprintf("%02d", PlayerClothes[playerid][pClickTopi]));
        SetPlayerAttachedObject(playerid, 9, MenuTopi[PlayerClothes[playerid][pClickTopi]], 1, 0.882, 0.007, 0.005, 8.000, 179.900, -171.700, 1.000, 1.000, 1.000);
    }
    if(textid == ClothresGrand[playerid][26]) //ganti kanan Kacamata
    {
        AccountData[playerid][pOnSelectKacamata] = 1;

        AccountData[playerid][pOnSelectPakaian] = 0;
        AccountData[playerid][pOnSelectTopi] = 0;
        AccountData[playerid][pOnSelectAksesoris] = 0;
        AccountData[playerid][pOnSelectTas] = 0;

        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickTopi], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickAksesoris], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickTas], 9);
        SetPlayerSkin(playerid, AccountData[playerid][pSkin]);

        PlayerClothes[playerid][pClickKacamata]--;
        if(PlayerClothes[playerid][pClickKacamata] < 0) PlayerClothes[playerid][pClickKacamata] = sizeof MenuKacamata - 1;
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][30], sprintf("%02d/30", PlayerClothes[playerid][pClickKacamata]));
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][31], sprintf("%02d", PlayerClothes[playerid][pClickKacamata]));
        SetPlayerAttachedObject(playerid, 9, MenuKacamata[PlayerClothes[playerid][pClickKacamata]], 1, 0.479, 0.382, 0.000, 98.800, 90.800, -4.000, 1.000, 1.000, 1.000);
    }
    if(textid == ClothresGrand[playerid][35]) //ganti kanan Aksesoris
    {
        AccountData[playerid][pOnSelectAksesoris] = 1;

        AccountData[playerid][pOnSelectPakaian] = 0;
        AccountData[playerid][pOnSelectTopi] = 0;
        AccountData[playerid][pOnSelectKacamata] = 0;
        AccountData[playerid][pOnSelectTas] = 0;

        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickTopi], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickKacamata], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickTas], 9);
        SetPlayerSkin(playerid, AccountData[playerid][pSkin]);

        PlayerClothes[playerid][pClickAksesoris]--;
        if(PlayerClothes[playerid][pClickAksesoris] < 0) PlayerClothes[playerid][pClickAksesoris] = sizeof MenuAksesoris - 1;
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][39], sprintf("%02d/35", PlayerClothes[playerid][pClickAksesoris]));
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][40], sprintf("%02d", PlayerClothes[playerid][pClickAksesoris]));
        SetPlayerAttachedObject(playerid, 9, MenuAksesoris[PlayerClothes[playerid][pClickAksesoris]], 1, -0.302, 0.058, 0.416, 0.000, 0.000, 0.000, 1.000, 1.000, 1.000);
    }

    if(textid == ClothresGrand[playerid][44]) //ganti kanan Tas/Koper
    {
        AccountData[playerid][pOnSelectTas] = 1;

        AccountData[playerid][pOnSelectPakaian] = 0;
        AccountData[playerid][pOnSelectTopi] = 0;
        AccountData[playerid][pOnSelectKacamata] = 0;
        AccountData[playerid][pOnSelectAksesoris] = 0;

        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickTopi], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickKacamata], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickAksesoris], 9);
        SetPlayerSkin(playerid, AccountData[playerid][pSkin]);

        PlayerClothes[playerid][pClickTas]--;
        if(PlayerClothes[playerid][pClickTas] < 0) PlayerClothes[playerid][pClickTas] = sizeof MenuTas - 1;
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][48], sprintf("%02d/68", PlayerClothes[playerid][pClickTas]));
        PlayerTextDrawSetString(playerid, ClothresGrand[playerid][49], sprintf("%02d", PlayerClothes[playerid][pClickTas]));
        SetPlayerAttachedObject(playerid, 9, MenuTas[PlayerClothes[playerid][pClickTas]], 1, 0.079, -0.433, 0.000, 98.800, 90.800, -92.300, 1.000, 1.000, 1.000);
    }
    if(textid == ClothresGrand[playerid][51]) //rot kanan
    {
        if(AccountData[playerid][pOnSelectPakaian] == 1)
        {
            GetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]);
            SetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]-13.0);
        }
        else if(AccountData[playerid][pOnSelectTopi] == 1)
        {
            GetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]);
            SetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]-13.0);
        }
        else if(AccountData[playerid][pOnSelectKacamata] == 1)
        {
            GetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]);
            SetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]-13.0);
        }
        else if(AccountData[playerid][pOnSelectAksesoris] == 1)
        {
            GetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]);
            SetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]-13.0);
        }
        else if(AccountData[playerid][pOnSelectTas] == 1)
        {
            GetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]);
            SetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]-13.0);
        }
    }
    if(textid == ClothresGrand[playerid][50]) //rot kiri
    {
        if(AccountData[playerid][pOnSelectPakaian] == 1)
        {
            GetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]);
            SetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]+13.0);
        }
        else if(AccountData[playerid][pOnSelectTopi] == 1)
        {
            GetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]);
            SetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]+13.0);
        }
        else if(AccountData[playerid][pOnSelectKacamata] == 1)
        {
            GetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]);
            SetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]+13.0);
        }
        else if(AccountData[playerid][pOnSelectAksesoris] == 1)
        {
            GetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]);
            SetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]+13.0);
        }
        else if(AccountData[playerid][pOnSelectTas] == 1)
        {
            GetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]);
            SetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]+13.0);
        }
    }
    if(textid == ClothresGrand[playerid][52]) //beli
    {
        if(GetMoney(playerid) < 250) return ErrorMsg(playerid, "Kamu tidak memiliki $250 untuk membeli skin");
        TakeMoney(playerid, 250);
        if(AccountData[playerid][pOnSelectPakaian] == 1)
        {

            if(AccountData[playerid][pGender] == 1)
            {
                AccountData[playerid][pOnSelectPakaian] = 0;
                AccountData[playerid][pOnSelectTopi] = 0;
                AccountData[playerid][pOnSelectKacamata] = 0;
                AccountData[playerid][pOnSelectAksesoris] = 0;
                AccountData[playerid][pOnSelectTas] = 0;
                GetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]);
                SetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]);
                SetPlayerSkin(playerid, PedMan[PlayerClothes[playerid][pClickSkin]]);
                AccountData[playerid][pSkin] = PedMan[PlayerClothes[playerid][pClickSkin]];
            }
            else
            {
                AccountData[playerid][pOnSelectPakaian] = 0;
                AccountData[playerid][pOnSelectTopi] = 0;
                AccountData[playerid][pOnSelectKacamata] = 0;
                AccountData[playerid][pOnSelectAksesoris] = 0;
                AccountData[playerid][pOnSelectTas] = 0;
                GetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]);
                SetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]);
                SetPlayerSkin(playerid, PedMale[PlayerClothes[playerid][pClickSkin]]);
                AccountData[playerid][pSkin] = PedMale[PlayerClothes[playerid][pClickSkin]];
            }
            SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
        }
        else if(AccountData[playerid][pOnSelectTopi] == 1)
        {
            Dialog_Show(playerid, D_BUYTOPI, DIALOG_STYLE_LIST, ""SERVER_NAME" - Ubah Tulang (Bone)", "{FFFFFF}Spine\n{BABABA}Head\n{FFFFFF}Left upper arm\n{BABABA}Right upper arm\n{FFFFFF}Left hand\n{BABABA}Right hand\n{FFFFFF}Left thigh\n{BABABA}Right thigh\n{FFFFFF}Left foot\n{BABABA}Right foot\n{FFFFFF}Right calf\n{BABABA}Left calf\n{FFFFFF}Left forearm\n{BABABA}Right forearm\n{FFFFFF}Left shoulder\n{BABABA}Right shoulder\n{FFFFFF}Neck\n{BABABA}Jaw", "Pilih", "Batal");

            AccountData[playerid][pOnSelectPakaian] = 0;
            AccountData[playerid][pOnSelectTopi] = 0;
            AccountData[playerid][pOnSelectKacamata] = 0;
            AccountData[playerid][pOnSelectAksesoris] = 0;
            AccountData[playerid][pOnSelectTas] = 0;

            InfoMsg(playerid, "SIlakan pilih posisi toys anda!");
        }
        else if(AccountData[playerid][pOnSelectKacamata] == 1)
        {
            Dialog_Show(playerid, D_BUYKACAMATA, DIALOG_STYLE_LIST, ""SERVER_NAME" - Ubah Tulang (Bone)", "{FFFFFF}Spine\n{BABABA}Head\n{FFFFFF}Left upper arm\n{BABABA}Right upper arm\n{FFFFFF}Left hand\n{BABABA}Right hand\n{FFFFFF}Left thigh\n{BABABA}Right thigh\n{FFFFFF}Left foot\n{BABABA}Right foot\n{FFFFFF}Right calf\n{BABABA}Left calf\n{FFFFFF}Left forearm\n{BABABA}Right forearm\n{FFFFFF}Left shoulder\n{BABABA}Right shoulder\n{FFFFFF}Neck\n{BABABA}Jaw", "Pilih", "Batal");

            AccountData[playerid][pOnSelectPakaian] = 0;
            AccountData[playerid][pOnSelectTopi] = 0;
            AccountData[playerid][pOnSelectKacamata] = 0;
            AccountData[playerid][pOnSelectAksesoris] = 0;
            AccountData[playerid][pOnSelectTas] = 0;

            InfoMsg(playerid, "SIlakan pilih posisi toys anda!");
        }
        else if(AccountData[playerid][pOnSelectAksesoris] == 1)
        {

            Dialog_Show(playerid, D_BUYAKSESORIS, DIALOG_STYLE_LIST, ""SERVER_NAME" - Ubah Tulang (Bone)", "{FFFFFF}Spine\n{BABABA}Head\n{FFFFFF}Left upper arm\n{BABABA}Right upper arm\n{FFFFFF}Left hand\n{BABABA}Right hand\n{FFFFFF}Left thigh\n{BABABA}Right thigh\n{FFFFFF}Left foot\n{BABABA}Right foot\n{FFFFFF}Right calf\n{BABABA}Left calf\n{FFFFFF}Left forearm\n{BABABA}Right forearm\n{FFFFFF}Left shoulder\n{BABABA}Right shoulder\n{FFFFFF}Neck\n{BABABA}Jaw", "Pilih", "Batal");

            AccountData[playerid][pOnSelectPakaian] = 0;
            AccountData[playerid][pOnSelectTopi] = 0;
            AccountData[playerid][pOnSelectKacamata] = 0;
            AccountData[playerid][pOnSelectAksesoris] = 0;
            AccountData[playerid][pOnSelectTas] = 0;

            InfoMsg(playerid, "SIlakan pilih posisi toys anda!");
        }
        else if(AccountData[playerid][pOnSelectTas] == 1)
        {

            Dialog_Show(playerid, D_BUYTAS, DIALOG_STYLE_LIST, ""SERVER_NAME" - Ubah Tulang (Bone)", "{FFFFFF}Spine\n{BABABA}Head\n{FFFFFF}Left upper arm\n{BABABA}Right upper arm\n{FFFFFF}Left hand\n{BABABA}Right hand\n{FFFFFF}Left thigh\n{BABABA}Right thigh\n{FFFFFF}Left foot\n{BABABA}Right foot\n{FFFFFF}Right calf\n{BABABA}Left calf\n{FFFFFF}Left forearm\n{BABABA}Right forearm\n{FFFFFF}Left shoulder\n{BABABA}Right shoulder\n{FFFFFF}Neck\n{BABABA}Jaw", "Pilih", "Batal");

            AccountData[playerid][pOnSelectPakaian] = 0;
            AccountData[playerid][pOnSelectTopi] = 0;
            AccountData[playerid][pOnSelectKacamata] = 0;
            AccountData[playerid][pOnSelectAksesoris] = 0;
            AccountData[playerid][pOnSelectTas] = 0;

            InfoMsg(playerid, "SIlakan pilih posisi toys anda!");
        }
        ShowSkinSelectorTD(playerid, false);
        CancelSelectTextDraw(playerid);
    }
    if(textid == ClothresGrand[playerid][53]) // Batal
    {
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickTopi], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickKacamata], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickAksesoris], 9);
        RemovePlayerAttachedObject(PlayerClothes[playerid][pClickTas], 9);
        SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
        ShowSkinSelectorTD(playerid, false);
        CancelSelectTextDraw(playerid);
    }

    new veh = pData[playerid][pTargetVehicle];
    if(textid == EXITTD[playerid])
    {
        DestroyMDC(playerid);
    }
    if(textid == PLUSX[playerid])
    {
        if(!IsPlayerInAnyVehicle(playerid))
            return Error(playerid, "You're no longer inside a Valid Player Vehicle.");

        new Float:x, Float:y, Float:z, Float:a;
        new Float:final = pvData[veh][cToyPosX][selectslot[playerid]] + 0.2;
        GetPlayerPos(playerid, x, y, z);
        GetVehicleZAngle(pvData[veh][cVeh], a);

        pvData[veh][cToyPosX][selectslot[playerid]] = final;
        DestroyDynamicObject(pvData[veh][cToy][selectslot[playerid]]);
    //  SendDebugMessage(playerid, "You've successfully adjusted X position to %f", VehicleData[veh][cToyPosX][selectslot[playerid]]);

        pvData[veh][cToy][selectslot[playerid]] = CreateDynamicObject(pvData[veh][cToyID][selectslot[playerid]], x, y, z, 0, 0, a, -1, -1, -1, 50.0, 0.0);

        AttachDynamicObjectToVehicle(pvData[veh][cToy][selectslot[playerid]], GetPlayerVehicleID(playerid), pvData[veh][cToyPosX][selectslot[playerid]], pvData[veh][cToyPosY][selectslot[playerid]], pvData[veh][cToyPosZ][selectslot[playerid]], pvData[veh][cToyRotX][selectslot[playerid]], pvData[veh][cToyRotY][selectslot[playerid]], pvData[veh][cToyRotZ][selectslot[playerid]]);

        UpdatePlayerStreamer(playerid);
    }
    if(textid == MINX[playerid])
    {
        if(!IsPlayerInAnyVehicle(playerid))
            return Error(playerid, "You're no longer inside a Valid Player Vehicle.");

        new Float:x, Float:y, Float:z, Float:a;
        new Float:final = pvData[veh][cToyPosX][selectslot[playerid]] - 0.2;
        GetPlayerPos(playerid, x, y, z);
        GetVehicleZAngle(pvData[veh][cVeh], a);

        pvData[veh][cToyPosX][selectslot[playerid]] = final;
        DestroyDynamicObject(pvData[veh][cToy][selectslot[playerid]]);
    //  SendDebugMessage(playerid, "You've successfully adjusted X position to %f", VehicleData[veh][cToyPosX][selectslot[playerid]]);

        pvData[veh][cToy][selectslot[playerid]] = CreateDynamicObject(pvData[veh][cToyID][selectslot[playerid]], x, y, z, 0, 0, a, -1, -1, -1, 50.0, 0.0);

        AttachDynamicObjectToVehicle(pvData[veh][cToy][selectslot[playerid]], GetPlayerVehicleID(playerid), pvData[veh][cToyPosX][selectslot[playerid]], pvData[veh][cToyPosY][selectslot[playerid]], pvData[veh][cToyPosZ][selectslot[playerid]], pvData[veh][cToyRotX][selectslot[playerid]], pvData[veh][cToyRotY][selectslot[playerid]], pvData[veh][cToyRotZ][selectslot[playerid]]);
        UpdatePlayerStreamer(playerid);
    }
    if(textid == PLUSY[playerid])
    {
        if(!IsPlayerInAnyVehicle(playerid))
            return Error(playerid, "You're no longer inside a Valid Player Vehicle.");

        new Float:x, Float:y, Float:z, Float:a;
        new Float:final = pvData[veh][cToyPosY][selectslot[playerid]] + 0.2;
        GetPlayerPos(playerid, x, y, z);
        GetVehicleZAngle(pvData[veh][cVeh], a);

        pvData[veh][cToyPosY][selectslot[playerid]] = final;
        DestroyDynamicObject(pvData[veh][cToy][selectslot[playerid]]);
    //  SendDebugMessage(playerid, "You've successfully adjusted Y position to %f", VehicleData[veh][cToyPosY][selectslot[playerid]]);

        pvData[veh][cToy][selectslot[playerid]] = CreateDynamicObject(pvData[veh][cToyID][selectslot[playerid]], x, y, z, 0, 0, a, -1, -1, -1, 50.0, 0.0);

        AttachDynamicObjectToVehicle(pvData[veh][cToy][selectslot[playerid]], GetPlayerVehicleID(playerid), pvData[veh][cToyPosX][selectslot[playerid]], pvData[veh][cToyPosY][selectslot[playerid]], pvData[veh][cToyPosZ][selectslot[playerid]], pvData[veh][cToyRotX][selectslot[playerid]], pvData[veh][cToyRotY][selectslot[playerid]], pvData[veh][cToyRotZ][selectslot[playerid]]);
        UpdatePlayerStreamer(playerid);
    }
    if(textid == MINY[playerid])
    {
        if(!IsPlayerInAnyVehicle(playerid))
            return Error(playerid, "You're no longer inside a Valid Player Vehicle.");

        new Float:x, Float:y, Float:z, Float:a;
        new Float:final = pvData[veh][cToyPosY][selectslot[playerid]] - 0.2;
        GetPlayerPos(playerid, x, y, z);
        GetVehicleZAngle(pvData[veh][cVeh], a);

        pvData[veh][cToyPosY][selectslot[playerid]] = final;
        DestroyDynamicObject(pvData[veh][cToy][selectslot[playerid]]);
    //  SendDebugMessage(playerid, "You've successfully adjusted Y position to %f", VehicleData[veh][cToyPosY][selectslot[playerid]]);

        pvData[veh][cToy][selectslot[playerid]] = CreateDynamicObject(pvData[veh][cToyID][selectslot[playerid]], x, y, z, 0, 0, a, -1, -1, -1, 50.0, 0.0);

        AttachDynamicObjectToVehicle(pvData[veh][cToy][selectslot[playerid]], GetPlayerVehicleID(playerid), pvData[veh][cToyPosX][selectslot[playerid]], pvData[veh][cToyPosY][selectslot[playerid]], pvData[veh][cToyPosZ][selectslot[playerid]], pvData[veh][cToyRotX][selectslot[playerid]], pvData[veh][cToyRotY][selectslot[playerid]], pvData[veh][cToyRotZ][selectslot[playerid]]);
        UpdatePlayerStreamer(playerid);
    }
    if(textid == PLUSZ[playerid])
    {
        if(!IsPlayerInAnyVehicle(playerid))
            return Error(playerid, "You're no longer inside a Valid Player Vehicle.");

        new Float:x, Float:y, Float:z, Float:a;
        new Float:final = pvData[veh][cToyPosZ][selectslot[playerid]] + 0.2;
        GetPlayerPos(playerid, x, y, z);
        GetVehicleZAngle(pvData[veh][cVeh], a);

        pvData[veh][cToyPosZ][selectslot[playerid]] = final;
        DestroyDynamicObject(pvData[veh][cToy][selectslot[playerid]]);

        pvData[veh][cToy][selectslot[playerid]] = CreateDynamicObject(pvData[veh][cToyID][selectslot[playerid]], x, y, z, 0, 0, a, -1, -1, -1, 50.0, 0.0);

        AttachDynamicObjectToVehicle(pvData[veh][cToy][selectslot[playerid]], GetPlayerVehicleID(playerid), pvData[veh][cToyPosX][selectslot[playerid]], pvData[veh][cToyPosY][selectslot[playerid]], pvData[veh][cToyPosZ][selectslot[playerid]], pvData[veh][cToyRotX][selectslot[playerid]], pvData[veh][cToyRotY][selectslot[playerid]], pvData[veh][cToyRotZ][selectslot[playerid]]);

        UpdatePlayerStreamer(playerid);
    }
    if(textid == MINZ[playerid])
    {
        if(!IsPlayerInAnyVehicle(playerid))
            return Error(playerid, "You're no longer inside a Valid Player Vehicle.");

        new Float:x, Float:y, Float:z, Float:a;
        new Float:final = pvData[veh][cToyPosZ][selectslot[playerid]] - 0.2;
        GetPlayerPos(playerid, x, y, z);
        GetVehicleZAngle(pvData[veh][cVeh], a);

        pvData[veh][cToyPosZ][selectslot[playerid]] = final;
        DestroyDynamicObject(pvData[veh][cToy][selectslot[playerid]]);
    //  SendDebugMessage(playerid, "You've successfully adjusted Z position to %f", VehicleData[veh][cToyPosZ][selectslot[playerid]]);

        pvData[veh][cToy][selectslot[playerid]] = CreateDynamicObject(pvData[veh][cToyID][selectslot[playerid]], x, y, z, 0, 0, a, -1, -1, -1, 50.0, 0.0);

        AttachDynamicObjectToVehicle(pvData[veh][cToy][selectslot[playerid]],GetPlayerVehicleID(playerid), pvData[veh][cToyPosX][selectslot[playerid]], pvData[veh][cToyPosY][selectslot[playerid]], pvData[veh][cToyPosZ][selectslot[playerid]], pvData[veh][cToyRotX][selectslot[playerid]], pvData[veh][cToyRotY][selectslot[playerid]], pvData[veh][cToyRotZ][selectslot[playerid]]);

        UpdatePlayerStreamer(playerid);
    }
    if(textid == PLUSRX[playerid])
    {
        if(!IsPlayerInAnyVehicle(playerid))
            return Error(playerid, "You're no longer inside a Valid Player Vehicle.");

        new Float:x, Float:y, Float:z, Float:a;
        new Float:final = pvData[veh][cToyRotX][selectslot[playerid]] + 0.2;
        GetPlayerPos(playerid, x, y, z);
        GetVehicleZAngle(pvData[veh][cVeh], a);

        pvData[veh][cToyRotX][selectslot[playerid]] = final;
        DestroyDynamicObject(pvData[veh][cToy][selectslot[playerid]]);

        pvData[veh][cToy][selectslot[playerid]] = CreateDynamicObject(pvData[veh][cToyID][selectslot[playerid]], x, y, z, 0, 0, a, -1, -1, -1, 50.0, 0.0);

        AttachDynamicObjectToVehicle(pvData[veh][cToy][selectslot[playerid]], GetPlayerVehicleID(playerid), pvData[veh][cToyPosX][selectslot[playerid]], pvData[veh][cToyPosY][selectslot[playerid]], pvData[veh][cToyPosZ][selectslot[playerid]], pvData[veh][cToyRotX][selectslot[playerid]], pvData[veh][cToyRotY][selectslot[playerid]], pvData[veh][cToyRotZ][selectslot[playerid]]);

        UpdatePlayerStreamer(playerid);
    }
    if(textid == MINRX[playerid])
    {
        if(!IsPlayerInAnyVehicle(playerid))
            return Error(playerid, "You're no longer inside a Valid Player Vehicle.");

        new Float:x, Float:y, Float:z, Float:a;
        new Float:final = pvData[veh][cToyRotX][selectslot[playerid]] - 0.2;
        GetPlayerPos(playerid, x, y, z);
        GetVehicleZAngle(pvData[veh][cVeh], a);

        pvData[veh][cToyRotX][selectslot[playerid]] = final;
        DestroyDynamicObject(pvData[veh][cToy][selectslot[playerid]]);
    //  SendDebugMessage(playerid, "You've successfully adjusted Z position to %f", VehicleData[veh][cToyPosZ][selectslot[playerid]]);

        pvData[veh][cToy][selectslot[playerid]] = CreateDynamicObject(pvData[veh][cToyID][selectslot[playerid]], x, y, z, 0, 0, a, -1, -1, -1, 50.0, 0.0);

        AttachDynamicObjectToVehicle(pvData[veh][cToy][selectslot[playerid]], GetPlayerVehicleID(playerid), pvData[veh][cToyPosX][selectslot[playerid]], pvData[veh][cToyPosY][selectslot[playerid]], pvData[veh][cToyPosZ][selectslot[playerid]], pvData[veh][cToyRotX][selectslot[playerid]], pvData[veh][cToyRotY][selectslot[playerid]], pvData[veh][cToyRotZ][selectslot[playerid]]);

        UpdatePlayerStreamer(playerid);
    }
    if(textid == PLUSRY[playerid])
    {
        new Float:x, Float:y, Float:z, Float:a;
        new Float:final = pvData[veh][cToyRotY][selectslot[playerid]] + 0.2;
        GetPlayerPos(playerid, x, y, z);
        GetVehicleZAngle(pvData[veh][cVeh], a);

        pvData[veh][cToyRotY][selectslot[playerid]] = final;
        DestroyDynamicObject(pvData[veh][cToy][selectslot[playerid]]);
    //  SendDebugMessage(playerid, "You've successfully adjusted X Rotation to %f", VehicleData[veh][cToyRotY]][selectslot[playerid]]);

        pvData[veh][cToy][selectslot[playerid]] = CreateDynamicObject(pvData[veh][cToyID][selectslot[playerid]], x, y, z, 0, 0, a, -1, -1, -1, 50.0, 0.0);
        AttachDynamicObjectToVehicle(pvData[veh][cToy][selectslot[playerid]], GetPlayerVehicleID(playerid), pvData[veh][cToyPosX][selectslot[playerid]], pvData[veh][cToyPosY][selectslot[playerid]], pvData[veh][cToyPosZ][selectslot[playerid]], pvData[veh][cToyRotX][selectslot[playerid]], pvData[veh][cToyRotY][selectslot[playerid]], pvData[veh][cToyRotZ][selectslot[playerid]]);
        UpdatePlayerStreamer(playerid);
    }
    if(textid == MINRY[playerid])
    {
        new Float:x, Float:y, Float:z, Float:a;
        new Float:final = pvData[veh][cToyRotY][selectslot[playerid]] - 0.2;
        GetPlayerPos(playerid, x, y, z);
        GetVehicleZAngle(pvData[veh][cVeh], a);

        pvData[veh][cToyRotY][selectslot[playerid]] = final;
        DestroyDynamicObject(pvData[veh][cToy][selectslot[playerid]]);
    //  SendDebugMessage(playerid, "You've successfully adjusted X Rotation to %f", VehicleData[veh][cToyRotY]][selectslot[playerid]]);

        pvData[veh][cToy][selectslot[playerid]] = CreateDynamicObject(pvData[veh][cToyID][selectslot[playerid]], x, y, z, 0, 0, a, -1, -1, -1, 50.0, 0.0);
        AttachDynamicObjectToVehicle(pvData[veh][cToy][selectslot[playerid]],GetPlayerVehicleID(playerid), pvData[veh][cToyPosX][selectslot[playerid]], pvData[veh][cToyPosY][selectslot[playerid]], pvData[veh][cToyPosZ][selectslot[playerid]], pvData[veh][cToyRotX][selectslot[playerid]], pvData[veh][cToyRotY][selectslot[playerid]], pvData[veh][cToyRotZ][selectslot[playerid]]);
        UpdatePlayerStreamer(playerid);
    }
    if(textid == PLUSRZ[playerid])
    {
        new Float:x, Float:y, Float:z, Float:a;
        new Float:final = pvData[veh][cToyRotZ][selectslot[playerid]] + 0.2;
        GetPlayerPos(playerid, x, y, z);
        GetVehicleZAngle(pvData[veh][cVeh], a);

        pvData[veh][cToyRotZ][selectslot[playerid]] = final;
        DestroyDynamicObject(pvData[veh][cToy][selectslot[playerid]]);
    //  SendDebugMessage(playerid, "You've successfully adjusted Z Rotation to %f", VehicleData[veh][cToyRotZ]][selectslot[playerid]]);

        pvData[veh][cToy][selectslot[playerid]] = CreateDynamicObject(pvData[veh][cToyID][selectslot[playerid]], x, y, z, 0, 0, a, -1, -1, -1, 50.0, 0.0);
        AttachDynamicObjectToVehicle(pvData[veh][cToy][selectslot[playerid]], GetPlayerVehicleID(playerid), pvData[veh][cToyPosX][selectslot[playerid]], pvData[veh][cToyPosY][selectslot[playerid]], pvData[veh][cToyPosZ][selectslot[playerid]], pvData[veh][cToyRotX][selectslot[playerid]], pvData[veh][cToyRotY][selectslot[playerid]], pvData[veh][cToyRotZ][selectslot[playerid]]);
        UpdatePlayerStreamer(playerid);
    }
    if(textid == MINRZ[playerid])
    {
        new Float:x, Float:y, Float:z, Float:a;
        new Float:final = pvData[veh][cToyRotZ][selectslot[playerid]] - 0.2;
        GetPlayerPos(playerid, x, y, z);
        GetVehicleZAngle(pvData[veh][cVeh], a);

        pvData[veh][cToyRotZ][selectslot[playerid]] = final;
        DestroyDynamicObject(pvData[veh][cToy][selectslot[playerid]]);
    //  SendDebugMessage(playerid, "You've successfully adjusted Z Rotation to %f", VehicleData[veh][cToyRotY]][selectslot[playerid]]);

        pvData[veh][cToy][selectslot[playerid]] = CreateDynamicObject(pvData[veh][cToyID][selectslot[playerid]], x, y, z, 0, 0, a, -1, -1, -1, 50.0, 0.0);
        AttachDynamicObjectToVehicle(pvData[veh][cToy][selectslot[playerid]], GetPlayerVehicleID(playerid), pvData[veh][cToyPosX][selectslot[playerid]], pvData[veh][cToyPosY][selectslot[playerid]], pvData[veh][cToyPosZ][selectslot[playerid]], pvData[veh][cToyRotX][selectslot[playerid]], pvData[veh][cToyRotY][selectslot[playerid]], pvData[veh][cToyRotZ][selectslot[playerid]]);
        UpdatePlayerStreamer(playerid);
    }
    if(textid == MODFINISH[playerid])
    {
        HideModshopTD(playerid);
    }
	return 1;
}
