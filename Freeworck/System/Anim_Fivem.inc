CMD:eprop(playerid, params[]) 
{
	new eprop[512];
    format(eprop, 512, "X( Hapus Animasi )\nkursiroda\nbox\nbox2\nbox3\nbox4\ntv\nkamera\npayung\nbangku\nskate\nbesbol\nban\nbumper\nnitro\nmic\nbendera\nbunga\ngitar\ntiangstop\ntiangjualan");
    ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_LIST, "{5BBCFF}CityStars{FFFFFF}- Emote Property", eprop, "Select", "Close");
}

//Anim list
CMD:e(playerid, params[])
{
	static
        type[20],
        string[225];

    if(sscanf(params, "s[20]S()[128]", type, string))
    {
        SendClientMessage(playerid,-1,"/e [nama animasi]");
        return 1;
    }
	if(!strcmp(type, "box", true))
	{
		SetPlayerAttachedObject(playerid, 3, 2912, 5, 0.087, 0.013, 0.068, -85.199, -1.499, 17.400, 1,1,1);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_CARRY);
	}
	else if(!strcmp(type, "tiangjualan", true))
	{
		SetPlayerAttachedObject(playerid, 3, 19470, 6, 0.000, 0.482, 0.470, -91.099, -95.400, -94.900, 1, 1, 1);
		ApplyAnimation(playerid,"ped","Jetpack_Idle",4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "tiangstop", true))
	{
		SetPlayerAttachedObject(playerid, 3, 19966, 6, 0.708, 0.471, 0.335, 0.000, -78.299, 91.899, 0.709, 1, 0.623);
		ApplyAnimation(playerid,"ped","Jetpack_Idle",4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "gitar", true))
	{
		SetPlayerAttachedObject(playerid, 3, 19317, 1, -0.131, 0.230, 0.117, -8.899, 30.900, 177.399, 0.74, 1, 0.717);
		ApplyAnimation(playerid, "CRACK", "Bbalbat_Idle_01", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "box2", true))
	{
        SetPlayerAttachedObject(playerid, 3, 19636, 5, 0.087, 0.013, 0.068, -85.199, -1.499, 17.400, 1,1,1);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_CARRY);
	}
	else if(!strcmp(type, "box3", true))
	{
        SetPlayerAttachedObject(playerid, 3, 2654, 5, 0.087, 0.013, 0.068, -85.199, -1.499, 17.400, 1,1,1);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_CARRY);
	}
	else if(!strcmp(type, "box4", true))
	{
        SetPlayerAttachedObject(playerid, 3, 2972, 6, 0.056, -0.023, -0.106, -114.299, -5.599, 168.799, 0.189, 0.352, 0.236);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_CARRY);
	}
	else if(!strcmp(type, "tv", true))
	{
        SetPlayerAttachedObject(playerid, 3, 19787, 5, 0.087, 0.013, 0.068, -85.199, -1.499, 17.400, 1,1,1);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_CARRY);
	}
	else if(!strcmp(type, "kamera", true))
	{
        SetPlayerAttachedObject(playerid, 3, 367, 6, 0.000000, -0.025000, 0.066000, 0.000000, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000);
	}
	else if(!strcmp(type, "payung", true))
	{
        SetPlayerAttachedObject(playerid, 3, 642, 5, 0.056, 0.039, -0.015, -18.100, -108.600, 93.000, 1,1,1);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_CARRY);
	}
	else if(!strcmp(type, "bangku", true))
	{
		SetPlayerAttachedObject(playerid, 3, 1562, 1, -0.072, 0.000, 0.015, -54.299, 99.699, -131.399, 1,1,1);
		ApplyAnimation(playerid, "Attractors", "Stepsit_in", 4.0, 0, 0, 0, 1, 0, 1);
	}
	else if(!strcmp(type, "kursiroda", true))
	{
		SetPlayerAttachedObject(playerid, 3, 932, 1, -0.072, 0.000, 0.015, -54.299, 99.699, -131.399, 1,1,1);
		ApplyAnimation(playerid, "Attractors", "Stepsit_in", 4.0, 0, 0, 0, 1, 0, 1);
	}	
	else if(!strcmp(type, "skate", true))
	{
        SetPlayerAttachedObject(playerid, 3, 19878, 5, 0.056, 0.039, -0.015, -18.100, -108.600, 93.000, 1,1,1);
	}
	else if(!strcmp(type, "besbol", true))
	{
		SetPlayerAttachedObject(playerid, 3, 19914, 6, -0.159, 0.444, 0.426, 0.000, -47.499, -56.200, 1,1,1);
	}
	else if(!strcmp(type, "ban", true))
	{
        SetPlayerAttachedObject(playerid, 3, 1084, 6, 0.019, 0.107, -0.150, -117.400, -94.399, 0.699, 1,0.355,0.335);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_CARRY);
	}
	else if(!strcmp(type, "bumper", true))
	{
        SetPlayerAttachedObject(playerid, 3, 1148, 1, 0.882, 0.662, 0.538, 87.099, -177.900, 91.599, 0.585, 0.849,1);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_CARRY);
	}
	else if(!strcmp(type, "nitro", true))
	{
        SetPlayerAttachedObject(playerid, 3, 1010, 1, 0.113, 0.458, -0.056, 97.699, 80.500, 91.100, 1,1,1);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_CARRY);
	}
	else if(!strcmp(type, "mic", true))
	{
		SetPlayerAttachedObject(playerid, 3, 19610, 6, -0.159, 0.444, 0.426, 0.000, -47.499, -56.200, 1,1,1);		
		ApplyAnimation(playerid,"ped","Jetpack_Idle",4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "bendera", true))
	{
		SetPlayerAttachedObject(playerid, 3, 11245, 6, 0.124, 0.030, 0.181, 80.200, -56.400, 72.700, 0.313, 0.174, 0.184);
	}
	else if(!strcmp(type, "bunga", true))
	{
        SetPlayerAttachedObject(playerid, 3, 325, 6, -0.159, 0.444, 0.426, 0.000, -47.499, -56.200, 1,1,1);
	}    
	else if(!strcmp(type, "liptang", true))
    {
		ApplyAnimation(playerid, "COP_AMBIENT", "Coplook_loop", 4.0, 0, 1, 1, 1, -1, 1);
	}
	else if(!strcmp(type, "liptang2", true))
    {
		ApplyAnimation(playerid, "DEALER", "DEALER_IDLE", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "liptang3", true))
    {
		ApplyAnimation(playerid, "GRAVEYARD", "mrnM_loop", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "liptang4", true))
    {
		ApplyAnimation(playerid, "GRAVEYARD", "prst_loopa", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "liptang5", true))
    {
		ApplyAnimation(playerid, "DEALER", "DEALER_IDLE_01", 4.0, 1, 0, 0, 0, 0, 1);
	}	
	else if(!strcmp(type, "rokok", true))
    {
		ApplyAnimation(playerid, "SMOKING", "M_smk_in", 4.0, 0, 0, 0, 0, 0, 1);
	}	
	else if(!strcmp(type, "rokok2", true))
    {
		ApplyAnimation(playerid, "SMOKING", "M_smklean_loop", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "medis", true))
    {
		ApplyAnimation(playerid,  "MEDIC", "CPR", 4.0, 0, 0, 0, 0, 0, 1);
	}	
	else if(!strcmp(type, "cium", true))
    {
		ApplyAnimation(playerid, "KISSING", "Playa_Kiss_01", 4.1, 0, 0, 0, 0, 0, 1);
	}			
	else if(!strcmp(type, "cium2", true))
    {
		ApplyAnimation(playerid, "KISSING", "Playa_Kiss_02", 4.1, 0, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "cium3", true))
    {
		ApplyAnimation(playerid, "KISSING", "Playa_Kiss_03", 4.1, 0, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "cium4", true))
    {
		ApplyAnimation(playerid, "KISSING", "Grlfrd_Kiss_01", 4.1, 0, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "cium5", true))
    {
		ApplyAnimation(playerid, "KISSING", "Grlfrd_Kiss_02", 4.1, 0, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "cium6", true))
    {
		ApplyAnimation(playerid, "KISSING", "Grlfrd_Kiss_03", 4.1, 0, 0, 0, 0, 0, 1);
	}	
	else if(!strcmp(type, "joget", true))
    {
		ApplyAnimation(playerid,  "DANCING", "DAN_Down_A", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "joget2", true))
    {
		ApplyAnimation(playerid, "DANCING", "DAN_Left_A", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "joget3", true))
    {
		ApplyAnimation(playerid, "DANCING", "DAN_Loop_A", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "joget4", true))
    {
		ApplyAnimation(playerid, "DANCING", "DAN_Right_A", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "joget5", true))
    {
		ApplyAnimation(playerid, "DANCING", "DAN_Up_A", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "joget6", true))
    {
		ApplyAnimation(playerid, "DANCING", "dnce_M_a", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "joget7", true))
    {
		ApplyAnimation(playerid, "DANCING", "dnce_M_b", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "joget8", true))
    {
		ApplyAnimation(playerid, "DANCING", "dnce_M_c", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "joget9", true))
    {
		ApplyAnimation(playerid, "DANCING", "dnce_M_c", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "joget10", true))
    {
		ApplyAnimation(playerid, "DANCING", "dnce_M_d", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "onani", true))
    {
		ApplyAnimation(playerid, "PAULNMAC", "wank_in", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "obani2", true))
    {
		ApplyAnimation(playerid, "PAULNMAC", "wank_loop", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "onani3", true))
    {
		ApplyAnimation(playerid, "PAULNMAC", "wank_out", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "angtang", true))
    {
		SetPlayerSpecialAction(playerid,SPECIAL_ACTION_HANDSUP);
		ApplyAnimation(playerid, "SHOP", "SHP_HandsUp_Scr", 4.1, 0, 0, 0, 0, 1, 0);
	}
	else if(!strcmp(type, "bartender", true))
    {
		ApplyAnimation(playerid, "BAR", "Barcustom_get", 4.0, 0, 1, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "bartender2", true))
    {
		ApplyAnimation(playerid, "BAR", "Barserve_bottle", 4.0, 0, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "bartender3", true))
    {
		ApplyAnimation(playerid, "BAR", "Barserve_give", 4.0, 0, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "bartender4", true))
    {
		ApplyAnimation(playerid, "BAR", "dnk_stndM_loop", 4.0, 0, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "bartender5", true))
    {
		ApplyAnimation(playerid, "BAR", "BARman_idle", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "geledah", true))
    {
		ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "santai", true))
    {
		ApplyAnimation(playerid, "BEACH", "bather", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "santai2", true))
    {
		ApplyAnimation(playerid, "BEACH", "Lay_Bac_Loop", 4.0, 1, 0, 0, 0, 0, 1);
	}	
	else if(!strcmp(type, "santai3", true))
    {
		ApplyAnimation(playerid, "BEACH", "SitnWait_loop_W", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "gang", true))
    {
		ApplyAnimation(playerid, "GHANDS", "gsign1", 4.0, 0, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "gang2", true))
    {
		ApplyAnimation(playerid, "GHANDS", "gsign1LH", 4.0, 0, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "gang3", true))
    {
		ApplyAnimation(playerid, "GHANDS", "gsign2", 4.0, 0, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "gang4", true))
    {
		ApplyAnimation(playerid, "GHANDS", "gsign2LH", 4.0, 0, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "gang5", true))
    {
		ApplyAnimation(playerid, "GHANDS", "gsign3", 4.0, 0, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "gang6", true))
    {
		ApplyAnimation(playerid, "GHANDS", "gsign3LH", 4.0, 0, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "gang7", true))
    {
		ApplyAnimation(playerid, "GHANDS", "gsign4", 4.0, 0, 0, 0, 0, 0, 1);
	}	
	else if(!strcmp(type, "gang8", true))
    {
		ApplyAnimation(playerid, "GHANDS", "gsign4LH", 4.0, 0, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "gang9", true))
    {
		ApplyAnimation(playerid, "GHANDS", "gsign5", 4.0, 0, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "gang10", true))
    {
		ApplyAnimation(playerid, "GHANDS", "gsign5", 4.0, 0, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "gang11", true))
    {
		ApplyAnimation(playerid, "GHANDS", "gsign5LH", 4.0, 0, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "gang12", true))
    {
		ApplyAnimation(playerid, "GANGS", "Invite_No", 4.0, 0, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "gang13", true))
    {
		ApplyAnimation(playerid,  "GANGS", "Invite_Yes", 4.0, 0, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "gang14", true))
    {
		ApplyAnimation(playerid, "GANGS", "prtial_gngtlkD", 4.0, 0, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "gang15", true))
    {
		ApplyAnimation(playerid, "GANGS", "smkcig_prtl", 4.0, 0, 0, 0, 0, 0, 1);
	}	
	else if(!strcmp(type, "bicara", true))
    {
		ApplyAnimation(playerid, "PED", "IDLE_CHAT", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "bicara2", true))
    {
		ApplyAnimation(playerid, "GANGS", "prtial_gngtlkA", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "bicara3", true))
    {
		ApplyAnimation(playerid, "GANGS", "prtial_gngtlkB", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "bicara4", true))
    {
		ApplyAnimation(playerid, "GANGS", "prtial_gngtlkE", 4.0, 1, 0, 0, 0, 0, 1);
	}	
	else if(!strcmp(type, "bicara5", true))
    {
		ApplyAnimation(playerid, "GANGS", "prtial_gngtlkF", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "bicara6", true))
    {
		ApplyAnimation(playerid, "GANGS", "prtial_gngtlkG", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "bicara7", true))
    {
		ApplyAnimation(playerid, "GANGS", "prtial_gngtlkH", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "turu", true))
    {
		ApplyAnimation(playerid, "CRACK", "crckdeth4", 4.1, 0, 0, 0, 1, 0, 1);
	}
	else if(!strcmp(type, "turu2", true))
    {
		ApplyAnimation(playerid, "CRACK", "crckidle4", 4.1, 0, 0, 0, 1, 0, 1);
	}
	else if(!strcmp(type, "lambai", true))
    {
		ApplyAnimation(playerid, "ON_LOOKERS", "wave_loop", 4.0, 1, 0, 0, 0, 0, 1);
	}	
	else if(!strcmp(type, "lambai2", true))
    {
		ApplyAnimation(playerid, "KISSING", "gfwave2", 4.0, 1, 0, 0, 0, 0, 1);
	}	
	else if(!strcmp(type, "lambai3", true))
    {
		ApplyAnimation(playerid, "PED", "endchat_03", 4.0, 1, 0, 0, 0, 0, 1);
	}	
	else if(!strcmp(type, "duduk", true))
    {
		ApplyAnimation(playerid, "Attractors", "Stepsit_in", 4.0, 0, 0, 0, 1, 0, 1);
	}
	else if(!strcmp(type, "duduk2", true))
    {
		ApplyAnimation(playerid, "CRIB", "PED_Console_Loop", 4.0, 1, 0, 0, 0, 0, 1);
	}	
	else if(!strcmp(type, "duduk3", true))
    {
		ApplyAnimation(playerid, "INT_HOUSE", "LOU_In", 4.0, 0, 0, 0, 1, 1, 1);
	}
	else if(!strcmp(type, "duduk4", true))
    {
		ApplyAnimation(playerid, "MISC", "SEAT_LR", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "duduk5", true))
    {
		ApplyAnimation(playerid, "MISC", "Seat_talk_01", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "duduk6", true))
    {
		ApplyAnimation(playerid, "MISC", "Seat_talk_02", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "duduk7", true))
    {
		ApplyAnimation(playerid, "ped", "SEAT_down", 4.0, 0, 0, 0, 1, 1, 1);
	}
	else if(!strcmp(type, "ped", true))
    {
		ApplyAnimation(playerid,  "PED", "JOG_femaleA", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped2", true))
    {
		ApplyAnimation(playerid, "PED", "JOG_maleA", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped3", true))
    {
		ApplyAnimation(playerid, "PED", "WOMAN_walkfatold", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped4", true))
    {
		ApplyAnimation(playerid, "PED", "run_fat", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped5", true))
    {
		ApplyAnimation(playerid, "PED", "run_fatold", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped6", true))
    {
		ApplyAnimation(playerid, "PED", "run_old", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped7", true))
    {
		ApplyAnimation(playerid, "PED", "Run_Wuzi", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped8", true))
    {
		ApplyAnimation(playerid, "PED", "swat_run", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped9", true))
    {
		ApplyAnimation(playerid, "PED", "WALK_fat", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped10", true))
    {
		ApplyAnimation(playerid, "PED", "WALK_fatold", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped11", true))
    {
		ApplyAnimation(playerid, "PED", "WALK_gang1", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped12", true))
    {
		ApplyAnimation(playerid, "PED", "WALK_gang2", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped13", true))
    {
		ApplyAnimation(playerid, "PED", "WALK_old", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped14", true))
    {
		ApplyAnimation(playerid, "PED", "WALK_shuffle", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped15", true))
    {
		ApplyAnimation(playerid, "PED", "woman_run", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped16", true))
    {
		ApplyAnimation(playerid, "PED", "WOMAN_runbusy", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped17", true))
    {
		ApplyAnimation(playerid, "PED", "WOMAN_runfatold", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped18", true))
    {
		ApplyAnimation(playerid, "PED", "woman_runpanic", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped19", true))
    {
		ApplyAnimation(playerid, "PED", "WOMAN_runsexy", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped20", true))
    {
		ApplyAnimation(playerid, "PED", "WOMAN_walkbusy", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped21", true))
    {
		ApplyAnimation(playerid, "PED", "WOMAN_walkfatold", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped22", true))
    {
		ApplyAnimation(playerid, "PED", "WOMAN_walknorm", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped23", true))
    {
		ApplyAnimation(playerid, "PED", "WOMAN_walkold", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped24", true))
    {
		ApplyAnimation(playerid, "PED", "WOMAN_walkpro", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "ped25", true))
    {
		ApplyAnimation(playerid, "PED", "WOMAN_walksexy", 4.0, 1, 1, 1, 1, 1, 1);
	}	
	else if(!strcmp(type, "ped26", true))
    {
		ApplyAnimation(playerid, "PED", "WOMAN_walkshop", 4.0, 1, 1, 1, 1, 1, 1);
	}
	else if(!strcmp(type, "nodong", true))
    {
		ApplyAnimation(playerid, "SHOP", "ROB_Loop_Threat", 4.0, 1, 0, 0, 0, 0, 1);
	}	
	else if(!strcmp(type, "bengkel", true))
    {
		ApplyAnimation(playerid, "CAR", "Fixn_Car_Loop", 4.1, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "nangis", true))
    {
		ApplyAnimation(playerid, "GRAVEYARD", "mrnF_loop", 4.0, 1, 0, 0, 0, 0, 1);
	}	
	else if(!strcmp(type, "tawa", true))
    {
		ApplyAnimation(playerid, "RAPPING", "Laugh_01", 4.0, 1, 0, 0, 0, 0, 1);
	}		
	else if(!strcmp(type, "kacamata", true))
    {
		ApplyAnimation(playerid, "goggles", "goggles_put_on", 4.0, 0, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "sexy", true))
    {
		ApplyAnimation(playerid, "STRIP", "strip_E", 4.1, 1, 0, 0, 0, 0, 1);
	}	
	else if(!strcmp(type, "sexy2", true))
    {
		ApplyAnimation(playerid,  "STRIP", "strip_G", 4.1, 1, 0, 0, 0, 0, 1);
	}	
	else if(!strcmp(type, "sexy3", true))
    {
		ApplyAnimation(playerid, "STRIP", "STR_A2B", 4.1, 0, 0, 0, 0, 0, 1);
	}	
	else if(!strcmp(type, "sexy4", true))
    {
		ApplyAnimation(playerid, "STRIP", "STR_Loop_A", 4.1, 1, 0, 0, 0, 0, 1);
	}	
	else if(!strcmp(type, "sexy5", true))
    {
		ApplyAnimation(playerid, "STRIP", "STR_Loop_B", 4.1, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "sexy6", true))
    {
		ApplyAnimation(playerid, "STRIP", "STR_Loop_C", 4.1, 1, 0, 0, 0, 0, 1);
	}		
	else if(!strcmp(type, "dj", true))
    {
		ApplyAnimation(playerid, "SCRATCHING", "scdldlp", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "dj2", true))
    {
		ApplyAnimation(playerid, "SCRATCHING", "scdlulp", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "dj3", true))
    {
		ApplyAnimation(playerid, "SCRATCHING", "scdrdlp", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "dj4", true))
    {
		ApplyAnimation(playerid, "SCRATCHING", "scdrulp", 4.0, 1, 0, 0, 0, 0, 1);
	}	
	else if(!strcmp(type, "tendang", true))
    {
		ApplyAnimation(playerid, "POLICE","Door_Kick",4.0,0,0,0,0,0);
	}
	else if(!strcmp(type, "kungfu", true))
    {
		ApplyAnimation(playerid, "PARK", "Tai_Chi_Loop", 4.0, 1, 0, 0, 0, 0, 1);
	}
	else if(!strcmp(type, "x", true))
    {
		ClearAnimations(playerid);
		RemovePlayerAttachedObject(playerid, 3);
		SetPlayerSkin(playerid, GetPlayerSkin(playerid));
		SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
		return 1;
	}
	else
	{
		Error(playerid, "Animasi Prop tersebut tidak ditemukan!, cek /elist/");
	}	
	return 1;	
}																																																																																				
