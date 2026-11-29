#pragma once

// Configurable hard mode settings (global, saved to userdata/hardmode.cfg).

void HardMode_Load();
void HardMode_Save();

bool HardMode_NoMowers();
int  HardMode_SpawnMultiplier(); // 1 = vanilla, 2 = x2, ...

void HardMode_SetNoMowers(bool theValue);
void HardMode_SetSpawnMultiplier(int theValue); // clamped to 1..10
