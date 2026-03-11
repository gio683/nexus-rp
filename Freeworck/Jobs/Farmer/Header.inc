//plant type
#define PADI        (1)
#define JAGUNG      (2)
#define CABAI       (3)
#define TEBU        (4)
#define MAX_PLANT                   (500)

enum PLANT_DATA
{
    PlantID,
    PlantType,
    PlantTime,
    bool:PlantReady,
    Float:PlantPos[4],
    PlantInt,
    PlantVW,
    PlantObject,
    PlantHarvest,
    PlantExist,
    PlantCP
}
new PlantData[MAX_PLANT][PLANT_DATA],
    Iterator:Plants<MAX_PLANT>;
