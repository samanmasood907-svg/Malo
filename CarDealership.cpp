#include <windows.h>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cstdint>

extern "C" {
    __declspec(dllimport) void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
    __declspec(dllimport) void scriptUnregister(HMODULE module);
    __declspec(dllimport) void scriptWait(DWORD time);
    __declspec(dllimport) void nativeInit(UINT64 hash);
    __declspec(dllimport) void nativePush64(UINT64 val);
    __declspec(dllimport) PUINT64 nativeCall();
}

#define WAIT(x) scriptWait(x)
typedef DWORD Void;
typedef DWORD Any;
typedef DWORD uint;
typedef DWORD Hash;
typedef int Entity;
typedef int Player;
typedef int Ped;
typedef int Vehicle;
typedef int Blip;
typedef struct { alignas(8) float x; alignas(8) float y; alignas(8) float z; } Vector3;

template <typename T> static inline void nativePush(T val) {
    UINT64 val64 = 0;
    if (sizeof(T) > sizeof(UINT64)) throw "error";
    *reinterpret_cast<T*>(&val64) = val;
    nativePush64(val64);
}
static inline void pushArgs() {}
template <typename First, typename... Rest> static inline void pushArgs(First first, Rest... rest) {
    nativePush(first);
    pushArgs(rest...);
}
template <typename R, typename... Args> static inline R invoke(UINT64 hash, Args... args) {
    nativeInit(hash);
    pushArgs(args...);
    return *reinterpret_cast<R*>(nativeCall());
}
template <typename... Args> static inline void invokeVoid(UINT64 hash, Args... args) {
    nativeInit(hash);
    pushArgs(args...);
    nativeCall();
}

namespace PLAYER {
    static inline Ped PLAYER_PED_ID() { return invoke<Ped>(0xD80958FC74E988A6); }
}
namespace ENTITY {
    static inline Hash GET_ENTITY_MODEL(Entity e) { return invoke<Hash>(0x9F47B058362C84B5, e); }
    static inline Vector3 GET_ENTITY_COORDS(Entity e, BOOL alive) { return invoke<Vector3>(0x3FEF770D40960D5A, e, alive); }
    static inline BOOL DOES_ENTITY_EXIST(Entity e) { return invoke<BOOL>(0x7239B21A38F536BA, e); }
    static inline void SET_ENTITY_AS_MISSION_ENTITY(Entity e, BOOL p1, BOOL p2) { invokeVoid(0xAD738C3085FE7E11, e, p1, p2); }
    static inline void FREEZE_ENTITY_POSITION(Entity e, BOOL toggle) { invokeVoid(0x428CA6DBD1094446, e, toggle); }
    static inline void SET_ENTITY_COLLISION(Entity e, BOOL toggle, BOOL keepPhysics) { invokeVoid(0x1A9205C1B9EE827F, e, toggle, keepPhysics); }
    static inline void SET_ENTITY_INVINCIBLE(Entity e, BOOL toggle) { invokeVoid(0x3882114BDE571AD4, e, toggle); }
    static inline void SET_ENTITY_HEADING(Entity e, float heading) { invokeVoid(0x8E2530AA8ADA980E, e, heading); }
}
namespace VEHICLE {
    static inline Vehicle CREATE_VEHICLE(Hash model, float x, float y, float z, float heading, BOOL isNetwork, BOOL netMission) { return invoke<Vehicle>(0xAF35D0D2583051B0, model, x, y, z, heading, isNetwork, netMission); }
    static inline void DELETE_VEHICLE(Vehicle* veh) { invokeVoid(0xEA386986E786A54F, veh); }
    static inline void SET_VEHICLE_DOORS_LOCKED(Vehicle veh, int status) { invokeVoid(0xB664292EAECF7FA6, veh, status); }
    static inline void SET_VEHICLE_ON_GROUND_PROPERLY(Vehicle veh) { invoke<BOOL>(0x49733E92263139D1, veh); }
    static inline void SET_VEHICLE_ENGINE_ON(Vehicle veh, BOOL val, BOOL instantly, BOOL noAutoTurnOn) { invokeVoid(0x2497C4717C8B881E, veh, val, instantly, noAutoTurnOn); }
    static inline void SET_VEHICLE_MOD_KIT(Vehicle veh, int modKit) { invokeVoid(0x1F2AA07F00B3217A, veh, modKit); }
    static inline void SET_VEHICLE_COLOURS(Vehicle veh, int primary, int secondary) { invokeVoid(0x4F1D4BE3A7F24601, veh, primary, secondary); }
    static inline void GET_VEHICLE_COLOURS(Vehicle veh, int* primary, int* secondary) { invokeVoid(0xA19435F193E081AC, veh, primary, secondary); }
    static inline void SET_VEHICLE_EXTRA_COLOURS(Vehicle veh, int pearl, int wheel) { invokeVoid(0x2036F561ADD12E33, veh, pearl, wheel); }
    static inline void GET_VEHICLE_EXTRA_COLOURS(Vehicle veh, int* pearl, int* wheel) { invokeVoid(0x3BC4245933A166F7, veh, pearl, wheel); }
    static inline void SET_VEHICLE_WHEEL_TYPE(Vehicle veh, int type) { invokeVoid(0x487EB21CC7295BA1, veh, type); }
    static inline int GET_VEHICLE_WHEEL_TYPE(Vehicle veh) { return invoke<int>(0xB3ED155309F7CEBF, veh); }
    static inline void SET_VEHICLE_WINDOW_TINT(Vehicle veh, int tint) { invokeVoid(0x57C51E6BAD752696, veh, tint); }
    static inline int GET_VEHICLE_WINDOW_TINT(Vehicle veh) { return invoke<int>(0x0EE21293DAD47C95, veh); }
    static inline void SET_VEHICLE_NUMBER_PLATE_TEXT_INDEX(Vehicle veh, int index) { invokeVoid(0x9088EB5A43FFB0A1, veh, index); }
    static inline int GET_VEHICLE_NUMBER_PLATE_TEXT_INDEX(Vehicle veh) { return invoke<int>(0xF11BC2DD9A3E7195, veh); }
    static inline void TOGGLE_VEHICLE_MOD(Vehicle veh, int modType, BOOL toggle) { invokeVoid(0x2A1F4F37F95BAD08, veh, modType, toggle); }
    static inline BOOL IS_TOGGLE_MOD_ON(Vehicle veh, int modType) { return invoke<BOOL>(0x84B233A8C8FC8AE7, veh, modType); }
    static inline void SET_VEHICLE_MOD(Vehicle veh, int modType, int modIndex, BOOL customTires) { invokeVoid(0x6AF0636DDEDCB6DD, veh, modType, modIndex, customTires); }
    static inline int GET_VEHICLE_MOD(Vehicle veh, int modType) { return invoke<int>(0x772960298DA26FDB, veh, modType); }
    static inline void _SET_VEHICLE_NEON_LIGHT_ENABLED(Vehicle veh, int index, BOOL toggle) { invokeVoid(0x2AA720E4287BF269, veh, index, toggle); }
    static inline void _SET_VEHICLE_NEON_LIGHTS_COLOUR(Vehicle veh, int r, int g, int b) { invokeVoid(0x8E0A582209A62695, veh, r, g, b); }
    static inline void _GET_VEHICLE_NEON_LIGHTS_COLOUR(Vehicle veh, int* r, int* g, int* b) { invokeVoid(0x7619EEE8C886757F, veh, r, g, b); }
}
namespace PED {
    static inline void SET_PED_INTO_VEHICLE(Ped ped, Vehicle veh, int seat) { invokeVoid(0xF75B0D629E1C063D, ped, veh, seat); }
    static inline BOOL IS_PED_IN_ANY_VEHICLE(Ped ped, BOOL atGetIn) { return invoke<BOOL>(0x997ABD671D25CA0B, ped, atGetIn); }
    static inline Vehicle GET_VEHICLE_PED_IS_IN(Ped ped, BOOL lastVeh) { return invoke<Vehicle>(0x9A9112A0FE9A4713, ped, lastVeh); }
}
namespace STREAMING {
    static inline BOOL IS_MODEL_IN_CDIMAGE(Hash model) { return invoke<BOOL>(0x35B9E0803292B641, model); }
    static inline BOOL IS_MODEL_A_VEHICLE(Hash model) { return invoke<BOOL>(0x19AAC8F07BFEC53E, model); }
    static inline void REQUEST_MODEL(Hash model) { invokeVoid(0x963D27A58DF860AC, model); }
    static inline BOOL HAS_MODEL_LOADED(Hash model) { return invoke<BOOL>(0x98A4EB5D89A0C952, model); }
    static inline void SET_MODEL_AS_NO_LONGER_NEEDED(Hash model) { invokeVoid(0xE532F5D78798DAAB, model); }
}
namespace GAMEPLAY {
    static inline Hash GET_HASH_KEY(char* str) { return invoke<Hash>(0xD24D37CC275948CC, str); }
    static inline void CLEAR_AREA_OF_VEHICLES(float x, float y, float z, float radius, BOOL p4, BOOL p5, BOOL p6, BOOL p7, BOOL p8) { invokeVoid(0x01C7B9B38428AEB6, x, y, z, radius, p4, p5, p6, p7, p8); }
}
namespace STATS {
    static inline BOOL STAT_GET_INT(Hash statHash, int* outValue, int p2) { return invoke<BOOL>(0x767FBC2AC802EF3D, statHash, outValue, p2); }
    static inline BOOL STAT_SET_INT(Hash statHash, int value, BOOL save) { return invoke<BOOL>(0xB3271D7AB655B441, statHash, value, save); }
}
namespace UI {
    static inline void _SET_NOTIFICATION_TEXT_ENTRY(char* type) { invokeVoid(0x202709F4C58A0424, type); }
    static inline void _ADD_TEXT_COMPONENT_STRING(char* text) { invokeVoid(0x6C188BE134E074AA, text); }
    static inline int _DRAW_NOTIFICATION(BOOL blink, BOOL p1) { return invoke<int>(0x2ED7843F8F801023, blink, p1); }
    static inline void _SET_TEXT_COMPONENT_FORMAT(char* inputType) { invokeVoid(0x8509B634FBE7DA11, inputType); }
    static inline void _DISPLAY_HELP_TEXT_FROM_STRING_LABEL(int p0, BOOL loop, BOOL beep, int shape) { invokeVoid(0x238FFE5C7B0498A6, p0, loop, beep, shape); }
    static inline void SET_TEXT_FONT(int font) { invokeVoid(0x66E0276CC5F6B9DA, font); }
    static inline void SET_TEXT_SCALE(float p0, float size) { invokeVoid(0x07C837F9A01C34C9, p0, size); }
    static inline void SET_TEXT_COLOUR(int r, int g, int b, int a) { invokeVoid(0xBE6B23FFA53FB442, r, g, b, a); }
    static inline void SET_TEXT_OUTLINE() { invokeVoid(0x2513DFB0FB8400FE); }
    static inline void _SET_TEXT_ENTRY(char* text) { invokeVoid(0x25FBB336DF1804CB, text); }
    static inline void _DRAW_TEXT(float x, float y) { invokeVoid(0xCD015E5BB0D96A57, x, y); }
    static inline Blip ADD_BLIP_FOR_COORD(float x, float y, float z) { return invoke<Blip>(0x5A039BB0BCA604B6, x, y, z); }
    static inline void SET_BLIP_SPRITE(Blip blip, int spriteId) { invokeVoid(0xDF735600A4696DAF, blip, spriteId); }
    static inline void SET_BLIP_COLOUR(Blip blip, int color) { invokeVoid(0x03D7FB09E75D6B7E, blip, color); }
    static inline void SET_BLIP_AS_SHORT_RANGE(Blip blip, BOOL toggle) { invokeVoid(0xBE8BE4FE60E27B72, blip, toggle); }
    static inline void BEGIN_TEXT_COMMAND_SET_BLIP_NAME(char* text) { invokeVoid(0xF9113A30DE5C6670, text); }
    static inline void END_TEXT_COMMAND_SET_BLIP_NAME(Blip blip) { invokeVoid(0xBC38B49BCB83BC9B, blip); }
}
namespace GRAPHICS {
    static inline void DRAW_RECT(float x, float y, float w, float h, int r, int g, int b, int a) { invokeVoid(0x3A618A217E5154F0, x, y, w, h, r, g, b, a); }
    static inline void DRAW_MARKER(int type, float x, float y, float z, float dx, float dy, float dz, float rx, float ry, float rz, float sx, float sy, float sz, int r, int g, int b, int a, BOOL bob, BOOL faceCam, int p19, BOOL rotate, char* dict, char* name, BOOL drawOnEnts) { invokeVoid(0x28477EC23D892089, type, x, y, z, dx, dy, dz, rx, ry, rz, sx, sy, sz, r, g, b, a, bob, faceCam, p19, rotate, dict, name, drawOnEnts); }
}
namespace CONTROLS {
    static inline BOOL IS_CONTROL_JUST_PRESSED(int inputGroup, int control) { return invoke<BOOL>(0x580417101DDB492F, inputGroup, control); }
    static inline BOOL IS_DISABLED_CONTROL_JUST_PRESSED(int inputGroup, int control) { return invoke<BOOL>(0x91AEF906BCA88877, inputGroup, control); }
    static inline void DISABLE_CONTROL_ACTION(int inputGroup, int control, BOOL disable) { invokeVoid(0xFE99B66D079CF6BC, inputGroup, control, disable); }
}
namespace SYSTEM {
    static inline float VDIST(float x1, float y1, float z1, float x2, float y2, float z2) { return invoke<float>(0x2A488C176D52CCA5, x1, y1, z1, x2, y2, z2); }
}
struct CarItem {
    std::string category;
    std::string name;
    std::string model;
    int price;
};

struct ParkingSpot {
    std::string name;
    float x, y, z, heading;
};

struct OwnedCarData {
    std::string model;
    std::string displayName;
    int primaryColor;
    int secondaryColor;
    int pearlColor;
    int wheelColor;
    int wheelType;
    int windowTint;
    int plateIndex;
    int turbo;
    int xenon;
    int neonR, neonG, neonB;
    int mods[50];
};

std::vector<CarItem> shopCars = {
    {"Super", "Adder", "adder", 1000000},
    {"Super", "Autarch", "autarch", 1750000},
    {"Super", "Banshee 900R", "banshee2", 950000},
    {"Super", "Bullet", "bullet", 550000},
    {"Super", "Cheetah", "cheetah", 650000},
    {"Super", "Cyclone", "cyclone", 1890000},
    {"Super", "Deveste Eight", "deveste", 1795000},
    {"Super", "Emerus", "emerus", 2750000},
    {"Super", "Entity XF", "entityxf", 795000},
    {"Super", "Entity XXR", "entity2", 2305000},
    {"Super", "ETR1", "sheava", 1995000},
    {"Super", "T20", "t20", 2200000},
    {"Super", "Zentorno", "zentorno", 725000},
    {"Super", "Krieger", "krieger", 2875000},
    {"Sports", "Elegy RH8", "elegy2", 95000},
    {"Sports", "Jester", "jester", 240000},
    {"Sports", "Massacro", "massacro", 275000},
    {"Sports", "Kuruma", "kuruma", 126000},
    {"Sports", "Sultan RS", "sultanrs", 795000},
    {"Sports", "Comet SR", "comet5", 1145000},
    {"Sports", "Pariah", "pariah", 1420000},
    {"Sports", "Itali GTO", "italigto", 1965000},
    {"SUV", "Baller LE", "baller3", 149000},
    {"SUV", "Dubsta 6x6", "dubsta3", 249000},
    {"SUV", "Huntley S", "huntley", 195000},
    {"SUV", "Toros", "toros", 498000},
    {"SUV", "Rebla GTS", "rebla", 1175000},
    {"Muscle", "Dominator", "dominator", 35000},
    {"Muscle", "Gauntlet", "gauntlet", 32000},
    {"Muscle", "Sabre Turbo", "sabregt", 15000},
    {"Muscle", "Dukes", "dukes", 62000},
    {"Off-Road", "Sandking XL", "sandking", 45000},
    {"Off-Road", "Brawler", "brawler", 715000},
    {"Off-Road", "Kamacho", "kamacho", 345000},
    {"Off-Road", "Trophy Truck", "trophytruck", 550000},
    {"Motorcycle", "Bati 801", "bati", 15000},
    {"Motorcycle", "Akuma", "akuma", 9000},
    {"Motorcycle", "Hakuchou", "hakuchou", 82000},
    {"Motorcycle", "Shotaro", "shotaro", 2225000}
};

std::vector<std::string> categories = {"Super", "Sports", "SUV", "Muscle", "Off-Road", "Motorcycle"};

const float SHOP_X = -38.80f;
const float SHOP_Y = -1109.50f;
const float SHOP_Z = 26.42f;

const float PREVIEW_X = -44.20f;
const float PREVIEW_Y = -1098.50f;
const float PREVIEW_Z = 26.42f;

std::vector<ParkingSpot> parkingSpots = {
    {"Parking - Pillbox Hill", -30.5f, -1089.2f, 26.4f, 70.0f},
    {"Parking - Central Garage", 215.8f, -809.5f, 30.7f, 250.0f},
    {"Parking - Legion Square", 232.1f, -788.4f, 30.6f, 160.0f},
    {"Parking - Airport LSIA", -1034.6f, -2733.1f, 20.1f, 330.0f},
    {"Parking - Sandy Shores", 1737.5f, 3709.8f, 34.1f, 20.0f},
    {"Parking - Paleto Bay", -245.4f, 6258.2f, 31.4f, 225.0f},
    {"Parking - Vespucci Beach", -1184.2f, -1509.5f, 4.3f, 125.0f},
    {"Parking - Del Perro Pier", -1615.4f, -1062.8f, 13.0f, 50.0f},
    {"Parking - Vinewood Blvd", 318.5f, 168.4f, 103.5f, 160.0f},
    {"Parking - Eclipse Towers", -773.4f, 312.5f, 85.7f, 180.0f},
    {"Parking - Casino Diamond", 925.3f, 51.2f, 80.9f, 60.0f},
    {"Parking - Maze Bank Arena", -254.8f, -2024.6f, 29.9f, 320.0f},
    {"Parking - Hospital Pillbox", 307.2f, -595.4f, 43.2f, 70.0f},
    {"Parking - Police Station LSPD", 408.5f, -980.2f, 29.2f, 50.0f},
    {"Parking - Grove Street", 102.4f, -1938.5f, 20.8f, 320.0f},
    {"Parking - La Mesa", 726.4f, -1088.2f, 22.1f, 270.0f},
    {"Parking - Mirror Park", 1152.3f, -455.8f, 66.9f, 75.0f},
    {"Parking - Chumash", -3152.4f, 1125.6f, 20.8f, 340.0f},
    {"Parking - Harmony", 548.2f, 2670.4f, 42.1f, 10.0f},
    {"Parking - Grapeseed", 1692.5f, 4785.3f, 41.9f, 90.0f},
    {"Parking - Mount Chiliad", 425.6f, 6465.2f, 28.8f, 50.0f},
    {"Parking - Docks LS", 815.4f, -2982.6f, 6.0f, 270.0f}
};

std::vector<OwnedCarData> ownedCars;
Vehicle previewVeh = 0;
std::string currentPreviewModel = "";
float previewHeading = 0.0f;
Vehicle activeOwnedVeh = 0;
int activeOwnedIndex = -1;
DWORD lastSaveTime = 0;
HMODULE g_hModule = NULL;
std::string GetSaveFilePath() {
    char path[MAX_PATH];
    if (g_hModule != NULL && GetModuleFileNameA(g_hModule, path, MAX_PATH) > 0) {
        std::string fullPath(path);
        size_t pos = fullPath.find_last_of("\\/");
        if (pos != std::string::npos) {
            return fullPath.substr(0, pos + 1) + "OneStateAccountCars.txt";
        }
    }
    return "OneStateAccountCars.txt";
}

void SaveAllOwnedCars() {
    std::ofstream file(GetSaveFilePath(), std::ios::trunc);
    if (!file.is_open()) return;

    for (const auto& car : ownedCars) {
        file << car.model << "|"
             << car.displayName << "|"
             << car.primaryColor << "|"
             << car.secondaryColor << "|"
             << car.pearlColor << "|"
             << car.wheelColor << "|"
             << car.wheelType << "|"
             << car.windowTint << "|"
             << car.plateIndex << "|"
             << car.turbo << "|"
             << car.xenon << "|"
             << car.neonR << "|" << car.neonG << "|" << car.neonB;

        for (int i = 0; i < 50; i++) {
            file << "|" << car.mods[i];
        }
        file << "\n";
    }
    file.flush();
    file.close();
}

void LoadAllOwnedCars() {
    std::ifstream file(GetSaveFilePath());
    if (!file.is_open()) return;

    std::vector<OwnedCarData> loaded;
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string item;
        std::vector<std::string> tokens;
        while (std::getline(ss, item, '|')) {
            tokens.push_back(item);
        }

        if (tokens.size() >= 64) {
            OwnedCarData car;
            car.model = tokens[0];
            car.displayName = tokens[1];
            car.primaryColor = std::stoi(tokens[2]);
            car.secondaryColor = std::stoi(tokens[3]);
            car.pearlColor = std::stoi(tokens[4]);
            car.wheelColor = std::stoi(tokens[5]);
            car.wheelType = std::stoi(tokens[6]);
            car.windowTint = std::stoi(tokens[7]);
            car.plateIndex = std::stoi(tokens[8]);
            car.turbo = std::stoi(tokens[9]);
            car.xenon = std::stoi(tokens[10]);
            car.neonR = std::stoi(tokens[11]);
            car.neonG = std::stoi(tokens[12]);
            car.neonB = std::stoi(tokens[13]);

            for (int i = 0; i < 50; i++) {
                car.mods[i] = std::stoi(tokens[14 + i]);
            }
            loaded.push_back(car);
        }
    }
    file.close();
    if (!loaded.empty() || ownedCars.empty()) {
        ownedCars = loaded;
    }
}

int FindOwnedCarIndex(const std::string& model) {
    for (size_t i = 0; i < ownedCars.size(); i++) {
        if (ownedCars[i].model == model) return (int)i;
    }
    return -1;
}

void AddNewSilverCar(const std::string& model, const std::string& displayName) {
    OwnedCarData car;
    car.model = model;
    car.displayName = displayName;
    car.primaryColor = 4;
    car.secondaryColor = 4;
    car.pearlColor = 4;
    car.wheelColor = 156;
    car.wheelType = 0;
    car.windowTint = 0;
    car.plateIndex = 0;
    car.turbo = 0;
    car.xenon = 0;
    car.neonR = 0; car.neonG = 0; car.neonB = 0;
    for (int i = 0; i < 50; i++) car.mods[i] = -1;

    ownedCars.push_back(car);
    SaveAllOwnedCars();
}
void CaptureVehicleCustomizations(Vehicle veh, OwnedCarData& data) {
    if (!ENTITY::DOES_ENTITY_EXIST(veh)) return;

    VEHICLE::GET_VEHICLE_COLOURS(veh, &data.primaryColor, &data.secondaryColor);
    VEHICLE::GET_VEHICLE_EXTRA_COLOURS(veh, &data.pearlColor, &data.wheelColor);
    data.wheelType = VEHICLE::GET_VEHICLE_WHEEL_TYPE(veh);
    data.windowTint = VEHICLE::GET_VEHICLE_WINDOW_TINT(veh);
    data.plateIndex = VEHICLE::GET_VEHICLE_NUMBER_PLATE_TEXT_INDEX(veh);
    data.turbo = VEHICLE::IS_TOGGLE_MOD_ON(veh, 18) ? 1 : 0;
    data.xenon = VEHICLE::IS_TOGGLE_MOD_ON(veh, 22) ? 1 : 0;
    VEHICLE::_GET_VEHICLE_NEON_LIGHTS_COLOUR(veh, &data.neonR, &data.neonG, &data.neonB);

    for (int i = 0; i < 50; i++) {
        if (i == 18 || i == 22) continue;
        data.mods[i] = VEHICLE::GET_VEHICLE_MOD(veh, i);
    }
}

void ApplyVehicleCustomizations(Vehicle veh, const OwnedCarData& data) {
    if (!ENTITY::DOES_ENTITY_EXIST(veh)) return;

    VEHICLE::SET_VEHICLE_MOD_KIT(veh, 0);
    VEHICLE::SET_VEHICLE_COLOURS(veh, data.primaryColor, data.secondaryColor);
    VEHICLE::SET_VEHICLE_EXTRA_COLOURS(veh, data.pearlColor, data.wheelColor);
    VEHICLE::SET_VEHICLE_WHEEL_TYPE(veh, data.wheelType);
    VEHICLE::SET_VEHICLE_WINDOW_TINT(veh, data.windowTint);
    VEHICLE::SET_VEHICLE_NUMBER_PLATE_TEXT_INDEX(veh, data.plateIndex);

    VEHICLE::TOGGLE_VEHICLE_MOD(veh, 18, data.turbo == 1);
    VEHICLE::TOGGLE_VEHICLE_MOD(veh, 22, data.xenon == 1);

    if (data.neonR > 0 || data.neonG > 0 || data.neonB > 0) {
        for (int n = 0; n < 4; n++) VEHICLE::_SET_VEHICLE_NEON_LIGHT_ENABLED(veh, n, true);
        VEHICLE::_SET_VEHICLE_NEON_LIGHTS_COLOUR(veh, data.neonR, data.neonG, data.neonB);
    }

    for (int i = 0; i < 50; i++) {
        if (i == 18 || i == 22) continue;
        if (data.mods[i] != -1) {
            VEHICLE::SET_VEHICLE_MOD(veh, i, data.mods[i], false);
        }
    }
}

int GetPlayerMoney() {
    int mpWallet = 0, mpBank = 0, spCash = 0;
    STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY((char*)"MP0_WALLET_BALANCE"), &mpWallet, -1);
    STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY((char*)"MP0_BANK_BALANCE"), &mpBank, -1);
    if (mpWallet > 0 || mpBank > 0) return mpWallet + mpBank;

    Hash model = ENTITY::GET_ENTITY_MODEL(PLAYER::PLAYER_PED_ID());
    if (model == GAMEPLAY::GET_HASH_KEY((char*)"player_zero"))
        STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY((char*)"SP0_TOTAL_CASH"), &spCash, -1);
    else if (model == GAMEPLAY::GET_HASH_KEY((char*)"player_one"))
        STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY((char*)"SP1_TOTAL_CASH"), &spCash, -1);
    else if (model == GAMEPLAY::GET_HASH_KEY((char*)"player_two"))
        STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY((char*)"SP2_TOTAL_CASH"), &spCash, -1);
    
    return spCash;
}

bool DeductPlayerMoney(int amount) {
    if (amount <= 0) return true;
    int mpWallet = 0, mpBank = 0;
    STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY((char*)"MP0_WALLET_BALANCE"), &mpWallet, -1);
    STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY((char*)"MP0_BANK_BALANCE"), &mpBank, -1);

    if (mpWallet >= amount) {
        STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY((char*)"MP0_WALLET_BALANCE"), mpWallet - amount, true);
        return true;
    } else if ((mpWallet + mpBank) >= amount) {
        int rem = amount - mpWallet;
        STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY((char*)"MP0_WALLET_BALANCE"), 0, true);
        STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY((char*)"MP0_BANK_BALANCE"), mpBank - rem, true);
        return true;
    }

    int spCash = GetPlayerMoney();
    if (spCash >= amount) {
        Hash model = ENTITY::GET_ENTITY_MODEL(PLAYER::PLAYER_PED_ID());
        if (model == GAMEPLAY::GET_HASH_KEY((char*)"player_zero"))
            STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY((char*)"SP0_TOTAL_CASH"), spCash - amount, true);
        else if (model == GAMEPLAY::GET_HASH_KEY((char*)"player_one"))
            STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY((char*)"SP1_TOTAL_CASH"), spCash - amount, true);
        else if (model == GAMEPLAY::GET_HASH_KEY((char*)"player_two"))
            STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY((char*)"SP2_TOTAL_CASH"), spCash - amount, true);
        return true;
    }
    return false;
}

void ShowNotification(const std::string& text) {
    UI::_SET_NOTIFICATION_TEXT_ENTRY((char*)"STRING");
    UI::_ADD_TEXT_COMPONENT_STRING((char*)text.c_str());
    UI::_DRAW_NOTIFICATION(false, false);
}

void ShowHelpText(const std::string& text) {
    UI::_SET_TEXT_COMPONENT_FORMAT((char*)"STRING");
    UI::_ADD_TEXT_COMPONENT_STRING((char*)text.c_str());
    UI::_DISPLAY_HELP_TEXT_FROM_STRING_LABEL(0, 0, 1, -1);
}

void DeletePreviewVehicle() {
    if (previewVeh != 0) {
        if (ENTITY::DOES_ENTITY_EXIST(previewVeh)) {
            ENTITY::SET_ENTITY_AS_MISSION_ENTITY(previewVeh, true, true);
            VEHICLE::DELETE_VEHICLE(&previewVeh);
        }
        previewVeh = 0;
    }
    currentPreviewModel = "";
}

void UpdatePreviewVehicle(const std::string& modelName) {
    if (currentPreviewModel != modelName) {
        DeletePreviewVehicle();
        Hash hash = GAMEPLAY::GET_HASH_KEY((char*)modelName.c_str());
        if (STREAMING::IS_MODEL_IN_CDIMAGE(hash) && STREAMING::IS_MODEL_A_VEHICLE(hash)) {
            STREAMING::REQUEST_MODEL(hash);
            int timeout = 0;
            while (!STREAMING::HAS_MODEL_LOADED(hash) && timeout < 150) {
                WAIT(5);
                timeout++;
            }
            if (STREAMING::HAS_MODEL_LOADED(hash)) {
                previewVeh = VEHICLE::CREATE_VEHICLE(hash, PREVIEW_X, PREVIEW_Y, PREVIEW_Z, previewHeading, false, false);
                if (ENTITY::DOES_ENTITY_EXIST(previewVeh)) {
                    VEHICLE::SET_VEHICLE_COLOURS(previewVeh, 4, 4);
                    ENTITY::FREEZE_ENTITY_POSITION(previewVeh, true);
                    ENTITY::SET_ENTITY_COLLISION(previewVeh, false, false);
                    VEHICLE::SET_VEHICLE_DOORS_LOCKED(previewVeh, 2);
                    ENTITY::SET_ENTITY_INVINCIBLE(previewVeh, true);
                    VEHICLE::SET_VEHICLE_ON_GROUND_PROPERLY(previewVeh);
                }
                STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(hash);
                currentPreviewModel = modelName;
            }
        }
    }
    if (previewVeh != 0 && ENTITY::DOES_ENTITY_EXIST(previewVeh)) {
        previewHeading += 0.7f;
        if (previewHeading >= 360.0f) previewHeading = 0.0f;
        ENTITY::SET_ENTITY_HEADING(previewVeh, previewHeading);
    }
}
void SpawnOwnedVehicle(int carIndex, float x, float y, float z, float heading) {
    if (carIndex < 0 || carIndex >= (int)ownedCars.size()) return;
    OwnedCarData& data = ownedCars[carIndex];

    if (activeOwnedVeh != 0 && ENTITY::DOES_ENTITY_EXIST(activeOwnedVeh)) {
        if (activeOwnedIndex >= 0 && activeOwnedIndex < (int)ownedCars.size()) {
            CaptureVehicleCustomizations(activeOwnedVeh, ownedCars[activeOwnedIndex]);
            SaveAllOwnedCars();
        }
        ENTITY::SET_ENTITY_AS_MISSION_ENTITY(activeOwnedVeh, true, true);
        VEHICLE::DELETE_VEHICLE(&activeOwnedVeh);
        activeOwnedVeh = 0;
    }

    Hash hash = GAMEPLAY::GET_HASH_KEY((char*)data.model.c_str());
    if (!STREAMING::IS_MODEL_IN_CDIMAGE(hash)) return;

    STREAMING::REQUEST_MODEL(hash);
    int timeout = 0;
    while (!STREAMING::HAS_MODEL_LOADED(hash) && timeout < 150) {
        WAIT(5);
        timeout++;
    }
    if (STREAMING::HAS_MODEL_LOADED(hash)) {
        GAMEPLAY::CLEAR_AREA_OF_VEHICLES(x, y, z, 4.0f, false, false, false, false, false);
        Vehicle veh = VEHICLE::CREATE_VEHICLE(hash, x, y, z, heading, true, false);
        if (ENTITY::DOES_ENTITY_EXIST(veh)) {
            ENTITY::SET_ENTITY_AS_MISSION_ENTITY(veh, true, true);
            ApplyVehicleCustomizations(veh, data);
            VEHICLE::SET_VEHICLE_ON_GROUND_PROPERLY(veh);
            VEHICLE::SET_VEHICLE_ENGINE_ON(veh, true, true, false);
            PED::SET_PED_INTO_VEHICLE(PLAYER::PLAYER_PED_ID(), veh, -1);
            activeOwnedVeh = veh;
            activeOwnedIndex = carIndex;
        }
        STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(hash);
    }
}

void DrawRect(float x, float y, float w, float h, int r, int g, int b, int a) {
    GRAPHICS::DRAW_RECT(x, y, w, h, r, g, b, a);
}

void DrawMenuText(const std::string& text, float x, float y, float scale, int r, int g, int b, int a) {
    UI::SET_TEXT_FONT(0);
    UI::SET_TEXT_SCALE(0.0f, scale);
    UI::SET_TEXT_COLOUR(r, g, b, a);
    UI::SET_TEXT_OUTLINE();
    UI::_SET_TEXT_ENTRY((char*)"STRING");
    UI::_ADD_TEXT_COMPONENT_STRING((char*)text.c_str());
    UI::_DRAW_TEXT(x, y);
}

bool IsAcceptJustPressed() {
    return CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 21) || CONTROLS::IS_CONTROL_JUST_PRESSED(0, 201);
}

bool IsCancelJustPressed() {
    return CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 22) || CONTROLS::IS_CONTROL_JUST_PRESSED(0, 202);
}

bool IsDownJustPressed() {
    return CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 187) || CONTROLS::IS_CONTROL_JUST_PRESSED(0, 173);
}

bool IsUpJustPressed() {
    return CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 188) || CONTROLS::IS_CONTROL_JUST_PRESSED(0, 172);
}

void main() {
    LoadAllOwnedCars();

    Blip shopBlip = UI::ADD_BLIP_FOR_COORD(SHOP_X, SHOP_Y, SHOP_Z);
    UI::SET_BLIP_SPRITE(shopBlip, 225);
    UI::SET_BLIP_COLOUR(shopBlip, 2);
    UI::SET_BLIP_AS_SHORT_RANGE(shopBlip, true);
    UI::BEGIN_TEXT_COMMAND_SET_BLIP_NAME((char*)"STRING");
    UI::_ADD_TEXT_COMPONENT_STRING((char*)"Peshangay Sayara (Shop)");
    UI::END_TEXT_COMMAND_SET_BLIP_NAME(shopBlip);

    for (const auto& spot : parkingSpots) {
        Blip pBlip = UI::ADD_BLIP_FOR_COORD(spot.x, spot.y, spot.z);
        UI::SET_BLIP_SPRITE(pBlip, 357);
        UI::SET_BLIP_COLOUR(pBlip, 3);
        UI::SET_BLIP_AS_SHORT_RANGE(pBlip, true);
        UI::BEGIN_TEXT_COMMAND_SET_BLIP_NAME((char*)"STRING");
        UI::_ADD_TEXT_COMPONENT_STRING((char*)spot.name.c_str());
        UI::END_TEXT_COMMAND_SET_BLIP_NAME(pBlip);
    }

    int menuState = 0;
    int selectedIndex = 0;
    std::string selectedCategory = "";
    int activeParkingIndex = -1;

    while (true) {
        Ped playerPed = PLAYER::PLAYER_PED_ID();
        Vector3 pos = ENTITY::GET_ENTITY_COORDS(playerPed, true);

        if (GetTickCount() - lastSaveTime > 2000) {
            lastSaveTime = GetTickCount();
            if (PED::IS_PED_IN_ANY_VEHICLE(playerPed, false)) {
                Vehicle currentVeh = PED::GET_VEHICLE_PED_IS_IN(playerPed, false);
                if (currentVeh == activeOwnedVeh && activeOwnedIndex >= 0 && activeOwnedIndex < (int)ownedCars.size()) {
                    CaptureVehicleCustomizations(currentVeh, ownedCars[activeOwnedIndex]);
                    SaveAllOwnedCars();
                } else {
                    Hash vehHash = ENTITY::GET_ENTITY_MODEL(currentVeh);
                    for (size_t i = 0; i < ownedCars.size(); i++) {
                        if (GAMEPLAY::GET_HASH_KEY((char*)ownedCars[i].model.c_str()) == vehHash) {
                            activeOwnedVeh = currentVeh;
                            activeOwnedIndex = (int)i;
                            CaptureVehicleCustomizations(currentVeh, ownedCars[i]);
                            SaveAllOwnedCars();
                            break;
                        }
                    }
                }
            }
        }

        if (menuState != 0) {
            CONTROLS::DISABLE_CONTROL_ACTION(0, 21, true);
            CONTROLS::DISABLE_CONTROL_ACTION(0, 22, true);
            CONTROLS::DISABLE_CONTROL_ACTION(0, 24, true);
            CONTROLS::DISABLE_CONTROL_ACTION(0, 25, true);
            CONTROLS::DISABLE_CONTROL_ACTION(0, 187, true);
            CONTROLS::DISABLE_CONTROL_ACTION(0, 188, true);
        }

        float distToShop = SYSTEM::VDIST(pos.x, pos.y, pos.z, SHOP_X, SHOP_Y, SHOP_Z);
        if (distToShop < 35.0f) {
            GRAPHICS::DRAW_MARKER(1, SHOP_X, SHOP_Y, SHOP_Z - 1.0f, 0, 0, 0, 0, 0, 0, 2.0f, 2.0f, 0.5f, 0, 255, 0, 160, false, true, 2, false, NULL, NULL, false);
            if (distToShop < 2.2f && menuState == 0 && !PED::IS_PED_IN_ANY_VEHICLE(playerPed, false)) {
                ShowHelpText("Dast bne ba ~INPUT_SPRINT~ (A) bo krdnaway Peshangay Sayara");
                CONTROLS::DISABLE_CONTROL_ACTION(0, 21, true);
                if (IsAcceptJustPressed()) {
                    menuState = 1;
                    selectedIndex = 0;
                }
            }
        }

        if ((menuState == 1 || menuState == 2) && distToShop > 4.0f) {
            DeletePreviewVehicle();
            menuState = 0;
        }

        for (size_t i = 0; i < parkingSpots.size(); i++) {
            float distP = SYSTEM::VDIST(pos.x, pos.y, pos.z, parkingSpots[i].x, parkingSpots[i].y, parkingSpots[i].z);
            if (distP < 35.0f) {
                GRAPHICS::DRAW_MARKER(1, parkingSpots[i].x, parkingSpots[i].y, parkingSpots[i].z - 1.0f, 0, 0, 0, 0, 0, 0, 2.5f, 2.5f, 0.6f, 0, 150, 255, 160, false, true, 2, false, NULL, NULL, false);
                if (distP < 2.5f && menuState == 0 && !PED::IS_PED_IN_ANY_VEHICLE(playerPed, false)) {
                    ShowHelpText("Dast bne ba ~INPUT_SPRINT~ (A) bo krdnaway Garaj (Sayara Krdrawakan)");
                    CONTROLS::DISABLE_CONTROL_ACTION(0, 21, true);
                    if (IsAcceptJustPressed()) {
                        LoadAllOwnedCars();
                        menuState = 3;
                        selectedIndex = 0;
                        activeParkingIndex = (int)i;
                    }
                }
            }
        }

        if (menuState == 3 && activeParkingIndex >= 0) {
            float distActiveP = SYSTEM::VDIST(pos.x, pos.y, pos.z, parkingSpots[activeParkingIndex].x, parkingSpots[activeParkingIndex].y, parkingSpots[activeParkingIndex].z);
            if (distActiveP > 4.5f) {
                menuState = 0;
                activeParkingIndex = -1;
            }
        }

        if (menuState == 1) {
            DeletePreviewVehicle();
            DrawRect(0.32f, 0.14f, 0.24f, 0.05f, 20, 130, 45, 240);
            DrawMenuText("PESHANGAY SAYARA [A: Halbzhera | X: Daxstn]", 0.21f, 0.125f, 0.32f, 255, 255, 255, 255);

            for (size_t i = 0; i < categories.size(); i++) {
                float yPos = 0.18f + (i * 0.035f);
                bool isSel = (selectedIndex == (int)i);
                DrawRect(0.32f, yPos + 0.012f, 0.24f, 0.033f, isSel ? 0 : 15, isSel ? 180 : 15, isSel ? 60 : 15, 220);
                DrawMenuText(categories[i], 0.21f, yPos, 0.35f, 255, 255, 255, 255);
            }

            if (IsUpJustPressed()) selectedIndex = (selectedIndex - 1 + (int)categories.size()) % (int)categories.size();
            if (IsDownJustPressed()) selectedIndex = (selectedIndex + 1) % (int)categories.size();
            if (IsAcceptJustPressed()) {
                selectedCategory = categories[selectedIndex];
                selectedIndex = 0;
                menuState = 2;
            }
            if (IsCancelJustPressed()) {
                DeletePreviewVehicle();
                menuState = 0;
            }
        }
        else if (menuState == 2) {
            std::vector<CarItem> filtered;
            for (const auto& c : shopCars) {
                if (c.category == selectedCategory) filtered.push_back(c);
            }

            if (!filtered.empty()) {
                if (selectedIndex >= (int)filtered.size()) selectedIndex = 0;
                UpdatePreviewVehicle(filtered[selectedIndex].model);
            }

            DrawRect(0.32f, 0.14f, 0.24f, 0.05f, 20, 130, 45, 240);
            DrawMenuText(selectedCategory + " | Para: $" + std::to_string(GetPlayerMoney()), 0.21f, 0.125f, 0.35f, 255, 255, 255, 255);

            for (size_t i = 0; i < filtered.size(); i++) {
                float yPos = 0.18f + (i * 0.035f);
                bool isSel = (selectedIndex == (int)i);
                bool owned = (FindOwnedCarIndex(filtered[i].model) != -1);
                std::string label = filtered[i].name + (owned ? " [KRDRAWA]" : " - $" + std::to_string(filtered[i].price));

                DrawRect(0.32f, yPos + 0.012f, 0.24f, 0.033f, isSel ? 0 : 15, isSel ? 180 : 15, isSel ? 60 : 15, 220);
                DrawMenuText(label, 0.21f, yPos, 0.32f, owned ? 100 : 255, 255, owned ? 100 : 255, 255);
            }

if (IsUpJustPressed()) selectedIndex = (selectedIndex - 1 + (int)filtered.size()) % (int)filtered.size();
if (IsDownJustPressed()) selectedIndex = (selectedIndex + 1) % (int)filtered.size();
if (IsAcceptJustPressed() && !filtered.empty()) {
CarItem chosen = filtered[selectedIndex];
if (FindOwnedCarIndex(chosen.model) != -1) {
ShowNotification("~y~Am sayarayet peshtr kriwa! Bro bo Parking spawn bka.");
} else {
if (DeductPlayerMoney(chosen.price)) {
AddNewSilverCar(chosen.model, chosen.name);
ShowNotification("~g~Piroza! Sayaray " + chosen.name + " ba rangi Silver krdra.");
} else {
ShowNotification("~r~Parat bash nakat bo krini am sayaraya!");
}
}
}
if (IsCancelJustPressed()) {
DeletePreviewVehicle();
selectedIndex = 0;
menuState = 1;
}
}
else if (menuState == 3) {
DrawRect(0.32f, 0.14f, 0.24f, 0.05f, 20, 90, 170, 240);
DrawMenuText("GARAJI ONESTATE [A: Spawn | X: Daxstn]", 0.21f, 0.125f, 0.32f, 255, 255, 255, 255);
if (ownedCars.empty()) {
DrawRect(0.32f, 0.192f, 0.24f, 0.035f, 15, 15, 15, 220);
DrawMenuText("Hich sayarayakt nakriwa!", 0.21f, 0.18f, 0.35f, 255, 100, 100, 255);
} else {
if (selectedIndex >= (int)ownedCars.size()) selectedIndex = 0;
for (size_t i = 0; i < ownedCars.size(); i++) {
float yPos = 0.18f + (i * 0.035f);
bool isSel = (selectedIndex == (int)i);
DrawRect(0.32f, yPos + 0.012f, 0.24f, 0.033f, isSel ? 0 : 15, isSel ? 130 : 15, isSel ? 230 : 15, 220);
DrawMenuText(ownedCars[i].displayName, 0.21f, yPos, 0.35f, 255, 255, 255, 255);
}
if (IsUpJustPressed()) selectedIndex = (selectedIndex - 1 + (int)ownedCars.size()) % (int)ownedCars.size();
if (IsDownJustPressed()) selectedIndex = (selectedIndex + 1) % (int)ownedCars.size();
if (IsAcceptJustPressed() && activeParkingIndex >= 0) {
ParkingSpot spot = parkingSpots[activeParkingIndex];
SpawnOwnedVehicle(selectedIndex, spot.x, spot.y, spot.z, spot.heading);
ShowNotification("~g~Sayaraka ba hamw Custom-akanawa spawn kra!");
menuState = 0;
activeParkingIndex = -1;
}
}
if (IsCancelJustPressed()) {
menuState = 0;
activeParkingIndex = -1;
}
}
WAIT(0);
}
}
void ScriptMain() {
srand(GetTickCount());
main();
}
BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved) {
switch (reason) {
case DLL_PROCESS_ATTACH:
g_hModule = hInstance;
scriptRegister(hInstance, ScriptMain);
break;
case DLL_PROCESS_DETACH:
scriptUnregister(hInstance);
break;
}
return TRUE;
}
