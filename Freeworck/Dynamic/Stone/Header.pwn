#define         MAX_STONES_BINS    (50)

enum stoneData {
	stoneID,
	stoneExists,
 	stoneModel,
	stoneCapacity,
	Float:stonePos[4],
	stoneInterior,
	stoneWorld,
	Text3D:stoneText3D,
	stoneObject,
	stoneArea
};
new StoneData[MAX_STONES_BINS][stoneData],
	Iterator:Stones<MAX_STONES_BINS + 1>;
