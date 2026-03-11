#include <YSI_Coding\y_hooks>

enum E_REPORT_DATA {
	reportOwner,
	reportText[144],
	reportTime,
};
new ReportData[MAX_REPORTS][E_REPORT_DATA],
	Iterator:Report<MAX_REPORTS>,
	ListedReport[MAX_PLAYERS][MAX_REPORTS],
	selectReport[MAX_PLAYERS];

Report_Show(playerid) {

	if(!Iter_Count(Report))
		return ErrorMsg(playerid, "Tidak ada pending report saat ini.");

	new str[2012], count = 0;
	foreach(new i : Report)
	{
		format(str, sizeof(str), "%s[%s] %s: %s\n", str, ReturnName(ReportData[i][reportOwner]), GetDuration(gettime() - ReportData[i][reportTime]), ReportData[i][reportText]);
		ListedReport[playerid][count++] = i;
	}
	Dialog_Show(playerid, DIALOG_REPORTS, DIALOG_STYLE_LIST, ""YELLOW""SERVER_NAME""WHITE" - Listed Report", str, "Select",  "Close");
	return 1;
}

Report_Create(playerid, reason[]) {

	new index = INVALID_ITERATOR_SLOT;
	if((index = Iter_Alloc(Report)) != INVALID_ITERATOR_SLOT) {
		ReportData[index][reportOwner] = playerid;
		ReportData[index][reportTime] = gettime();
		format(ReportData[index][reportText], 64, reason);
	}
	return index;
}

bool:IsPlayerHaveReport(playerid) {

	new bool:have = false;
	foreach(new i : Report) if(ReportData[i][reportOwner] == playerid) {
		have = true;
		break;
	}
	return have;
}

Report_Remove(reportid, bool:remove_safe = false) {

	format(ReportData[reportid][reportText], 64, "");
	ReportData[reportid][reportOwner] = INVALID_PLAYER_ID;
	ReportData[reportid][reportTime] = 0;

	if(!remove_safe)
		Iter_Remove(Report, reportid);
	else {
		new next_js = reportid;
		Iter_Remove(Report, next_js);
	}
	return 1;
}

CMD:clearallreport(playerid, params[], help) {
	if(AccountData[playerid][pAdmin] < 5)
		return PermissionError(playerid);

	if(!Iter_Count(Report))
		return ErrorMsg(playerid, "There is no pending report.");

	foreach(new reportid : Report) {
		format(ReportData[reportid][reportText], 64, "");
		ReportData[reportid][reportOwner] = INVALID_PLAYER_ID;
		ReportData[reportid][reportTime] = 0;

		new next_js = reportid;

		Iter_Remove(Report, next_js);
	}
	SendAdminMessage(X11_LIGHTBLUE,"[AdmCmd] "RED"%s"LIGHTBLUE" has cleared all pending reports.", ReturnAdminName(playerid));
	return 1;
}

CountAdminDuty() {
	new count = 0;
	foreach(new playerid : Player) if(AccountData[playerid][pAdmin] && AccountData[playerid][pAdminDuty]) {
		count++;
	}
	return count;
}

CMD:report(playerid, params[], help) {

	if(reportDelay[playerid])
		return ErrorMsg(playerid, sprintf("Tunggu %d detik untuk membuat report.", reportDelay[playerid]));

	if(IsPlayerHaveReport(playerid))
		return ErrorMsg(playerid, "Kamu masih memiliki pending report.");

	new reason[144];
	if(sscanf(params, "s[144]", reason))
		return SyntaxMsg(playerid, "/report [report reason]"), InfoMsg(playerid, "Gunakan /report untuk tujuan yang valid.");

	if(strlen(reason) > 144)
		return ErrorMsg(playerid, "Tidak bisa lebih dari 144 karakter.");

	new index = Report_Create(playerid, reason);

	if(index == INVALID_ITERATOR_SLOT)
		return ErrorMsg(playerid, "Server ini tidak bisa menampung lebih banyak report.");

	//// LogAssist_DCChannel(Str_Format("[%s]\nREPORT: %s (%s): %s", ReturnDate(), ReturnName(playerid), ReturnAdminName(playerid), params));
	if(strlen(reason) > 64) {
		if(CountAdminDuty() > 1) {
			SendAdminDutyMessage(X11_LIMEGREEN, "[Report]: "YELLOW"%s(%d): "WHITE"%.64s", ReturnName(playerid), playerid, reason);
			SendAdminDutyMessage(-1, "...%s", reason[64]);
		}
		else {
			SendAdminMessage(X11_LIMEGREEN, "[Report]: "YELLOW"%s(%d): "WHITE"%.64s", ReturnName(playerid), playerid, reason);
			SendAdminMessage(-1, "...%s", reason[64]);
		}
	}
	else {
		if(CountAdminDuty() > 1) {
			SendAdminDutyMessage(X11_LIMEGREEN, "[Report]: "YELLOW"%s(%d): "WHITE"%s.", ReturnName(playerid), playerid, reason);
		}
		else {
			SendAdminMessage(X11_LIMEGREEN, "[Report]: "YELLOW"%s(%d): "WHITE"%s.", ReturnName(playerid), playerid, reason);
		}
	}
	SendCustomMessage(playerid, "REPORT", "Laporanmu berhasil dikirim ke administrator yang sedang online.");
	reportDelay[playerid] = 300;
	return 1;

}

Dialog:DIALOG_REPORTS(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 0;

	new index = ListedReport[playerid][listitem];

	if(!Iter_Contains(Report, index))
		return ErrorMsg(playerid, "Report yang dipilih tidak lagi valid.");

	selectReport[playerid] = index;
	Dialog_Show(playerid, DIALOG_REPORTS_ACTION, DIALOG_STYLE_LIST, sprintf(""YELLOW""SERVER_NAME""WHITE" - Report (%s)", ReturnName(ReportData[index][reportOwner])), "Accept Report\nDenied Report\nIgnore Report", "Select", "Close");
    return 1;
}

Dialog:DIALOG_REPORTS_ACTION(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 0;

	new index = selectReport[playerid];

	if(!Iter_Contains(Report, index))
		return ErrorMsg(playerid, "Report yang dipilih tidak lagi valid.");

	if(listitem == 0) {
		SendAdminMessage(X11_LIGHTBLUE, "[AdmCmd] "RED"%s"LIGHTBLUE" telah {00FF00}menerima "LIGHTBLUE"report dari "RED"%s(%d)", ReturnAdminName(playerid), ReturnAdminName(ReportData[index][reportOwner]), ReportData[index][reportOwner]);
		SendCustomMessage(ReportData[index][reportOwner], "REPORT", "Laporanmu telah {00FF00}diterima {FFFFFF}oleh %s.", ReturnAdminName(playerid));
        // LogAssist_DCChannel(Str_Format("[%s]\nREPORT: %s has responded to %s's report issue.", ReturnDate(), ReturnAdminName(playerid), ReturnAdminName(ReportData[index][reportOwner])));
		AccountData[playerid][pReportPoint]++;
	}
	if(listitem == 1) {
		SendAdminMessage(X11_LIGHTBLUE, "[AdmCmd] "RED"%s"LIGHTBLUE" telah {FF0000}menolak "LIGHTBLUE"report dari "RED"%s(%d)", ReturnAdminName(playerid), ReturnAdminName(ReportData[index][reportOwner]), ReportData[index][reportOwner]);
		SendCustomMessage(ReportData[index][reportOwner], "REPORT", "Laporanmu telah {00FF00}ditolak {FFFFFF}oleh %s.", ReturnAdminName(playerid));
        // LogAssist_DCChannel(Str_Format("[%s]\nREPORT: %s has rejected to %s's report issue.", ReturnDate(), ReturnAdminName(playerid), ReturnAdminName(ReportData[index][reportOwner])));
	}
	if(listitem == 2) {
		SendAdminMessage(X11_LIGHTBLUE, "[AdmCmd] "RED"%s"LIGHTBLUE" telah {FF0000}mengabaikan "LIGHTBLUE"report dari "RED"%s(%d)", ReturnAdminName(playerid), ReturnAdminName(ReportData[index][reportOwner]), ReportData[index][reportOwner]);
        // LogAssist_DCChannel(Str_Format("[%s]\nREPORT: %s has ignored to %s's report issue.", ReturnDate(), ReturnAdminName(playerid), ReturnAdminName(ReportData[index][reportOwner])));
	}

	Report_Remove(index, false);
    return 1;
}

CMD:reports(playerid, params[], help) {
	if(AccountData[playerid][pAdmin] < 1)
		return PermissionError(playerid);

	Report_Show(playerid);
	return 1;
}

hook OnPlayerDisconnectEx(playerid) {

	if(IsPlayerHaveReport(playerid)) {

		foreach(new reportid : Report) if(ReportData[reportid][reportOwner] == playerid)  {

			format(ReportData[reportid][reportText], 64, "");
			ReportData[reportid][reportOwner] = INVALID_PLAYER_ID;
			ReportData[reportid][reportTime] = 0;
			new next_js = reportid;
			Iter_Remove(Report, next_js);
		}
	}
}

task OnReminderReports[(1000 * 60) * 10]() {

	if (Iter_Count(Report)) {
		SendAdminMessage(X11_LIGHTBLUE, "[AdmWarn] There's an "RED"%d active reports"LIGHTBLUE" please check it on /reports.", Iter_Count(Report));
	}
}