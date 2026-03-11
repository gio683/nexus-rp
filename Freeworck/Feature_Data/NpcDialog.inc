#include <YSI_Coding\y_hooks>

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
	if(PRESSED(KEY_WALK) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{    
		//ACTOR MILK
        if(IsPlayerInRangeOfPoint(playerid, 1.5, -354.0108,-1058.6599,59.8825))
        { 
        	PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][15], "Milk Squeezer"); //nama pekerjan contoh (milk)
        	PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][18], "Adam Horn"); //nama npc
        	PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Hello %s Are you coming to work with me?", GetRPName(playerid))); //talking sih npc
        	PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][20], "Yes for work"); //berkerja
        	PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][21], "Sorry I didn't make it"); //membatalkan
			SetPlayerCameraPos(playerid,-354.094055,-1057.661254,60.384418);
			SetPlayerCameraLookAt(playerid,-353.984222,-1058.681640,60.424449); //acotr sapi        	
            forex(i, 22) 
            {
                PlayerTextDrawShow(playerid, NpcDialogPixel[playerid][i]);
            }        	
            SelectTextDraw(playerid, COLOR_BLUE);
        }
        //PC RECYLE
        else if(IsPlayerInRangeOfPoint(playerid, 2.5, -1485.6719, 2594.7810, 28.9015))
        { 
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][15], "Recycle"); //nama pekerjan contoh (milk)
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][18], "Work Desktop"); //nama npc
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Hello %s Do you want to work want to work? beep", GetRPName(playerid))); //talking sih npc
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][20], "Accept work"); //berkerja
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][21], "Sorry it didn't happen"); //membatalkan
            SetPlayerCameraPos(playerid,-1485.837646,2594.055908,29.011497);
            SetPlayerCameraLookAt(playerid,-1486.357299,2595.956054,28.861494); //recyle         
            forex(i, 22) 
            {
                PlayerTextDrawShow(playerid, NpcDialogPixel[playerid][i]);
            }           
            SelectTextDraw(playerid, COLOR_BLUE);
        }
        //ACTOR MINER
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, 638.8296,851.9008,-42.9609))
        { 
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][15], "Miner"); //nama pekerjan contoh (milk)
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][18], "Drem Joh"); //nama npc
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Hello %s Are you coming to work with me?", GetRPName(playerid))); //talking sih npc
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][20], "Yes for work"); //berkerja
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][21], "Sorry I didn't make it"); //membatalkan
            SetPlayerCameraPos(playerid,638.875427,850.762878,-42.320968);
            SetPlayerCameraLookAt(playerid,638.785156,851.723022,-42.300971); //Cam Miner          
            forex(i, 22) 
            {
                PlayerTextDrawShow(playerid, NpcDialogPixel[playerid][i]);
            }           
            SelectTextDraw(playerid, COLOR_BLUE);
        }        
        //ACTOR TAILOR
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, 1938.33, -2111.35, 1017.69))
        { 
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][15], "Tailor"); //nama pekerjan contoh (milk)
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][18], "Andres"); //nama npc
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Hello %s Are you coming to work with me?", GetRPName(playerid))); //talking sih npc
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][20], "Yes for work"); //berkerja
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][21], "Sorry I didn't make it"); //membatalkan
            SetPlayerCameraPos(playerid,1938.306030,-2110.327880,1018.459899);
            SetPlayerCameraLookAt(playerid,1938.355834,-2111.097900,1018.379577); //CAM TAILOR     
            forex(i, 22) 
            {
                PlayerTextDrawShow(playerid, NpcDialogPixel[playerid][i]);
            }           
            SelectTextDraw(playerid, COLOR_BLUE);
        } 
        //ACTOR MULTIJOB
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, -2521.2703,-624.9352,132.7835))
        { 
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][15], "Electrician"); //nama pekerjan contoh (milk)
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][18], "Gung"); //nama npc
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Hello %s Are you coming to work with me?", GetRPName(playerid))); //talking sih npc
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][20], "Yes for work"); //berkerja
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][21], "Sorry I didn't make it"); //membatalkan
            SetPlayerCameraPos(playerid,-2521.237548,-623.753906,133.351287);
            SetPlayerCameraLookAt(playerid,-2521.298339,-624.843261,133.391296); //Cam PLN 
            forex(i, 22) 
            {
                PlayerTextDrawShow(playerid, NpcDialogPixel[playerid][i]);
            }           
            SelectTextDraw(playerid, COLOR_BLUE);
        }
        //ACTOR MINYAK
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, 253.6719,1452.0332,10.5859))
        { 
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][15], "Oil Man"); //nama pekerjan contoh (milk)
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][18], "Jack"); //nama npc
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Hello %s Are you coming to work with me?", GetRPName(playerid))); //talking sih npc
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][20], "Yes for work"); //berkerja
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][21], "Sorry I didn't make it"); //membatalkan
            SetPlayerCameraPos(playerid,254.707427,1452.011840,11.405943);
            SetPlayerCameraLookAt(playerid,253.637374,1452.071899,11.225942); //CAM Minyak
            forex(i, 22) 
            {
                PlayerTextDrawShow(playerid, NpcDialogPixel[playerid][i]);
            }           
            SelectTextDraw(playerid, COLOR_BLUE);
        }
        //ACTOR LUMBERJACK
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, -551.8381,-194.0352,78.4063))
        { 
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][15], "LumberJack"); //nama pekerjan contoh (milk)
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][18], "Embas"); //nama npc
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Hello %s Are you coming to work with me?", GetRPName(playerid))); //talking sih npc
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][20], "Yes for work"); //berkerja
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][21], "Sorry I didn't make it"); //membatalkan
            SetPlayerCameraPos(playerid,-551.988464,-193.307571,79.176246);
            SetPlayerCameraLookAt(playerid,-551.838684,-194.037567,79.126258); //CAM Kayu
            forex(i, 22) 
            {
                PlayerTextDrawShow(playerid, NpcDialogPixel[playerid][i]);
            }           
            SelectTextDraw(playerid, COLOR_BLUE);
        }
        //ACTOR FARMER
        else if(IsPlayerInRangeOfPoint(playerid, 1.5, -382.5040,-1430.7963,25.7266))
        { 
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][15], "Farmer"); //nama pekerjan contoh (milk)
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][18], "Jogn"); //nama npc
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][19], sprintf("Hello %s Are you coming to work with me?", GetRPName(playerid))); //talking sih npc
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][20], "Yes for work"); //berkerja
            PlayerTextDrawSetString(playerid, NpcDialogPixel[playerid][21], "Sorry I didn't make it"); //membatalkan
            SetPlayerCameraPos(playerid,-380.702178,-1430.514648,26.316576);
            SetPlayerCameraLookAt(playerid,-381.722259,-1430.534667,26.226572); //Cam farmer
            forex(i, 22) 
            {
                PlayerTextDrawShow(playerid, NpcDialogPixel[playerid][i]);
            }           
            SelectTextDraw(playerid, COLOR_BLUE);
        }

        ////PASE 2 CLIK BUTTON 4
        //ACTOR BUS
        else if(IsPlayerInRangeOfPoint(playerid, 3, 2131.2510,-2170.4121,13.6303))
        { 
            PlayerTextDrawSetString(playerid, NPCDIALOG2[playerid][15], "Driver Bus"); //nama pekerjan contoh (milk)
            PlayerTextDrawSetString(playerid, NPCDIALOG2[playerid][18], "Albert"); //nama npc
            PlayerTextDrawSetString(playerid, NPCDIALOG2[playerid][19], sprintf("Hello %s Are you coming to work with me?", GetRPName(playerid))); //talking sih npc
            PlayerTextDrawSetString(playerid, NPCDIALOG2[playerid][20], "Yes Sir, I Driver A"); //opsi 1
            PlayerTextDrawSetString(playerid, NPCDIALOG2[playerid][21], "Yes Sir, I Driver B"); //opsi 2
            PlayerTextDrawSetString(playerid, NPCDIALOG2[playerid][28], "Yes Sir, I Driver C"); //opsi 3
            PlayerTextDrawSetString(playerid, NPCDIALOG2[playerid][29], "don't go to work on the bus"); //opsi 4
            SetPlayerCameraPos(playerid,2131.681396,-2171.322998,14.244381);
            SetPlayerCameraLookAt(playerid,2131.221679,-2170.412109,14.104376); //CAM Bus
            forex(i, 30) 
            {
                PlayerTextDrawShow(playerid, NPCDIALOG2[playerid][i]);
            }           
            SelectTextDraw(playerid, COLOR_BLUE);
        }        
    }    	
	return 1;
}	

Function:CloseTalkingNpc(playerid)
{
    // ShowHbeAll(playerid);
    forex(i, 22) 
    {
        PlayerTextDrawHide(playerid, NpcDialogPixel[playerid][i]);
    }    
    forex(i, 30) 
    {
        PlayerTextDrawHide(playerid, NPCDIALOG2[playerid][i]);
    }       	
	CancelSelectTextDraw(playerid);
    SetCameraBehindPlayer(playerid);
    return 1;
}