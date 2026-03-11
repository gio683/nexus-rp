#include <a_samp>
#pragma warning disable 202, 217, 219, 203, 213
#include <strlib>                   
#undef MAX_PLAYERS
#define MAX_PLAYERS	100
#include <crashdetect.inc>
#include <gvar.inc>
#include <a_mysql.inc>    	
#include <a_zones.inc>
#include <progress2.inc>
#include <Pawn.CMD.inc>
#include <mSelection.inc> 
#include <TimestampToDate.inc>	
#include <chrono>	
#define ENABLE_3D_TRYG_YSI_SUPPORT
#include <3DTryg.inc>
#include <streamer.inc>
#include <EVF2.inc>
#include <YSI\y_timers>
#include <YSI\y_timers>
#include <sscanf2.inc>
#include <yom_buttons.inc>
#include <geoiplite.inc>
#include <garageblock.inc>
#include <timerfix.inc>
#include <dini.inc>
#define DCMD_PREFIX '!'	
#include <discord-connector>
#include <discord-cmd>
#include <tp.inc>
#include <sqlitei>
#include <eSelection>
#include <selection> // New Selection Dialog			
#include <textdraw-streamer>
#include <OnlineMusic>
#include <cb>  
#include <fixes2>		
#include <ui-loadingbar>

#include <YSI_Server\y_colours\y_colours_x11def>
#define YSI_NO_REDEFINE
#define YSI_NO_OPTIMISATION

//-----[ Modular ]-----
#include "Freeworck/System/Define.inc"

new stresstimer[MAX_PLAYERS];

#define DPRP::%0(%1) forward %0(%1); public %0(%1)

#include <sampvoice>
#define 	MAX_FREQUENSI	99999
new JamCall[MAX_PLAYERS];
new DetikCall[MAX_PLAYERS];
new MenitCall[MAX_PLAYERS];
new ToggleCall[MAX_PLAYERS];
new CallTimer[MAX_PLAYERS];
new SV_LSTREAM:localStream[MAX_PLAYERS] = SV_NULL;
new SV_GSTREAM:radioStream[MAX_FREQUENSI] = SV_NULL;
new SV_GSTREAM:OnPhone[MAX_PLAYERS];
new cskin[MAX_PLAYERS];

#define MAX_VEHICLESTATIC			200
new Iterator:DynamicVehicles<(MAX_VEHICLESTATIC+1)>;  // +1 since vehicles starts with ID 1
new DynamicVehicleType[(MAX_VEHICLESTATIC+1)];

new Seatbelt[MAX_PLAYERS char], Helmet[MAX_PLAYERS], g_ServerLocked, CuciBaru;
new Healing1, Healing2, Healing3, MilkSusu1, MilkSusu2, MilkSusu3, MilkSusu4, MilkSusu5, MilkSusu6, ActorMinyak, ActorLumber, ActorFarmer,
MilkSusu7, MilkSusu8, ActorMilk, DektopRecyle, Jahit1, Jahit2, Jahit3, Jahit4, ActorPln, ActorMiner, ActorTailor, ActorBus;

//call
new Mobile[MAX_PLAYERS];

//x
new tweet[60];
new Text3D:TagKeluar[MAX_PLAYERS];
//====== QUI
new quiz,
	answers[256],
	answermade,
	qprs;

//report
new ListedItems[MAX_PLAYERS][100];
new reportDelay[MAX_PLAYERS];
new askDelay[MAX_PLAYERS];
new PlayerText3D:NameTag[MAX_PLAYERS][MAX_PLAYERS], MemberListIndex[MAX_PLAYERS];
//setunit
#define IsCallsignActive(%0)			gVehicleCallsign[%0]
#define ReturnCallsignLabelID(%0)		gVehicleCallsignLabel[%0]
new
	gVehicleCallsignText[MAX_VEHICLES][64],
	bool:gVehicleCallsign[MAX_VEHICLES] = {false, ...},
	Text3D:gVehicleCallsignLabel[MAX_VEHICLES] = {Text3D:INVALID_STREAMER_ID, ...};

enum radioEnums {
    Link[128],
    Name[64]
};

new RadioStation[][radioEnums] = {
    {"http://s7.alhastream.com/radio/8350/radio?1608463211", "SANews Radio"},
    {"http://d.zaix.ru./kRWx.png", "Los Dol"},
    {"http://d.zaix.ru/mqbQ.jpg", "Tokyo Drift"},
    {"https://mboxdrive.com/story.mp3", "Story Of My Life"},
    {"http://d.zaix.ru/mn7T.jpg", "Dj Cinta Diatas Kertas"},
    {"http://d.zaix.ru/momM.png", "Alone"},
    {"http://d.zaix.ru/mmX6.jpg", "NEFFEX Best Of Me"},
    {"http://d.zaix.ru/mmWY.jpg", "NEFFEX Crown"},
    {"http://d.zaix.ru/mfDN.txt", "Dear God"},
    {"http://d.zaix.ru/kwdu.jpg", "Bird"},
    {"http://d.zaix.ru/md8e.jpg", "Play Date"},
    {"http://d.zaix.ru/moLq.jpg", "Unravel / Opening tokyo ghoul"},
    {"http://d.zaix.ru/kqst.mp3", "Kimi no toriko"},
    {"http://d.zaix.ru/moL7.jpg", "No game no life full opening"},
    {"http://d.zaix.ru/moLY.jpg", "Kimi no nawa / your name"},
    {"http://d.zaix.ru/moM2.jpg", "Shigatsu / Hikaru nara"},
    {"http://d.zaix.ru/kPJg.jpg", "Dj rasa ini yang tertinggal"},
    {"http://d.zaix.ru/joyp.mp3", "Dj inspirasiku"},
    {"http://d.zaix.ru/kIfV.ttf", "Aku Suka Body Goyang Mama Muda"},
    {"http://d.zaix.ru/kNR7.jpg", "DJ Hareudang"},
    {"http://d.zaix.ru/kIgd.ttf", "Play Date Angklung"},
    {"http://d.zaix.ru/kRnW.jpg", "Dj dalan liyane slow remix"},
    {"http://d.zaix.ru/kqrf.jpg", "Dj never be alone"},
    {"http://d.zaix.ru/krvu.jpg", "Dj tatu remix full bass"},
    {"http://d.zaix.ru/kQtY.png", "Dj all of me angklung slow remix"},
    {"http://d.zaix.ru/kQdu.jpg", "Pamer Bojo"},
    {"http://d.zaix.ru/kNL4.jpg", "Milos"},
    {"http://d.zaix.ru/kNEs.jpg", "Cinnamon Cover"},
    {"http://d.zaix.ru/kQqx.png", "Dj bad liar angklung slow remix"},
    {"http://d.zaix.ru/kHqr.ttf", "Te molla (Original)"},
    {"http://d.zaix.ru/kNRq.jpg", "Lathi"},
    {"http://d.zaix.ru/kRob.jpg", "Dj terlena"},
    {"http://d.zaix.ru/kRoc.jpg", "Dj tresno ku"},
    {"http://d.zaix.ru/kRku.jpg", "DJ Vaaste"}
};
//bombomcar
new PlayerText: InfoText[MAX_PLAYERS][1];
new playerBombomCar[MAX_PLAYERS];
new bombomCarTimerValue[MAX_PLAYERS];
new bombomCarTimer[MAX_PLAYERS];
new bombomCarTimerEnd[MAX_PLAYERS];
#define TIMER_BOMBOMCAR 		10			// Timer Bombomcar bisa di ganti satuan menit.

new RobMember = 0;

new AntiBHOP[MAX_PLAYERS];

//recyle
enum e_cyclerstuff
{
    STREAMER_TAG_AREA:takebox[7],	
    STREAMER_TAG_AREA:daurulang[4],
    STREAMER_TAG_AREA:sortirrecycler[4]    
}
new Recycler_Vars[e_cyclerstuff];
new Iterator:RecycleOnduty<MAX_PLAYERS>;

new 
	AreaBOX[MAX_PLAYERS][6],
	AreaSOR[MAX_PLAYERS][4],
	PlayerText3D:Label3DBOX[6],
	PlayerText3D:Label3DSOR[4]
	;

new pvEditID[MAX_PLAYERS];
new pvehEditID[MAX_PLAYERS];
new Float:pvPos[MAX_PLAYERS][3];
new Float:pvRot[MAX_PLAYERS][3];
new pvEdit[MAX_PLAYERS];
new selectslot[MAX_PLAYERS];

//-----[ Selfie System ]-----
new takingselfie[MAX_PLAYERS];
const Float: Radius = 4.4; //do not edit this
const Float: Speed  = 1.25; //do not edit this
const Float: Height = 1.0; // do not edit this

new bool:EditClothing[MAX_PLAYERS];

//flash for pd
#define flashtime 115
new Flash[MAX_VEHICLES];
new FlashTime[MAX_VEHICLES];

//time data jam
#define UTC_07							(25200)	

///insurance keliling
new bool:insukeliling;
new timerinsu;

//vehicle
new Text3D:VehicleLabel[MAX_VEHICLES];

//----------[ New Variable ]-----
enum
{
	//---[ DIALOG PUBLIC ]---
	DIALOG_UNUSED,
	DIALOG_VERIFYCODE,
	DIALOG_MAKE_CHAR,
	DIALOG_CHARLIST,
    DIALOG_LOGIN,
    DIALOG_REGISTER,
    DIALOG_AGE,
	DIALOG_GENDER,
	DIALOG_EMAIL,
	DIALOG_PASSWORD,
	DIALOG_STATS,
	DIALOG_SETTINGS,
	DIALOG_CHANGEAGE,
	DIALOG_ORIGIN,
	DIALOG_BERAT,
	DIALOG_TINGGI,

	DIALOG_AMOUNT,
	DIALOG_GIVE,

	//anticheat
	DIALOG_ANTICHEATDAYSAMP,
	DIALOG_ADMINTAB,
	DIALOG_KICKTAB,

	//FACTION VEHICLE
	SVPOINT_SAPD,
    SVPOINT_SAGS,
    SVPOINT_SAMD,
    SVPOINT_SANEWS,
    SVPOINT_SACF,
	SVPOINT_GOJEK,
	SVPOINT_BENGKEL,
    SVPOINT_SPAWNVEH,

	//X 
	DIALOG_TWITTERNAME,	
	DIALOG_XCHAT,

	//Phone DIALOG
	DIALOG_GOPAY,
	DIALOG_GOJEK,
	DIALOG_GOCAR,
	DIALOG_GOFOOD,
	DIALOG_TOGGLEPHONE,

	//gas
	DIALOG_INPUTFUEL,

	//-----------------------
	DIALOG_GOLDSHOP,
	DIALOG_GOLDNAME,
	//---[ DIALOG PRIVATE VEHICLE ]---
	DIALOG_MYVEH,
	DIALOG_GOTOVEH,
	DIALOG_GETVEH,
	DIALOG_DELETEVEH,
	DIALOG_BUYPV,
	DIALOG_BUYVIPPV,
	DIALOG_BUYPLATE,
	DIALOG_BUYPVCP,
	DIALOG_BUYPVCP_BIKES,
	DIALOG_BUYPVCP_CARS,
	DIALOG_BUYPVCP_UCARS,
	DIALOG_BUYPVCP_JOBCARS,
	DIALOG_BUYPVCP_VIPCARS,
	DIALOG_BUYPVCP_CONFIRM,
	DIALOG_BUYPVCP_VIPCONFIRM,
	DIALOG_INSURANCE,
	DIALOG_TRUNK,     
	DIALOG_TRUNKOPTION,
	DIALOG_TRUNKPUT,   
	DIALOG_TRUNKTAKE,	
	//---[ DIALOG PLAYER ]---
	DIALOG_HELP,
	DIALOG_GPS,
	GPS_NEAREST_WORKSHOP,
	DIALOG_JOB,
	DIALOG_PAY,
	//---[ DIALOG WEAPONS ]---
	DIALOG_EDITBONE,
	//---[ DIALOG FAMILY ]---
	FAMILY_SAFE,
	FAMILY_STORAGE,
	FAMILY_WEAPONS,
	FAMILY_MARIJUANA,
	FAMILY_WITHDRAWMARIJUANA,
	FAMILY_DEPOSITMARIJUANA,
	FAMILY_COMPONENT,
	FAMILY_WITHDRAWCOMPONENT,
	FAMILY_DEPOSITCOMPONENT,
	FAMILY_MATERIAL,
	FAMILY_WITHDRAWMATERIAL,
	FAMILY_DEPOSITMATERIAL,
	FAMILY_MONEY,
	FAMILY_WITHDRAWMONEY,
	FAMILY_DEPOSITMONEY,
	FAMILY_INFO,
	//---[ DIALOG FACTION ]---
	DIALOG_LOCKERSAPD,
	DIALOG_WEAPONSAPD,
	DIALOG_LOCKERSAGS,
	DIALOG_WEAPONSAGS,
	DIALOG_LOCKERSAMD,
	DIALOG_LOCKERSANEW,
	DIALOG_WEAPONSANEW,
	
	DIALOG_LOCKERVIP,
	//---[ DIALOG JOB ]---
	//MECH
	DIALOG_SERVICE,
	DIALOG_SERVICE_COLOR,
	DIALOG_SERVICE_COLOR2,
	DIALOG_SERVICE_PAINTJOB,
	DIALOG_SERVICE_WHEELS,
	DIALOG_SERVICE_SPOILER,
	DIALOG_SERVICE_HOODS,
	DIALOG_SERVICE_VENTS,
	DIALOG_SERVICE_LIGHTS,
	DIALOG_SERVICE_EXHAUSTS,
	DIALOG_SERVICE_FRONT_BUMPERS,
	DIALOG_SERVICE_REAR_BUMPERS,
	DIALOG_SERVICE_ROOFS,
	DIALOG_SERVICE_SIDE_SKIRTS,
	DIALOG_SERVICE_BULLBARS,
	DIALOG_SERVICE_NEON,
	//MECHA JOB
	DIALOG_SERVICE1,
	//Trucker
	DIALOG_HAULING,
	DIALOG_RESTOCK,

	//Newbie School
	DIALOG_NEWBIE,
	DIALOG_ENTERNUM,
	
	//----[ Items ]-----
	DIALOG_MATERIAL,
	DIALOG_COMPONENT,
	DIALOG_DRUGS,
	DIALOG_FOOD,
	DIALOG_FOOD_BUY,
	DIALOG_SEED_BUY,
	DIALOG_APOTEK,
	//Bank
	DIALOG_ATMWITHDRAW,
	DIALOG_BANKDEPOSIT,
	DIALOG_BANKWITHDRAW,
	DIALOG_BANKREKENING,
	DIALOG_BANKTRANSFER,
	DIALOG_BANKCONFIRM,
	DIALOG_BANKSUKSES,
	//Boombox
	DIALOG_BOOMBOX1,
	DIALOG_BOOMBOX,
	
	DIALOG_SALARY,
	DIALOG_PAYCHECK,
	// HEALTH
	DIALOG_HEALTH,
	// OBAT
	DIALOG_OBAT,
	// KUOTA
	DIALOG_KUOTA,

	//airdorp
	DIALOG_AIRDROP,
	DIALOG_AIRDROP1,

	//
	DIALOG_PICKUPVEH,
	DIALOG_TRACKPARK,
	//DEALER
	DIALOG_BUYJOBCARSVEHICLE,
	DIALOG_BUYDEALERCARS_CONFIRM,
	DIALOG_BUYTRUCKVEHICLE,
	DIALOG_BUYMOTORCYCLEVEHICLE,
	DIALOG_BUYUCARSVEHICLE,
	DIALOG_BUYCARSVEHICLE,
	DIALOG_DEALER_MANAGE,
	DIALOG_DEALER_VAULT,
	DIALOG_DEALER_WITHDRAW,
	DIALOG_DEALER_DEPOSIT,
	DIALOG_DEALER_NAME,
	DIALOG_DEALER_RESTOCK,
	DIALOG_FIND_DEALER,
	//RENTAL
	DIALOG_RENT_VEHICLECONFIRM,
	DIALOG_RENT_VEHICLE,
	//GPS
	DIALOG_FIND_BISNIS,
	DIALOG_FIND_ATM,
	//bisnis
	DIALOG_SELL_BISNISS,
	DIALOG_SELL_BISNIS,
	DIALOG_MY_BISNIS,	
	BISNIS_MENU,
	BISNIS_INFO,
	BISNIS_NAME,
	BISNIS_VAULT,
	BISNIS_WITHDRAW,
	BISNIS_DEPOSIT,
	BISNIS_BUYPROD,
	BISNIS_EDITPROD,
	BISNIS_PRICESET,	
	DIALOG_TRACKBUSINESS,
	//CONTAINER
	DIALOG_CONTAINER,
	//Modshop
	DIALOG_MODSHOP,
	DIALOG_MODSHOP2,         
	DIALOG_MODEDIT,         
	DIALOG_MODPOSX,         
	DIALOG_MODPOSY,          
	DIALOG_MODPOSZ,          
	DIALOG_MODROTX,          
	DIALOG_MODROTY,          
	DIALOG_MODROTZ,          
	DIALOG_MODREFRESH,
	//MDC
	DIALOG_MDC,
	DIALOG_MDCPLATE,
	DIALOG_MDCPHONE, 
	DIALOG_FINDPERSON,
	DIALOG_FINDPERSONID,    

	//panel PD
	DIALOG_SAPD1,
	DIALOG_SAPD2,
	DIALOG_SAPD3,
	DIALOG_SAPD4,
	DIALOG_SAPD5,
	DIALOG_SAPD6,
	DIALOG_UNPDRAG,

	//PANEL EMS 
	DIALOG_EMS,
	DIALOG_EMSC,
	DIALOG_EMS2,
	DIALOG_EMS3,	  

	//house
	DIALOG_HOUSEPHONE,
	DIALOG_HOUSELIST,
	DIALOG_SELL_HOUSES,
	DIALOG_SELL_HOUSE,
	DIALOG_MY_HOUSES,
	HOUSE_INFO,
	HOUSE_STORAGE,
	HOUSE_WEAPONS,
	HOUSE_WEAPONSVERYSMALL,
	HOUSE_WEAPONSMEDIUM,
	HOUSE_WEAPONSHIGH,
	HOUSE_WEAPONSVERYHIGH,
	HOUSE_MONEY,
	HOUSE_REALMONEY,
	HOUSE_WITHDRAW_REALMONEY,
	HOUSE_DEPOSIT_REALMONEY,
	HOUSE_REDMONEY,
	HOUSE_WITHDRAW_REDMONEY,
	HOUSE_DEPOSIT_REDMONEY,
	HOUSE_FOODDRINK,
	HOUSE_FOOD,
	HOUSE_FOOD_DEPOSIT,
	HOUSE_FOOD_WITHDRAW,
	HOUSE_DRINK,
	HOUSE_DRINK_DEPOSIT,
	HOUSE_DRINK_WITHDRAW,
	HOUSE_DRUGS,
	HOUSE_MEDICINE,
	HOUSE_MEDICINE_DEPOSIT,
	HOUSE_MEDICINE_WITHDRAW,
	HOUSE_MEDKIT,
	HOUSE_MEDKIT_DEPOSIT,
	HOUSE_MEDKIT_WITHDRAW,
	HOUSE_BANDAGE,
	HOUSE_BANDAGE_DEPOSIT,
	HOUSE_BANDAGE_WITHDRAW,
	HOUSE_OTHER,
	HOUSE_SEED,
	HOUSE_SEED_DEPOSIT,
	HOUSE_SEED_WITHDRAW,
	HOUSE_MATERIAL,
	HOUSE_MATERIAL_DEPOSIT,
	HOUSE_MATERIAL_WITHDRAW,
	HOUSE_COMPONENT,
	HOUSE_COMPONENT_DEPOSIT,
	HOUSE_COMPONENT_WITHDRAW,
	HOUSE_MARIJUANA,
	HOUSE_MARIJUANA_DEPOSIT,
	HOUSE_MARIJUANA_WITHDRAW,	

	//WS
	DIALOG_MY_WS,
	DIALOG_TRACKWS,
	WS_MENU,
	WS_SETNAME,
	WS_SETOWNER,
	WS_SETEMPLOYE,
	WS_SETEMPLOYEE,
	WS_SETOWNERCONFIRM,
	WS_SETMEMBER,
	WS_SETMEMBERE,
	WS_MONEY,
	WS_WITHDRAWMONEY,
	WS_DEPOSITMONEY,
	WS_COMPONENT,
	WS_COMPONENT2,
	WS_MATERIAL,
	WS_MATERIAL2,	

	DIALOG_STORAGE,
	DIALOG_STORAGE_MYITEMS,
	DIALOG_STORAGE_TAKE,
	DIALOG_STORAGE_PUT,
	DIALOG_STORAGE_TAKE_INPUT,
	DIALOG_STORAGE_PUT_INPUT,	
}

// Countdown
new Count = -1;
new countTimer;
new showCD[MAX_PLAYERS];
new CountText[5][5] =
{
	"~r~1",
	"~g~2",
	"~y~3",
	"~g~4",
	"~b~5"
};

// ROB
new robmoney;

// Server Uptime
new up_days,
	up_hours,
	up_minutes,
	up_seconds,
	WorldTime,
	WorldWeather = 24;

//Model Selection 
new VIPMaleSkins = mS_INVALID_LISTID,
	VIPFemaleSkins = mS_INVALID_LISTID;
	
// Faction Vehicle
#define VEHICLE_RESPAWN 7200

// Duty Timer
new DutyTimer;

// MySQL connection handle
new MySQL: g_SQL;

new TogOOC = 1;

new bool:DialogHauling[7];
new bool:DialogSaya[MAX_PLAYERS][7];
new TrailerContainer[MAX_VEHICLES];

// Player data
enum E_PLAYERS
{
	pID,
	pVerfi[64],
	pUCP[22],
	pExtraChar,
	pChar,
	pName[MAX_PLAYER_NAME],
	pAdminname[MAX_PLAYER_NAME],
	pTwittername[MAX_PLAYER_NAME],
	pIP[16],
	pPassword[65],
	pSalt[17],
	pEmail[40],
	pVerifyCode,
	pDiscordID[128],
	pAdmin,
	pHelper,
	pAdminDiv,
	pAhide,
	pLevel,
	pLevelUp,
	pVip,
	pVipTime,
	pGold,
	pRegDate[50],
	pLastLogin[50],
	pMoney,	
	Text3D:pMaskLabel,
	Text3D:pAdminTag,
	pBankMoney,
	pBankRek,
	pPhone,
	pPhoneCredit,
	pPhoneBook,
	pSMS,
	pCall,
	pCallTime,
	pHours,
	pMinutes,
	pSeconds,
	pPaycheck,
	pSkin,
	pFacSkin,
	pUndercover,
	pGender,
	pAge[50],
	pInDoor,
	pInHouse,
	pInBiz,
	pInDealer,

	//rental
	pRents,
	pRentData,	

	Float: pPosX,
	Float: pPosY,
	Float: pPosZ,
	Float: pPosA,
	Float:pPos[4],
	pInt,
	pWorld,

	Float:pHealth,
    Float:pArmour,
	pHunger,
	pBladder,
	pEnergy,
	pHungerTime,
	pEnergyTime,
	pBladderTime,
	bool:TempatHealing,
	pSick,
	pSickTime,
	bool:pDead,
	pInjured,
	pInjuredTime,
	pSelectedSlot,
	pOnDuty,
	pOnDutyTime,
	pFaction,
	pBadge,
	pUnit,
	pFactionOffer,
	pFactionOffered,	
	pFactionRank,
	pFactionID,
	pFactionEdit,
	pDisableFaction,	
	pFactionLead,
	pTazer,
	pBroadcast,
	pNewsGuest,
	pFamily,
	pFamilyRank,
	pJail,
	pJailTime,
	pArrest,
	pArrestTime,
	pWarn,
	pKicked,
	pJob,
	pJob2,
	pJobTime,
	pJobTemp,
	pExitJob,
	pMask,
	pHelmet,
	pPrice1,
	pPrice2,
	pPrice3,
	pPrice4,
	//farmer
	pHarvest,
	pFishTool,
	pWorm,
	pFish,
	pInFish,
	pIDCard,
	pIDCardTime,
	pDriveLic,
	pDriveLicTime,
	pBoatLic,
	pBoatLicTime,
	pFlyLic,
	pFlyLicTime,
	pBpjs,
	pBpjsTime,
	pSksLic,
	pSksLicTime,
	pSkckLic,
	pSkckTime,	
	pTruckerLic,
	pTruckerLicTime,
	pWeaponLic,
	pWeaponLicTime,			
	pGuns[13],
    pAmmo[13],
    pHoldWeapon,
    pUsedMagazine,
	pWeapon,
	pBoombox,
	//Not Save
	Cache:Cache_ID,
	bool: IsLoggedIn,
	LoginAttempts,
	LoginTimer,
	pSpawned,
	pShowHbe,
	pAdminDuty,
	pFreezeTimer,
	pFreeze,
	pMaskID,
	pMaskOn,
	pSPY,
	pTogPM,
	pTogLog,
	pTogAds,
	pTogWT,
	pTogIDW,
	//Player Progress Bar
	PlayerBar:activitybar,	

	pHouse,
	pTrackHouse,
	pClothing,
	pListitem,

	Text3D:pAdoTag,
	Text3D:pBTag,
	bool:pBActive,
	bool:pAdoActive,
	pFlare,
	bool:pFlareActive,
	pTrackCar,
	pBuyPvModel,
	pTrackBisnis,
	pFacInvite,
	pFacOffer,
	pFamInvite,
	pFamOffer,
	pFindEms,
	pCuffed,
	pEditingItem,
	pEditRoadblock,
	pEditingMode,
	pProductModify,
	pCurrSeconds,
	pCurrMinutes,
	pCurrHours,
	pSpec,
	playerSpectated,
	pFriskOffer,
	bool:pFrisk,
	pFriskID,	
	pOnDrag,
	pDragged,
	pDraggedBy,
	pDragTimer,
	pKiller,
    pKillerReason,	
	pHBEMode,
	pHelmetOn,
	pSeatBelt,
	pStuck,
	pSekolahSim,
	pChainshaw,
	pModifing,
	pContact,
	pProducting,
	pCooking,
	pArmsDealer,
	pMechanic,
	pMechanicStatus,
	pActivity,
	pActivityStatus,
	pActivityTime,
	pTargetVehicle,
	pTarget,
	//Jobs
	pSideJob,
	pSideJobTime,
	pGetJob,
	pGetJob2,
	pTaxiDuty,
	pTaxiTime,
	pFare,
	pFareTimer,
	pTotalFare,
	Float:pFareOldX,
	Float:pFareOldY,
	Float:pFareOldZ,
	Float:pFareNewX,
	Float:pFareNewY,
	Float:pFareNewZ,
	pMechDuty,
	pMechVeh,
	pMechColor1,
	pMechColor2,
	//GARKOT
	EditingGarkot,
	pGetPARKID,
	//ATM
	EditingATMID,
	//SpeedCam
	EditingSPEEDCAM,
	TimerSpeedcam,
	//Callphone
	EditingPhone,
	//production
	CarryProduct,
	//trucker
	pMission,
	pHauling,
	//Bank
	pTransfer,
	pTransferRek,
	pTransferName[128],
	//Gas Station
	pFill,
	pFillStatus,
	pFillTime,
	pFillPrice,
	pInputFuel,
	//Gate
	gEditID,
	gEdit,
	// WBR
	pHead,
 	pPerut,
 	pLHand,
 	pRHand,
 	pLFoot,
 	pRFoot,
 	// Inspect Offer
 	pInsOffer,
 	// Obat System
 	pObat,
 	// Suspect
 	pSuspectTimer,
 	pSuspect,
 	// Phone On Off
 	pUsePhone,
 	pTogPhone,
 	// Kurir
 	pKurirEnd,
 	// Shareloc Offer
 	pLocOffer,
 	// Twitter
 	pTwitterStatus, 	
 	pTwitterPostCooldown,
	pTwitterNameCooldown,	
 	pRegTwitter,
 	// Kuota
 	pKuota,
 	// DUTY SYSTEM
 	pDutyHour,
 	pDutyMilk,
 	pDutyMiner,
 	pDutyTailor,
 	pDutyBus,
 	pDutyPLN,
 	pDutyMinyak,
 	pDutyLumberJack,
 	pDutyFarmer,
	//bus
	pBusLevel,
	pBusDelay,
	pBusStats,
 	// CHECKPOINT
 	pCP,
 	// ROBBERY
 	pRobTime,
 	pRobOffer,
 	pRobLeader,
 	pRobMember,
 	pMemberRob,
 	// Roleplay Booster
 	pBooster,
 	pBoostTime,
	pTrailer,
	// Garkot
	pPark,
	pLoc,
	// WS
	pMenuType,
	pInWs,
	pTransferWS,
	//Anticheat
	pACWarns,
	pACTime,
	pJetpack,
	pArmorTime,
	pLastUpdate,
	//Container
	pSedangContainer,
	Kontol,
	Memek,
	Notify,
	CallNotify,	
	//inve
	pCar,
	pSelectItem,
	pGiveAmount,	
	pStorageItem,
	pProgress,
	pGopay,
	//afksystem
	Float:pAFKPos[6],
	pAFK,
	pAFKTime,
	bool:pLoopAnim,	
    bool:pApplyAnimation,			
	pPaused,
 	// Register tinggi dan berat badan
 	pTinggi[50],
 	pBerat[50],
 	pAccent[80],
 	pAccent1,	
 	pDivisi,
	pSvModelid,
	pGetSVPOINTID, 	
	pMasukinNama,
	ConfigObject,

	//recyle
	pTakebox,
	pDutyBox,

	//penamabng
	pPenambang,

	//kang ayam
	pKangAyam,

	//lumberjack
	pLumberJack,

	//pilihan spwn
	PilihSpawn,

	//gudang
	pWarehouse,
	pWarehouseTime,	
	pStorageSelect,

	//EMERY
	pEmergencyTime,

	//vehicle radio
	pRadioVehicle,
	pRadioVehicleOn,

	//GYM DAN SEHAT
	FightStyle,
	pFitnessTimer,
	pFitnessType,
	Float:pFitnessRating[6],
	pGYMMember,
	pGYMMemberTime,
	pEditGYMObject,	
	pCough,
	pCoughTime,	
    pMigrainTime,
    pMigrainRate,
    pFever,
    pFeverTime,
    pCoughPills,
    pMigrainPills,
    pFiverPills,
    pMigrainUsed,
    pFeverUsed,
    pUsePills,
	pStartSurgey,
	pSurgeyID,
	pSurgeryTimer,

	//FPS
	pFPSDisplay,

	//REPORT POINT
	pReportPoint,

	//ask
	bool:pAsking,
    pAsk[128],
    pAskPoint,

	//PILKADA
	Pilkada,	

	//Live
	pLiveText[256],
	pLiveSteam,	

	//atm
	HackingCode[4],
	HackingSelect[4],
	HackingProgress,
	HackingSucces,
	HackingTimer,	

	//geng
	pTied,
	pTargetid,

	// spawn
	LastSpawn,
	playerClickSpawn,
	//robbank
	Float:pValueAction,
	pHacking,
	pRobBank,
	pRobBankArea,
	Float:pLoadingBar,

	//KENDARAN
	pEnterJobVehicle,
    pKendaraanKerja,	

    // Clothes New
	pOnSelectPakaian,
	pOnSelectTopi,
	pOnSelectKacamata,
	pOnSelectAksesoris,
	pOnSelectTas,
	fashionSelected,
	bool:pOnBuyToys,
};
new pData[MAX_PLAYERS][E_PLAYERS];
new g_MysqlRaceCheck[MAX_PLAYERS];
#define AccountData pData

//----------[ Lumber Object Vehicle Job ]------------
#define MAX_LUMBERS 50
#define LUMBER_LIFETIME 100
#define LUMBER_LIMIT 10

enum    E_LUMBER
{
	// temp
	lumberDroppedBy[MAX_PLAYER_NAME],
	lumberSeconds,
	lumberObjID,
	lumberTimer,
	Text3D: lumberLabel
}
new LumberData[MAX_LUMBERS][E_LUMBER],
	Iterator:Lumbers<MAX_LUMBERS>;

new
	LumberObjects[MAX_VEHICLES][LUMBER_LIMIT];
	
new
	Float: LumberAttachOffsets[LUMBER_LIMIT][4] = {
	    {-0.223, -1.089, -0.230, -90.399},
		{-0.056, -1.091, -0.230, 90.399},
		{0.116, -1.092, -0.230, -90.399},
		{0.293, -1.088, -0.230, 90.399},
		{-0.123, -1.089, -0.099, -90.399},
		{0.043, -1.090, -0.099, 90.399},
		{0.216, -1.092, -0.099, -90.399},
		{-0.033, -1.090, 0.029, -90.399},
		{0.153, -1.089, 0.029, 90.399},
		{0.066, -1.091, 0.150, -90.399}
	};


//atm rob
new pTimerHacking[MAX_PLAYERS] = {-1, ...};

//------[ Trucker ]--------

new VehProduct[MAX_VEHICLES];
new VehGasOil[MAX_VEHICLES];

new DCC_Channel:g_Discord_CHENH4X;

//tags
new 
	bool:editing_tags[MAX_PLAYERS] = {false, ...},
	editing_object[MAX_PLAYERS] = {INVALID_STREAMER_ID, ...};

//newbie
new EditingnsbID[MAX_PLAYERS];

//vote
new TimerVote;

//petani
new PadiIndex[MAX_PLAYERS];
new bool:OnPadi[MAX_PLAYERS];
new objpadi[9][MAX_PLAYERS];

new CabaiIndex[MAX_PLAYERS];
new bool:OnCabai[MAX_PLAYERS];
new objcabai[9][MAX_PLAYERS];

new TebuIndex[MAX_PLAYERS];
new bool:OnTebu[MAX_PLAYERS];
new objtebu[9][MAX_PLAYERS];

new GaramIndex[MAX_PLAYERS];
new bool:OnGaram[MAX_PLAYERS];
new objgaram[9][MAX_PLAYERS];


//-----[ Storage Limit ]-----	
enum
{
	LIMIT_SNACK,
	LIMIT_SPRUNK,
	LIMIT_MEDICINE,
	LIMIT_MEDKIT,
 	LIMIT_BANDAGE,
 	LIMIT_SEED,
	LIMIT_MATERIAL,
	LIMIT_COMPONENT,
	LIMIT_MARIJUANA
};

//-----[ Modular ]-----
#include <easyDialog>
main() 
{
	SetTimer("onlineTimer", 1000, true);
	SetTimer("TDUpdates", 8000, true);
}


#include "Freeworck\System\Textdraw.inc"
#include "Freeworck\System\Color.inc"

//DEFINE JOBS
#include "Freeworck\Jobs\Farmer\Header.inc"

//admin system
#include "Freeworck\AdminSystem\Marx.inc"
#include "Freeworck\AdminSystem\Vocher.inc"
#include "Freeworck\AdminSystem\Vote.inc"
#include "Freeworck\AdminSystem\Quiz.inc"
#include "Freeworck\AdminSystem\Panel.inc"
#include "Freeworck\AdminSystem\Report.inc"
#include "Freeworck\AdminSystem\Ask.inc"
#include "Freeworck\AdminSystem\Event.inc"

#include "Freeworck\System\FunctionServer.inc"
#include "Freeworck\System\GiveSalary.inc"
#include "Freeworck\System\Anim_Fivem.inc"
#include "Freeworck\System\Animation.inc"
#include "Freeworck\System\MappingExterior.inc"
#include "Freeworck\System\MappingInterior.inc"
#include "Freeworck\System\AfkSistem.inc"
#include "Freeworck\System\Character_Selecft.inc"
#include "Freeworck\System\Toll.inc"
#include "Freeworck\System\Weapon_Actch.inc"
#include "Freeworck\System\WeaponAttecmt.inc"
#include "Freeworck\System\WeaponInven.inc"
#include "Freeworck\System\CameraMoveFivem.inc"
#include "Freeworck\System\Scriptoplayer.inc"
#include "Freeworck\System\Starterpack.inc"

#include "Freeworck\Player_Data\Damage.pwn"
#include "Freeworck\Player_Data\Contact.inc"

//Clothes New
#include "Freeworck\Player_Data\Clothns\Toys\Variable.inc"
#include "Freeworck\Player_Data\Clothns\Toys\Dialog.inc"
#include "Freeworck\Player_Data\Clothns\Varibel.inc"
#include "Freeworck\Player_Data\Clothns\Function.inc"

//feature
#include "Freeworck\Feature_Data\Enum.inc"
#include "Freeworck\Feature_Data\NpcDialog.inc"
#include "Freeworck\Feature_Data\Gacha.inc"

//private vehicle
#include "Freeworck\Vehicle\VehicleLoadDsicont.inc"
#include "Freeworck\Vehicle\VehiclePrivate.inc"
#include "Freeworck\Vehicle\ModShop.inc"
#include "Freeworck\Vehicle\Impound.inc"
#include "Freeworck\Vehicle\AnsurasiKeliling.inc"

//drack worck
#include "Freeworck\Darck_Work\Family.inc"

//Inventory
#include "Freeworck\Feature_Data\MenuShow.inc"
#include "Freeworck\Feature_Data\Inventory.inc"
#include "Freeworck\Feature_Data\Gudang.inc"
#include "Freeworck\Feature_Data\FactionStorage.inc"
#include "Freeworck\Vehicle\StorageVehicle.inc"


//Drack Work
#include "Freeworck\Darck_Work\Marijuana.inc"
#include "Freeworck\Darck_Work\RobCode.inc"
#include "Freeworck\Darck_Work\CreatingEqment.inc"
// #include "Freeworck\Darck_Work\Trade.inc"

#include "Freeworck\System\Native.inc"

//Dynmiac
#include "Freeworck\Dynamic\Atm.inc"
// #include "Freeworck\Darck_Work\AtmHack.inc"

#include "Freeworck\Dynamic\Bisnis.inc"
#include "Freeworck\System\Gps.inc"

// #include "Freeworck\Dynamic\Faction\Function.pwn"
// #include "Freeworck\Dynamic\Faction\Commands.pwn"
#include "Freeworck\Dynamic\House.inc"
#include "Freeworck\Dynamic\Stone\Header.pwn"
#include "Freeworck\Dynamic\Stone\Function.pwn"
#include "Freeworck\Dynamic\Stone\Commands.pwn"
#include "Freeworck\Dynamic\Door.inc"
#include "Freeworck\Dynamic\Garkot.inc"
#include "Freeworck\Dynamic\Gas_Station.inc"
#include "Freeworck\Dynamic\CheckPoint.inc"
#include "Freeworck\Dynamic\faction_vehicle.inc"
#include "Freeworck\Dynamic\Locker.inc"
#include "Freeworck\Dynamic\LabelPointInformasi.inc"
#include "Freeworck\Dynamic\StaticLocation.inc"
#include "Freeworck\Dynamic\SpeedCam.inc"
#include "Freeworck\Dynamic\Dealer.inc"
#include "Freeworck\Dynamic\CallPhone.inc"
#include "Freeworck\Dynamic\Gate.inc"
#include "Freeworck\Dynamic\Newbie.inc"
#include "Freeworck\Dynamic\PlayerRent.pwn"
#include "Freeworck\Dynamic\PlayerTags.pwn"
#include "Freeworck\Dynamic\Actor.inc"
#include "Freeworck\Dynamic\Trash.inc"
#include "Freeworck\Dynamic\WorkShop.inc"

//anticheat
#include "Freeworck\AntiCheatProtection\Anti_Spam.pwn"
#include "Freeworck\AntiCheatProtection\AntiCheatCmd.inc"
// #include "Freeworck\Feature_Data\AntiCheatNew.inc"
#include "Freeworck\AntiCheatProtection\Aim.inc"
#include "Freeworck\AntiCheatProtection\Pack.inc"
#include "Freeworck\AntiCheatProtection\AntiCheat.inc"
#include "Freeworck\AntiCheatProtection\fly.pwn"
#include "Freeworck\AntiCheatProtection\carjack.pwn"
#include "Freeworck\AntiCheatProtection\anti-chenh4x.pwn"

//Feature
// #include "Freeworck\Dynamic\StorageFaction.inc"
#include "Freeworck\Feature_Data\Textclik.inc"
#include "Freeworck\Feature_Data\restart_functions.inc"
#include "Freeworck\Feature_Data\notif_func.inc"
#include "Freeworck\Feature_Data\ShowBox.inc"
#include "Freeworck\Feature_Data\OtotNotif.inc"
#include "Freeworck\Feature_Data\DisplayNotif.inc"
#include "Freeworck\Feature_Data\OnKeyAll.inc"
#include "Freeworck\Feature_Data\ProgresBar.inc"
#include "Freeworck\Feature_Data\ProgresBensin.inc"
#include "Freeworck\Feature_Data\pasar_func.inc"
#include "Freeworck\Feature_Data\DialogShow.inc"
#include "Freeworck\Feature_Data\ui_alert.inc"
#include "Freeworck\Feature_Data\ui_announcement.inc"
// #include "Freeworck\Feature_Data\ui_dmadm.inc"
#include "Freeworck\Feature_Data\DropItem.inc"
#include "Freeworck\Feature_Data\SendMoneyBank.inc"

//AccountData

#include "Freeworck\Player_Data\PersenMakan.inc"
#include "Freeworck\Player_Data\PhoneSistem.inc"
#include "Freeworck\Player_Data\CallVoice.inc"
#include "Freeworck\Player_Data\Levelup.inc"
#include "Freeworck\Player_Data\Stuck.inc"
#include "Freeworck\Player_Data\NameTag.inc"
#include "Freeworck\Player_Data\X.inc"
#include "Freeworck\Player_Data\VipSistem.inc"
#include "Freeworck\Player_Data\Casino.inc"
#include "Freeworck\Player_Data\Helmet.inc"
#include "Freeworck\Player_Data\LiveStream.inc"
// #include "Freeworck\Player_Data\RegisterCitizenNew.inc"

//job freelane
#include "Freeworck\Jobs\BusDriver.inc"
#include "Freeworck\Jobs\JOB_PRODUCTION.pwn"
#include "Freeworck\Jobs\JOB_TRUCKER.pwn"
#include "Freeworck\Jobs\JOB_CONTAINER.pwn"
#include "Freeworck\Jobs\LumberJack.inc"
#include "Freeworck\Jobs\Mancing_Functions.inc"
#include "Freeworck\Jobs\Farmer\Function.inc"
#include "Freeworck\Jobs\recycle_functions.inc"
#include "Freeworck\Jobs\Miner.inc"
#include "Freeworck\Jobs\KangAyam.inc"
#include "Freeworck\Jobs\Oil_Man.inc"
#include "Freeworck\Jobs\MilkSqueezer.inc"
#include "Freeworck\Jobs\Tailor.inc"
// #include "Freeworck\Jobs\MultijobElectrician.inc"
#include "Freeworck\Jobs\Ikea.inc"
#include "Freeworck\Jobs\Sweeper.inc"

//commandb
#include "Freeworck\Commannd\General.inc"
#include "Freeworck\Commannd\AdminCommand.inc"
#include "Freeworck\Commannd\DiscordCommand.inc"

//faction
#include "Freeworck\Faction_Data\systems_invoice.inc"
#include "Freeworck\Faction_Data\Commnad.inc"
#include "Freeworck\Faction_Data\Emergry.inc"
#include "Freeworck\Faction_Data\Pilkada.inc"
#include "Freeworck\Faction_Data\PanelFaction.inc"
#include "Freeworck\Faction_Data\ModifVehicleFaction.inc"
//SAPD CMD
#include "Freeworck\Faction_Data\Sapd\CommandSapd.inc"
#include "Freeworck\Faction_Data\Sapd\Spike.inc"
#include "Freeworck\Faction_Data\Sapd\Taser.inc"
#include "Freeworck\Faction_Data\Sapd\CrimeRecord.inc"
#include "Freeworck\Faction_Data\Sapd\Mdc.inc"
#include "Freeworck\Faction_Data\Sapd\Baricade.inc"
#include "Freeworck\Faction_Data\Sapd\SetUnit.inc"

//EMS CMD
#include "Freeworck\Faction_Data\Medic\FunctionMedic.inc"
#include "Freeworck\Faction_Data\Medic\CommandMedic.inc"

//GOVEMNT CMD
#include "Freeworck\Faction_Data\Govemnet\CommandGovemnt.inc"

//NEWS CMD
#include "Freeworck\Faction_Data\News\CommandNews.inc"

//LOUNGE
#include "Freeworck\Faction_Data\Lounge\Masak.inc"
#include "Freeworck\Faction_Data\Lounge\CommandLounge.inc"

//MEKANIK CMD
#include "Freeworck\Faction_Data\Mekanik\Modif.inc"

#include "Freeworck\System\Dialog.inc"
#include "Freeworck\System\Function.inc"
#include "Freeworck\System\Task.inc"

#include "Freeworck\Feature_Data\Selection.inc"
// #include "Freeworck\Player_Data\0.3DL.pwn"

#include "Freeworck\Darck_Work\RobBank\ActionBar.inc"
#include "Freeworck\Darck_Work\RobBank\Hacking.inc"
#include "Freeworck\Darck_Work\RobBank\RobBank.inc"

stock GetDivisi(playerid)
{
 	new astring[48];
	if(pData[playerid][pDivisi] == 0)format(astring, sizeof(astring), ""LG_E"Citizen");
    else if(pData[playerid][pDivisi] == 1)format(astring, sizeof(astring), ""RED_E"Metrapolitan");
    else if(pData[playerid][pDivisi] == 2)format(astring, sizeof(astring), ""RED_E"GCLU");
    else if(pData[playerid][pDivisi] == 3)format(astring, sizeof(astring), ""RED_E"Detective");
    else if(pData[playerid][pDivisi] == 4)format(astring, sizeof(astring), ""RED_E"ASD");
	return astring;
}

public OnGameModeInit()
{
    //mysql_log(ALL);
	new MySQLOpt: option_id = mysql_init_options();

	mysql_set_option(option_id, AUTO_RECONNECT, true);

	g_SQL = mysql_connect(MYSQL_HOST, MYSQL_USER, MYSQL_PASSWORD, MYSQL_DATABASE, option_id);
	if (g_SQL == MYSQL_INVALID_HANDLE || mysql_errno(g_SQL) != 0)
	{
		print("MySQL connection failed. Server is shutting down.");
		SendRconCommand("exit");
		return 1;
	}
	print("MySQL connection is successful.");

	mysql_tquery(g_SQL, "SELECT * FROM `anticheats`", "load_anticheat");
	mysql_tquery(g_SQL, "SELECT * FROM `actors`", "LoadActor");
	mysql_tquery(g_SQL, "SELECT * FROM `server`", "LoadServer");
	mysql_tquery(g_SQL, "SELECT * FROM `houses`", "LoadHouses");
	mysql_tquery(g_SQL, "SELECT * FROM `doors`", "LoadDoors");
	mysql_tquery(g_SQL, "SELECT * FROM `familys`", "LoadFamilys");
	mysql_tquery(g_SQL, "SELECT * FROM `bisnis`", "LoadBisnis");
	mysql_tquery(g_SQL, "SELECT * FROM `lockers`", "LoadLockers");
	mysql_tquery(g_SQL, "SELECT * FROM `gstations`", "LoadGStations");
	mysql_tquery(g_SQL, "SELECT * FROM `atms`", "LoadATM");
	mysql_tquery(g_SQL, "SELECT * FROM `gates`", "LoadGates");
	mysql_tquery(g_SQL, "SELECT * FROM `vouchers`", "LoadVouchers");
	mysql_tquery(g_SQL, "SELECT * FROM `parks`", "LoadGarkot");
	mysql_tquery(g_SQL, "SELECT * FROM `rentplayer`", "Rent_Load");
	mysql_tquery(g_SQL, "SELECT * FROM `callphone`", "LoadCallPhone");
	mysql_tquery(g_SQL, "SELECT * FROM `speedcam`", "LoadSpeedcam");
	mysql_tquery(g_SQL, "SELECT * FROM `pasar`", "LoadPasar");
	mysql_tquery(g_SQL, "SELECT * FROM `checkpoint`", "LoadCepe");
	mysql_tquery(g_SQL, "SELECT * FROM `stone`", "Stone_Load");	
	mysql_tquery(g_SQL, "SELECT * FROM `faction_vehpoint`", "LoadSvpoint");
	mysql_tquery(g_SQL, "SELECT * FROM `labelpoint`", "LoadLabels");
	mysql_tquery(g_SQL, "SELECT * FROM `pilkada`", "LoadPilkadaData");
	mysql_tquery(g_SQL, "SELECT * FROM `dropped`", "Dropped_Load", "");
	mysql_tquery(g_SQL, "SELECT * FROM `workshop`", "LoadWorkshop");
	mysql_tquery(g_SQL, "SELECT * FROM `storage`", "LoadStorage");
	mysql_tquery(g_SQL, "SELECT * FROM `plants`", "Plant_Load", "");
	mysql_tquery(g_SQL, "SELECT * FROM `garbage`", "Garbage_Load", "");
	mysql_tquery(g_SQL, "SELECT * FROM `tags` ORDER BY `tagId` ASC LIMIT "#MAX_DYNAMIC_TAGS";", "Tags_Load", "");
	

	CreateTextDraw();
	Hack_TextdrawInit();
	RobBank_Init();
	CreateServerPoint();
	CreateJoinTruckPoint();
	LoadTazerSAPD();
	CreateContainerPoint();
	CreateMapping();
	LoadNSOPackageData();
	CreateMappingInterior();
	CreateCheckPointSphere();
	CreateCheckPointKanabis();
	CreateCheckPointTukangKayu();
	CreateCheckPointNambang();
	CreateCheckPointTukangAyam();
	CreateCheckPointNambangMinyak();
	CreatePointToll();
	
	new gm[32];
	format(gm, sizeof(gm), "%s", TEXT_GAMEMODE);
	SetGameModeText(gm);
	format(gm, sizeof(gm), "weburl %s", TEXT_WEBURL);
	SendRconCommand(gm);
	format(gm, sizeof(gm), "language %s", TEXT_LANGUAGE);
	SendRconCommand(gm);
	//SendRconCommand("hostname Xero Gaming Roleplay");
	SendRconCommand("mapname San Andreas");
	ManualVehicleEngineAndLights();
	EnableStuntBonusForAll(0);
	ShowNameTags(0);
	AllowInteriorWeapons(1);
	DisableInteriorEnterExits();
	LimitPlayerMarkerRadius(15.0);
	SetNameTagDrawDistance(15.0);
	EnableTirePopping(0);
	//DisableNameTagLOS();
	ShowPlayerMarkers(PLAYER_MARKERS_MODE_OFF);
	gettime(WorldTime);
	SetWorldTime(WorldTime);
	SetWeather(WorldWeather);
	BlockGarages(.text="NO ENTER");
	//Audio_SetPack("default_pack");

	VIPMaleSkins = LoadModelSelectionMenu("maleskin.txt");
	VIPFemaleSkins = LoadModelSelectionMenu("femaleskin.txt");

	AreaData[areaFarmer][0] = CreateDynamicSphere(-358.9692,-1440.1328,24.4144, 200.0, 0, 0);


    // Untuk mengambil waktu saat ini.
    new
        Timestamp:now = Now() + Hours:7,
        outputTime[128]
    ;

    TimeFormat(now, "[%d/%m/%Y %H:%M:%S]", outputTime);

	forex(locid, sizeof(LocationData))
	{
		if(LocationData[locid][locationType] == LOCATION_CP)
		{
			LocationData[locid][locationCP] = CreateDynamicCP(LocationData[locid][locationPosX], LocationData[locid][locationPosY], LocationData[locid][locationPosZ], 1.5, -1, -1, -1, 5.0);
		}
		else
		{
			if(LocationData[locid][locationModel] == MODEL_DEFAULT)
			{
				LocationData[locid][location3DText] = Create3DText(sprintf("[ALT] - %s", LocationData[locid][locationText]), LocationData[locid][locationPosX], LocationData[locid][locationPosY], LocationData[locid][locationPosZ], -1, -1, -1);
			}
			LocationData[locid][locationPickup] = CreateCirclePickup(PICKUP_GREEN,LocationData[locid][locationPosX], LocationData[locid][locationPosY], LocationData[locid][locationPosZ], -1, -1, -1);
		}

		LocationData[locid][locationArea] = CreateDynamicCylinder(LocationData[locid][locationPosX], LocationData[locid][locationPosY], LocationData[locid][locationPosZ] - 1.0, LocationData[locid][locationPosZ] + 3.0, 1.0, -1, -1);
	}

	for (new i; i < sizeof(ColorList); i++) {
    format(color_string, sizeof(color_string), "%s{%06x}%03d %s", color_string, ColorList[i] >>> 8, i, ((i+1) % 16 == 0) ? ("\n") : (""));
    }

    for (new i; i < sizeof(FontNames); i++) {
        format(object_font, sizeof(object_font), "%s%s\n", object_font, FontNames[i]);
    }

	//-----[ Toll System ]-----	
	for(new i = 0; i < sizeof(PaytollPos); i++)
	{
		new str[250];
		format(str, 250, ""WHITE"Gerbang Toll: "YELLOW"%s"WHITE"\nCost: "GREEN"$10"WHITE" (Large Vehicle) | "GREEN"$5"WHITE" (Small Vehicle)\n\n[ "GREEN"Klakson"WHITE" ] - Buka Gerbang Toll", GetLocation(PaytollPos[i][0], PaytollPos[i][1], PaytollPos[i][2]));
		CreateDynamic3DTextLabel(str, COLOR_CLIENT, PaytollPos[i][0], PaytollPos[i][1], PaytollPos[i][2] + 1.5, 25.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID);

	}
	
	new strings[128];
	// CreateDynamicPickup(1239, 23, 2288.2996,524.5865,690.7761, -1);
	// format(strings, sizeof(strings), "[Plate]\n{FFFFFF}/buyplate - create new plate\n[Ticket]\n{FFFFFF}/payticket - to pay ticket");
	// CreateDynamic3DTextLabel(strings, COLOR_BLUE,2288.2996,524.5865,690.7761, 3.0, INVALID_PLAYER_ID, INVALID_PLAYER_ID, 1); // Plate
	
    CreateDynamicPickup(1239, 23, 342.19,-1052.62,59.25, -1);
	format(strings, sizeof(strings), "[GUNAKAN]\n{FFFFFF}ALT");
	CreateDynamic3DTextLabel(strings, COLOR_ORANGE2, 342.19, -1052.62, 59.25, 3.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1); // milk

	CreateDynamicPickup(1310, 1, -2251.8206,-1690.5580,481.2130); //PARASUT
    Create3DTextLabel("[PETUNJUK] gunakan {EA9515}/parasut", -1, -2251.8206,-1690.5580,481.2130, 20, 0, 1);
	
	CreateDynamicPickup(1247, 23, -695.18,750.94,836.99, -1);
	format(strings, sizeof(strings), "[Arrest Point]\n{FFFFFF}/arrest - send the perpetrator to prison\n[release Area]\n{FFFFFF}/release - get the perpetrator out of prison");
	CreateDynamic3DTextLabel(strings, COLOR_BLUE, -695.18,750.94,836.99, 3.0, INVALID_PLAYER_ID, INVALID_PLAYER_ID, 1); // arrest
	
	CreateDynamicPickup(1239, 23, 1184.1637,-1318.7242,13.5740, -1);
	format(strings, sizeof(strings), "[Hospital]\n{FFFFFF}/dropinjured");
	CreateDynamic3DTextLabel(strings, COLOR_PINK, 1184.1637,-1318.7242,13.5740, 3.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1); // hospital
    
	// CreateDynamicPickup(1239, 23, 2461.21, 2270.42, 91.67, -1);
	// format(strings, sizeof(strings), "[IKLAN]\n{FFFFFF}/ads - public ads");
	// CreateDynamic3DTextLabel(strings, COLOR_ORANGE2, 2461.21, 2270.42, 91.67, 3.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1); // iklan

	// CreateDynamicPickup(1241, 23, 1430.44, 2.16,1000.92, -1);
	// format(strings, sizeof(strings), "[MYRICOUS PRODUCTION]\n{FFFFFF}/mix");
	// CreateDynamic3DTextLabel(strings, COLOR_ORANGE2, 1430.44, 2.16,1000.92, 3.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1); // racik obat
	
	// CreateDynamicPickup(2798, 23, 473.7734,-1836.1630,5.1791, -1);
	// format(strings, sizeof(strings), "[Modshop]\n[ID: 0]\n{FFF400}/vtoys{FFFFFF} for use the system");
	// CreateDynamic3DTextLabel(strings, COLOR_WHITE, 473.7734,-1836.1630,5.1791, 3.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);

	// CreateDynamicPickup(2798, 23, 473.5551,-1832.7668,5.1792, -1);
	// format(strings, sizeof(strings), "[Modshop]\n[ID: 1]\n{FFF400}/vtoys{FFFFFF} for use the system");
	// CreateDynamic3DTextLabel(strings, COLOR_WHITE, 473.5551,-1832.7668,5.1792, 3.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);

	Healing1 = CreateDynamicSphere(-2649.2998,1410.0579,906.2734, 39.0, 0, 0);
	Healing2 = CreateDynamicSphere(378.6098,-2083.0393,8.6034, 40.0, 0, 0);
	Healing3 = CreateDynamicSphere(408.7497,-1956.5654,7.8112, 30.0, 0, 0);

	//Susu Ayang
	ActorMilk = CreateDynamicSphere(-354.0108,-1058.6599,59.8825, 2.0, 0, 0);
	MilkSusu1 = CreateDynamicSphere(-351.824127, -1031.962402, 58.352191, 3.0, 0, 0);
	MilkSusu2 = CreateDynamicSphere(-347.993957, -1031.962402, 58.352191, 3.0, 0, 0);
	MilkSusu3 = CreateDynamicSphere(-354.954162, -1031.962402, 58.352191, 3.0, 0, 0);
	MilkSusu4 = CreateDynamicSphere(-358.234191, -1031.962402, 58.352191, 3.0, 0, 0);
	MilkSusu5 = CreateDynamicSphere(-363.092926, -1032.418701, 58.352191, 3.0, 0, 0);
	MilkSusu6 = CreateDynamicSphere(-366.342071, -1033.717529, 58.352191, 3.0, 0, 0);
	MilkSusu7 = CreateDynamicSphere(-369.470916, -1034.968627, 58.352191, 3.0, 0, 0);
	MilkSusu8 = CreateDynamicSphere(-372.724334, -1035.667358, 58.352191, 3.0, 0, 0);

	//Recyle
	DektopRecyle = CreateDynamicSphere(-1486.3953,2595.4985,28.9015, 3.0, 0, 1);

	//TAILOR
	ActorTailor = CreateDynamicSphere(1938.33, -2111.35, 1017.69, 3.0, 0, 1);
	Jahit1 = CreateDynamicSphere(-1486.3953,2595.4985,28.9015, 3.0, 0, 1);
	Jahit2 = CreateDynamicSphere(-1486.3953,2595.4985,28.9015, 3.0, 0, 1);
	Jahit3 = CreateDynamicSphere(-1486.3953,2595.4985,28.9015, 3.0, 0, 1);
	Jahit4 = CreateDynamicSphere(-1486.3953,2595.4985,28.9015, 3.0, 0, 1);	

	//MINER
	ActorMiner = CreateDynamicSphere(638.8296,851.9008,-42.9609, 3.0, 0, 0);
	CuciBaru = CreateDynamicSphere(170.1507,640.1053,-0.0524, 15.0, 0, 0);	

	//MULTIPLN
	ActorPln = CreateDynamicSphere(-2521.2703,-624.9352,132.7835, 3.0, 0, 0);

	//ACTOR MINYAK	
	ActorMinyak = CreateDynamicSphere(253.6719,1452.0332,10.5859, 3.0, 0, 0);

	//ACTOR LUMBERJACK	
	ActorLumber = CreateDynamicSphere(-551.8381,-194.0352,78.4063, 3.0, 0, 0);

	//ACTOR BUS	
	ActorBus = CreateDynamicSphere(2131.2510,-2170.4121,13.6303, 3.0, 0, 0);

	//ACTOR FARMER
	ActorFarmer = CreateDynamicSphere(-382.5040,-1430.7963,25.7266, 3.0, 0, 0);
	printf("[Object] Number of Dynamic objects loaded: %d", CountDynamicObjects());
	return 1;
}

SaveAll()
{
    new time = GetTickCount();

    foreach(new i : Player) if(IsPlayerConnected(i))
    {
	    new daysamp[444];
	    mysql_format(g_SQL, daysamp, sizeof(daysamp), "SELECT * FROM `playerdc` WHERE `name` = '%s' LIMIT 1", pData[i][pName]);
	    mysql_tquery(g_SQL, daysamp, "CekPlayerKeluarKota", "i", i);

		UpdatePlayerData(i);
		RemovePlayerFromVehicle(i);
    }
    printf("Done save player data: %d ms", GetTickCount() - time);
    printf("Done save all data: %d ms", GetTickCount() - time);
    return 1;
}

public OnGameModeExit()
{
	SaveAll();
	new count = 0;
	foreach(new gsid : GStation)
	{
		if(Iter_Contains(GStation, gsid))
		{
			count++;
			GStation_Save(gsid);
		}
	}
	printf("[Gas Station] Number of Saved: %d", count);
	
	for (new i = 0, j = GetPlayerPoolSize(); i <= j; i++) 
	{
		if (IsPlayerConnected(i))
		{
			OnPlayerDisconnect(i, 1);
		}
	}
	UnloadTazerSAPD();
	//Audio_DestroyTCPServer();
	mysql_close(g_SQL);
	return 1;
}


public OnClickDynamicTextDraw(playerid, Text:textid)
{   
    for(new i = 0; i<77; i++)
    {
        if(textid == Select_Hack[i])
        {                           
            if(HackingData[HackWave] == 1)
            {
                if(HackingData[HackLett][0] == HackingData[HackSelect][i])
                {
                    TextDrawBoxColor(Random_Hack[0], 9109759);
                    TextDrawShowForPlayer(playerid, Random_Hack[0]);
                    Hack_Selector();
                }
                else
                {
                    Servers(playerid, "Kamu telah gagal melakukan peretasan");
                    Hack_Hide(playerid);
                }
            }
            else if(HackingData[HackWave] == 2)
            {
                if(HackingData[HackLett][1] == HackingData[HackSelect][i])
                {
                    TextDrawBoxColor(Random_Hack[1], 9109759);
                    TextDrawShowForPlayer(playerid, Random_Hack[1]);
                    Hack_Selector();
                }
                else
                {
                    Servers(playerid, "Kamu telah gagal melakukan peretasan");
                    Hack_Hide(playerid);
                }
            }
            else if(HackingData[HackWave] == 3)
            {
                if(HackingData[HackLett][2] == HackingData[HackSelect][i])
                {
                    TextDrawBoxColor(Random_Hack[2], 9109759);
                    TextDrawShowForPlayer(playerid, Random_Hack[2]);
                    Hack_Selector();
                }
                else
                {
                    Servers(playerid, "Kamu telah gagal melakukan peretasan");
                    Hack_Hide(playerid);
                }
            }
            else if(HackingData[HackWave] == 4)
            {
                if(HackingData[HackLett][3] == HackingData[HackSelect][i])
                {
                    SendClientMessage(playerid, -1, "Sukses Kamu telah berhasil meretas sistem");
                    TextDrawBoxColor(Random_Hack[3], 9109759);
                    TextDrawShowForPlayer(playerid, Random_Hack[3]);

                    if(AccountData[playerid][pRobBankArea] == 3)
                    {
                        if(IsValidDynamicObject(RobBank[BankVault]))
                            DestroyDynamicObject(RobBank[BankVault]);
                        
                        DestroyDynamicArea(RobBank[BankKeypad]);
                        DestroyDynamicObject(RobBank[BankVault]);
                        RobBank_Open(1);
                    }
                    TogglePlayerControllable(playerid, true);
                    AccountData[playerid][pHacking] = 0;
                    Hack_Hide(playerid);
                }
                else
                {
                    Servers(playerid, "Kamu telah gagal melakukan peretasan");
                    Hack_Hide(playerid);
                }
            }
        }   
    }   

    //pom
    if(textid == CloseTD)
    {
        HideGrandPom(playerid);
        InfoMsg(playerid, "Thank you for refueling here ><");
        KillTimer(pData[playerid][pFillTime]);
        pData[playerid][pInputFuel] = 0;
        pData[playerid][pFillStatus] = 0;
        pData[playerid][pFillPrice] = 0;
        pData[playerid][pFill] = -1;
    }
    if(textid == BeliFuel)
    {
        new gsid = pData[playerid][pFill];
        new vehicleid = GetPlayerVehicleID(playerid);
        if(GetVehicleFuel(vehicleid) >= 100)
            return Error(playerid, "This vehicle gas is full.");

        if(pData[playerid][pInputFuel] == 0) return ErrorMsg(playerid, "You have not entered the amount to be withdrawn");
        pData[playerid][pFillPrice] += pData[playerid][pInputFuel];
        GStation_Refresh(gsid);
        TakeMoney(playerid, pData[playerid][pInputFuel]);
        new fuels = GetVehicleFuel(vehicleid);
        SetVehicleFuel(vehicleid, fuels+pData[playerid][pInputFuel]);
        gsData[pData[playerid][pFill]][gsStock] -= pData[playerid][pInputFuel];
        ShowProgressbarBensin(playerid, fuels+pData[playerid][pInputFuel]);
        HideGrandPom(playerid);
    }
    if(textid == Input)
    {
        ShowPlayerDialog(playerid, DIALOG_INPUTFUEL, DIALOG_STYLE_INPUT, "Nexus - Gas Station", "Please enter the amount of petrol you want to fill:", "Input", "Close");
    }   
    return 1;
}

public OnPlayerEnterVehicle(playerid, vehicleid, ispassenger)
{
	//RemovePlayerAttachedObject(playerid, BOX_INDEX);
	if(!ispassenger)
	{
		if(IsSAPDCar(vehicleid))
		{
		    if(pData[playerid][pFaction] != 1)
			{
			    RemovePlayerFromVehicle(playerid);
			    new Float:slx, Float:sly, Float:slz;
				GetPlayerPos(playerid, slx, sly, slz);
				SetPlayerPos(playerid, slx, sly, slz);
			    Error(playerid, "You're not SAPD!");
			}
		}
		if(IsSAGSCar(vehicleid))
		{
		    if(pData[playerid][pFaction] != 2)
			{
			    RemovePlayerFromVehicle(playerid);
			    new Float:slx, Float:sly, Float:slz;
				GetPlayerPos(playerid, slx, sly, slz);
				SetPlayerPos(playerid, slx, sly, slz);
			    Error(playerid, "You're not SAGS!");
			}
		}
		if(IsSAMDCar(vehicleid))
		{
		    if(pData[playerid][pFaction] != 3)
			{
			    RemovePlayerFromVehicle(playerid);
			    new Float:slx, Float:sly, Float:slz;
				GetPlayerPos(playerid, slx, sly, slz);
				SetPlayerPos(playerid, slx, sly, slz);
			    Error(playerid, "You're not SAMD!");
			}
		}
		if(IsSANACar(vehicleid))
		{
		    if(pData[playerid][pFaction] != 4)
			{
			    RemovePlayerFromVehicle(playerid);
			    new Float:slx, Float:sly, Float:slz;
				GetPlayerPos(playerid, slx, sly, slz);
				SetPlayerPos(playerid, slx, sly, slz);
			    Error(playerid, "You're not SANEW!");
			}
		}
		if(IsPedagangCar(vehicleid))
		{
		    if(pData[playerid][pFaction] != 5)
			{
			    RemovePlayerFromVehicle(playerid);
			    new Float:slx, Float:sly, Float:slz;
				GetPlayerPos(playerid, slx, sly, slz);
				SetPlayerPos(playerid, slx, sly, slz);
			    Error(playerid, "You're not Lounge!");
			}
		}
		if(IsBengkelCar(vehicleid))
		{
		    if(pData[playerid][pFaction] != 7)
			{
			    RemovePlayerFromVehicle(playerid);
			    new Float:slx, Float:sly, Float:slz;
				GetPlayerPos(playerid, slx, sly, slz);
				SetPlayerPos(playerid, slx, sly, slz);
			    Error(playerid, "You're not Mekanik!");
			}
		}				
		foreach(new pv : PVehicles)
		{
			if(vehicleid == pvData[pv][cVeh])
			{
				if(IsABike(vehicleid) && pvData[pv][cLocked] == 1)
				{
					RemovePlayerFromVehicle(playerid);
					new Float:slx, Float:sly, Float:slz;
					GetPlayerPos(playerid, slx, sly, slz);
					SetPlayerPos(playerid, slx, sly, slz);
					Error(playerid, "This bike is locked by owner.");
				}
			}
		}
	}
    if(GetPlayerSpecialAction(playerid) == SPECIAL_ACTION_CUFFED || GetPlayerSpecialAction(playerid) == SPECIAL_ACTION_CARRY || AccountData[playerid][pInjured]) {
        ClearAnimations(playerid);
        return 0;
    }	
	return 1;
}

public OnPlayerText(playerid, text[])
{
	    new msg[144];
	    new pname[MAX_PLAYER_NAME];

	    GetPlayerName(playerid, pname, sizeof pname);
	    format(msg, sizeof msg, "%s says: %s", pname, text);

	    for(new i = 0; i < MAX_PLAYERS; i++)
	    {
	        if(!IsPlayerConnected(i)) continue;
	        if(GetPlayerVirtualWorld(i) != GetPlayerVirtualWorld(playerid)) continue;
	        if(GetPlayerInterior(i) != GetPlayerInterior(playerid)) continue;

	        if(GetPlayerDistanceFromPlayer(playerid, i) <= 20.0)
	        {
	            SendClientMessage(i, 0xFFFFFFFF, msg);
	        }
	}
	
	if(isnull(text)) return 0;
	printf("[CHAT] %s(%d) : %s", pData[playerid][pName], playerid, text);
	
	/*new fmt_str[128];
 	format(fmt_str, sizeof fmt_str, "```%s says: %s```", ReturnName(playerid), text);
  	DCC_SendChannelMessage(g_discord_logs, fmt_str);*/
	
	if(pData[playerid][pSpawned] == 0 && pData[playerid][IsLoggedIn] == false)
	{
	    Error(playerid, "You must be spawned or logged in to use chat.");
	    return 0;
	}
	// AUTO RP
	if(!strcmp(text, "rpgun", true) || !strcmp(text, "gunrp", true))
	{
		SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s take the weapon off the belt and ready to shoot anytime.", ReturnName(playerid));
		return 0;
	}
	if(!strcmp(text, "rpsavegun", true) || !strcmp(text, "savegunrp", true))
	{
		SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s safe a weapon in dueffel bag.", ReturnName(playerid));
		return 0;
	}
	if(!strcmp(text, "rpcrash", true) || !strcmp(text, "crashrp", true))
	{
		SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s shocked after crash.", ReturnName(playerid));
		return 0;
	}
	if(text[0] == '!')
	{
		new tmp[512];
		if(text[1] == ' ')
		{
			format(tmp, sizeof(tmp), "%s", text[2]);
		}
		else
		{
			format(tmp, sizeof(tmp), "%s", text[1]);
		}
		if(pData[playerid][pAdminDuty] == 1)
		{
			if(strlen(tmp) > 64)
			{
				SendNearbyMessage(playerid, 20.0, COLOR_RED, "%s:"WHITE_E" (( %.64s ..", ReturnName(playerid), tmp);
				SendNearbyMessage(playerid, 20.0, COLOR_WHITE, ".. %s ))", tmp[64]);
				return 0;
			}
			else
			{
				SendNearbyMessage(playerid, 20.0, COLOR_RED, "%s:"WHITE_E" (( %s ))", ReturnName(playerid), tmp);
				return 0;
			}
		}
		else
		{
			if(strlen(tmp) > 64)
			{
				SendNearbyMessage(playerid, 20.0, COLOR_WHITE, "%s: (( %.64s ..", ReturnName(playerid), tmp);
				SendNearbyMessage(playerid, 20.0, COLOR_WHITE, ".. %s ))", tmp[64]);
				return 0;
			}
			else
			{
				SendNearbyMessage(playerid, 20.0, COLOR_WHITE, "%s: (( %s ))", ReturnName(playerid), tmp);
				return 0;
			}
		}
	}
	// if(pData[playerid][pCall] != INVALID_PLAYER_ID)
	// {
	// 	if(GetPVarType(playerid, "Caps"))
	// 		UpperToLower(text);
	// 	new lstr[1024], targetid = pData[playerid][pCall];
	// 	format(lstr, sizeof(lstr), "%s [phone]: %s", ReturnName2(playerid), text);
	// 	ProxDetector(10, playerid, lstr, 0xE6E6E6E6, 0xC8C8C8C8, 0xAAAAAAAA, 0x8C8C8C8C, 0x6E6E6E6E);

	// 	new playername[24], rand = RandomEx(1,3);
	// 	format(playername, sizeof(playername), "%s", GetContactNameByNumber(targetid, pData[playerid][pPhone]));
	// 	if (!strcmp(playername, "Unknown", true)) format(playername, sizeof(playername), "%s", (pData[playerid][pGender] == 1) ? ("Male Caller") : ("Female Caller"));
	// 	else format(playername, sizeof(playername), "%s", GetContactNameByNumber(targetid, pData[playerid][pPhone]));
		
	// 	pData[playerid][pPhoneCredit] -= rand;
	// 	SendClientMessageEx(targetid, COLOR_ARWIN, "%s [phone]: %s", playername, text);
	// 	return 0;
	// }
	if(Mobile[playerid] != INVALID_PLAYER_ID)
	{
		// if(Mobile[playerid] == 914)
		// {
		// 	new String[211];
		// 	if(!text[0])
		// 	{
		// 		SendClientMessageEx(playerid, COLOR_ARWIN, "Dispatch: Sorry, I don't understand?");
		// 		return 0;
		// 	}
		// 	format(String, sizeof(String), ""PINK_E"[911] Incident: "YELLOW_E"[ %s ]", text);
		// 	SendFactionMessage(3, COLOR_ARWIN, String);
		// 	format(String, sizeof(String), ""PINK_E"[911] Reporter: "PINK_E"[ "YELLOW_E"%s"PINK_E" ] Ph: [ "YELLOW_E"%d"PINK_E" ]", ReturnName2(playerid), pData[playerid][pPhone]);
		// 	SendFactionMessage(3, COLOR_ARWIN, String);
		// 	SetPlayerSpecialAction(playerid, SPECIAL_ACTION_STOPUSECELLPHONE);
		// 	pData[playerid][pCall] = INVALID_PLAYER_ID;
		// 	Mobile[playerid] = INVALID_PLAYER_ID;
		// 	return 0;
		// }
		// if(Mobile[playerid] == 913)
		// {
		// 	new String[211];
		// 	format(String, sizeof(String), ""BLUE_E"[911] Incident: "YELLOW_E"[ %s ]", text);
		// 	SendFactionMessage(1, COLOR_ARWIN, String);
		// 	format(String, sizeof(String), ""BLUE_E"[911] Reporter: "BLUE_E"[ "YELLOW_E"%s"BLUE_E" ] Ph: [ "YELLOW_E"%d"BLUE_E" ]", ReturnName2(playerid), pData[playerid][pPhone]);
		// 	SendFactionMessage(1, COLOR_ARWIN, String);
		// 	SetPlayerSpecialAction(playerid, SPECIAL_ACTION_STOPUSECELLPHONE);
		// 	pData[playerid][pCall] = INVALID_PLAYER_ID;
		// 	Mobile[playerid] = INVALID_PLAYER_ID;
		// 	return 0;
		// }
		// if(Mobile[playerid] == 12332)
		// {
		// 	new Float:x, Float:y, Float:z;
		// 	GetPlayerPos(playerid, x, y, z);
		// 	foreach(new tx : Player)
		// 	{
		// 		if(pData[tx][pJob] == 1 || pData[tx][pJob2] == 1 && pData[tx][pTaxiDuty] == 1)
		// 		{
		// 			SendClientMessageEx(tx, COLOR_BLUE, "DISPATCH: "WHITE_E"Client ["YELLOW_E"(%d) {00FFFF}%s "WHITE_E"] Last Know position: ["YELLOW_E"%s"WHITE_E"]", playerid, ReturnName2(playerid), GetLocation(x, y, z));
		// 			SendClientMessageEx(tx, COLOR_ARWIN, "NOTE:  Use '/accepttaxi [playerid]' to respond to the call");
		// 		}
		// 		format(pData[playerid][pServiceText], 128, "%s", text);
		// 		SendClientMessageEx(playerid, COLOR_YELLOW, "Thank you. We will alert all taxi driver on duty.");
		// 		SetPlayerSpecialAction(playerid, SPECIAL_ACTION_STOPUSECELLPHONE);
		// 		pData[playerid][pCall] = INVALID_PLAYER_ID;
		// 		Mobile[playerid] = INVALID_PLAYER_ID;
		// 		pData[playerid][pTaxiCall] = 60;
		// 	}
		// 	return 0;
		// }
		// if(Mobile[playerid] == 12333)
		// {
		// 	new Float:x, Float:y, Float:z;
		// 	GetPlayerPos(playerid, x, y, z);
		// 	foreach(new tx : Player)
		// 	{
		// 		if(pData[tx][pJob] == 2 || pData[tx][pJob2] == 2 && pData[tx][pMechDuty] == 1)
		// 		{
		// 			SendClientMessageEx(tx, COLOR_BLUE, "DISPATCH: "WHITE_E"Client ["YELLOW_E"(%d) {00FFFF}%s "WHITE_E"] Last Know position: ["YELLOW_E"%s"WHITE_E"]", playerid, ReturnName2(playerid), GetLocation(x, y, z));
		// 			SendClientMessageEx(tx, COLOR_ARWIN, "NOTE:  Use '/acceptmecha [playerid]' to respond to the call");
		// 		}
		// 		format(pData[playerid][pServiceText], 128, "%s", text);
		// 		SendClientMessageEx(playerid, COLOR_YELLOW, "Thank you. We will alert all mechanic on duty.");	
		// 		pData[playerid][pMechaCall] = 60;
		// 		SetPlayerSpecialAction(playerid, SPECIAL_ACTION_STOPUSECELLPHONE);
		// 		pData[playerid][pCall] = INVALID_PLAYER_ID;
		// 		Mobile[playerid] = INVALID_PLAYER_ID;
		// 	}	
		// 	return 0;
		// }
		// if(Mobile[playerid] == 911)
		// {
		// 	if(!text[0])
		// 	{
		// 		SendClientMessageEx(playerid, COLOR_ARWIN, "EMERGENCY: "WHITE_E"Sorry, I don't understand - police or paramedic?");
		// 		return 0;
		// 	}
		// 	else if (strcmp("police", text, true) == 0)
		// 	{
		// 		SendClientMessageEx(playerid, COLOR_ARWIN, "EMERGENCY: "WHITE_E"I am patching you to San Andreas Police Department headquarters, please hold...");
		// 		Mobile[playerid] = 913;
		// 		SendClientMessageEx(playerid, COLOR_ARWIN, "Police HQ: "WHITE_E"Please give me a short description of the crime.");
		// 		return 0;
		// 	}
		// 	else if (strcmp("paramedic", text, true) == 0)
		// 	{
		// 		SendClientMessageEx(playerid, COLOR_ARWIN, "EMERGENCY: "WHITE_E"I am patching you to San Andreas Medical Department headquarters, please hold...");
		// 		Mobile[playerid] = 914;
		// 		SendClientMessageEx(playerid, COLOR_ARWIN, "Dispatch: "WHITE_E"Please give me a short description of the incident.");
		// 		return 0;
		// 	}
		// 	else
		// 	{
		// 		SendClientMessageEx(playerid, COLOR_ARWIN, "EMERGENCY: "WHITE_E"Sorry, I don't understand - police or paramedic?");
		// 		return 0;
		// 	}
		// }
		// if(Mobile[playerid] == 111)
		// {
		// 	if(!text[0])
		// 	{
		// 		SendClientMessageEx(playerid, COLOR_ARWIN, "EMERGENCY: "WHITE_E"Sorry, I don't understand - taxi or mechanic?");
		// 		return 0;
		// 	}
		// 	else if (strcmp("taxi", text, true) == 0)
		// 	{
		// 		SendClientMessageEx(playerid, COLOR_ARWIN, "TAXI: "WHITE_E"I am patching you to taxi headquarters, please hold...");
		// 		Mobile[playerid] = 12332;
		// 		SendClientMessageEx(playerid, COLOR_ARWIN, "TAXI: "WHITE_E"Please give me you location.");
		// 		return 0;
		// 	}
		// 	else if (strcmp("mechanic", text, true) == 0)
		// 	{
		// 		SendClientMessageEx(playerid, COLOR_ARWIN, "MECHANIC: "WHITE_E"I am patching you to mechanic headquarters, please hold...");
		// 		Mobile[playerid] = 12333;
		// 		SendClientMessageEx(playerid, COLOR_ARWIN, "MECHANIC: "WHITE_E"Please give me you location.");
		// 		return 0;
		// 	}
		// 	else
		// 	{
		// 		SendClientMessageEx(playerid, COLOR_ARWIN, "EMERGENCY: "WHITE_E"Sorry, I don't understand - taxi or mechanic?");
		// 		return 0;
		// 	}
		// }
	}	
	else
	{
		// Anti-Caps
		if(GetPVarType(playerid, "Caps"))
			UpperToLower(text);
		new lstr[1024];
		if(!IsPlayerInRangeOfPoint(playerid, 50, 2184.32, -1023.32, 1018.68))
		{
			if(pData[playerid][pAdminDuty] == 1)
			{
				if(strlen(text) > 124)
				{
					SendNearbyMessage(playerid, 20.0, COLOR_RED, "%s :"WHITE_E" (( %.64s ))", GetRPName(playerid), text);
		            SendNearbyMessage(playerid, 20.0, COLOR_WHITE, "%s", text[124]);
		            return 0;
				}
				else
		        {
		            SendNearbyMessage(playerid, 20.0, COLOR_RED, "%s :"WHITE_E" (( %s ))", GetRPName(playerid), text);
		            return 0;
		        } 				
			}				
			new dc[128];
			format(dc, sizeof(dc),  "```1n[CHAT] %s: %s```", ReturnName(playerid), text);
			SendDiscordMessage(2, dc);					
		}
		else if(IsPlayerInRangeOfPoint(playerid, 50, 2184.32, -1023.32, 1018.68))
		{
			if(pData[playerid][pAdmin] < 1)
			{
				format(lstr, sizeof(lstr), "[OOC ZONE] %s: (( %s ))", GetRPName(playerid), text);
				ProxDetector(40, playerid, lstr, 0xE6E6E6E6, 0xC8C8C8C8, 0xAAAAAAAA, 0x8C8C8C8C, 0x6E6E6E6E);
			}
			else if(pData[playerid][pAdmin] > 1)
			{
				format(lstr, sizeof(lstr), "[OOC ZONE] %s: %s", pData[playerid][pAdminname], text);
				ProxDetector(40, playerid, lstr, 0xE6E6E6E6, 0xC8C8C8C8, 0xAAAAAAAA, 0x8C8C8C8C, 0x6E6E6E6E);
			}
		}		
	   return 0;
	}
	return 1;
}

public OnPlayerCommandPerformed(playerid, cmd[], params[], result, flags)
{
    if (result == -1)
    {
        Error(playerid, "Unknown Command! Gunakan /help untuk info lanjut.");
        return 0;
    }
	printf("[CMD]: %s(%d) menggunakan CMD '%s' (%s)", pData[playerid][pName], playerid, cmd, params);
	new dc[128];
	format(dc, sizeof(dc),  "```\n[CMD] %s: [%s] [%s]", GetRPName(playerid), cmd);
	SendDiscordMessage(1, dc);
    return 1;
}

public OnPlayerCommandReceived(playerid, cmd[], params[], flags)
{
	return 1;
}

public OnPlayerConnect(playerid)
{
	OnIntroCamera(playerid);
    foreach(new i : Player)
    {
        if (AccountData[i][pUCP][0] != EOS) 
        {
            if (!strcmp(AccountData[i][pUCP], ReturnName(playerid)) && i != playerid) {
                Info(playerid, "Someone is logging in using the same UCP.");
                KickEx(playerid);
                return 1;
            }
        }
    }	

    takingselfie[playerid] = 0;
	new country[MAX_COUNTRY_LENGTH], city[MAX_CITY_LENGTH];
	g_MysqlRaceCheck[playerid]++;
	AntiBHOP[playerid] = 0;
	ToggleCall[playerid] = 0;
	DetikCall[playerid] = 0;
	MenitCall[playerid] = 0;
	JamCall[playerid] = 0;		
	pData[playerid][pFillStatus] = 0;
	pData[playerid][pSpawned] = 0;
	ResetVariables(playerid);
	CreatePlayerTextDraws(playerid);
	CreatePlayerInv(playerid);
	CreatePhoneDay(playerid);
	RemoveMapping(playerid);
	CasinoPullLoad(playerid);
	ResetPlayerWeapons(playerid);
	CreateTextdrawInventoryKnn(playerid);
	CreateTdRob(playerid);
	
	//Clothes New
    AccountData[playerid][pOnSelectPakaian] = 0;
    AccountData[playerid][pOnSelectTopi] = 0;
    AccountData[playerid][pOnSelectKacamata] = 0;
    AccountData[playerid][pOnSelectAksesoris] = 0;
    AccountData[playerid][pOnSelectTas] = 0;	

    AccountData[playerid][pSelectItem] = 0;
    
	for (new i = 0; i != MAX_INVENTORY; i ++)
	{
	    InventoryData[playerid][i][invExists] = false;
	    InventoryData[playerid][i][invModel] = 0;
	    InventoryData[playerid][i][invQuantity] = 0;
	}
	for (new ai = 0; ai != MAX_WAREHOUSE_STORAGE; ai ++)
	{
		WareHouse[playerid][ai][cItemExists] = false;
		WareHouse[playerid][ai][cItemModel] = 0;
		WareHouse[playerid][ai][cItemQuantity] = 0;
	}

	forex(i, MAX_PLAYER_INVOICES)
	{
	    InvoiceData[playerid][i][invoiceID] = 0;
		InvoiceData[playerid][i][invoiceExists] = false;
		InvoiceData[playerid][i][invoiceFee] = 0;
	}

	forex(x, MAX_PHONECONTACTS)
	{
		PhoneContacts[playerid][x][ContactName][0] = EOS;
		PhoneContacts[playerid][x][ContactNumber] = 0;
		PhoneContacts[playerid][x][cID] = 0;
	}
	
    if(IsValidDynamic3DTextLabel(TagKeluar[playerid]))
  		DestroyDynamic3DTextLabel(TagKeluar[playerid]);

	GetPlayerName(playerid, pData[playerid][pUCP], MAX_PLAYER_NAME);
	GetPlayerIp(playerid, pData[playerid][pIP], 16);
	OnIntroCamera(playerid);
	
	GetPlayerCountry(playerid, country, MAX_COUNTRY_LENGTH);
	GetPlayerCity(playerid, city, MAX_CITY_LENGTH);
	
	SetTimerEx("SafeLogin", 1000, 0, "i", playerid);

	new query[103];
	mysql_format(g_SQL, query, sizeof query, "SELECT * FROM `playerucp` WHERE `ucp` = '%e' LIMIT 1", pData[playerid][pUCP]);
	mysql_pquery(g_SQL, query, "OnPlayerDataLoaded", "dd", playerid, g_MysqlRaceCheck[playerid]);

	SetPlayerColor(playerid, COLOR_WHITE);
	
	foreach(new ii : Player)
	{
		if(pData[ii][pTogLog] == 0)
		{
			SendClientMessageEx(ii, COLOR_WHITE, "Login In Game{2c3e50} %s", pData[playerid][pUCP]);
		}
	}

	pData[playerid][activitybar] = CreatePlayerProgressBar(playerid, 273.500000, 157.333541, 88.000000, 8.000000, 5930683, 100, 0);
	
    if(pData[playerid][pHead] < 0) return pData[playerid][pHead] = 20;

    if(pData[playerid][pPerut] < 0) return pData[playerid][pPerut] = 20;

    if(pData[playerid][pRFoot] < 0) return pData[playerid][pRFoot] = 20;

    if(pData[playerid][pLFoot] < 0) return pData[playerid][pLFoot] = 20;

    if(pData[playerid][pLHand] < 0) return pData[playerid][pLHand] = 20;
   
    if(pData[playerid][pRHand] < 0) return pData[playerid][pRHand] = 20;
	PlayAudioStreamForPlayer(playerid, "http://j.top4top.io/m_35843v47r0.mp3");

    playerBombomCar[playerid] = INVALID_VEHICLE_ID;
    bombomCarTimer[playerid] = 0;
	bombomCarTimerEnd[playerid] = 0;
	bombomCarTimerValue[playerid] = 0;

    CreatePickup(1239, 23, 379.72,-2020.67,7.83);
    CreateDynamic3DTextLabel("Bombomcar\n{FFFFFF}Gunakan {00FFCD}/startbombomcar & /stopbombomcar", -1, 379.72, -2020.67, 7.83, 15);
    
	InfoText[playerid][0] = CreatePlayerTextDraw(playerid, 338.000, 371.000, "Mohon tetap diwarung~n~selama 10 menit 20 detik");
    PlayerTextDrawLetterSize(playerid, InfoText[playerid][0], 0.300, 1.500);
    PlayerTextDrawAlignment(playerid, InfoText[playerid][0], 2);
    PlayerTextDrawColor(playerid, InfoText[playerid][0], -1);
    PlayerTextDrawSetShadow(playerid, InfoText[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, InfoText[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, InfoText[playerid][0], 150);
    PlayerTextDrawFont(playerid, InfoText[playerid][0], 1);
    PlayerTextDrawSetProportional(playerid, InfoText[playerid][0], 1);
	return 1;
}

function WaktuKeluar(playerid)
{
 	if(IsValidDynamic3DTextLabel(TagKeluar[playerid]))
  		DestroyDynamic3DTextLabel(TagKeluar[playerid]);
}

public OnPlayerDisconnect(playerid, reason)
{
    if(playerBombomCar[playerid] != INVALID_VEHICLE_ID)
    {
        DestroyVehicle(playerBombomCar[playerid]);
        playerBombomCar[playerid] = INVALID_VEHICLE_ID;
    }
	if(bombomCarTimer[playerid] != 0)
    {
        KillTimer(bombomCarTimer[playerid]);
        bombomCarTimer[playerid] = 0;
    }
	if(bombomCarTimerEnd[playerid] != 0)
    {
        KillTimer(bombomCarTimerEnd[playerid]);
        bombomCarTimerEnd[playerid] = 0;
    }
    return 1;
}

public OnPlayerSpawn(playerid)
{    
	if(PlayerSpawn[playerid] == 1)
	{
		StopAudioStreamForPlayer(playerid);
		SetPlayerInterior(playerid, pData[playerid][pInt]);
		SetPlayerVirtualWorld(playerid, pData[playerid][pWorld]);
		SetPlayerPos(playerid, pData[playerid][pPosX], pData[playerid][pPosY], pData[playerid][pPosZ]);
		SetPlayerFacingAngle(playerid, pData[playerid][pPosA]);
		SetCameraBehindPlayer(playerid);
		TogglePlayerControllable(playerid, 0);
		SetPlayerSpawn(playerid);
		AccountData[playerid][pApplyAnimation] = false;
		
		SetPlayerSkillLevel(playerid, WEAPON_COLT45, 1);
		SetPlayerSkillLevel(playerid, WEAPON_SILENCED, 1);
		SetPlayerSkillLevel(playerid, WEAPON_DEAGLE, 1);
		SetPlayerSkillLevel(playerid, WEAPON_SHOTGUN, 1);
		SetPlayerSkillLevel(playerid, WEAPON_SAWEDOFF, 1);
		SetPlayerSkillLevel(playerid, WEAPON_SHOTGSPA, 1);
		SetPlayerSkillLevel(playerid, WEAPON_UZI, 1);
		SetPlayerSkillLevel(playerid, WEAPON_MP5, 1);
		SetPlayerSkillLevel(playerid, WEAPON_AK47, 1);
		SetPlayerSkillLevel(playerid, WEAPON_M4, 1);
		SetPlayerSkillLevel(playerid, WEAPON_TEC9, 1);
		SetPlayerSkillLevel(playerid, WEAPON_RIFLE, 1);
		SetPlayerSkillLevel(playerid, WEAPON_SNIPER, 1);
	}	
	else
	{
		if(PlayerChar[playerid][PlayerSelect[playerid]][0] != EOS)
		{
			SetPlayerSkin(playerid, CharSkin[playerid][PlayerSelect[playerid]]);
		}
		else
		{
			new randomskin = RandomEx(1, 255);
			SetPlayerSkin(playerid, randomskin);
		}
		SetPlayerVirtualWorld(playerid, playerid);

		SetPlayerPos(playerid, -1078.3149,660.6628,20.0922+0.1);
		SetPlayerFacingAngle(playerid, 271.3737);
		ApplyAnimation(playerid, "Attractors", "Stepsit_in", 4.0, 0, 0, 0, 1, 0, 1);
		TogglePlayerControllable(playerid, 0);

		SetPlayerCameraPos(playerid,-1073.770874,658.556457,20.812250);
		SetPlayerCameraLookAt(playerid,-1078.701293,660.316406,20.092241);
	}	
	return 1;
}

SetPlayerSpawn(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		if(pData[playerid][pGender] == 0)
		{
			SetPlayerPos(playerid, -1078.3149,660.6628,20.0922+0.1);
			SetPlayerFacingAngle(playerid, 271.3737);
			ApplyAnimation(playerid, "Attractors", "Stepsit_in", 4.0, 0, 0, 0, 1, 0, 1);	
			SetPlayerCameraPos(playerid,-1073.770874,658.556457,20.812250);
			SetPlayerCameraLookAt(playerid,-1078.701293,660.316406,20.092241);			
			TogglePlayerControllable(playerid,0);
			SetPlayerHealth(playerid, 100.0);
			SetPlayerArmour(playerid, 0.0);
			// SetPlayerPos(playerid, 1716.1129, -1880.0715, -10.0);
			// OnIntroCamera(playerid);
			SetPlayerVirtualWorld(playerid, 0);
		}
		else
		{
			SetPlayerFightingStyle(playerid, pData[playerid][FightStyle]);
			SetPlayerColor(playerid, COLOR_WHITE);
			SetPlayerSkin(playerid, pData[playerid][pSkin]);
			if(pData[playerid][pOnDuty] >= 1)
			{
				SetPlayerSkin(playerid, pData[playerid][pFacSkin]);
				SetFactionColor(playerid);
			}
			if(pData[playerid][pAdminDuty] && !pData[playerid][pAhide])
			{
				SetPlayerColor(playerid, COLOR_RED);
			}
			SetTimerEx("SpawnTimer", 6000, false, "i", playerid);
			pData[playerid][LoginTimer] = 0;
			StopAudioStreamForPlayer(playerid);
		}
	}
}

Function:SpawnTimer(playerid)
{
	if(pData[playerid][pPosX] == 0.0 || pData[playerid][pPosY] == 0.0 || pData[playerid][pPosZ] == 0.0)
	{
	    Servers(playerid, "Your spawn position is bug, so you're will be spawned");
	    pData[playerid][pHealth] = 100;
	    pData[playerid][pInjured] = 0;
	    // SetPlayerPos(playerid, DEFAULT_POS_X, DEFAULT_POS_Y, DEFAULT_POS_Z);
		//SetSpawnInfo(playerid, 0, pData[playerid][pSkin], DEFAULT_POS_X, DEFAULT_POS_Y, DEFAULT_POS_Z, 0.0, 0, 0, 0, 0, 0, 0);
		//SpawnPlayer(playerid);
	}
    for(new i = 0; i < 6; i++)
    {
        PlayerTextDrawShow(playerid, InformasiPlayer[playerid][i]);
    }
    for(new ai = 0; ai < 4; ai++)
    {
        PlayerTextDrawShow(playerid, MoneyDisplay[playerid][ai]);
    }    
	forex(i, 2) 
	{
		TextDrawShowForPlayer(playerid, NameServer[i]);
	}	
    if(AccountData[playerid][pHBEMode] == 1 || IsPlayerConnected(playerid))
    {    
    	ShowHbeAll(playerid);	
    }	
	ResetPlayerMoney(playerid);
	SetPlayerScore(playerid, pData[playerid][pLevel]);
	SetPlayerHealth(playerid, pData[playerid][pHealth]);
	SetPlayerArmour(playerid, pData[playerid][pArmour]);
	pData[playerid][pShowHbe] = 1;
	SetCameraBehindPlayer(playerid);
	SetWeapons(playerid);
	// Aksesoris
	MySQL_LoadPlayerToys(playerid);
	AttachPlayerToys(playerid);

	if(pData[playerid][pHoldWeapon] > 0)
	{
		HoldWeapon(playerid, pData[playerid][pHoldWeapon]);
	}

	if(pData[playerid][pJailTime] > 0)
	{
		JailPlayer(playerid); 
	}
	if(pData[playerid][pArrestTime] > 0)
	{
		SetPlayerArrest(playerid, pData[playerid][pArrest]);
	}
	for(new i = 0; i < MAX_PLAYERS; i++)
	{
		if(pData[i][pTogIDW])
		{
            new name[MAX_PLAYERS + 1];
            new str[400];
            new Float: health, Float: armour;
            GetPlayerHealth(playerid, health), GetPlayerArmour(playerid, armour);

            if(AccountData[playerid][pMaskOn]) format(name, sizeof(name), "Stranger #%d\nH:["RED_E"%.1f"WHITE_E"] A:["BLUE_E"%.1f"WHITE_E"]", AccountData[playerid][pMaskID], health, armour);
            else format(name, sizeof(name), "%s", ReturnName(i));

			format(str, sizeof(str), ""WHITE"%s [%d]", name, playerid);
			if(NameTag[i][playerid] == PlayerText3D:-1) NameTag[i][playerid] = CreatePlayer3DTextLabel(i, str, X11_WHITE, 0.0, 0.0, 0.1, 10.0, playerid, INVALID_VEHICLE_ID, true);
		}
	}	
	if(AccountData[playerid][pJailTime] > 0 && IsPlayerInEvent(playerid))
	{
	    if (AccountData[playerid][pJail]) JailPlayer(playerid);

		ShowDiplay(playerid, "Jail", sprintf("Kamu memiliki ~b~%d detik~w~ waktu penjara yang tersisa.", AccountData[playerid][pJailTime]), 4);

	}
	else if(AccountData[playerid][pArrestTime] > 0 && IsPlayerInEvent(playerid))
	{
	    if (AccountData[playerid][pArrest]) SetPlayerArrest(playerid, pData[playerid][pArrest]);

		ShowDiplay(playerid, "Arrest", sprintf("Kamu memiliki ~b~%d detik~w~ waktu penjara yang tersisa.", AccountData[playerid][pArrestTime]), 4);

	}

	if(AccountData[playerid][pInjured] == 0)
	{			
		TogglePlayerControllable(playerid, 1);		
	}

	if(AccountData[playerid][pDead])
	{
		AccountData[playerid][pInjured] = false;
		AccountData[playerid][pDead] = false;
		AccountData[playerid][pSick] = 0;

		SetPlayerInterior(playerid, 1);
		SetPlayerVirtualWorld(playerid, 0);

		SetHealth(playerid, 100);
		SetPlayerPos(playerid, 1188.4214,-1325.1461,13.5672);
		SetPlayerFacingAngle(playerid, 288.2371);
		SetCameraBehindPlayer(playerid);
		ResetWeapons(playerid);
		TogglePlayerControllable(playerid, true);
		ShowInjuredTextDraw(playerid, false);

		SendCustomMessage(playerid, "Hospital", "Kamu telah dihidupkan kembali di rumah sakit "LIGHT_BLUE"Los Santos "WHITE"dan dikenakan biaya $500");
		TakeMoney(playerid, 500);
		Damage_Reset(playerid);
	}
	else if (!AccountData[playerid][pDead])
	{
		SetPlayerVirtualWorld(playerid, AccountData[playerid][pWorld]);
		SetPlayerInterior(playerid, AccountData[playerid][pInt]);
		SetWeapons(playerid);

		SetPlayerArmedWeapon(playerid, WEAPON_FIST);

		if(AccountData[playerid][pInjured] && AccountData[playerid][pJailTime] < 1)
		{
			SetPlayerPos(playerid, pData[playerid][pPosX], pData[playerid][pPosY], pData[playerid][pPosZ]);
			AccountData[playerid][pInjured] = true;
			SetHealth(playerid, 100);
			AccountData[playerid][pInjuredTime] = 1200;
			AccountData[playerid][pSick] = 0;
			ShowInjuredTextDraw(playerid, true);
			TogglePlayerControllable(playerid, 0);
			SetTimerEx("DeathAnimShow", 300, false, "d", playerid);  
			callcmd::teriak(playerid, "");			
		}

		if(AccountData[playerid][pAdminDuty] && !AccountData[playerid][pAhide])
			SetPlayerColor(playerid, COLOR_RED);
	}
	return 1;
}



public OnPlayerModelSelection(playerid, response, listid, modelid)
{
	///Bisnis buy skin clothes
	if(listid == VIPMaleSkins)
    {
		if(response)
		{
			pData[playerid][pSkin] = modelid;
			SetPlayerSkin(playerid, modelid);
            SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s telah mengganti skin ID %d.", ReturnName(playerid), modelid);
			Info(playerid, "Anda telah mengganti skin menjadi ID %d", modelid);
		}
		else return Servers(playerid, "Canceled buy skin");
    }
	if(listid == VIPFemaleSkins)
    {
		if(response)
		{
			pData[playerid][pSkin] = modelid;
			SetPlayerSkin(playerid, modelid);
            SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s Buy Dress skin ID %d.", ReturnName(playerid), modelid);
			Info(playerid, "Anda telah mengganti skin menjadi ID %d", modelid);
		}
		else return Servers(playerid, "Canceled buy skin");
    }
	return 1;
}

public OnPlayerClickPlayer(playerid, clickedplayerid, source)
{
	if(pData[playerid][pAdmin] > 0)
	{
		SetPVarInt(playerid, "Tabinfo", clickedplayerid);
		ShowPlayerDialog(playerid, DIALOG_ADMINTAB, DIALOG_STYLE_LIST, "Nexus - Admin Panel", "Cek Stats\nCek Items\nKick\nSpec\nGoto\nGethere", "Select", "Cancel");
	}
	return 1;
}


public OnPlayerClickMap(playerid, Float:fX, Float:fY, Float:fZ)
{
    if (pData[playerid][pAdmin] >= 1 && AccountData[playerid][pAdminDuty] == 1)
    {
        new vehicleid = GetPlayerVehicleID(playerid);
        if(vehicleid > 0 && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
        {
                SetVehiclePos(vehicleid, fX, fY, fZ+10);
        }
        else
        {
                SetPlayerPosFindZ(playerid, fX, fY, 999.0);
                SetPlayerVirtualWorld(playerid, 0);
                SetPlayerInterior(playerid, 0);
        }
    }
	if(IsPlayerInAnyVehicle(playerid))
	{
		foreach(new i : Player)
		{
			if(GetPlayerState(i) == PLAYER_STATE_DRIVER && GetPlayerVehicleID(i) == GetPlayerVehicleID(playerid))
			{
				if(pData[i][pTaxiDuty] == 1)
				{
					SetPlayerRaceCheckpoint(i, 1, fX, fY, fZ, 0, 0, 0, 2.0);
					SendClientMessageEx(i, COLOR_ARWIN, "TAXI: "WHITE_E"Passenger has marked drop off location");
					return 1;
				}
			}
		}
	}    
    return 1;
}

public OnPlayerDeath(playerid, killerid, reason)
{
	DeletePVar(playerid, "UsingSprunk");
	pData[playerid][CarryProduct] = 0;
	
	KillTimer(pData[playerid][pActivity]);
	KillTimer(pData[playerid][pMechanic]);
	KillTimer(pData[playerid][pProducting]);
	KillTimer(pData[playerid][pCooking]);
	HidePlayerProgressBar(playerid, pData[playerid][activitybar]);
	PlayerTextDrawHide(playerid, ActiveTD[playerid]);
	pData[playerid][pMechVeh] = INVALID_VEHICLE_ID;
	pData[playerid][pActivityTime] = 0;
	ToggleCall[playerid] = 0;
	DetikCall[playerid] = 0;
	MenitCall[playerid] = 0;
	JamCall[playerid] = 0;


	//event
	eventJoin[playerid] = 0;
	eventTeams[playerid] = 0;	

	pData[playerid][pMechDuty] = 0;
	pData[playerid][pTaxiDuty] = 0;
	pData[playerid][pMission] = -1;
	
	if(IsValidDynamic3DTextLabel(pData[playerid][pMaskLabel]))
	{
		DestroyDynamic3DTextLabel(pData[playerid][pMaskLabel]);
		pData[playerid][pMaskLabel] = Text3D:INVALID_3DTEXT_ID;
	}

	pData[playerid][pSideJob] = 0;
	DisablePlayerCheckpoint(playerid);
	DisablePlayerRaceCheckpoint(playerid);
	SetPlayerColor(playerid, COLOR_WHITE);
	RemovePlayerAttachedObject(playerid, 9);
	GetPlayerPos(playerid, pData[playerid][pPosX], pData[playerid][pPosY], pData[playerid][pPosZ]);
	foreach(new ii : Player)
    {
        if(pData[ii][pAdmin] > 0)
        {
            SendDeathMessageToPlayer(ii, killerid, playerid, reason);
        }
    }     		
	return 1;
}

public OnPlayerEditAttachedObject(playerid, response, index, modelid, boneid, Float:fOffsetX, Float:fOffsetY, Float:fOffsetZ, Float:fRotX, Float:fRotY, Float:fRotZ,Float:fScaleX, Float:fScaleY, Float:fScaleZ)
{
	new weaponid = EditingWeapon[playerid];
    if(weaponid)
    {
        if(response == 1)
        {
            new enum_index = weaponid - 22, weaponname[18], string[340];
 
            GetWeaponName(weaponid, weaponname, sizeof(weaponname));
           
            WeaponSettings[playerid][enum_index][Position][0] = fOffsetX;
            WeaponSettings[playerid][enum_index][Position][1] = fOffsetY;
            WeaponSettings[playerid][enum_index][Position][2] = fOffsetZ;
            WeaponSettings[playerid][enum_index][Position][3] = fRotX;
            WeaponSettings[playerid][enum_index][Position][4] = fRotY;
            WeaponSettings[playerid][enum_index][Position][5] = fRotZ;
 
            RemovePlayerAttachedObject(playerid, GetWeaponObjectSlot(weaponid));
            SetPlayerAttachedObject(playerid, GetWeaponObjectSlot(weaponid), GetWeaponModel(weaponid), WeaponSettings[playerid][enum_index][Bone], fOffsetX, fOffsetY, fOffsetZ, fRotX, fRotY, fRotZ, 1.0, 1.0, 1.0);
 
            SendCustomMessage(playerid, "Weapon", "Attachment weapon {FF0000}%s {FFFFFF}berhasil diupdate.", weaponname);
           
            mysql_format(g_SQL, string, sizeof(string), "INSERT INTO weaponsettings (Owner, WeaponID, PosX, PosY, PosZ, RotX, RotY, RotZ) VALUES ('%d', %d, %.3f, %.3f, %.3f, %.3f, %.3f, %.3f) ON DUPLICATE KEY UPDATE PosX = VALUES(PosX), PosY = VALUES(PosY), PosZ = VALUES(PosZ), RotX = VALUES(RotX), RotY = VALUES(RotY), RotZ = VALUES(RotZ)", pData[playerid][pID], weaponid, fOffsetX, fOffsetY, fOffsetZ, fRotX, fRotY, fRotZ);
            mysql_tquery(g_SQL, string);
        }
		else if(response == 0)
		{
			new enum_index = weaponid - 22;
			SetPlayerAttachedObject(playerid, GetWeaponObjectSlot(weaponid), GetWeaponModel(weaponid), WeaponSettings[playerid][enum_index][Bone], fOffsetX, fOffsetY, fOffsetZ, fRotX, fRotY, fRotZ, 1.0, 1.0, 1.0);
		}
        EditingWeapon[playerid] = 0;
		return 1;
    }
    //clothes new
    else
    {
        if(response == 1)
        {
            SuccesMsg(playerid, "Posisi Fashion berhasil di update");
            PlayerToys[playerid][index][toy_x] = fOffsetX;
            PlayerToys[playerid][index][toy_y] = fOffsetY;
            PlayerToys[playerid][index][toy_z] = fOffsetZ;
            PlayerToys[playerid][index][toy_rx] = fRotX;
            PlayerToys[playerid][index][toy_ry] = fRotY;
            PlayerToys[playerid][index][toy_rz] = fRotZ;
            PlayerToys[playerid][index][toy_sx] = fScaleX;
            PlayerToys[playerid][index][toy_sy] = fScaleY;
            PlayerToys[playerid][index][toy_sz] = fScaleZ;
            
            MySQL_SavePlayerToys(playerid);
        }
        // else if(response == 0)
        // {
        //     SuccesMsg(playerid, "Posisi Fashion berhasil di batalkan");
            
        //     SetPlayerAttachedObject(playerid,
        //         index,
        //         modelid,
        //         boneid,
        //         PlayerToys[playerid][index][toy_x],
        //         PlayerToys[playerid][index][toy_y],
        //         PlayerToys[playerid][index][toy_z],
        //         PlayerToys[playerid][index][toy_rx],
        //         PlayerToys[playerid][index][toy_ry],
        //         PlayerToys[playerid][index][toy_rz],
        //         PlayerToys[playerid][index][toy_sx],
        //         PlayerToys[playerid][index][toy_sy],
        //         PlayerToys[playerid][index][toy_sz]);
        // }
    }    
	return 1;
}

public OnPlayerEditDynamicObject(playerid, STREAMER_TAG_OBJECT: objectid, response, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz)
{
	if(EditingnsbID[playerid] != -1 && Iter_Contains(NSboards, EditingnsbID[playerid]))
	{
	    if(response == EDIT_RESPONSE_FINAL)
	    {
	        new id = EditingnsbID[playerid];
	        NSBData[id][FNSboard][0] = x;
	        NSBData[id][FNSboard][1] = y;
	        NSBData[id][FNSboard][2] = z;
	        NSBData[id][FNSboard][3] = rx;
	        NSBData[id][FNSboard][4] = ry;
	        NSBData[id][FNSboard][5] = rz;

	        SetDynamicObjectPos(objectid, NSBData[id][FNSboard][0], NSBData[id][FNSboard][1], NSBData[id][FNSboard][2]);
	        SetDynamicObjectRot(objectid, NSBData[id][FNSboard][3], NSBData[id][FNSboard][4], NSBData[id][FNSboard][5]);

		    stmt_bind_value(UpdateNSboard, 0, DB::TYPE_FLOAT, NSBData[id][FNSboard][0]);
		    stmt_bind_value(UpdateNSboard, 1, DB::TYPE_FLOAT, NSBData[id][FNSboard][1]);
		    stmt_bind_value(UpdateNSboard, 2, DB::TYPE_FLOAT, NSBData[id][FNSboard][2]);
		    stmt_bind_value(UpdateNSboard, 3, DB::TYPE_FLOAT, NSBData[id][FNSboard][3]);
		    stmt_bind_value(UpdateNSboard, 4, DB::TYPE_FLOAT, NSBData[id][FNSboard][4]);
		    stmt_bind_value(UpdateNSboard, 5, DB::TYPE_FLOAT, NSBData[id][FNSboard][5]);
		    stmt_bind_value(UpdateNSboard, 6, DB::TYPE_INTEGER, id);
			stmt_execute(UpdateNSboard);

	        EditingnsbID[playerid] = -1;
	    }

	    if(response == EDIT_RESPONSE_CANCEL)
	    {
	        new id = EditingnsbID[playerid];
	        SetDynamicObjectPos(objectid, NSBData[id][FNSboard][0], NSBData[id][FNSboard][1], NSBData[id][FNSboard][2]);
	        SetDynamicObjectRot(objectid, NSBData[id][FNSboard][3], NSBData[id][FNSboard][4], NSBData[id][FNSboard][5]);
	        EditingnsbID[playerid] = -1;
	    }
	}
	if(pData[playerid][EditingPhone] != -1 && Iter_Contains(CallPhone, pData[playerid][EditingPhone]))
	{
		if(response == EDIT_RESPONSE_FINAL)
		{
			new oid = pData[playerid][EditingPhone];
			CallPhone[oid][ccPosX] = x; 
		 	CallPhone[oid][ccPosY] = y;
		 	CallPhone[oid][ccPosZ] = z;
		 	CallPhone[oid][ccPosRX] = rx; 
		 	CallPhone[oid][ccPosRY] = ry;
		 	CallPhone[oid][ccPosRZ] = rz;

		 	SetDynamicObjectPos(objectid, CallPhone[oid][ccPosX], CallPhone[oid][ccPosY], CallPhone[oid][ccPosZ]);
		 	SetDynamicObjectRot(objectid, CallPhone[oid][ccPosRX], CallPhone[oid][ccPosRY], CallPhone[oid][ccPosRZ]);

		 	Streamer_SetFloatData(STREAMER_TYPE_3D_TEXT_LABEL, CallPhone[oid][ccLabel], E_STREAMER_X, CallPhone[oid][ccPosX]);
			Streamer_SetFloatData(STREAMER_TYPE_3D_TEXT_LABEL, CallPhone[oid][ccLabel], E_STREAMER_Y, CallPhone[oid][ccPosY]);
			Streamer_SetFloatData(STREAMER_TYPE_3D_TEXT_LABEL, CallPhone[oid][ccLabel], E_STREAMER_Z, CallPhone[oid][ccPosZ]);

			Streamer_SetFloatData(STREAMER_TYPE_PICKUP, CallPhone[oid][ccPickup], E_STREAMER_X, CallPhone[oid][ccPosX]);
			Streamer_SetFloatData(STREAMER_TYPE_PICKUP, CallPhone[oid][ccPickup], E_STREAMER_Y, CallPhone[oid][ccPosY]+0.2);
			Streamer_SetFloatData(STREAMER_TYPE_PICKUP, CallPhone[oid][ccPickup], E_STREAMER_Z, CallPhone[oid][ccPosZ]);

		    Save_Payphone(oid);
	        pData[playerid][EditingPhone] = -1;
		}

		if(response == EDIT_RESPONSE_CANCEL)
		{
			new oid = pData[playerid][EditingPhone];
	        SetDynamicObjectPos(objectid, CallPhone[oid][ccPosX], CallPhone[oid][ccPosY], CallPhone[oid][ccPosZ]);
		 	SetDynamicObjectRot(objectid, CallPhone[oid][ccPosRX], CallPhone[oid][ccPosRY], CallPhone[oid][ccPosRZ]);
	        pData[playerid][EditingPhone] = -1;
		}
	}
	if(pData[playerid][EditingSPEEDCAM] != -1 && Iter_Contains(Speedcam, pData[playerid][EditingSPEEDCAM]))
	{
		if(response == EDIT_RESPONSE_FINAL)
	    {
	        new camid = pData[playerid][EditingSPEEDCAM];
	        camData[camid][camX] = x;
	        camData[camid][camY] = y;
	        camData[camid][camZ] = z;
	        camData[camid][camRX] = rx;
	        camData[camid][camRY] = ry;
	        camData[camid][camRZ] = rz;

	        SetDynamicObjectPos(objectid, camData[camid][camX], camData[camid][camY], camData[camid][camZ]);
	        SetDynamicObjectRot(objectid, camData[camid][camRX], camData[camid][camRY], camData[camid][camRZ]);

			Streamer_SetFloatData(STREAMER_TYPE_3D_TEXT_LABEL, camData[camid][camLabel], E_STREAMER_X, camData[camid][camX]);
			Streamer_SetFloatData(STREAMER_TYPE_3D_TEXT_LABEL, camData[camid][camLabel], E_STREAMER_Y, camData[camid][camY]);
			Streamer_SetFloatData(STREAMER_TYPE_3D_TEXT_LABEL, camData[camid][camLabel], E_STREAMER_Z, camData[camid][camZ] + 3.5);

		    Speedcam_Save(camid);
	        pData[playerid][EditingSPEEDCAM] = -1;
	    }

	    if(response == EDIT_RESPONSE_CANCEL)
	    {
	        new camid = pData[playerid][EditingSPEEDCAM];
	        SetDynamicObjectPos(objectid, camData[camid][camX], camData[camid][camY], camData[camid][camZ]);
	        SetDynamicObjectRot(objectid, camData[camid][camRX], camData[camid][camRY], camData[camid][camRZ]);
	        pData[playerid][EditingSPEEDCAM] = -1;
	    }
	}	
	if(pData[playerid][EditingATMID] != -1 && Iter_Contains(ATMS, pData[playerid][EditingATMID]))
	{
		if(response == EDIT_RESPONSE_FINAL)
	    {
	        new etid = pData[playerid][EditingATMID];
	        AtmData[etid][atmX] = x;
	        AtmData[etid][atmY] = y;
	        AtmData[etid][atmZ] = z;
	        AtmData[etid][atmRX] = rx;
	        AtmData[etid][atmRY] = ry;
	        AtmData[etid][atmRZ] = rz;

	        SetDynamicObjectPos(objectid, AtmData[etid][atmX], AtmData[etid][atmY], AtmData[etid][atmZ]);
	        SetDynamicObjectRot(objectid, AtmData[etid][atmRX], AtmData[etid][atmRY], AtmData[etid][atmRZ]);

			Streamer_SetFloatData(STREAMER_TYPE_3D_TEXT_LABEL, AtmData[etid][atmLabel], E_STREAMER_X, AtmData[etid][atmX]);
			Streamer_SetFloatData(STREAMER_TYPE_3D_TEXT_LABEL, AtmData[etid][atmLabel], E_STREAMER_Y, AtmData[etid][atmY]);
			Streamer_SetFloatData(STREAMER_TYPE_3D_TEXT_LABEL, AtmData[etid][atmLabel], E_STREAMER_Z, AtmData[etid][atmZ] + 0.3);

		    Atm_Save(etid);
	        pData[playerid][EditingATMID] = -1;
	    }

	    if(response == EDIT_RESPONSE_CANCEL)
	    {
	        new etid = pData[playerid][EditingATMID];
	        SetDynamicObjectPos(objectid, AtmData[etid][atmX], AtmData[etid][atmY], AtmData[etid][atmZ]);
	        SetDynamicObjectRot(objectid, AtmData[etid][atmRX], AtmData[etid][atmRY], AtmData[etid][atmRZ]);
	        pData[playerid][EditingATMID] = -1;
	    }
	}
	if(pData[playerid][gEditID] != -1 && Iter_Contains(Gates, pData[playerid][gEditID]))
	{
		new id = pData[playerid][gEditID];
		if(response == EDIT_RESPONSE_UPDATE)
		{
			SetDynamicObjectPos(objectid, x, y, z);
			SetDynamicObjectRot(objectid, rx, ry, rz);
		}
		else if(response == EDIT_RESPONSE_CANCEL)
		{
			SetDynamicObjectPos(objectid, gPosX[playerid], gPosY[playerid], gPosZ[playerid]);
			SetDynamicObjectRot(objectid, gRotX[playerid], gRotY[playerid], gRotZ[playerid]);
			gPosX[playerid] = 0; gPosY[playerid] = 0; gPosZ[playerid] = 0;
			gRotX[playerid] = 0; gRotY[playerid] = 0; gRotZ[playerid] = 0;
			Servers(playerid, " You have canceled editing gate ID %d.", id);
			Gate_Save(id);
		}
		else if(response == EDIT_RESPONSE_FINAL)
		{
			SetDynamicObjectPos(objectid, x, y, z);
			SetDynamicObjectRot(objectid, rx, ry, rz);
			if(pData[playerid][gEdit] == 1)
			{
				gData[id][gCX] = x;
				gData[id][gCY] = y;
				gData[id][gCZ] = z;
				gData[id][gCRX] = rx;
				gData[id][gCRY] = ry;
				gData[id][gCRZ] = rz;
				if(IsValidDynamic3DTextLabel(gData[id][gText])) DestroyDynamic3DTextLabel(gData[id][gText]);
				new str[64];
				format(str, sizeof(str), "Gate ID: %d", id);
				gData[id][gText] = CreateDynamic3DTextLabel(str, COLOR_WHITE, gData[id][gCX], gData[id][gCY], gData[id][gCZ], 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, -1, -1, -1, 10.0);
				
				pData[playerid][gEditID] = -1;
				pData[playerid][gEdit] = 0;
				Servers(playerid, " You have finished editing gate ID %d's closing position.", id);
				gData[id][gStatus] = 0;
				Gate_Save(id);
			}
			else if(pData[playerid][gEdit] == 2)
			{
				gData[id][gOX] = x;
				gData[id][gOY] = y;
				gData[id][gOZ] = z;
				gData[id][gORX] = rx;
				gData[id][gORY] = ry;
				gData[id][gORZ] = rz;
				
				pData[playerid][gEditID] = -1;
				pData[playerid][gEdit] = 0;
				Servers(playerid, " You have finished editing gate ID %d's opening position.", id);

				gData[id][gStatus] = 1;
				Gate_Save(id);
			}
		}
		else if(pData[playerid][pEditingMode] == 2)
		{
			new index = pData[playerid][pEditRoadblock];
			BarricadeData[index][cadePos][0] = x;
			BarricadeData[index][cadePos][1] = y;
			BarricadeData[index][cadePos][2] = z;
			BarricadeData[index][cadePos][3] = rx;
			BarricadeData[index][cadePos][4] = ry;
			BarricadeData[index][cadePos][5] = rz;
			Barricade_Sync(index);
			pData[playerid][pEditRoadblock] = -1;
			pData[playerid][pEditingMode] = -1;
			return 1;
		}		
	}	
	return 1;
}

public OnPlayerEditVehicleObject(playerid,vehicleid,response,Float:x,Float:y,Float:z,Float:rx,Float:ry,Float:rz)
{
	if(response)
	{
	    if(pvEdit[playerid])
	    {
		    new idxs = pData[playerid][pTargetVehicle];
		    pvData[idxs][cToyPosX][selectslot[playerid]] = x;
			pvData[idxs][cToyPosY][selectslot[playerid]] = y;
			pvData[idxs][cToyPosZ][selectslot[playerid]] = z;
			pvData[idxs][cToyRotX][selectslot[playerid]] = rx;
			pvData[idxs][cToyRotY][selectslot[playerid]] = ry;
			pvData[idxs][cToyRotZ][selectslot[playerid]] = rz;
		}
	}
	return 1;
}

public OnPlayerEnterDynamicArea(playerid, areaid)
{
	if(areaid == Healing1)
	{
	    ShowDiplay(playerid, "Playground", "You enter a place of healing", 4);
        pData[playerid][TempatHealing] = true;
	}
	if(areaid == Healing2)
	{
		ShowDiplay(playerid, "Bahamas", "Welcome to the bahamas", 4);
        pData[playerid][TempatHealing] = true;
	}
	if(areaid == Healing3)
	{
		ShowDiplay(playerid, "Carnaval", "Welcome to the Carnaval", 4);
        pData[playerid][TempatHealing] = true;
	}

	if(areaid == CuciBaru)
	{
		YDaySamp(playerid, "Untuk Lebur", 4);
	}

	if(pData[playerid][pDutyFarmer] == 1)
	{
		if(areaid == AreaData[areaFarmer][0])
		{
			YDaySamp(playerid, "Untuk Menanam", 4);
		}
	}	

	//BANK
	if(areaid == RobBank[BankArea][0])
	{
	    YDaySamp(playerid, "Take dirty gold", 4);
	}
	if(areaid == RobBank[BankArea][1])
	{
	    YDaySamp(playerid, "Take dirty gold", 4);
	}	
	if(areaid == RobBank[BankKeypad])
	{
	    YDaySamp(playerid, "Break into the safe", 4);
	}	

    foreach(new i : Player)
	{
	    if(GetPVarType(i, "BBArea"))
	    {
	        if(areaid == GetPVarInt(i, "BBArea"))
	        {
	            new station[256];
	            GetPVarString(i, "BBStation", station, sizeof(station));
	            if(!isnull(station))
				{
					PlayStream(playerid, station, GetPVarFloat(i, "BBX"), GetPVarFloat(i, "BBY"), GetPVarFloat(i, "BBZ"), 30.0, 1);
				 	//Servers(playerid, "You Enter The Boombox Area");
				 	ShowDiplay(playerid, "Boombox Players", "You Enter The Boombox Area", 4);
	            }
				return 1;
	        }
	    }
	}	

	//RECYLE
	if(areaid == DektopRecyle)
	{
        YDaySamp(playerid, "Open Computer", 4);
	}	

	//PLN
	if(areaid == ActorPln)
	{
        YDaySamp(playerid, "Talking With Gung", 4);
	}	

	//MINER
	if(areaid == ActorMiner)
	{
        YDaySamp(playerid, "Talking With Drem Joh", 4);
	}	

	//minyak
	if(areaid == ActorMinyak)
	{
        YDaySamp(playerid, "Talking With Jack", 4);
	}

	//Lumber
	if(areaid == ActorLumber)
	{
        YDaySamp(playerid, "Talking With Embas", 4);
	}

	//Bus Driver
	if(areaid == ActorBus)
	{
        YDaySamp(playerid, "Talking With Albert", 4);
	}

	//fARMER
	if(areaid == ActorFarmer)
	{
        YDaySamp(playerid, "Talking With Jogn", 4);
	}

	//TAILOR
	if(areaid == ActorTailor)
	{
        YDaySamp(playerid, "Talking With Andres", 4);
	}
	if(areaid == Jahit1)
	{
        YDaySamp(playerid, "Sewing Clothes", 4);
	}	
	if(areaid == Jahit2)
	{
        YDaySamp(playerid, "Sewing Clothes", 4);
	}	
	if(areaid == Jahit3)
	{
        YDaySamp(playerid, "Sewing Clothes", 4);
	}	
	if(areaid == Jahit4)
	{
        YDaySamp(playerid, "Sewing Clothes", 4);
	}			

	//SUSU AYANG
	if(areaid == ActorMilk)
	{
        YDaySamp(playerid, "Talking With Adam Horn", 4);
	}	
	if(areaid == MilkSusu1)
	{
        YDaySamp(playerid, "Expressing Milk", 2);
	}
	if(areaid == MilkSusu2)
	{
        YDaySamp(playerid, "Expressing Milk", 2);
	}
	if(areaid == MilkSusu3)
	{
        YDaySamp(playerid, "Expressing Milk", 2);
	}
	if(areaid == MilkSusu4)
	{
        YDaySamp(playerid, "Expressing Milk", 2);
	}
	if(areaid == MilkSusu5)
	{
        YDaySamp(playerid, "Expressing Milk", 5);
	}
	if(areaid == MilkSusu6)
	{
        YDaySamp(playerid, "Expressing Milk", 2);
	}
	if(areaid == MilkSusu7)
	{
        YDaySamp(playerid, "Expressing Milk", 2);
	}
	if(areaid == MilkSusu8)
	{
        YDaySamp(playerid, "Expressing Milk", 2);
	}													
	return 1;
}

function StressBerkurang(playerid)
{
	pData[playerid][pBladder] --;
}

public OnPlayerLeaveDynamicArea(playerid, areaid)
{
	if(areaid == Healing1)
	{
	    ShowDiplay(playerid, "Playground", "You leave the playground", 4);
	    pData[playerid][TempatHealing] = false;
	    KillTimer(stresstimer[playerid]);
	}
	if(areaid == Healing2)
	{
	    ShowDiplay(playerid, "Bahamas", "You're out of the bahamas", 4);
	    pData[playerid][TempatHealing] = false;
	    KillTimer(stresstimer[playerid]);
	}	
	if(areaid == Healing3)
	{
	    ShowDiplay(playerid, "Carnaval", "You're out of the Carnaval", 4);
	    pData[playerid][TempatHealing] = false;
	    KillTimer(stresstimer[playerid]);
	}		
    foreach(new i : Player)
	{
	    if(GetPVarType(i, "BBArea"))
	    {
	        if(areaid == GetPVarInt(i, "BBArea"))
	        {
	            StopStream(playerid);
	            //Servers(playerid, "You Has Been Leave Boombox Area");
				return 1;
	        }
	    }
	}	
	return 1;
}

public OnPlayerEnterDynamicCP(playerid, checkpointid)
{
	for(new i = 0; i != MAX_PLANT; i++)
    {
        if(PlantData[i][PlantExist])
        {
			if(checkpointid == PlantData[i][PlantCP])
			{
				YDaySamp(playerid, sprintf("%s", getplantname(PlantData[i][PlantType])), 3);
				break;
			}           
        }
    }	
	return 1;
}

public OnPlayerEnterRaceCheckpoint(playerid)
{
	if(GetPlayerVehicleID(playerid) == pData[playerid][pKendaraanKerja])
	{
		if(IsPlayerWorkInBus(playerid) && busCounter[playerid] == 1)
		{
			SetBusCheckpointRoute(playerid);
		}
	}		
	if(pData[playerid][pTrackCar] == 1)
	{
		Info(playerid, "Anda telah berhasil menemukan kendaraan anda!");
		pData[playerid][pTrackCar] = 0;
		DisablePlayerRaceCheckpoint(playerid);
	}
	if(pData[playerid][pTrackHouse] == 1)
	{
		Info(playerid, "Anda telah berhasil menemukan rumah anda!");
		pData[playerid][pTrackHouse] = 0;
		DisablePlayerRaceCheckpoint(playerid);
	}
	if(pData[playerid][pTrackBisnis] == 1)
	{
		Info(playerid, "Anda telah berhasil menemukan bisnis anda!");
		pData[playerid][pTrackBisnis] = 0;
		DisablePlayerRaceCheckpoint(playerid);
	}
	if(pData[playerid][pMission] > -1)
	{
		DisablePlayerRaceCheckpoint(playerid);
		Info(playerid, "/buy , /gps(My Mission) , /storeproduct.");
	}
	if(pData[playerid][pHauling] > -1)
	{
		DisablePlayerRaceCheckpoint(playerid);
		SetPlayerCheckpoint(playerid, 336.70, 895.54, 20.40, 5.5);
		printf("[HAULING] %s's attached vehicle trailer", pData[playerid][pName]);
		new Float:z;
		GetVehicleZAngle(GetPlayerVehicleID(playerid), z);
		pData[playerid][pTrailer] = CreateVehicle(584, 324.33, 858.41, 20.40, z, -1, -1, -1, 0);
		AttachTrailerToVehicle(pData[playerid][pTrailer], GetPlayerVehicleID(playerid));
	}
	if(pData[playerid][pSedangContainer] > 0)
	{
		if(pData[playerid][pSedangContainer] == 1)
		{
			new vehicleid = GetNearestVehicleToPlayer(playerid, 3.5, false);
			DisablePlayerRaceCheckpoint(playerid);
			SendClientMessage(playerid, COLOR_ARWIN, "CONTAINER: {FFFFFF}Bring the container to the destination.");
			PlayerPlaySound(playerid, 6003, 0,0,0);
			TrailerContainer[vehicleid] = CreateDynamicObject(2935, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
			AttachDynamicObjectToVehicle(TrailerContainer[vehicleid], vehicleid, 0.000, -1.330, 1.190, 0.000, 0.000, 180.0);
			pData[playerid][pSedangContainer] = 2;
			SetPlayerRaceCheckpoint(playerid, 1, 2791.4016, -2494.5452, 14.2522, 2791.4016, -2494.5452, 14.2522, 10.0);
		}
		else if(pData[playerid][pSedangContainer] == 2)
		{
			new vehicleid = GetNearestVehicleToPlayer(playerid, 3.5, false);
			DisablePlayerRaceCheckpoint(playerid);
			pData[playerid][pSedangContainer] = 0;
			DialogHauling[0] = false; // Dialog 0 telah di pilih
			DialogSaya[playerid][0] = false;
			DestroyDynamicObject(TrailerContainer[vehicleid]);
			AddPlayerSalary(playerid, "Job(Trucker)", 710);
			pData[playerid][pJobTime] = 360;
			Info(playerid, "Job(Truck) telah masuk ke pending salary anda!");
		}
		else if(pData[playerid][pSedangContainer] == 3)
		{
			new vehicleid = GetNearestVehicleToPlayer(playerid, 3.5, false);
			DisablePlayerRaceCheckpoint(playerid);
			SendClientMessage(playerid, COLOR_ARWIN, "CONTAINER: {FFFFFF}Bring the container to the destination.");
			PlayerPlaySound(playerid, 6003, 0,0,0);
			TrailerContainer[vehicleid] = CreateDynamicObject(2935, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
			AttachDynamicObjectToVehicle(TrailerContainer[vehicleid], vehicleid, 0.000, -1.330, 1.190, 0.000, 0.000, 180.0);
			pData[playerid][pSedangContainer] = 4;
			SetPlayerRaceCheckpoint(playerid, 1, -1963.0142, -2436.3079, 31.2311, -1963.0142, -2436.3079, 31.2311, 10.0);
		}
		else if(pData[playerid][pSedangContainer] == 4)
		{
			new vehicleid = GetNearestVehicleToPlayer(playerid, 3.5, false);
			DisablePlayerRaceCheckpoint(playerid);
			pData[playerid][pSedangContainer] = 0;
			DialogHauling[1] = false; // Dialog 0 telah di pilih
			DialogSaya[playerid][1] = false;
			DestroyDynamicObject(TrailerContainer[vehicleid]);
			AddPlayerSalary(playerid, "Job(Trucker)", 400);
			pData[playerid][pJobTime] = 360;
			Info(playerid, "Job(Truck) telah masuk ke pending salary anda!");
		}
		else if(pData[playerid][pSedangContainer] == 5)
		{
			new vehicleid = GetNearestVehicleToPlayer(playerid, 3.5, false);
			DisablePlayerRaceCheckpoint(playerid);
			SendClientMessage(playerid, COLOR_ARWIN, "CONTAINER: {FFFFFF}Bring the container to the destination.");
			PlayerPlaySound(playerid, 6003, 0,0,0);
			TrailerContainer[vehicleid] = CreateDynamicObject(2935, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
			AttachDynamicObjectToVehicle(TrailerContainer[vehicleid], vehicleid, 0.000, -1.330, 1.190, 0.000, 0.000, 180.0);
			pData[playerid][pSedangContainer] = 6;
			SetPlayerRaceCheckpoint(playerid, 1, -1863.1541, -1720.5603, 22.3558, -1863.1541, -1720.5603, 22.3558, 10.0);
		}
		else if(pData[playerid][pSedangContainer] == 6)
		{
			new vehicleid = GetNearestVehicleToPlayer(playerid, 3.5, false);
			DisablePlayerRaceCheckpoint(playerid);
			pData[playerid][pSedangContainer] = 0;
			DialogHauling[2] = false; // Dialog 0 telah di pilih
			DialogSaya[playerid][2] = false;
			DestroyDynamicObject(TrailerContainer[vehicleid]);
			AddPlayerSalary(playerid, "Job(Trucker)", 550);
			pData[playerid][pJobTime] = 360;
			Info(playerid, "Job(Truck) telah masuk ke pending salary anda!");
		}
		else if(pData[playerid][pSedangContainer] == 7)
		{
			new vehicleid = GetNearestVehicleToPlayer(playerid, 3.5, false);
			DisablePlayerRaceCheckpoint(playerid);
			SendClientMessage(playerid, COLOR_ARWIN, "CONTAINER: {FFFFFF}Bring the container to the destination.");
			PlayerPlaySound(playerid, 6003, 0,0,0);
			TrailerContainer[vehicleid] = CreateDynamicObject(2935, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
			AttachDynamicObjectToVehicle(TrailerContainer[vehicleid], vehicleid, 0.000, -1.330, 1.190, 0.000, 0.000, 180.0);
			pData[playerid][pSedangContainer] = 8;
			pData[playerid][pJobTime] = 360;
			SetPlayerRaceCheckpoint(playerid, 1, -1053.6145, -658.6473, 32.6319, -1053.6145, -658.6473, 32.6319, 10.0);
		}
		else if(pData[playerid][pSedangContainer] == 8)
		{
			new vehicleid = GetNearestVehicleToPlayer(playerid, 3.5, false);
			DisablePlayerRaceCheckpoint(playerid);
			pData[playerid][pSedangContainer] = 0;
			DialogHauling[3] = false; // Dialog 0 telah di pilih
			DialogSaya[playerid][3] = false;
			DestroyDynamicObject(TrailerContainer[vehicleid]);
			AddPlayerSalary(playerid, "Job(Trucker)", 410);
			pData[playerid][pJobTime] = 360;
			Info(playerid, "Job(Truck) telah masuk ke pending salary anda!");
		}
		else if(pData[playerid][pSedangContainer] == 9)
		{
			new vehicleid = GetNearestVehicleToPlayer(playerid, 3.5, false);
			DisablePlayerRaceCheckpoint(playerid);
			SendClientMessage(playerid, COLOR_ARWIN, "CONTAINER: {FFFFFF}Bring the container to the destination.");
			PlayerPlaySound(playerid, 6003, 0,0,0);
			TrailerContainer[vehicleid] = CreateDynamicObject(2935, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
			AttachDynamicObjectToVehicle(TrailerContainer[vehicleid], vehicleid, 0.000, -1.330, 1.190, 0.000, 0.000, 180.0);
			pData[playerid][pSedangContainer] = 10;
			SetPlayerRaceCheckpoint(playerid, 1, -459.3511, -48.3457, 60.5507, -459.3511, -48.3457, 60.5507, 10.0);
		}
		else if(pData[playerid][pSedangContainer] == 10)
		{
			new vehicleid = GetNearestVehicleToPlayer(playerid, 3.5, false);
			DisablePlayerRaceCheckpoint(playerid);
			pData[playerid][pSedangContainer] = 0;
			DialogHauling[4] = false; // Dialog 0 telah di pilih
			DialogSaya[playerid][4] = false;
			DestroyDynamicObject(TrailerContainer[vehicleid]);
			AddPlayerSalary(playerid, "Job(Trucker)", 120);
			pData[playerid][pJobTime] = 360;
			Info(playerid, "Job(Truck) telah masuk ke pending salary anda!");
		}
		else if(pData[playerid][pSedangContainer] == 11)
		{
			new vehicleid = GetNearestVehicleToPlayer(playerid, 3.5, false);
			DisablePlayerRaceCheckpoint(playerid);
			SendClientMessage(playerid, COLOR_ARWIN, "CONTAINER: {FFFFFF}Bring the container to the destination.");
			PlayerPlaySound(playerid, 6003, 0,0,0);
			TrailerContainer[vehicleid] = CreateDynamicObject(2935, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
			AttachDynamicObjectToVehicle(TrailerContainer[vehicleid], vehicleid, 0.000, -1.330, 1.190, 0.000, 0.000, 180.0);
			pData[playerid][pSedangContainer] = 12;
			SetPlayerRaceCheckpoint(playerid, 1, 847.0450, 921.0422, 13.9579, 847.0450, 921.0422, 13.9579, 10.0);
		}
		else if(pData[playerid][pSedangContainer] == 12)
		{
			new vehicleid = GetNearestVehicleToPlayer(playerid, 3.5, false);
			DisablePlayerRaceCheckpoint(playerid);
			pData[playerid][pSedangContainer] = 0;
			DialogHauling[5] = false; // Dialog 0 telah di pilih
			DialogSaya[playerid][5] = false;
			DestroyDynamicObject(TrailerContainer[vehicleid]);
			AddPlayerSalary(playerid, "Job(Trucker)", 520);
			pData[playerid][pJobTime] = 360;
			Info(playerid, "Job(Truck) telah masuk ke pending salary anda!");
		}
		else if(pData[playerid][pSedangContainer] == 13)
		{
			new vehicleid = GetNearestVehicleToPlayer(playerid, 3.5, false);
			DisablePlayerRaceCheckpoint(playerid);
			SendClientMessage(playerid, COLOR_ARWIN, "CONTAINER: {FFFFFF}Bring the container to the destination.");
			PlayerPlaySound(playerid, 6003, 0,0,0);
			TrailerContainer[vehicleid] = CreateDynamicObject(2935, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
			AttachDynamicObjectToVehicle(TrailerContainer[vehicleid], vehicleid, 0.000, -1.330, 1.190, 0.000, 0.000, 180.0);
			pData[playerid][pSedangContainer] = 14;
			SetPlayerRaceCheckpoint(playerid, 1, 249.6713, 1395.7150, 11.1923, 249.6713, 1395.7150, 11.1923, 10.0);
		}
		else if(pData[playerid][pSedangContainer] == 14)
		{
			new vehicleid = GetNearestVehicleToPlayer(playerid, 3.5, false);
			DisablePlayerRaceCheckpoint(playerid);
			pData[playerid][pSedangContainer] = 0;
			DialogHauling[6] = false; // Dialog 0 telah di pilih
			DialogSaya[playerid][6] = false;
			DestroyDynamicObject(TrailerContainer[vehicleid]);
			AddPlayerSalary(playerid, "Job(Trucker)", 625);
			pData[playerid][pJobTime] = 360;
			Info(playerid, "Job(Truck) telah masuk ke pending salary anda!");
		}
	}
	//DisablePlayerRaceCheckpoint(playerid);
	return 1;
}

public OnPlayerLeaveRaceCheckpoint(playerid)
{
	if(IsPlayerConnected(playerid) && IsPlayerWorkInBus(playerid))
	{
		switch(busRoute[playerid])
		{
			case 1: busCounter[playerid] = arr_busRoute1[currentBRoute[playerid]][b_time];
			case 2: busCounter[playerid] = arr_busRoute2[currentBRoute[playerid]][b_time];
			case 3: busCounter[playerid] = arr_busRoute3[currentBRoute[playerid]][b_time];
		}
	}

	return 1;
}

public OnPlayerExitVehicle(playerid, vehicleid) 
{
	if (vehicleid == AccountData[playerid][pKendaraanKerja]) {    
	    if(IsPlayerWorkInBus(playerid))
	    {
	        InfoMsg(playerid, "Pekerjaan bus telah di batalkan karena kamu tidak masuk ke dalam bus");
	        CancelBusProgress(playerid);
	    }    
	}
    return 1;
}

public OnPlayerEnterCheckpoint(playerid)
{ 
	if(pData[playerid][pHauling] > -1)
	{
		if(IsPlayerInRangeOfPoint(playerid, 5.5, 336.70, 895.54, 20.40))
		{
			DisablePlayerCheckpoint(playerid);
			Info(playerid, "/buy , /gps(My Hauling) , /storegas.");
		}
	}
	if(pData[playerid][pCP] == 1)
	{
		pData[playerid][pJobTime] = 120;
		DisablePlayerCheckpoint(playerid);
		AddPlayerSalary(playerid, "Job (Kurir)", 400);
        pData[playerid][pKurirEnd] = 0;
        pData[playerid][pCP] = 0;
		Info(playerid, "Job (Kurir) telah masuk ke pending salary anda!");
		RemovePlayerFromVehicle(playerid);
		SetTimerEx("RespawnPV", 3000, false, "d", GetPlayerVehicleID(playerid));
	}
	if(pData[playerid][pFindEms] != INVALID_PLAYER_ID)
	{
		pData[playerid][pFindEms] = INVALID_PLAYER_ID;
		DisablePlayerCheckpoint(playerid);
	}
	return 1;
}

public OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
	if (PRESSED(KEY_FIRE) || PRESSED(KEY_HANDBRAKE))
	{
		new weaponid;

		if((weaponid = GetWeapon(playerid)) != 0 && (!pData[playerid][pAmmo][g_aWeaponSlots[weaponid]])) {
			TogglePlayerControllable(playerid, 0);
			SetPlayerArmedWeapon(playerid, 0);
			TogglePlayerControllable(playerid, 1);
			SetCameraBehindPlayer(playerid);
        }
	}	

	if(PRESSED( KEY_CTRL_BACK ))
	{
		if(AccountData[playerid][pInjuredTime] < 1 && AccountData[playerid][pInjured])
        {
            SetPlayerHospital(playerid);
        }
    }	

	if(PRESSED( KEY_CTRL_BACK ))
	{
		if(pData[playerid][pTakebox] == 1) return InfoMsg(playerid, "Anda membawa box tidak bisa HandSup");		
		if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT && pData[playerid][pCuffed] == 0 && pData[playerid][pProgress] == 0 && pData[playerid][pInjured] == 0)
		{
			SetTimerEx("HandSup", 1000, false, "d", playerid); 
			SetPlayerSpecialAction(playerid, SPECIAL_ACTION_HANDSUP);
		}
    }	    

    if (PRESSED(KEY_NO) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{
        if (GetPlayerSpecialAction(playerid) == SPECIAL_ACTION_DUCK && !AccountData[playerid][pCuffed])
        {
            new
                count = 0,
                itemid = Item_Nearest(playerid),
                string[320];

            if (itemid != -1)
            {
                string = "";

                for (new i = 0; i < MAX_DROPPED_ITEMS; i ++) if (count < MAX_LISTED_ITEMS && DroppedItems[i][droppedExists] && IsPlayerInRangeOfPoint(playerid, 1.5, DroppedItems[i][droppedPos][0], DroppedItems[i][droppedPos][1], DroppedItems[i][droppedPos][2]) && GetPlayerInterior(playerid) == DroppedItems[i][droppedInt] && GetPlayerVirtualWorld(playerid) == DroppedItems[i][droppedWorld]) {
                    NearestItems[playerid][count++] = i;

                    strcat(string, DroppedItems[i][droppedItem]);
                    strcat(string, "\n");
                }
                if (count == 1)
                {
        
                    if (PickupItem(playerid, itemid))
                    {
                        SendActionMessage(playerid, sprintf("Mengambil %s menggunakan kedua tangan.", DroppedItems[itemid][droppedItem]));
                    }
                    else
                        ErrorMsg(playerid, "Kamu tidak memiliki slot tersisa di inventaris Kamu.");
                }
                else Dialog_Show(playerid, DIALOG_PICKITEM, DIALOG_STYLE_LIST, ""LIGHTBLUE"Nexus"WHITE" - AMBIL BARANG", string, "Pickup", "Cancel");
            }
        }
    }  
   
	//-----[ Toll System ]-----	
	if(newkeys & KEY_CROUCH)
	{
		if(GetPlayerState(playerid) != PLAYER_STATE_SPECTATING)
		{
			OpenGateToll(playerid);
		}
		return true;		
	}

	if((newkeys & KEY_SECONDARY_ATTACK))
    {
		foreach(new did : Doors)
		{
			if(IsPlayerInRangeOfPoint(playerid, 2.8, dData[did][dExtposX], dData[did][dExtposY], dData[did][dExtposZ]))
			{
				if(dData[did][dIntposX] == 0.0 && dData[did][dIntposY] == 0.0 && dData[did][dIntposZ] == 0.0)
					return Error(playerid, "Interior entrance masih kosong, atau tidak memiliki interior.");

				if(dData[did][dLocked])
					return Error(playerid, "This entrance is locked at the moment.");
					
				if(dData[did][dFaction] > 0)
				{
					if(dData[did][dFaction] != pData[playerid][pFaction])
						return Error(playerid, "This door only for faction.");
				}
				if(dData[did][dFamily] > 0)
				{
					if(dData[did][dFamily] != pData[playerid][pFamily])
						return Error(playerid, "This door only for family.");
				}
				
				if(dData[did][dVip] > pData[playerid][pVip])
					return Error(playerid, "Your VIP level not enough to enter this door.");
				
				if(dData[did][dAdmin] > pData[playerid][pAdmin])
					return Error(playerid, "Your admin level not enough to enter this door.");
					
				if(strlen(dData[did][dPass]))
				{
					new params[256];
					if(sscanf(params, "s[256]", params)) return Usage(playerid, "/enter [password]");
					if(strcmp(params, dData[did][dPass])) return Error(playerid, "Invalid door password.");
					
					if(dData[did][dCustom])
					{
						SetPlayerPositionEx(playerid, dData[did][dIntposX], dData[did][dIntposY], dData[did][dIntposZ], dData[did][dIntposA]);
						LoadingObject(playerid);
					}
					else
					{
						SetPlayerPosition(playerid, dData[did][dIntposX], dData[did][dIntposY], dData[did][dIntposZ], dData[did][dIntposA]);
						LoadingObject(playerid);
					}
					pData[playerid][pInDoor] = did;
					SetPlayerInterior(playerid, dData[did][dIntint]);
					SetPlayerVirtualWorld(playerid, dData[did][dIntvw]);
					SetCameraBehindPlayer(playerid);
					SetPlayerWeather(playerid, 0);
				}
				else
				{
					if(dData[did][dCustom])
					{
						SetPlayerPositionEx(playerid, dData[did][dIntposX], dData[did][dIntposY], dData[did][dIntposZ], dData[did][dIntposA]);
						LoadingObject(playerid);
					}
					else
					{
						SetPlayerPosition(playerid, dData[did][dIntposX], dData[did][dIntposY], dData[did][dIntposZ], dData[did][dIntposA]);
						LoadingObject(playerid);
					}
					pData[playerid][pInDoor] = did;
					SetPlayerInterior(playerid, dData[did][dIntint]);
					SetPlayerVirtualWorld(playerid, dData[did][dIntvw]);
					SetCameraBehindPlayer(playerid);
					SetPlayerWeather(playerid, 0);
				}
			}
			if(IsPlayerInRangeOfPoint(playerid, 2.8, dData[did][dIntposX], dData[did][dIntposY], dData[did][dIntposZ]))
			{
				if(dData[did][dFaction] > 0)
				{
					if(dData[did][dFaction] != pData[playerid][pFaction])
						return Error(playerid, "This door only for faction.");
				}
				
				if(dData[did][dCustom])
				{
					SetPlayerPositionEx(playerid, dData[did][dExtposX], dData[did][dExtposY], dData[did][dExtposZ], dData[did][dExtposA]);
					LoadingObject(playerid);
				}
				else
				{
					SetPlayerPosition(playerid, dData[did][dExtposX], dData[did][dExtposY], dData[did][dExtposZ], dData[did][dExtposA]);
					LoadingObject(playerid);
				}
				pData[playerid][pInDoor] = -1;
				SetPlayerInterior(playerid, dData[did][dExtint]);
				SetPlayerVirtualWorld(playerid, dData[did][dExtvw]);
				SetCameraBehindPlayer(playerid);
				SetPlayerWeather(playerid, WorldWeather);
			}
        }
		//Houses
		foreach(new hid : Houses)
		{
			if(IsPlayerInRangeOfPoint(playerid, 2.5, hData[hid][hExtposX], hData[hid][hExtposY], hData[hid][hExtposZ]))
			{
				if(hData[hid][hIntposX] == 0.0 && hData[hid][hIntposY] == 0.0 && hData[hid][hIntposZ] == 0.0)
					return Error(playerid, "Interior house masih kosong, atau tidak memiliki interior.");

				if(hData[hid][hLocked])
					return Error(playerid, "This house is locked!");

				pData[playerid][pInHouse] = hid;
				SetPlayerPosition(playerid, hData[hid][hIntposX], hData[hid][hIntposY], hData[hid][hIntposZ], hData[hid][hIntposA]);

				SetPlayerInterior(playerid, hData[hid][hInt]);
				SetPlayerVirtualWorld(playerid, hid);
				SetCameraBehindPlayer(playerid);
				SetPlayerWeather(playerid, 0);
			}
        }
		new inhouseid = pData[playerid][pInHouse];
		if(pData[playerid][pInHouse] != -1 && IsPlayerInRangeOfPoint(playerid, 2.8, hData[inhouseid][hIntposX], hData[inhouseid][hIntposY], hData[inhouseid][hIntposZ]))
		{
			pData[playerid][pInHouse] = -1;
			SetPlayerPositionEx(playerid, hData[inhouseid][hExtposX], hData[inhouseid][hExtposY], hData[inhouseid][hExtposZ], hData[inhouseid][hExtposA]);

			SetPlayerInterior(playerid, 0);
			SetPlayerVirtualWorld(playerid, 0);
			SetCameraBehindPlayer(playerid);
			SetPlayerWeather(playerid, WorldWeather);
		}
		// //Bisnis
		// foreach(new bid : Bisnis)
		// {
		// 	if(IsPlayerInRangeOfPoint(playerid, 2.8, bData[bid][bExtposX], bData[bid][bExtposY], bData[bid][bExtposZ]))
		// 	{
		// 		if(bData[bid][bIntposX] == 0.0 && bData[bid][bIntposY] == 0.0 && bData[bid][bIntposZ] == 0.0)
		// 			return Error(playerid, "Interior bisnis masih kosong, atau tidak memiliki interior.");

		// 		if(bData[bid][bLocked])
		// 			return Error(playerid, "This bisnis is locked!");
					
		// 		pData[playerid][pInBiz] = bid;
		// 		SetPlayerPosition(playerid, bData[bid][bIntposX], bData[bid][bIntposY], bData[bid][bIntposZ], bData[bid][bIntposA]);
				
		// 		SetPlayerInterior(playerid, bData[bid][bInt]);
		// 		SetPlayerVirtualWorld(playerid, bid);
		// 		SetCameraBehindPlayer(playerid);
		// 		SetPlayerWeather(playerid, 0);
		// 	}
        // }
		// new inbisnisid = pData[playerid][pInBiz];
		// if(pData[playerid][pInBiz] != -1 && IsPlayerInRangeOfPoint(playerid, 2.8, bData[inbisnisid][bIntposX], bData[inbisnisid][bIntposY], bData[inbisnisid][bIntposZ]))
		// {
		// 	pData[playerid][pInBiz] = -1;
		// 	SetPlayerPositionEx(playerid, bData[inbisnisid][bExtposX], bData[inbisnisid][bExtposY], bData[inbisnisid][bExtposZ], bData[inbisnisid][bExtposA]);
			
		// 	SetPlayerInterior(playerid, 0);
		// 	SetPlayerVirtualWorld(playerid, 0);
		// 	SetCameraBehindPlayer(playerid);
		// 	SetPlayerWeather(playerid, WorldWeather);
		// }
		//Family
		foreach(new fid : FAMILYS)
		{
			if(IsPlayerInRangeOfPoint(playerid, 2.8, fData[fid][fExtposX], fData[fid][fExtposY], fData[fid][fExtposZ]))
			{
				if(fData[fid][fIntposX] == 0.0 && fData[fid][fIntposY] == 0.0 && fData[fid][fIntposZ] == 0.0)
					return Error(playerid, "Interior masih kosong, atau tidak memiliki interior.");

				if(pData[playerid][pFaction] == 0)
					if(pData[playerid][pFamily] == -1)
						return Error(playerid, "You dont have registered for this door!");
					
				SetPlayerPosition(playerid, fData[fid][fIntposX], fData[fid][fIntposY], fData[fid][fIntposZ], fData[fid][fIntposA]);
				LoadingObject(playerid);
				
				SetPlayerInterior(playerid, fData[fid][fInt]);
				SetPlayerVirtualWorld(playerid, fid);
				SetCameraBehindPlayer(playerid);
				//pData[playerid][pInBiz] = fid;
				SetPlayerWeather(playerid, 0);
			}
			if(IsPlayerInRangeOfPoint(playerid, 2.8, fData[fid][fIntposX], fData[fid][fIntposY], fData[fid][fIntposZ]))
			{
				SetPlayerPositionEx(playerid, fData[fid][fExtposX], fData[fid][fExtposY], fData[fid][fExtposZ], fData[fid][fExtposA]);
				LoadingObject(playerid);
				
				SetPlayerInterior(playerid, 0);
				SetPlayerVirtualWorld(playerid, 0);
				SetCameraBehindPlayer(playerid);
				SetPlayerWeather(playerid, WorldWeather);
				//pData[playerid][pInBiz] = -1;
			}
        }
	}

	if(PRESSED(KEY_YES) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{
		//Buy House
		foreach(new hid : Houses)
		{
			if(IsPlayerInRangeOfPoint(playerid, 2.5, hData[hid][hExtposX], hData[hid][hExtposY], hData[hid][hExtposZ]))
			{
				if(hData[hid][hPrice] > GetMoney(playerid)) return Error(playerid, "Not enough money, you can't afford this houses.");
				if(strcmp(hData[hid][hOwner], "-")) return Error(playerid, "Someone already owns this house.");
				if(pData[playerid][pVip] == 1)
				{
				    #if LIMIT_PER_PLAYER > 0
					if(Player_HouseCount(playerid) + 1 > 2) return ErrorMsg(playerid, "Kamu tidak dapat membeli rumah lebih.");
					#endif
				}
				else if(pData[playerid][pVip] == 2)
				{
				    #if LIMIT_PER_PLAYER > 0
					if(Player_HouseCount(playerid) + 1 > 3) return ErrorMsg(playerid, "Kamu tidak dapat membeli rumah lebih.");
					#endif
				}
				else if(pData[playerid][pVip] == 3)
				{
				    #if LIMIT_PER_PLAYER > 0
					if(Player_HouseCount(playerid) + 1 > 4) return ErrorMsg(playerid, "Kamu tidak dapat membeli rumah lebih.");
					#endif
				}
				else if(pData[playerid][pVip] == 4)
				{
				    #if LIMIT_PER_PLAYER > 0
					if(Player_HouseCount(playerid) + 1 > 5) return ErrorMsg(playerid, "Kamu tidak dapat membeli rumah lebih.");
					#endif
				}
				else
				{
					#if LIMIT_PER_PLAYER > 0
					if(Player_HouseCount(playerid) + 1 > 1) return ErrorMsg(playerid, "Kamu tidak dapat membeli rumah lebih.");
					#endif
				}
				TakeMoney(playerid, hData[hid][hPrice]);
				Server_AddMoney(hData[hid][hPrice]);
				GetPlayerName(playerid, hData[hid][hOwner], MAX_PLAYER_NAME);
				hData[hid][hVisit] = gettime() + (15 * 86400);	
				new dc[10000];
	            format(dc, sizeof(dc),  "```[HOUSE]: %s membeli rumah id %d seharga %s!```", GetRPName(playerid), hid, FormatMoney(hData[hid][hPrice]));
			    SendDiscordMessage(9, dc);

				House_Save(hid);
				House_Refresh(hid);
			}
		}
	}	

	if((newkeys & KEY_NO))
	{
    	if(pData[playerid][pInjured] == 1 || pData[playerid][pJail] == 1 || pData[playerid][pArrest] == 1 || pData[playerid][pCuffed] == 1) return ErrorMsg(playerid, "You are doing something, please wait");
	    if(pData[playerid][pProgress] == 0)
	    {	
		    SetTimerEx("ShowPanel", 300, false, "d", playerid);  
			SelectTextDraw(playerid, COLOR_BLUE);
			HideAllHbe(playerid);
		}
	}	
	//SAPD Taser/Tazer
	if(newkeys & KEY_FIRE && TaserData[playerid][TaserEnabled] && GetPlayerWeapon(playerid) == 0 && !IsPlayerInAnyVehicle(playerid) && TaserData[playerid][TaserCharged])
	{
  		TaserData[playerid][TaserCharged] = false;

	    new Float: x, Float: y, Float: z, Float: health;
     	GetPlayerPos(playerid, x, y, z);
	    PlayerPlaySound(playerid, 6003, 0.0, 0.0, 0.0);
	    ApplyAnimation(playerid, "KNIFE", "KNIFE_3", 4.1, 0, 1, 1, 0, 0, 1);
		pData[playerid][pActivityTime] = 0;
	    TaserData[playerid][ChargeTimer] = SetTimerEx("ChargeUp", 1000, true, "i", playerid);
		PlayerTextDrawSetString(playerid, ActiveTD[playerid], "Recharge...");
		PlayerTextDrawShow(playerid, ActiveTD[playerid]);
		ShowPlayerProgressBar(playerid, pData[playerid][activitybar]);

	    for(new i, maxp = GetPlayerPoolSize(); i <= maxp; ++i)
		{
	        if(!IsPlayerConnected(i)) continue;
          	if(playerid == i) continue;
          	if(TaserData[i][TaserCountdown] != 0) continue;
          	if(IsPlayerInAnyVehicle(i)) continue;
			if(GetPlayerDistanceFromPoint(i, x, y, z) > 2.0) continue;
			ClearAnimations(i, 1);
			TogglePlayerControllable(i, false);
   			ApplyAnimation(i, "CRACK", "crckdeth2", 4.1, 0, 0, 0, 1, 0, 1);
			PlayerPlaySound(i, 6003, 0.0, 0.0, 0.0);

			GetPlayerHealth(i, health);
			TaserData[i][TaserCountdown] = TASER_BASETIME + floatround((100 - health) / 12);
   			Info(i, "You got tased for %d secounds!", TaserData[i][TaserCountdown]);
			TaserData[i][GetupTimer] = SetTimerEx("TaserGetUp", 1000, true, "i", i);
			break;
	    }
	}
	//Vehicle
	if(PRESSED(KEY_LOOK_BEHIND) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		callcmd::engine(playerid, "");
		callcmd::light(playerid, "");
	}
	// STREAMER MASK SYSTEM
	if(PRESSED( KEY_WALK ))
	{
		if(IsPlayerInAnyVehicle(playerid))
		{
			new vehicleid = GetPlayerVehicleID(playerid);
			if(GetEngineStatus(vehicleid))
			{
				if(GetVehicleSpeed(vehicleid) <= 90)
				{
					new playerState = GetPlayerState(playerid);
					if(playerState == PLAYER_STATE_DRIVER)
					{
						SendClientMessageToAllEx(COLOR_RED, "Anti-Bug User: "GREY2_E"%s have been auto kicked for vehicle engine hack!", pData[playerid][pName]);
						KickEx(playerid);
					}
				}
			}
		}
	}
	if(PRESSED( KEY_FIRE ))
	{
		if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER && IsPlayerInAnyVehicle(playerid))
		{
			foreach(new did : Doors)
			{
				if(IsPlayerInRangeOfPoint(playerid, 2.8, dData[did][dExtposX], dData[did][dExtposY], dData[did][dExtposZ]))
				{
					if(dData[did][dGarage] == 1)
					{
						if(dData[did][dIntposX] == 0.0 && dData[did][dIntposY] == 0.0 && dData[did][dIntposZ] == 0.0)
							return Error(playerid, "Interior entrance masih kosong, atau tidak memiliki interior.");

						if(dData[did][dLocked])
							return Error(playerid, "This entrance is locked at the moment.");
							
						if(dData[did][dFaction] > 0)
						{
							if(dData[did][dFaction] != pData[playerid][pFaction])
								return Error(playerid, "This door only for faction.");
						}
						if(dData[did][dFamily] > 0)
						{
							if(dData[did][dFamily] != pData[playerid][pFamily])
								return Error(playerid, "This door only for family.");
						}
						
						if(dData[did][dVip] > pData[playerid][pVip])
							return Error(playerid, "Your VIP level not enough to enter this door.");
						
						if(dData[did][dAdmin] > pData[playerid][pAdmin])
							return Error(playerid, "Your admin level not enough to enter this door.");
							
						if(strlen(dData[did][dPass]))
						{
							new params[256];
							if(sscanf(params, "s[256]", params)) return Usage(playerid, "/enter [password]");
							if(strcmp(params, dData[did][dPass])) return Error(playerid, "Invalid door password.");
							
							if(dData[did][dCustom])
							{
								SetVehiclePositionEx(playerid, GetPlayerVehicleID(playerid), dData[did][dIntposX], dData[did][dIntposY], dData[did][dIntposZ], dData[did][dIntposA]);
							}
							else
							{
								SetVehiclePosition(playerid, GetPlayerVehicleID(playerid), dData[did][dIntposX], dData[did][dIntposY], dData[did][dIntposZ], dData[did][dIntposA]);
							}
							pData[playerid][pInDoor] = did;
							SetPlayerInterior(playerid, dData[did][dIntint]);
							SetPlayerVirtualWorld(playerid, dData[did][dIntvw]);
							SetCameraBehindPlayer(playerid);
							SetPlayerWeather(playerid, 0);
						}
						else
						{
							if(dData[did][dCustom])
							{
								SetVehiclePositionEx(playerid, GetPlayerVehicleID(playerid), dData[did][dIntposX], dData[did][dIntposY], dData[did][dIntposZ], dData[did][dIntposA]);
							}
							else
							{
								SetVehiclePosition(playerid, GetPlayerVehicleID(playerid), dData[did][dIntposX], dData[did][dIntposY], dData[did][dIntposZ], dData[did][dIntposA]);
							}
							pData[playerid][pInDoor] = did;
							SetPlayerInterior(playerid, dData[did][dIntint]);
							SetPlayerVirtualWorld(playerid, dData[did][dIntvw]);
							SetCameraBehindPlayer(playerid);
							SetPlayerWeather(playerid, 0);
						}
					}
				}
				if(IsPlayerInRangeOfPoint(playerid, 2.8, dData[did][dIntposX], dData[did][dIntposY], dData[did][dIntposZ]))
				{
					if(dData[did][dGarage] == 1)
					{
						if(dData[did][dFaction] > 0)
						{
							if(dData[did][dFaction] != pData[playerid][pFaction])
								return Error(playerid, "This door only for faction.");
						}
					
						if(dData[did][dCustom])
						{
							SetVehiclePositionEx(playerid, GetPlayerVehicleID(playerid), dData[did][dExtposX], dData[did][dExtposY], dData[did][dExtposZ], dData[did][dExtposA]);
						}
						else
						{
							SetVehiclePosition(playerid, GetPlayerVehicleID(playerid), dData[did][dExtposX], dData[did][dExtposY], dData[did][dExtposZ], dData[did][dExtposA]);
						}
						pData[playerid][pInDoor] = -1;
						SetPlayerInterior(playerid, dData[did][dExtint]);
						SetPlayerVirtualWorld(playerid, dData[did][dExtvw]);
						SetCameraBehindPlayer(playerid);
						SetPlayerWeather(playerid, WorldWeather);
					}
				}
			}
		}
	}
	if(IsKeyJustDown(KEY_SECONDARY_ATTACK, newkeys, oldkeys))
	{
		if(GetPVarInt(playerid, "UsingSprunk"))
		{
			DeletePVar(playerid, "UsingSprunk");
			SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
		}
	}
	if(takingselfie[playerid] == 1)
	{
		if(PRESSED(KEY_ANALOG_RIGHT))
		{
			GetPlayerPos(playerid,lX[playerid],lY[playerid],lZ[playerid]);
			static Float: n1X, Float: n1Y;
		    if(Degree[playerid] >= 360) Degree[playerid] = 0;
		    Degree[playerid] += Speed;
		    n1X = lX[playerid] + Radius * floatcos(Degree[playerid], degrees);
		    n1Y = lY[playerid] + Radius * floatsin(Degree[playerid], degrees);
		    SetPlayerCameraPos(playerid, n1X, n1Y, lZ[playerid] + Height);
		    SetPlayerCameraLookAt(playerid, lX[playerid], lY[playerid], lZ[playerid]+1);
		    SetPlayerFacingAngle(playerid, Degree[playerid] - 90.0);
		}
		if(PRESSED(KEY_ANALOG_LEFT))
		{
		    GetPlayerPos(playerid,lX[playerid],lY[playerid],lZ[playerid]);
			static Float: n1X, Float: n1Y;
		    if(Degree[playerid] >= 360) Degree[playerid] = 0;
		    Degree[playerid] -= Speed;
		    n1X = lX[playerid] + Radius * floatcos(Degree[playerid], degrees);
		    n1Y = lY[playerid] + Radius * floatsin(Degree[playerid], degrees);
		    SetPlayerCameraPos(playerid, n1X, n1Y, lZ[playerid] + Height);
		    SetPlayerCameraLookAt(playerid, lX[playerid], lY[playerid], lZ[playerid]+1);
		    SetPlayerFacingAngle(playerid, Degree[playerid] - 90.0);
		}
	}
    return 1;
} 

public OnPlayerStateChange(playerid, newstate, oldstate)
{
	if(IsPlayerNPC(playerid))
        return 1;

	if(!IsPlayerConnected(playerid))
		return 1;

	if(IsPlayerConnected(playerid))
    {	
		if(newstate == PLAYER_STATE_DRIVER)
		{

			SetPlayerArmedWeapon(playerid, WEAPON_FIST);	

		}	
		if(newstate == PLAYER_STATE_DRIVER && AccountData[playerid][pInjured])
		{
			new Float:x, Float:y, Float:z;
			GetPlayerPos(playerid, x, y, z);
			SetPlayerPos(playerid, x, y, z+0.5);
			ApplyAnimation(playerid, "WUZI", "CS_DEAD_GUY", 4.0, false, false, false, true, 0, true);
			ApplyAnimation(playerid, "WUZI", "CS_DEAD_GUY", 4.0, false, false, false, true, 0, true);

			SendCustomMessage(playerid, "Warning", ""LIGHT_BLUE"Attempts to enter vehicles while being in death mode is bannable.");
		}

		if (!IsPlayerInEvent(playerid))
		{
			if (newstate == PLAYER_STATE_WASTED && AccountData[playerid][pJailTime] < 1)
			{          
				callcmd::teriak(playerid, "");
				if(!AccountData[playerid][pInjured])
				{
					SetPlayerInjured(playerid, INVALID_PLAYER_ID, WEAPON_COLLISION);
				}
			}
		}	

		//Spec Player
		new vehicleid = GetPlayerVehicleID(playerid);
		if(newstate == PLAYER_STATE_ONFOOT)
		{
			if(pData[playerid][playerSpectated] != 0)
			{
				foreach(new ii : Player)
				{
					if(pData[ii][pSpec] == playerid)
					{
						PlayerSpectatePlayer(ii, playerid);
						Servers(ii, ,"%s(%i) is now on foot.", pData[playerid][pName], playerid);
					}
				}
			}
		}
		if(newstate == PLAYER_STATE_DRIVER || newstate == PLAYER_STATE_PASSENGER)
	    {
			if(pData[playerid][pInjured] == 1)
	        {
	            //RemoveFromVehicle(playerid);
				RemovePlayerFromVehicle(playerid);
	            SetHealth(playerid, 100);
	        }
			foreach (new ii : Player) if(pData[ii][pSpec] == playerid) 
			{
	            PlayerSpectateVehicle(ii, GetPlayerVehicleID(playerid));
	        }
		}
		if(oldstate == PLAYER_STATE_PASSENGER)
		{
			// TextDrawHideForPlayer(playerid, TDEditor_TD[11]);
			// TextDrawHideForPlayer(playerid, DPvehfare[playerid]);
		}
		if(oldstate == PLAYER_STATE_DRIVER)
	    {	
			if(GetPlayerSpecialAction(playerid) == SPECIAL_ACTION_CARRY || GetPlayerSpecialAction(playerid) == SPECIAL_ACTION_CUFFED)
	            return RemovePlayerFromVehicle(playerid);/*RemoveFromVehicle(playerid);*/
				
			if(pData[playerid][pHBEMode] == 1) //simple
			{
				SpeedHideAll(playerid);
			}

			if(pData[playerid][pTaxiDuty] == 1)
			{
				pData[playerid][pTaxiDuty] = 0;
				SetPlayerColor(playerid, COLOR_WHITE);
				Servers(playerid, "You are no longer on taxi duty!");
			}
			if(pData[playerid][pFare] == 1)
			{
				KillTimer(pData[playerid][pFareTimer]);
				Info(playerid, "Anda telah menonaktifkan taxi fare pada total: {00FF00}%s", FormatMoney(pData[playerid][pTotalFare]));
				pData[playerid][pFare] = 0;
				pData[playerid][pTotalFare] = 0;
			}
			if(Seatbelt{playerid} == 1)
			{
				Seatbelt{playerid} = 0;
				SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s takes their seatbelt off and puts it away.", ReturnName(playerid));
	 
			}
			if(Helmet[playerid] == 1)
			{
				Helmet[playerid] = 0;
	            SendNearbyMessage(playerid, 30.0, COLOR_PURPLE, "** %s takes their helmet off and puts it away.", ReturnName(playerid));
				RemovePlayerAttachedObject(playerid, 9);
			}        
		}

		else if(newstate == PLAYER_STATE_DRIVER)
	    {	
	    	if(AccountData[playerid][pEnterJobVehicle] > 0 && IsPlayerWorkInBus(playerid))
			{
				AccountData[playerid][pEnterJobVehicle] = 0;
			}

			foreach(new pv : PVehicles)
			{
				if(vehicleid == pvData[pv][cVeh])
				{
					if(IsABike(vehicleid) || GetVehicleModel(vehicleid) == 424)
					{
						if(pvData[pv][cLocked] == 1)
						{
							RemovePlayerFromVehicle(playerid);
							//new Float:slx, Float:sly, Float:slz;
							//GetPlayerPos(playerid, slx, sly, slz);
							//SetPlayerPos(playerid, slx, sly, slz);
							Error(playerid, "This bike is locked by owner.");
							return 1;
						}
					}
				}
			}
			
			if(!IsEngineVehicle(vehicleid))
	        {
	            SwitchVehicleEngine(vehicleid, true);
	        }
			if(IsEngineVehicle(vehicleid) && pData[playerid][pDriveLic] <= 0)
	        {
	            Info(playerid, "Anda tidak memiliki surat izin mengemudi, berhati-hatilah.");
	        }
			if(pData[playerid][pHBEMode] == 1)
			{
				speddo1(playerid);
			}

			new Float:health;
	        GetVehicleHealth(GetPlayerVehicleID(playerid), health);
	        VehicleHealthSecurityData[GetPlayerVehicleID(playerid)] = health;
	        VehicleHealthSecurity[GetPlayerVehicleID(playerid)] = true;
			
			if(pData[playerid][playerSpectated] != 0)
	  		{
				foreach(new ii : Player)
				{
	    			if(pData[ii][pSpec] == playerid)
				    {
	        			PlayerSpectateVehicle(ii, vehicleid);
					    Servers(ii, "%s(%i) is now driving a %s(%d).", pData[playerid][pName], playerid, GetVehicleModelName(GetVehicleModel(vehicleid)), vehicleid);
					}
				}
			}
			SetPVarInt(playerid, "LastVehicleID", vehicleid);
		}
		return 1;
	}	
	return 1;
}

public OnPlayerWeaponShot(playerid, weaponid, hittype, hitid, Float:fX, Float:fY, Float:fZ)
{
	if(IsPlayerNPC(playerid))
        return 1;

	if(!IsPlayerConnected(playerid))
		return 1;

	if (!IsPlayerInEvent(playerid))
	{
		if(GetWeapon(playerid) == weaponid)
		{
			new slot = g_aWeaponSlots[weaponid];

			if(--AccountData[playerid][pAmmo][slot] <= 0) {
				HoldWeapon(playerid, weaponid);
				ResetWeapon(playerid, weaponid);

				ShowDiplay(playerid, "WEAPON", sprintf("Press ~r~F~w~ to reload ~y~%s.", ReturnWeaponName(weaponid)), 4);
			}
		}
	}	
	return 1;
}

stock GivePlayerHealth(playerid,Float:Health)
{
	new Float:health; GetPlayerHealth(playerid,health);
	SetPlayerHealth(playerid,health+Health);
}

public OnVehicleDamageStatusUpdate(vehicleid, playerid)
{
	new
        Float: vehicleHealth,
        playerVehicleId = GetPlayerVehicleID(playerid);

    new Float:health = GetPlayerHealth(playerid, health);
    GetVehicleHealth(playerVehicleId, vehicleHealth);
    new panels, doors, lights, tires;
    GetVehicleDamageStatus(vehicleid, panels, doors, lights, tires);
    UpdateVehicleDamageStatus(vehicleid, panels, doors, lights, tires);
    /*if(pData[playerid][pFaction] != 1 || pData[playerid][pFaction] != 2)
    {
    	if(pData[playerid][pSeatBelt] == 0 || pData[playerid][pHelmetOn] == 0)
	    {
	    	if(GetVehicleSpeed(vehicleid) <= 20)
	    	{
	    		new asakit = RandomEx(0, 1);
	    		new bsakit = RandomEx(0, 1);
	    		new csakit = RandomEx(0, 1);
	    		pData[playerid][pLFoot] -= csakit;
	    		pData[playerid][pLHand] -= bsakit;
	    		pData[playerid][pRFoot] -= csakit;
	    		pData[playerid][pRHand] -= bsakit;
	    		pData[playerid][pHead] -= asakit;
	    		GivePlayerHealth(playerid, -1);
	    		return 1;
	    	}
	    	if(GetVehicleSpeed(vehicleid) <= 50)
	    	{
	    		new asakit = RandomEx(0, 2);
	    		new bsakit = RandomEx(0, 2);
	    		new csakit = RandomEx(0, 2);
	    		new dsakit = RandomEx(0, 2);
	    		pData[playerid][pLFoot] -= dsakit;
	    		pData[playerid][pLHand] -= bsakit;
	    		pData[playerid][pRFoot] -= csakit;
	    		pData[playerid][pRHand] -= dsakit;
	    		pData[playerid][pHead] -= asakit;
	    		GivePlayerHealth(playerid, -2);
	    		return 1;
	    	}
	    	if(GetVehicleSpeed(vehicleid) <= 90)
	    	{
	    		new asakit = RandomEx(0, 3);
	    		new bsakit = RandomEx(0, 3);
	    		new csakit = RandomEx(0, 3);
	    		new dsakit = RandomEx(0, 3);
	    		pData[playerid][pLFoot] -= csakit;
	    		pData[playerid][pLHand] -= csakit;
	    		pData[playerid][pRFoot] -= dsakit;
	    		pData[playerid][pRHand] -= bsakit;
	    		pData[playerid][pHead] -= asakit;
	    		GivePlayerHealth(playerid, -5);
	    		return 1;
	    	}
	    	return 1;
	    }
	    if(pData[playerid][pSeatBelt] == 1 || pData[playerid][pHelmetOn] == 1)
	    {
	    	if(GetVehicleSpeed(vehicleid) <= 20)
	    	{
	    		new asakit = RandomEx(0, 1);
	    		new bsakit = RandomEx(0, 1);
	    		new csakit = RandomEx(0, 1);
	    		pData[playerid][pLFoot] -= csakit;
	    		pData[playerid][pLHand] -= bsakit;
	    		pData[playerid][pRFoot] -= csakit;
	    		pData[playerid][pRHand] -= bsakit;
	    		pData[playerid][pHead] -= asakit;
	    		GivePlayerHealth(playerid, -1);
	    		return 1;
	    	}
	    	if(GetVehicleSpeed(vehicleid) <= 50)
	    	{
	    		new asakit = RandomEx(0, 1);
	    		new bsakit = RandomEx(0, 1);
	    		new csakit = RandomEx(0, 1);
	    		new dsakit = RandomEx(0, 1);
	    		pData[playerid][pLFoot] -= dsakit;
	    		pData[playerid][pLHand] -= bsakit;
	    		pData[playerid][pRFoot] -= csakit;
	    		pData[playerid][pRHand] -= dsakit;
	    		pData[playerid][pHead] -= asakit;
	    		GivePlayerHealth(playerid, -1);
	    		return 1;
	    	}
	    	if(GetVehicleSpeed(vehicleid) <= 90)
	    	{
	    		new asakit = RandomEx(0, 1);
	    		new bsakit = RandomEx(0, 1);
	    		new csakit = RandomEx(0, 1);
	    		new dsakit = RandomEx(0, 1);
	    		pData[playerid][pLFoot] -= csakit;
	    		pData[playerid][pLHand] -= csakit;
	    		pData[playerid][pRFoot] -= dsakit;
	    		pData[playerid][pRHand] -= bsakit;
	    		pData[playerid][pHead] -= asakit;
	    		GivePlayerHealth(playerid, -3);
	    		return 1;
	    	}
	    }
    }*/
    return 1;
}

public OnPlayerTakeDamage(playerid, issuerid, Float:amount, weaponid, bodypart)
{
	if(IsPlayerNPC(playerid))
        return 1;

	if(!IsPlayerConnected(playerid))
		return 1;

	if(!IsPlayerInEvent(playerid))
	{
		new
			Float:armour = GetArmour(playerid),
			Float:health = GetHealth(playerid);

		if(pData[playerid][pSpawned])
		{
			if(issuerid == INVALID_PLAYER_ID)
			{
				SetHealth(playerid, health-amount);
			}
			if(issuerid != INVALID_PLAYER_ID && !pData[issuerid][pInjured] && !pData[issuerid][pTazer] && BODY_PART_TORSO <= bodypart <= BODY_PART_HEAD)
			{
				if(weaponid >= 0  && weaponid <= 8 && armour >= 0)
				{
					SetHealth(playerid, health-amount);
				}
				else if(22 <= weaponid <= 46)
				{
					if(bodypart == BODY_PART_TORSO && armour > 0.0 && (22 <= weaponid <= 38))
					{
						if(armour - amount <= 7.0)
							SetArmour(playerid, 0.0);
						else
							SetArmour(playerid, armour-amount);
					}
					else
					{
						if(armour > 0.0)
						{
							SetArmour(playerid, armour-amount);
						}
						else
						{
							SetHealth(playerid, health-amount);
						}
					}
				}

				if(weaponid >= 22 && weaponid <= 38)
					AddDamage(playerid, bodypart, weaponid);
			}

			if(pData[playerid][pAdminDuty] && pData[playerid][pAdmin] > 1)
			{
				SetHealth(playerid, 9999);
			}
			pData[playerid][pKiller] = issuerid;
			pData[playerid][pKillerReason] = weaponid;
		}
	}
    return 1;
}


public OnPlayerShootDynamicObject(playerid, weaponid, STREAMER_TAG_OBJECT:objectid, Float:x, Float:y, Float:z)
{
	if(IsPlayerNPC(playerid))
        return 1;

	if(!IsPlayerConnected(playerid))
		return 1;

	if (!IsPlayerInEvent(playerid))
	{
		if(GetWeapon(playerid) == weaponid)
		{
			new slot = g_aWeaponSlots[weaponid];

			if(--AccountData[playerid][pAmmo][slot] <= 0) {
				HoldWeapon(playerid, weaponid);
				ResetWeapon(playerid, weaponid);

				ShowDiplay(playerid, "WEAPON", sprintf("Press ~r~F~w~ to reload ~y~%s.", ReturnWeaponName(weaponid)), 4);
			}
		}
	}
	return 1;
}

hook OnPlayerGiveDamage(playerid, damagedid, Float:amount, weaponid, bodypart)
{
    new Float:health,
		Float:armour;

	GetPlayerHealth(damagedid, health);
	GetPlayerArmour(damagedid, armour);
    if(weaponid == 9 && pData[playerid][pAdmin] < 1)
    {
	    if(pData[playerid][pChainshaw] < 3)
	    {
		    pData[playerid][pChainshaw]++;
		    SetPlayerHealth(damagedid, health);
		    SetPlayerArmour(damagedid, armour);
		}
		else
		{
		    SendClientMessageToAllEx(COLOR_RED, "BotCmd: %s has been kicked from the server, reason: Abusing Chainsaw!", GetName(playerid));
			KickEx(playerid);
		}
	}
	if(amount >= 82.50 && weaponid != 34) {
		SendClientMessage(playerid, COLOR_WHITE, "Stop cheating (Global kill #2).");
		KickEx(playerid);
		return true;
	}	
	if(amount < 0) {
		SendClientMessage(playerid, COLOR_WHITE, "Stop cheating (Global kill #1).");
		KickEx(playerid);
		return true;
	}	
    // if(weaponid == 0)
    // {
	// 	if(pData[playerid][pArmour] > 100)
	// 	{
	// 		SetArmour(playerid, 100);
	// 	}
	// 	if(pData[playerid][pArmour] < 0)
	// 	{
	// 		SetArmour(playerid, 0);
	// 	}
	// 	SetPlayerHealth(damagedid, health);
	// }	
	return 1;
}

public OnPlayerUpdate(playerid)
{
	//Adminduty
    new Astr[300];
	new Float: R12[4];
	GetPlayerPos(playerid, R12[0], R12[1], R12[2]);
	GetPlayerFacingAngle(playerid, R12[3]);
    format(Astr, sizeof(Astr), "%s", pData[playerid][pAdminname]);
    PlayerTextDrawSetString(playerid, AdutyTD[playerid][0], Astr);

    format(Astr, sizeof(Astr), "~r~~h~X : ~w~%.4f ~r~~h~Y : ~w~%.4f ~r~~h~Z : ~w~%.4f ~r~~h~A : ~w~%.4f", R12[0], R12[1], R12[2], R12[3]);
    PlayerTextDrawSetString(playerid, AdutyTD[playerid][2], Astr);

    format(Astr, sizeof(Astr), "~r~~h~Interior : ~w~%d ~r~~h~Virtual World : ~w~%d", GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid));
    PlayerTextDrawSetString(playerid, AdutyTD[playerid][3], Astr);
    
	//SAPD Tazer/Taser
	UpdateTazer(playerid);
	
	//SAPD Road Spike
	CheckPlayerInSpike(playerid);

	//AntiCheat
	pData[playerid][pLastUpdate] = gettime();

	//Mask System
	if(pData[playerid][pMaskOn] == 1)
	{
        for(new i = 0; i < MAX_PLAYERS; i++)
        {
            if(AccountData[i][pSpawned])
            {
                new name[MAX_PLAYERS + 1];
                new Float: health, Float: armour;
                GetPlayerHealth(playerid, health), GetPlayerArmour(playerid, armour);

                if(AccountData[i][pMaskOn]) format(name, sizeof(name), "Stranger #%d\nH:["RED_E"%.1f"WHITE_E"] A:["BLUE_E"%.1f"WHITE_E"]", AccountData[i][pMaskID], health, armour);
                else format(name, sizeof(name), "%s", ReturnName(i));
            }
        }
	}

	//Speedcam
	GetSpeedCam(playerid);
	return 1;
}

ResetVehicle(vehicleid)
{
    if(1 <= vehicleid <= MAX_VEHICLES)
    {
		if(IsValidDynamicObject(CoreVehicles[vehicleid][vehSirenObject]))
		DestroyDynamicObject(CoreVehicles[vehicleid][vehSirenObject]);
		
		CoreVehicles[vehicleid][vehSirenObject] = INVALID_STREAMER_ID;

		KillTimer(FlashTime[vehicleid]);

    }
    return 1;
}

task VehicleUpdate[40000]()
{
	for (new i = 1; i != MAX_VEHICLES; i ++) if(IsEngineVehicle(i) && GetEngineStatus(i))
    {
        if(GetVehicleFuel(i) > 0)
        {
			new fuel = GetVehicleFuel(i);
            SetVehicleFuel(i, fuel - 1);

            if(GetVehicleFuel(i) >= 1 && GetVehicleFuel(i) <= 15)
            {
               Info(GetVehicleDriver(i), "The vehicle is about to run out of petrol, Please go to Gas Station");
            }
        }
        if(GetVehicleFuel(i) <= 0)
        {
            SetVehicleFuel(i, 0);
            SwitchVehicleEngine(i, false);
        }
    }
	foreach(new ii : PVehicles)
	{
		if(IsValidVehicle(pvData[ii][cVeh]))
		{
			if(pvData[ii][cPlateTime] != 0 && pvData[ii][cPlateTime] <= gettime())
			{
				format(pvData[ii][cPlate], 32, "DP-None-RP");
				SetVehicleNumberPlate(pvData[ii][cVeh], pvData[ii][cPlate]);
				pvData[ii][cPlateTime] = 0;
			}
			if(pvData[ii][cRent] != 0 && pvData[ii][cRent] <= gettime())
			{
				pvData[ii][cRent] = 0;
				new query[128];
				mysql_format(g_SQL, query, sizeof(query), "DELETE FROM vehicle WHERE id = '%d'", pvData[ii][cID]);
				mysql_tquery(g_SQL, query);
				if(IsValidVehicle(pvData[ii][cVeh])) DestroyVehicle(pvData[ii][cVeh]);
				pvData[ii][cVeh] = INVALID_VEHICLE_ID;
				Iter_SafeRemove(PVehicles, ii, ii);
			}
		}
		if(pvData[ii][cClaimTime] != 0 && pvData[ii][cClaimTime] <= gettime())
		{
			pvData[ii][cClaimTime] = 0;
		}
	}
}

public OnVehicleDeath(vehicleid, killerid)
{
	// foreach(new i : PVehicles)
	// {
	// 	if(pvData[i][cVeh] == vehicleid)
	// 	{
	// 		pvData[i][cDeath] = gettime() + 10;
	// 	}
	// }	
	return 1;
}

public OnVehicleSpawn(vehicleid)
{
	foreach(new i : Player)
	{	
		if(vehicleid == pData[i][pTrailer]) 
		{
			if(IsValidVehicle(vehicleid))
				DestroyVehicle(vehicleid);
			pData[i][pTrailer] = 0;
		}
		if(vehicleid == pData[i][pKendaraanKerja]) 
		{
			if(IsValidVehicle(vehicleid))
				DestroyVehicle(vehicleid);
			pData[i][pKendaraanKerja] = 0;
		}											
	    if(AdminVehicle{i})
	    {
	        DestroyVehicle(i);
	        AdminVehicle{i} = false;
		}		
		ResetVehicle(vehicleid);		
	}	
	
	foreach(new fvid : FactionVeh)
    {
		if(Iter_Contains(FactionVeh, fvid))
		{
			if(vehicleid == FactionVehicle[fvid][fvVeh])
			{
                FactionVehicle[fvid][fvPosX] = 0;
                FactionVehicle[fvid][fvPosY] = 0;
                FactionVehicle[fvid][fvPosZ] = 0;
                FactionVehicle[fvid][fvPosA] = 0;

                if(IsValidVehicle(FactionVehicle[fvid][fvVeh]))
                    DestroyVehicle(FactionVehicle[fvid][fvVeh]);

                FactionVehicle[fvid][fvVeh] = 0;
                FactionVehicle[fvid][fvFaction] = 0;

                Iter_Remove(FactionVeh, fvid);
                return 1;
			}
		}
	  	new panels, doors, lights, tires;

		if(IsValidDynamicObject(CoreVehicles[vehicleid][vehSirenObject]))
			DestroyDynamicObject(CoreVehicles[vehicleid][vehSirenObject]);

	    CoreVehicles[vehicleid][vehSirenObject] = INVALID_STREAMER_ID;

		KillTimer(FlashTime[vehicleid]);

		GetVehicleDamageStatus(vehicleid, panels, doors, lights, tires);
	    UpdateVehicleDamageStatus(vehicleid, panels, doors, 0, tires);		
    }   
    
	foreach(new ii : PVehicles)
	{
		if(vehicleid == pvData[ii][cVeh] && pvData[ii][cPark] == -1)
		{
			if(pvData[ii][cInsu] > 0)
    		{
				pvData[ii][cInsu]--;
				pvData[ii][cClaim] = 1;
				pvData[ii][cClaimTime] = gettime() + (1 * 10);
				foreach(new pid : Player) if (pvData[ii][cOwner] == pData[pid][pID])
        		{
            		Info(pid, "Your vehicle is destroyed and goes under insurance and your luggage is lost 1.");
				}
				for(new idx = 0; idx < 5; idx ++)
				{
				    if(pvData[ii][cToyID][idx] != 0)
				    {
						DestroyDynamicObject(pvData[ii][cToy][idx]);
					}
				}

				if(IsValidVehicle(pvData[ii][cVeh]))
					DestroyVehicle(pvData[ii][cVeh]);

				pvData[ii][cVeh] = INVALID_VEHICLE_ID;
			}
			return 1;
		}
	}	

    foreach(new i : PVehicles)
    {
        if(pvData[i][cVeh] == vehicleid && pvData[i][cPark] == -1)
        {       	
    	    pvData[i][cClaim] = 1;
            pvData[i][cClaimTime] = gettime() + (1 * 10);
			foreach(new pid : Player) if (pvData[i][cOwner] == pData[pid][pID])
			{
				Info(pid, "Your vehicle is destroyed and goes under insurance and your luggage is lost 2.");
			}

			for(new idx = 0; idx < 5; idx ++)
			{
				if(pvData[i][cToyID][idx] != 0)
				{
					DestroyDynamicObject(pvData[i][cToy][idx]);
				}
			}

            if(IsValidVehicle(pvData[i][cVeh]))
                DestroyVehicle(pvData[i][cVeh]);

            
            pvData[i][cVeh] = INVALID_VEHICLE_ID;							
        }        
    }  
	return 1;
}



forward AppuieJump(playerid);
public AppuieJump(playerid)
{
    AntiBHOP[playerid] = 0;
    ClearAnimations(playerid);
    return 1;
}
forward AppuiePasJump(playerid);
public AppuiePasJump(playerid)
{
    AntiBHOP[playerid] = 0;
    return 1;
}

public OnVehicleSirenStateChange(playerid, vehicleid, newstate)
{
	if(IsSAPDCar(vehicleid) || IsSAGSCar(vehicleid) || IsSAMDCar(vehicleid))
	{
		if(newstate)
	    {
			new engine, lights, alarm, doors, bonnet, boot, objective, tires;
			GetVehicleParamsEx(vehicleid,engine,lights,alarm,doors,bonnet,boot,objective);
			SetVehicleParamsEx(vehicleid,engine,1,alarm,doors,bonnet,boot,objective);
			UpdateVehicleDamageStatus(vehicleid, 0, 0, 0, tires);

	        FlashTime[vehicleid] = SetTimerEx("OnLightFlash", flashtime, true, "d", vehicleid);
			if(GetVehicleModel(vehicleid) == 560 && pData[playerid][pFaction] == 1)
			{
				CoreVehicles[vehicleid][vehSirenObject] = CreateDynamicObject(18646,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,300.0,300.0);
				AttachDynamicObjectToVehicle(CoreVehicles[vehicleid][vehSirenObject], vehicleid, -0.610, 0.210, 0.860, 0.000, 0.000, 0.000);
			}
			if(GetVehicleModel(vehicleid) == 468 && pData[playerid][pFaction] == 1)
			{
				CoreVehicles[vehicleid][vehSirenObject] = CreateDynamicObject(18646,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,300.0,300.0);
				AttachDynamicObjectToVehicle(CoreVehicles[vehicleid][vehSirenObject], vehicleid, 0.000, -0.910, 0.410, 0.000, 0.000, 0.000);
			}
			if(GetVehicleModel(vehicleid) == 522 && pData[playerid][pFaction] == 1)
			{
				CoreVehicles[vehicleid][vehSirenObject] = CreateDynamicObject(18646,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,300.0,300.0);
				AttachDynamicObjectToVehicle(CoreVehicles[vehicleid][vehSirenObject], vehicleid, 0.000, -1.020, 0.620, 0.000, 0.000, 0.000);
			}
			if(GetVehicleModel(vehicleid) == 541 && pData[playerid][pFaction] == 1)
			{
				CoreVehicles[vehicleid][vehSirenObject] = CreateDynamicObject(18646,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,300.0,300.0);
				AttachDynamicObjectToVehicle(CoreVehicles[vehicleid][vehSirenObject], vehicleid, 0.000, 0.130, 0.700, 0.000, 0.000, 0.000);
			}
			if(GetVehicleModel(vehicleid) == 426 && pData[playerid][pFaction] == 3)
            {
                CoreVehicles[vehicleid][vehSirenObject] = CreateDynamicObject(11701,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,300.0,300.0);
				AttachDynamicObjectToVehicle(CoreVehicles[vehicleid][vehSirenObject], vehicleid, 0.000, -0.480, 0.860, 0.000, 0.000, 0.000);
            }	        
	    }
	    if(!newstate)
	    {
	      	new panels, doors, lights, tires;

			if(IsValidDynamicObject(CoreVehicles[vehicleid][vehSirenObject]))
				DestroyDynamicObject(CoreVehicles[vehicleid][vehSirenObject]);
	    
	        CoreVehicles[vehicleid][vehSirenObject] = INVALID_STREAMER_ID;

			KillTimer(FlashTime[vehicleid]);

			GetVehicleDamageStatus(vehicleid, panels, doors, lights, tires);
	        UpdateVehicleDamageStatus(vehicleid, panels, doors, 0, tires);
	    }
	}
    return 1;
}

/*
public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{ 
    if (dialogid == 0)
	{
        if (response) 
		{
            SetPlayerSkin(playerid, listitem);
            GameTextForPlayer(playerid, "~g~Skin Changed!", 3000, 3);
        }
    }
	if(dialogid == 1) 
	{
		if (response) 
		{
			if (GetMoney(playerid) < WEAPON_SHOP[listitem][WEAPON_PRICE]) 
			{
				SendClientMessage(playerid, 0xAA0000FF, "Not enough money to purchase this gun!");
				return callcmd::weapons(playerid);
			}
			
			GivePlayerMoney(playerid, -WEAPON_SHOP[listitem][WEAPON_PRICE]);
			GivePlayerWeapon(playerid, WEAPON_SHOP[listitem][WEAPON_ID], WEAPON_SHOP[listitem][WEAPON_AMMO]);
			
			GameTextForPlayer(playerid, "~g~Gun Purchased!", 3000, 3);
		}
	}
    return 1;
} */

//command
CMD:stopbombomcar(playerid, params[])
{
    if(!IsPlayerConnected(playerid)) return 1;

    if(playerBombomCar[playerid] == INVALID_VEHICLE_ID)
    {
        SendClientMessage(playerid, -1, "Kamu belum memanggil bom-bom car!");
        return 1;
    }
	PlayerTextDrawHide(playerid, InfoText[playerid][0]);
	
	bombomCarTimerValue[playerid] = 0;
    DestroyVehicle(playerBombomCar[playerid]);
    playerBombomCar[playerid] = INVALID_VEHICLE_ID;

    if(bombomCarTimer[playerid] != 0)
    {
        KillTimer(bombomCarTimer[playerid]);
        bombomCarTimer[playerid] = 0;
    }
	if(bombomCarTimerEnd[playerid] != 0)
    {
        KillTimer(bombomCarTimerEnd[playerid]);
        bombomCarTimerEnd[playerid] = 0;
    }

    SendClientMessage(playerid, -1, "Bom-bom car kamu sudah dihancurkan.");
    return 1;
}

CMD:startbombomcar(playerid, params[])
{
	if(!IsPlayerInRangeOfPoint(playerid, 50.0, 386.84,-2017.80,7.83)) return SendClientMessage(playerid, -1, "Anda tidak di tempat bombomcar");
    if(!IsPlayerConnected(playerid)) return 1;

    if(playerBombomCar[playerid] != INVALID_VEHICLE_ID)
    {
        SendClientMessage(playerid, -1, "Kamu sudah memanggil bom-bom car! Tunggu sampai hancur.");
        return 1;
    }

    playerBombomCar[playerid] = CreateVehicle(
        571,
        386.84,
		-2017.80,
		7.83,
		174.68,
        -1, -1, 0
    );

    if(playerBombomCar[playerid] != INVALID_VEHICLE_ID)
    {
        PutPlayerInVehicle(playerid, playerBombomCar[playerid], 0);
        SendClientMessage(playerid, -1, "Bom-bom car kamu sudah terspawn!");
		bombomCarTimerValue[playerid] = TIMER_BOMBOMCAR * 60;

        bombomCarTimer[playerid] = SetTimerEx("DestroyPlayerBombomCar", 1000, true, "i", playerid);
    }
    else
    {
        SendClientMessage(playerid, -1, "Gagal membuat bom-bom car!");
    }
    return 1;
}

forward DestroyPlayerBombomCar(playerid);
public DestroyPlayerBombomCar(playerid)
{
    if (bombomCarTimerValue[playerid] > 0)
    {
        bombomCarTimerValue[playerid]--;

        if (bombomCarTimerValue[playerid] > 0)
        {
            static string[512];
            new hours, minutes, seconds;
            GetElapsedTime(bombomCarTimerValue[playerid], hours, minutes, seconds);
            format(string, sizeof string, "Waktu BombomCar ada~n~tersisa %02d menit %02d detik", minutes, seconds);
            PlayerTextDrawSetString(playerid, InfoText[playerid][0], string);
            PlayerTextDrawShow(playerid, InfoText[playerid][0]);
        }
        else
        {
			PlayerTextDrawHide(playerid, InfoText[playerid][0]);
			KillTimer(bombomCarTimer[playerid]);
			bombomCarTimer[playerid] = 0;
			bombomCarTimerValue[playerid] = 0;

			SendClientMessage(playerid, -1, "Bom-bom car kamu akan di hancurkan otomatis dalam 15 detik.");
			bombomCarTimerEnd[playerid] = SetTimerEx("DestroyPlayerBombomCarEnd", 15000, false, "i", playerid);
        }
    }
    return 1;
}
forward DestroyPlayerBombomCarEnd(playerid);
public DestroyPlayerBombomCarEnd(playerid)
{
	if(playerBombomCar[playerid] != INVALID_VEHICLE_ID)
    {
        DestroyVehicle(playerBombomCar[playerid]);
        playerBombomCar[playerid] = INVALID_VEHICLE_ID;
        SendClientMessage(playerid, -1, "Bom-bom car kamu sudah dihancurkan otomatis.");
    }
	bombomCarTimerEnd[playerid] = 0;
	return 1;
}

stock Float:GetPlayerDistanceFromPlayer(playerid, targetid)
{
    new Float:x1, Float:y1, Float:z1;
    new Float:x2, Float:y2, Float:z2;

    GetPlayerPos(playerid, x1, y1, z1);
    GetPlayerPos(targetid, x2, y2, z2);

    return floatsqroot(
        floatpower(x1 - x2, 2) +
        floatpower(y1 - y2, 2) +
        floatpower(z1 - z2, 2)
    );
}

CMD:chatai(playerid, params[])
{
    new text[256], prompt[256];
    new pos = strfind(params, "&");
    if(pos == -1)
    {
        Usage(playerid, "/chatai (text) & (prompt)");
        return 1;
    }
    strmid(text, params, 0, pos, sizeof(text));
    strmid(prompt, params, pos + 1, strlen(params), sizeof(prompt));
    EncodeURL(text);
    EncodeURL(prompt);
    Info(playerid, "(VelastraAI) sedang mencoba menjawab pertanyaanmu...");
    new url[512];
    format(url, sizeof(url), "api.deline.web.id/ai/openai?text=%s&prompt=%s", text, prompt);
    HTTP(playerid, HTTP_GET, url, "", "aijawab");
    return 1;
}
forward aijawab(index, response_code, data[]);
public aijawab(index, response_code, data[])
{
    if(response_code != 200)
    {
        Error(index, "VelastraAI tidak menjawab.");
        return 1;
    }
    new result[2048];
    if(!ExtractResult(data, result))
    {
        SendClientMessage(index, -1, "VelastraAI gagal membaca jawaban.");
        return 1;
    }
    SendClientMessage(index, COLOR_YELLOW, "VelastraAI:");
    SendLongMessage(index, result);
    return 1;
}
stock ExtractResult(source[], dest[])
{
    new start = strfind(source, "\"result\": \"");
    if(start == -1) return 0;
    start += strlen("\"result\": \"");
    new len = strlen(source);
    new end;
    for(new i = start; i < len; i++)
    {
        if(source[i] == '"')
        {
            end = i;
            break;
        }
    }
    if(end == 0) return 0;
    strmid(dest, source, start, end, 2048);
    return 1;
}
stock SendLongMessage(playerid, text[])
{
    new len = strlen(text);
    new str[145];
    for(new i = 0; i < len; i += 144)
    {
        strmid(str, text, i, i+144, sizeof(str));
        SendClientMessage(playerid, -1, str);
    }
}
stock EncodeURL(str[])
{
    for(new i = 0; i < strlen(str); i++)
    {
        if(str[i] == ' ')
        {
            str[i] = '+';
        }
    }
}

stock SendDiscordMessage(channel, message[])
{
	new DCC_Channel:ChannelId;
	switch(channel)
	{
		//==[ Log Join & Leave ]
		case 0:
		{
			ChannelId = DCC_FindChannelById("-");
			DCC_SendChannelMessage(ChannelId, message);
			return 1;
		}
		//==[ Log Command ]
		case 1:
		{
			ChannelId = DCC_FindChannelById("-");
			DCC_SendChannelMessage(ChannelId, message);
			return 1;
		}
		//==[ Log Chat IC ]
		case 2:
		{
			ChannelId = DCC_FindChannelById("1473742289493823552");
			DCC_SendChannelMessage(ChannelId, message);
			return 1;
		}
		//==[ Warning & Banned ]
		case 3:
		{
			ChannelId = DCC_FindChannelById("1307049308037709846");
			DCC_SendChannelMessage(ChannelId, message);
			return 1;
		}
		//==[ Log Death ]
		case 4:
		{
			ChannelId = DCC_FindChannelById("-");
			DCC_SendChannelMessage(ChannelId, message);
			return 1;
		}
		//==[ Ucp ]
		case 5:
		{
			ChannelId = DCC_FindChannelById("1473742289493823552");
			DCC_SendChannelMessage(ChannelId, message);
			return 1;
		}
		case 6://Korup
		{
			ChannelId = DCC_FindChannelById("-");
			DCC_SendChannelMessage(ChannelId, message);
			return 1;
		}
		case 7://Register
		{
			ChannelId = DCC_FindChannelById("1473742289493823552");
			DCC_SendChannelMessage(ChannelId, message);
			return 1;
		}
		case 8://Bot Admin
		{
			ChannelId = DCC_FindChannelById("-");
			DCC_SendChannelMessage(ChannelId, message);
			return 1;
		}
		//==[ Log buys ]
		case 9:
		{
			ChannelId = DCC_FindChannelById("-");
			DCC_SendChannelMessage(ChannelId, message);
			return 1;
		}
		//==[ Log CMD Admin ]
		case 10:
		{
			ChannelId = DCC_FindChannelById("-");
			DCC_SendChannelMessage(ChannelId, message);
			return 1;
		}
		//==[ LOG WEAPON ]==
		case 11:
		{
			ChannelId = DCC_FindChannelById("-");
			DCC_SendChannelMessage(ChannelId, message);
			return 1;
		}
		case 12:
		{
			ChannelId = DCC_FindChannelById("-");
			DCC_SendChannelMessage(ChannelId, message);
			return 1;
		}									
	}
	return 1;
}
