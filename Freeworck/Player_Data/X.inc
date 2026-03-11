#define MAX_TWEETS  (100)


enum e_tweet_data {
    tweetExists,
    tweetType,
    tweetPhone,
    tweetText[128 char],
    tweetTime,
    tweetDate
};
new TweetData[MAX_TWEETS][e_tweet_data];
new tweetpage[MAX_PLAYERS];

stock GetDuration(time)
{
	new
	    str[32];

	if (time < 0 || time == gettime()) {
	    format(str, sizeof(str), "Never");
	    return str;
	}
	else if (time < 60)
		format(str, sizeof(str), "%d detik", time);

	else if (time >= 0 && time < 60)
		format(str, sizeof(str), "%d detik", time);

	else if (time >= 60 && time < 3600)
		format(str, sizeof(str), (time >= 120) ? ("%d menit") : ("%d menit"), time / 60);

	else if (time >= 3600 && time < 86400)
		format(str, sizeof(str), (time >= 7200) ? ("%d jam") : ("%d jam"), time / 3600);

	else if (time >= 86400 && time < 2592000)
 		format(str, sizeof(str), (time >= 172800) ? ("%d hari") : ("%d hari"), time / 86400);

	else if (time >= 2592000 && time < 31536000)
 		format(str, sizeof(str), (time >= 5184000) ? ("%d bulan") : ("%d bulan"), time / 2592000);

	else if (time >= 31536000)
		format(str, sizeof(str), (time >= 63072000) ? ("%d tahun") : ("%d tahun"), time / 31536000);

	strcat(str, " yang lalu");

	return str;
}

GetTwitterFreeID()
{
    for (new i = 0; i != MAX_TWEETS; i ++)
    {
        if(!TweetData[i][tweetExists])
        {
            return i;
        }
    }
    return -1;
}

Tweet_Add(playerid, const text[], type = 1)
{
    if(GetTwitterFreeID() != -1)
    {
        for (new i = 0; i != MAX_TWEETS; i ++)
        {
            if(!TweetData[i][tweetExists])
            {
                TweetData[i][tweetExists] = true;
                TweetData[i][tweetType] = type;
                TweetData[i][tweetDate] = gettime();

                strpack(TweetData[i][tweetText], text, 128 char);
                return i;
            }
        }
    }
    else
    {
        for (new i = 0; i != MAX_TWEETS; i ++)
        {
            if(i > 1)
            {
                if(TweetData[i][tweetExists])
                {
                    TweetData[i][tweetExists] = false;
                    TweetData[i - 1][tweetExists] = true;
                    TweetData[i - 1][tweetDate] = TweetData[i][tweetDate];
                    TweetData[i - 1][tweetPhone] = TweetData[i][tweetPhone];

                    strpack(TweetData[i - 1][tweetText], TweetData[i][tweetText], 128 char);
                }
            }
            if(i == MAX_TWEETS - 1)
            {
                for (new ii = 0; ii != MAX_TWEETS; ii ++)
                {
                    if(!TweetData[ii][tweetExists])
                    {
                        TweetData[ii][tweetExists] = true;
                        TweetData[ii][tweetType] = type;
                        TweetData[ii][tweetDate] = gettime();

                        strpack(TweetData[ii][tweetText], text, 128 char);
                        return ii;
                    }
                }
            }
        }
    }
    return 0;
}

SetTweetPage(playerid)
{
    new total = 0;
    for (new i = 0; i != MAX_TWEETS; i ++) if(TweetData[i][tweetExists]) {
        total ++;
    }

    if(total <= 10)
    {
        tweetpage[playerid] = 1;
    }
    else
    {
        if(total >= 90)
        {
            tweetpage[playerid] = 10;
        }
        else if(total >= 80)
        {
            tweetpage[playerid] = 9;
        }
        else if(total >= 70)
        {
            tweetpage[playerid] = 8;
        }
        else if(total >= 60)
        {
            tweetpage[playerid] = 7;
        }
        else if(total >= 50)
        {
            tweetpage[playerid] = 6;
        }
        else if(total >= 40)
        {
            tweetpage[playerid] = 5;
        }
        else if(total >= 30)
        {
            tweetpage[playerid] = 4;
        }
        else if(total >= 20)
        {
            tweetpage[playerid] = 3;
        }
        else if(total >= 10)
        {
            tweetpage[playerid] = 2;
        }
    }
    return 1;
}
stock DisplayTweetMenu(playerid)
{
    new
        dialog[12811],
        text[12811];
    
    new count = 0;

    SetTweetPage(playerid);

	for (new i = 0; i != MAX_TWEETS; i ++) if(TweetData[i][tweetExists]) {
        
		strunpack(text, TweetData[i][tweetText]);

        if(i < (tweetpage[playerid] * 10) && i > ((tweetpage[playerid] * 10) - 11))
        {
            count ++;
            if(i % 2 == 0)
            {
                format(dialog, sizeof(dialog), ""YELLOW_E"%s\t%s\t"WHITE"%s\n%s", ConvertTimestamp(Timestamp:TweetData[i][tweetDate]), pData[i][pTwittername], text, dialog);
            }
            else
            {
                format(dialog, sizeof(dialog), ""YELLOW_E"%s\t%s\t"WHITE"%s\n%s", ConvertTimestamp(Timestamp:TweetData[i][tweetDate]), pData[i][pTwittername], text, dialog);
            }
        }
	}

    if(count > 0) format(dialog, sizeof(dialog), "%s\n\n"LIGHTGREEN"> Next Page\n"RED_E"< Previous Page", dialog);
    else format(dialog, sizeof(dialog), ""LIGHTGREEN"> Next Page\n"RED_E"< Previous Page"WHITE"");
    Dialog_Show(playerid, DIALOG_VIEW_TWEETS, DIALOG_STYLE_TABLIST,"Nexus"WHITE" - X List Logs", dialog,"Pilih","Keluar");
    return 1;
}

Dialog:DIALOG_VIEW_TWEETS(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;
    if(strcmp(inputtext, "> Next Page", true) == 0)
	{
        tweetpage[playerid] ++;

        new
        dialog[12811],
        text[12811];
    
        new count = 0;

        for (new i = 0; i != MAX_TWEETS; i ++) if(TweetData[i][tweetExists]) {
            strunpack(text, TweetData[i][tweetText]);

            if(i < (tweetpage[playerid] * 10) && i > ((tweetpage[playerid] * 10) - 11))
            {
                count ++;
                /*if(strlen(text) > 200)
                    format(dialog, sizeof(dialog), "%s\n%s\t%.32s ...\n%s", TweetData[i][tweetName], ReturnTimelapse(gettime:TweetData[i][tweetDate]), text, dialog);
                else*/
                if(i % 2 == 0)
                {
                    format(dialog, sizeof(dialog), ""YELLOW_E"%s\t%s\t"WHITE"%s\n%s", ConvertTimestamp(Timestamp:TweetData[i][tweetDate]), pData[i][pTwittername], text, dialog);
                }
                else
                {
                    format(dialog, sizeof(dialog), ""YELLOW_E"%s\t%s\t"WHITE"%s\n%s", ConvertTimestamp(Timestamp:TweetData[i][tweetDate]), pData[i][pTwittername], text, dialog);
                }
            }
        }

        format(dialog, sizeof(dialog), "%s\n\n"LIGHTGREEN"> Next Page\n"RED_E"< Previous Page", dialog);
        Dialog_Show(playerid, DIALOG_VIEW_TWEETS, DIALOG_STYLE_TABLIST,""LIGHTBLUE"CityStars"WHITE" - X List Logst", dialog,"Pilih","Keluar");
    }
    if(strcmp(inputtext, "< Previous Page", true) == 0)
	{
        if(tweetpage[playerid] == 0) return 1;
        tweetpage[playerid] --;

        new
        dialog[12811],
        text[12811];
    
        new count = 0;


        for (new i = 0; i != MAX_TWEETS; i ++) if(TweetData[i][tweetExists]) {
            strunpack(text, TweetData[i][tweetText]);

            if(i < (tweetpage[playerid] * 10) && i > ((tweetpage[playerid] * 10) - 11))
            {
                count ++;
                if(i % 2 == 0)
                {
                    format(dialog, sizeof(dialog), ""YELLOW_E"%s\t%s\t"WHITE"%s\n%s", ConvertTimestamp(Timestamp:TweetData[i][tweetDate]), pData[i][pTwittername], text, dialog);
                }
                else
                {
                    format(dialog, sizeof(dialog), ""YELLOW_E"%s\t%s\t"WHITE"%s\n%s", ConvertTimestamp(Timestamp:TweetData[i][tweetDate]), pData[i][pTwittername], text, dialog);
                }
            }
        }

        format(dialog, sizeof(dialog), "%s\n\n> Next Page\n< Previous Page", dialog);
        Dialog_Show(playerid, DIALOG_VIEW_TWEETS, DIALOG_STYLE_TABLIST,""LIGHTBLUE"CityStars"WHITE" - X List Logs", dialog,"Pilih","Keluar");
    }
    return 1;
}