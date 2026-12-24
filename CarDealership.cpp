#define NOMINMAX
#include <windows.h>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cmath>

typedef DWORD Void;
typedef DWORD Any;
typedef DWORD uint;
typedef DWORD Hash;
typedef int Entity;
typedef int Player;
typedef int FireId;
typedef int Ped;
typedef int Vehicle;
typedef int Cam;
typedef int CarGenerator;
typedef int Group;
typedef int Train;
typedef int Pickup;
typedef int Object;
typedef int Weapon;
typedef int Interior;
typedef int Blip;
typedef int Texture;
typedef int TextureDict;
typedef int CoverPoint;
typedef int Camera;
typedef int TaskSequence;
typedef int ColourIndex;
typedef int Sphere;
typedef int ScrHandle;

#pragma pack(push, 1)
typedef struct {
    float x;
    DWORD _paddingx;
    float y;
    DWORD _paddingy;
    float z;
    DWORD _paddingz;
} Vector3;
#pragma pack(pop)

extern "C" __declspec(dllimport) void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
extern "C" __declspec(dllimport) void scriptUnregister(HMODULE module);
extern "C" __declspec(dllimport) void scriptWait(DWORD time);
extern "C" __declspec(dllimport) void nativeInit(UINT64 hash);
extern "C" __declspec(dllimport) void nativePush64(UINT64 val);
extern "C" __declspec(dllimport) PUINT64 nativeCall();

template <typename T>
static inline void nativePush(T val) {
    UINT64 val64 = 0;
    if (sizeof(T) > sizeof(UINT64)) throw "error";
    *reinterpret_cast<T*>(&val64) = val;
    nativePush64(val64);
}

template <typename R, typename... Args>
static inline R invoke(UINT64 hash, Args... args) {
    nativeInit(hash);
    (nativePush(args), ...);
    return *reinterpret_cast<R*>(nativeCall());
}

template <typename... Args>
static inline void invokeVoid(UINT64 hash, Args... args) {
    nativeInit(hash);
    (nativePush(args), ...);
    nativeCall();
}
Ped PLAYER_PED_ID() { return invoke<Ped>(0xD80958FC74E988A6); }
Vector3 GET_ENTITY_COORDS(Entity entity, BOOL alive) { return invoke<Vector3>(0x3FEF770D40960D5A, entity, alive); }
float GET_ENTITY_HEADING(Entity entity) { return invoke<float>(0xE83D4F9BA2A38914, entity); }
void SET_ENTITY_HEADING(Entity entity, float heading) { invokeVoid(0x8E2530AA8ADA980E, entity, heading); }
BOOL DOES_ENTITY_EXIST(Entity entity) { return invoke<BOOL>(0x7239B21A38F536BA, entity); }
Hash GET_ENTITY_MODEL(Entity entity) { return invoke<Hash>(0x9F47B058362C84B5, entity); }
void SET_ENTITY_AS_MISSION_ENTITY(Entity entity, BOOL p1, BOOL p2) { invokeVoid(0xAD738C3085FE7E11, entity, p1, p2); }
void SET_ENTITY_ALPHA(Entity entity, int alphaLevel, BOOL skin) { invokeVoid(0x44A0870B7E92D7C0, entity, alphaLevel, skin); }
void FREEZE_ENTITY_POSITION(Entity entity, BOOL toggle) { invokeVoid(0x428CA6DBD1094446, entity, toggle); }
void SET_ENTITY_COLLISION(Entity entity, BOOL toggle, BOOL keepPhysics) { invokeVoid(0x1A9205C1B9EE827F, entity, toggle, keepPhysics); }

Hash GET_HASH_KEY(const char* string) { return invoke<Hash>(0xD24D37CC275948CC, string); }
BOOL IS_MODEL_IN_CDIMAGE(Hash model) { return invoke<BOOL>(0x35B9E0803292B641, model); }
BOOL IS_MODEL_A_VEHICLE(Hash model) { return invoke<BOOL>(0x19AAC8F07BFEC53E, model); }
void REQUEST_MODEL(Hash model) { invokeVoid(0x963D27A58DF860AC, model); }
BOOL HAS_MODEL_LOADED(Hash model) { return invoke<BOOL>(0x98A4EB5D89A0C952, model); }
void SET_MODEL_AS_NO_LONGER_NEEDED(Hash model) { invokeVoid(0xE532F5D78798DAAB, model); }

Vehicle CREATE_VEHICLE(Hash modelHash, float x, float y, float z, float heading, BOOL isNetwork, BOOL netMissionEntity) {
    return invoke<Vehicle>(0xAF35D0D2583051B0, modelHash, x, y, z, heading, isNetwork, netMissionEntity);
}
void DELETE_VEHICLE(Vehicle* vehicle) { invokeVoid(0xEA386986E786A54F, vehicle); }
BOOL SET_VEHICLE_ON_GROUND_PROPERLY(Vehicle vehicle) { return invoke<BOOL>(0x49733E92263139D1, vehicle); }
void SET_VEHICLE_DOORS_LOCKED(Vehicle vehicle, int doorLockStatus) { invokeVoid(0xB664292EAECF7FA6, vehicle, doorLockStatus); }
void SET_VEHICLE_MOD_KIT(Vehicle vehicle, int modKit) { invokeVoid(0x1F2AA07F00B3217A, vehicle, modKit); }
void SET_VEHICLE_COLOURS(Vehicle vehicle, int colorPrimary, int colorSecondary) { invokeVoid(0x4F1D4BE3A7F24601, vehicle, colorPrimary, colorSecondary); }
void GET_VEHICLE_COLOURS(Vehicle vehicle, int* colorPrimary, int* colorSecondary) { invokeVoid(0xA19435F193E081AC, vehicle, colorPrimary, colorSecondary); }
void SET_VEHICLE_EXTRA_COLOURS(Vehicle vehicle, int pearlescentColor, int wheelColor) { invokeVoid(0x2036F561ADD12E33, vehicle, pearlescentColor, wheelColor); }
void GET_VEHICLE_EXTRA_COLOURS(Vehicle vehicle, int* pearlescentColor, int* wheelColor) { invokeVoid(0x3BC4245933A166F7, vehicle, pearlescentColor, wheelColor); }
void SET_VEHICLE_WHEEL_TYPE(Vehicle vehicle, int wheelType) { invokeVoid(0x487EB21CC7295BA1, vehicle, wheelType); }
int GET_VEHICLE_WHEEL_TYPE(Vehicle vehicle) { return invoke<int>(0xB3ED155309F7CEBB, vehicle); }
void SET_VEHICLE_WINDOW_TINT(Vehicle vehicle, int tint) { invokeVoid(0x57C51E6BAD752696, vehicle, tint); }
int GET_VEHICLE_WINDOW_TINT(Vehicle vehicle) { return invoke<int>(0x0EE21293DAD47C95, vehicle); }
void SET_VEHICLE_MOD(Vehicle vehicle, int modType, int modIndex, BOOL customTires) { invokeVoid(0x6AF0636DDEDCB6DD, vehicle, modType, modIndex, customTires); }
int GET_VEHICLE_MOD(Vehicle vehicle, int modType) { return invoke<int>(0x772960298DA26FDB, vehicle, modType); }
void TOGGLE_VEHICLE_MOD(Vehicle vehicle, int modType, BOOL toggle) { invokeVoid(0x2A1F4F37F95BAD08, vehicle, modType, toggle); }
BOOL IS_TOGGLE_MOD_ON(Vehicle vehicle, int modType) { return invoke<BOOL>(0x84B233A8C8FC8AE7, vehicle, modType); }
void SET_VEHICLE_NUMBER_PLATE_TEXT(Vehicle vehicle, const char* plateText) { invokeVoid(0x95A88F0B409CDA47, vehicle, plateText); }
void SET_PED_INTO_VEHICLE(Ped ped, Vehicle vehicle, int seatIndex) { invokeVoid(0xF75B0D629E1C063D, ped, vehicle, seatIndex); }

BOOL STAT_GET_INT(Hash statHash, int* outValue, int p2) { return invoke<BOOL>(0x767FBC2AC802EF3D, statHash, outValue, p2); }
BOOL STAT_SET_INT(Hash statHash, int value, BOOL save) { return invoke<BOOL>(0xB3271D7AB655B441, statHash, value, save); }

void DRAW_MARKER(int type, float posX, float posY, float posZ, float dirX, float dirY, float dirZ, float rotX, float rotY, float rotZ, float scaleX, float scaleY, float scaleZ, int red, int green, int blue, int alpha, BOOL bobUpAndDown, BOOL faceCamera, int p19, BOOL rotate, const char* textureDict, const char* textureName, BOOL drawOnEnts) {
    invokeVoid(0x28477EC23D892089, type, posX, posY, posZ, dirX, dirY, dirZ, rotX, rotY, rotZ, scaleX, scaleY, scaleZ, red, green, blue, alpha, bobUpAndDown, faceCamera, p19, rotate, textureDict, textureName, drawOnEnts);
}
void DRAW_RECT(float x, float y, float width, float height, int r, int g, int b, int a) {
    invokeVoid(0x3A618A217E5154F0, x, y, width, height, r, g, b, a);
}
void SET_TEXT_FONT(int fontType) { invokeVoid(0x66E0276CC5F6B9DA, fontType); }
void SET_TEXT_SCALE(float scale, float size) { invokeVoid(0x07C837F9A01C34C9, scale, size); }
void SET_TEXT_COLOUR(int red, int green, int blue, int alpha) { invokeVoid(0xBE6B23FFA53FB442, red, green, blue, alpha); }
void SET_TEXT_OUTLINE() { invokeVoid(0x2513DFB0FB8400FE); }
void SET_TEXT_CENTRE(BOOL align) { invokeVoid(0xC02F4DBFB51D988B, align); }
void BEGIN_TEXT_COMMAND_DISPLAY_TEXT(const char* text) { invokeVoid(0x25FBB336DF1804CB, text); }
void ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(const char* text) { invokeVoid(0x6C188BE134E074AA, text); }
void END_TEXT_COMMAND_DISPLAY_TEXT(float x, float y) { invokeVoid(0xCD015E5BB0D96A57, x, y); }

Blip ADD_BLIP_FOR_COORD(float x, float y, float z) { return invoke<Blip>(0x5A039BB0BCA604B6, x, y, z); }
void SET_BLIP_SPRITE(Blip blip, int spriteId) { invokeVoid(0xDF735600A4696DAF, blip, spriteId); }
void SET_BLIP_COLOUR(Blip blip, int color) { invokeVoid(0x03D7FB09E75D6B7E, blip, color); }
void SET_BLIP_AS_SHORT_RANGE(Blip blip, BOOL toggle) { invokeVoid(0xBE8BE4FE60E27B72, blip, toggle); }
void BEGIN_TEXT_COMMAND_SET_BLIP_NAME(const char* text) { invokeVoid(0xF9113A30DE5C6670, text); }
void END_TEXT_COMMAND_SET_BLIP_NAME(Blip blip) { invokeVoid(0xBC38B49BCB83BC9B, blip); }

BOOL IS_CONTROL_JUST_PRESSED(int inputGroup, int control) { return invoke<BOOL>(0x580417101DDB492F, inputGroup, control); }
BOOL IS_DISABLED_CONTROL_JUST_PRESSED(int inputGroup, int control) { return invoke<BOOL>(0x91AEF906BCA88877, inputGroup, control); }
void DISABLE_CONTROL_ACTION(int inputGroup, int control, BOOL disable) { invokeVoid(0xFE99B66D079CF6BC, inputGroup, control, disable); }
struct DealershipCar {
    std::string category;
    std::string displayName;
    std::string modelName;
    int price;
};

struct OwnedCar {
    int id;
    std::string owner;
    std::string displayName;
    std::string modelName;
    int primaryColor, secondaryColor, pearlescentColor, wheelColor, wheelType, windowTint;
    int modEngine, modBrakes, modTransmission, modSuspension, modArmor, modTurbo;
    int modSpoiler, modFrontBumper, modRearBumper, modSkirts, modExhaust, modHood, modRoof;
    std::string plateText;
};

struct ParkingSpot {
    std::string name;
    Vector3 coords;
    float heading;
};

std::string g_CurrentAccount = "Player_Default";
std::vector<OwnedCar> g_OwnedCars;
Vehicle g_PreviewVehicle = 0;
Vehicle g_ActivePlayerVehicle = 0;
int g_ActiveCarDBId = -1;

enum MenuState { MENU_CLOSED = 0, MENU_DEALERSHIP_CATEGORIES = 1, MENU_DEALERSHIP_CARS = 2, MENU_PARKING = 3 };
MenuState g_MenuState = MENU_CLOSED;
int g_SelectedCategoryIdx = 0;
int g_SelectedItemIdx = 0;
int g_CurrentParkingIdx = -1;
std::string g_NotifyMsg = "";
DWORD g_NotifyTimer = 0;

const Vector3 DEALERSHIP_MARKER = { -33.7f, 0, -1102.0f, 0, 26.4f, 0 };
const Vector3 DEALERSHIP_PREVIEW_POS = { -45.5f, 0, -1098.2f, 0, 26.4f, 0 };
const float DEALERSHIP_PREVIEW_HEADING = 160.0f;
const Vector3 DEALERSHIP_SPAWN_POS = { -23.5f, 0, -1094.5f, 0, 26.6f, 0 };
const float DEALERSHIP_SPAWN_HEADING = 340.0f;

std::vector<ParkingSpot> g_ParkingSpots = {
    { "Pillbox Hill Parking", { 215.8f, 0, -809.6f, 0, 30.7f, 0 }, 250.0f },
    { "Legion Square Parking", { 232.8f, 0, -790.2f, 0, 30.6f, 0 }, 160.0f },
    { "Vespucci Beach Parking", { -1185.4f, 0, -1509.8f, 0, 4.3f, 0 }, 125.0f },
    { "Del Perro Pier Parking", { -1686.5f, 0, -1056.2f, 0, 13.0f, 0 }, 50.0f },
    { "Vinewood Parking", { 364.2f, 0, 297.8f, 0, 103.5f, 0 }, 340.0f },
    { "Rockford Hills Parking", { -728.4f, 0, -63.8f, 0, 41.7f, 0 }, 205.0f },
    { "Airport Parking", { -958.2f, 0, -2695.4f, 0, 13.8f, 0 }, 60.0f },
    { "Mirror Park Parking", { 1035.6f, 0, -763.4f, 0, 57.9f, 0 }, 90.0f },
    { "Sandy Shores Parking", { 1737.5f, 0, 3709.8f, 0, 34.1f, 0 }, 20.0f },
    { "Grapeseed Parking", { 1692.4f, 0, 4785.2f, 0, 41.9f, 0 }, 90.0f },
    { "Paleto Bay Parking", { 105.4f, 0, 6613.2f, 0, 31.8f, 0 }, 225.0f },
    { "Chumash Parking", { -3145.0f, 0, 1125.0f, 0, 20.8f, 0 }, 80.0f }
};

std::vector<std::string> g_Categories = {
    "Super", "Sports", "Sports Classics", "Muscle", "Sedans", "SUVs", "Coupes", "Compacts", "Motorcycles", "Off-Road", "Vans"
};
std::vector<DealershipCar> g_AllCars = {
    // SUPER
    { "Super", "Adder", "adder", 165000 }, { "Super", "Autarch", "autarch", 175000 }, { "Super", "Banshee 900R", "banshee2", 125000 },
    { "Super", "Bullet", "bullet", 110000 }, { "Super", "Cheetah", "cheetah", 130000 }, { "Super", "Cyclone", "cyclone", 160000 },
    { "Super", "Deveste Eight", "deveste", 180000 }, { "Super", "Emerus", "emerus", 185000 }, { "Super", "Entity XF", "entityxf", 145000 },
    { "Super", "Entity XXR", "entity2", 168000 }, { "Super", "ETR1", "sheava", 155000 }, { "Super", "FMJ", "fmj", 160000 },
    { "Super", "Furia", "furia", 172000 }, { "Super", "GP1", "gp1", 140000 }, { "Super", "Infernus", "infernus", 120000 },
    { "Super", "Itali GTB", "italigtb", 150000 }, { "Super", "Krieger", "krieger", 185000 }, { "Super", "Nero", "nero", 170000 },
    { "Super", "Nero Custom", "nero2", 178000 }, { "Super", "Osiris", "osiris", 160000 }, { "Super", "Penetrator", "penetrator", 135000 },
    { "Super", "Pfister 811", "pfister811", 148000 }, { "Super", "Reaper", "reaper", 150000 }, { "Super", "RE-7B", "le7b", 175000 },
    { "Super", "SC1", "sc1", 142000 }, { "Super", "Sultan RS", "sultanrs", 118000 }, { "Super", "T20", "t20", 175000 },
    { "Super", "Taipan", "taipan", 162000 }, { "Super", "Tempesta", "tempesta", 155000 }, { "Super", "Tezeract", "tezeract", 182000 },
    { "Super", "Thrax", "thrax", 180000 }, { "Super", "Turismo R", "turismor", 140000 }, { "Super", "Tyrant", "tyrant", 174000 },
    { "Super", "Tyrus", "tyrus", 165000 }, { "Super", "Vacca", "vacca", 115000 }, { "Super", "Vagner", "vagner", 180000 },
    { "Super", "Visione", "visione", 172000 }, { "Super", "Voltic", "voltic", 105000 }, { "Super", "X80 Proto", "prototipo", 180000 },
    { "Super", "XA-21", "xa21", 175000 }, { "Super", "Zentorno", "zentorno", 155000 }, { "Super", "Zorrusso", "zorrusso", 168000 },

    // SPORTS
    { "Sports", "9F", "ninef", 68000 }, { "Sports", "9F Cabrio", "ninef2", 71000 }, { "Sports", "Alpha", "alpha", 62000 },
    { "Sports", "Banshee", "banshee", 65000 }, { "Sports", "Bestia GTS", "bestiagts", 82000 }, { "Sports", "Blista Compact", "blista2", 25000 },
    { "Sports", "Buffalo", "buffalo", 42000 }, { "Sports", "Buffalo S", "buffalo2", 48000 }, { "Sports", "Carbonizzare", "carbonizzare", 78000 },
    { "Sports", "Comet", "comet2", 70000 }, { "Sports", "Comet Retro", "comet3", 76000 }, { "Sports", "Comet SR", "comet5", 88000 },
    { "Sports", "Coquette", "coquette", 74000 }, { "Sports", "Drafter", "drafter", 84000 }, { "Sports", "Elegy Retro", "elegy", 72000 },
    { "Sports", "Elegy RH8", "elegy2", 65000 }, { "Sports", "Feltzer", "feltzer2", 72000 }, { "Sports", "Flash GT", "flashgt", 79000 },
    { "Sports", "Furore GT", "furoregt", 76000 }, { "Sports", "Fusilade", "fusilade", 36000 }, { "Sports", "Futo", "futo", 28000 },
    { "Sports", "GB200", "gb200", 77000 }, { "Sports", "Itali GTO", "italigto", 98000 }, { "Sports", "Jester", "jester", 75000 },
    { "Sports", "Jester Classic", "jester3", 73000 }, { "Sports", "Jugular", "jugular", 92000 }, { "Sports", "Khamelion", "khamelion", 64000 },
    { "Sports", "Komoda", "komoda", 86000 }, { "Sports", "Kuruma", "kuruma", 55000 }, { "Sports", "Lynx", "lynx", 85000 },
    { "Sports", "Massacro", "massacro", 80000 }, { "Sports", "Neo", "neo", 94000 }, { "Sports", "Neon", "neon", 90000 },
    { "Sports", "Omnis", "omnis", 74000 }, { "Sports", "Paragon R", "paragon", 89000 }, { "Sports", "Pariah", "pariah", 95000 },
    { "Sports", "Penumbra", "penumbra", 34000 }, { "Sports", "Raiden", "raiden", 83000 }, { "Sports", "Rapid GT", "rapidgt", 67000 },
    { "Sports", "Revolter", "revolter", 87000 }, { "Sports", "Ruston", "ruston", 69000 }, { "Sports", "Schafter V12", "schafter3", 68000 },
    { "Sports", "Schlagen GT", "schlagen", 91000 }, { "Sports", "Schwartzer", "schwarzer", 58000 }, { "Sports", "Sentinel Classic", "sentinel3", 66000 },
    { "Sports", "Seven-70", "seven70", 85000 }, { "Sports", "Specter", "specter", 79000 }, { "Sports", "Streiter", "streiter", 61000 },
    { "Sports", "Sugoi", "sugoi", 74000 }, { "Sports", "Sultan", "sultan", 45000 }, { "Sports", "Sultan Classic", "sultan2", 72000 },
    { "Sports", "Surano", "surano", 66000 }, { "Sports", "Tropos Rallye", "tropos", 75000 }, { "Sports", "Verlierer", "verlierer2", 81000 },
    { "Sports", "V-STR", "vstr", 88000 },

    // SPORTS CLASSICS
    { "Sports Classics", "190z", "z190", 58000 }, { "Sports Classics", "Casco", "casco", 62000 }, { "Sports Classics", "Cheetah Classic", "cheetah2", 74000 },
    { "Sports Classics", "Coquette Classic", "coquette2", 64000 }, { "Sports Classics", "GT500", "gt500", 60000 }, { "Sports Classics", "Infernus Classic", "infernus2", 76000 },
    { "Sports Classics", "Mamba", "mamba", 68000 }, { "Sports Classics", "Manana", "manana", 26000 }, { "Sports Classics", "Monroe", "monroe", 65000 },
    { "Sports Classics", "Peyote", "peyote", 28000 }, { "Sports Classics", "Pigalle", "pigalle", 42000 }, { "Sports Classics", "Rapid GT Classic", "rapidgt3", 63000 },
    { "Sports Classics", "Retinue", "retinue", 48000 }, { "Sports Classics", "Roosevelt Valor", "btype3", 78000 }, { "Sports Classics", "Savestra", "savestra", 56000 },
    { "Sports Classics", "Stinger", "stinger", 66000 }, { "Sports Classics", "Stinger GT", "stingergt", 69000 }, { "Sports Classics", "Stirling GT", "feltzer3", 72000 },
    { "Sports Classics", "Swinger", "swinger", 75000 }, { "Sports Classics", "Torero", "torero", 77000 }, { "Sports Classics", "Tornado", "tornado", 24000 },
    { "Sports Classics", "Turismo Classic", "turismo2", 73000 }, { "Sports Classics", "Viseris", "viseris", 71000 }, { "Sports Classics", "Z-Type", "ztype", 85000 },
    // MUSCLE
    { "Muscle", "Blade", "blade", 34000 }, { "Muscle", "Buccaneer", "buccaneer", 33000 }, { "Muscle", "Chino", "chino", 32000 },
    { "Muscle", "Clique", "clique", 46000 }, { "Muscle", "Coquette BlackFin", "coquette3", 54000 }, { "Muscle", "Deviant", "deviant", 44000 },
    { "Muscle", "Dominator", "dominator", 35000 }, { "Muscle", "Dominator GTX", "dominator3", 58000 }, { "Muscle", "Dukes", "dukes", 36000 },
    { "Muscle", "Ellie", "ellie", 49000 }, { "Muscle", "Faction", "faction", 31000 }, { "Muscle", "Gauntlet", "gauntlet", 32000 },
    { "Muscle", "Gauntlet Classic", "gauntlet3", 47000 }, { "Muscle", "Gauntlet Hellfire", "gauntlet4", 62000 }, { "Muscle", "Hermes", "hermes", 45000 },
    { "Muscle", "Hotknife", "hotknife", 48000 }, { "Muscle", "Hustler", "hustler", 43000 }, { "Muscle", "Impaler", "impaler", 38000 },
    { "Muscle", "Nightshade", "nightshade", 48000 }, { "Muscle", "Peyote Gasser", "peyote2", 51000 }, { "Muscle", "Phoenix", "phoenix", 31000 },
    { "Muscle", "Picador", "picador", 24000 }, { "Muscle", "Rat-Loader", "ratloader", 22000 }, { "Muscle", "Ruiner", "ruiner", 29000 },
    { "Muscle", "Sabre Turbo", "sabregt", 30000 }, { "Muscle", "Slamvan", "slamvan", 37000 }, { "Muscle", "Stallion", "stalion", 34000 },
    { "Muscle", "Tampa", "tampa", 42000 }, { "Muscle", "Tulip", "tulip", 41000 }, { "Muscle", "Vamos", "vamos", 40000 },
    { "Muscle", "Vigero", "vigero", 28000 }, { "Muscle", "Virgo", "virgo", 30000 }, { "Muscle", "Voodoo", "voodoo", 27000 },
    { "Muscle", "Yosemite", "yosemite", 39000 },

    // SEDANS
    { "Sedans", "Asea", "asea", 12000 }, { "Sedans", "Asterope", "asterope", 15000 }, { "Sedans", "Cognoscenti", "cognoscenti", 42000 },
    { "Sedans", "Cognoscenti 55", "cog55", 40000 }, { "Sedans", "Emperor", "emperor", 13000 }, { "Sedans", "Fugitive", "fugitive", 22000 },
    { "Sedans", "Glendale", "glendale", 19000 }, { "Sedans", "Ingot", "ingot", 14000 }, { "Sedans", "Intruder", "intruder", 18000 },
    { "Sedans", "Premier", "premier", 14000 }, { "Sedans", "Primo", "primo", 15000 }, { "Sedans", "Primo Custom", "primo2", 24000 },
    { "Sedans", "Regina", "regina", 11000 }, { "Sedans", "Schafter", "schafter2", 28000 }, { "Sedans", "Stafford", "stafford", 48000 },
    { "Sedans", "Stanier", "stanier", 13000 }, { "Sedans", "Stratum", "stratum", 16000 }, { "Sedans", "Stretch", "stretch", 52000 },
    { "Sedans", "Super Diamond", "superd", 45000 }, { "Sedans", "Surge", "surge", 21000 }, { "Sedans", "Tailgater", "tailgater", 25000 },
    { "Sedans", "Warrener", "warrener", 17000 }, { "Sedans", "Washington", "washington", 17000 },

    // SUVs
    { "SUVs", "Baller", "baller", 38000 }, { "SUVs", "Baller 2", "baller2", 42000 }, { "SUVs", "Baller LE", "baller3", 48000 },
    { "SUVs", "Baller LE LWB", "baller4", 52000 }, { "SUVs", "BeeJay XL", "bjxl", 26000 }, { "SUVs", "Cavalcade", "cavalcade", 30000 },
    { "SUVs", "Cavalcade 2", "cavalcade2", 32000 }, { "SUVs", "Contender", "contender", 54000 }, { "SUVs", "Dubsta", "dubsta", 42000 },
    { "SUVs", "Dubsta 2", "dubsta2", 46000 }, { "SUVs", "FQ 2", "fq2", 27000 }, { "SUVs", "Granger", "granger", 35000 },
    { "SUVs", "Gresley", "gresley", 29000 }, { "SUVs", "Habanero", "habanero", 24000 }, { "SUVs", "Huntley S", "huntley", 46000 },
    { "SUVs", "Landstalker", "landstalker", 28000 }, { "SUVs", "Mesa", "mesa", 25000 }, { "SUVs", "Novak", "novak", 56000 },
    { "SUVs", "Patriot", "patriot", 34000 }, { "SUVs", "Radius", "radi", 22000 }, { "SUVs", "Rebla GTS", "rebla", 62000 },
    { "SUVs", "Rocoto", "rocoto", 36000 }, { "SUVs", "Seminole", "seminole", 23000 }, { "SUVs", "Serrano", "serrano", 31000 },
    { "SUVs", "Toros", "toros", 68000 }, { "SUVs", "XLS", "xls", 44000 },

    // COUPES & COMPACTS
    { "Coupes", "Cognoscenti Cabrio", "cogcabrio", 44000 }, { "Coupes", "Exemplar", "exemplar", 42000 }, { "Coupes", "F620", "f620", 39000 },
    { "Coupes", "Felon", "felon", 35000 }, { "Coupes", "Felon GT", "felon2", 38000 }, { "Coupes", "Jackal", "jackal", 33000 },
    { "Coupes", "Oracle XS", "oracle", 34000 }, { "Coupes", "Oracle", "oracle2", 36000 }, { "Coupes", "Sentinel", "sentinel", 36000 },
    { "Coupes", "Sentinel XS", "sentinel2", 38000 }, { "Coupes", "Windsor", "windsor", 55000 }, { "Coupes", "Windsor Drop", "windsor2", 58000 },
    { "Coupes", "Zion", "zion", 32000 }, { "Coupes", "Zion Cabrio", "zion2", 34000 },
    { "Compacts", "Asbo", "asbo", 13000 }, { "Compacts", "Blista", "blista", 9000 }, { "Compacts", "Brioso R/A", "brioso", 14000 },
    { "Compacts", "Dilettante", "dilettante", 8000 }, { "Compacts", "Issi", "issi2", 11000 }, { "Compacts", "Issi Classic", "issi3", 12500 },
    { "Compacts", "Kanjo", "kanjo", 16000 }, { "Compacts", "Panto", "panto", 7500 }, { "Compacts", "Prairie", "prairie", 10000 },
    { "Compacts", "Rhapsody", "rhapsody", 9500 },

    // MOTORCYCLES, OFF-ROAD & VANS
    { "Motorcycles", "Akuma", "akuma", 16000 }, { "Motorcycles", "Bagger", "bagger", 15000 }, { "Motorcycles", "Bati 801", "bati", 18000 },
    { "Motorcycles", "BF400", "bf400", 16500 }, { "Motorcycles", "Carbon RS", "carbonrs", 20000 }, { "Motorcycles", "Cliffhanger", "cliffhanger", 21000 },
    { "Motorcycles", "Daemon", "daemon", 17000 }, { "Motorcycles", "Double-T", "double", 17000 }, { "Motorcycles", "Enduro", "enduro", 12000 },
    { "Motorcycles", "Faggio", "faggio2", 5000 }, { "Motorcycles", "Gargoyle", "gargoyle", 24000 }, { "Motorcycles", "Hakuchou", "hakuchou", 24000 },
    { "Motorcycles", "Hakuchou Drag", "hakuchou2", 34000 }, { "Motorcycles", "Hexer", "hexer", 16000 }, { "Motorcycles", "Innovation", "innovation", 22000 },
    { "Motorcycles", "Lectro", "lectro", 26000 }, { "Motorcycles", "Manchez", "manchez", 14500 }, { "Motorcycles", "Nemesis", "nemesis", 13000 },
    { "Motorcycles", "PCJ 600", "pcj", 11000 }, { "Motorcycles", "Ruffian", "ruffian", 12000 }, { "Motorcycles", "Sanchez", "sanchez", 10000 },
    { "Motorcycles", "Shotaro", "shotaro", 65000 }, { "Motorcycles", "Thrust", "thrust", 25000 }, { "Motorcycles", "Vader", "vader", 12500 },
    { "Off-Road", "Bifta", "bifta", 19000 }, { "Off-Road", "Blazer", "blazer", 9500 }, { "Off-Road", "Bodhi", "bodhi2", 16000 },
    { "Off-Road", "Brawler", "brawler", 45000 }, { "Off-Road", "Caracara 4x4", "caracara2", 56000 }, { "Off-Road", "Dubsta 6x6", "dubsta3", 68000 },
    { "Off-Road", "Dune Buggy", "dune", 15000 }, { "Off-Road", "Everon", "everon", 58000 }, { "Off-Road", "Freecrawler", "freecrawler", 48000 },
    { "Off-Road", "Injection", "bfinjection", 14000 }, { "Off-Road", "Insurgent", "insurgent2", 85000 }, { "Off-Road", "Kamacho", "kamacho", 49000 },
    { "Off-Road", "Nightshark", "nightshark", 88000 }, { "Off-Road", "Rebel", "rebel2", 17000 }, { "Off-Road", "Sandking XL", "sandking", 28000 },
    { "Off-Road", "Trophy Truck", "trophytruck", 52000 },
    { "Vans", "Bison", "bison", 21000 }, { "Vans", "Bobcat XL", "bobcatxl", 19000 }, { "Vans", "Burrito", "burrito3", 18000 },
    { "Vans", "Camper", "camper", 24000 }, { "Vans", "Gang Burrito", "gburrito2", 28000 }, { "Vans", "Journey", "journey", 16000 },
    { "Vans", "Minivan", "minivan", 17000 }, { "Vans", "Paradise", "paradise", 20000 }, { "Vans", "Rumpo Custom", "rumpo3", 36000 },
    { "Vans", "Speedo", "speedo", 18500 }, { "Vans", "Surfer", "surfer", 15000 }, { "Vans", "Youga", "youga", 20500 }
};
void ShowNotification(const std::string& msg) {
    g_NotifyMsg = msg;
    g_NotifyTimer = GetTickCount() + 4000;
}

float GetDistance(Vector3 a, Vector3 b) {
    float dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

void ReadAccountName() {
    std::ifstream roleFile("shadaxu_role.txt");
    if (roleFile.is_open()) {
        std::string line;
        if (std::getline(roleFile, line) && !line.empty()) {
            line.erase(std::remove(line.begin(), line.end(), '\r'), line.end());
            line.erase(std::remove(line.begin(), line.end(), '\n'), line.end());
            g_CurrentAccount = line;
        }
        roleFile.close();
    }
}

void SaveDatabase() {
    std::ofstream db("shadaxu_cars_db.txt");
    if (!db.is_open()) return;
    for (const auto& car : g_OwnedCars) {
        db << car.id << "|" << car.owner << "|" << car.displayName << "|" << car.modelName << "|"
           << car.primaryColor << "|" << car.secondaryColor << "|" << car.pearlescentColor << "|"
           << car.wheelColor << "|" << car.wheelType << "|" << car.windowTint << "|"
           << car.modEngine << "|" << car.modBrakes << "|" << car.modTransmission << "|"
           << car.modSuspension << "|" << car.modArmor << "|" << car.modTurbo << "|"
           << car.modSpoiler << "|" << car.modFrontBumper << "|" << car.modRearBumper << "|"
           << car.modSkirts << "|" << car.modExhaust << "|" << car.modHood << "|" << car.modRoof << "|"
           << car.plateText << "\n";
    }
    db.close();
}

void LoadDatabase() {
    g_OwnedCars.clear();
    std::ifstream db("shadaxu_cars_db.txt");
    if (!db.is_open()) return;
    std::string line;
    while (std::getline(db, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string item;
        std::vector<std::string> t;
        while (std::getline(ss, item, '|')) t.push_back(item);
        if (t.size() >= 24) {
            OwnedCar c;
            c.id = std::stoi(t[0]); c.owner = t[1]; c.displayName = t[2]; c.modelName = t[3];
            c.primaryColor = std::stoi(t[4]); c.secondaryColor = std::stoi(t[5]); c.pearlescentColor = std::stoi(t[6]);
            c.wheelColor = std::stoi(t[7]); c.wheelType = std::stoi(t[8]); c.windowTint = std::stoi(t[9]);
            c.modEngine = std::stoi(t[10]); c.modBrakes = std::stoi(t[11]); c.modTransmission = std::stoi(t[12]);
            c.modSuspension = std::stoi(t[13]); c.modArmor = std::stoi(t[14]); c.modTurbo = std::stoi(t[15]);
            c.modSpoiler = std::stoi(t[16]); c.modFrontBumper = std::stoi(t[17]); c.modRearBumper = std::stoi(t[18]);
            c.modSkirts = std::stoi(t[19]); c.modExhaust = std::stoi(t[20]); c.modHood = std::stoi(t[21]); c.modRoof = std::stoi(t[22]);
            c.plateText = t[23];
            g_OwnedCars.push_back(c);
        }
    }
    db.close();
}

std::vector<OwnedCar*> GetMyCars() {
    std::vector<OwnedCar*> myCars;
    for (auto& c : g_OwnedCars) if (c.owner == g_CurrentAccount) myCars.push_back(&c);
    return myCars;
}

std::vector<DealershipCar> GetCarsInCategory(const std::string& cat) {
    std::vector<DealershipCar> list;
    for (const auto& c : g_AllCars) if (c.category == cat) list.push_back(c);
    return list;
}

int GetPlayerCash() {
    Hash statHash = GET_HASH_KEY("SP0_TOTAL_CASH");
    Hash model = GET_ENTITY_MODEL(PLAYER_PED_ID());
    if (model == GET_HASH_KEY("player_one")) statHash = GET_HASH_KEY("SP1_TOTAL_CASH");
    else if (model == GET_HASH_KEY("player_two")) statHash = GET_HASH_KEY("SP2_TOTAL_CASH");
    int cash = 0;
    STAT_GET_INT(statHash, &cash, -1);
    return cash;
}

void SetPlayerCash(int amount) {
    Hash statHash = GET_HASH_KEY("SP0_TOTAL_CASH");
    Hash model = GET_ENTITY_MODEL(PLAYER_PED_ID());
    if (model == GET_HASH_KEY("player_one")) statHash = GET_HASH_KEY("SP1_TOTAL_CASH");
    else if (model == GET_HASH_KEY("player_two")) statHash = GET_HASH_KEY("SP2_TOTAL_CASH");
    STAT_SET_INT(statHash, amount, true);
}
void ApplyCarCustomization(Vehicle veh, const OwnedCar& data) {
    SET_VEHICLE_MOD_KIT(veh, 0);
    SET_VEHICLE_COLOURS(veh, data.primaryColor, data.secondaryColor);
    SET_VEHICLE_EXTRA_COLOURS(veh, data.pearlescentColor, data.wheelColor);
    SET_VEHICLE_WHEEL_TYPE(veh, data.wheelType);
    SET_VEHICLE_WINDOW_TINT(veh, data.windowTint);
    SET_VEHICLE_MOD(veh, 11, data.modEngine, false);
    SET_VEHICLE_MOD(veh, 12, data.modBrakes, false);
    SET_VEHICLE_MOD(veh, 13, data.modTransmission, false);
    SET_VEHICLE_MOD(veh, 15, data.modSuspension, false);
    SET_VEHICLE_MOD(veh, 16, data.modArmor, false);
    TOGGLE_VEHICLE_MOD(veh, 18, data.modTurbo == 1);
    SET_VEHICLE_MOD(veh, 0, data.modSpoiler, false);
    SET_VEHICLE_MOD(veh, 1, data.modFrontBumper, false);
    SET_VEHICLE_MOD(veh, 2, data.modRearBumper, false);
    SET_VEHICLE_MOD(veh, 3, data.modSkirts, false);
    SET_VEHICLE_MOD(veh, 4, data.modExhaust, false);
    SET_VEHICLE_MOD(veh, 7, data.modHood, false);
    SET_VEHICLE_MOD(veh, 10, data.modRoof, false);
    SET_VEHICLE_NUMBER_PLATE_TEXT(veh, data.plateText.c_str());
}

void CaptureCarCustomization(Vehicle veh, OwnedCar& data) {
    if (!DOES_ENTITY_EXIST(veh)) return;
    SET_VEHICLE_MOD_KIT(veh, 0);
    int pCol = 4, sCol = 4, pearlCol = 4, wCol = 4;
    GET_VEHICLE_COLOURS(veh, &pCol, &sCol);
    GET_VEHICLE_EXTRA_COLOURS(veh, &pearlCol, &wCol);
    data.primaryColor = pCol; data.secondaryColor = sCol;
    data.pearlescentColor = pearlCol; data.wheelColor = wCol;
    data.wheelType = GET_VEHICLE_WHEEL_TYPE(veh);
    data.windowTint = GET_VEHICLE_WINDOW_TINT(veh);
    data.modEngine = GET_VEHICLE_MOD(veh, 11);
    data.modBrakes = GET_VEHICLE_MOD(veh, 12);
    data.modTransmission = GET_VEHICLE_MOD(veh, 13);
    data.modSuspension = GET_VEHICLE_MOD(veh, 15);
    data.modArmor = GET_VEHICLE_MOD(veh, 16);
    data.modTurbo = IS_TOGGLE_MOD_ON(veh, 18) ? 1 : 0;
    data.modSpoiler = GET_VEHICLE_MOD(veh, 0);
    data.modFrontBumper = GET_VEHICLE_MOD(veh, 1);
    data.modRearBumper = GET_VEHICLE_MOD(veh, 2);
    data.modSkirts = GET_VEHICLE_MOD(veh, 3);
    data.modExhaust = GET_VEHICLE_MOD(veh, 4);
    data.modHood = GET_VEHICLE_MOD(veh, 7);
    data.modRoof = GET_VEHICLE_MOD(veh, 10);
}

void DeletePreviewVehicle() {
    if (g_PreviewVehicle != 0 && DOES_ENTITY_EXIST(g_PreviewVehicle)) {
        SET_ENTITY_AS_MISSION_ENTITY(g_PreviewVehicle, true, true);
        DELETE_VEHICLE(&g_PreviewVehicle);
    }
    g_PreviewVehicle = 0;
}

void SpawnPreviewVehicle(const std::string& modelName, Vector3 pos, float heading, const OwnedCar* customData) {
    DeletePreviewVehicle();
    Hash model = GET_HASH_KEY(modelName.c_str());
    if (!IS_MODEL_IN_CDIMAGE(model) || !IS_MODEL_A_VEHICLE(model)) return;

    REQUEST_MODEL(model);
    int timeout = 0;
    while (!HAS_MODEL_LOADED(model) && timeout < 100) { scriptWait(10); timeout++; }
    if (!HAS_MODEL_LOADED(model)) return;

    g_PreviewVehicle = CREATE_VEHICLE(model, pos.x, pos.y, pos.z, heading, false, false);
    SET_ENTITY_ALPHA(g_PreviewVehicle, 210, false);
    FREEZE_ENTITY_POSITION(g_PreviewVehicle, true);
    SET_ENTITY_COLLISION(g_PreviewVehicle, false, false);
    SET_VEHICLE_DOORS_LOCKED(g_PreviewVehicle, 2);

    if (customData != nullptr) ApplyCarCustomization(g_PreviewVehicle, *customData);
    else SET_VEHICLE_COLOURS(g_PreviewVehicle, 4, 4);

    SET_MODEL_AS_NO_LONGER_NEEDED(model);
}

void SpawnRealVehicle(OwnedCar& carData, Vector3 pos, float heading) {
    DeletePreviewVehicle();
    if (g_ActivePlayerVehicle != 0 && DOES_ENTITY_EXIST(g_ActivePlayerVehicle)) {
        SET_ENTITY_AS_MISSION_ENTITY(g_ActivePlayerVehicle, true, true);
        DELETE_VEHICLE(&g_ActivePlayerVehicle);
    }

    Hash model = GET_HASH_KEY(carData.modelName.c_str());
    REQUEST_MODEL(model);
    int timeout = 0;
    while (!HAS_MODEL_LOADED(model) && timeout < 100) { scriptWait(10); timeout++; }
    if (!HAS_MODEL_LOADED(model)) return;

    Vehicle veh = CREATE_VEHICLE(model, pos.x, pos.y, pos.z, heading, true, false);
    SET_VEHICLE_ON_GROUND_PROPERLY(veh);
    ApplyCarCustomization(veh, carData);

    SET_PED_INTO_VEHICLE(PLAYER_PED_ID(), veh, -1);
    g_ActivePlayerVehicle = veh;
    g_ActiveCarDBId = carData.id;
    SET_MODEL_AS_NO_LONGER_NEEDED(model);
}

void DrawTextUI(const std::string& text, float x, float y, float scale, int r, int g, int b, int a, int align = 0) {
    SET_TEXT_FONT(4);
    SET_TEXT_SCALE(0.0f, scale);
    SET_TEXT_COLOUR(r, g, b, a);
    SET_TEXT_OUTLINE();
    if (align == 1) SET_TEXT_CENTRE(true);
    BEGIN_TEXT_COMMAND_DISPLAY_TEXT("STRING");
    ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(text.c_str());
    END_TEXT_COMMAND_DISPLAY_TEXT(x, y);
}

void DrawMenu() {
    if (g_MenuState == MENU_CLOSED) return;
    float menuX = 0.16f, menuY = 0.14f, menuW = 0.25f;

    DRAW_RECT(menuX, menuY, menuW, 0.055f, 15, 23, 42, 235);
    DRAW_RECT(menuX, menuY + 0.026f, menuW, 0.003f, 34, 197, 94, 255);

    std::string title = "CAR CATEGORIES";
    if (g_MenuState == MENU_DEALERSHIP_CARS) title = g_Categories[g_SelectedCategoryIdx];
    else if (g_MenuState == MENU_PARKING) title = "MY GARAGE (" + g_CurrentAccount + ")";
    DrawTextUI(title, menuX, menuY - 0.015f, 0.45f, 255, 255, 255, 255, 1);

    DRAW_RECT(menuX, menuY + 0.043f, menuW, 0.03f, 30, 41, 59, 220);
    DrawTextUI("[A] Open/Buy   [X] Back/Close   [Down] Next", menuX, menuY + 0.032f, 0.30f, 148, 163, 184, 255, 1);

    float startY = menuY + 0.075f, itemH = 0.035f;
    int maxVisible = 11;

    if (g_MenuState == MENU_DEALERSHIP_CATEGORIES) {
        for (int i = 0; i < (int)g_Categories.size(); i++) {
            float y = startY + i * itemH;
            bool selected = (i == g_SelectedItemIdx);
            int count = (int)GetCarsInCategory(g_Categories[i]).size();
            std::string catLabel = g_Categories[i] + " (" + std::to_string(count) + ")";
            DRAW_RECT(menuX, y, menuW, itemH - 0.002f, selected ? 34 : 15, selected ? 197 : 23, selected ? 94 : 42, selected ? 220 : 200);
            DrawTextUI((selected ? "> " : "") + catLabel, menuX - 0.115f, y - 0.012f, 0.35f, 255, 255, 255, 255, 0);
        }
    }
    else if (g_MenuState == MENU_DEALERSHIP_CARS) {
        auto cars = GetCarsInCategory(g_Categories[g_SelectedCategoryIdx]);
        int startIdx = (g_SelectedItemIdx / maxVisible) * maxVisible;
        int endIdx = std::min(startIdx + maxVisible, (int)cars.size());
        for (int i = startIdx; i < endIdx; i++) {
            float y = startY + (i - startIdx) * itemH;
            bool selected = (i == g_SelectedItemIdx);
            std::string label = cars[i].displayName + " - $" + std::to_string(cars[i].price);
            DRAW_RECT(menuX, y, menuW, itemH - 0.002f, selected ? 34 : 15, selected ? 197 : 23, selected ? 94 : 42, selected ? 220 : 200);
            DrawTextUI((selected ? "> " : "") + label, menuX - 0.115f, y - 0.012f, 0.34f, 255, 255, 255, 255, 0);
        }
    }
    else if (g_MenuState == MENU_PARKING) {
        auto myCars = GetMyCars();
        if (myCars.empty()) {
            DRAW_RECT(menuX, startY, menuW, itemH, 15, 23, 42, 200);
            DrawTextUI("No owned vehicles found!", menuX, startY - 0.012f, 0.35f, 248, 113, 113, 255, 1);
        } else {
            int startIdx = (g_SelectedItemIdx / maxVisible) * maxVisible;
            int endIdx = std::min(startIdx + maxVisible, (int)myCars.size());
            for (int i = startIdx; i < endIdx; i++) {
                float y = startY + (i - startIdx) * itemH;
                bool selected = (i == g_SelectedItemIdx);
                std::string label = myCars[i]->displayName + " [" + myCars[i]->plateText + "]";
                DRAW_RECT(menuX, y, menuW, itemH - 0.002f, selected ? 59 : 15, selected ? 130 : 23, selected ? 246 : 42, selected ? 220 : 200);
                DrawTextUI((selected ? "> " : "") + label, menuX - 0.115f, y - 0.012f, 0.34f, 255, 255, 255, 255, 0);
            }
        }
    }
}

void UpdatePreviewForCurrentSelection() {
    if (g_MenuState == MENU_DEALERSHIP_CARS) {
        auto cars = GetCarsInCategory(g_Categories[g_SelectedCategoryIdx]);
        if (!cars.empty() && g_SelectedItemIdx < (int)cars.size())
            SpawnPreviewVehicle(cars[g_SelectedItemIdx].modelName, DEALERSHIP_PREVIEW_POS, DEALERSHIP_PREVIEW_HEADING, nullptr);
    }
    else if (g_MenuState == MENU_PARKING && g_CurrentParkingIdx >= 0) {
        auto myCars = GetMyCars();
        if (!myCars.empty() && g_SelectedItemIdx < (int)myCars.size()) {
            ParkingSpot spot = g_ParkingSpots[g_CurrentParkingIdx];
            SpawnPreviewVehicle(myCars[g_SelectedItemIdx]->modelName, spot.coords, spot.heading, myCars[g_SelectedItemIdx]);
        }
    }
}
void ScriptMain() {
    ReadAccountName();
    LoadDatabase();

    Blip dealerBlip = ADD_BLIP_FOR_COORD(DEALERSHIP_MARKER.x, DEALERSHIP_MARKER.y, DEALERSHIP_MARKER.z);
    SET_BLIP_SPRITE(dealerBlip, 225);
    SET_BLIP_COLOUR(dealerBlip, 2);
    SET_BLIP_AS_SHORT_RANGE(dealerBlip, true);
    BEGIN_TEXT_COMMAND_SET_BLIP_NAME("STRING");
    ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME("Car Dealership");
    END_TEXT_COMMAND_SET_BLIP_NAME(dealerBlip);

    for (const auto& spot : g_ParkingSpots) {
        Blip pBlip = ADD_BLIP_FOR_COORD(spot.coords.x, spot.coords.y, spot.coords.z);
        SET_BLIP_SPRITE(pBlip, 357);
        SET_BLIP_COLOUR(pBlip, 3);
        SET_BLIP_AS_SHORT_RANGE(pBlip, true);
        BEGIN_TEXT_COMMAND_SET_BLIP_NAME("STRING");
        ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME("Vehicle Parking");
        END_TEXT_COMMAND_SET_BLIP_NAME(pBlip);
    }

    DWORD lastSaveTick = GetTickCount();

    while (true) {
        Ped playerPed = PLAYER_PED_ID();
        Vector3 playerPos = GET_ENTITY_COORDS(playerPed, true);

        if (GetTickCount() - lastSaveTick > 3000) {
            lastSaveTick = GetTickCount();
            if (g_ActivePlayerVehicle != 0 && DOES_ENTITY_EXIST(g_ActivePlayerVehicle) && g_ActiveCarDBId != -1) {
                for (auto& c : g_OwnedCars) {
                    if (c.id == g_ActiveCarDBId) {
                        CaptureCarCustomization(g_ActivePlayerVehicle, c);
                        SaveDatabase();
                        break;
                    }
                }
            }
        }

        if (g_PreviewVehicle != 0 && DOES_ENTITY_EXIST(g_PreviewVehicle)) {
            SET_ENTITY_HEADING(g_PreviewVehicle, GET_ENTITY_HEADING(g_PreviewVehicle) + 0.4f);
        }

        float distDealer = GetDistance(playerPos, DEALERSHIP_MARKER);
        if (distDealer < 35.0f) {
            DRAW_MARKER(1, DEALERSHIP_MARKER.x, DEALERSHIP_MARKER.y, DEALERSHIP_MARKER.z - 1.0f,
                0, 0, 0, 0, 0, 0, 2.5f, 2.5f, 1.0f, 0, 255, 50, 140, false, true, 2, false, nullptr, nullptr, false);
        }

        int nearParkingIdx = -1;
        for (int i = 0; i < (int)g_ParkingSpots.size(); i++) {
            float d = GetDistance(playerPos, g_ParkingSpots[i].coords);
            if (d < 40.0f) {
                DRAW_MARKER(1, g_ParkingSpots[i].coords.x, g_ParkingSpots[i].coords.y, g_ParkingSpots[i].coords.z - 1.0f,
                    0, 0, 0, 0, 0, 0, 2.5f, 2.5f, 1.0f, 0, 180, 255, 140, false, true, 2, false, nullptr, nullptr, false);
            }
            if (d < 2.5f) nearParkingIdx = i;
        }

        bool btnA = IS_DISABLED_CONTROL_JUST_PRESSED(0, 21) || IS_CONTROL_JUST_PRESSED(0, 21);
        bool btnX = IS_DISABLED_CONTROL_JUST_PRESSED(0, 22) || IS_CONTROL_JUST_PRESSED(0, 22);
        bool btnDown = IS_DISABLED_CONTROL_JUST_PRESSED(0, 187) || IS_CONTROL_JUST_PRESSED(0, 187);
        bool btnUp = IS_DISABLED_CONTROL_JUST_PRESSED(0, 188) || IS_CONTROL_JUST_PRESSED(0, 188);

        if (g_MenuState == MENU_CLOSED) {
            if (distDealer < 2.2f) {
                DrawTextUI("Press [A] (Sprint) to Open Car Dealership", 0.5f, 0.85f, 0.42f, 255, 255, 255, 255, 1);
                if (btnA) {
                    g_MenuState = MENU_DEALERSHIP_CATEGORIES;
                    g_SelectedItemIdx = 0;
                }
            }
            else if (nearParkingIdx != -1) {
                DrawTextUI("Press [A] (Sprint) to Open Parking Garage", 0.5f, 0.85f, 0.42f, 255, 255, 255, 255, 1);
                if (btnA) {
                    g_MenuState = MENU_PARKING;
                    g_CurrentParkingIdx = nearParkingIdx;
                    g_SelectedItemIdx = 0;
                    UpdatePreviewForCurrentSelection();
                }
            }
        }
        else {
            DISABLE_CONTROL_ACTION(0, 21, true);
            DISABLE_CONTROL_ACTION(0, 22, true);

            int listSize = 0;
            if (g_MenuState == MENU_DEALERSHIP_CATEGORIES) listSize = (int)g_Categories.size();
            else if (g_MenuState == MENU_DEALERSHIP_CARS) listSize = (int)GetCarsInCategory(g_Categories[g_SelectedCategoryIdx]).size();
            else if (g_MenuState == MENU_PARKING) listSize = (int)GetMyCars().size();

            if (btnDown && listSize > 0) {
                g_SelectedItemIdx = (g_SelectedItemIdx + 1) % listSize;
                UpdatePreviewForCurrentSelection();
            }
            if (btnUp && listSize > 0) {
                g_SelectedItemIdx = (g_SelectedItemIdx - 1 + listSize) % listSize;
                UpdatePreviewForCurrentSelection();
            }

            if (btnX) {
                if (g_MenuState == MENU_DEALERSHIP_CARS) {
                    DeletePreviewVehicle();
                    g_MenuState = MENU_DEALERSHIP_CATEGORIES;
                    g_SelectedItemIdx = g_SelectedCategoryIdx;
                } else {
                    DeletePreviewVehicle();
                    g_MenuState = MENU_CLOSED;
                }
            }

            if (btnA) {
                if (g_MenuState == MENU_DEALERSHIP_CATEGORIES) {
                    g_SelectedCategoryIdx = g_SelectedItemIdx;
                    g_MenuState = MENU_DEALERSHIP_CARS;
                    g_SelectedItemIdx = 0;
                    UpdatePreviewForCurrentSelection();
                }
                else if (g_MenuState == MENU_DEALERSHIP_CARS) {
                    auto cars = GetCarsInCategory(g_Categories[g_SelectedCategoryIdx]);
                    if (!cars.empty() && g_SelectedItemIdx < (int)cars.size()) {
                        DealershipCar chosen = cars[g_SelectedItemIdx];
                        int cash = GetPlayerCash();
                        if (cash >= chosen.price) {
                            SetPlayerCash(cash - chosen.price);
                            OwnedCar newCar = { (int)g_OwnedCars.size() + 1, g_CurrentAccount, chosen.displayName, chosen.modelName,
                                4, 4, 4, 4, 0, 0, -1, -1, -1, -1, -1, 0, -1, -1, -1, -1, -1, -1, -1, "RP" + std::to_string(1001 + (int)g_OwnedCars.size()) };
                            g_OwnedCars.push_back(newCar);
                            SaveDatabase();
                            SpawnRealVehicle(g_OwnedCars.back(), DEALERSHIP_SPAWN_POS, DEALERSHIP_SPAWN_HEADING);
                            g_MenuState = MENU_CLOSED;
                            ShowNotification("Purchased " + chosen.displayName + " (Silver)!");
                        } else {
                            ShowNotification("Not enough money! Need $" + std::to_string(chosen.price));
                        }
                    }
                }
                else if (g_MenuState == MENU_PARKING && g_CurrentParkingIdx >= 0) {
                    auto myCars = GetMyCars();
                    if (!myCars.empty() && g_SelectedItemIdx < (int)myCars.size()) {
                        ParkingSpot spot = g_ParkingSpots[g_CurrentParkingIdx];
                        SpawnRealVehicle(*myCars[g_SelectedItemIdx], spot.coords, spot.heading);
                        g_MenuState = MENU_CLOSED;
                        ShowNotification("Spawned " + myCars[g_SelectedItemIdx]->displayName);
                    }
                }
            }
            DrawMenu();
        }

        if (GetTickCount() < g_NotifyTimer && !g_NotifyMsg.empty()) {
            DRAW_RECT(0.5f, 0.10f, 0.35f, 0.04f, 15, 23, 42, 230);
            DrawTextUI(g_NotifyMsg, 0.5f, 0.088f, 0.38f, 34, 197, 94, 255, 1);
        }

        scriptWait(0);
    }
}

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved) {
    if (reason == DLL_PROCESS_ATTACH) scriptRegister(hInstance, ScriptMain);
    else if (reason == DLL_PROCESS_DETACH) scriptUnregister(hInstance);
    return TRUE;
}
