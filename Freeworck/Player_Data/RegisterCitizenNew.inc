#include <YSI\y_hooks>

#define MAX_CITIZENNEW	5

// ======================================== [Array list] =================================================
stock const g_arrCitizenQuesnt[][] = {
    "Have you read our server rules?.",
    "Do you know about break rules?",
    "Why are you interested in Nexus?",
    "You like the type server?",
    "how long have you been playing roleplay?",
    "do you believe our server, optimal?",
    "Why does our server just spawn in a motel?",
    "Will new residents get attractive prizes?",
    "Do you have experience in roleplaying?",
    "If you are confused, ask?"
};


enum CitiezenAnswer {
    QID,
    Answer[356],
    True
};

stock const g_arrCitiezenAnswer[][CitiezenAnswer] = {
    {0, "A, this is very easy to understand", false},
    {0, "B, I Dont Care", false},
    {0, "C, Every one of you who is in the Nexus community should maintain his/her spirit and dignity in public and at large, not bad-mouthing servers, individual staff who are out of context or personal, causing commotion in public in the hope of being seen and heard to bring support to the cause. the behavior in question", true},

    {1, "A, provoke emotions in other players, and make them enter the discord.", false},
    {1, "B, Everything related to your character in the game.", true},
    {1, "C, Everything related to the real world or you playing the game.", true},

    {2, "A, I want to try a server that is said to be different.", true},
    {2, "B, want to gain more experience in roleplaying.", true},
    {2, "C, want to try this very good server.", true},

    {3, "A, I Dont know.", true},
    {3, "B, Yes.", true},
    {3, "C, I want to try it.", true},

    {4, "A, approximately 1 year.", true},
    {4, "B, approximately 1 week.", true},
    {4, "C, approximately 1 month.", true},

    {5, "A, Yes.", true},
    {5, "B, I dont know.", true},
    {5, "C, want to try first.", true},

    {6, "A, want to make new things possible?", true},
    {6, "B, want a different style.", true},
    {6, "C, make the point of view more pleasing to the eye?.", true},

    {7, "A, Yes.", true},
    {7, "B, I Dont know.", true},
    {7, "C, Who knows.", true},

    {8, "A, GoodSide.", true},
    {8, "B, BadSide.", true},
    {8, "C, I new player.", true},

    {9, "A, active admin.", true},
    {9, "B, to other players?.", true},
    {9, "C, didn't ask, but looked at /help.", true}
};

// ===================================== [Static variable list] =============================================

static 
	question_true[MAX_PLAYERS] = {0, ...},
	question_id[MAX_PLAYERS] = {-1, ...},
	question_alist[MAX_PLAYERS][3] = {0, ...},
	question_answered[MAX_PLAYERS] = {0, ...},
	question_list[MAX_PLAYERS][sizeof(g_arrCitizenQuesnt)] = {-1, ...};


// ========================================== [Function list] ================================================

ShowCitizenQuesnt(playerid)
{
    new 
    	question_index,
    	count = -1,
        question_text[400];

    question_index = random(sizeof(g_arrCitizenQuesnt));

    if(IsQuestionInListed(playerid, question_index)) 
    	return ShowCitizenQuesnt(playerid);

    question_id[playerid] = question_index;
    InsertQuestionList(playerid, question_index);

    strcat(question_text, sprintf("%s\n", g_arrCitizenQuesnt[question_index]));
    for(new answer = 0; answer != sizeof(g_arrCitiezenAnswer); answer++) if(g_arrCitiezenAnswer[answer][QID] == question_index)
    {
    	count++;

        question_alist[playerid][count] = g_arrCitiezenAnswer[answer][True];
        strcat(question_text, sprintf("%s\n", g_arrCitiezenAnswer[answer][Answer]));
    }
    Dialog_Show(playerid, CitizenQuesnt, DIALOG_STYLE_TABLIST_HEADERS, "Citizen New Questions", question_text, "Select", "Close");
    return 1;
}

InsertQuestionList(playerid, qid)
{
	for(new id = 0; id != sizeof(g_arrCitizenQuesnt); id++) if(question_list[playerid][id] == -1)
	{
		question_list[playerid][id] = qid;
		return 1;
	}
	return 0;
}

IsQuestionInListed(playerid, qid)
{
	for(new id = 0; id != sizeof(g_arrCitizenQuesnt); id++) if(question_list[playerid][id] == qid) {
		return 1;
	}
	return 0;
}

// ========================================== [Dialog responds list] =============================================

Dialog:CitizenQuesnt(playerid, response, listitem, inputtext[])
{
    if(response)
    {
		if(question_alist[playerid][listitem]) question_true[playerid]++;

    	if(++question_answered[playerid] >= MAX_CITIZENNEW)
    	{
    		if(question_true[playerid] >= MAX_CITIZENNEW) CallLocalFunction("TestRolePlay", "dd", playerid, 1);
    		else CallLocalFunction("TestRolePlay", "dd", playerid, 0);

    		return 1;
    	}
    }
    return 1;
}

Function:TestRolePlay(playerid) {

    InfoMsg(playerid, "Thanks you Try Questions Server And Give you money $500");
    pilihanspawn(playerid);
    Inventory_Remove(playerid, "Karcis Test", 1);
    GiveMoney(playerid, 500);
    return 1;
}
