#include "gta6/GameDirect.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>

namespace vicex::gta6::direct {
namespace {

// The first bytes of each function in build 1.0.2.1, read from the game's
// exe. They're exact (displacements included): another build fails the check,
// and the options that need the function stay hidden.
constexpr FnSpec kSpecs[kFnCount] = {
    {Fn::ScriptHandle, 0x2A6520, "41 56 56 57 53 48 83 EC 38 C5 F8 57 C0 48 89 D6"},
    {Fn::EntityFromHandle, 0x4DD0BD0, "89 C8 25 FF FF 01 00 3D FF FF 01 00 74 4F BA 11"},
    {Fn::PedInventory, 0x50AB0D0, "48 83 EC 28 E8 17 00 00 00 48 85 C0 74 09 48 8B"},
    {Fn::AddWeapon, 0x2EE4C60, "41 57 41 56 41 55 41 54 56 57 55 53 48 81 EC D8"},
    {Fn::AddWeaponAmmo, 0x2EE4FF0, "41 56 56 57 53 48 83 EC 38 48 89 CB 44 89 C1 4C"},
    {Fn::RemoveAllWeapons, 0x4AA54E0, "56 48 83 EC 30 48 85 C9 74 3D 8B 89 9C 00 00 00"},
    {Fn::RemoveCategory, 0x2ED7180, "41 57 41 56 56 57 55 53 48 83 EC 58 48 89 D6 44"},
    {Fn::SetPedInfiniteAmmo, 0x1DB4130, "8A 81 BD 02 00 00 F6 D2 C0 E2 04 80 CA 0F 0F B6"},
    {Fn::SetPedInfiniteClip, 0x2EE5150, "8A 81 BE 02 00 00 24 FE 08 D0 88 81 BE 02 00 00"},
    {Fn::SetWeaponInfinite, 0x1018080, "56 53 48 83 EC 28 48 8B 81 48 03 00 00 48 85 C0"},
    {Fn::WeaponManager, 0x51CADA0,
     "89 C8 25 00 00 3E 00 3D 00 00 06 00 75 23 81 E1 FF FF 01 00 0F AF 0D 11 41 9F 05 48 8B 05 16 41"},
    {Fn::CurrentWeapon, 0x50975B0, "56 57 48 83 EC 28 48 89 CE E8 C2 00 00 00 48 85"},
    {Fn::WeaponFromSlot, 0x6C11E0, "48 83 EC 28 48 8B 11 48 85 D2 74 1D 48 83 E9 80"},
    {Fn::SetAmmoInClip, 0xDFA360, "41 57 41 56 56 57 55 53 48 83 EC 28 F6 81 CB 11"},
    {Fn::PedAmmo, 0x4EDB7B0,
     "89 C8 25 00 00 3E 00 3D 00 00 06 00 75 3A 81 E1 FF FF 01 00 0F AF 0D 01 37 CE 05 48 8B 05 06 37"},
    {Fn::PedDamage, 0x282F270, "56 48 83 EC 50 48 89 CE 8B 89 9C 00 00 00 E8 1D"},
    {Fn::AddExplosion, 0x2518FE0, "41 57 41 56 41 55 41 54 56 57 55 53 48 81 EC 48"},
    {Fn::ExplosionPart, 0x1C58180, "48 B8 00 00 00 00 0E 5C F2 27 31 D2 48 89 01 48"},
    {Fn::SetWantedLevel, 0x2367480, "41 57 41 56 41 55 41 54 56 57 55 53 48 81 EC D8"},
    {Fn::ClearBounty, 0x2AF50A0, "41 57 41 56 41 55 41 54 56 57 55 53 48 83 EC 28"},
    {Fn::PedConfigFlags, 0x4EF6280,
     "89 C8 25 00 00 3E 00 3D 00 00 06 00 75 3A 81 E1 FF FF 01 00 0F AF 0D 31 8C CC 05 48 8B 05 36 8C"},
    {Fn::PedNetPlayer, 0xE4F330, "56 53 48 83 EC 28 44 89 C3 89 D6 E8 40 98 11 04"},
    {Fn::WantedComponent, 0xD01E10,
     "89 C8 25 00 00 3E 00 3D 00 00 06 00 75 23 81 E1 FF FF 01 00 0F AF 0D A1 D0 EB 09 48 8B 05 A6 D0"},
    {Fn::StatIsValid, 0x12D0610, "56 48 83 EC 20 48 89 CE 48 8B 0D 79 29 65 09 48"},
    {Fn::StatGetInt, 0xCA3610, "56 48 83 EC 20 48 89 CE 48 8B 0D 79 F9 C7 09 48"},
    {Fn::StatGetFloat, 0xAFF980, "56 48 83 EC 20 48 89 CE 48 8B 0D 09 36 E2 09 48"},
    {Fn::StatSetInt, 0x332F990, "56 57 53 48 83 EC 20 48 89 CB 48 8B 0D F7 35 5F"},
    {Fn::StatSetFloat, 0x332F9D0, "56 57 48 83 EC 38 C5 F8 29 74 24 20 48 89 CF 48"},
    {Fn::VehicleFuel, 0x50572A0,
     "89 C8 25 00 00 3E 00 3D 00 00 04 00 75 3A 81 E1 FF FF 01 00 0F AF 0D 29 6D B6 05 48 8B 05 2E 6D"},
    {Fn::FillFuelTanks, 0x3D31940, "56 57 48 83 EC 38 C5 F8 29 74 24 20 85 C9 74 27"},
    {Fn::FuelRate, 0x4AA5B50, "48 83 EC 48 C5 F8 29 74 24 30 48 8B 01 48 8B 49"},
    {Fn::VehicleNeonColor, 0x4AA19C0, "56 57 53 48 83 EC 30 48 8B 01 48 8B 49 08 48 89"},
    {Fn::VehicleEngine, 0x4DB7A10,
     "89 C8 25 00 00 3E 00 3D 00 00 04 00 75 33 81 E1 FF FF 01 00 0F AF 0D B9 65 E0 05 48 8B 05 BE 65"},
    {Fn::VehicleNeonFlags, 0xFB00B0, "56 57 53 48 83 EC 20 C5 FA 10 81 84 02 00 00 C5"},
    {Fn::ReduceGrip, 0x4AA4A00, "53 48 83 EC 30 48 8B 01 48 8B 49 08 48 89 44 24"},
    {Fn::NightVision, 0x3C248E0, "48 83 EC 28 84 C9 74 21 C5 FA 10 1D E8 25 3A 02"},
    {Fn::Thermal, 0x3C236B0, "53 48 83 EC 30 89 CB 84 C9 74 21 C5 FA 10 1D 15"},
    {Fn::Unfreeze, 0x2FF4850, "48 83 EC 28 0F B6 41 30 83 F8 02 74 23 83 F8 04"},
    {Fn::SetVelocity, 0x28B690, "56 57 53 48 83 EC 50 44 89 CB 4C 89 C6 89 D7 48"},
    {Fn::PedCleanDamage, 0x586CE30, "48 83 EC 28 E8 C7 56 6A FF 48 85 C0 74 10 48 8B"},
    {Fn::GiveLoadout, 0x19B0140, "41 57 41 56 41 54 56 57 55 53 48 81 EC B0 00 00"},
    {Fn::RelSetTier, 0x2853590, "48 8B 05 11 82 0F 08 48 85 C0 74 2B 80 B8 90 01"},
    {Fn::RelSetScore, 0x2851BD0, "41 56 56 57 53 48 81 EC D8 00 00 00 89 C8 48 8B"},
    {Fn::RelFreeze, 0x2852000, "56 57 48 81 EC D8 00 00 00 48 8B 0D 98 97 0F 08"},
    {Fn::RelFrosty, 0x2851F70, "56 57 48 81 EC D8 00 00 00 48 8B 0D 28 98 0F 08"},
    {Fn::RelMaxCap, 0x5F18400, "48 8B 05 A1 33 A3 04 48 85 C0 74 06 89 88 88 01"},
    {Fn::RelMinFloor, 0x5F18420, "48 8B 05 81 33 A3 04 48 85 C0 74 06 89 88 8C 01"},
    {Fn::RelThreshold, 0x2851CE0, "56 57 53 48 83 EC 30 48 8B 05 BA 9A 0F 08 48 85"},
    {Fn::RelGetTier, 0x5F184E0, "48 8B 05 C1 32 A3 04 48 85 C0 74 07 8B 80 94 01"},
    {Fn::RelGetScore, 0x5F18490, "48 8B 05 11 33 A3 04 48 85 C0 74 09 C5 FA 2A 80"},
    {Fn::UiEvent, 0x1B96760, "41 57 41 56 41 55 41 54 56 57 55 53 48 81 EC 78"},
    {Fn::ActiveMission, 0x289E1E0, "56 57 48 83 EC 38 48 8D 7C 24 2C BA 0C 5A 2D 70"},
    {Fn::VehicleDirt, 0x4EC8C40, "89 C8 25 00 00 3E 00 3D 00 00 04 00 75 3A 81 E1"},
    {Fn::SetDirt, 0x967B90, "41 56 56 57 53 48 83 EC 38 C5 F8 29 74 24 20 8A"},
    {Fn::PedIntoVehicle, 0x4C03280, "41 57 41 56 56 57 55 53 48 83 EC 38 44 89 CD 45"},
    {Fn::VehicleLock, 0x4A9D230, "53 48 83 EC 30 48 8B 01 48 8B 49 08 48 89 44 24"},
    {Fn::VehicleSeats, 0x4EB3780, "B8 11 05 00 00 48 8D 15 24 BC D0 05 C4 E2 78 F7"},
    {Fn::EngineOn, 0x4AA20A0, "53 48 83 EC 30 48 8B 01 48 8B 49 08 48 89 44 24"},
    {Fn::ClearTasks, 0x44F7690, "56 57 48 81 EC B8 00 00 00 48 85 C9 74 2B 8B 89"},
    {Fn::SeaState, 0x4AA5B40, "8D 41 01 83 F8 0D 77 05 E9 A3 01 B8 FD C3 CC CC"},
    {Fn::PedStance, 0x4BE0420, "56 57 55 53 48 83 EC 28 48 85 C9 89 D6 0F 94 C0"},
    {Fn::Cower, 0x44EA840, "41 56 56 57 55 53 48 83 EC 70 83 FA FF 48 89 CE"},
    {Fn::ClearAllTasks, 0x5C79E80, "41 57 41 56 41 55 41 54 56 57 55 53 48 81 EC A8"},
    {Fn::SetExpression, 0x27AB8D0, "56 57 48 83 EC 38 C5 F8 29 74 24 20 48 85 C9 74 35 48 89 CF 8B 89 9C 00 00 00 C5 F8 28 F2 48 89"},
    {Fn::ApplyExpressions, 0x27AB9E0, "41 57 41 56 41 55 41 54 56 57 55 53 48 81 EC A8 00 00 00 48 85 C9 0F 84 40 09 00 00 48 8B 41 28"},
    {Fn::OutfitLookup, 0x75E940, "56 48 83 EC 20 48 B8 00 00 00 00 00 00 03 FF 44 89 01 48 89 CE 48 89 41 04 89 D0 F7 D0 A9 FF FF"},
    {Fn::OutfitRandom, 0x75F0E0, "56 57 48 83 EC 28 48 89 CE 89 D1 4C 89 C7 E8 DD 38 73 04 48 85 C0 74 24 8A 88 99 00 00 00 80 E1"},
    {Fn::OutfitApply, 0x2797AE0, "56 57 48 81 EC 98 00 00 00 4D 89 CA 45 89 C3 4C 8B 8C 24 D8 00 00 00 44 8A 84 24 D0 00 00 00 48"},
    {Fn::SetLivery, 0x4AA3BB0, "53 48 83 EC 30 48 8B 01 48 8B 49 08 48 89 44 24 20 48 89 4C 24 28 48 85 C0 74 2D 48 8D 4C 24 20"},
    {Fn::GetLivery, 0x4AB43E0, "48 83 EC 38 48 8B 01 48 8B 49 08 48 89 44 24 28 48 89 4C 24 30 48 85 C0 74 2B 48 8D 4C 24 28 E8"},
    {Fn::Variation, 0x1155000, "56 57 48 83 EC 48 8B B9 9C 00 00 00 48 89 CE 89 F9 E8 CA 74 FC 03 84 C0 74 5C 89 F9 E8 4F F6 CC"},
    {Fn::ApplyVariation, 0x114D590, "56 53 48 83 EC 28 89 D3 48 89 CE E8 10 11 14 FF 84 DB 74 13 48 8B 96 00 07 00 00 48 8D 8E 30 01"},
    {Fn::ExtraComp, 0x1755D40, "48 83 EC 28 E8 F7 05 66 03 48 05 F8 05 00 00 48 83 C4 28 C3 CC CC CC CC CC CC CC CC CC CC CC CC"},
    {Fn::ExtraOn, 0x1755CC0, "56 57 53 48 83 EC 30 48 8B 01 48 8B 49 08 48 89 44 24 20 48 89 4C 24 28 48 85 C0 74 52 48 8D 4C"},
    {Fn::ExtraOff, 0x4ABBB20, "56 57 53 48 83 EC 30 48 8B 01 48 8B 49 08 48 89 44 24 20 48 89 4C 24 28 48 85 C0 74 68 48 8D 4C"},
    {Fn::RelGroup, 0x4BE0310, "56 48 83 EC 30 48 8B 01 48 8B 49 08 48 89 44 24 20 48 89 4C 24 28 48 85 C0 74 30 48 8D 4C 24 20"},
    {Fn::RelGroupDefault, 0x4BDFEB0, "56 48 83 EC 30 C5 F9 6F 01 C4 E2 79 17 C0 74 61 C4 E3 79 16 C0 01 89 D6 C4 E3 79 16 C2 03 C5 F9"},
    {Fn::AddToGroup, 0x4BE5A90, "41 56 56 57 55 53 48 83 EC 20 48 85 C9 0F 84 8F 00 00 00 48 89 D7 48 85 D2 0F 84 83 00 00 00 48"},
    {Fn::FollowOffset, 0x44E7D90, "41 57 41 56 41 55 41 54 56 57 55 53 48 81 EC 98 06 00 00 C5 F8 29 BC 24 80 06 00 00 C5 F8 29 B4"},
    {Fn::CombatPed, 0x44EA980, "41 56 56 57 55 53 48 81 EC B0 00 00 00 C5 F8 29 B4 24 A0 00 00 00 C5 FA 6F 01 44 89 CF 44 89 C3"},
    {Fn::EquipWeapon, 0x4AA2E50, "41 57 41 56 56 57 55 53 48 83 EC 28 48 85 C9 0F 84 99 00 00 00 48 89 CF 8B 89 9C 00 00 00 44 89"},
    {Fn::ProofComp, 0x157B710, "56 44 8B 81 9C 00 00 00 B8 11 05 00 00 48 89 CA 48 8D 0D 89 3C 64 09 C4 C2 78 F7 C0 4C 69 C8 38"},
    {Fn::ProofFlag, 0x3DD960, "44 8B 51 10 41 0F B6 C0 41 B9 01 00 00 00 F7 D8 C4 42 69 F7 C9 41 21 C1 41 0F B3 D2 45 09 CA 44"},
    {Fn::DestroyEntity, 0x9EA7E0, "56 48 83 EC 20 48 89 CE 8B 89 9C 00 00 00 E8 4D BB 3C 04 48 85 C0 74 12 F0 0F BA A8 A4 06 00 00"},
    {Fn::MetaPedComp, 0x50A16E0, "89 C8 25 00 00 3E 00 3D 00 00 06 00 75 34 81 E1 FF FF 01 00 0F AF 0D D1 D7 B1 05 48 8B 05 D6 D7"},
    {Fn::InvCreateBatch, 0x2EC2410, "48 83 EC 28 89 D0 48 8D 54 24 27 44 88 02 41 89 C0 E8 3A 00 00 00 90 48 83 C4 28 C3 CC CC CC CC"},
    {Fn::LoadoutAddToTx, 0x1011FB0, "41 57 41 56 41 55 41 54 56 57 55 53 48 81 EC C8 01 00 00 B8 00 00 38 00 23 82 E8 00 00 00 49 89"},
    {Fn::InvSubmitBatch, 0xDAABA0, "56 57 53 48 83 EC 20 48 89 D6 49 8B 10 48 8D 1D CC 21 D9 09 48 85 D2 74 1F 83 BA 6C 01 00 00 00"},
    // Only the bytes before their read of gs:[0x58], which a host may rewrite.
    {Fn::TaskPin, 0x381A110, "41 57 41 56 41 54 56 57 53 48 83 EC 38 48 89 D7"},
    {Fn::TaskUnpin, 0x205D410, "41 57 41 56 41 54 56 57 53 48 83 EC 28 83 39 00"},
    {Fn::EntityFromId, 0x4D9FA40, "48 83 EC 28 E8 17 00 00 00 48 85 C0 74 09 48 8B 40 30 48 83 C4 28 C3 31 C0 EB F7 CC CC CC CC CC"},
    {Fn::SetBodyControl, 0x4F95310, "41 57 41 56 41 55 41 54 56 57 55 53 48 83 EC 58 C5 F8 29 7C 24 40 C5 F8 29 74 24 30 80 B9 E8 00"},
    {Fn::InventoryReady, 0x129270, "48 89 D0 48 85 D2 74 0A 89 CA 48 89 C1 E9 0E 00"},
    {Fn::SlotDef, 0x3338D40, "56 48 8B 05 58 E8 87 07 48 85 C0 74 5D 0F B7 90 B8 00 00 00 48 85 D2 74 51 4C 8B 80 B0 00 00 00"},
    {Fn::MoneySplit, 0x8F8C70, "41 57 41 56 41 54 56 57 55 53 48 81 EC 10 01 00 00 48 8B BC 24 78 01 00 00 4C 8B B4 24 70 01 00"},
    {Fn::TxRequestInit, 0x2EBA520, "41 57 41 56 56 57 55 53 48 81 EC 48 01 00 00 44 8B 94 24 B0 01 00 00 48 89 CE 48 8B 8C 24 B8 01"},
    {Fn::TxAddRequest, 0x15A4F20, "41 56 56 57 53 48 81 EC 18 02 00 00 48 8D 5C 24 30 48 89 CE 48 8D 7C 24 2F 48 89 D9 44 88 07 E8"},
    {Fn::TxRequestFree, 0xBFE920, "41 57 41 56 56 57 53 48 83 EC 20 48 8D 05 AE B8 B1 05 48 89 CE 48 89 01 31 C0 89 41 08 89 41 10"},
    {Fn::GameFree, 0x4D9C130, "E9 1B 00 00 00 CC CC CC CC CC CC CC CC CC CC CC"},
    {Fn::BankBalance, 0xB7C910, "48 83 EC 28 48 8B 05 1D A5 FD 09 48 85 C0 74 17 8B 88 9C 00 00 00 E8 A5 E7 52 04 48 89 C1 48 83"},
    {Fn::CashBalance, 0xB7C9E0, "48 83 EC 28 48 8B 05 4D A4 FD 09 48 85 C0 74 17 8B 88 9C 00 00 00 E8 D5 E6 52 04 48 89 C1 48 83"},
    {Fn::ItemKey, 0x1A67930, "56 57 55 53 48 83 EC 28 44 89 C0 44 89 C5 89 11 44 89 49 04 66 C7 41 09 00 03 48 89 CE C6 41 0B"},
    {Fn::AssetResident, 0x19E4DD0, "56 57 48 83 EC 28 48 89 CE 48 8D 7C 24 20 48 89 F9 48 89 F2 E8 87 23 16 FF 8A 56 0A 48 89 F9 E8"},
    {Fn::AssetRequest, 0x7A0E80, "56 57 48 83 EC 78 4C 89 C8 4C 8B 8C 24 B8 00 00 00 48 89 CF 48 8B 8C 24 B0 00 00 00 48 89 D6 48"},
    {Fn::RemoveMetaItem, 0x19E50C0, "56 57 55 53 48 83 EC 28 44 89 C3 89 D6 89 CD E8 DC 32 60 FF 48 85 C0 74 23 89 E9 48 89 C7 E8 6D"},
    {Fn::GameText, 0x10FBF80, "48 83 EC 28 41 89 D0 89 CA 48 8D 4C 24 20 48 B8 00 00 00 00 FF FF FF FF 48 89 01 E8 50 9D A8 FF"},
    {Fn::ModSlots, 0x3816DB0, "41 57 41 56 41 55 41 54 56 57 55 53 48 83 EC 38 48 89 D6 E8 88 13 65 01 48 85 C0 0F 84 AC 03 00"},
    {Fn::ModSlotItems, 0x3817190, "41 57 41 56 41 55 41 54 56 57 55 53 48 83 EC 48 4C 89 C6 89 D7 E8 A6 0F 65 01 48 85 C0 0F 84 3F"},
    {Fn::InvFind, 0xB44D50, "56 57 53 48 83 EC 20 48 8D B1 00 78 00 00 48 89 CB 89 D7 48 89 F1 E8 D5 FD 4B FF 8B 83 C8 77 00"},
    {Fn::AddRequestInit, 0x5A76220, "41 57 41 56 41 54 56 57 53 48 81 EC 58 01 00 00 45 31 F6 48 8D 05 A6 3F CA 00 48 89 CE 31 D2 4C"},
    {Fn::AddRequestFill, 0x3EA46A0, "56 57 53 48 83 EC 50 8B 01 48 8D 5C 24 40 48 89 D6 48 89 CF 89 42 10 C6 42 14 01 48 8B 41 04 48"},
    {Fn::AddReasonOk, 0x3EA4B70, "48 83 EC 28 89 CA B1 01 E8 A3 13 01 FF 34 01 48 83 C4 28 C3 CC CC CC CC CC CC CC CC CC CC CC CC"},
    {Fn::AddRequestSubmit, 0x1B111B0, "41 56 56 57 53 48 81 EC 18 02 00 00 4C 8D 74 24 30 48 89 D6 48 89 CF 48 8D 5C 24 2F 4C 89 C2 4C"},
    {Fn::VehicleMind, 0x4FE39F0, "89 C8 25 00 00 3E 00 3D 00 00 04 00 75 3A 81 E1 FF FF 01 00 0F AF 0D D9 A5 BD 05 48 8B 05 DE A5"},
    {Fn::PedCombatBase, 0x4E25990, "B8 11 05 00 00 48 8D 15 14 9A D9 05 C4 E2 78 F7 C1 4C 69 C0 38 02 00 00 41 8B 44 10 14 85 C0 74"},
    // Only the bytes before its read of gs:[0x58], which a host may rewrite.
    {Fn::LockEnter, 0x4B40, "41 57 41 56 56 57 55 53 48 83 EC 28 8B 69 1C 48"},
    {Fn::LockLeave, 0x4D9DAB0, "48 8B 01 FF 49 10 75 2A 49 B8 00 00 00 00 FF FF FF FF 44 8D 48 FF 48 89 C2 4D 09 C1 F0 4C 0F B1"},
};

const char* const kFnNames[kFnCount] = {
    "ScriptHandle", "EntityFromHandle", "PedInventory", "AddWeapon", "AddWeaponAmmo", "RemoveAllWeapons",
    "RemoveCategory", "SetPedInfiniteAmmo", "SetPedInfiniteClip", "SetWeaponInfinite", "WeaponManager",
    "CurrentWeapon", "WeaponFromSlot", "SetAmmoInClip", "PedAmmo", "PedDamage", "AddExplosion", "ExplosionPart",
    "SetWantedLevel", "ClearBounty", "PedConfigFlags", "PedNetPlayer", "WantedComponent", "StatIsValid",
    "StatGetInt", "StatGetFloat", "StatSetInt", "StatSetFloat", "VehicleFuel", "FillFuelTanks", "FuelRate",
    "VehicleNeonColor", "VehicleEngine", "VehicleNeonFlags", "ReduceGrip", "NightVision", "Thermal", "Unfreeze",
    "SetVelocity", "PedCleanDamage", "GiveLoadout",
    "RelSetTier", "RelSetScore", "RelFreeze", "RelFrosty", "RelMaxCap", "RelMinFloor", "RelThreshold", "RelGetTier", "RelGetScore", "UiEvent", "ActiveMission", "VehicleDirt", "SetDirt", "PedIntoVehicle", "VehicleLock", "VehicleSeats", "EngineOn", "ClearTasks", "SeaState", "PedStance", "Cower", "ClearAllTasks",
    "SetExpression", "ApplyExpressions", "OutfitLookup", "OutfitRandom", "OutfitApply", "SetLivery", "GetLivery",
    "Variation", "ApplyVariation", "ExtraComp", "ExtraOn", "ExtraOff", "RelGroup", "RelGroupDefault", "AddToGroup",
    "FollowOffset", "CombatPed", "EquipWeapon", "ProofComp", "ProofFlag", "DestroyEntity", "MetaPedComp", "InvCreateBatch", "LoadoutAddToTx", "InvSubmitBatch",
    "TaskPin", "TaskUnpin", "EntityFromId", "SetBodyControl",
    "InventoryReady", "SlotDef", "MoneySplit", "TxRequestInit", "TxAddRequest", "TxRequestFree", "GameFree", "BankBalance", "CashBalance", "ItemKey", "AssetResident", "AssetRequest", "RemoveMetaItem", "GameText",
    "ModSlots", "ModSlotItems", "InvFind", "AddRequestInit", "AddRequestFill", "AddReasonOk", "AddRequestSubmit",
    "VehicleMind", "PedCombatBase", "LockEnter", "LockLeave",
};

bool Matches(std::uintptr_t at, const char* pattern) {
    std::uint8_t got[64] = {};
    std::size_t n = 0;
    int want[64] = {};
    for (const char* p = pattern; *p != '\0' && n < 64;) {
        if (*p == ' ') {
            ++p;
            continue;
        }
        if (p[0] == '?' && p[1] == '?') {
            want[n++] = -1;
        } else {
            const char hex[3] = {p[0], p[1], '\0'};
            want[n++] = static_cast<int>(std::strtoul(hex, nullptr, 16));
        }
        p += 2;
    }
    if (n == 0 || ReadMemory(at, got, n) != n) return false;
    for (std::size_t i = 0; i < n; ++i) {
        if (want[i] >= 0 && got[i] != want[i]) return false;
    }
    return true;
}

template <typename T>
bool Read(std::uintptr_t at, T& out) {
    return at >= 0x10000 && ReadMemory(at, &out, sizeof(T)) == sizeof(T);
}

float Dot(const float a[3], const float b[3]) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }

bool Finite(const float* v, int n, float limit) {
    for (int i = 0; i < n; ++i) {
        if (!std::isfinite(v[i]) || std::fabs(v[i]) > limit) return false;
    }
    return true;
}

}  // namespace

const FnSpec* Specs() { return kSpecs; }

int Functions::Check(const GameImage& image) {
    int good = 0;
    for (int i = 0; i < kFnCount; ++i) {
        address_[i] = 0;
        const FnSpec& spec = kSpecs[i];
        if (spec.rva + 32 > image.size) continue;
        if (Matches(image.base + spec.rva, spec.code)) {
            address_[i] = image.base + spec.rva;
            ++good;
        }
    }
    return good;
}

std::string Functions::Missing() const {
    std::string out;
    for (int i = 0; i < kFnCount; ++i) {
        if (address_[i] != 0) continue;
        if (!out.empty()) out += ", ";
        out += kFnNames[i];
    }
    return out;
}

void UnpackPosition(const std::uint32_t raw[4], float out[3]) {
    float f[3];
    std::memcpy(f, raw, sizeof(f));
    const auto cellX = static_cast<std::int16_t>(raw[3] & 0xFFFF);
    const auto cellY = static_cast<std::int16_t>(raw[3] >> 16);
    out[0] = f[0] + static_cast<float>(cellX) * 32.0f;
    out[1] = f[1] + static_cast<float>(cellY) * 32.0f;
    out[2] = f[2];
}

bool CameraSane(const Camera& camera) {
    if (!Finite(camera.right, 3, 2.0f) || !Finite(camera.forward, 3, 2.0f) || !Finite(camera.up, 3, 2.0f) ||
        !Finite(camera.at, 3, 100000.0f)) {
        return false;
    }
    const auto unit = [](const float v[3]) { return std::fabs(Dot(v, v) - 1.0f) < 0.05f; };
    return unit(camera.right) && unit(camera.forward) && unit(camera.up) && std::fabs(Dot(camera.right, camera.forward)) < 0.05f &&
           camera.fovDegrees > 5.0f && camera.fovDegrees < 170.0f;
}

bool ProjectPoint(const Camera& camera, float aspect, const float world[3], float out[2]) {
    if (!(aspect > 0.1f) || !Finite(world, 3, 100000.0f)) return false;
    const float d[3] = {world[0] - camera.at[0], world[1] - camera.at[1], world[2] - camera.at[2]};
    const float depth = Dot(d, camera.forward);
    if (depth < 0.1f) return false;
    const float tanHalf = std::tan(camera.fovDegrees * 0.5f * 3.14159265f / 180.0f);
    if (!(tanHalf > 0.0f)) return false;
    const float x = Dot(d, camera.right) / (depth * tanHalf * aspect);
    const float y = Dot(d, camera.up) / (depth * tanHalf);
    out[0] = 0.5f + x * 0.5f;
    out[1] = 0.5f - y * 0.5f;
    return out[0] > -0.5f && out[0] < 1.5f && out[1] > -0.5f && out[1] < 1.5f;
}

VehicleKind KindOfVehicleType(int type) {
    switch (type) {
        case 0: return VehicleKind::Car;
        case 2:
        case 7:
        case 8: return VehicleKind::Motorcycle;
        case 9:
        case 10:
        case 11: return VehicleKind::Boat;
        case 1:
        case 5:
        case 6: return VehicleKind::Aircraft;
        default: return VehicleKind::Other;
    }
}

const char* VehicleKindName(VehicleKind kind) {
    switch (kind) {
        case VehicleKind::Car: return "Cars";
        case VehicleKind::Motorcycle: return "Motorcycles and bikes";
        case VehicleKind::Boat: return "Boats";
        case VehicleKind::Aircraft: return "Aircraft";
        default: return "Other vehicles";
    }
}

bool EntityPosition(std::uintptr_t entity, float out[3]) {
    std::uint32_t raw[4];
    if (!Read(entity + kEntityPosition, raw)) return false;
    UnpackPosition(raw, out);
    return Finite(out, 3, 80000.0f);
}

namespace {
struct Pool {
    std::uintptr_t storage = 0, flags = 0;
    std::uint32_t size = 0, count = 0, mask = 0;
};

bool ReadPool(std::uintptr_t base, std::uint32_t poolRva, Pool& pool) {
    std::uintptr_t at = 0;
    if (!Read(base + poolRva, at) || at < 0x10000) return false;
    std::uint8_t head[0x34] = {};
    if (ReadMemory(at, head, sizeof(head)) != sizeof(head)) return false;
    std::memcpy(&pool.storage, head + 0x00, 8);
    std::memcpy(&pool.size, head + 0x08, 4);
    std::memcpy(&pool.count, head + 0x0C, 4);
    std::memcpy(&pool.flags, head + 0x28, 8);
    std::memcpy(&pool.mask, head + 0x30, 4);
    return pool.storage >= 0x10000 && pool.flags >= 0x10000 && pool.size >= 64 && pool.size <= 32768 && pool.count != 0 &&
           pool.count <= 32768;
}
}  // namespace

std::vector<PoolEntity> NearbyInPool(std::uintptr_t base, std::uint32_t poolRva, const float center[3], float radius,
                                     const std::vector<std::uintptr_t>& skip, std::size_t most) {
    std::vector<PoolEntity> found;
    Pool pool;
    if (most == 0 || !ReadPool(base, poolRva, pool)) return found;
    std::vector<std::uint32_t> flags(pool.count);
    if (ReadMemory(pool.flags, flags.data(), flags.size() * 4) != flags.size() * 4) return found;
    const float most2 = radius * radius;
    for (std::uint32_t i = 0; i < pool.count; ++i) {
        if (!SlotUsed(flags[i], pool.mask)) continue;
        const std::uintptr_t entity = pool.storage + static_cast<std::uintptr_t>(i) * pool.size;
        if (std::find(skip.begin(), skip.end(), entity) != skip.end()) continue;
        std::uintptr_t vtable = 0;
        if (!Read(entity, vtable) || vtable < 0x10000) continue;
        PoolEntity e;
        e.entity = entity;
        if (!EntityPosition(entity, e.at)) continue;
        const float dx = e.at[0] - center[0], dy = e.at[1] - center[1], dz = e.at[2] - center[2];
        const float d2 = dx * dx + dy * dy + dz * dz;
        if (d2 > most2) continue;
        e.distance = std::sqrt(d2);
        found.push_back(e);
    }
    std::sort(found.begin(), found.end(), [](const PoolEntity& a, const PoolEntity& b) { return a.distance < b.distance; });
    if (found.size() > most) found.resize(most);
    return found;
}

bool InPool(std::uintptr_t base, std::uint32_t poolRva, std::uintptr_t entity) {
    Pool pool;
    if (entity < 0x10000 || !ReadPool(base, poolRva, pool) || entity < pool.storage) return false;
    const std::uintptr_t offset = entity - pool.storage;
    if (offset % pool.size != 0 || offset / pool.size >= pool.count) return false;
    std::uint32_t flag = 0;
    return Read(pool.flags + (offset / pool.size) * 4, flag) && SlotUsed(flag, pool.mask);
}

bool ReadCamera(std::uintptr_t base, Camera& out) {
    float axes[12] = {};
    std::uint32_t raw[4] = {};
    if (ReadMemory(base + kCamera, axes, sizeof(axes)) != sizeof(axes) || !Read(base + kCamera + 0x30, raw) ||
        !Read(base + kCameraFov, out.fovDegrees)) {
        return false;
    }
    for (int i = 0; i < 3; ++i) {
        out.right[i] = axes[i];
        out.forward[i] = axes[4 + i];
        out.up[i] = axes[8 + i];
    }
    UnpackPosition(raw, out.at);
    return CameraSane(out);
}

namespace {
// The bucket of the model map a key is in: the map is split into
// `kModelBucketCount` buckets of 0x58 bytes; each holds how many keys it has
// (+0x0C), the keys (+0x10) and their model indices (+0x20).
struct Bucket {
    std::uint32_t count = 0;
    std::uintptr_t keys = 0, ids = 0;
};

bool ReadBucket(std::uintptr_t base, std::uint32_t b, Bucket& out) {
    std::uint8_t raw[0x28] = {};
    if (ReadMemory(base + kModelBuckets + static_cast<std::uintptr_t>(b) * 0x58, raw, sizeof(raw)) != sizeof(raw)) return false;
    std::memcpy(&out.count, raw + 0x0C, 4);
    std::memcpy(&out.keys, raw + 0x10, 8);
    std::memcpy(&out.ids, raw + 0x20, 8);
    return out.count != 0 && out.count <= 1000000 && out.keys >= 0x10000 && out.ids >= 0x10000;
}

// The model info for a model index, when the model exists.
std::uintptr_t ModelInfo(std::uintptr_t base, std::uint32_t index) {
    std::uintptr_t bitset = 0, array = 0;
    std::uint32_t stride = 0;
    if (!Read(base + kModelBitset, bitset) || !Read(base + kModelArray, array) || !Read(base + kModelStride, stride) ||
        stride < 8 || stride > 128) {
        return 0;
    }
    std::uint32_t word = 0;
    if (!Read(bitset + (index / 32) * 4, word) || (word & (1u << (index % 32))) == 0) return 0;
    std::uintptr_t info = 0;
    return Read(array + static_cast<std::uintptr_t>(index) * stride, info) && info >= 0x10000 ? info : 0;
}
}  // namespace

bool ModelTable::Load(std::uintptr_t base) {
    keys_.clear();
    std::uint32_t buckets = 0;
    if (!Read(base + kModelBucketCount, buckets) || buckets == 0 || buckets > 16384) return false;
    for (std::uint32_t b = 0; b < buckets; ++b) {
        Bucket bucket;
        if (!ReadBucket(base, b, bucket)) continue;
        std::vector<std::uint64_t> keys(bucket.count);
        std::vector<std::uint32_t> ids(bucket.count);
        if (ReadMemory(bucket.keys, keys.data(), keys.size() * 8) != keys.size() * 8 ||
            ReadMemory(bucket.ids, ids.data(), ids.size() * 4) != ids.size() * 4) {
            continue;
        }
        for (std::uint32_t i = 0; i < bucket.count; ++i) {
            if ((ids[i] & 0x3FFFFF) != 0x3FFFFF) keys_.emplace_back(keys[i], ids[i] & 0x3FFFFF);
        }
    }
    std::sort(keys_.begin(), keys_.end());
    return !keys_.empty();
}

int ModelTable::VehicleType(std::uintptr_t base, std::uint64_t modelKey) const {
    const auto it = std::lower_bound(keys_.begin(), keys_.end(), std::make_pair(modelKey, std::uint32_t{0}));
    if (it == keys_.end() || it->first != modelKey) return -1;
    const std::uintptr_t info = ModelInfo(base, it->second);
    std::uint8_t kind = 0, type = 0;
    if (info == 0 || !Read(info + 0x99, kind) || (kind & 7) != 5 || !Read(info + 0x1DC, type)) return -1;
    return type;
}

// ---------- Script tasks ----------

std::uint32_t TaskToken(std::uintptr_t program, std::uint64_t typeHash, ReadFn read) {
    std::uint32_t count = 0;
    std::uintptr_t table = 0;
    if (program < 0x10000 || !read(program + 0x144, &count, sizeof(count)) ||
        !read(program + 0x148, &table, sizeof(table)) || table < 0x10000) {
        return 0;
    }
    constexpr std::uint32_t kChunk = 256;
    std::vector<std::uint8_t> records(static_cast<std::size_t>(kChunk) * kTaskRecordSize);
    for (std::uint32_t i = 0; i < count && i < 64; ++i) {
        struct {
            std::uint64_t module, unused;
            std::uint32_t base, end;
        } range{};
        std::uintptr_t first = 0;
        if (!read(table + i * 24ull, &range, sizeof(range)) || range.end <= range.base || range.end - range.base > 0x100000 ||
            !read(range.module + 0x30, &first, sizeof(first)) || first < 0x10000) {
            continue;
        }
        for (std::uint32_t at = range.base; at < range.end; at += kChunk) {
            const std::uint32_t n = std::min(kChunk, range.end - at);
            if (!read(first + static_cast<std::uintptr_t>(at - range.base) * kTaskRecordSize, records.data(),
                      static_cast<std::size_t>(n) * kTaskRecordSize)) {
                break;
            }
            for (std::uint32_t k = 0; k < n; ++k) {
                std::uint64_t hash = 0;
                std::memcpy(&hash, records.data() + static_cast<std::size_t>(k) * kTaskRecordSize + 0x10, sizeof(hash));
                if (hash == typeHash) return at + k;
            }
        }
    }
    return 0;
}

std::uintptr_t StrongObject(std::uintptr_t heapContext, std::uint32_t handle, ReadFn read) {
    std::uintptr_t slots = 0;
    std::uint32_t stride = 0;
    if (heapContext < 0x10000 || !read(heapContext + 0x1610, &slots, sizeof(slots)) ||
        !read(heapContext + 0x161C, &stride, sizeof(stride)) || slots < 0x10000 || stride == 0 || stride > 0x100) {
        return 0;
    }
    std::uint64_t value = 0;
    if (!read(slots + static_cast<std::uintptr_t>((handle >> 4) & 0xFFFFFF) * stride, &value, sizeof(value))) return 0;
    const std::uintptr_t object = static_cast<std::uintptr_t>(value & 0x00FFFFFFFFFFFFFFull);
    return object >= 0x10000 ? object : 0;
}

bool ReadTask(std::uintptr_t task, TaskState& out, ReadFn read) {
    out = TaskState{};
    std::uint8_t q[0x38] = {};
    if (task < 0x10000 || !read(task, q, sizeof(q))) return false;
    out.done = q[0x12] == 5;
    if (!out.done) return true;
    std::uint64_t error = 0;
    std::memcpy(&error, q + 0x20, sizeof(error));
    std::memcpy(out.ref, q + 0x28, sizeof(out.ref));
    out.failed = error != 0 || (out.ref[0] == 0 && out.ref[1] == 0);
    return true;
}

void PedTaskCells(std::uint64_t model, std::uint64_t xy, std::uint32_t zBits, float heading, std::uint32_t token,
                  std::uint64_t out[14]) {
    for (int i = 0; i < 14; ++i) out[i] = 0;
    out[0] = model;
    out[1] = xy;
    out[2] = zBits;
    std::uint32_t h = 0;
    std::memcpy(&h, &heading, sizeof(h));
    out[3] = h;
    out[4] = 1;
    out[6] = 1;
    out[9] = static_cast<std::uint32_t>(-15793149);
    out[10] = 1;
    out[13] = token;
}

std::size_t WalkStatMap(std::uintptr_t table, std::uint32_t groups, ReadFn read, StatKeepFn keep, StatVisitFn visit,
                        void* context) {
    static std::uint8_t chunk[kStatGroupsPerRead * kStatGroupSize];  // the game's thread only
    std::size_t reads = 0;
    for (std::uint32_t first = 0; first < groups; first += kStatGroupsPerRead) {
        const std::uint32_t count = std::min(kStatGroupsPerRead, groups - first);
        ++reads;
        const bool whole = read(table + first * kStatGroupSize, chunk, count * kStatGroupSize);
        for (std::uint32_t n = 0; n < count; ++n) {
            std::uint8_t* raw = chunk + n * kStatGroupSize;
            if (!whole) {
                ++reads;
                if (!read(table + (first + n) * kStatGroupSize, raw, kStatGroupSize)) return reads;
            }
            for (int slot = 0; slot < 16; ++slot) {
                if ((raw[slot] & 0x80) != 0) continue;
                const std::uint8_t* at = raw + 0x10 + slot * 0x18;
                StatEntry entry;
                std::memcpy(&entry.base, at, 4);
                std::memcpy(&entry.perm, at + 4, 4);
                std::memcpy(&entry.prefix, at + 8, 4);
                if (keep != nullptr && !keep(entry.base, entry.perm)) continue;
                std::memcpy(&entry.stat, at + 0x10, sizeof(entry.stat));
                if (!visit(entry, context)) return reads;
            }
        }
    }
    return reads;
}

}  // namespace vicex::gta6::direct
