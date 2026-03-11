CMD:eatkebab(playerid, params[])
{
	if(!Inventory_Count(playerid, "Kebab")) return ErrorMsg(playerid, "Anda tidak mempunyai Kebab");
	if(AccountData[playerid][pProgress] == 1) return ErrorMsg(playerid, "Tunggu Sebentar");
	if(AccountData[playerid][pHunger] == 100) return ErrorMsg(playerid, "Kamu Sudah Kenyang");
    {
    	Inventory_Remove(playerid, "Kebab", 1);
    	Inventory_Add(playerid, "Sampah", 1265, 1);
	    
        Inventory_Close(playerid);
        ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, 0, 0, 0, 0, 0,1);
	    SetPlayerChatBubble(playerid,"> Makan Kebab..",COLOR_PURPLE,30.0,10000);
	    ShowProgressbarWar(playerid, "Makan Kebab..", 8);
		ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, 0, 0, 0, 0, 0,1);
	    SetPlayerAttachedObject(playerid, 3, 2769, 6, 0.000000, -0.025000, 0.066000, 0.000000, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000);
		AccountData[playerid][pHunger] += 20;
	    return 1;
    }
}
CMD:eatroti(playerid, params[])
{
	if(!Inventory_Count(playerid, "Roti")) return ErrorMsg(playerid, "Anda tidak mempunyai Roti");
	if(AccountData[playerid][pProgress] == 1) return ErrorMsg(playerid, "Tunggu Sebentar");
	if(AccountData[playerid][pHunger] == 100) return ErrorMsg(playerid, "Kamu Sudah Kenyang");
    {
    	Inventory_Remove(playerid, "Roti", 1);
    	Inventory_Add(playerid, "Sampah", 1265, 1);
	    ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, 0, 0, 0, 0, 0,1);
        Inventory_Close(playerid);
	    SetPlayerChatBubble(playerid,"> Makan Roti..",COLOR_PURPLE,30.0,10000);
	    ShowProgressbarWar(playerid, "Makan Roti..", 7);
	    SetPlayerAttachedObject(playerid, 3, 19883, 6, 0.000000, -0.025000, 0.066000, 0.000000, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000);
		AccountData[playerid][pHunger] += 15;
		
	    return 1;
    }
}
CMD:eatsnack(playerid, params[])
{
	if(!Inventory_Count(playerid, "Snack")) return ErrorMsg(playerid, "Anda tidak mempunyai Snack");
	if(AccountData[playerid][pProgress] == 1) return ErrorMsg(playerid, "Tunggu Sebentar");
	if(AccountData[playerid][pHunger] == 100) return ErrorMsg(playerid, "Kamu Sudah Kenyang");
    {
    	Inventory_Remove(playerid, "Snack", 1);
    	Inventory_Add(playerid, "Sampah", 1265, 1);    	
	    
        Inventory_Close(playerid);
        ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, 0, 0, 0, 0, 0,1);
	    SetPlayerChatBubble(playerid,"> Makan Snack..",COLOR_PURPLE,30.0,10000);
	    ShowProgressbarWar(playerid, "Makan..", 5);
	    SetPlayerAttachedObject(playerid, 3, 2821, 6, 0.000000, -0.025000, 0.066000, 0.000000, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000);
		AccountData[playerid][pHunger] += 10;
		
	    return 1;
    }
}
CMD:chiken(playerid, params[])
{
	if(!Inventory_Count(playerid, "Chiken")) return ErrorMsg(playerid, "Anda tidak mempunyai Chiken");
	if(AccountData[playerid][pProgress] == 1) return ErrorMsg(playerid, "Tunggu Sebentar");
	if(AccountData[playerid][pHunger] == 100) return ErrorMsg(playerid, "Kamu Sudah Kenyang");
    {
    	Inventory_Remove(playerid, "Chiken", 1);
    	Inventory_Add(playerid, "Sampah", 1265, 1);   
	    
        Inventory_Close(playerid);
        ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, 0, 0, 0, 0, 0,1);
	    SetPlayerChatBubble(playerid,"> Memakan Chiken..",COLOR_PURPLE,30.0,10000);
	    ShowProgressbarWar(playerid, "Memakan chiken..", 15);
	    SetPlayerAttachedObject(playerid, 3, 19847, 6, 0.000000, -0.025000, 0.066000, 0.000000, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000);
		AccountData[playerid][pHunger] += 25;
		
	    return 1;
    }
}
CMD:steak(playerid, params[])
{
	if(!Inventory_Count(playerid, "Steak")) return ErrorMsg(playerid, "Anda tidak mempunyai Steak");
	if(AccountData[playerid][pProgress] == 1) return ErrorMsg(playerid, "Tunggu Sebentar");
	if(AccountData[playerid][pHunger] == 100) return ErrorMsg(playerid, "Kamu Sudah Kenyang");
    {
    	Inventory_Remove(playerid, "Steak", 1);
    	Inventory_Add(playerid, "Sampah", 1265, 1);   
	    
        Inventory_Close(playerid);
        ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, 0, 0, 0, 0, 0,1);
	    SetPlayerChatBubble(playerid,"> Memakan Steak..",COLOR_PURPLE,30.0,10000);
	    ShowProgressbarWar(playerid, "Memakan Steak..", 20);
	    SetPlayerAttachedObject(playerid, 3, 19811, 6, 0.000000, -0.025000, 0.066000, 0.000000, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000);
		AccountData[playerid][pHunger] += 40;
		
	    return 1;
    }
}
CMD:drinkcappucino(playerid, params[])
{
	if(!Inventory_Count(playerid, "Cappucino")) return ErrorMsg(playerid, "Anda tidak mempunyai Cappucino");
	if(AccountData[playerid][pProgress] == 1) return ErrorMsg(playerid, "Tunggu Sebentar");
	if(AccountData[playerid][pEnergy] == 100) return ErrorMsg(playerid, "Kamu Sudah Tidak Haus");
    {
    	Inventory_Remove(playerid, "Cappucino", 1);
    	Inventory_Add(playerid, "Sampah", 1265, 1);       	
	    
        Inventory_Close(playerid);
        ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, 0, 0, 0, 0, 0,1);
	    SetPlayerChatBubble(playerid,"> Minum Cappucino..",COLOR_PURPLE,30.0,10000);
	    ShowProgressbarWar(playerid, "Minum Cappucino..", 15);
	    SetPlayerAttachedObject(playerid, 3, 19835, 6, 0.000000, -0.025000, 0.066000, 0.000000, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000);
		AccountData[playerid][pEnergy] += 20;
		
	    return 1;
    }
}
CMD:drinkwater(playerid, params[])
{
	if(!Inventory_Count(playerid, "Water")) return ErrorMsg(playerid, "Anda tidak mempunyai Water");
    if(AccountData[playerid][pProgress] == 1) return ErrorMsg(playerid, "Tunggu Sebentar");
    if(AccountData[playerid][pEnergy] == 100) return ErrorMsg(playerid, "Kamu Sudah Tidak Haus");

    {
    	Inventory_Remove(playerid, "Water", 1);
    	Inventory_Add(playerid, "Sampah", 1265, 1);   
        Inventory_Close(playerid);
        ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, 0, 0, 0, 0, 0,1);
		
	    SetPlayerChatBubble(playerid,"> Minum..",COLOR_PURPLE,30.0,10000);
	    ShowProgressbarWar(playerid, "Minum..", 13);
	    SetPlayerAttachedObject(playerid, 3, 2958, 6, 0.000000, -0.025000, 0.066000, 0.000000, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000);
		AccountData[playerid][pEnergy] += 10;
		
	    return 1;
    }
}

CMD:drinkmineral(playerid, params[])
{
	if(!Inventory_Count(playerid, "Air_Mineral")) return ErrorMsg(playerid, "Anda tidak mempunyai Air Mineral");
    if(AccountData[playerid][pProgress] == 1) return ErrorMsg(playerid, "Tunggu Sebentar");
    if(AccountData[playerid][pEnergy] == 100) return ErrorMsg(playerid, "Kamu Sudah Tidak Haus");

    {
    	Inventory_Remove(playerid, "Air_Mineral", 1);
    	Inventory_Add(playerid, "Sampah", 1265, 1);   
        Inventory_Close(playerid);
        ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, 0, 0, 0, 0, 0,1);
		
	    SetPlayerChatBubble(playerid,"> Minum..",COLOR_PURPLE,30.0,10000);
	    ShowProgressbarWar(playerid, "Minum..", 13);
	    SetPlayerAttachedObject(playerid, 3, 2647, 6, 0.000000, -0.025000, 0.066000, 0.000000, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000);
		AccountData[playerid][pEnergy] += 15;
	    return 1;
    }
}

CMD:drinkstarling(playerid, params[])
{
	if(!Inventory_Count(playerid, "Starling")) return ErrorMsg(playerid, "Anda tidak mempunyai Starling");
    if(AccountData[playerid][pProgress] == 1) return ErrorMsg(playerid, "Tunggu Sebentar");
    if(AccountData[playerid][pEnergy] == 100) return ErrorMsg(playerid, "Kamu Sudah Tidak Haus");

    {
    	Inventory_Remove(playerid, "Starling", 1);
    	Inventory_Add(playerid, "Sampah", 1265, 1);       	
        Inventory_Close(playerid);
        ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, 0, 0, 0, 0, 0,1);
		
	    SetPlayerChatBubble(playerid,"> Minum Starling..",COLOR_PURPLE,30.0,10000);
	    ShowProgressbarWar(playerid, "Minum Starling..", 15);
	    SetPlayerAttachedObject(playerid, 3, 1455, 6, 0.000000, -0.025000, 0.066000, 0.000000, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000);
		AccountData[playerid][pEnergy] += 25;
		
	    return 1;
    }
}
CMD:drinkmilk(playerid, params[])
{
	if(!Inventory_Count(playerid, "Milx_Max")) return ErrorMsg(playerid, "Anda tidak mempunyai Milx Max");
    if(AccountData[playerid][pProgress] == 1) return ErrorMsg(playerid, "Tunggu Sebentar");
    if(AccountData[playerid][pEnergy] == 100) return ErrorMsg(playerid, "Kamu Sudah Tidak Haus");

    {
    	Inventory_Remove(playerid, "Milx_Max", 1);
    	Inventory_Add(playerid, "Sampah", 1265, 1);     	
        Inventory_Close(playerid);
        ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, 0, 0, 0, 0, 0,1);
		
	    SetPlayerChatBubble(playerid,"> Minum Susu..",COLOR_PURPLE,30.0,10000);
	    ShowProgressbarWar(playerid, "Minum MilxMax..", 10);
	    SetPlayerAttachedObject(playerid, 3, 19570, 6, 0.000000, -0.025000, 0.066000, 0.000000, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000);
		AccountData[playerid][pEnergy] += 30;
		
	    return 1;
    }
}