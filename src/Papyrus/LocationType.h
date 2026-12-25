#pragma once

#include "PCH.h"

namespace BarefootRealismNG::Papyrus {

// Returns the mod's cell category for the actor:
//   0 = player home (LocTypePlayerHouse) or other owned interior
//   1 = owned interior whose name contains " Mine" / " Dungeon" / " Jail"
//   2 = exterior in a walled city (LocTypeCity) or under a dome-only sky
//   3 = unowned interior (random dungeon, inn back room, ...)
//   4 = any other exterior
//
// Interior/exterior comes from the cell itself, never from Sky::mode. The Papyrus
// side still writes the PlayerCellType global; this native only returns.
std::int32_t GetActorLocationType(RE::StaticFunctionTag*, RE::Actor* a_actor);

}  // namespace BarefootRealismNG::Papyrus
