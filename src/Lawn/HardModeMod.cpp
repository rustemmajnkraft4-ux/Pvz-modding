#include "HardModeMod.h"

#include "misc/SexyAppBase.h"

#include <algorithm>
#include <cstdio>
#include <fstream>
#include <string>

namespace {

bool gLoaded = false;
bool gNoMowers = false;
int gSpawnMult = 1;

std::string ConfigPath()
{
	return Sexy::GetAppDataPath("userdata/hardmode.cfg");
}

void EnsureLoaded()
{
	if (gLoaded)
		return;
	gLoaded = true;

	Sexy::MkDir(Sexy::GetAppDataPath("userdata"));

	std::ifstream in(ConfigPath());
	if (!in)
		return;

	std::string key;
	while (in >> key)
	{
		if (key == "no_mowers")
		{
			int v = 0;
			in >> v;
			gNoMowers = (v != 0);
		}
		else if (key == "spawn_mult")
		{
			int v = 1;
			in >> v;
			gSpawnMult = std::clamp(v, 1, 10);
		}
	}
}

} // namespace

void HardMode_Load()
{
	gLoaded = false;
	EnsureLoaded();
}

void HardMode_Save()
{
	EnsureLoaded();
	Sexy::MkDir(Sexy::GetAppDataPath("userdata"));
	std::ofstream out(ConfigPath(), std::ios::trunc);
	if (!out)
		return;
	out << "no_mowers " << (gNoMowers ? 1 : 0) << "\n";
	out << "spawn_mult " << gSpawnMult << "\n";
}

bool HardMode_NoMowers()
{
	EnsureLoaded();
	return gNoMowers;
}

int HardMode_SpawnMultiplier()
{
	EnsureLoaded();
	return gSpawnMult;
}

void HardMode_SetNoMowers(bool theValue)
{
	EnsureLoaded();
	gNoMowers = theValue;
}

void HardMode_SetSpawnMultiplier(int theValue)
{
	EnsureLoaded();
	gSpawnMult = std::clamp(theValue, 1, 10);
}
