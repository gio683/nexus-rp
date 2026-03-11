
public OnPlayerSelectionMenuResponse(playerid, extraid, response, listitem, modelid)
{
	switch(extraid)
	{       
        case MODEL_SELECTION_Barricade:
	    {
	        if(response)
	        {
                static
				Float:fX,Float:fY,Float:fZ;
			
                new index;
                if((index = Barricade_Create(playerid, 2, modelid, "-")) != -1) 
                {
                    SendFactionMessage(1, COLOR_RADIO, "RADIO: %s has dropped a roadblock at %s. (( ID %d ))", ReturnName(playerid), GetLocation(fX, fY, fZ), index);
                    pData[playerid][pEditingMode] = 2;
                    pData[playerid][pEditRoadblock] = index;
                    EditDynamicObject(playerid, BarricadeData[index][cadeObject]);
                }
                else 
                {
                    Error(playerid, "Roadblock sudah mencapai batas maksimal ("#MAX_DYNAMIC_ROADBLOCK" roadblock).");
                }
			}
	    }  
        case MODEL_SELECTION_MODSHOP:
        {
            if(response)
            {

                if(Inventory_Count(playerid, "Component") < 35) return Error(playerid, "Component anda kurang (Need 35)!");
                Inventory_Remove(playerid, "Component", 35);

                new Float:pX, Float:pY, Float:pZ, Float:pA;

                new x = Vehicle_Nearest(playerid);
                pvData[x][cToyID][selectslot[playerid]] = modelid;
                GetPlayerPos(playerid, pX, pY, pZ);
                GetVehicleZAngle(pvData[x][cVeh], pA);

                pvData[x][cToyPosX][selectslot[playerid]] = 0.00000;
                pvData[x][cToyPosY][selectslot[playerid]] = 0.00000;
                pvData[x][cToyPosZ][selectslot[playerid]] = 0.00000;
                pvData[x][cToyRotX][selectslot[playerid]] = 0.00000;
                pvData[x][cToyRotY][selectslot[playerid]] = 0.00000;
                pvData[x][cToyRotZ][selectslot[playerid]] = 0.00000;
                pvData[x][cToy][selectslot[playerid]] = CreateDynamicObject(modelid,pX,pY,pZ,0,0,pA);
                pvEdit[playerid] = 1;
                new carid = GetPlayerVehicleID(playerid);
                AttachDynamicObjectToVehicle(pvData[x][cToy][selectslot[playerid]], carid, 0, 0, 0, 0, 0, 0);

                GetDynamicObjectPos(pvData[x][cToy][selectslot[playerid]], pvPos[playerid][0], pvPos[playerid][1], pvPos[playerid][2]);
                GetDynamicObjectRot(pvData[x][cToy][selectslot[playerid]], pvRot[playerid][0], pvRot[playerid][1], pvRot[playerid][2]);

                SendClientMessage(playerid, ARWIN, "INFO: {FFFFFF}You've successfully purchase Vehicle Modifications!");
                SendClientMessage(playerid, ARWIN, "HINT: {FFFFFF}Type {FFFF00}/vtoys {FFFFFF}For manage!");
            }
        }          
        case MODEL_SELECTION_SAPDFemale:
        {
            if(response)
	        {
                pData[playerid][pFacSkin] = modelid;
                SetPlayerSkin(playerid, modelid);
                Servers(playerid, ""YELLOW_E"You have changed your skin duty");
                pData[playerid][pUndercover] = (pData[playerid][pUndercover])?(0):(1);
                switch(pData[playerid][pUndercover])
                {
                    case 0:
                    {
                        SetFactionColor(playerid);
                    }
                    case 1:
                    {
                        SetPlayerColor(playerid, COLOR_WHITE);
                    }
                }
                SendCustomMessage(playerid, "DUTY","You're %s undercover",(pData[playerid][pUndercover])?("now"):("now no longer"));
            }    
        }        
        case MODEL_SELECTION_SAPDWar:
        {
            if(response)
	        {
                pData[playerid][pFacSkin] = modelid;
                SetPlayerSkin(playerid, modelid);
                Servers(playerid, ""YELLOW_E"You have changed your skin duty");
                pData[playerid][pUndercover] = (pData[playerid][pUndercover])?(0):(1);
                switch(pData[playerid][pUndercover])
                {
                    case 0:
                    {
                        SetFactionColor(playerid);
                    }
                    case 1:
                    {
                        SetPlayerColor(playerid, COLOR_WHITE);
                    }
                }
                SendCustomMessage(playerid, "DUTY","You're %s undercover",(pData[playerid][pUndercover])?("now"):("now no longer"));
            }    
        }
        case MODEL_SELECTION_SAPDMaleNorml:
        {
            if(response)
	        {
                pData[playerid][pFacSkin] = modelid;
                SetPlayerSkin(playerid, modelid);
                Servers(playerid, ""YELLOW_E"You have changed your skin duty");
            }    
        }
        case MODEL_SELECTION_SAPDFemaleNormal:
        {
            if(response)
	        {
                pData[playerid][pFacSkin] = modelid;
                SetPlayerSkin(playerid, modelid);
                Servers(playerid, ""YELLOW_E"You have changed your skin duty");
            }    
        }                        	    
        case MODEL_SELECTION_SAMDMALE:
        {
            if(response)
	        {
                pData[playerid][pFacSkin] = modelid;
                SetPlayerSkin(playerid, modelid);
                Servers(playerid, ""YELLOW_E"You have changed your skin duty");
            }    
        }
        case MODEL_SELECTION_SAMDFEMALE:
        {
            if(response)
	        {
                pData[playerid][pFacSkin] = modelid;
                SetPlayerSkin(playerid, modelid);
                Servers(playerid, ""YELLOW_E"You have changed your skin duty");
            }    
        } 
        case MODEL_SELECTION_LOUNGEMALE:
        {
            if(response)
	        {
                pData[playerid][pFacSkin] = modelid;
                SetPlayerSkin(playerid, modelid);
                Servers(playerid, ""YELLOW_E"You have changed your skin duty");
            }    
        }
        case MODEL_SELECTION_LOUNGEFEMALE:
        {
            if(response)
	        {
                pData[playerid][pFacSkin] = modelid;
                SetPlayerSkin(playerid, modelid);
                Servers(playerid, ""YELLOW_E"You have changed your skin duty");
            }    
        } 
        case MODEL_SELECTION_MECHANICMALE:
        {
            if(response)
	        {
                pData[playerid][pFacSkin] = modelid;
                SetPlayerSkin(playerid, modelid);
                Servers(playerid, ""YELLOW_E"You have changed your skin duty");
            }    
        }
        case MODEL_SELECTION_MECHANICFEMALE:
        {
            if(response)
	        {
                pData[playerid][pFacSkin] = modelid;
                SetPlayerSkin(playerid, modelid);
                Servers(playerid, ""YELLOW_E"You have changed your skin duty");
            }    
        }        
	}
	return 1;
}