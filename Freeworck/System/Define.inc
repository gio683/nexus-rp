// Server Define
#define TEXT_GAMEMODE	"NRP V1.5"
#define TEXT_WEBURL		"https://dc.gg/nxrp"
#define TEXT_LANGUAGE	"English"
#define SERVER_BOT      "NRP"
#define SERVER_NAME     "Nexus"

// MySQL configuration
 #define		MYSQL_HOST		    "103.59.160.111"
 #define		MYSQL_USER 			"u187_ILmcy5r9lg"
 #define		MYSQL_PASSWORD 		"IrMHDURyZUiPC=YMh.p+QfMd"
 #define		MYSQL_DATABASE 		"s187_ogisamp"

//#define		MYSQL_HOST 			"localhost"
//#define		MYSQL_USER 			"root"
//#define		MYSQL_PASSWORD 		""
//#define		MYSQL_DATABASE 		"database"

// how many seconds until it kicks the player for taking too long to login
#define		SECONDS_TO_LOGIN 	200

// default spawn point: Maria Beach (Be diligent in praying and performing prayers)
#define 	DEFAULT_POS_X 		521.51
#define 	DEFAULT_POS_Y 		-1813.01
#define 	DEFAULT_POS_Z 		6.57
#define 	DEFAULT_POS_A 		90.21

//Android Client Check
#define IsPlayerAndroid(%0) !GetPVarInt(%0, "NotAndroid")

#define Loop(%0,%1,%2) for(new %0 = %2; %0 < %1; %0++)

//faction type
#define FACTION_POLICE                                              (1)
#define FACTION_MEDIC                                               (2)
#define FACTION_GOV                                                 (3)
#define FACTION_TRANSPORT                                           (4)
#define FACTION_PEDAGANG                                            (5)
#define FACTION_MECHANIC                                            (7)
#define LIMIT_PER_PLAYER 3
#define GetPlayerSQLID(%0)              AccountData[%0][pID]
#define ReturnAdminName(%0)             AccountData[%0][pAdminname]
#define CheckAdmin(%0,%1)               AccountData[%0][pAdmin] < %1
#define GetMoney(%0)                    Inventory_Count(%0, "Money")
#define GetDirtyMoney(%0)               Inventory_Count(%0, "Dirty Money")

// Message
#define function%0(%1) forward %0(%1); public %0(%1)
#define Function:%0(%1) forward %0(%1); public %0(%1)
#define Servers(%1,%2) SendClientMessageEx(%1, ARWIN, ""WHITE_E""%2)
#define Info(%1,%2) SendClientMessageEx(%1, ARWIN, ""WHITE_E""%2)
#define SendCustomMessage(%0,%1,%2)     SendClientMessageEx(%0, COLOR_ARWIN, %1": "WHITE_E""%2)
#define Vehicle(%1,%2) SendClientMessageEx(%1, ARWIN, ""WHITE_E""%2)
#define Usage(%1,%2) SendClientMessage(%1, ARWIN, ""GREY_E""WHITE_E""%2)
#define Error(%1,%2) SendClientMessageEx(%1, COLOR_GREY3, "{8B0000}[Error]: "WHITE_E""%2)
#define AdminCMD(%1,%2) SendClientMessageEx(%1, COLOR_YELLOW , "{C6E2FF}[AdmCmd]: "%2)
#define Succes(%1,%2) SendClientMessageEx(%1, COLOR_GREEN , ""WHITE_E""%2)
#define Gps(%1,%2) SendClientMessageEx(%1, COLOR_GREY3, ""COLOR_GPS"[GPS]: "WHITE_E""%2)
#define SamdInfo(%1,%2) SendClientMessageEx(%1, COLOR_ARWIN, "SAMD: "WHITE_E""%2)
#define PermissionError(%0) SendClientMessage(%0, COLOR_RED, "You do not have access to perform this command!")
#define SCM SendClientMessage
#define Action(%1,%2) SendClientMessageEx(%1, COLOR_WHITE, "ACTION :  {D0AEEB}"%2)
#define SM(%0,%1) \
    SendClientMessageEx(%0, COLOR_YELLOW, "»"WHITE_E" "%1)

#define PRESSED(%0) \
    (((newkeys & (%0)) == (%0)) && ((oldkeys & (%0)) != (%0)))

//Converter
#define minplus(%1) \
        (((%1) < 0) ? (-(%1)) : ((%1)))

// AntiCaps
#define UpperToLower(%1) for( new ToLowerChar; ToLowerChar < strlen( %1 ); ToLowerChar ++ ) if ( %1[ ToLowerChar ]> 64 && %1[ ToLowerChar ] < 91 ) %1[ ToLowerChar ] += 32

RGBAToARGB(rgba)
    return rgba >>> 8 | rgba << 24;

// Banneds
const BAN_MASK = (-1 << (32 - (/*this is the CIDR ip detection range [def: 26]*/26)));

//---------[ Define Faction ]-----
#define SAPD	1		//locker 1573.26, -1652.93, -40.59
#define	SAGS	2		// 1464.10, -1790.31, 2349.68
#define SAMD	3		// -1100.25, 1980.02, -58.91
#define SANEW	4		// 256.14, 1776.99, 701.08
//---------[ JOB ]---------//
#define BOX_INDEX            9 // Index Box Barang

// Prefix Cmd
#define DISCORD_CMD_PREFIX '!'

#define forex(%0,%1) for(new %0 = 0; %0 < %1; %0++)

new g_player_listitem[MAX_PLAYERS][500];
new g_ListedItems[MAX_PLAYERS][500];
new player_mysql_page[MAX_PLAYERS];
#define GetPlayerListitemValue(%0,%1)       g_player_listitem[%0][%1]
#define SetPlayerListitemValue(%0,%1,%2)    g_player_listitem[%0][%1] = %2
new Float:Degree[MAX_PLAYERS], Float:SelAngle[MAX_PLAYERS], Float:lX[MAX_PLAYERS], Float:lY[MAX_PLAYERS], Float:lZ[MAX_PLAYERS];
// Windosi Include

// Weapon Skills
new const g_aWeaponSlots[] = {
	0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 10, 10, 10, 10, 10, 10, 8, 8, 8, 0, 0, 0, 2, 2, 2, 3, 3, 3, 4, 4, 5, 5, 4, 6, 6, 7, 7, 7, 7, 8, 12, 9, 9, 9, 11, 11, 11
};
#define NORMAL_SKILL                                                (1)
#define MEDIUM_SKILL                                                (2)
#define FULL_SKILL                                                  (3)

// Siren states
#define SIREN_STATE_ON 				 1 // On 
#define SIREN_STATE_OFF				 0 // Off
#define SIREN_STATE_NOT_INSTALLED 	-1 // Not installed - means, that the siren was not set in AddStaticVehicleEx/CreateVehicle functions (parameter addsiren = 0).

#define InstallVehicleSiren(%1) SetVehicleSirenState(%1, SIREN_STATE_OFF)
#define UninstallVehicleSiren(%1) SetVehicleSirenState(%1, SIREN_STATE_NOT_INSTALLED)

#define MODEL_SELECTION_MOD             1

//ApplyAnimnationEx Player Var
new RecentAnim[MAX_PLAYERS];

//event
new eventJoin[MAX_PLAYERS] = {0, ...}, eventTeams[MAX_PLAYERS] = {0, ...}, eventWaitingSpawn[MAX_PLAYERS] = {0, ...}, eventCheckpoint[MAX_PLAYERS] = {0, ...}, Text:eventTextdraws[8], eventMessageText[4][128], Timer:haupdate[MAX_PLAYERS];
#define IsPlayerInEvent(%0)                                     eventJoin[%0]

//invoice
#define MAX_PLAYER_INVOICES             50
enum invoiceData
{
    invoiceID,
    invoiceExists,
    invoiceFee,
    invoiceFaction,
    invoiceDate[36],
    invoiceReason[64],
    invoiceBy,
};
new InvoiceData[MAX_PLAYERS][MAX_PLAYER_INVOICES][invoiceData];

//selection
#define MODEL_SELECTION_Barricade           1
#define MODEL_SELECTION_SAPDWar             2
#define MODEL_SELECTION_SAPDFemale          3
#define MODEL_SELECTION_SAPDMaleNorml       4
#define MODEL_SELECTION_SAPDFemaleNormal    5
#define MODEL_SELECTION_SAMDMALE            6
#define MODEL_SELECTION_SAMDFEMALE          7
#define MODEL_SELECTION_LOUNGEMALE          8
#define MODEL_SELECTION_LOUNGEFEMALE        9
#define MODEL_SELECTION_MECHANICMALE        10
#define MODEL_SELECTION_MECHANICFEMALE      11
#define MODEL_SELECTION_MODSHOP             12
// enum _:E_MODEL_SELECTION {
//     MODEL_SELECTION_SKINS,
//     MODEL_SELECTION_ADD_SKIN,
//     MODEL_SELECTION_FACTION_SKINS,    
//     MODEL_SELECTION_FACTION_SKIN
// }

//system vehicle
#define MAX_PRIVATE_VEHICLE 1000
#define MAX_PLAYER_VEHICLE 2

//kepemilikan
#define MAX_OWN_COMMERCIAL          (1)

//system inve
#define MAX_INVENTORY                   (20)
#define MAX_INVENTORY_KILLO             (75.0)
#define MAX_INVENTORY2                  (10)
#define MAX_WAREHOUSE_STORAGE           (10)
#define MAX_FACTION_STORAGE             (15)
#define MAX_FACTIONS                    (50)
#define MAX_HOUSES                      (500)
#define MAX_HOUSE_STORAGE               (10)
#define MAX_DYNAMIC_BERANGKAS           (100)
#define MAX_CAR_STORAGE                 (15)
#define MAX_LISTED_ITEMS                (10)
#define MAX_DROPPED_ITEMS               (300)
#define MAX_REPORTS                     (50)
#define MAX_PHONECONTACTS               (50)

enum inventoryData 
{
    invExists,
    invID,
    invItem[32 char],
    invModel,
    invQuantity
};
new InventoryData[MAX_PLAYERS][MAX_INVENTORY][inventoryData];

enum carStorage {
    cItemID,
    cItemExists,
    cItemName[32 char],
    cItemModel,
    cItemQuantity
};
new CarStorage[MAX_PRIVATE_VEHICLE][MAX_CAR_STORAGE][carStorage];

enum wareHouse {
    cItemID,
    cItemExists,
    cItemName[32 char],
    cItemModel,
    cItemQuantity
};
new WareHouse[MAX_PLAYERS][MAX_WAREHOUSE_STORAGE][wareHouse];

enum droppedItems {
    droppedID,
    droppedItem[32],
    droppedPlayer[24],
    droppedModel,
    bool:droppedExists,
    droppedTime,
    droppedQuantity,
    Float:droppedPos[3],
    droppedWeapon,
    droppedAmmo,
    droppedInt,
    droppedWorld,
    droppedObject,
    Text3D:droppedText3D
};
new DroppedItems[MAX_DROPPED_ITEMS][droppedItems],
    Iterator:DroppedItem<MAX_DROPPED_ITEMS + 1>;
new NearestItems[MAX_PLAYERS][MAX_LISTED_ITEMS];    

//sampah masyakart
#define         MAX_GARBAGE_BINS    (100)

enum garbageData {
	garbageID,
	garbageExists,
 	garbageModel,
	garbageCapacity,
	Float:garbagePos[4],
	garbageInterior,
	garbageWorld,
	Text3D:garbageText3D,
	garbageObject
};
new GarbageData[MAX_GARBAGE_BINS][garbageData];


//Color List!
stock const ColorList[] = {
    0x000000FF, 0xF5F5F5FF, 0x2A77A1FF, 0x840410FF, 0x263739FF, 0x86446EFF, 0xD78E10FF, 0x4C75B7FF, 0xBDBEC6FF, 0x5E7072FF,
    0x46597AFF, 0x656A79FF, 0x5D7E8DFF, 0x58595AFF, 0xD6DAD6FF, 0x9CA1A3FF, 0x335F3FFF, 0x730E1AFF, 0x7B0A2AFF, 0x9F9D94FF,
    0x3B4E78FF, 0x732E3EFF, 0x691E3BFF, 0x96918CFF, 0x515459FF, 0x3F3E45FF, 0xA5A9A7FF, 0x635C5AFF, 0x3D4A68FF, 0x979592FF,
    0x421F21FF, 0x5F272BFF, 0x8494ABFF, 0x767B7CFF, 0x646464FF, 0x5A5752FF, 0x252527FF, 0x2D3A35FF, 0x93A396FF, 0x6D7A88FF,
    0x221918FF, 0x6F675FFF, 0x7C1C2AFF, 0x5F0A15FF, 0x193826FF, 0x5D1B20FF, 0x9D9872FF, 0x7A7560FF, 0x989586FF, 0xADB0B0FF,
    0x848988FF, 0x304F45FF, 0x4D6268FF, 0x162248FF, 0x272F4BFF, 0x7D6256FF, 0x9EA4ABFF, 0x9C8D71FF, 0x6D1822FF, 0x4E6881FF,
    0x9C9C98FF, 0x917347FF, 0x661C26FF, 0x949D9FFF, 0xA4A7A5FF, 0x8E8C46FF, 0x341A1EFF, 0x6A7A8CFF, 0xAAAD8EFF, 0xAB988FFF,
    0x851F2EFF, 0x6F8297FF, 0x585853FF, 0x9AA790FF, 0x601A23FF, 0x20202CFF, 0xA4A096FF, 0xAA9D84FF, 0x78222BFF, 0x0E316DFF,
    0x722A3FFF, 0x7B715EFF, 0x741D28FF, 0x1E2E32FF, 0x4D322FFF, 0x7C1B44FF, 0x2E5B20FF, 0x395A83FF, 0x6D2837FF, 0xA7A28FFF,
    0xAFB1B1FF, 0x364155FF, 0x6D6C6EFF, 0x0F6A89FF, 0x204B6BFF, 0x2B3E57FF, 0x9B9F9DFF, 0x6C8495FF, 0x4D8495FF, 0xAE9B7FFF,
    0x406C8FFF, 0x1F253BFF, 0xAB9276FF, 0x134573FF, 0x96816CFF, 0x64686AFF, 0x105082FF, 0xA19983FF, 0x385694FF, 0x525661FF,
    0x7F6956FF, 0x8C929AFF, 0x596E87FF, 0x473532FF, 0x44624FFF, 0x730A27FF, 0x223457FF, 0x640D1BFF, 0xA3ADC6FF, 0x695853FF,
    0x9B8B80FF, 0x620B1CFF, 0x5B5D5EFF, 0x624428FF, 0x731827FF, 0x1B376DFF, 0xEC6AAEFF, 0x000000FF, 0x177517FF, 0x210606FF,
    0x125478FF, 0x452A0DFF, 0x571E1EFF, 0x010701FF, 0x25225AFF, 0x2C89AAFF, 0x8A4DBDFF, 0x35963AFF, 0xB7B7B7FF, 0x464C8DFF,
    0x84888CFF, 0x817867FF, 0x817A26FF, 0x6A506FFF, 0x583E6FFF, 0x8CB972FF, 0x824F78FF, 0x6D276AFF, 0x1E1D13FF, 0x1E1306FF,
    0x1F2518FF, 0x2C4531FF, 0x1E4C99FF, 0x2E5F43FF, 0x1E9948FF, 0x1E9999FF, 0x999976FF, 0x7C8499FF, 0x992E1EFF, 0x2C1E08FF,
    0x142407FF, 0x993E4DFF, 0x1E4C99FF, 0x198181FF, 0x1A292AFF, 0x16616FFF, 0x1B6687FF, 0x6C3F99FF, 0x481A0EFF, 0x7A7399FF,
    0x746D99FF, 0x53387EFF, 0x222407FF, 0x3E190CFF, 0x46210EFF, 0x991E1EFF, 0x8D4C8DFF, 0x805B80FF, 0x7B3E7EFF, 0x3C1737FF,
    0x733517FF, 0x781818FF, 0x83341AFF, 0x8E2F1CFF, 0x7E3E53FF, 0x7C6D7CFF, 0x020C02FF, 0x072407FF, 0x163012FF, 0x16301BFF,
    0x642B4FFF, 0x368452FF, 0x999590FF, 0x818D96FF, 0x99991EFF, 0x7F994CFF, 0x839292FF, 0x788222FF, 0x2B3C99FF, 0x3A3A0BFF,
    0x8A794EFF, 0x0E1F49FF, 0x15371CFF, 0x15273AFF, 0x375775FF, 0x060820FF, 0x071326FF, 0x20394BFF, 0x2C5089FF, 0x15426CFF,
    0x103250FF, 0x241663FF, 0x692015FF, 0x8C8D94FF, 0x516013FF, 0x090F02FF, 0x8C573AFF, 0x52888EFF, 0x995C52FF, 0x99581EFF,
    0x993A63FF, 0x998F4EFF, 0x99311EFF, 0x0D1842FF, 0x521E1EFF, 0x42420DFF, 0x4C991EFF, 0x082A1DFF, 0x96821DFF, 0x197F19FF,
    0x3B141FFF, 0x745217FF, 0x893F8DFF, 0x7E1A6CFF, 0x0B370BFF, 0x27450DFF, 0x071F24FF, 0x784573FF, 0x8A653AFF, 0x732617FF,
    0x319490FF, 0x56941DFF, 0x59163DFF, 0x1B8A2FFF, 0x38160BFF, 0x041804FF, 0x355D8EFF, 0x2E3F5BFF, 0x561A28FF, 0x4E0E27FF,
    0x706C67FF, 0x3B3E42FF, 0x2E2D33FF, 0x7B7E7DFF, 0x4A4442FF, 0x28344EFF, 0x33FF0000
};
new color_string[3256], object_font[200];

//vehicle
enum coreVehicles {
    vehTrash,
    vehBiz,
    vehFamily,
    vehCargo,
    vehObject,
    vehDestroy,
    vehKillerid,
    vehRadio,
    vehURL,
    vehWindowsDown,
    vehSirenOn,
    vehSirenObject    
};
new CoreVehicles[MAX_VEHICLES][coreVehicles];

//bus
#define BUS_SALARY          250
#define MAX_BUS_SPEED       80
new  harga_bus = 1500;

new
    bool:busWorking[MAX_PLAYERS] = {false, ...},
    busRoute[MAX_PLAYERS] = {0, ...},
    busCounter[MAX_PLAYERS] = {0, ...},
    currentBRoute[MAX_PLAYERS] = {0, ...};
#define IsPlayerWorkInBus(%0)       busWorking[%0]
#define SetPlayerWorkInBus(%0)      busWorking[%0]=true
#define StopPlayerWorkInBus(%0)     busWorking[%0]=false

//MULIT PLN
#define MAX_MULTIJOB 20
#define MAX_MEMBER 5

enum E_ElectMultiJob
{
    eltID,
    eltName[50]
};

new eltricData[MAX_MULTIJOB][E_ElectMultiJob],
    Iterator:ELECTRICIAN<MAX_MULTIJOB>;

enum E_Electric
{
    e_Leader,
    e_HaveGroup,
    e_JoinElect,
    e_StartJob,
    e_Member,
    bool:e_InModeElect
};
new ElectricData[MAX_PLAYERS][E_Electric];

//FACTION  VEHCILE
#define MAX_FACTIONVEH 500

enum E_FACTIONVEH
{
    fvVeh,
    fvStolen,
    fvModel,
    fvFaction,
    Float:fvPosX,
    Float:fvPosY,
    Float:fvPosZ,
    Float:fvPosA,
    fvColor1,
    fvColor2
}

new FactionVehicle[MAX_FACTIONVEH][E_FACTIONVEH],
Iterator:FactionVeh<MAX_FACTIONVEH>;

//kontak
enum CONTACTS_DATA {
    cID,
    ContactExists,
    ContactName[30],
    ContactNumber
};
new PhoneContacts[MAX_PLAYERS][MAX_PHONECONTACTS][CONTACTS_DATA];

enum areaData {
    STREAMER_TAG_AREA:areaFarmer[2]
};
new AreaData[areaData];