stock DisplayTreatment(playerid, targetid)
{
	if (!AccountData[playerid][IsLoggedIn]) return ErrorMsg(playerid, "Kamu belum login.");
	
	if(pData[playerid][pFaction] != 3)
		return ErrorMsg(playerid, "This command is only for LSES!");

	if(!AccountData[playerid][pOnDuty])
		return ErrorMsg(playerid, "Kamu harus menjadi tugas faksi terlebih dahulu!");

	if(!IsPlayerNearPlayer(playerid, targetid, 5.0) || targetid == INVALID_PLAYER_ID)
		return ErrorMsg(playerid, "Kamu harus dekat dengan pemain itu!");

	if (targetid == playerid)
		return ErrorMsg(playerid, "Tidak dapat melakukan ini pada diri sendiri");

	AccountData[playerid][pTargetid] = targetid;
	Dialog_Show(playerid, DIALOG_TREATMENT, DIALOG_STYLE_LIST, ""LIGHTBLUE"CityStars"WHITE" - Treatment Menu", "Revive\nHeal\nOperate", "Select", "Close");
	return 1;
}

Dialog:DIALOG_TREATMENT(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	new targetid = AccountData[playerid][pTargetid];

	if(!IsPlayerNearPlayer(playerid, targetid, 5.0) || targetid == INVALID_PLAYER_ID)
		return ErrorMsg(playerid, "You have to be close to the player!");

	if(listitem == 0)
	{


		if(!pData[targetid][pInjured])
	        return Error(playerid, "Cannot revive because not injured.");

	     if(Inventory_Count(playerid, "Medkit") < 1)
	    	return Error(playerid, "Can't Revive because you don't have a Medkit");

	    if(Inventory_Count(playerid, "Perban") < 1)
	    	return Error(playerid, "Can't Revive because you don't have Bandages");

		InfoMsg(playerid, sprintf("You have cured %s", ReturnName(targetid)));
		InfoMsg(targetid, sprintf("You have been healed by %s", ReturnName(playerid)));

	    
	    ShowProgressbar(playerid, "Revive..", 15);
	    Inventory_Remove(playerid, "Medkit", 1);
	    Inventory_Remove(playerid, "Perban", 1);

		SetTimerEx("RevivePlayer", 15000, false, "d", playerid);  
		SetTimerEx("RevivePlayer", 15000, false, "d", targetid);  
		ApplyAnimation(targetid, "CARRY", "crry_prtial", 4.0, 0, 0, 0, 0, 0, 1);
	    ApplyAnimation(playerid,"MEDIC","CPR",4.1, 0, 1, 1, 1, 1, 1);
	    
	}
	if(listitem == 1)
	{
		if(Inventory_Count(playerid, "Medical") < 1) return Error(playerid, "You need Medical.");  
		Inventory_Remove(playerid, "Medical", 1);

		new Float:hp;
		GetPlayerHealth(targetid, hp);
		if(hp >= 100.0)
			return ErrorMsg(playerid, "That player already have Max Health!");

		SetHealth(targetid, 100);
		InfoMsg(playerid, sprintf("You have cured %s", ReturnName(targetid)));
		InfoMsg(targetid, sprintf("You have been healed by %s", ReturnName(playerid)));
	}
	if(listitem == 2)
	{
		if(Inventory_Count(playerid, "Medkit") < 1) return Error(playerid, "You Need A Medkit.");
		Inventory_Remove(playerid, "Medkit", 1);
	    SetHealth(targetid, 50.0);
		AccountData[targetid][pInjured] = false;
		AccountData[targetid][pDead] = false;
		AccountData[targetid][pInjuredTime] = 0;
	    pData[targetid][pSick] = 0;
	    ClearAnimations(targetid);
	    TogglePlayerControllable(targetid, 1);
		InfoMsg(playerid, sprintf("You have operated %s", ReturnName(targetid)));
		InfoMsg(targetid, sprintf("You have been operated on by %s", ReturnName(playerid)));
		ShowInjuredTextDraw(targetid, false);
	}
	return 1;
}

Function:RevivePlayer(playerid, targetid)
{
	SetHealth(targetid, 100.0);
	AccountData[targetid][pInjured] = false;
	AccountData[targetid][pDead] = false;
	AccountData[targetid][pInjuredTime] = 0;
	pData[targetid][pSick] = 0;
	ShowInjuredTextDraw(targetid, false);		
	callcmd::astop(targetid, "");
	callcmd::astop(playerid, "");		
	return 1;
}
