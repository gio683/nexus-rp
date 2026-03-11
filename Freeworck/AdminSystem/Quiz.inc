CMD:quiz(playerid, params[])
{
    new choice[10], subparam[128];
    if(sscanf(params, "s[10]S()[128]", choice, subparam)) 
        return Usage(playerid, "/quiz [create/answer/end]");

    if(!strcmp(choice, "create"))
    {
        if (pData[playerid][pAdmin] < 1)
            return PermissionError(playerid);

        new quest[128], answer[128];
        if(GetGVarInt("QuizReady", GLOBAL_VARTYPE_INT))
            return Error(playerid, "You can't create more than 1 quiz.");

        if(sscanf(subparam, "p<:>s[128]s[128]", quest,answer))
            return Usage(playerid, "/quiz create [questions] : [answer]");
                 
        SetGVarInt("QuizReady", 1, GLOBAL_VARTYPE_INT);
        SetGVarString("QuizQuest", quest, GLOBAL_VARTYPE_STRING);
        SetGVarString("QuizAnswer", answer, GLOBAL_VARTYPE_STRING);

        SendClientMessageToAllEx(COLOR_YELLOW, "QUIZ: "WHITE_E"%s", quest);
        SendClientMessageToAll(COLOR_YELLOW, "QUIZ: "WHITE_E"Use '"YELLOW_E"/quiz answer"WHITE_E"' to answer the quiz.");
        SendAdminMessage(TOMATO, "Quiz added by %s", pData[playerid][pAdminname]);
    }
    else if(!strcmp(choice, "answer"))
    {
        new answer[128],answered[128];

        GetGVarString("QuizAnswer", answer, sizeof(answer), GLOBAL_VARTYPE_STRING);

        if(sscanf(subparam,"s[128]", answered))
        return Usage(playerid, "/quiz answer [answer]");

        if(!GetGVarInt("QuizReady", GLOBAL_VARTYPE_INT))
        return Error(playerid, "There is no available quiz.");

        if(!strcmp(answered, answer, true))
        {
            SendClientMessageToAllEx(COLOR_YELLOW, "QUIZ: "YELLOW_E"%s "WHITE_E"won the quiz.",ReturnName2(playerid));
            SendClientMessageToAllEx(COLOR_YELLOW, "QUIZ: "WHITE_E"The correct answer was '"YELLOW_E"%s"WHITE_E"'",answer);

            SetGVarInt("QuizReady", 0, GLOBAL_VARTYPE_INT);
            SetGVarString("QuizQuest", "(null)", GLOBAL_VARTYPE_STRING);
            SetGVarString("QuizAnswer", "(null)", GLOBAL_VARTYPE_STRING);
        }
        else
            Error(playerid, "Wrong answer.");
    }
    else if(!strcmp(choice, "end"))
    {
        new quest[128],answer[128];

        GetGVarString("QuizQuest", quest, sizeof(quest), GLOBAL_VARTYPE_STRING);
        GetGVarString("QuizAnswer", answer, sizeof(answer), GLOBAL_VARTYPE_STRING);

        if (pData[playerid][pAdmin] < 1)
            return PermissionError(playerid);
            
        if(!GetGVarInt("QuizReady", GLOBAL_VARTYPE_INT))
        return Error(playerid, "There is no available quiz.");

        SendClientMessageToAllEx(COLOR_YELLOW, "QUIZINFO"WHITE_E": Admin "YELLOW_E"%s"WHITE_E" ended the quiz. The correct answer was '"YELLOW_E"%s"WHITE_E"", ReturnName2(playerid), answer);
        SetGVarInt("QuizReady", 0, GLOBAL_VARTYPE_INT);
        SetGVarString("QuizQuest", "(null)", GLOBAL_VARTYPE_STRING);
        SetGVarString("QuizAnswer", "(null)", GLOBAL_VARTYPE_STRING);
    }
    else return SendClientMessage(playerid, 0xAFAFAFAA, "USAGE: /quiz [create/answer/end]");
    return 1;
}