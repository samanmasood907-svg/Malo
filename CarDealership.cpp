#include "inc\natives.h"
#include "inc\types.h"
#include "inc\enums.h"
#include "inc\main.h"
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>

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
const float SHOP_X = -56.45f;
const float SHOP_Y = -1096.85f;
const float SHOP_Z = 26.42f;

const float PREVIEW_X = -47.50f;
const float PREVIEW_Y = -1097.20f;
const float PREVIEW_Z = 26.42f;

std::vector<ParkingSpot> parkingSpots = {
    {"Parking - Pillbox Hill", -30.5f, -1089.2f, 26.4f, 70.0f},
    {"Parking - Central Garage", 215.8f, -809.5f, 30.7f, 250.0f},
    {"Parking - Airport LSIA", -1034.6f, -2733.1f, 20.1f, 330.0f},
    {"Parking - Sandy Shores", 1737.5f, 3709.8f, 34.1f, 20.0f},
    {"Parking - Paleto Bay", -245.4f, 6258.2f, 31.4f, 225.0f}
};

std::vector<OwnedCarData> ownedCars;
Vehicle previewVeh = 0;
std::string currentPreviewModel = "";
float previewHeading = 0.0f;

Vehicle activeOwnedVeh = 0;
int activeOwnedIndex = -1;
DWORD lastSaveTime = 0;

void SaveAllOwnedCars() {
    std::ofstream file("KurdOneStateCars.txt", std::ios::trunc);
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
    file.close();
}
void LoadAllOwnedCars() {
    ownedCars.clear();
    std::ifstream file("KurdOneStateCars.txt");
    if (!file.is_open()) return;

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
            ownedCars.push_back(car);
        }
    }
    file.close();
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
    STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY("MP0_WALLET_BALANCE"), &mpWallet, -1);
    STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY("MP0_BANK_BALANCE"), &mpBank, -1);
    if (mpWallet > 0 || mpBank > 0) return mpWallet + mpBank;

    Hash model = ENTITY::GET_ENTITY_MODEL(PLAYER::PLAYER_PED_ID());
    if (model == GAMEPLAY::GET_HASH_KEY("player_zero"))
        STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY("SP0_TOTAL_CASH"), &spCash, -1);
    else if (model == GAMEPLAY::GET_HASH_KEY("player_one"))
        STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY("SP1_TOTAL_CASH"), &spCash, -1);
    else if (model == GAMEPLAY::GET_HASH_KEY("player_two"))
        STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY("SP2_TOTAL_CASH"), &spCash, -1);
    
    return spCash;
}
bool DeductPlayerMoney(int amount) {
    if (amount <= 0) return true;
    int mpWallet = 0, mpBank = 0;
    STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY("MP0_WALLET_BALANCE"), &mpWallet, -1);
    STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY("MP0_BANK_BALANCE"), &mpBank, -1);

    if (mpWallet >= amount) {
        STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY("MP0_WALLET_BALANCE"), mpWallet - amount, true);
        return true;
    } else if ((mpWallet + mpBank) >= amount) {
        int rem = amount - mpWallet;
        STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY("MP0_WALLET_BALANCE"), 0, true);
        STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY("MP0_BANK_BALANCE"), mpBank - rem, true);
        return true;
    }

    int spCash = GetPlayerMoney();
    if (spCash >= amount) {
        Hash model = ENTITY::GET_ENTITY_MODEL(PLAYER::PLAYER_PED_ID());
        if (model == GAMEPLAY::GET_HASH_KEY("player_zero"))
            STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY("SP0_TOTAL_CASH"), spCash - amount, true);
        else if (model == GAMEPLAY::GET_HASH_KEY("player_one"))
            STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY("SP1_TOTAL_CASH"), spCash - amount, true);
        else if (model == GAMEPLAY::GET_HASH_KEY("player_two"))
            STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY("SP2_TOTAL_CASH"), spCash - amount, true);
        return true;
    }
    return false;
}

void ShowNotification(const std::string& text) {
    UI::_SET_NOTIFICATION_TEXT_ENTRY("STRING");
    UI::_ADD_TEXT_COMPONENT_STRING((char*)text.c_str());
    UI::_DRAW_NOTIFICATION(false, false);
}

void ShowHelpText(const std::string& text) {
    UI::_SET_TEXT_COMPONENT_FORMAT("STRING");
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
    UI::_SET_TEXT_ENTRY("STRING");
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
    UI::BEGIN_TEXT_COMMAND_SET_BLIP_NAME("STRING");
    UI::_ADD_TEXT_COMPONENT_STRING("Peshangay Sayara (Shop)");
    UI::END_TEXT_COMMAND_SET_BLIP_NAME(shopBlip);

    for (const auto& spot : parkingSpots) {
        Blip pBlip = UI::ADD_BLIP_FOR_COORD(spot.x, spot.y, spot.z);
        UI::SET_BLIP_SPRITE(pBlip, 357);
        UI::SET_BLIP_COLOUR(pBlip, 3);
        UI::SET_BLIP_AS_SHORT_RANGE(pBlip, true);
        UI::BEGIN_TEXT_COMMAND_SET_BLIP_NAME("STRING");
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
            DrawRect(0.14f, 0.14f, 0.23f, 0.05f, 20, 130, 45, 240);
            DrawMenuText("PESHANGAY SAYARA [A: Halbzhera | X: Daxstn]", 0.035f, 0.125f, 0.32f, 255, 255, 255, 255);

            for (size_t i = 0; i < categories.size(); i++) {
                float yPos = 0.18f + (i * 0.035f);
                bool isSel = (selectedIndex == (int)i);
                DrawRect(0.14f, yPos + 0.012f, 0.23f, 0.033f, isSel ? 0 : 15, isSel ? 180 : 15, isSel ? 60 : 15, 220);
                DrawMenuText(categories[i], 0.035f, yPos, 0.35f, 255, 255, 255, 255);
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

            DrawRect(0.14f, 0.14f, 0.23f, 0.05f, 20, 130, 45, 240);
            DrawMenuText(selectedCategory + " | Para: $" + std::to_string(GetPlayerMoney()), 0.035f, 0.125f, 0.35f, 255, 255, 255, 255);

            for (size_t i = 0; i < filtered.size(); i++) {
                float yPos = 0.18f + (i * 0.035f);
                bool isSel = (selectedIndex == (int)i);
                bool owned = (FindOwnedCarIndex(filtered[i].model) != -1);
                std::string label = filtered[i].name + (owned ? " [KRDRAWA]" : " - $" + std::to_string(filtered[i].price));

                DrawRect(0.14f, yPos + 0.012f, 0.23f, 0.033f, isSel ? 0 : 15, isSel ? 180 : 15, isSel ? 60 : 15, 220);
                DrawMenuText(label, 0.035f, yPos, 0.32f, owned ? 100 : 255, 255, owned ? 100 : 255, 255);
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
            DrawRect(0.14f, 0.14f, 0.23f, 0.05f, 20, 90, 170, 240);
            DrawMenuText("GARAJI ONESTATE [A: Spawn | X: Daxstn]", 0.035f, 0.125f, 0.32f, 255, 255, 255, 255);

            if (ownedCars.empty()) {
                DrawRect(0.14f, 0.192f, 0.23f, 0.035f, 15, 15, 15, 220);
                DrawMenuText("Hich sayarayakt nakriwa!", 0.035f, 0.18f, 0.35f, 255, 100, 100, 255);
            } else {
                if (selectedIndex >= (int)ownedCars.size()) selectedIndex = 0;
                for (size_t i = 0; i < ownedCars.size(); i++) {
                    float yPos = 0.18f + (i * 0.035f);
                    bool isSel = (selectedIndex == (int)i);
                    DrawRect(0.14f, yPos + 0.012f, 0.23f, 0.033f, isSel ? 0 : 15, isSel ? 130 : 15, isSel ? 230 : 15, 220);
                    DrawMenuText(ownedCars[i].displayName, 0.035f, yPos, 0.35f, 255, 255, 255, 255);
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
BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved)
{
    switch (reason)
    {
    case DLL_PROCESS_ATTACH:
        scriptRegister(hInstance, ScriptMain);
        break;
    case DLL_PROCESS_DETACH:
        scriptUnregister(hInstance);
        break;
    }
    return TRUE;
}
