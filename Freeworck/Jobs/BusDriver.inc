#include <YSI_Coding\y_hooks>

/*==================================================================== 
	Bus sidejob module 

	Note: 
==================================================================== */


enum array_busRoute
{
	Float:b_x,
	Float:b_y,
	Float:b_z,
	b_time
};


#define MAX_BUSSTOPS (11)

stock const arr_busRoute1[][array_busRoute] = 
{
	{2092.1609,        -2106.1218,        13.3069,         10},         // halte
	{1958.5856,        -2121.5908,        13.0552,        1},         // petunjuk
	{1974.8037,        -2169.4812,        13.0492,        1},         // petunjuk
	{2131.9346,        -2228.7532,        13.0613,        1},         // petunjuk
	{2099.9824,        -2322.5906,        13.0498,        1},         // petunjuk
	{2179.3340,        -2375.6494,        13.0454,        1},         // petunjuk
	{1355.5997,        -2512.4265,        13.0472,        1},         // petunjuk
	{1348.0551,        -2446.7788,        7.3272,        1},         // petunjuk
	{1058.6427,        -1829.4078,        13.5786,        10},         // halte
	{878.1818,        -1767.9624,        13.0541,        1},         // petunjuk
	{533.9337,        -1713.0919,        12.4581,        1},         // petunjuk
	{448.5658,        -1701.6365,        10.2424,        10},         // halte
	{183.7036,        -1591.0743,        13.4738,        1},         // petunjuk
	{-39.8745,        -1512.0022,        1.4907,        1},         // petunjuk
	{-134.9368,        -1324.8606,        1.7390,        1},         // petunjuk
	{-58.4339,        -1345.5098,        10.5824,        1},         // petunjuk
	{-328.3600,        -1777.3539,        16.9579,        1},         // petunjuk
	{-333.2953,        -2186.4426,        28.0796,        10},         // halte
	{-179.2319,        -2410.8406,        35.0254,        1},         // petunjuk
	{-34.7224,        -2654.2825,        42.5790,        10},         // halte
	{-346.9303,        -2789.6582,        60.6243,        1},         // petunjuk
	{-1137.0823,        -2848.7585,        67.3910,        1},         // petunjuk
	{-1768.9767,        -2569.8037,        53.1445,        1},         // petunjuk
	{-1960.6901,        -2552.3352,        38.3141,        1},         // petunjuk
	{-2130.0605,        -2418.6187,        30.1402,        10},         // halte
	{-2186.4868,        -2362.3450,        30.1396,        1},         // petunjuk
	{-2159.8499,        -2307.3789,        30.1396,        1},         // petunjuk
	{-2263.2112,        -2212.9766,        31.2405,        1},         // petunjuk
	{-2092.3906,        -2047.0844,        63.3131,        1},         // petunjuk
	{-1931.8727,        -1802.7346,        31.6810,        10},         // halte
	{-1713.8893,        -1661.0065,        35.9288,        1},         // petunjuk
	{-1491.0319,        -1617.7874,        40.8836,        1},         // petunjuk
	{-1197.4786,        -1829.2640,        59.3602,        1},         // petunjuk
	{-1061.8126,        -1907.7969,        76.9376,        1},         // petunjuk
	{-979.0522,        -1924.1251,        80.0470,        1},         // petunjuk
	{-1138.1720,        -2252.9990,        34.0031,        1},         // petunjuk
	{-1172.4056,        -2527.2759,        66.4686,        1},         // petunjuk
	{-759.4678,        -2435.1995,        67.0326,        1},         // petunjuk
	{-564.6591,        -2167.5112,        39.0988,        1},         // petunjuk
	{-394.5074,        -2196.9556,        52.5105,        1},         // petunjuk
	{-255.1778,        -2073.9922,        36.3031,        1},         // petunjuk
	{-277.5698,        -1868.5973,        23.7487,        1},         // petunjuk
	{-51.6473,        -1601.5254,        2.3463,        10},         // halte
	{-13.7772,        -1521.3053,        1.6481,        1},         // petunjuk
	{164.6711,        -1554.2933,        11.2905,        1},         // petunjuk
	{544.8915,        -1256.3625,        16.2951,        10},         // halte
	{708.4604,        -1134.5079,        16.4620,        1},         // petunjuk
	{1026.4932,        -969.1924,        41.9998,        10},         // halte
	{1313.2789,        -936.9984,        37.8929,        10},         // halte
	{1455.2756,        -964.5986,        35.7032,        1},         // petunjuk
	{1529.9176,        -1012.6146,        42.3261,        1},         // petunjuk
	{1607.7417,        -1271.2621,        43.9181,        1},         // petunjuk
	{1589.9475,        -1459.4042,        28.2582,        1},         // petunjuk
	{1499.3530,        -2114.3645,        13.4433,        1},         // petunjuk
	{1369.7419,        -2142.5413,        13.0532,        1},         // petunjuk
	{1329.4401,        -2393.1047,        13.0472,        1},         // petunjuk
	{1371.6531,        -2660.9006,        13.0543,        1},         // petunjuk
	{2148.9207,        -2645.9326,        13.0496,        1},         // petunjuk
	{2297.3506,        -2260.1731,        13.0468,        1},         // petunjuk
	{2188.7488,        -2172.1765,        13.0556,        1},         // petunjuk
	{2135.4258,        -2211.1960,        13.0533,        1},         // petunjuk
	{2133.5991,        -2149.5503,        13.5469,        1} // finish
};


stock const arr_busRoute2[][array_busRoute] = {
	{2092.5273,        -2107.3130,        12.9901,        10},         // halte2
	{1959.4218,        -2120.9983,        13.0548,        1},         // petunjuk2
	{1973.4012,        -2168.7646,        13.0481,        1},         // petunjuk2
	{2132.5259,        -2227.9890,        13.0603,        1},         // petunjuk2
	{2100.1145,        -2322.9299,        13.0504,        1},         // petunjuk2
	{2178.7524,        -2376.7371,        13.0465,        1},         // petunjuk2
	{1943.8279,        -2667.6992,        6.3155,        1},         // petunjuk2
	{1369.2360,        -2629.3408,        13.0460,        1},         // petunjuk2
	{1356.8207,        -2301.6792,        13.0538,        1},         // petunjuk2
	{1426.4583,        -2299.4790,        13.0545,        1},         // petunjuk2
	{1509.5760,        -2325.3582,        13.0550,        1},         // petunjuk2
	{1534.1776,        -2289.2529,        13.0548,        1},         // petunjuk2
	{1573.4463,        -2297.7156,        13.0276,        1},         // petunjuk2
	{1575.1298,        -2319.5000,        13.0552,        1},         // petunjuk2
	{1682.7249,        -2322.6646,        13.0550,        10},         // halte2
	{1734.8273,        -2306.3518,        13.0468,        1},         // petunjuk2
	{1723.8461,        -2250.9023,        13.0510,        1},         // petunjuk2
	{1683.4639,        -2250.4907,        13.0670,        10},         // halte2
	{1575.2136,        -2253.6541,        13.0537,        1},         // petunjuk2
	{1563.5986,        -2283.4814,        13.0551,        1},         // petunjuk2
	{1523.0044,        -2275.0681,        13.0530,        1},         // petunjuk2
	{1441.3823,        -2245.7852,        13.0529,        1},         // petunjuk2
	{1415.4027,        -2284.0684,        13.0535,        1},         // petunjuk2
	{1360.3669,        -2275.4634,        13.0554,        1},         // petunjuk2
	{1362.9822,        -2182.8943,        13.0548,        1},         // petunjuk2
	{1621.2635,        -2090.6467,        19.3062,        1},         // petunjuk2
	{1635.3220,        -1245.6306,        48.1497,        1},         // petunjuk2
	{1715.9835,        -517.8353,        34.0353,        1},         // petunjuk2
	{1653.5632,        239.0771,        29.6225,        1},         // petunjuk2
	{1809.8154,        812.8147,        10.5459,        1},         // petunjuk2
	{1810.5493,        932.7565,        8.0641,        1},         // petunjuk2
	{1809.4087,        1719.7030,        6.4142,        1},         // petunjuk2
	{1810.0308,        2218.8333,        4.2148,        1},         // petunjuk2
	{1811.3394,        2525.2190,        14.1824,        1},         // petunjuk2
	{1431.2317,        2474.5779,        6.4073,        1},         // petunjuk2
	{1293.6149,        2477.0417,        7.3115,        1},         // petunjuk2
	{1058.1361,        2530.2825,        10.3029,        1},         // petunjuk2
	{774.9253,        2657.6853,        15.8210,        1},         // petunjuk2
	{451.7285,        2665.1753,        56.0502,        1},         // petunjuk2
	{406.9148,        2704.4878,        60.3256,        1},         // petunjuk2
	{150.5157,        2747.8176,        54.7543,        1},         // petunjuk2
	{-75.5397,        2639.7351,        63.5471,        1},         // petunjuk2
	{-184.4055,        2650.9839,        62.7246,        1},         // petunjuk2
	{-200.1389,        2704.2559,        62.2071,        1},         // petunjuk2
	{-241.5299,        2704.3508,        62.2003,        10},         // halte2
	{-375.7094,        2693.3513,        63.5039,        1},         // petunjuk2
	{-616.2849,        2759.4136,        59.6921,        1},         // petunjuk2
	{-757.0708,        2733.7275,        45.4229,        10},         // halte2
	{-1112.5242,        2703.1394,        45.5463,        1},         // petunjuk2
	{-1308.0051,        2656.8782,        49.5272,        1},         // petunjuk2
	{-1387.7423,        2603.8210,        54.8051,        1},         // petunjuk2
	{-1453.8506,        2604.1157,        55.3599,        10},         // halte2
	{-1493.0945,        2613.0649,        55.3582,        1},         // petunjuk2
	{-1508.7258,        2673.2434,        55.3577,        1},         // petunjuk2
	{-1627.9041,        2683.0210,        54.3285,        1},         // petunjuk2
	{-1650.2507,        2726.2734,        58.8591,        1},         // petunjuk2
	{-1817.2549,        2689.5964,        55.6354,        1},         // petunjuk2
	{-1965.7292,        2615.3513,        48.7853,        1},         // petunjuk2
	{-2171.9653,        2677.5637,        53.3906,        1},         // petunjuk2
	{-2589.3630,        2672.8562,        73.6033,        1},         // petunjuk2
	{-2768.8904,        2504.8354,        95.6696,        1},         // petunjuk2
	{-2750.7869,        2346.7864,        72.6854,        1},         // petunjuk2
	{-2693.9199,        2390.5774,        62.6012,        1},         // petunjuk2
	{-2550.1560,        2463.5022,        18.4290,        1},         // petunjuk2
	{-2454.4124,        2329.1328,        4.5068,        1},         // petunjuk2
	{-2351.0447,        2355.2939,        4.6559,        10},         // halte2
	{-2335.2712,        2398.5186,        5.4806,        1},         // petunjuk2
	{-2507.8970,        2432.4729,        16.3374,        1},         // petunjuk2
	{-2684.7170,        2446.9458,        47.1065,        1},         // petunjuk2
	{-2737.6777,        2376.6313,        71.7671,        1},         // petunjuk2
	{-2309.1216,        2633.6875,        54.1197,        1},         // petunjuk2
	{-1916.4042,        2393.1506,        49.7700,        1},         // petunjuk2
	{-1808.5979,        2195.5371,        15.8723,        1},         // petunjuk2
	{-1676.7617,        1978.1176,        19.8638,        1},         // petunjuk2
	{-1674.3271,        1824.3761,        25.4153,        1},         // petunjuk2
	{-1426.6147,        1846.3615,        34.2229,        1},         // petunjuk2
	{-1152.1859,        1777.4799,        39.0996,        1},         // petunjuk2
	{-893.1430,        1665.9004,        26.8240,        1},         // petunjuk2
	{-845.0228,        1615.3340,        26.6311,        1},         // petunjuk2
	{-811.1929,        1607.4052,        26.6318,        1},         // petunjuk2
	{-797.0346,        1535.2329,        26.6335,        1},         // petunjuk2
	{-761.2957,        1525.2761,        26.5340,        1},         // petunjuk2
	{-771.0396,        1494.6420,        24.0049,        1},         // petunjuk2
	{-801.5969,        1495.1929,        20.9621,        10},         // halte2
	{-852.3116,        1480.9335,        16.8550,        1},         // petunjuk2
	{-775.7798,        1290.0563,        13.2798,        1},         // petunjuk2
	{-601.8462,        1151.1029,        7.8760,        1},         // petunjuk2
	{-373.7145,        972.3702,        9.9906,        1},         // petunjuk2
	{-306.8948,        904.1276,        10.1406,        1},         // petunjuk2
	{-280.8355,        814.1616,        14.2382,        1},         // petunjuk2
	{-187.3561,        1078.8606,        19.2650,        10},         // halte2
	{-178.1743,        1195.1384,        19.2553,        1},         // petunjuk2
	{121.9109,        1186.6561,        16.7813,        1},         // petunjuk2
	{182.1510,        1126.2950,        14.6262,        1},         // petunjuk2
	{304.8097,        787.6960,        13.5590,        1},         // petunjuk2
	{501.8489,        492.7809,        18.5940,        1},         // petunjuk2
	{635.7002,        306.6716,        19.5548,        1},         // petunjuk2
	{1036.9854,        500.8099,        19.5550,        1},         // petunjuk2
	{1400.4991,        430.6203,        19.5428,        1},         // petunjuk2
	{1723.5808,        383.4183,        19.4565,        1},         // petunjuk2
	{2008.3051,        332.0183,        27.8325,        1},         // petunjuk2
	{2197.4495,        226.8649,        14.2322,        1},         // petunjuk2
	{2346.3953,        230.0761,        26.0072,        1},         // petunjuk2
	{2358.2881,        280.4989,        26.0005,        1},         // petunjuk2
	{2501.6731,        293.9693,        29.4565,        1},         // petunjuk2
	{2756.6694,        49.8120,        28.5238,        1},         // petunjuk2
	{2873.5886,        -707.8329,        10.5082,        1},         // petunjuk2
	{2890.7251,        -1319.8560,        10.5550,        1},         // petunjuk2
	{2823.7388,        -1812.6796,        10.5472,        1},         // petunjuk2
	{2809.7383,        -2046.7939,        10.6746,        1},         // petunjuk2
	{2558.0476,        -2047.3416,        24.6645,        1},         // petunjuk2
	{2269.9180,        -2090.0486,        13.1884,        1},         // petunjuk2
	{2134.7437,        -2210.9622,        13.0542,        1},         // petunjuk2
	{2133.5991,        -2149.5503,        13.5469,        1} // finish2
};

stock const arr_busRoute3[][array_busRoute] = {
	{2092.4082,        -2107.0083,        12.9872,        10},         // halte3
	{1958.9730,        -2120.8843,        13.0539,        1},         // petunjuk3
	{1948.7804,        -2163.5564,        13.0611,        1},         // petunjuk3
	{1715.4124,        -2163.2366,        14.2218,        1},         // petunjuk3
	{1532.6526,        -1938.7039,        17.4188,        1},         // petunjuk3
	{1519.3151,        -1870.1414,        13.0535,        1},         // petunjuk3
	{1424.5457,        -1885.8583,        13.1473,        1},         // petunjuk3
	{1418.0303,        -1922.8815,        15.1476,        1},         // petunjuk3
	{1249.1061,        -1916.7991,        30.6287,        1},         // petunjuk3
	{1428.1295,        -2015.5667,        51.2395,        1},         // petunjuk3
	{1262.3392,        -2009.4120,        59.0261,        10},         // halte3
	{1248.9471,        -2025.2653,        59.4086,        1},         // petunjuk3
	{1274.9797,        -2059.0430,        58.6890,        1},         // petunjuk3
	{1430.9760,        -1992.2761,        49.4945,        1},         // petunjuk3
	{1255.3219,        -1916.1783,        30.4151,        1},         // petunjuk3
	{1428.5309,        -1908.2666,        13.4552,        1},         // petunjuk3
	{1410.5422,        -1870.1851,        13.0533,        1},         // petunjuk3
	{1315.1287,        -1840.7314,        13.0539,        1},         // petunjuk3
	{1314.6429,        -1624.7784,        13.0549,        1},         // petunjuk3
	{1345.3184,        -1489.5847,        13.0587,        1},         // petunjuk3
	{1329.1622,        -1392.9907,        13.0522,        1},         // petunjuk3
	{1262.7839,        -1381.1565,        12.8621,        1},         // petunjuk3
	{1263.4319,        -1352.8070,        12.9228,        10},         // halte3
	{1272.9404,        -1283.7880,        12.9927,        1},         // petunjuk3
	{1359.5016,        -1265.4321,        13.0539,        1},         // petunjuk3
	{1365.7943,        -1089.1537,        24.0733,        1},         // petunjuk3
	{1352.2979,        -928.5257,        34.1254,        10},         // halte3
	{1174.0598,        -938.8216,        42.4840,        1},         // petunjuk3
	{1006.0560,        -955.0054,        41.4616,        10},         // halte3
	{890.6536,        -978.4795,        36.7976,        1},         // petunjuk3
	{827.7382,        -1031.3114,        24.6941,        1},         // petunjuk3
	{797.9150,        -1031.1260,        24.7833,        1},         // petunjuk3
	{777.8472,        -907.8020,        42.7295,        1},         // petunjuk3
	{684.1019,        -704.1277,        15.8376,        1},         // petunjuk3
	{684.8301,        -555.6547,        15.8589,        10},         // halte3
	{670.9160,        -483.0353,        15.8586,        1},         // petunjuk3
	{644.7337,        -470.7436,        15.8587,        1},         // petunjuk3
	{638.8410,        -414.8914,        15.8584,        1},         // petunjuk3
	{434.5576,        -403.4007,        27.7312,        1},         // petunjuk3
	{212.8791,        -330.8747,        2.3218,        1},         // petunjuk3
	{195.4796,        -278.7015,        1.1077,        1},         // petunjuk3
	{194.8345,        -215.0179,        1.1025,        1},         // petunjuk3
	{250.7783,        -215.3522,        1.0966,        10},         // halte3
	{285.4099,        -198.7124,        1.0977,        1},         // petunjuk3
	{296.5432,        -144.7878,        1.0958,        1},         // petunjuk3
	{457.3731,        -143.3946,        22.9271,        1},         // petunjuk3
	{793.1547,        -169.3121,        18.1884,        1},         // petunjuk3
	{1070.4775,        -189.3382,        36.5713,        1},         // petunjuk3
	{1233.2665,        -134.7441,        38.9024,        1},         // petunjuk3
	{1292.4683,        -65.1449,        35.0110,        1},         // petunjuk3
	{1271.0830,        199.5812,        19.0856,        10},         // halte3
	{1299.5499,        241.6250,        19.0769,        1},         // petunjuk3
	{1456.1689,        173.7021,        24.9698,        1},         // petunjuk3
	{1542.2167,        109.9979,        29.1361,        1},         // petunjuk3
	{1808.2391,        71.9692,        34.7272,        1},         // petunjuk3
	{2095.2849,        38.7196,        26.0083,        1},         // petunjuk3
	{2291.3625,        28.3133,        26.0100,        1},         // petunjuk3
	{2307.6697,        -31.0246,        26.0098,        1},         // petunjuk3
	{2346.4446,        -13.7587,        26.0079,        1},         // petunjuk3
	{2346.8250,        108.7908,        26.0073,        10},         // halte3
	{2350.8020,        375.6975,        26.5251,        1},         // petunjuk3
	{2367.0247,        330.3730,        32.3358,        1},         // petunjuk3
	{1996.4084,        317.3915,        33.8831,        1},         // petunjuk3
	{1706.0856,        288.3232,        18.3446,        1},         // petunjuk3
	{1594.1439,        345.1991,        22.0534,        1},         // petunjuk3
	{1658.4685,        324.4618,        29.9462,        1},         // petunjuk3
	{1640.6714,        -45.8262,        36.2253,        1},         // petunjuk3
	{1680.1929,        -427.4341,        33.0357,        1},         // petunjuk3
	{1621.3135,        -1159.9283,        56.0014,        1},         // petunjuk3
	{1572.3036,        -1418.0756,        28.1491,        1},         // petunjuk3
	{1602.3071,        -1522.0687,        19.1810,        1},         // petunjuk3
	{1724.0212,        -1529.8445,        19.0275,        1},         // petunjuk3
	{2208.7305,        -1577.1210,        1.8441,        1},         // petunjuk3
	{2535.0527,        -1621.0452,        17.3848,        1},         // petunjuk3
	{2720.2219,        -1636.1378,        12.5354,        1},         // petunjuk3
	{2710.1040,        -1654.1593,        12.5671,        1},         // petunjuk3
	{2640.0337,        -1673.9877,        10.4042,        10},         // halte3
	{2629.7605,        -1728.9225,        10.5765,        1},         // petunjuk3
	{2330.7620,        -1729.7438,        13.0552,        1},         // petunjuk3
	{2213.9692,        -1747.0790,        13.0105,        1},         // petunjuk3
	{2212.1230,        -1948.7462,        13.0545,        1},         // petunjuk3
	{2212.3774,        -2007.8450,        12.9853,        10},         // halte3
	{2317.9988,        -2118.7483,        13.0718,        1},         // petunjuk3
	{2553.0713,        -2354.1321,        18.4118,        1},         // petunjuk3
	{2698.8516,        -2407.7073,        13.1641,        1},         // petunjuk3
	{2757.3743,        -2428.4277,        13.1578,        10},         // halte3
	{2748.8252,        -2499.4421,        13.1828,        1},         // petunjuk3
	{2585.9534,        -2501.2253,        13.1644,        1},         // petunjuk3
	{2481.5488,        -2584.3164,        13.1688,        1},         // petunjuk3
	{2469.3601,        -2659.3928,        13.1382,        1},         // petunjuk3
	{2229.9187,        -2651.9050,        13.0615,        1},         // petunjuk3
	{2211.9238,        -2493.2681,        13.0864,        1},         // petunjuk3
	{2177.8904,        -2482.2046,        13.0462,        1},         // petunjuk3
	{2294.4426,        -2258.1431,        13.0453,        1},         // petunjuk3
	{2188.4753,        -2172.5811,        13.0537,        1},         // petunjuk3
	{2135.3047,        -2211.3049,        13.0534,        1},         // petunjuk3
	{2133.5991,        -2149.5503,        13.5469,        1} // finish3
};

hook OnPlayerConnect(playerid)
{
	//bus temp variable
	StopPlayerWorkInBus(playerid);
	busRoute[playerid] = 0;
	busCounter[playerid] = 0;
	currentBRoute[playerid] = 0;
	return 1;
}

stock GetBusPrice(playerid)
{
    new price;

    if(AccountData[playerid][pVip] == 1) price = harga_bus;
	else if(AccountData[playerid][pVip] == 2) price = harga_bus * 2;
	else if(AccountData[playerid][pVip] == 3) price = harga_bus * 3;
	else if(AccountData[playerid][pVip] == 4) price = harga_bus * 4;
	else price = harga_bus;
    return price;
}

CancelBusProgress(playerid, bool:done = false)
{
	if(IsPlayerWorkInBus(playerid))
	{
		StopPlayerWorkInBus(playerid);
		currentBRoute[playerid] = busRoute[playerid] = busCounter[playerid] = 0;

		DisablePlayerRaceCheckpoint(playerid);

        ResetVehicle(pData[playerid][pKendaraanKerja]);
        DestroyVehicle(pData[playerid][pKendaraanKerja]);


		if(!done) {
			//SetBusDelay(playerid, JobConfig_GetFailDelay(SIDEJOB_BUS_DRIVER));
			AccountData[playerid][pBusDelay] = 60;
			WarningMsg(playerid, "Kamu gagal dan tidak tuntas menyelesaikan pekerjaan ini.");
		}
		pData[playerid][pDutyBus] = 0; 
	}
    return 1;
}

SetBusCheckpoin(playerid, cp_mode)
{
	if(IsPlayerWorkInBus(playerid))
	{
		switch(busRoute[playerid])
		{
			case 1:
			{
				SetPlayerRaceCheckpoint(playerid, cp_mode, arr_busRoute1[currentBRoute[playerid]][b_x], arr_busRoute1[currentBRoute[playerid]][b_y], arr_busRoute1[currentBRoute[playerid]][b_z], cp_mode ? (-1.0) : (arr_busRoute1[currentBRoute[playerid] + 1][b_x]), cp_mode ? (-1.0) : (arr_busRoute1[currentBRoute[playerid] + 1][b_y]), cp_mode ? (-1.0) : (arr_busRoute1[currentBRoute[playerid] + 1][b_z]), 6);
				busCounter[playerid] = arr_busRoute1[currentBRoute[playerid]][b_time];
			}
			case 2:
			{
				SetPlayerRaceCheckpoint(playerid, cp_mode, arr_busRoute2[currentBRoute[playerid]][b_x], arr_busRoute2[currentBRoute[playerid]][b_y], arr_busRoute2[currentBRoute[playerid]][b_z], cp_mode ? (-1.00) : (arr_busRoute2[currentBRoute[playerid] + 1][b_x]), cp_mode ? (-1.00) : (arr_busRoute2[currentBRoute[playerid] + 1][b_y]), cp_mode ? (-1.00) : (arr_busRoute2[currentBRoute[playerid] + 1][b_z]), 6);
				busCounter[playerid] = arr_busRoute2[currentBRoute[playerid]][b_time];
			}
			case 3:
			{
				SetPlayerRaceCheckpoint(playerid, cp_mode, arr_busRoute3[currentBRoute[playerid]][b_x], arr_busRoute3[currentBRoute[playerid]][b_y], arr_busRoute3[currentBRoute[playerid]][b_z], cp_mode ? (-1.00) : (arr_busRoute3[currentBRoute[playerid] + 1][b_x]), cp_mode ? (-1.00) : (arr_busRoute3[currentBRoute[playerid] + 1][b_y]), cp_mode ? (-1.00) : (arr_busRoute3[currentBRoute[playerid] + 1][b_z]), 6);
				busCounter[playerid] = arr_busRoute3[currentBRoute[playerid]][b_time];
			}
		}
	}
	return 1;
}


SetBusCheckpointRoute(playerid)
{
	currentBRoute[playerid] ++;

	if((busRoute[playerid] == 1 && currentBRoute[playerid] == sizeof(arr_busRoute1)) ||	(busRoute[playerid] == 2 && currentBRoute[playerid] == sizeof(arr_busRoute2)) || (busRoute[playerid] == 3 && currentBRoute[playerid] == sizeof(arr_busRoute3)))
	{
		if(busRoute[playerid] == 1)
		{
			CancelBusProgress(playerid, true);
			
			GiveMoney(playerid, GetBusPrice(playerid));

			ResetVehicle(pData[playerid][pKendaraanKerja]);
        	DestroyVehicle(pData[playerid][pKendaraanKerja]);
			
			AccountData[playerid][pBusStats]++;

			if(AccountData[playerid][pBusStats] == (AccountData[playerid][pBusLevel] * 8))
			{
				AccountData[playerid][pBusLevel] ++;
				SendCustomMessage(playerid, "Job Level", "You are now Bus Level %d", AccountData[playerid][pBusLevel]);
			}
			else SendCustomMessage(playerid, "Job Level", "You need %d/%d to go to level %d", AccountData[playerid][pBusStats], (AccountData[playerid][pBusLevel] * 8), AccountData[playerid][pBusLevel] + 1);
			
			if(AccountData[playerid][pBusLevel] == 1)
			{
				AccountData[playerid][pBusDelay] = 60;
			}
			else if(AccountData[playerid][pBusLevel] == 2)
			{
				AccountData[playerid][pBusDelay] = 55;
			}
			else if(AccountData[playerid][pBusLevel] == 3)
			{
				AccountData[playerid][pBusDelay] = 50;
			}
			else if(AccountData[playerid][pBusLevel] == 4)
			{
				AccountData[playerid][pBusDelay] = 45;
			}
			else if(AccountData[playerid][pBusLevel] == 5)
			{
				AccountData[playerid][pBusDelay] = 40;
			}
			pData[playerid][pDutyBus] = 0; 
		}
		else
		{
			CancelBusProgress(playerid, true);
			
			GiveMoney(playerid, GetBusPrice(playerid) + 300, "Gaji bekerja bus");

			ResetVehicle(pData[playerid][pKendaraanKerja]);
        	DestroyVehicle(pData[playerid][pKendaraanKerja]);

			AccountData[playerid][pBusStats]++;

			if(AccountData[playerid][pBusStats] == (AccountData[playerid][pBusLevel] * 8))
			{
				AccountData[playerid][pBusLevel] ++;
				SendCustomMessage(playerid, "Job Level", "You are now Bus Level %d", AccountData[playerid][pBusLevel]);
			}
			else SendCustomMessage(playerid, "Job Level", "You need %d/%d to go to level %d", AccountData[playerid][pBusStats], (AccountData[playerid][pBusLevel] * 8), AccountData[playerid][pBusLevel] + 1);

			if(AccountData[playerid][pBusLevel] == 1)
			{
				AccountData[playerid][pBusDelay] = 60;
			}
			else if(AccountData[playerid][pBusLevel] == 2)
			{
				AccountData[playerid][pBusDelay] = 55;
			}
			else if(AccountData[playerid][pBusLevel] == 3)
			{
				AccountData[playerid][pBusDelay] = 50;
			}
			else if(AccountData[playerid][pBusLevel] == 4)
			{
				AccountData[playerid][pBusDelay] = 45;
			}
			else if(AccountData[playerid][pBusLevel] == 5)
			{
				AccountData[playerid][pBusDelay] = 40;
			}
			pData[playerid][pDutyBus] = 0; 
		}
	}
	else if((busRoute[playerid] == 1 && currentBRoute[playerid] == sizeof(arr_busRoute1) - 1) || (busRoute[playerid] == 2 && currentBRoute[playerid] == sizeof(arr_busRoute2) - 1) || (busRoute[playerid] == 3 && currentBRoute[playerid] == sizeof(arr_busRoute3) - 1))
	{
		SetBusCheckpoin(playerid, 1);
	}
	else SetBusCheckpoin(playerid, 0);
	return 1;
}


Dialog:BusSidejob(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		Dialog_Show(playerid, BusSideJobRoute, DIALOG_STYLE_LIST, ""LIGHTBLUE"Nexus"WHITE" - Bus Route", "Route A\nRoute B\nRoute C", "Select", "Close");
	}
	else SendCustomMessage(playerid, "Bus", "You refuse this job and get out of the vehicle."),RemovePlayerFromVehicle(playerid);
	return 1;
}
Dialog:BusSideJobRoute(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		SetPlayerWorkInBus(playerid);

		currentBRoute[playerid] = 0;
		busRoute[playerid] = listitem+1;
        pData[playerid][pKendaraanKerja] = CreateVehicle(431, 1264.5675,-2022.0746,59.3903,180.4795,3,3,120000,0);
		SetVehicleFuel(pData[playerid][pKendaraanKerja], 100);
		SetVehicleHealth(pData[playerid][pKendaraanKerja], 1000);    
		PutPlayerInVehicle(playerid, pData[playerid][pKendaraanKerja], 0);
		SetVehicleNumberPlate(pData[playerid][pKendaraanKerja], "JOB VEHICLE");
		SwitchVehicleEngine(pData[playerid][pKendaraanKerja], true);

		//SetEngineStatus(GetPlayerVehicleID(playerid), true);
		//SetDoorStatus(GetPlayerVehicleID(playerid), true);

		SetBusCheckpoin(playerid, 0);
		InfoMsg(playerid, "Ikuti checkpoint yang ada dimap, itu merupakan rute tujuan yang akan dilalui.");
	}
	else SendCustomMessage(playerid, "Bus", "You refuse this job and get out of the vehicle."),RemovePlayerFromVehicle(playerid);
	return 1;
}
Dialog:BusSidejobLeave(playerid, response, listitem, inputtext[])
{
	CancelBusProgress(playerid);
	return 1;
}

stock IsBus(vehicleid)
{
	new ModelID = GetVehicleModel(vehicleid);
	if(ModelID == 431) return true;
	return false;
}

Function:RuteA(playerid)
{
    if(AccountData[playerid][pBusDelay] <= 0)
    {
        if(IsPlayerWorkInBus(playerid)) return ErrorMsg(playerid,"Anda sudah mengemudikan rute bus.");

        SetPlayerWorkInBus(playerid);

        currentBRoute[playerid] = 0;
        busRoute[playerid] = 1;
        pData[playerid][pDutyBus] = 1; 
        SetPlayerPos(playerid, 2160.9871,-2173.3711,13.5469);
        pData[playerid][pKendaraanKerja] = CreateVehicle(431, 2156.6980,-2183.6252,13.6466,45.7533,3,3,120000,0);
        SetVehicleFuel(pData[playerid][pKendaraanKerja], 100);
        SetVehicleHealth(pData[playerid][pKendaraanKerja], 1000);    
        PutPlayerInVehicle(playerid, pData[playerid][pKendaraanKerja], 0);
        SetVehicleNumberPlate(pData[playerid][pKendaraanKerja], "JOB VEHICLE");
        SwitchVehicleEngine(pData[playerid][pKendaraanKerja], true);


        SetBusCheckpoin(playerid, 0);
        InfoMsg(playerid, "Ikuti checkpoint yang ada dimap, itu merupakan rute tujuan yang akan dilalui.", 5000);
    }
    else
    {
        SendCustomMessage(playerid, "Delay", "You have to wait for a delay of %d minutes to return to work as a bus", AccountData[playerid][pBusDelay]);
    }	
	return 1;
}

Function:RuteB(playerid)
{
    if(AccountData[playerid][pBusDelay] <= 0)
    {
        if(IsPlayerWorkInBus(playerid)) return ErrorMsg(playerid,"Anda sudah mengemudikan rute bus.");

        SetPlayerWorkInBus(playerid);

        currentBRoute[playerid] = 0;
        busRoute[playerid] = 2;
        pData[playerid][pDutyBus] = 1; 
        SetPlayerPos(playerid, 2160.9871,-2173.3711,13.5469);

        pData[playerid][pKendaraanKerja] = CreateVehicle(431, 2148.5464,-2190.8411,13.6559,46.2118,3,3,120000,0);
        SetVehicleFuel(pData[playerid][pKendaraanKerja], 100);
        SetVehicleHealth(pData[playerid][pKendaraanKerja], 1000);    
        PutPlayerInVehicle(playerid, pData[playerid][pKendaraanKerja], 0);
        SetVehicleNumberPlate(pData[playerid][pKendaraanKerja], "JOB VEHICLE");
        SwitchVehicleEngine(pData[playerid][pKendaraanKerja], true);



        SetBusCheckpoin(playerid, 0);
        InfoMsg(playerid,  "Ikuti checkpoint yang ada dimap, itu merupakan rute tujuan yang akan dilalui.");
    }
    else
    {
        SendCustomMessage(playerid, "Delay", "You have to wait for a delay of %d minutes to return to work as a bus", AccountData[playerid][pBusDelay]);
    }	
	return 1;
}

Function:RuteC(playerid)
{
	if(AccountData[playerid][pBusDelay] <= 0)
	{
	    if(IsPlayerWorkInBus(playerid)) return ErrorMsg(playerid,"Anda sudah mengemudikan rute bus.");

	    SetPlayerWorkInBus(playerid);

	    currentBRoute[playerid] = 0;
	    busRoute[playerid] = 3;
	    pData[playerid][pDutyBus] = 1; 
	    SetPlayerPos(playerid, 2160.9871,-2173.3711,13.5469);

	    pData[playerid][pKendaraanKerja] = CreateVehicle(431, 2141.2568,-2198.3889,13.6584,44.7192,3,3,120000,0);
	    SetVehicleFuel(pData[playerid][pKendaraanKerja], 100);
	    SetVehicleHealth(pData[playerid][pKendaraanKerja], 1000);    
	    PutPlayerInVehicle(playerid, pData[playerid][pKendaraanKerja], 0);
	    SetVehicleNumberPlate(pData[playerid][pKendaraanKerja], "JOB VEHICLE");
	    SwitchVehicleEngine(pData[playerid][pKendaraanKerja], true);


	    SetBusCheckpoin(playerid, 0);
	    InfoMsg(playerid,  "Ikuti checkpoint yang ada dimap, itu merupakan rute tujuan yang akan dilalui.");
	}
	else
	{
	    SendCustomMessage(playerid, "Delay", "You have to wait for a delay of %d minutes to return to work as a bus", AccountData[playerid][pBusDelay]);
	}	
	return 1;
}