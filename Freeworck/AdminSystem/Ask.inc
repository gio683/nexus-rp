#include <YSI_Coding\y_hooks>

CountAsk() {
    new e_count = 0;
    foreach(new i : Player) if(AccountData[i][pAsking]) {
        e_count++;
    }
    return e_count;
}


ShowPendingAsk(playerid) {
    new
        string[512],
        count = 0;

    strcat(string, "Ask from (ID)\tQuestion\n");
    foreach(new i : Player) if(AccountData[i][pAsking]) {
        strcat(string, sprintf("%s (%d)\t%s\n", ReturnName(i), i, AccountData[i][pAsk]));
        ListedItems[playerid][count++] = i;
    }
    Dialog_Show(playerid, DIALOG_ASKS, DIALOG_STYLE_TABLIST_HEADERS, sprintf(""YELLOW""SERVER_NAME""WHITE" - %d pending ask", CountAsk()), string, "Select", "Close");
    return 1;

}

CMD:clearask(playerid, params[], help) {
    if(AccountData[playerid][pAdmin] < 5)
        return PermissionError(playerid);

    if(!CountAsk())
        return ErrorMsg(playerid, "Tidak ada pending ask.");

    foreach(new i : Player) if(AccountData[i][pAsking]) {
        AccountData[i][pAsking] = false;
    }

    SendAdminMessage(X11_TOMATO, "AdmCMD: %s has cleared all pending asks.", ReturnAdminName(playerid));
    return 1;
}
CMD:ask(playerid, params[], help)
{

	if(askDelay[playerid])
		return ErrorMsg(playerid, sprintf("Tunggu %d detik untuk kembali bertanya.", askDelay[playerid]));

	if(AccountData[playerid][pJailTime])
		return ErrorMsg(playerid, "Tidak bisa menggunakan command ini sekarang.");

	if(AccountData[playerid][pAsking])
		return ErrorMsg(playerid, "Kamu sudah memiliki pertanyaan pending.");

	if(isnull(params))
		return SyntaxMsg(playerid, "/ask [question]");

	if(strlen(params) >= 128)
		return ErrorMsg(playerid, "Panjang teks tidak bisa lebih dari 128 huruf!");

	format(AccountData[playerid][pAsk], 128, params);
	AccountData[playerid][pAsking] = true;
	InfoMsg(playerid, "Successfully sent question to Administrator!");
	askDelay[playerid] = 180;

    //LogAssist_DCChannel(Str_Format("[%s]\nASK: %s (%s) has sended question: %s.", ReturnDate(), ReturnName(playerid), ReturnAdminName(playerid), params));
	if(strlen(params) > 64) {
        if(CountAdminDuty() > 1) {
            SendAdminDutyMessage(COLOR_YELLOW, "ASK from {00FFFF}%s [%d]: {FFFFFF}%.64s", ReturnName(playerid), playerid, params);
            SendAdminDutyMessage(-1, "...%s", params[64]);
        }
        else {
            SendAdminMessage(COLOR_YELLOW, "ASK from {00FFFF}%s [%d]: {FFFFFF}%.64s", ReturnName(playerid), playerid, params);
            SendAdminMessage(-1, "...%s", params[64]);
        }
	}
	else {
		if(CountAdminDuty()) {
            SendAdminDutyMessage(COLOR_YELLOW, "ASK from {00FFFF}%s [%d]: {FFFFFF}%s", ReturnName(playerid), playerid, params);
        }
        else {
            SendAdminMessage(COLOR_YELLOW, "ASK from {00FFFF}%s [%d]: {FFFFFF}%s", ReturnName(playerid), playerid, params);
        }
	}
	return 1;
}

CMD:ans(playerid, params[], help)
{
	new
	    userid,
	    text[128];

    if (AccountData[playerid][pAdmin] < 1)
	    return ErrorMsg(playerid, "You don't have permission to use this command.");

	if (sscanf(params, "us[128]", userid, text))
		return SyntaxMsg(playerid, "/ans [playerid/PartOfName] [answer]");

	if (!IsPlayerConnected(userid))
	    return ErrorMsg(playerid, "You have specified an invalid player.");

	if(!AccountData[userid][pAsking])
	    return ErrorMsg(playerid, "That player is not asking.");

	SendClientMessageEx(userid, COLOR_ARWIN, "[Answer] {FFFFFF}%s", text);
	SendAdminMessage(COLOR_LIGHTRED, "%s Answer To %s: %s", AccountData[playerid][pAdminname], ReturnName(userid), text);
	//LogAssist_DCChannel(Str_Format("[%s]\n[ASK] %s has answered %s's question: %s.", ReturnDate(), ReturnAdminName(playerid), ReturnName(userid), text));
	AccountData[userid][pAsking] = false;
	AccountData[playerid][pAskPoint]++;
	return 1;
}

CMD:asks(playerid, params[], help) {
    if(AccountData[playerid][pAdmin] < 1)
        return PermissionError(playerid);

    if(!CountAsk()) {
        return ErrorMsg(playerid, "Tidak ada pertanyaan yang aktif.");
    }

    ShowPendingAsk(playerid);
    return 1;
}

Dialog:DIALOG_ASKS(playerid, response, listitem, inputtext[])
{
    if(response) {
        new targetid = ListedItems[playerid][listitem];

        if(!IsPlayerConnected(targetid))
            return ErrorMsg(playerid, "Player tidak lagi berada di server."), ShowPendingAsk(playerid);

        if(!AccountData[targetid][pAsking])
            return ErrorMsg(playerid, "Player tersebut tidak lagi bertanya."), ShowPendingAsk(playerid);

        SetPVarInt(playerid, "TargetID", targetid);

        new
            string[256];

        strcat(string, sprintf("Ask from: %s\n", ReturnName(targetid)));
        strcat(string, sprintf("Question: %s\n", AccountData[targetid][pAsk]));
        Dialog_Show(playerid, DIALOG_ASKS_ANSWER, DIALOG_STYLE_INPUT, sprintf(""YELLOW""SERVER_NAME""WHITE" - Answer question of %s", ReturnName(targetid)), string, "Send", "Close");
    }
    return 1;
}
Dialog:DIALOG_ASKS_ANSWER(playerid, response, listitem, inputtext[]) {
    if(response) {
        new targetid = GetPVarInt(playerid, "TargetID");

        if(!IsPlayerConnected(targetid))
            return ErrorMsg(playerid, "Player tidak lagi berada di server."), ShowPendingAsk(playerid);

        if(!AccountData[targetid][pAsking])
            return ErrorMsg(playerid, "Player tersebut tidak lagi bertanya."), ShowPendingAsk(playerid);

        SendClientMessageEx(targetid, COLOR_ARWIN, "[Answer]: {FFFFFF}%s", inputtext);
        SendAdminMessage(X11_LIGHTBLUE, "[AdmCmd] "RED"%s"LIGHTBLUE" Answer To "RED"%s:"LIGHTBLUE" %s", AccountData[playerid][pAdminname], ReturnName(targetid), inputtext);
    	//LogAssist_DCChannel(Str_Format("[%s]\nASK: %s has answered %s's question: %s.", ReturnDate(), ReturnAdminName(playerid), ReturnName(targetid), inputtext));
        AccountData[targetid][pAsking] = false;
        AccountData[playerid][pAskPoint]++;
    }
    return 1;
}
task OnReminderAsks[(1000 * 60) * 10]() {

	if (CountAsk() > 0) {
		SendAdminMessage(X11_LIGHTBLUE, "[AdmWarn] There's an "RED"%d active asks"LIGHT_BLUE" please check it on /asks.", CountAsk());
	}
}
