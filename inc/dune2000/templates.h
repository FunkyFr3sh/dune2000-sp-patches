// ### Templates.bin structs ###

typedef struct UnitAtribStruct
{
  char __OwnerSide;
  char __UnitType;
  char __Armour;
  char __TurningSpeed;
  int __Strength;
  int __Speed;
  char __PrimaryWeapon;
  char __SecondaryWeapon;
  uint8_t PrimaryWeaponLongDelay;
  char __BarrelTurnSpeed;
  char __ViewDistance;
  char __IsInfantry;
  char UseName; // Additional field for extended functionality (mod)
  char field_13;
  int __UnitArt;
  int __BarrelArt;
  int __Cost;
  int __BuildSpeed;
  char __TechReq;
  char __AvailableInStarport;
  char PrimaryWeaponUseBarrel;
  char __UpgradesNeeded;
  int __PreReq1;
  char __SideNeeded;
  char __Behavior;
  char c_field_2E;
  char __DestroyAnim;
  int __PreReq2;
  char c_field_34;
  char __CanCrush;
  char __HealthbarSize;
  char PrimaryWeaponShootOffset;
  int Flags;
  char __DirectionFrames[32];
  int __ReportingSounds[3][3];
  int __ConfirmationSounds[3][3];
  int __VoicePriority;
  char PrimaryMuzzleFlash;
  char __VehicleType;
  char __MPOnly;
  // Additional fields for extended functionality (mod)
  char UnitUpgradeAllowed;
  unsigned char UnitUpgradeTargetType;
  char MovementRestriction;
  uint8_t PrimaryWeaponBulkShots;
  uint8_t PrimaryWeaponShortDelay;
  uint8_t PrimaryWeaponDoubleShot;
  bool PrimaryWeaponNoAutoAttack;
  uint8_t PrimaryWeaponShootAngle;
  uint8_t SecondaryWeaponBulkShots;
  uint8_t SecondaryWeaponShortDelay;
  uint8_t SecondaryWeaponLongDelay;
  uint8_t SecondaryWeaponDoubleShot;
  bool SecondaryWeaponNoAutoAttack;
  uint8_t SecondaryWeaponShootOffset;
  uint8_t SecondaryWeaponShootAngle;
  uint8_t MovementRestrictionTerrain;
  uint8_t CustomDeathSoundNumber;
  int CustomDeathSound;
  bool NotEdible;
  uint8_t StorageCapacity;
  char PrimaryWeaponShootYOffset;
  char SecondaryWeaponShootYOffset;
  bool SecondaryWeaponUseBarrel;
  uint8_t WeaponPriority;
  uint8_t Prereq2UpgradesNeeded;
  uint8_t Prereq2OwnerHouse;
  uint8_t MaxCount;
  uint8_t ExcludeFromMultiselect;
  uint8_t TempCloak;
  uint8_t NoGuarding;
  uint8_t NoAttackOrders;
  char SecondaryMuzzleFlash;
  char HarvDockAnimation;
  uint8_t ShootAtAnimFrame;
  char ZeroBytes[48];
}UnitAtribStruct;

typedef struct BuildingAtrbStruct
{
  int _____HitPoints;
  char _____OwnerSide;
  char Armour;
  char _____BarrelRotationSpeed;
  char PrimaryWeaponLongDelay;
  int _____ScreenShake;
  char _____PrimaryWeapon;
  char _____SecondaryWeapon;
  char _____SightRadius;
  char _____ActLikeTurret;
  char _____TechLevelBuild;
  char _____TechLevelUpgrade[3];
  int _____BuildingArt;
  int _____BarrelArt;
  int _____CostBuild;
  int _____CostUpgrade1;
  int _____CostUpgrade2;
  int _____CostUpgrade3;
  int _____BuildSpeedBuild;
  int _____BuildSpeedUpgrade1;
  int _____BuildSpeedUpgrade2;
  int _____BuildSpeedUpgrade3;
  int __PowerDrain;
  int _____Prereq1BuildingType;
  char __Prereq1OwnerSide;
  char __Prereq1UpgradesNeeded;
  char UseName; // Additional field for extended functionality (mod);
  char field_47;
  int _____Prereq2BuildingType;
  char _____Prereq2OwnerSide;
  char _____Prereq2UpgradesNeeded;
  char _____RequireEnoughPower;
  char _____DeathExplosion;
  int _____TilesOccupiedAll;
  int _____TilesOccupiedSolid;
  int _____Flags;
  char __Behavior;
  char _____SellPriority;
  char ___c_field_5E_artflag;
  char _____HealthBarSize;
  char _____ExitPoint1X;
  char _____ExitPoint1Y;
  char _____ExitPoint2X;
  char _____ExitPoint2Y;
  char _____DirectionFrames[32];
  char field_84;
  char _____AnimationSpeed;
  uint8_t _____ArtHeight;
  uint8_t _____ArtWidth;
  uint8_t GroupType;
  char _____BuildupFramesToShow;
  char _____BuildupArt;
  char _____BuildingAnimation;
  char PrimaryMuzzleFlash;
  // Additional fields for extended functionality (mod)
  char BuildRestriction;
  char BuildMaxDistance;
  uint8_t PrimaryWeaponBulkShots;
  uint8_t PrimaryWeaponShortDelay;
  uint8_t PrimaryWeaponDoubleShot;
  uint8_t PrimaryWeaponShootOffset;
  uint8_t PrimaryWeaponShootAngle;
  uint8_t SecondaryWeaponBulkShots;
  uint8_t SecondaryWeaponShortDelay;
  uint8_t SecondaryWeaponLongDelay;
  uint8_t SecondaryWeaponDoubleShot;
  uint8_t SecondaryWeaponShootOffset;
  uint8_t SecondaryWeaponShootAngle;
  uint8_t BuildRestrictionTerrain;
  uint8_t MaxCount;
  uint32_t StorageCapacity;
  uint8_t DamagedAnimationEnabled;
  uint8_t DamagedAnimation;
  uint8_t TurretNoWall;
  uint8_t TurretNoOrders;
  uint8_t PrimaryWeaponNoAutoAttack;
  uint8_t SecondaryWeaponNoAutoAttack;
  char SecondaryMuzzleFlash;
  uint8_t WeaponPriority;
  char RefineryProcessingExplosion;
  char ZeroBytes[99];
}BuildingAtrbStruct;

typedef struct SmokeDataStruct
{
  char __AnimCount;
  char __AnimOffsetX[8];
  char __AnimOffsetY[8];
  char __Explosion[8];
  char Frames[8];
}SmokeDataStruct;

typedef struct BullAtrbStruct
{
  int __ProjectileSpeed;
  int __Damage;
  int Flags;
  int __FiringSound;
  char __ProjectileArt;
  char __HitExplosion;
  char __TrailExplosion;
  char MinRange; // Additional field for extended functionality (mod);
  char AntiAircraft;
  char Warhead;
  uint8_t Inaccuracy; // Additional field for extended functionality (mod)
  char Behavior; // Additional field for extended functionality (mod)
  int __Range;
}BullAtrbStruct;

typedef struct ExploisonAtrbStruct
{
  char __Type;
  char __FiringPattern;
  uint8_t RepeatCount; // Additional field for extended functionality (mod)
  uint8_t AnimationDelay; // Additional field for extended functionality (mod)
  int __Sound;
}ExploisonAtrbStruct;

typedef struct WarheadStruct
{
  char Verses[MAX_ARMOUR_TYPES];
  int Radius;
  char InfDeath;
}WarheadStruct;

typedef struct GroupIDsStruct
{
  char __carryall;
  char Barracks;
  char Wor;
  char LightFactory;
  char HeavyFactory;
  char HighTech;
  char AtHighTech;
  char Refinery;
  char Barrel;
  char Scenery;
  char AtPalace;
  char HarkPalace;
  char OrdPalace;
  char Concrete1;
  char Frigate;
  char MCV;
  char Harvester;
  char Carryall;
  char Ornithopter;
  char DeathHand;
  char Saboteur;
  char Fremen;
  char BARREL;
  char CRATE;
  char SARDDEATH;
  char Debris[8]; // Array stripped from 24 to 8 members (mod)
  char CrateAnimations[16]; // Free bytes reused for more customized crate pick-up animations (mod)
  char DebrisCount;
  char SpiceExpl;
  char Devastator;
  char DHM;
  char EX_CrateReveal;
  char EX_CASH;
  char EX_CrateNoMap;
  char EX_CrateStealth;
  char EX_PUFF;
  char EX_WHITEN1;
  char EX_SMOKE3;
  char EX_FLASH;
  char EX_DHM;
  char EX_DEATHHAND;
  char EX_SPICEBLOOM;
  char EX_HARV;
  char EX_HARVDUST0;
  char EX_HARVDUST1;
  char EX_HARVDUST2;
  char EX_HARVDUST3;
  char EX_HARVDUST4;
  char EX_HARVDUST5;
  char EX_HARVDUST6;
  char EX_HARVDUST7;
  char EX_WORMSN1;
  char EX_WORMSN2;
  char EX_WORMSN3;
  char EX_WORMSN4;
  char EX_WORMSN5;
  char EX_WORMSN6;
  char EX_THPUFF;
  char EX_REF;
  char EX_DEVSPARK1;
  char EX_DEVSPARK2;
  char EX_DEVSPARK3;
  char EX_DEVDEATH;
  char Concrete2;
}GroupIDsStruct;
