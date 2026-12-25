#include "PCH.h"

#include "Papyrus/LocationType.h"

namespace BarefootRealismNG::Papyrus {

namespace {

constexpr std::int32_t kOwnedClean    = 0;
constexpr std::int32_t kOwnedDungeon  = 1;
constexpr std::int32_t kCitySkydome   = 2;
constexpr std::int32_t kUnownedDungeon = 3;
constexpr std::int32_t kWilderness    = 4;

// Sky::mode only says how much sky is drawn, not where the actor is: interiors
// flagged "Show Sky" (e.g. Breezehome) report the same modes as exteriors. It is
// therefore only consulted for exterior cells.
//   0 = none, 1 = interior, 2 = skydome only, 3 = full sky
constexpr std::uint32_t kSkyModeDomeOnly = 2;

// Returns true if `haystack` contains the literal `needle` as a substring.
// std::string_view::find is constant-folded for these tiny needles.
bool ContainsToken(std::string_view haystack, std::string_view needle) {
    return haystack.find(needle) != std::string_view::npos;
}

}  // namespace

std::int32_t GetActorLocationType(RE::StaticFunctionTag*, RE::Actor* a_actor) {
    if (!a_actor) {
        return kOwnedClean;
    }

    auto* cell = a_actor->GetParentCell();
    if (!cell) {
        return kUnownedDungeon;
    }

    const auto* location = a_actor->GetCurrentLocation();

    if (!cell->IsInteriorCell()) {
        if (location && location->HasKeywordString("LocTypeCity")) {
            return kCitySkydome;
        }
        const auto* sky = RE::Sky::GetSingleton();
        if (sky && static_cast<std::uint32_t>(sky->mode.get()) == kSkyModeDomeOnly) {
            return kCitySkydome;
        }
        return kWilderness;
    }

    if (location && location->HasKeywordString("LocTypePlayerHouse")) {
        return kOwnedClean;
    }

    const bool ownedByActor   = cell->GetActorOwner() != nullptr;
    const bool ownedByFaction = cell->GetFactionOwner() != nullptr;

    if (!ownedByActor && !ownedByFaction) {
        return kUnownedDungeon;
    }

    const std::string_view name{ cell->GetFullName() ? cell->GetFullName() : "" };
    if (ContainsToken(name, " Mine") ||
        ContainsToken(name, " Dungeon") ||
        ContainsToken(name, " Jail")) {
        return kOwnedDungeon;
    }
    return kOwnedClean;
}

}  // namespace BarefootRealismNG::Papyrus
