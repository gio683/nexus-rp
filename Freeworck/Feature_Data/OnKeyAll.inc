#include <YSI_Coding\y_hooks>

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
    // //Apa sajah
    // if(PRESSED(KEY_YES) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    // {
    //     static
    //         id = -1;        
    //     //Buy Bisnis menu
    //     if(pData[playerid][pInBiz] >= 0 && IsPlayerInRangeOfPoint(playerid, 2.5, bData[pData[playerid][pInBiz]][bPointX], bData[pData[playerid][pInBiz]][bPointY], bData[pData[playerid][pInBiz]][bPointZ]))
    //     {
    //         Bisnis_BuyMenu(playerid, pData[playerid][pInBiz]);
    //     }    
    // }  

    if(PRESSED(KEY_CROUCH) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
    {     
        callcmd::gate(playerid, "");   
    }    
    if(PRESSED(KEY_WALK) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        callcmd::gate(playerid, "");
    }          

    if(PRESSED(KEY_WALK) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {    
        if(IsPlayerInRangeOfPoint(playerid, 3.0, -1061.6097,-1195.5486,129.8281))
        {
            Dialog_Show(playerid, BuyPlantx, DIALOG_STYLE_TABLIST_HEADERS, ""LIGHT_BLUE""SERVER_NAME""WHITE" - Buy Bibit", "Tanaman\tHarga\nBeras\t$2\nJagung\t$1\nCabai\t$2\nGaram\t$2", "Pilih", "Kembali");
            //Dialog_Show(playerid, Locker_Petani, DIALOG_STYLE_LIST, ""LIGHT_BLUE""SERVER_NAME""WHITE" - Locker Petani", "Duty Petani\nBeli Seeds", "Pilih", "Kembali");
        }

        if(IsPlayerInRangeOfPoint(playerid, 1, 860.8218,-1245.3116,14.7578) || IsPlayerInRangeOfPoint(playerid, 1,860.8156,-1255.5951,14.7646))
        {
            Dialog_Show(playerid, Pekerjaan_Petani, DIALOG_STYLE_TABLIST_HEADERS, ""LIGHT_BLUE""SERVER_NAME""WHITE" - Proses", "Nama\tBahan\nBibit Padi\t5 Beras\nTepung\t5 Jagung\nSambel\t5 Cabai\nGula\t5 Garam", "Pilih", "Keluar");
        }
        
        new plantid = PlantNearest(playerid);

        if(plantid != -1)
        {
            new hours, minutes, seconds;
            GetElapsedTime(PlantData[plantid][PlantTime], hours, minutes, seconds);
            if(PlantData[plantid][PlantTime]) return ErrorMsg(playerid, sprintf("%s ini siap di panen dalam %02d:%02d:%02d lagi", getplantname(PlantData[plantid][PlantType]), hours, minutes, seconds));
            if(PlantData[plantid][PlantHarvest]) return ErrorMsg(playerid, "Tanaman ini sedang di panen oleh seseorang");
            if(AccountData[playerid][pEnergy] < 17) return ErrorMsg(playerid, "Kamu terlalu lelah untuk melakukan pekerjaan saat ini");
            if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return 1;
            if(AccountData[playerid][pHarvest] != -1) 
            {
                ErrorMsg(playerid, "Kamu dalam proses memanen");
                return 1;
            }
            PlantData[plantid][PlantHarvest] = 1;
            AccountData[playerid][pBladder] += 3;
            TogglePlayerControllable(playerid, 0);
            AccountData[playerid][pHarvest] = plantid;
            defer HarvestPlant(playerid, plantid);
            ShowProgressbar(playerid, "Harvesting Plant", 10);         
            ApplyAnimation(playerid, "BOMBER", "BOM_Plant", 4.1, 0, 0, 0, 0, 0, 1);
        }
        else
        {
            if(IsAtLadangFarmer(playerid))
            {
                Dialog_Show(playerid, Menanam, DIALOG_STYLE_LIST, ""LIGHT_BLUE""SERVER_NAME""WHITE" - Plant Option", "Padi\nJagung\nCabai\nGaram", "Pilih", "Kembali");
            }
        }
    } 

	if(PRESSED(KEY_WALK) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{    
        //DEALER
        if(IsPlayerInRangeOfPoint(playerid, 1.5, 1724.4940,-1129.0198,24.1931))
        {    
            SetPlayerCameraPos(playerid,1727.763793,-1133.132568,29.712179);
            SetPlayerCameraLookAt(playerid,1728.697998,-1127.614746,28.501165);
            TogglePlayerControllable(playerid, 0);

            ViewingMicksCar[playerid] = 0;
            
            ViewingMicksCarID[playerid] = CreateVehicle(MicksVehicleData[0][0], 1728.3624,-1126.5073,28.0204,129.3938, 0, 0, -1);

            static cstr[500];
            format(cstr, sizeof(cstr), sprintf("~y~%s - ~g~$%d", GetVehicleModelName(MicksVehicleData[ViewingMicksCar[playerid]][0]), MicksVehicleData[ViewingMicksCar[playerid]][1]));
            PlayerTextDrawSetString(playerid, VEHCILEBUY[playerid][24], cstr);
            PlayerTextDrawSetString(playerid, VEHCILEBUY[playerid][23], sprintf("~p~%.2f~y~ KG", GetVehicleMaxKillo(GetVehicleModel(ViewingMicksCarID[playerid]))));

            ViewDealer[playerid] = 1;
            ShowPlayerDealer(playerid, true);   
        } 
        //drack work
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, -772.0991,2425.4258,157.1581))
        {
            new string[10000];
            format(string, sizeof(string), "Produk\nBerlian\nGold");
            Dialog_Show(playerid, JUAL_DRACKWORK, DIALOG_STYLE_TABLIST_HEADERS, "Nexus Drack Work - Ilegal Goods", string, "Jual", "Batal");
        }                             
        //gudang
        //sewa
        else if(IsPlayerInRangeOfPoint(playerid, 1.0, 1124.2157,-2030.0160,-16.6710))
        {
            Dialog_Show(playerid, Dinasker, DIALOG_STYLE_LIST,""WHITE"Balai Kota Nexus", ""WHITE"Sewa Gudang ("LIGHTGREEN"$1000"WHITE")\n"WHITE"Perpanjang Gudang ("LIGHTGREEN"$500"WHITE")", "Select", "Close");
        }           
        //slots
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, 1962.3385,1025.4390,992.4688))
        {
            callcmd::slotsdayy(playerid, "");
        } 
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, 1958.0303,1025.3348,992.4688))
        {
            callcmd::slotsdayy(playerid, "");
        } 
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, 1958.0219,1009.8270,992.4688))
        {
           callcmd::slotsdayy(playerid, "");
        } 
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, 1962.3309,1009.8734,992.4688))
        {
            callcmd::slotsdayy(playerid, "");
        }    
        //TAILOR
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, 1953.7185,-2098.7083,1017.6896))
        {
            callcmd::benganjykol(playerid, "");
        } 
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, 1953.7185,-2103.5674,1017.6896))
        {
            callcmd::benganjykol(playerid, "");
        } 
        else if(IsPlayerInRangeOfPoint(playerid, 1.5,1953.7174,-2108.1069,1017.6896))
        {
           callcmd::benganjykol(playerid, "");
        } 
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, 1953.7179,-2112.8953,1017.6896))
        {
            callcmd::benganjykol(playerid, "");
        }                                          
        //gunakana
        else if(IsPlayerInRangeOfPoint(playerid, 3.0, 395.6922,-1912.4735,7.8359))
        {
            if(AccountData[playerid][pWarehouseTime] <= gettime()) return ErrorMsg(playerid, "Kamu belum menyewa gudang");
            Warehouse_Show(playerid, playerid);
        }        
        //pedgang
        else if(IsPlayerInRangeOfPoint(playerid, 1, 2341.84,942.01,12.41))
        {               
            ShowListMenu(playerid);
        } 
        else if(IsPlayerInRangeOfPoint(playerid, 1, 2338.03,943.18,12.41))
        {               
            ShowListMenu(playerid);
        } 
        //medic                
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, 1256.1146,-1280.8726,1061.1492))
        {               
            if(GetMoney(playerid) < 1000)
                return ErrorMsg(playerid, "Anda tidak memiliki uang sebanyak $1000!");

            Inventory_Add(playerid, "Obat Stress", 1241, 1);
            TakeMoney(playerid, 1500);
        }  
        else if(IsPlayerInRangeOfPoint(playerid, 2.0, 1020.5152,-1953.6028,13.1335))
        {
            if(!GetOwnedVeh(playerid)) return Error(playerid, "You don't own any vehicle.");
            new vid, _tmpstring[128], count = GetOwnedVeh(playerid), CMDSString[512];
            CMDSString = "";
            strcat(CMDSString,"No\tModel Kendaraan\tNomor Plat\t\tBiaya Pelepasan\n",sizeof(CMDSString));
            Loop(itt, (count + 1), 1)
            {
                vid = ReturnPlayerVehID(playerid, itt);

                if(itt == count)
                {
                    format(_tmpstring, sizeof(_tmpstring), "{ffffff}[%d]\t%s{ffffff}\t%s\t\t"LG_E"$550\n", pvData[vid][cID], GetVehicleModelName(pvData[vid][cModel]), pvData[vid][cPlate]);
                }
                else format(_tmpstring, sizeof(_tmpstring), "{ffffff}[%d]\t%s{ffffff}\t%s\t\t"LG_E"$550\n", pvData[vid][cID], GetVehicleModelName(pvData[vid][cModel]), pvData[vid][cPlate]);
                strcat(CMDSString, _tmpstring);
            }
            ShowPlayerDialog(playerid, DIALOG_INSURANCE, DIALOG_STYLE_TABLIST_HEADERS, "Nexus - Ansuransi Kendaraan", CMDSString, "Pilih", "Batal");
        }


        else if(IsPlayerInRangeOfPoint(playerid, 2.0, -79.4644,-1557.1416,2.6107))
        {
            ShowImpoundedVehicle(playerid);
        }

        //KANABIS
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2836.4294,-1468.5045,135.9812))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2823.7151,-1470.9811,136.8218))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2806.7148,-1481.0427,138.6385))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2806.7148,-1481.0427,138.6385))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2802.9819,-1494.5049,139.2156))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2815.2695,-1509.3052,139.2891))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2830.0269,-1520.5564,139.0549))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2840.6082,-1504.2023,138.1042))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2861.0908,-1503.9076,137.2408))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2879.5950,-1500.9926,136.4182))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2879.5950,-1500.9926,136.4182))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2870.1135,-1518.5775,137.8279))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2859.1875,-1560.3024,140.6413))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2860.1831,-1532.3977,138.6449))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2,-2847.4250,-1538.8014,139.2198))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2842.0071,-1549.5732,140.0441))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2841.1223,-1558.7813,140.7024))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2839.5535,-1567.9039,141.2988))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2841.8259,-1584.6504,141.3203))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2841.8259,-1584.6504,141.3203))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2826.9104,-1585.0563,141.3203))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2812.4966,-1568.6724,141.3203))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2809.4194,-1554.9519,140.4881))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2,-2823.7114,-1543.7502,139.7484))//ambilkanabis
        {
            callcmd::ambilkanabisdaysamp(playerid, "");
        }  
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2183.6763,717.2682,53.8938))//proses kanabis
        {
            callcmd::olahkanabisdaysamp(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 2, -2179.4224,717.2689,53.8917))//proses kaanbis
        {
            callcmd::olahkanabisdaysamp(playerid, "");
        }  

        //bm
        else if(IsPlayerInRangeOfPoint(playerid, 2.0, -771.5418,2417.7898,157.1581))
        {
            callcmd::creategundday(playerid, "");
        }

        //recyle
        else if(IsPlayerInRangeOfPoint(playerid, 5, -1461.0154,2583.7986,28.9015))// Recycler_Vars[sortirrecycler][0]
        {
            if(AreaSOR[playerid][0]== 1) return callcmd::sortirboxmats(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 5, -1471.6279,2583.7410,28.9015))// Recycler_Vars[sortirrecycler][1]
        {
            if(AreaSOR[playerid][1]== 1) return callcmd::sortirboxmats(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 5, -1484.9822,2583.9338,28.9015))// Recycler_Vars[sortirrecycler][2]
        {
            if(AreaSOR[playerid][2]== 1) return callcmd::sortirboxmats(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 5, -1447.6682,2583.7825,28.9015))// Recycler_Vars[sortirrecycler][3]
        {
            if(AreaSOR[playerid][3]== 1) return callcmd::sortirboxmats(playerid, "");
        }

        else if(IsPlayerInRangeOfPoint(playerid, 3, -1446.7307, 2623.3508, 28.9015))// Recycler_Vars[takebox][0]
        {
            if(AreaBOX[playerid][0]== 1) return callcmd::takerecyclerbox(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, -1468.0809, 2632.4773, 28.9015))// Recycler_Vars[takebox][1]
        {
            if(AreaBOX[playerid][1]== 1) return callcmd::takerecyclerbox(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, -1495.9531, 2618.5857, 28.9015))// Recycler_Vars[takebox][2]
        {
            if(AreaBOX[playerid][2]== 1) return callcmd::takerecyclerbox(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, -1484.6500, 2626.7891, 28.9015))// Recycler_Vars[takebox][3]
        {
            if(AreaBOX[playerid][3]== 1) return callcmd::takerecyclerbox(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, -1431.7952, 2613.8110, 28.9015))// Recycler_Vars[takebox][4]
        {
            if(AreaBOX[playerid][4]== 1) return callcmd::takerecyclerbox(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, -1435.1506, 2631.1768, 28.9015))// Recycler_Vars[takebox][5]
        {
            if(AreaBOX[playerid][5]== 1) return callcmd::takerecyclerbox(playerid, "");
        }         

        else if(IsPlayerInDynamicArea(playerid, Recycler_Vars[daurulang][0]))
        {
            callcmd::daurulangbox(playerid, "");         
        }         
        else if(IsPlayerInDynamicArea(playerid, Recycler_Vars[daurulang][1]))
        {
            callcmd::daurulangbox(playerid, "");           
        }         
        else if(IsPlayerInDynamicArea(playerid, Recycler_Vars[daurulang][2]))
        {
            callcmd::daurulangbox(playerid, "");            
        }
        else if(IsPlayerInDynamicArea(playerid, Recycler_Vars[daurulang][3]))
        {
            callcmd::daurulangbox(playerid, "");            
        }

        //kayu
        else if(IsPlayerInRangeOfPoint(playerid, 1, -552.5690,-166.8710,78.4063))
        {
            callcmd::potongkayuday(playerid, "");             
        }
        else if(IsPlayerInRangeOfPoint(playerid, 1, -545.3589,-166.1390,78.4063))
        {
            callcmd::potongkayuday(playerid, "");   
        }
        else if(IsPlayerInRangeOfPoint(playerid, 1, -535.6589,-165.0362,78.4063))
        {
            callcmd::potongkayuday(playerid, "");   
        }
        else if(IsPlayerInRangeOfPoint(playerid, 1, -527.8782,-157.9109,77.5168))
        {
            callcmd::potongkayuday(playerid, "");   
        }
        else if(IsPlayerInRangeOfPoint(playerid, 1, -532.6939,-157.7866,77.6926))
        {
            callcmd::potongkayuday(playerid, "");   
        }
        else if(IsPlayerInRangeOfPoint(playerid, 1, -544.9431,-158.0317,77.8213))
        {
            callcmd::potongkayuday(playerid, "");   
        }         

        else if(IsPlayerInRangeOfPoint(playerid, 3, -533.8721,-182.9907,79.0046))
        {
            callcmd::proseskayuday(playerid, "");
        }

        else if(IsPlayerInRangeOfPoint(playerid, 3, -533.8743,-176.0377,78.9846))
        {
            callcmd::proseskayuday(playerid, "");
        }

        else if(IsPlayerInRangeOfPoint(playerid, 3, -539.8812,-176.0185,78.9846))
        {
            callcmd::proseskayuday(playerid, "");
        }

        else if(IsPlayerInRangeOfPoint(playerid, 3, -539.8749,-183.1162,79.0046))
        {
            callcmd::proseskayuday(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, -546.3734,-183.0134,78.9946))
        {
            callcmd::proseskayuday(playerid, "");
        }

        else if(IsPlayerInRangeOfPoint(playerid, 3, -546.3726,-176.0849,78.9746))
        {
            callcmd::proseskayuday(playerid, "");
        }

        else if(IsPlayerInRangeOfPoint(playerid, 3, -552.3727,-176.1035,78.9746))
        {
            callcmd::proseskayuday(playerid, "");
        }

        else if(IsPlayerInRangeOfPoint(playerid, 3, -552.3723,-183.0845,78.9946))
        {
            callcmd::proseskayuday(playerid, "");
        } 

        //minyak
        else if(IsPlayerInRangeOfPoint(playerid, 3, 267.1110,1344.5775,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 271.8786,1347.8354,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 276.0136,1344.5802,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3,286.7059,1336.8816,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 286.6672,1338.7766,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 286.7080,1343.6483,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 286.6667,1345.4875,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 286.7079,1349.8446,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3,286.6651,1351.8483,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 286.7076,1357.6288,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 286.6592,1359.6442,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 286.7064,1364.8593,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 286.6672,1366.6675,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3,286.6953,1372.7306,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 286.6654,1374.7360,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 286.7061,1380.2324,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 286.6678,1382.2014,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 286.7076,1388.2010,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3,286.6674,1390.1317,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 286.7048,1396.1743,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 286.6679,1397.9862,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 271.7975,1392.7133,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 276.0151,1388.1483,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3,267.1106,1388.1152,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 271.8436,1371.1244,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 276.0147,1366.4136,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 267.1021,1366.4138,10.5859))
        {
            callcmd::kerjaminyak1(playerid, "");
        }  
        else if(IsPlayerInRangeOfPoint(playerid, 3, 245.9554,1435.1583,23.3703))
        {
            callcmd::saringminyak(playerid, "");
        }

        else if(IsPlayerInRangeOfPoint(playerid, 3, 245.9404,1410.4113,23.3703))
        {
            callcmd::saringminyak(playerid, "");
        }

        else if(IsPlayerInRangeOfPoint(playerid, 3, 245.9491,1385.8496,23.3703))
        {
            callcmd::saringminyak(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 245.9520,1361.1824,23.3703))
        {
            callcmd::saringminyak(playerid, "");
        } 


        //SUSU JANDA
        else if(IsPlayerInRangeOfPoint(playerid, 3, -351.824127, -1031.962402, 58.352191))
        {
            callcmd::perasusujand(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, 347.993957, -1031.962402, 58.352191))
        {
            callcmd::perasusujand(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, -354.954162, -1031.962402, 58.352191))
        {
            callcmd::perasusujand(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, -358.234191, -1031.962402, 58.352191))
        {
            callcmd::perasusujand(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, -363.092926, -1032.418701, 58.352191))
        {
            callcmd::perasusujand(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, -366.342071, -1033.717529, 58.352191))
        {
            callcmd::perasusujand(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, -369.470916, -1034.968627, 58.352191))
        {
            callcmd::perasusujand(playerid, "");
        }
        else if(IsPlayerInRangeOfPoint(playerid, 3, -342.19, -1052.62, 59.25))
        {
            callcmd::olahsusujan(playerid, "");
        }
        //rumah
        else if(IsPlayerInRangeOfPoint(playerid, 1, 1816.1577,1408.2871,2022.4224))
        {
            if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse]))
                if(pData[playerid][pFaction] != 1)
                    return ErrorMsg(playerid, "Kamu bukan pemilik rumah.");
            House_OpenLemari(playerid, pData[playerid][pInHouse]);
            return 1;
        }
        else if(IsPlayerInRangeOfPoint(playerid, 1,  -2901.8762,2190.1040,27.7491))
        {
            if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse]))
                if(pData[playerid][pFaction] != 1)
                    return ErrorMsg(playerid, "Kamu bukan pemilik rumah.");
            House_OpenLemari(playerid, pData[playerid][pInHouse]);
            return 1;
        }
        else if(IsPlayerInRangeOfPoint(playerid, 1,  2501.1758,-1065.4625,1070.2188))
        {
            if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse]))
                if(pData[playerid][pFaction] != 1)
                    return ErrorMsg(playerid, "Kamu bukan pemilik rumah.");
            House_OpenLemari(playerid, pData[playerid][pInHouse]);
            return 1;
        }
        else if(IsPlayerInRangeOfPoint(playerid, 1,  2046.6123,1267.1412,-90.7281))
        {
            if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse]))
                if(pData[playerid][pFaction] != 1)
                    return ErrorMsg(playerid, "Kamu bukan pemilik rumah.");
            House_OpenLemari(playerid, pData[playerid][pInHouse]);
            return 1;
        }
        else if(IsPlayerInRangeOfPoint(playerid, 1,  910.8777,-1023.5876,16.0647))
        {
            if(!Player_OwnsHouse(playerid, pData[playerid][pInHouse]))
                if(pData[playerid][pFaction] != 1)
                    return ErrorMsg(playerid, "Kamu bukan pemilik rumah.");
            House_OpenLemari(playerid, pData[playerid][pInHouse]);
            return 1;
        }

        //fleeca
        else if(IsPlayerInRangeOfPoint(playerid, 2, 2186.45,920.59,11.52))
        {
            Dialog_Show(playerid, DIALOG_MENUFLEECA, DIALOG_STYLE_LIST, ""LIGHT_BLUE""SERVER_NAME""WHITE" - Fleeca Bank", "Register Account\t$150\nAccount\t-", "Pilih", "Kembali");
        }       

        new wid = Garbage_Nearest(playerid);
        //-------------------------------------------- [ Sampah ] -----------------------------------------------------------
        if((wid != -1))
        {
            if (GarbageData[wid][garbageCapacity] < 1)
                return ErrorMsg(playerid, "This garbage bin is empty.");

            if(AccountData[playerid][pHunger] < 15 || AccountData[playerid][pEnergy] < 15) return ErrorMsg(playerid, "Kamu terlalu lelah untuk melakukan pekerjaan saat ini");
            if(pData[playerid][pProgress] == 0)
            {
                ShowProgressbar(playerid, "Pickup Garbage", 6);
                SetTimerEx("GarbageSampah", 6000, false, "dd", playerid); 
                ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, true, false, false, false, 0, true);
            }
        }                            
        return 1;                                      
	}

    if(PRESSED(KEY_SECONDARY_ATTACK))
    {
        if (AccountData[playerid][pHoldWeapon] != 0)
        {
            new weaponid = AccountData[playerid][pHoldWeapon];
            if(Inventory_HasItem(playerid, "Magazine"))
            {
                if (!weaponid)
                    return ErrorMsg(playerid, "Kamu tidak memegang senjata kosong.");

                PlayerPlaySoundEx(playerid, 1131);
                Inventory_Remove(playerid, "Magazine");

                switch (weaponid)
                {
                    case 22:
                    {
                        HoldWeapon(playerid, 0);
                        PlayerPlaySoundEx(playerid, 36401);

                        AccountData[playerid][pUsedMagazine] = 1;
                        PlayReloadAnimation(playerid, weaponid);

                        GiveWeaponToPlayer(playerid, weaponid, 60);

                    }
                    case 23:
                    {
                        HoldWeapon(playerid, 0);
                        PlayerPlaySoundEx(playerid, 36401);

                        AccountData[playerid][pUsedMagazine] = 1;
                        PlayReloadAnimation(playerid, weaponid);

                        GiveWeaponToPlayer(playerid, weaponid, 60);

                    }
                    case 24:
                    {
                        HoldWeapon(playerid, 0);
                        PlayerPlaySoundEx(playerid, 36401);

                        AccountData[playerid][pUsedMagazine] = 1;
                        PlayReloadAnimation(playerid, weaponid);

                        GiveWeaponToPlayer(playerid, weaponid, 65);

                    }
                    case 25:
                    {
                        HoldWeapon(playerid, 0);
                        PlayerPlaySoundEx(playerid, 36401);

                        AccountData[playerid][pUsedMagazine] = 1;
                        PlayReloadAnimation(playerid, weaponid);

                        GiveWeaponToPlayer(playerid, weaponid, 30);

                    }
                    case 26:
                    {
                        HoldWeapon(playerid, 0);
                        PlayerPlaySoundEx(playerid, 36401);

                        AccountData[playerid][pUsedMagazine] = 1;
                        PlayReloadAnimation(playerid, weaponid);

                        GiveWeaponToPlayer(playerid, weaponid, 60);

                    }
                    case 28:
                    {
                        HoldWeapon(playerid, 0);
                        PlayerPlaySoundEx(playerid, 36401);

                        AccountData[playerid][pUsedMagazine] = 1;
                        PlayReloadAnimation(playerid, weaponid);

                        GiveWeaponToPlayer(playerid, weaponid, 50);

                    }
                    case 29:
                    {
                        HoldWeapon(playerid, 0);
                        PlayerPlaySoundEx(playerid, 36401);

                        AccountData[playerid][pUsedMagazine] = 1;
                        PlayReloadAnimation(playerid, weaponid);

                        GiveWeaponToPlayer(playerid, weaponid, 60);

                    }
                    case 30:
                    {
                        HoldWeapon(playerid, 0);
                        PlayerPlaySoundEx(playerid, 36401);

                        AccountData[playerid][pUsedMagazine] = 1;
                        PlayReloadAnimation(playerid, weaponid);

                        GiveWeaponToPlayer(playerid, weaponid, 60);

                    }
                    case 31:
                    {
                        HoldWeapon(playerid, 0);
                        PlayerPlaySoundEx(playerid, 36401);

                        AccountData[playerid][pUsedMagazine] = 1;
                        PlayReloadAnimation(playerid, weaponid);

                        GiveWeaponToPlayer(playerid, weaponid, 60);

                    }
                    case 33:
                    {
                        HoldWeapon(playerid, 0);
                        PlayerPlaySoundEx(playerid, 36401);

                        AccountData[playerid][pUsedMagazine] = 1;
                        PlayReloadAnimation(playerid, weaponid);

                        GiveWeaponToPlayer(playerid, weaponid, 25);

                    }
                    case 34:
                    {
                        HoldWeapon(playerid, 0);
                        PlayerPlaySoundEx(playerid, 36401);

                        AccountData[playerid][pUsedMagazine] = 1;
                        PlayReloadAnimation(playerid, weaponid);

                        GiveWeaponToPlayer(playerid, weaponid, 25);

                    }
                    default:
                    {
                        return ErrorMsg(playerid, "Kamu tidak dapat memasang magazine ke senjata ini.");
                    }
                }
            }
            else ErrorMsg(playerid, "Kamu tidak memiliki magazine");
        }
        return 1;
    }   
    if (PRESSED(KEY_CTRL_BACK) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        PutWeaponInventory(playerid);
    }     
	return 1;
}

