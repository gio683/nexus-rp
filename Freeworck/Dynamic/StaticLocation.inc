//============================ Location =============================
#define PICKUP_RED     (0xFFCC0000)
#define PICKUP_GREEN     (0xFF00FF00)
#define PICKUP_BLUE   (0xFF3300FF)

stock CreateCirclePickup(color, Float:x, Float:y, Float:z, worldid = -1, interiorid = -1, playerid = -1)
{
    new objectid;
    objectid = CreateDynamicObject(1316, Float:x, Float:y, Float:z - 0.8, 0.0, 0.0, 0.0, worldid, interiorid, playerid, 25.0, 25.0);
    SetDynamicObjectMaterial(objectid, 0, -1, "none", "none", color);

    return objectid;
}


stock Create3DText(message[], Float:x, Float:y, Float:z, worldid = -1, interiorid = -1, playerid = -1)
{

    new objectid;
    objectid = CreateDynamicObject(2659, x, y, z, 0.000000, 0.000000, 0.000000, worldid, interiorid, playerid, 300.00, 300.00); 
    SetDynamicObjectMaterialText(objectid, 0, sprintf("{FFFF00}%s", message), 120, "Fixedsys", 42, 1, 0x00000000, 0x00000000, 1);
    return objectid;
}

enum location_data
{
    locationType,
    Float:locationPosX,
    Float:locationPosY,
    Float:locationPosZ,
    locationText[500],
    locationModel,
    locationArea,
    locationCP,
    locationPickup,
    location3DText
}

enum
{
    LOCATION_CP = 0,
    LOCATION_PICKUP
}

enum 
{
    MODEL_DEFAULT = 0,
    MODEL_FOOTER
}

new LocationData[][location_data] = 
{
    //BALAI KOTA
    // {LOCATION_PICKUP, 1127.7798,-2030.0177,-16.6710,"Dinasker", MODEL_DEFAULT},
    {LOCATION_PICKUP, 1124.2157,-2030.0160,-16.6710,"Warehouse Rental", MODEL_DEFAULT},
    {LOCATION_PICKUP, 395.6922,-1912.4735,7.8359, "Warehouse", MODEL_DEFAULT},

    //ANSUTASI
    {LOCATION_PICKUP, -79.4644,-1557.1416,2.6107, "Impound", MODEL_DEFAULT},

    //IKEA
    {LOCATION_PICKUP, 1139.0760,-991.3610,43.7847, "Sell Items OilMan", MODEL_DEFAULT},
    {LOCATION_PICKUP, 1114.2081,-981.8385,43.7847, "Sell Items Farmer", MODEL_DEFAULT},
    {LOCATION_PICKUP, 1137.0594,-991.4447,43.7847, "Sell Items Butcher", MODEL_DEFAULT},
    {LOCATION_PICKUP, 1134.9763,-991.5973,43.7847, "Sell Items Milk", MODEL_DEFAULT},
    {LOCATION_PICKUP, 1114.0857,-992.9511,43.7847, "Sell Items Reclye", MODEL_DEFAULT},
    {LOCATION_PICKUP, 1113.3087,-985.9955,47.8347, "Sell Items Tailor", MODEL_DEFAULT},
    {LOCATION_PICKUP, 1132.4392,-992.2335,47.8347, "Sell Items Miner", MODEL_DEFAULT},
    {LOCATION_PICKUP, 1114.2571,-995.5453,43.7847, "Sell Items LumberJack", MODEL_DEFAULT},
       
    //LOUNGE
    {LOCATION_PICKUP, 2341.84,942.01,12.41, "Create a Package", MODEL_DEFAULT},
    {LOCATION_PICKUP, 2338.03,943.18,12.41, "Create a Package", MODEL_DEFAULT},
    {LOCATION_PICKUP, 390.9236,-1847.2057,7.9219, "Order Packages", MODEL_DEFAULT},

    //DRACK WORK
    {LOCATION_PICKUP, -771.5418,2417.7898,157.1581, "Membuat barang ilegal", MODEL_DEFAULT},

    //DEALER
    {LOCATION_PICKUP, 1724.4940,-1129.0198,24.1931, "Buy Car", MODEL_DEFAULT},

    //FLEECA
    {LOCATION_PICKUP, 2186.45,920.59,11.52, "ATM MENU", MODEL_DEFAULT},

    //FARMER
    {LOCATION_PICKUP, -1061.6097,-1195.5486,129.8281, "Buy Bibit", MODEL_DEFAULT},
    {LOCATION_PICKUP, 860.8218,-1245.3116,14.7578, "Farmer Process", MODEL_DEFAULT},    
    {LOCATION_PICKUP, 860.8156,-1255.5951,14.7646, "Farmer Process", MODEL_DEFAULT}

};
