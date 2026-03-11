enum _:E_HACKING_DATA
{
	HackLett[4],
	HackSelect[77],
	HackWave
}
new HackingData[E_HACKING_DATA];
new Text:HackTD[3];
new Text:Random_Hack[4];
new Text:Select_Hack[77];
new biglet1ters[26][] = {
	"A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y","Z"};

Hack_TextdrawInit()
{
	HackTD[0] = TextDrawCreate(329.000000, 91.000000, "_");
	TextDrawFont(HackTD[0], 1);
	TextDrawLetterSize(HackTD[0], 0.608333, 32.999946);
	TextDrawTextSize(HackTD[0], 298.500000, 416.000000);
	TextDrawSetOutline(HackTD[0], 1);
	TextDrawSetShadow(HackTD[0], 0);
	TextDrawAlignment(HackTD[0], 2);
	TextDrawColor(HackTD[0], -1);
	TextDrawBackgroundColor(HackTD[0], 255);
	TextDrawBoxColor(HackTD[0], 1296911871);
	TextDrawUseBox(HackTD[0], 1);
	TextDrawSetProportional(HackTD[0], 1);
	TextDrawSetSelectable(HackTD[0], 0);

	HackTD[1] = TextDrawCreate(125.000000, 147.000000, "ld_dual:white");
	TextDrawFont(HackTD[1], 4);
	TextDrawLetterSize(HackTD[1], 0.600000, 2.000000);
	TextDrawTextSize(HackTD[1], 403.000000, 1.500000);
	TextDrawSetOutline(HackTD[1], 1);
	TextDrawSetShadow(HackTD[1], 0);
	TextDrawAlignment(HackTD[1], 1);
	TextDrawColor(HackTD[1], 1097458175);
	TextDrawBackgroundColor(HackTD[1], 255);
	TextDrawBoxColor(HackTD[1], 1687547186);
	TextDrawUseBox(HackTD[1], 1);
	TextDrawSetProportional(HackTD[1], 1);
	TextDrawSetSelectable(HackTD[1], 0);

	HackTD[2] = TextDrawCreate(528.000000, 147.000000, "ld_dual:white");
	TextDrawFont(HackTD[2], 4);
	TextDrawLetterSize(HackTD[2], 0.600000, 2.000000);
	TextDrawTextSize(HackTD[2], 0.000000, 1.500000);
	TextDrawSetOutline(HackTD[2], 1);
	TextDrawSetShadow(HackTD[2], 0);
	TextDrawAlignment(HackTD[2], 1);
	TextDrawColor(HackTD[2], 255);
	TextDrawBackgroundColor(HackTD[2], 255);
	TextDrawBoxColor(HackTD[2], 50);
	TextDrawUseBox(HackTD[2], 1);
	TextDrawSetProportional(HackTD[2], 1);
	TextDrawSetSelectable(HackTD[2], 0);

	Random_Hack[0] = TextDrawCreate(260.000000, 110.000000, "A");
	TextDrawFont(Random_Hack[0], 1);
	TextDrawLetterSize(Random_Hack[0], 0.583333, 2.299998);
	TextDrawTextSize(Random_Hack[0], 285.000000, 27.000000);
	TextDrawSetOutline(Random_Hack[0], 1);
	TextDrawSetShadow(Random_Hack[0], 0);
	TextDrawAlignment(Random_Hack[0], 2);
	TextDrawColor(Random_Hack[0], -1);
	TextDrawBackgroundColor(Random_Hack[0], 255);
	TextDrawBoxColor(Random_Hack[0], -16776961);
	TextDrawUseBox(Random_Hack[0], 1);
	TextDrawSetProportional(Random_Hack[0], 1);
	TextDrawSetSelectable(Random_Hack[0], 0);
	
	Random_Hack[1] = TextDrawCreate(300.000000, 110.000000, "F");
	TextDrawFont(Random_Hack[1], 1);
	TextDrawLetterSize(Random_Hack[1], 0.579164, 2.299998);
	TextDrawTextSize(Random_Hack[1], 315.000000, 27.000000);
	TextDrawSetOutline(Random_Hack[1], 1);
	TextDrawSetShadow(Random_Hack[1], 0);
	TextDrawAlignment(Random_Hack[1], 2);
	TextDrawColor(Random_Hack[1], -1);
	TextDrawBackgroundColor(Random_Hack[1], 255);
	TextDrawBoxColor(Random_Hack[1], -16776961);
	TextDrawUseBox(Random_Hack[1], 1);
	TextDrawSetProportional(Random_Hack[1], 1);
	TextDrawSetSelectable(Random_Hack[1], 0);

	Random_Hack[2] = TextDrawCreate(340.000000, 110.000000, "F");
	TextDrawFont(Random_Hack[2], 1);
	TextDrawLetterSize(Random_Hack[2], 0.583333, 2.299998);
	TextDrawTextSize(Random_Hack[2], 345.000000, 27.000000);
	TextDrawSetOutline(Random_Hack[2], 1);
	TextDrawSetShadow(Random_Hack[2], 0);
	TextDrawAlignment(Random_Hack[2], 2);
	TextDrawColor(Random_Hack[2], -1);
	TextDrawBackgroundColor(Random_Hack[2], 255);
	TextDrawBoxColor(Random_Hack[2], -16776961);
	TextDrawUseBox(Random_Hack[2], 1);
	TextDrawSetProportional(Random_Hack[2], 1);
	TextDrawSetSelectable(Random_Hack[2], 0);

	Random_Hack[3] = TextDrawCreate(380.000000, 110.000000, "F");
	TextDrawFont(Random_Hack[3], 1);
	TextDrawLetterSize(Random_Hack[3], 0.583333, 2.299998);
	TextDrawTextSize(Random_Hack[3], 374.000000, 27.000000);
	TextDrawSetOutline(Random_Hack[3], 1);
	TextDrawSetShadow(Random_Hack[3], 0);
	TextDrawAlignment(Random_Hack[3], 2);
	TextDrawColor(Random_Hack[3], -1);
	TextDrawBackgroundColor(Random_Hack[3], 255);
	TextDrawBoxColor(Random_Hack[3], -16776961);
	TextDrawUseBox(Random_Hack[3], 1);
	TextDrawSetProportional(Random_Hack[3], 1);
	TextDrawSetSelectable(Random_Hack[3], 0);

	Select_Hack[0] = TextDrawCreate(150.000000, 163.000000, "A");
	TextDrawFont(Select_Hack[0], 2);
	TextDrawLetterSize(Select_Hack[0], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[0], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[0], 1);
	TextDrawSetShadow(Select_Hack[0], 0);
	TextDrawAlignment(Select_Hack[0], 2);
	TextDrawColor(Select_Hack[0], -1);
	TextDrawBackgroundColor(Select_Hack[0], 255);
	TextDrawBoxColor(Select_Hack[0], 9109759);
	TextDrawUseBox(Select_Hack[0], 1);
	TextDrawSetProportional(Select_Hack[0], 1);
	TextDrawSetSelectable(Select_Hack[0], 1);

	Select_Hack[1] = TextDrawCreate(185.000000, 163.000000, "A");
	TextDrawFont(Select_Hack[1], 2);
	TextDrawLetterSize(Select_Hack[1], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[1], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[1], 1);
	TextDrawSetShadow(Select_Hack[1], 0);
	TextDrawAlignment(Select_Hack[1], 2);
	TextDrawColor(Select_Hack[1], -1);
	TextDrawBackgroundColor(Select_Hack[1], 255);
	TextDrawBoxColor(Select_Hack[1], 9109759);
	TextDrawUseBox(Select_Hack[1], 1);
	TextDrawSetProportional(Select_Hack[1], 1);
	TextDrawSetSelectable(Select_Hack[1], 1);

	Select_Hack[2] = TextDrawCreate(220.000000, 163.000000, "A");
	TextDrawFont(Select_Hack[2], 2);
	TextDrawLetterSize(Select_Hack[2], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[2], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[2], 1);
	TextDrawSetShadow(Select_Hack[2], 0);
	TextDrawAlignment(Select_Hack[2], 2);
	TextDrawColor(Select_Hack[2], -1);
	TextDrawBackgroundColor(Select_Hack[2], 255);
	TextDrawBoxColor(Select_Hack[2], 9109759);
	TextDrawUseBox(Select_Hack[2], 1);
	TextDrawSetProportional(Select_Hack[2], 1);
	TextDrawSetSelectable(Select_Hack[2], 1);

	Select_Hack[3] = TextDrawCreate(255.000000, 163.000000, "A");
	TextDrawFont(Select_Hack[3], 2);
	TextDrawLetterSize(Select_Hack[3], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[3], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[3], 1);
	TextDrawSetShadow(Select_Hack[3], 0);
	TextDrawAlignment(Select_Hack[3], 2);
	TextDrawColor(Select_Hack[3], -1);
	TextDrawBackgroundColor(Select_Hack[3], 255);
	TextDrawBoxColor(Select_Hack[3], 9109759);
	TextDrawUseBox(Select_Hack[3], 1);
	TextDrawSetProportional(Select_Hack[3], 1);
	TextDrawSetSelectable(Select_Hack[3], 1);

	Select_Hack[4] = TextDrawCreate(290.000000, 163.000000, "A");
	TextDrawFont(Select_Hack[4], 2);
	TextDrawLetterSize(Select_Hack[4], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[4], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[4], 1);
	TextDrawSetShadow(Select_Hack[4], 0);
	TextDrawAlignment(Select_Hack[4], 2);
	TextDrawColor(Select_Hack[4], -1);
	TextDrawBackgroundColor(Select_Hack[4], 255);
	TextDrawBoxColor(Select_Hack[4], 9109759);
	TextDrawUseBox(Select_Hack[4], 1);
	TextDrawSetProportional(Select_Hack[4], 1);
	TextDrawSetSelectable(Select_Hack[4], 1);

	Select_Hack[5] = TextDrawCreate(325.000000, 163.000000, "A");
	TextDrawFont(Select_Hack[5], 2);
	TextDrawLetterSize(Select_Hack[5], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[5], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[5], 1);
	TextDrawSetShadow(Select_Hack[5], 0);
	TextDrawAlignment(Select_Hack[5], 2);
	TextDrawColor(Select_Hack[5], -1);
	TextDrawBackgroundColor(Select_Hack[5], 255);
	TextDrawBoxColor(Select_Hack[5], 9109759);
	TextDrawUseBox(Select_Hack[5], 1);
	TextDrawSetProportional(Select_Hack[5], 1);
	TextDrawSetSelectable(Select_Hack[5], 1);

	Select_Hack[6] = TextDrawCreate(360.000000, 163.000000, "A");
	TextDrawFont(Select_Hack[6], 2);
	TextDrawLetterSize(Select_Hack[6], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[6], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[6], 1);
	TextDrawSetShadow(Select_Hack[6], 0);
	TextDrawAlignment(Select_Hack[6], 2);
	TextDrawColor(Select_Hack[6], -1);
	TextDrawBackgroundColor(Select_Hack[6], 255);
	TextDrawBoxColor(Select_Hack[6], 9109759);
	TextDrawUseBox(Select_Hack[6], 1);
	TextDrawSetProportional(Select_Hack[6], 1);
	TextDrawSetSelectable(Select_Hack[6], 1);

	Select_Hack[7] = TextDrawCreate(395.000000, 163.000000, "A");
	TextDrawFont(Select_Hack[7], 2);
	TextDrawLetterSize(Select_Hack[7], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[7], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[7], 1);
	TextDrawSetShadow(Select_Hack[7], 0);
	TextDrawAlignment(Select_Hack[7], 2);
	TextDrawColor(Select_Hack[7], -1);
	TextDrawBackgroundColor(Select_Hack[7], 255);
	TextDrawBoxColor(Select_Hack[7], 9109759);
	TextDrawUseBox(Select_Hack[7], 1);
	TextDrawSetProportional(Select_Hack[7], 1);
	TextDrawSetSelectable(Select_Hack[7], 1);

	Select_Hack[8] = TextDrawCreate(430.000000, 163.000000, "A");
	TextDrawFont(Select_Hack[8], 2);
	TextDrawLetterSize(Select_Hack[8], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[8], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[8], 1);
	TextDrawSetShadow(Select_Hack[8], 0);
	TextDrawAlignment(Select_Hack[8], 2);
	TextDrawColor(Select_Hack[8], -1);
	TextDrawBackgroundColor(Select_Hack[8], 255);
	TextDrawBoxColor(Select_Hack[8], 9109759);
	TextDrawUseBox(Select_Hack[8], 1);
	TextDrawSetProportional(Select_Hack[8], 1);
	TextDrawSetSelectable(Select_Hack[8], 1);

	Select_Hack[9] = TextDrawCreate(465.000000, 163.000000, "A");
	TextDrawFont(Select_Hack[9], 2);
	TextDrawLetterSize(Select_Hack[9], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[9], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[9], 1);
	TextDrawSetShadow(Select_Hack[9], 0);
	TextDrawAlignment(Select_Hack[9], 2);
	TextDrawColor(Select_Hack[9], -1);
	TextDrawBackgroundColor(Select_Hack[9], 255);
	TextDrawBoxColor(Select_Hack[9], 9109759);
	TextDrawUseBox(Select_Hack[9], 1);
	TextDrawSetProportional(Select_Hack[9], 1);
	TextDrawSetSelectable(Select_Hack[9], 1);

	Select_Hack[10] = TextDrawCreate(500.000000, 163.000000, "A");
	TextDrawFont(Select_Hack[10], 2);
	TextDrawLetterSize(Select_Hack[10], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[10], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[10], 1);
	TextDrawSetShadow(Select_Hack[10], 0);
	TextDrawAlignment(Select_Hack[10], 2);
	TextDrawColor(Select_Hack[10], -1);
	TextDrawBackgroundColor(Select_Hack[10], 255);
	TextDrawBoxColor(Select_Hack[10], 9109759);
	TextDrawUseBox(Select_Hack[10], 1);
	TextDrawSetProportional(Select_Hack[10], 1);
	TextDrawSetSelectable(Select_Hack[10], 1);

	Select_Hack[11] = TextDrawCreate(150.000000, 195.000000, "A");
	TextDrawFont(Select_Hack[11], 2);
	TextDrawLetterSize(Select_Hack[11], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[11], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[11], 1);
	TextDrawSetShadow(Select_Hack[11], 0);
	TextDrawAlignment(Select_Hack[11], 2);
	TextDrawColor(Select_Hack[11], -1);
	TextDrawBackgroundColor(Select_Hack[11], 255);
	TextDrawBoxColor(Select_Hack[11], 9109759);
	TextDrawUseBox(Select_Hack[11], 1);
	TextDrawSetProportional(Select_Hack[11], 1);
	TextDrawSetSelectable(Select_Hack[11], 1);

	Select_Hack[12] = TextDrawCreate(185.000000, 195.000000, "A");
	TextDrawFont(Select_Hack[12], 2);
	TextDrawLetterSize(Select_Hack[12], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[12], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[12], 1);
	TextDrawSetShadow(Select_Hack[12], 0);
	TextDrawAlignment(Select_Hack[12], 2);
	TextDrawColor(Select_Hack[12], -1);
	TextDrawBackgroundColor(Select_Hack[12], 255);
	TextDrawBoxColor(Select_Hack[12], 9109759);
	TextDrawUseBox(Select_Hack[12], 1);
	TextDrawSetProportional(Select_Hack[12], 1);
	TextDrawSetSelectable(Select_Hack[12], 1);

	Select_Hack[13] = TextDrawCreate(220.000000, 195.000000, "A");
	TextDrawFont(Select_Hack[13], 2);
	TextDrawLetterSize(Select_Hack[13], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[13], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[13], 1);
	TextDrawSetShadow(Select_Hack[13], 0);
	TextDrawAlignment(Select_Hack[13], 2);
	TextDrawColor(Select_Hack[13], -1);
	TextDrawBackgroundColor(Select_Hack[13], 255);
	TextDrawBoxColor(Select_Hack[13], 9109759);
	TextDrawUseBox(Select_Hack[13], 1);
	TextDrawSetProportional(Select_Hack[13], 1);
	TextDrawSetSelectable(Select_Hack[13], 1);

	Select_Hack[14] = TextDrawCreate(255.000000, 195.000000, "A");
	TextDrawFont(Select_Hack[14], 2);
	TextDrawLetterSize(Select_Hack[14], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[14], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[14], 1);
	TextDrawSetShadow(Select_Hack[14], 0);
	TextDrawAlignment(Select_Hack[14], 2);
	TextDrawColor(Select_Hack[14], -1);
	TextDrawBackgroundColor(Select_Hack[14], 255);
	TextDrawBoxColor(Select_Hack[14], 9109759);
	TextDrawUseBox(Select_Hack[14], 1);
	TextDrawSetProportional(Select_Hack[14], 1);
	TextDrawSetSelectable(Select_Hack[14], 1);

	Select_Hack[15] = TextDrawCreate(290.000000, 195.000000, "A");
	TextDrawFont(Select_Hack[15], 2);
	TextDrawLetterSize(Select_Hack[15], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[15], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[15], 1);
	TextDrawSetShadow(Select_Hack[15], 0);
	TextDrawAlignment(Select_Hack[15], 2);
	TextDrawColor(Select_Hack[15], -1);
	TextDrawBackgroundColor(Select_Hack[15], 255);
	TextDrawBoxColor(Select_Hack[15], 9109759);
	TextDrawUseBox(Select_Hack[15], 1);
	TextDrawSetProportional(Select_Hack[15], 1);
	TextDrawSetSelectable(Select_Hack[15], 1);

	Select_Hack[16] = TextDrawCreate(325.000000, 195.000000, "A");
	TextDrawFont(Select_Hack[16], 2);
	TextDrawLetterSize(Select_Hack[16], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[16], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[16], 1);
	TextDrawSetShadow(Select_Hack[16], 0);
	TextDrawAlignment(Select_Hack[16], 2);
	TextDrawColor(Select_Hack[16], -1);
	TextDrawBackgroundColor(Select_Hack[16], 255);
	TextDrawBoxColor(Select_Hack[16], 9109759);
	TextDrawUseBox(Select_Hack[16], 1);
	TextDrawSetProportional(Select_Hack[16], 1);
	TextDrawSetSelectable(Select_Hack[16], 1);

	Select_Hack[17] = TextDrawCreate(360.000000, 195.000000, "A");
	TextDrawFont(Select_Hack[17], 2);
	TextDrawLetterSize(Select_Hack[17], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[17], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[17], 1);
	TextDrawSetShadow(Select_Hack[17], 0);
	TextDrawAlignment(Select_Hack[17], 2);
	TextDrawColor(Select_Hack[17], -1);
	TextDrawBackgroundColor(Select_Hack[17], 255);
	TextDrawBoxColor(Select_Hack[17], 9109759);
	TextDrawUseBox(Select_Hack[17], 1);
	TextDrawSetProportional(Select_Hack[17], 1);
	TextDrawSetSelectable(Select_Hack[17], 1);

	Select_Hack[18] = TextDrawCreate(395.000000, 195.000000, "A");
	TextDrawFont(Select_Hack[18], 2);
	TextDrawLetterSize(Select_Hack[18], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[18], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[18], 1);
	TextDrawSetShadow(Select_Hack[18], 0);
	TextDrawAlignment(Select_Hack[18], 2);
	TextDrawColor(Select_Hack[18], -1);
	TextDrawBackgroundColor(Select_Hack[18], 255);
	TextDrawBoxColor(Select_Hack[18], 9109759);
	TextDrawUseBox(Select_Hack[18], 1);
	TextDrawSetProportional(Select_Hack[18], 1);
	TextDrawSetSelectable(Select_Hack[18], 1);

	Select_Hack[19] = TextDrawCreate(430.000000, 195.000000, "A");
	TextDrawFont(Select_Hack[19], 2);
	TextDrawLetterSize(Select_Hack[19], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[19], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[19], 1);
	TextDrawSetShadow(Select_Hack[19], 0);
	TextDrawAlignment(Select_Hack[19], 2);
	TextDrawColor(Select_Hack[19], -1);
	TextDrawBackgroundColor(Select_Hack[19], 255);
	TextDrawBoxColor(Select_Hack[19], 9109759);
	TextDrawUseBox(Select_Hack[19], 1);
	TextDrawSetProportional(Select_Hack[19], 1);
	TextDrawSetSelectable(Select_Hack[19], 1);

	Select_Hack[20] = TextDrawCreate(465.000000, 195.000000, "A");
	TextDrawFont(Select_Hack[20], 2);
	TextDrawLetterSize(Select_Hack[20], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[20], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[20], 1);
	TextDrawSetShadow(Select_Hack[20], 0);
	TextDrawAlignment(Select_Hack[20], 2);
	TextDrawColor(Select_Hack[20], -1);
	TextDrawBackgroundColor(Select_Hack[20], 255);
	TextDrawBoxColor(Select_Hack[20], 9109759);
	TextDrawUseBox(Select_Hack[20], 1);
	TextDrawSetProportional(Select_Hack[20], 1);
	TextDrawSetSelectable(Select_Hack[20], 1);

	Select_Hack[21] = TextDrawCreate(500.000000, 195.000000, "A");
	TextDrawFont(Select_Hack[21], 2);
	TextDrawLetterSize(Select_Hack[21], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[21], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[21], 1);
	TextDrawSetShadow(Select_Hack[21], 0);
	TextDrawAlignment(Select_Hack[21], 2);
	TextDrawColor(Select_Hack[21], -1);
	TextDrawBackgroundColor(Select_Hack[21], 255);
	TextDrawBoxColor(Select_Hack[21], 9109759);
	TextDrawUseBox(Select_Hack[21], 1);
	TextDrawSetProportional(Select_Hack[21], 1);
	TextDrawSetSelectable(Select_Hack[21], 1);

	Select_Hack[22] = TextDrawCreate(150.000000, 228.000000, "A");
	TextDrawFont(Select_Hack[22], 2);
	TextDrawLetterSize(Select_Hack[22], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[22], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[22], 1);
	TextDrawSetShadow(Select_Hack[22], 0);
	TextDrawAlignment(Select_Hack[22], 2);
	TextDrawColor(Select_Hack[22], -1);
	TextDrawBackgroundColor(Select_Hack[22], 255);
	TextDrawBoxColor(Select_Hack[22], 9109759);
	TextDrawUseBox(Select_Hack[22], 1);
	TextDrawSetProportional(Select_Hack[22], 1);
	TextDrawSetSelectable(Select_Hack[22], 1);

	Select_Hack[23] = TextDrawCreate(185.000000, 228.000000, "A");
	TextDrawFont(Select_Hack[23], 2);
	TextDrawLetterSize(Select_Hack[23], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[23], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[23], 1);
	TextDrawSetShadow(Select_Hack[23], 0);
	TextDrawAlignment(Select_Hack[23], 2);
	TextDrawColor(Select_Hack[23], -1);
	TextDrawBackgroundColor(Select_Hack[23], 255);
	TextDrawBoxColor(Select_Hack[23], 9109759);
	TextDrawUseBox(Select_Hack[23], 1);
	TextDrawSetProportional(Select_Hack[23], 1);
	TextDrawSetSelectable(Select_Hack[23], 1);

	Select_Hack[24] = TextDrawCreate(220.000000, 228.000000, "A");
	TextDrawFont(Select_Hack[24], 2);
	TextDrawLetterSize(Select_Hack[24], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[24], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[24], 1);
	TextDrawSetShadow(Select_Hack[24], 0);
	TextDrawAlignment(Select_Hack[24], 2);
	TextDrawColor(Select_Hack[24], -1);
	TextDrawBackgroundColor(Select_Hack[24], 255);
	TextDrawBoxColor(Select_Hack[24], 9109759);
	TextDrawUseBox(Select_Hack[24], 1);
	TextDrawSetProportional(Select_Hack[24], 1);
	TextDrawSetSelectable(Select_Hack[24], 1);

	Select_Hack[25] = TextDrawCreate(255.000000, 228.000000, "A");
	TextDrawFont(Select_Hack[25], 2);
	TextDrawLetterSize(Select_Hack[25], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[25], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[25], 1);
	TextDrawSetShadow(Select_Hack[25], 0);
	TextDrawAlignment(Select_Hack[25], 2);
	TextDrawColor(Select_Hack[25], -1);
	TextDrawBackgroundColor(Select_Hack[25], 255);
	TextDrawBoxColor(Select_Hack[25], 9109759);
	TextDrawUseBox(Select_Hack[25], 1);
	TextDrawSetProportional(Select_Hack[25], 1);
	TextDrawSetSelectable(Select_Hack[25], 1);

	Select_Hack[26] = TextDrawCreate(290.000000, 228.000000, "A");
	TextDrawFont(Select_Hack[26], 2);
	TextDrawLetterSize(Select_Hack[26], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[26], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[26], 1);
	TextDrawSetShadow(Select_Hack[26], 0);
	TextDrawAlignment(Select_Hack[26], 2);
	TextDrawColor(Select_Hack[26], -1);
	TextDrawBackgroundColor(Select_Hack[26], 255);
	TextDrawBoxColor(Select_Hack[26], 9109759);
	TextDrawUseBox(Select_Hack[26], 1);
	TextDrawSetProportional(Select_Hack[26], 1);
	TextDrawSetSelectable(Select_Hack[26], 1);

	Select_Hack[27] = TextDrawCreate(325.000000, 228.000000, "A");
	TextDrawFont(Select_Hack[27], 2);
	TextDrawLetterSize(Select_Hack[27], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[27], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[27], 1);
	TextDrawSetShadow(Select_Hack[27], 0);
	TextDrawAlignment(Select_Hack[27], 2);
	TextDrawColor(Select_Hack[27], -1);
	TextDrawBackgroundColor(Select_Hack[27], 255);
	TextDrawBoxColor(Select_Hack[27], 9109759);
	TextDrawUseBox(Select_Hack[27], 1);
	TextDrawSetProportional(Select_Hack[27], 1);
	TextDrawSetSelectable(Select_Hack[27], 1);

	Select_Hack[28] = TextDrawCreate(360.000000, 228.000000, "A");
	TextDrawFont(Select_Hack[28], 2);
	TextDrawLetterSize(Select_Hack[28], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[28], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[28], 1);
	TextDrawSetShadow(Select_Hack[28], 0);
	TextDrawAlignment(Select_Hack[28], 2);
	TextDrawColor(Select_Hack[28], -1);
	TextDrawBackgroundColor(Select_Hack[28], 255);
	TextDrawBoxColor(Select_Hack[28], 9109759);
	TextDrawUseBox(Select_Hack[28], 1);
	TextDrawSetProportional(Select_Hack[28], 1);
	TextDrawSetSelectable(Select_Hack[28], 1);

	Select_Hack[29] = TextDrawCreate(395.000000, 228.000000, "A");
	TextDrawFont(Select_Hack[29], 2);
	TextDrawLetterSize(Select_Hack[29], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[29], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[29], 1);
	TextDrawSetShadow(Select_Hack[29], 0);
	TextDrawAlignment(Select_Hack[29], 2);
	TextDrawColor(Select_Hack[29], -1);
	TextDrawBackgroundColor(Select_Hack[29], 255);
	TextDrawBoxColor(Select_Hack[29], 9109759);
	TextDrawUseBox(Select_Hack[29], 1);
	TextDrawSetProportional(Select_Hack[29], 1);
	TextDrawSetSelectable(Select_Hack[29], 1);

	Select_Hack[30] = TextDrawCreate(430.000000, 228.000000, "A");
	TextDrawFont(Select_Hack[30], 2);
	TextDrawLetterSize(Select_Hack[30], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[30], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[30], 1);
	TextDrawSetShadow(Select_Hack[30], 0);
	TextDrawAlignment(Select_Hack[30], 2);
	TextDrawColor(Select_Hack[30], -1);
	TextDrawBackgroundColor(Select_Hack[30], 255);
	TextDrawBoxColor(Select_Hack[30], 9109759);
	TextDrawUseBox(Select_Hack[30], 1);
	TextDrawSetProportional(Select_Hack[30], 1);
	TextDrawSetSelectable(Select_Hack[30], 1);

	Select_Hack[31] = TextDrawCreate(465.000000, 228.000000, "A");
	TextDrawFont(Select_Hack[31], 2);
	TextDrawLetterSize(Select_Hack[31], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[31], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[31], 1);
	TextDrawSetShadow(Select_Hack[31], 0);
	TextDrawAlignment(Select_Hack[31], 2);
	TextDrawColor(Select_Hack[31], -1);
	TextDrawBackgroundColor(Select_Hack[31], 255);
	TextDrawBoxColor(Select_Hack[31], 9109759);
	TextDrawUseBox(Select_Hack[31], 1);
	TextDrawSetProportional(Select_Hack[31], 1);
	TextDrawSetSelectable(Select_Hack[31], 1);

	Select_Hack[32] = TextDrawCreate(500.000000, 228.000000, "A");
	TextDrawFont(Select_Hack[32], 2);
	TextDrawLetterSize(Select_Hack[32], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[32], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[32], 1);
	TextDrawSetShadow(Select_Hack[32], 0);
	TextDrawAlignment(Select_Hack[32], 2);
	TextDrawColor(Select_Hack[32], -1);
	TextDrawBackgroundColor(Select_Hack[32], 255);
	TextDrawBoxColor(Select_Hack[32], 9109759);
	TextDrawUseBox(Select_Hack[32], 1);
	TextDrawSetProportional(Select_Hack[32], 1);
	TextDrawSetSelectable(Select_Hack[32], 1);

	Select_Hack[33] = TextDrawCreate(150.000000, 261.000000, "A");
	TextDrawFont(Select_Hack[33], 2);
	TextDrawLetterSize(Select_Hack[33], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[33], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[33], 1);
	TextDrawSetShadow(Select_Hack[33], 0);
	TextDrawAlignment(Select_Hack[33], 2);
	TextDrawColor(Select_Hack[33], -1);
	TextDrawBackgroundColor(Select_Hack[33], 255);
	TextDrawBoxColor(Select_Hack[33], 9109759);
	TextDrawUseBox(Select_Hack[33], 1);
	TextDrawSetProportional(Select_Hack[33], 1);
	TextDrawSetSelectable(Select_Hack[33], 1);

	Select_Hack[34] = TextDrawCreate(185.000000, 261.000000, "A");
	TextDrawFont(Select_Hack[34], 2);
	TextDrawLetterSize(Select_Hack[34], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[34], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[34], 1);
	TextDrawSetShadow(Select_Hack[34], 0);
	TextDrawAlignment(Select_Hack[34], 2);
	TextDrawColor(Select_Hack[34], -1);
	TextDrawBackgroundColor(Select_Hack[34], 255);
	TextDrawBoxColor(Select_Hack[34], 9109759);
	TextDrawUseBox(Select_Hack[34], 1);
	TextDrawSetProportional(Select_Hack[34], 1);
	TextDrawSetSelectable(Select_Hack[34], 1);

	Select_Hack[35] = TextDrawCreate(220.000000, 261.000000, "A");
	TextDrawFont(Select_Hack[35], 2);
	TextDrawLetterSize(Select_Hack[35], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[35], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[35], 1);
	TextDrawSetShadow(Select_Hack[35], 0);
	TextDrawAlignment(Select_Hack[35], 2);
	TextDrawColor(Select_Hack[35], -1);
	TextDrawBackgroundColor(Select_Hack[35], 255);
	TextDrawBoxColor(Select_Hack[35], 9109759);
	TextDrawUseBox(Select_Hack[35], 1);
	TextDrawSetProportional(Select_Hack[35], 1);
	TextDrawSetSelectable(Select_Hack[35], 1);

	Select_Hack[36] = TextDrawCreate(255.000000, 261.000000, "A");
	TextDrawFont(Select_Hack[36], 2);
	TextDrawLetterSize(Select_Hack[36], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[36], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[36], 1);
	TextDrawSetShadow(Select_Hack[36], 0);
	TextDrawAlignment(Select_Hack[36], 2);
	TextDrawColor(Select_Hack[36], -1);
	TextDrawBackgroundColor(Select_Hack[36], 255);
	TextDrawBoxColor(Select_Hack[36], 9109759);
	TextDrawUseBox(Select_Hack[36], 1);
	TextDrawSetProportional(Select_Hack[36], 1);
	TextDrawSetSelectable(Select_Hack[36], 1);

	Select_Hack[37] = TextDrawCreate(290.000000, 261.000000, "A");
	TextDrawFont(Select_Hack[37], 2);
	TextDrawLetterSize(Select_Hack[37], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[37], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[37], 1);
	TextDrawSetShadow(Select_Hack[37], 0);
	TextDrawAlignment(Select_Hack[37], 2);
	TextDrawColor(Select_Hack[37], -1);
	TextDrawBackgroundColor(Select_Hack[37], 255);
	TextDrawBoxColor(Select_Hack[37], 9109759);
	TextDrawUseBox(Select_Hack[37], 1);
	TextDrawSetProportional(Select_Hack[37], 1);
	TextDrawSetSelectable(Select_Hack[37], 1);

	Select_Hack[38] = TextDrawCreate(325.000000, 261.000000, "A");
	TextDrawFont(Select_Hack[38], 2);
	TextDrawLetterSize(Select_Hack[38], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[38], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[38], 1);
	TextDrawSetShadow(Select_Hack[38], 0);
	TextDrawAlignment(Select_Hack[38], 2);
	TextDrawColor(Select_Hack[38], -1);
	TextDrawBackgroundColor(Select_Hack[38], 255);
	TextDrawBoxColor(Select_Hack[38], 9109759);
	TextDrawUseBox(Select_Hack[38], 1);
	TextDrawSetProportional(Select_Hack[38], 1);
	TextDrawSetSelectable(Select_Hack[38], 1);

	Select_Hack[39] = TextDrawCreate(360.000000, 261.000000, "A");
	TextDrawFont(Select_Hack[39], 2);
	TextDrawLetterSize(Select_Hack[39], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[39], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[39], 1);
	TextDrawSetShadow(Select_Hack[39], 0);
	TextDrawAlignment(Select_Hack[39], 2);
	TextDrawColor(Select_Hack[39], -1);
	TextDrawBackgroundColor(Select_Hack[39], 255);
	TextDrawBoxColor(Select_Hack[39], 9109759);
	TextDrawUseBox(Select_Hack[39], 1);
	TextDrawSetProportional(Select_Hack[39], 1);
	TextDrawSetSelectable(Select_Hack[39], 1);

	Select_Hack[40] = TextDrawCreate(395.000000, 261.000000, "A");
	TextDrawFont(Select_Hack[40], 2);
	TextDrawLetterSize(Select_Hack[40], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[40], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[40], 1);
	TextDrawSetShadow(Select_Hack[40], 0);
	TextDrawAlignment(Select_Hack[40], 2);
	TextDrawColor(Select_Hack[40], -1);
	TextDrawBackgroundColor(Select_Hack[40], 255);
	TextDrawBoxColor(Select_Hack[40], 9109759);
	TextDrawUseBox(Select_Hack[40], 1);
	TextDrawSetProportional(Select_Hack[40], 1);
	TextDrawSetSelectable(Select_Hack[40], 1);

	Select_Hack[41] = TextDrawCreate(430.000000, 261.000000, "A");
	TextDrawFont(Select_Hack[41], 2);
	TextDrawLetterSize(Select_Hack[41], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[41], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[41], 1);
	TextDrawSetShadow(Select_Hack[41], 0);
	TextDrawAlignment(Select_Hack[41], 2);
	TextDrawColor(Select_Hack[41], -1);
	TextDrawBackgroundColor(Select_Hack[41], 255);
	TextDrawBoxColor(Select_Hack[41], 9109759);
	TextDrawUseBox(Select_Hack[41], 1);
	TextDrawSetProportional(Select_Hack[41], 1);
	TextDrawSetSelectable(Select_Hack[41], 1);

	Select_Hack[42] = TextDrawCreate(465.000000, 261.000000, "A");
	TextDrawFont(Select_Hack[42], 2);
	TextDrawLetterSize(Select_Hack[42], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[42], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[42], 1);
	TextDrawSetShadow(Select_Hack[42], 0);
	TextDrawAlignment(Select_Hack[42], 2);
	TextDrawColor(Select_Hack[42], -1);
	TextDrawBackgroundColor(Select_Hack[42], 255);
	TextDrawBoxColor(Select_Hack[42], 9109759);
	TextDrawUseBox(Select_Hack[42], 1);
	TextDrawSetProportional(Select_Hack[42], 1);
	TextDrawSetSelectable(Select_Hack[42], 1);

	Select_Hack[43] = TextDrawCreate(500.000000, 261.000000, "A");
	TextDrawFont(Select_Hack[43], 2);
	TextDrawLetterSize(Select_Hack[43], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[43], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[43], 1);
	TextDrawSetShadow(Select_Hack[43], 0);
	TextDrawAlignment(Select_Hack[43], 2);
	TextDrawColor(Select_Hack[43], -1);
	TextDrawBackgroundColor(Select_Hack[43], 255);
	TextDrawBoxColor(Select_Hack[43], 9109759);
	TextDrawUseBox(Select_Hack[43], 1);
	TextDrawSetProportional(Select_Hack[43], 1);
	TextDrawSetSelectable(Select_Hack[43], 1);

	Select_Hack[44] = TextDrawCreate(150.000000, 294.000000, "A");
	TextDrawFont(Select_Hack[44], 2);
	TextDrawLetterSize(Select_Hack[44], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[44], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[44], 1);
	TextDrawSetShadow(Select_Hack[44], 0);
	TextDrawAlignment(Select_Hack[44], 2);
	TextDrawColor(Select_Hack[44], -1);
	TextDrawBackgroundColor(Select_Hack[44], 255);
	TextDrawBoxColor(Select_Hack[44], 9109759);
	TextDrawUseBox(Select_Hack[44], 1);
	TextDrawSetProportional(Select_Hack[44], 1);
	TextDrawSetSelectable(Select_Hack[44], 1);

	Select_Hack[45] = TextDrawCreate(185.000000, 294.000000, "A");
	TextDrawFont(Select_Hack[45], 2);
	TextDrawLetterSize(Select_Hack[45], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[45], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[45], 1);
	TextDrawSetShadow(Select_Hack[45], 0);
	TextDrawAlignment(Select_Hack[45], 2);
	TextDrawColor(Select_Hack[45], -1);
	TextDrawBackgroundColor(Select_Hack[45], 255);
	TextDrawBoxColor(Select_Hack[45], 9109759);
	TextDrawUseBox(Select_Hack[45], 1);
	TextDrawSetProportional(Select_Hack[45], 1);
	TextDrawSetSelectable(Select_Hack[45], 1);

	Select_Hack[46] = TextDrawCreate(220.000000, 294.000000, "A");
	TextDrawFont(Select_Hack[46], 2);
	TextDrawLetterSize(Select_Hack[46], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[46], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[46], 1);
	TextDrawSetShadow(Select_Hack[46], 0);
	TextDrawAlignment(Select_Hack[46], 2);
	TextDrawColor(Select_Hack[46], -1);
	TextDrawBackgroundColor(Select_Hack[46], 255);
	TextDrawBoxColor(Select_Hack[46], 9109759);
	TextDrawUseBox(Select_Hack[46], 1);
	TextDrawSetProportional(Select_Hack[46], 1);
	TextDrawSetSelectable(Select_Hack[46], 1);

	Select_Hack[47] = TextDrawCreate(255.000000, 294.000000, "A");
	TextDrawFont(Select_Hack[47], 2);
	TextDrawLetterSize(Select_Hack[47], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[47], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[47], 1);
	TextDrawSetShadow(Select_Hack[47], 0);
	TextDrawAlignment(Select_Hack[47], 2);
	TextDrawColor(Select_Hack[47], -1);
	TextDrawBackgroundColor(Select_Hack[47], 255);
	TextDrawBoxColor(Select_Hack[47], 9109759);
	TextDrawUseBox(Select_Hack[47], 1);
	TextDrawSetProportional(Select_Hack[47], 1);
	TextDrawSetSelectable(Select_Hack[47], 1);

	Select_Hack[48] = TextDrawCreate(290.000000, 294.000000, "A");
	TextDrawFont(Select_Hack[48], 2);
	TextDrawLetterSize(Select_Hack[48], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[48], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[48], 1);
	TextDrawSetShadow(Select_Hack[48], 0);
	TextDrawAlignment(Select_Hack[48], 2);
	TextDrawColor(Select_Hack[48], -1);
	TextDrawBackgroundColor(Select_Hack[48], 255);
	TextDrawBoxColor(Select_Hack[48], 9109759);
	TextDrawUseBox(Select_Hack[48], 1);
	TextDrawSetProportional(Select_Hack[48], 1);
	TextDrawSetSelectable(Select_Hack[48], 1);

	Select_Hack[49] = TextDrawCreate(325.000000, 294.000000, "A");
	TextDrawFont(Select_Hack[49], 2);
	TextDrawLetterSize(Select_Hack[49], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[49], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[49], 1);
	TextDrawSetShadow(Select_Hack[49], 0);
	TextDrawAlignment(Select_Hack[49], 2);
	TextDrawColor(Select_Hack[49], -1);
	TextDrawBackgroundColor(Select_Hack[49], 255);
	TextDrawBoxColor(Select_Hack[49], 9109759);
	TextDrawUseBox(Select_Hack[49], 1);
	TextDrawSetProportional(Select_Hack[49], 1);
	TextDrawSetSelectable(Select_Hack[49], 1);

	Select_Hack[50] = TextDrawCreate(360.000000, 294.000000, "A");
	TextDrawFont(Select_Hack[50], 2);
	TextDrawLetterSize(Select_Hack[50], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[50], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[50], 1);
	TextDrawSetShadow(Select_Hack[50], 0);
	TextDrawAlignment(Select_Hack[50], 2);
	TextDrawColor(Select_Hack[50], -1);
	TextDrawBackgroundColor(Select_Hack[50], 255);
	TextDrawBoxColor(Select_Hack[50], 9109759);
	TextDrawUseBox(Select_Hack[50], 1);
	TextDrawSetProportional(Select_Hack[50], 1);
	TextDrawSetSelectable(Select_Hack[50], 1);

	Select_Hack[51] = TextDrawCreate(395.000000, 294.000000, "A");
	TextDrawFont(Select_Hack[51], 2);
	TextDrawLetterSize(Select_Hack[51], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[51], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[51], 1);
	TextDrawSetShadow(Select_Hack[51], 0);
	TextDrawAlignment(Select_Hack[51], 2);
	TextDrawColor(Select_Hack[51], -1);
	TextDrawBackgroundColor(Select_Hack[51], 255);
	TextDrawBoxColor(Select_Hack[51], 9109759);
	TextDrawUseBox(Select_Hack[51], 1);
	TextDrawSetProportional(Select_Hack[51], 1);
	TextDrawSetSelectable(Select_Hack[51], 1);

	Select_Hack[52] = TextDrawCreate(430.000000, 294.000000, "A");
	TextDrawFont(Select_Hack[52], 2);
	TextDrawLetterSize(Select_Hack[52], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[52], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[52], 1);
	TextDrawSetShadow(Select_Hack[52], 0);
	TextDrawAlignment(Select_Hack[52], 2);
	TextDrawColor(Select_Hack[52], -1);
	TextDrawBackgroundColor(Select_Hack[52], 255);
	TextDrawBoxColor(Select_Hack[52], 9109759);
	TextDrawUseBox(Select_Hack[52], 1);
	TextDrawSetProportional(Select_Hack[52], 1);
	TextDrawSetSelectable(Select_Hack[52], 1);

	Select_Hack[53] = TextDrawCreate(465.000000, 294.000000, "A");
	TextDrawFont(Select_Hack[53], 2);
	TextDrawLetterSize(Select_Hack[53], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[53], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[53], 1);
	TextDrawSetShadow(Select_Hack[53], 0);
	TextDrawAlignment(Select_Hack[53], 2);
	TextDrawColor(Select_Hack[53], -1);
	TextDrawBackgroundColor(Select_Hack[53], 255);
	TextDrawBoxColor(Select_Hack[53], 9109759);
	TextDrawUseBox(Select_Hack[53], 1);
	TextDrawSetProportional(Select_Hack[53], 1);
	TextDrawSetSelectable(Select_Hack[53], 1);

	Select_Hack[54] = TextDrawCreate(500.000000, 294.000000, "A");
	TextDrawFont(Select_Hack[54], 2);
	TextDrawLetterSize(Select_Hack[54], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[54], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[54], 1);
	TextDrawSetShadow(Select_Hack[54], 0);
	TextDrawAlignment(Select_Hack[54], 2);
	TextDrawColor(Select_Hack[54], -1);
	TextDrawBackgroundColor(Select_Hack[54], 255);
	TextDrawBoxColor(Select_Hack[54], 9109759);
	TextDrawUseBox(Select_Hack[54], 1);
	TextDrawSetProportional(Select_Hack[54], 1);
	TextDrawSetSelectable(Select_Hack[54], 1);

	Select_Hack[55] = TextDrawCreate(150.000000, 327.000000, "A");
	TextDrawFont(Select_Hack[55], 2);
	TextDrawLetterSize(Select_Hack[55], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[55], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[55], 1);
	TextDrawSetShadow(Select_Hack[55], 0);
	TextDrawAlignment(Select_Hack[55], 2);
	TextDrawColor(Select_Hack[55], -1);
	TextDrawBackgroundColor(Select_Hack[55], 255);
	TextDrawBoxColor(Select_Hack[55], 9109759);
	TextDrawUseBox(Select_Hack[55], 1);
	TextDrawSetProportional(Select_Hack[55], 1);
	TextDrawSetSelectable(Select_Hack[55], 1);

	Select_Hack[56] = TextDrawCreate(185.000000, 327.000000, "A");
	TextDrawFont(Select_Hack[56], 2);
	TextDrawLetterSize(Select_Hack[56], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[56], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[56], 1);
	TextDrawSetShadow(Select_Hack[56], 0);
	TextDrawAlignment(Select_Hack[56], 2);
	TextDrawColor(Select_Hack[56], -1);
	TextDrawBackgroundColor(Select_Hack[56], 255);
	TextDrawBoxColor(Select_Hack[56], 9109759);
	TextDrawUseBox(Select_Hack[56], 1);
	TextDrawSetProportional(Select_Hack[56], 1);
	TextDrawSetSelectable(Select_Hack[56], 1);

	Select_Hack[57] = TextDrawCreate(220.000000, 327.000000, "A");
	TextDrawFont(Select_Hack[57], 2);
	TextDrawLetterSize(Select_Hack[57], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[57], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[57], 1);
	TextDrawSetShadow(Select_Hack[57], 0);
	TextDrawAlignment(Select_Hack[57], 2);
	TextDrawColor(Select_Hack[57], -1);
	TextDrawBackgroundColor(Select_Hack[57], 255);
	TextDrawBoxColor(Select_Hack[57], 9109759);
	TextDrawUseBox(Select_Hack[57], 1);
	TextDrawSetProportional(Select_Hack[57], 1);
	TextDrawSetSelectable(Select_Hack[57], 1);

	Select_Hack[58] = TextDrawCreate(255.000000, 327.000000, "A");
	TextDrawFont(Select_Hack[58], 2);
	TextDrawLetterSize(Select_Hack[58], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[58], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[58], 1);
	TextDrawSetShadow(Select_Hack[58], 0);
	TextDrawAlignment(Select_Hack[58], 2);
	TextDrawColor(Select_Hack[58], -1);
	TextDrawBackgroundColor(Select_Hack[58], 255);
	TextDrawBoxColor(Select_Hack[58], 9109759);
	TextDrawUseBox(Select_Hack[58], 1);
	TextDrawSetProportional(Select_Hack[58], 1);
	TextDrawSetSelectable(Select_Hack[58], 1);

	Select_Hack[59] = TextDrawCreate(290.000000, 327.000000, "A");
	TextDrawFont(Select_Hack[59], 2);
	TextDrawLetterSize(Select_Hack[59], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[59], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[59], 1);
	TextDrawSetShadow(Select_Hack[59], 0);
	TextDrawAlignment(Select_Hack[59], 2);
	TextDrawColor(Select_Hack[59], -1);
	TextDrawBackgroundColor(Select_Hack[59], 255);
	TextDrawBoxColor(Select_Hack[59], 9109759);
	TextDrawUseBox(Select_Hack[59], 1);
	TextDrawSetProportional(Select_Hack[59], 1);
	TextDrawSetSelectable(Select_Hack[59], 1);

	Select_Hack[60] = TextDrawCreate(325.000000, 327.000000, "A");
	TextDrawFont(Select_Hack[60], 2);
	TextDrawLetterSize(Select_Hack[60], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[60], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[60], 1);
	TextDrawSetShadow(Select_Hack[60], 0);
	TextDrawAlignment(Select_Hack[60], 2);
	TextDrawColor(Select_Hack[60], -1);
	TextDrawBackgroundColor(Select_Hack[60], 255);
	TextDrawBoxColor(Select_Hack[60], 9109759);
	TextDrawUseBox(Select_Hack[60], 1);
	TextDrawSetProportional(Select_Hack[60], 1);
	TextDrawSetSelectable(Select_Hack[60], 1);

	Select_Hack[61] = TextDrawCreate(360.000000, 327.000000, "A");
	TextDrawFont(Select_Hack[61], 2);
	TextDrawLetterSize(Select_Hack[61], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[61], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[61], 1);
	TextDrawSetShadow(Select_Hack[61], 0);
	TextDrawAlignment(Select_Hack[61], 2);
	TextDrawColor(Select_Hack[61], -1);
	TextDrawBackgroundColor(Select_Hack[61], 255);
	TextDrawBoxColor(Select_Hack[61], 9109759);
	TextDrawUseBox(Select_Hack[61], 1);
	TextDrawSetProportional(Select_Hack[61], 1);
	TextDrawSetSelectable(Select_Hack[61], 1);

	Select_Hack[62] = TextDrawCreate(395.000000, 327.000000, "A");
	TextDrawFont(Select_Hack[62], 2);
	TextDrawLetterSize(Select_Hack[62], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[62], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[62], 1);
	TextDrawSetShadow(Select_Hack[62], 0);
	TextDrawAlignment(Select_Hack[62], 2);
	TextDrawColor(Select_Hack[62], -1);
	TextDrawBackgroundColor(Select_Hack[62], 255);
	TextDrawBoxColor(Select_Hack[62], 9109759);
	TextDrawUseBox(Select_Hack[62], 1);
	TextDrawSetProportional(Select_Hack[62], 1);
	TextDrawSetSelectable(Select_Hack[62], 1);

	Select_Hack[63] = TextDrawCreate(430.000000, 327.000000, "A");
	TextDrawFont(Select_Hack[63], 2);
	TextDrawLetterSize(Select_Hack[63], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[63], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[63], 1);
	TextDrawSetShadow(Select_Hack[63], 0);
	TextDrawAlignment(Select_Hack[63], 2);
	TextDrawColor(Select_Hack[63], -1);
	TextDrawBackgroundColor(Select_Hack[63], 255);
	TextDrawBoxColor(Select_Hack[63], 9109759);
	TextDrawUseBox(Select_Hack[63], 1);
	TextDrawSetProportional(Select_Hack[63], 1);
	TextDrawSetSelectable(Select_Hack[63], 1);

	Select_Hack[64] = TextDrawCreate(465.000000, 327.000000, "A");
	TextDrawFont(Select_Hack[64], 2);
	TextDrawLetterSize(Select_Hack[64], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[64], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[64], 1);
	TextDrawSetShadow(Select_Hack[64], 0);
	TextDrawAlignment(Select_Hack[64], 2);
	TextDrawColor(Select_Hack[64], -1);
	TextDrawBackgroundColor(Select_Hack[64], 255);
	TextDrawBoxColor(Select_Hack[64], 9109759);
	TextDrawUseBox(Select_Hack[64], 1);
	TextDrawSetProportional(Select_Hack[64], 1);
	TextDrawSetSelectable(Select_Hack[64], 1);

	Select_Hack[65] = TextDrawCreate(500.000000, 327.000000, "A");
	TextDrawFont(Select_Hack[65], 2);
	TextDrawLetterSize(Select_Hack[65], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[65], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[65], 1);
	TextDrawSetShadow(Select_Hack[65], 0);
	TextDrawAlignment(Select_Hack[65], 2);
	TextDrawColor(Select_Hack[65], -1);
	TextDrawBackgroundColor(Select_Hack[65], 255);
	TextDrawBoxColor(Select_Hack[65], 9109759);
	TextDrawUseBox(Select_Hack[65], 1);
	TextDrawSetProportional(Select_Hack[65], 1);
	TextDrawSetSelectable(Select_Hack[65], 1);

	Select_Hack[66] = TextDrawCreate(150.000000, 360.000000, "A");
	TextDrawFont(Select_Hack[66], 2);
	TextDrawLetterSize(Select_Hack[66], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[66], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[66], 1);
	TextDrawSetShadow(Select_Hack[66], 0);
	TextDrawAlignment(Select_Hack[66], 2);
	TextDrawColor(Select_Hack[66], -1);
	TextDrawBackgroundColor(Select_Hack[66], 255);
	TextDrawBoxColor(Select_Hack[66], 9109759);
	TextDrawUseBox(Select_Hack[66], 1);
	TextDrawSetProportional(Select_Hack[66], 1);
	TextDrawSetSelectable(Select_Hack[66], 1);

	Select_Hack[67] = TextDrawCreate(185.000000, 360.000000, "A");
	TextDrawFont(Select_Hack[67], 2);
	TextDrawLetterSize(Select_Hack[67], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[67], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[67], 1);
	TextDrawSetShadow(Select_Hack[67], 0);
	TextDrawAlignment(Select_Hack[67], 2);
	TextDrawColor(Select_Hack[67], -1);
	TextDrawBackgroundColor(Select_Hack[67], 255);
	TextDrawBoxColor(Select_Hack[67], 9109759);
	TextDrawUseBox(Select_Hack[67], 1);
	TextDrawSetProportional(Select_Hack[67], 1);
	TextDrawSetSelectable(Select_Hack[67], 1);

	Select_Hack[68] = TextDrawCreate(220.000000, 360.000000, "A");
	TextDrawFont(Select_Hack[68], 2);
	TextDrawLetterSize(Select_Hack[68], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[68], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[68], 1);
	TextDrawSetShadow(Select_Hack[68], 0);
	TextDrawAlignment(Select_Hack[68], 2);
	TextDrawColor(Select_Hack[68], -1);
	TextDrawBackgroundColor(Select_Hack[68], 255);
	TextDrawBoxColor(Select_Hack[68], 9109759);
	TextDrawUseBox(Select_Hack[68], 1);
	TextDrawSetProportional(Select_Hack[68], 1);
	TextDrawSetSelectable(Select_Hack[68], 1);

	Select_Hack[69] = TextDrawCreate(255.000000, 360.000000, "A");
	TextDrawFont(Select_Hack[69], 2);
	TextDrawLetterSize(Select_Hack[69], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[69], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[69], 1);
	TextDrawSetShadow(Select_Hack[69], 0);
	TextDrawAlignment(Select_Hack[69], 2);
	TextDrawColor(Select_Hack[69], -1);
	TextDrawBackgroundColor(Select_Hack[69], 255);
	TextDrawBoxColor(Select_Hack[69], 9109759);
	TextDrawUseBox(Select_Hack[69], 1);
	TextDrawSetProportional(Select_Hack[69], 1);
	TextDrawSetSelectable(Select_Hack[69], 1);

	Select_Hack[70] = TextDrawCreate(290.000000, 360.000000, "A");
	TextDrawFont(Select_Hack[70], 2);
	TextDrawLetterSize(Select_Hack[70], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[70], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[70], 1);
	TextDrawSetShadow(Select_Hack[70], 0);
	TextDrawAlignment(Select_Hack[70], 2);
	TextDrawColor(Select_Hack[70], -1);
	TextDrawBackgroundColor(Select_Hack[70], 255);
	TextDrawBoxColor(Select_Hack[70], 9109759);
	TextDrawUseBox(Select_Hack[70], 1);
	TextDrawSetProportional(Select_Hack[70], 1);
	TextDrawSetSelectable(Select_Hack[70], 1);

	Select_Hack[71] = TextDrawCreate(325.000000, 360.000000, "A");
	TextDrawFont(Select_Hack[71], 2);
	TextDrawLetterSize(Select_Hack[71], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[71], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[71], 1);
	TextDrawSetShadow(Select_Hack[71], 0);
	TextDrawAlignment(Select_Hack[71], 2);
	TextDrawColor(Select_Hack[71], -1);
	TextDrawBackgroundColor(Select_Hack[71], 255);
	TextDrawBoxColor(Select_Hack[71], 9109759);
	TextDrawUseBox(Select_Hack[71], 1);
	TextDrawSetProportional(Select_Hack[71], 1);
	TextDrawSetSelectable(Select_Hack[71], 1);

	Select_Hack[72] = TextDrawCreate(360.000000, 360.000000, "A");
	TextDrawFont(Select_Hack[72], 2);
	TextDrawLetterSize(Select_Hack[72], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[72], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[72], 1);
	TextDrawSetShadow(Select_Hack[72], 0);
	TextDrawAlignment(Select_Hack[72], 2);
	TextDrawColor(Select_Hack[72], -1);
	TextDrawBackgroundColor(Select_Hack[72], 255);
	TextDrawBoxColor(Select_Hack[72], 9109759);
	TextDrawUseBox(Select_Hack[72], 1);
	TextDrawSetProportional(Select_Hack[72], 1);
	TextDrawSetSelectable(Select_Hack[72], 1);

	Select_Hack[73] = TextDrawCreate(395.000000, 360.000000, "A");
	TextDrawFont(Select_Hack[73], 2);
	TextDrawLetterSize(Select_Hack[73], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[73], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[73], 1);
	TextDrawSetShadow(Select_Hack[73], 0);
	TextDrawAlignment(Select_Hack[73], 2);
	TextDrawColor(Select_Hack[73], -1);
	TextDrawBackgroundColor(Select_Hack[73], 255);
	TextDrawBoxColor(Select_Hack[73], 9109759);
	TextDrawUseBox(Select_Hack[73], 1);
	TextDrawSetProportional(Select_Hack[73], 1);
	TextDrawSetSelectable(Select_Hack[73], 1);

	Select_Hack[74] = TextDrawCreate(430.000000, 360.000000, "A");
	TextDrawFont(Select_Hack[74], 2);
	TextDrawLetterSize(Select_Hack[74], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[74], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[74], 1);
	TextDrawSetShadow(Select_Hack[74], 0);
	TextDrawAlignment(Select_Hack[74], 2);
	TextDrawColor(Select_Hack[74], -1);
	TextDrawBackgroundColor(Select_Hack[74], 255);
	TextDrawBoxColor(Select_Hack[74], 9109759);
	TextDrawUseBox(Select_Hack[74], 1);
	TextDrawSetProportional(Select_Hack[74], 1);
	TextDrawSetSelectable(Select_Hack[74], 1);

	Select_Hack[75] = TextDrawCreate(465.000000, 360.000000, "A");
	TextDrawFont(Select_Hack[75], 2);
	TextDrawLetterSize(Select_Hack[75], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[75], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[75], 1);
	TextDrawSetShadow(Select_Hack[75], 0);
	TextDrawAlignment(Select_Hack[75], 2);
	TextDrawColor(Select_Hack[75], -1);
	TextDrawBackgroundColor(Select_Hack[75], 255);
	TextDrawBoxColor(Select_Hack[75], 9109759);
	TextDrawUseBox(Select_Hack[75], 1);
	TextDrawSetProportional(Select_Hack[75], 1);
	TextDrawSetSelectable(Select_Hack[75], 1);

	Select_Hack[76] = TextDrawCreate(500.000000, 360.000000, "A");
	TextDrawFont(Select_Hack[76], 2);
	TextDrawLetterSize(Select_Hack[76], 0.258332, 2.099997);
	TextDrawTextSize(Select_Hack[76], 16.500000, 22.500000);
	TextDrawSetOutline(Select_Hack[76], 1);
	TextDrawSetShadow(Select_Hack[76], 0);
	TextDrawAlignment(Select_Hack[76], 2);
	TextDrawColor(Select_Hack[76], -1);
	TextDrawBackgroundColor(Select_Hack[76], 255);
	TextDrawBoxColor(Select_Hack[76], 9109759);
	TextDrawUseBox(Select_Hack[76], 1);
	TextDrawSetProportional(Select_Hack[76], 1);
	TextDrawSetSelectable(Select_Hack[76], 1);
	return 1;
}

stock Hack_Hide(playerid)
{
	AccountData[playerid][pHacking] = 0;
	TextDrawHideForPlayer(playerid, HackTD[0]);
	TextDrawHideForPlayer(playerid, HackTD[1]);
	TextDrawHideForPlayer(playerid, HackTD[2]);
	TextDrawHideForPlayer(playerid, Random_Hack[0]);
	TextDrawHideForPlayer(playerid, Random_Hack[1]);
	TextDrawHideForPlayer(playerid, Random_Hack[2]);
	TextDrawHideForPlayer(playerid, Random_Hack[3]);
	for(new i = 0; i<sizeof(Select_Hack); i++) TextDrawHideForPlayer(playerid, Select_Hack[i]);
	TogglePlayerControllable(playerid, true);
	CancelSelectTextDraw(playerid);	
	SendClientMessageToAll(COLOR_BLUE, "SAPD:{FFFFFF}TELAH TERJADI ROBBANK DI BANK BESAR,WARGA HARAP MENJAUH DARI SEKITAR!");	
	Inventory_Remove(playerid, "Lockpick", 5); 	
	new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    SendFactionMessage(1, COLOR_RADIO, "** [SAPD ROB] Terjadi pembobolan berangkas Besar di daerah %s ",  GetLocation(x, y, z));				
	return 1;
}

stock Hack_Init(playerid)
{
	TextDrawShowForPlayer(playerid, HackTD[0]);
	TextDrawShowForPlayer(playerid, HackTD[1]);
	TextDrawShowForPlayer(playerid, HackTD[2]);
	Hack_Random(playerid);
	Hack_Selector();

	for(new i = 0; i<sizeof(Select_Hack); i++) TextDrawShowForPlayer(playerid, Select_Hack[i]);
	AccountData[playerid][pLoadingBar] = 0.0000;
	AccountData[playerid][pHacking] = 1;
	return 1;
}
Hack_Selector()
{
	new rand,randomultra;
	if(HackingData[HackWave] == 0)
	{
		//Random Selector
		randomultra = RandomEx(0, 76);

		//Random Letter
		HackingData[HackSelect][randomultra] = HackingData[HackLett][0];

		//Textdraw Set
		TextDrawSetString(Select_Hack[randomultra], biglet1ters[HackingData[HackLett][0]]);
		HackingData[HackWave] = 1;

		for(new i = 0; i<77; i++) 
		{
			if(i == randomultra) continue;
			rand = random(sizeof(biglet1ters));
			if(HackingData[HackLett][0] != rand)
			{
				HackingData[HackSelect][i] = rand;
				TextDrawSetString(Select_Hack[i], biglet1ters[HackingData[HackSelect][i]]);
			}
		}
	}
	else if(HackingData[HackWave] == 1)
	{
		//Random Selector
		randomultra = RandomEx(0, 76);

		//Random Letter
		HackingData[HackSelect][randomultra] = HackingData[HackLett][1];

		//Textdraw Set
		TextDrawSetString(Select_Hack[randomultra], biglet1ters[HackingData[HackLett][1]]);
		HackingData[HackWave] = 2;

		for(new i = 0; i<77; i++) 
		{
			if(i == randomultra) continue;
			rand = random(sizeof(biglet1ters));
			if(HackingData[HackLett][1] != rand)
			{
				HackingData[HackSelect][i] = rand;
				TextDrawSetString(Select_Hack[i], biglet1ters[HackingData[HackSelect][i]]);
			}
		}
	}
	else if(HackingData[HackWave] == 2)
	{
		//Random Selector
		randomultra = RandomEx(0, 76);

		//Random Letter
		HackingData[HackSelect][randomultra] = HackingData[HackLett][2];

		//Textdraw Set
		TextDrawSetString(Select_Hack[randomultra], biglet1ters[HackingData[HackLett][2]]);
		HackingData[HackWave] = 3;

		for(new i = 0; i<77; i++) 
		{
			if(i == randomultra) continue;
			rand = random(sizeof(biglet1ters));
			if(HackingData[HackLett][2] != rand)
			{
				HackingData[HackSelect][i] = rand;
				TextDrawSetString(Select_Hack[i], biglet1ters[HackingData[HackSelect][i]]);
			}
		}
	}
	else if(HackingData[HackWave] == 3)
	{
		//Random Selector
		randomultra = RandomEx(0, 76);

		//Random Letter
		HackingData[HackSelect][randomultra] = HackingData[HackLett][3];

		//Textdraw Set
		TextDrawSetString(Select_Hack[randomultra], biglet1ters[HackingData[HackLett][3]]);
		HackingData[HackWave] = 4;
		for(new i = 0; i<77; i++) 
		{
			if(i == randomultra) continue;
			rand = random(sizeof(biglet1ters));
			if(HackingData[HackLett][3] != rand)
			{
				HackingData[HackSelect][i] = rand;
				TextDrawSetString(Select_Hack[i], biglet1ters[HackingData[HackSelect][i]]);
			}
		}
	}
	return 1;
}
stock Hack_Random(playerid)
{
	new rand;
	rand = random(sizeof(biglet1ters));
	HackingData[HackLett][0] = rand;
	TextDrawSetString(Random_Hack[0], biglet1ters[HackingData[HackLett][0]]);
	TextDrawBoxColor(Random_Hack[0], -16776961);
	TextDrawShowForPlayer(playerid, Random_Hack[0]);

	rand = random(sizeof(biglet1ters));
	HackingData[HackLett][1] = rand;
	TextDrawSetString(Random_Hack[1], biglet1ters[HackingData[HackLett][1]]);
	TextDrawBoxColor(Random_Hack[1], -16776961);
	TextDrawShowForPlayer(playerid, Random_Hack[1]);

	rand = random(sizeof(biglet1ters));
	HackingData[HackLett][2] = rand;
	TextDrawSetString(Random_Hack[2], biglet1ters[HackingData[HackLett][2]]);
	TextDrawBoxColor(Random_Hack[2], -16776961);
	TextDrawShowForPlayer(playerid, Random_Hack[2]);

	rand = random(sizeof(biglet1ters));
	HackingData[HackLett][3] = rand;
	TextDrawSetString(Random_Hack[3], biglet1ters[HackingData[HackLett][3]]);
	TextDrawBoxColor(Random_Hack[3], -16776961);
	TextDrawShowForPlayer(playerid, Random_Hack[3]);
	return 1;
}