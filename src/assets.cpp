#include "assets.h"

bool loadGameAssets(GameAssets& assets) {
    assets.floor      = LoadTexture("assets/floor/bunker_floor.png");
    assets.wall       = LoadTexture("assets/floor/metal_wall.png");
    assets.electric   = LoadTexture("assets/objects/bunker_floor_shock_strong.png");
    assets.electric_weak   = LoadTexture("assets/objects/bunker_floor_shock_weak.png");
    assets.onStation    = LoadTexture("assets/objects/power_station_active.png");
    assets.offStation    = LoadTexture("assets/objects/power_station_inactive.png");
    assets.button     = LoadTexture("assets/objects/red_button.png");
    assets.doorClosed = LoadTexture("assets/objects/metal_gate_closed.png");
    assets.exit       = LoadTexture("assets/objects/exit_symbol.png");
    assets.gas       = LoadTexture("assets/objects/vent_grate_floor_steam.png");
    assets.gas_off       = LoadTexture("assets/objects/vent_grate_floor.png");
    assets.tower     = LoadTexture("assets/objects/turret_active.png");
    assets.patrol     = LoadTexture("assets/objects/robot_tracked_orange.png");
    assets.chaser     = LoadTexture("assets/objects/robot_red.png");
    assets.player     = LoadTexture("assets/objects/player_idle.png");
    assets.doctor     = LoadTexture("assets/objects/doctor.png");

    if (assets.floor.id == 0 || assets.wall.id == 0 || assets.player.id == 0) {
        return false;
    }

    SetTextureFilter(assets.floor, TEXTURE_FILTER_POINT);
    SetTextureFilter(assets.wall, TEXTURE_FILTER_POINT);
    SetTextureFilter(assets.electric, TEXTURE_FILTER_POINT);
    SetTextureFilter(assets.electric_weak, TEXTURE_FILTER_POINT);
    SetTextureFilter(assets.doorClosed, TEXTURE_FILTER_POINT);
    SetTextureFilter(assets.offStation, TEXTURE_FILTER_POINT);
    SetTextureFilter(assets.onStation, TEXTURE_FILTER_POINT);
    SetTextureFilter(assets.button, TEXTURE_FILTER_POINT);
    SetTextureFilter(assets.exit, TEXTURE_FILTER_POINT);
    SetTextureFilter(assets.gas, TEXTURE_FILTER_POINT);
    SetTextureFilter(assets.gas_off, TEXTURE_FILTER_POINT);
    SetTextureFilter(assets.tower, TEXTURE_FILTER_POINT);
    SetTextureFilter(assets.patrol, TEXTURE_FILTER_POINT);
    SetTextureFilter(assets.chaser, TEXTURE_FILTER_POINT);
    SetTextureFilter(assets.player, TEXTURE_FILTER_POINT);
    SetTextureFilter(assets.doctor, TEXTURE_FILTER_POINT);


    return true;
}

void unloadGameAssets(GameAssets& assets) {
    UnloadTexture(assets.floor);
    UnloadTexture(assets.wall);
    UnloadTexture(assets.electric);
    UnloadTexture(assets.electric_weak);
    UnloadTexture(assets.button);
    UnloadTexture(assets.doorClosed);
    UnloadTexture(assets.onStation);
    UnloadTexture(assets.offStation);
    UnloadTexture(assets.exit);
    UnloadTexture(assets.gas);
    UnloadTexture(assets.gas_off);
    UnloadTexture(assets.tower);
    UnloadTexture(assets.patrol);
    UnloadTexture(assets.chaser);
    UnloadTexture(assets.player);
    UnloadTexture(assets.doctor);
}
