// The hashes of the game's script commands ("natives") ViceX uses, and the few
// numbers they take that every host of ViceX needs. Nothing here depends on
// Windows: src/pengvin uses it too.
#pragma once

#include <cstdint>

namespace vicex::gta6 {

// Native hashes (modpapi/scripthook-vi's database, build 1.0.2.1).
namespace native {
constexpr std::uint64_t kPlayerPedId = 0x6471F11FF69D8A77;
constexpr std::uint64_t kSetEntityInvincible = 0x3BD903475A3C78C9;
constexpr std::uint64_t kSetEntityCoords = 0xF9F5FD94F97BC258;
constexpr std::uint64_t kClearPlayerWantedLevel = 0x6D738559B1B46693;
constexpr std::uint64_t kGetEntityCoords = 0x6C660BB25792A0F9;
constexpr std::uint64_t kGetVehiclePedIsUsing = 0xE5D157829F6B52FE;
constexpr std::uint64_t kIsPedInAnyVehicle = 0xE2DA35F466854298;
constexpr std::uint64_t kGetClosestVehicle = 0xC9BAE7E4AD0BA2FC;
constexpr std::uint64_t kGetEntityModel = 0x6DEF2C9A2589560C;
constexpr std::uint64_t kGetPlayersLastVehicle = 0xF4F4E615D069188D;
constexpr std::uint64_t kSetPedIntoVehicle = 0x61E3F9C208A4F29D;
constexpr std::uint64_t kSetVehicleIsStolen = 0x200DA36593CD037E;
constexpr std::uint64_t kSetVehicleHasBeenOwnedByPlayer = 0x12C6863A44A5C057;
constexpr std::uint64_t kSetVehicleInfluencesWantedLevel = 0x02AFE25D3E7BD0BF;
constexpr std::uint64_t kCancelAllPoliceReports = 0x898F4E904B06F050;
constexpr std::uint64_t kIsWaypointActive = 0x3954A11BDFD4E440;
constexpr std::uint64_t kIsGameplayCamRendering = 0xB7CB1BED799F158E;
constexpr std::uint64_t kIsCinematicCamRendering = 0xCE552407408387F8;
constexpr std::uint64_t kGetWaypointCoords = 0x3C0878C4D64CF2F8;
constexpr std::uint64_t kGetGroundZAndNormal = 0x9CE61954D5D63565;
constexpr std::uint64_t kFreezeEntityPosition = 0x294E68AB82610485;
constexpr std::uint64_t kIsPedJumping = 0xFF5F4068312543A6;
constexpr std::uint64_t kGetEntityForwardVector = 0xA44F6468DBED263F;
constexpr std::uint64_t kSetEntityVelocity = 0x91692E90E3664484;
constexpr std::uint64_t kGetGameplayCamRot = 0xA7D6A859FDAD2D4A;
constexpr std::uint64_t kGetEntityHeading = 0x91D0AAF83DCF226A;
constexpr std::uint64_t kGetPedNearbyPeds = 0x8173B594DC070A03;
constexpr std::uint64_t kGetPedNearbyVehicles = 0x05DEF27D30079634;
constexpr std::uint64_t kGetScreenCoordFromWorldCoord = 0x3374F13934AF2850;
constexpr std::uint64_t kGetEntityHealth = 0x158C3F087DC97878;
constexpr std::uint64_t kGetEntityMaxHealth = 0x92E8F3C3EA28A89F;
constexpr std::uint64_t kSetEntityHealth = 0x742054EA53D89812;
constexpr std::uint64_t kGetPedRelationshipGroupHash = 0x9D26A0FB82422FB7;
constexpr std::uint64_t kIsPedInCombat = 0x9959D871B7A60E03;
constexpr std::uint64_t kIsPedDeadOrDying = 0x7736AFC7CCE82124;
constexpr std::uint64_t kIsEntityDead = 0x18AFB44582A4E077;
constexpr std::uint64_t kExplodeVehicle = 0x13A896288A231261;
constexpr std::uint64_t kSetVehicleDoorsLocked = 0xF8A2AA2669087595;
constexpr std::uint64_t kAddExplosion = 0x6256DACF8290A709;
constexpr std::uint64_t kIsPedShooting = 0x32F80E5ECB9E97D7;
constexpr std::uint64_t kGetGameplayCamCoord = 0xF467A691A6ACDFDF;
constexpr std::uint64_t kStartShapeTestNow = 0x5CE1AA79C886F927;  // START_EXPENSIVE_SYNCHRONOUS_SHAPE_TEST_LOS_PROBE
constexpr std::uint64_t kGetShapeTestResult = 0xAEF704E212175383;
constexpr std::uint64_t kGetModelDimensions = 0x2FAB58182347222A;  // GET_MODEL_DIMENSIONS(model, &least, &most)
constexpr std::uint64_t kGetCurrentPedWeapon = 0x465FE2ABC5781BB4;  // GET_CURRENT_PED_WEAPON(ped, &weapon, 0, 1) -> bool
constexpr std::uint64_t kGetWeaponGroup = 0xAE6600DA1235EB35;  // GET_WEAPONTYPE_GROUP(weapon)
constexpr std::uint64_t kGetPedVital = 0x8A0D044446E8FB87;
constexpr std::uint64_t kGetPedVitalMax = 0x9B2B5774602469A3;
constexpr std::uint64_t kSetPedVital = 0xC3357AF4A6E5DEC9;
constexpr std::uint64_t kSecondPlayerPed = 0xDA47D31E9BE29968;
constexpr std::uint64_t kIsControlPressed = 0x6A8DA5B50C5DE432;
constexpr std::uint64_t kGetEntitySpeed = 0x5ACC207E04945AEF;
constexpr std::uint64_t kSetVehicleForwardSpeed = 0x60ED09180606D50B;
constexpr std::uint64_t kIsPedBeingArrested = 0xBA0129776F5F60C5;
constexpr std::uint64_t kResetPlayerArrestState = 0x3CE0E8AFED6E86CE;
constexpr std::uint64_t kClearPedTasksImmediately = 0x834CDF67555CB075;  // (ped, 0, 0)
constexpr std::uint64_t kClearPedTasks = 0xE9500D321E10C3ED;
constexpr std::uint64_t kGetOffsetInWorldCoords = 0x4F1ED7B7E7660CD7;  // GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS
constexpr std::uint64_t kSetEntityHeading = 0xBA3B9AE430D463F9;
constexpr std::uint64_t kSetVehicleOnGroundProperly = 0xFE1F80AD8D9CCCDA;
constexpr std::uint64_t kIsEntityInAir = 0xB68DFF497791C813;
constexpr std::uint64_t kIsPedFalling = 0x0E3B205C046D5EFD;
constexpr std::uint64_t kIsPedSwimming = 0xED6A4B3D621CD89C;
constexpr std::uint64_t kIsPedClimbing = 0xB74019DCAC1734B0;
constexpr std::uint64_t kSetPedAccuracy = 0xE2B62149851047A3;
constexpr std::uint64_t kRemoveAllPedAmmo = 0x14344DEBE47C3F21;
constexpr std::uint64_t kSetPedMaxHealth = 0xB0CBE62C0A09C873;
constexpr std::uint64_t kGetPlayerIndex = 0x26A8372BB81C7A4F;
constexpr std::uint64_t kPlayerCharacterHash = 0x6BB683FC651CCE47;  // VI_GET_PLAYER_CHARACTER_HASH
constexpr std::uint64_t kDecorExistOn = 0xCB9B2320262E3240;
constexpr std::uint64_t kDecorGetInt = 0x889D0264BB249D8D;
constexpr std::uint64_t kDecorSetInt = 0xAD59F6F01770B280;
constexpr std::uint64_t kDecorSetBool = 0x64E3C88D01D91B9F;
constexpr std::uint64_t kSetEntityAsMissionEntity = 0xF7D1A79123E63D77;
constexpr std::uint64_t kSetEntityVisible = 0x37B27ED0E86B4B03;          // (entity, visible)
constexpr std::uint64_t kGiveWeaponCollectionToPed = 0x338DA2FB7665FB50;  // (ped, collection, "LoadOut")
constexpr std::uint64_t kDeleteVehicle = 0x73B58F071DF56F62;
// Unnamed in the database; what worldsmith's Make it mine calls:
constexpr std::uint64_t kVehicleRecord = 0xB06B500DCD937238;          // (vehicle, true) -> the game's record of it
constexpr std::uint64_t kCharacterVehicle = 0x65F45909812A5248;       // (character id, vehicle)
constexpr std::uint64_t kCharacterVehicleState = 0xC663AE0D5D968A80;  // (character id, 7, 8 or 9)
constexpr std::uint64_t kCharacterVehicleOn = 0x480014E54CD33903;     // (character id, true)
constexpr std::uint64_t kCreatePedAsync = 0x84FAC91ED5FE7B56;         // VI_CREATE_PED_ASYNC
constexpr std::uint64_t kCreateObjectAsync = 0xB5D931480F975EE7;      // VI_CREATE_OBJECT_ASYNC
constexpr std::uint64_t kGetIdOfThisThread = 0x9410969FAAADA3CB;
}  // namespace native

// Script natives behind the options below (modpapi/scripthook-vi's database).
namespace nat {
constexpr std::uint64_t kSetVehicleDirtLevel = 0x116EA2F58A73CB9F;
constexpr std::uint64_t kSetVehicleOnGroundProperly = 0xFE1F80AD8D9CCCDA;
constexpr std::uint64_t kSetVehicleForwardSpeed = 0x60ED09180606D50B;
constexpr std::uint64_t kSetVehicleTyresCanBurst = 0xCAEF901A142F5B16;
constexpr std::uint64_t kSetEntityCanBeDamaged = 0x46F179E0F2F92ADD;
constexpr std::uint64_t kSetVehicleCheatPowerIncrease = 0xAD41E5E73182066B;
constexpr std::uint64_t kSetEntityAsMissionEntity = 0xF7D1A79123E63D77;
constexpr std::uint64_t kDeleteEntity = 0x42E65B68B32C7387;
constexpr std::uint64_t kSetPedCanBeKnockedOffVehicle = 0xE4B883B7859ACA96;
constexpr std::uint64_t kSetPedCanRagdoll = 0xA95AB1D54ED7C88F;
constexpr std::uint64_t kSetPedCanRagdollFromPlayerImpact = 0x16F545DA2066C11A;
constexpr std::uint64_t kSetRagdollBlockingFlags = 0x988D727BD996A138;
constexpr std::uint64_t kClearRagdollBlockingFlags = 0x302FF5B42792EFE0;
// GTA V's eRagdollBlockingFlags, every cause but "allow block dead ped" (1 << 12).
constexpr std::uint64_t kRagdollBlockAll = 0x3FFFF & ~(1u << 12);
constexpr std::uint64_t kSetEntityVisible = 0x37B27ED0E86B4B03;
constexpr std::uint64_t kClearPedBloodDamage = 0x5A5BA7E8701DD98A;
constexpr std::uint64_t kClearPedWetness = 0x255BC181638DF889;
constexpr std::uint64_t kClearPedEnvDirt = 0x597BAD5A9A7A26AA;
constexpr std::uint64_t kSetPedInfiniteAmmoClip = 0x494358BE0455E1F9;
constexpr std::uint64_t kSetTimeScale = 0xAF7AB7A9697D509F;
constexpr std::uint64_t kVehicleDensityThisFrame = 0x03D84ECC9F9C8B14;
constexpr std::uint64_t kRandomVehicleDensityThisFrame = 0x6F1E15F3E06E2BBB;
constexpr std::uint64_t kParkedVehicleDensityThisFrame = 0xC729E2B501205689;
constexpr std::uint64_t kPedDensityThisFrame = 0x20E10293D13ADD21;
constexpr std::uint64_t kScenarioPedDensityThisFrame = 0x5E3FC76785AA9EBC;
constexpr std::uint64_t kClearArea = 0x15882A4EC477D569;
constexpr std::uint64_t kSetPedMoveRateOverride = 0x5AF5C62EF7A407F0;
constexpr std::uint64_t kSetPedMaxTimeUnderwater = 0xD7261ADD945BD73A;
constexpr std::uint64_t kSetPoliceIgnorePlayer = 0x3CDC5451252F7504;
constexpr std::uint64_t kSetEveryoneIgnorePlayer = 0x76DA47ADCB9CF589;
constexpr std::uint64_t kSetEntityProofs = 0x9076F4470511F663;
constexpr std::uint64_t kSetMaxWantedLevel = 0x11DC91E6D75B42D3;
// The wanted score's cap, one point under the 6-star line (17011) by default:
// a script sets it to 20000 when the game gives the 6th star itself (Kerosene
// traced it in game, its #58). Without it a raise to 6 stops at 5.
constexpr std::uint64_t kSetMaxWantedScore = 0xEA51341D15921F32;
constexpr std::uint64_t kSetVehicleDoorsLocked = 0xF8A2AA2669087595;
// No key needed: lock state 1 and the two immobilizer bits of the car's
// powertrain cleared, as Kerosene (MIT, after oakboat/gta6master and VISE)
// does it; checked by them in game on 1.0.2.1.
constexpr std::uint64_t kClearImmobilizerA = 0xE0EF4FFB6A7C23C7;  // (vehicle, FALSE): bit 13
constexpr std::uint64_t kClearImmobilizerB = 0xEF7185CF3B34C7C6;  // (vehicle, FALSE): bit 12
// _SET_NITROUS_LEVEL (vehicle, 0..1), from VISE by way of Kerosene.
constexpr std::uint64_t kSetNitrousLevel = 0xF8608BD96BB7A1E7;
constexpr std::uint64_t kSetCreateRandomCops = 0xFDB2AC92EFD1974D;
constexpr std::uint64_t kSetRain = 0xD97CF029E6C203FA;
constexpr std::uint64_t kSetWindSpeed = 0x23FB56602FF3D27D;
constexpr std::uint64_t kForceLightningFlash = 0xAEF05F7FC9624A4D;
constexpr std::uint64_t kGiveWeaponCollectionToPed = 0x338DA2FB7665FB50;
constexpr std::uint64_t kSetPedAmmoByType = 0xEE189281A02E1E0F;
constexpr std::uint64_t kRemoveAllPedAmmo = 0x14344DEBE47C3F21;
constexpr std::uint64_t kSetVehicleStrong = 0x36077FC254CEAAEA;
constexpr std::uint64_t kSetVehicleCanBeVisiblyDamaged = 0x17EEABE3B407ECE5;
constexpr std::uint64_t kSetVehicleHasUnbreakableLights = 0xFD75FA0D36FC7AA1;
constexpr std::uint64_t kSetDisableVehicleEngineFires = 0xD4F946A12EB911A0;
constexpr std::uint64_t kSetDisableVehiclePetrolTankFires = 0xE64FB50048F67954;
constexpr std::uint64_t kSetVehicleEngineHealth = 0x74B9AB107423A466;
constexpr std::uint64_t kSetVehicleBodyHealth = 0x0D73985FAA33551B;
constexpr std::uint64_t kSetVehiclePetrolTankHealth = 0x1C4136B3954D6E71;
constexpr std::uint64_t kSetVehicleEngineOn = 0x3465D18749B305EB;
constexpr std::uint64_t kSetVehicleLights = 0x6AD351829D60F5F1;
constexpr std::uint64_t kSetVehicleDoorOpen = 0x5B98DBEDAAF31C6D;
constexpr std::uint64_t kSetVehicleDoorsShut = 0xA4EE0DA55B00329B;
constexpr std::uint64_t kSetVehicleIndicatorLights = 0x1561A233A564614A;
constexpr std::uint64_t kSetVehicleKeepEngineOn = 0x17C5DC7CEAB64580;  // ..._WHEN_ABANDONED
constexpr std::uint64_t kSetVehicleGravity = 0x588ADBCC60B33179;
// Kerosene's Vehicle > Performance and Protection (its vehicles.cpp, MIT; methods only).
constexpr std::uint64_t kModifyVehicleTopSpeed = 0x8B353295CA526C73;  // (vehicle, percent added)
constexpr std::uint64_t kSetVehicleTyreFixed = 0xE96DF8FD94B93678;    // (vehicle, tyre 0-7)
// MAKE_PED_DROP_WEAPON(ped, true, 0, false, false): Kerosene's Drop Current Weapon.
constexpr std::uint64_t kMakePedDropWeapon = 0x1AFD2C98310B39A2;
constexpr std::uint64_t kSetRandomTrains = 0x817D5675EEA93911;
constexpr std::uint64_t kSetRandomBoats = 0xB1C924780BB2BB92;
constexpr std::uint64_t kStopFireInRange = 0x42BDE8F724C70DB8;
constexpr std::uint64_t kSetAllRandomPedsFlee = 0xD0E214F52A3E6759;  // ..._THIS_FRAME
constexpr std::uint64_t kStopGameplayCamShaking = 0x6F049A061F21BC2D;
constexpr std::uint64_t kAnimpostfxStopAll = 0xB39B02DE99A9F5F2;
constexpr std::uint64_t kClearTimecycleModifier = 0x29CB6E04F1C0B50D;
constexpr std::uint64_t kSetTimecycleModifierStrength = 0x3AB3C0C80248B363;
constexpr std::uint64_t kSetTransitionTimecycleModifier = 0x0B7E27F3006D85F6;  // (name hash, seconds)
constexpr std::uint64_t kSetRelationshipBetweenGroups = 0xC8A5C85240DA1476;
constexpr std::uint64_t kChargeSpecialAbility = 0x8C63A2329E25363C;  // VI_CHARGE_SPECIAL_ABILITY
constexpr std::uint64_t kActivateSpecialAbility = 0xD4EA5753445EBFF9;  // _SPECIAL_ABILITY_SET_ACTIVATE
constexpr std::uint64_t kSetEntityCollision = 0xF6BAC47309907DF6;
constexpr std::uint64_t kSetPedGravity = 0x495269F5600BB849;
constexpr std::uint64_t kSetEntityAlpha = 0xE2618458F20896D4;
constexpr std::uint64_t kResetEntityAlpha = 0xB88626548BB4610B;
constexpr std::uint64_t kRefillAmmo = 0x543FAA0BF5D54848;  // _REFILL_AMMO_IN_CURRENT_PED_WEAPON
constexpr std::uint64_t kDisableFarLights = 0x953D811632D7B1D0;  // _DISABLE_FAR_ARTIFICIAL_LIGHTS
constexpr std::uint64_t kSetPedConfigFlag = 0x40BE3B9CE6EC01B3;
constexpr std::uint64_t kSetWantedDifficulty = 0x6A7ECA88BD1256CE;
constexpr std::uint64_t kResetWantedDifficulty = 0x7174F351F9D2EB0E;
// rage.tools' natives for build 1.0.2.1 (corroborated or verified there).
constexpr std::uint64_t kSetPlayerHealthRecharge = 0x14308F2177663DBB;  // SET_PLAYER_HEALTH_RECHARGE_MULTIPLIER(Player, float)
constexpr std::uint64_t kChangePedStamina = 0x3F1794613C2B48AB;         // CHANGE_PED_STAMINA(Ped, float)
constexpr std::uint64_t kSetDispatchCopsForPlayer = 0x7042B9CCAD69C9EC;  // SET_DISPATCH_COPS_FOR_PLAYER(Player, BOOL)
constexpr std::uint64_t kSetPedIsDrunk = 0xFB20B8A5825E7177;             // SET_PED_IS_DRUNK(Ped, BOOL)
constexpr std::uint64_t kOverrideOceanBeaufort = 0x077EC09603F21411;     // _OVERRIDE_OCEAN_BEAUFORT_SCALE(int, BOOL)
// V2 stage 6 (docs/v2/11-stage6-research.md): map, radar and radio.
constexpr std::uint64_t kSetMinimapHideFow = 0x1B95E258670B3C14;  // SET_MINIMAP_HIDE_FOW(BOOL)
constexpr std::uint64_t kSetRadarZoom = 0x43ACC5F135472E82;       // SET_RADAR_ZOOM(int), 0 = the game's
constexpr std::uint64_t kSetRadarZoomToDistance = 0xF55FE44ED5868091;  // SET_RADAR_ZOOM_TO_DISTANCE(float metres)
constexpr std::uint64_t kSkipRadioForward = 0x71D163DA92244226;   // SKIP_RADIO_FORWARD()
constexpr std::uint64_t kTurnPlayerRadioOn = 0x5F757FE3CEA9DC72;  // _TURN_PLAYER_RADIO_ON(BOOL)
constexpr std::uint64_t kTurnPlayerRadioOff = 0xCCF4C8D984F88D22;  // _TURN_PLAYER_RADIO_OFF(BOOL)
}  // namespace nat

// The relationship group the game's police are in (joaat "cop").
constexpr std::uint32_t kCopGroup = 0xA49E591C;
// The controls the game's horn and jump are on (joaat "INPUT_VEH_HORN", "INPUT_JUMP").
constexpr std::uint32_t kHornControl = 0x63A0D258;
constexpr std::uint32_t kJumpControl = 0xD9D0E1C0;

}  // namespace vicex::gta6
