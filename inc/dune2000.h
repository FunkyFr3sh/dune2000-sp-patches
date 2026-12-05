#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <windows.h>

// This header works with sym.asm which defines the Vanilla symbols
// This header will be split up as it becomes larger

typedef void *LPDIRECTDRAWSURFACE;
typedef void CMovie;
typedef char eBuildingGroupType;
typedef unsigned char eSideType;
typedef int32_t _DWORD;
typedef int16_t _WORD;
typedef uint8_t _BYTE;
typedef int BOOL;

typedef struct dwXYStruct
{
  int X;
  int Y;
} dwXYStruct;

#define MAX_SIDES 8
#define MAX_OBJECTS 1000
#define MAX_UNIT_BUILD_QUEUES 10
#define MAX_UNIT_TYPES 60
#define MAX_BUILDING_TYPES 100
#define MAX_WEAPON_TYPES 64
#define MAX_EXPLOSION_TYPES 128 // Extended value
#define MAX_ORIG_EXPLOSION_TYPES 64 // Original value
#define MAX_WARHEAD_TYPES 64 // Extended value
#define MAX_ORIG_WARHEAD_TYPES 30 // Original value
#define MAX_ARMOUR_TYPES 64 // Extended value
#define MAX_ORIG_ARMOUR_TYPES 12 // Original value
#define MAX_TERRAIN_TYPES 8
#define MAX_VEHICLE_TYPES 4
#define MAX_CRATES 30
#define MAX_TILES 800

#include "dune2000/side.h"
#include "dune2000/side-extra-data.h"
#include "dune2000/ai.h"
#include "dune2000/templates.h"
#include "dune2000/map.h"
#include "dune2000/crates.h"
#include "dune2000/mission.h"
#include "dune2000/text.h"
#include "dune2000/vars.h"
#include "dune2000/order.h"
#include "dune2000/graphlib.h"
#include "dune2000/sound.h"
#include "dune2000/uimgr.h"

typedef struct NetPlayer
{
    char name[20];
    int unk;
    char color;
    char side;
    char handicap;
    char unk2;
    unsigned int ip;
    int unk3;
    int unk4;
}NetPlayer;

typedef struct TechPosEntry
{
  char UnitType_Atreides;
  char UnitType_Harkonnen;
  char UnitType_Ordos;
  char PosX;
  char PosY;
} TechPosEntry;

typedef struct TacticalStruct
{
  int __SidebarMode;
  int __PrevSidebarMode;
  int __SidebarButtonMode;
  char __RadarScoreView;
  char __CanPlace;
  char LastBuiltBuilding; // Additional field for extended functionality (mod)
  char field_F;
  int __Strip1ScrollPos1;
  int __Strip2ScrollPos1;
  int __Strip1ScrollPos2;
  int __Strip2ScrollPos2;
  int __BandboxStartX;
  int __BandboxStartY;
  bool __DraggingBandbox;
  POINT __Bookmarks[4];
  int __radarfade;
  char __isLowOnFunds;
  char __RadarOnline;
  char field_52;
  char field_53;
} TacticalStruct;

typedef struct TooltipStruct
{
  char __LongString[80];
  POINT __ScreenPosition;
  POINT __LastPosition;
  char __IsShown;
  unsigned int __Timer;
  RECT __UnusedRect;
  RECT __TotalRect;
  RECT __LongStringRect;
  char __ShortString[12];
  RECT __ShortStringRect;
  int __Cost;
  int __Color;
  TImage *__BackupImage;
} TooltipStruct;

typedef struct SidebarButtonData
{
  TImage *__images[3];
  int __xpos;
  int __ypos;
  char __status;
  char __prevstatus;
} SidebarButtonData;

typedef struct HighScoreStruct
{
  char c_field_0_state;
  int __rank;
  char __name[200];
  int __side;
  char __missionumber;
  int __score;
} HighScoreStruct;

typedef struct ResourceInfo
{
  int address;
  int filestart;
} ResourceInfo;

// ### Constants ###

enum eSideType
{
  SIDE_ATREIDES = 0x0,
  SIDE_HARKONNEN = 0x1,
  SIDE_ORDOS = 0x2,
  SIDE_EMPEROR = 0x3,
  SIDE_FREMEN = 0x4,
  SIDE_SMUGGLER = 0x5,
  SIDE_MERCENARY = 0x6,
  SIDE_OTHER = 0x7,
  SIDE_COUNT = 0x8,
  SIDE_NONE = 0xFF,
};

typedef enum EndStatus
{
  END_NORMALLY = 0x0,
  END_SURRENDERED = 0x1,
  END_OPPONENT_SURRENDERED = 0x2,
  END_OUT_OF_SYNC = 0x3,
  END_CONNECTION_LOST = 0x4,
  END_WASH_GAME1 = 0x5,
  END_WASH_GAME2 = 0x6,
  END_DRAW_GAME = 0x7,
  END_UNKNOWN = 0x8,
} EndStatus;

typedef enum eGameType
{
  GAME_CAMPAIGN = 0x0,
  GAME_SKIRMISH = 0x1,
  GAME_NETWORK = 0x2,
  GAME_SERIAL = 0x3,
  GAME_MODEM = 0x4,
  GAME_INTERNET = 0x5,
} eGameType;

enum GameStates
{
    GS_INTRO,
    GS_BRIEFING,
    GS_MAINLOOP,
    GS_LOAD,
    GS_SAVE,
    GS_QUIT
};

enum NetworkTypes
{
    NT_NONE,
    NT_UNKNOWN,
    NT_UDP,
    NT_SERIAL,
    NT_IPXDIRECTPLAY
};

enum CursorTypes
{
  CURSOR_POINTER = 0,
  CURSOR_MOVE = 1,
  CURSOR_ATTACK = 2,
  CURSOR_CANT_MOVE = 3,
  CURSOR_ENTER = 4,
  CURSOR_OVER_UNIT = 5,
  CURSOR_MOVE_RADAR = 6,
  CURSOR_CANT_SELL = 7,
  CURSOR_CANT_REPAIR = 8,
  CURSOR_SPECIAL = 9,
  CURSOR_SELL = 10,
  CURSOR_REPAIR = 11,
  CURSOR_DEPLOY = 12,
  CURSOR_CANT_DEPLOY = 13,
  CURSOR_SCROLL_N = 14,
  CURSOR_SCROLL_NE = 15,
  CURSOR_SCROLL_E = 16,
  CURSOR_SCROLL_SE = 17,
  CURSOR_SCROLL_S = 18,
  CURSOR_SCROLL_SW = 19,
  CURSOR_SCROLL_W = 20,
  CURSOR_SCROLL_NW = 21,
  CURSOR_CANT_SCROLL_N = 22,
  CURSOR_CANT_SCROLL_NE = 23,
  CURSOR_CANT_SCROLL_E = 24,
  CURSOR_CANT_SCROLL_SE = 25,
  CURSOR_CANT_SCROLL_S = 26,
  CURSOR_CANT_SCROLL_SW = 27,
  CURSOR_CANT_SCROLL_W = 28,
  CURSOR_CANT_SCROLL_NW = 29,
  CURSOR_DEATHHAND = 30,
  CURSOR_DEMOLISH = 31,
  CURSOR_MOVE_MOUNTAIN = 32,
  CURSORS_MAX = 33,
};

enum eSidebarButton
{
  SIDEBARBUTTON_UPARROW1 = 0,
  SIDEBARBUTTON_DOWNARROW1 = 1,
  SIDEBARBUTTON_UPARROW2 = 2,
  SIDEBARBUTTON_DOWNARROW2 = 3,
  SIDEBARBUTTON_REPAIR = 4,
  SIDEBARBUTTON_SELL = 5,
  SIDEBARBUTTON_MAPTOGGLE = 6,
  SIDEBARBUTTON_GUARD = 7,
  SIDEBARBUTTON_RETREAT = 8,
  SIDEBARBUTTON_UPGRADE = 9,
  SIDEBARBUTTON_STARPORT = 10,
  SIDEBARBUTTON_OPTIONS = 11,
  SIDEBARBUTTON_MAIN1 = 12,
  SIDEBARBUTTON_MAIN2 = 13,
  SIDEBARBUTTON_PURCHASE = 14,
};

enum eDebugFeatures
{
  DEBUGFEATURE_REVEAL_MAP = 0x1,
  DEBUGFEATURE_ALWAYS_SHOW_RADAR = 0x2,
  DEBUGFEATURE_INSTANT_BUILD = 0x4,
  DEBUGFEATURE_UNLIMITED_POWER = 0x8,
  DEBUGFEATURE_QUICK_SWITCH_SIDE = 0x10,
  DEBUGFEATURE_DEBUG_GAME_DATA = 0x20,
  DEBUGFEATURE_DEBUG_TILES = 0x40,
  DEBUGFEATURE_DEBUG_UNIT_PATH = 0x80,
  DEBUGFEATURE_SHOW_SELECTED_UNIT_DATA = 0x100,
  DEBUGFEATURE_SHOW_SELECTED_BUILDING_DATA = 0x200,
  DEBUGFEATURE_ENABLE_EVENT_PROFILING = 0x400,
  DEBUGFEATURE_AUTOSAVE = 0x800
};

// ### Variables ###

//Network settings
extern unsigned int SendRate;
extern unsigned int ReconnectTimeOutToPlayer;
extern unsigned int InitialConnectTimeOut;
extern unsigned int UnknownNetVar1;
extern unsigned int UnknownNetVar2;
extern unsigned int UnknownNetVar3;
extern unsigned int UnknownNetVar4;
extern unsigned int UnknownNetVar5;
extern int NetworkType;

//Multiplayer settings
extern char NetworkGame;
extern unsigned char gNetUnitCount;
extern unsigned char gNetTechLevel;
extern unsigned short gNetStartingCredits;
extern unsigned char gNetAIPlayers;
extern bool gNetCrates;
extern unsigned char gNetWorms;
extern char gNetPlayerName[];
extern unsigned char gNetPlayerSide;
extern unsigned char gNetPlayerColor;
extern unsigned char gNetPlayerHandicap;
extern char gNetIPAddress[];
extern char gNetModemPhone[];
extern unsigned char gNetSerialComPort;
extern char NetMap[];
extern char LoginName[];
// extern int gTotalPlayers;
extern unsigned int NetPlayersStartingCredits[];
extern char NetPlayersTechLevel[];
extern char NetPlayersColor[]; //Actually there is more than just the colors, not sure what... struct size 60byte, first byte = color
extern char MissionMap[];
extern struct NetPlayer NetPlayers[];
extern char NetPlayerNamesArray[6][60];

//Game settings
extern bool FirstTimePlay;
extern unsigned int ScrollRate;
extern unsigned short GameSpeed;
extern unsigned int GameBitsPerPixel;
extern unsigned int gSFXVolume;
extern unsigned int MusicVolume;
extern bool MoviesEnabled;
extern bool SoundsEnabled;
extern bool JumpToWOLLogin;
extern bool VideoBackBuffer;
extern bool DebugMode;
extern bool ForceNoCD;
extern bool FullScreen;
extern bool Force480Height;

//WOL
extern bool AllowFindUser;
extern bool AllowPageUser;
extern bool LanguageFilter;
extern bool ShowAllGames;
extern bool Microphone;
extern unsigned char WOLMaxPlayers;
extern bool WOLTournamentGame;
extern bool WOLPrivateGame;
extern int WOLGameId;
extern int GameStartTickCount;
extern int GameEndTickCount;
extern int GameEndState;

//Screen display stuff
extern int ScreenWidth;
extern int ScreenHeight;
extern int GameWidth;
extern int GameHeight;
extern int CreditsUIPosX;
extern int PowerBarUIPosX;
extern int PowerBarUIPosY;
extern int SideBarPanelRightUIPosX;
extern int SideBarPanelLeftUIPosX;
extern int SideBarPanelsPosY;
extern int SideBarIconCount;
extern int SideBarIconHeight;
extern int MiniMapUIPosX;
extern int SideBarWidth;
extern int BattleFieldWidth;
extern int BattleFieldHeight;
extern int _OptionsBarHeight;
extern int CurrentCursorId;

//Others
extern int                  _InfantryCellspotPosOffsets2[10];
extern int                  _InfantryCellspotPosOffsets[10];
extern bool                 gAllowPageUser;

extern int                  _debugcolorBlue;
extern int                  _debugcolorGreen;
extern unsigned char        MissionNumber;



extern int                  gGameState;
extern short                _RockTileIDs[8];
extern int                  _firgcrap_dword_4E3AE8;

extern unsigned char        _healthbar_heights[8];
extern int                  _RadarLocationX;
extern int                  _RadarLocationY;
extern int                  _SideBarIconCount;
extern int                  _SidebarIconWidth;
extern int                  _SideBarIconHeight1;
extern int                  _SideBarIconHeight2;
extern int                  _SidebarStrip1XPos;
extern int                  _SidebarStrip1YPos;
extern int                  _SidebarStrip2XPos;
extern int                  _SidebarStrip2YPos;
extern int                  _PowerBarUIPosX;
extern int                  _PowerBarUIPosY;
extern int                  _CreditsTextXPos;
extern int                  gCDVolume;
extern short                gDifficultyLevel;
extern short                _SandTileIDs[8];
extern POINT                _UnitAnimTypeFrames[16];
extern char                 _gFullscreen_DebugModes_pathfinddebug;
extern char                 _gSoundOn;
extern char                 _ReadBinaries;
extern int                  gBitsPerPixel;
extern int                  _ScreenClipWidth;
extern int                  _ScreenClipHeight;
extern int                  gScrollSize;
extern POINT                _gMousePos;
extern int                  MousePositionX;
extern int                  MousePositionY;
extern char                 _offsets_4EB2D8[3][4];
extern int                  RandSeed;
extern EndStatus            _GameEndState;
extern char                 _bool_shroud_4DFB04;
extern char                 _Nullstring;
extern char                 gPageUser[56];
extern char                 _DrawOffered1;
extern char                 _DrawOffered2;
extern int                  _EndTime;
extern char                 gTournamentGame;
extern CAI_                 _gAIArray[];
extern int                  _crater_draw_offsets_y[16];
extern int                  _crater_draw_offsets_x[16];
// extern MessageData          _gMessageData; // Replaced by mod
// extern DisplayListStruct    _DisplayList[1000]; // Replaced by mod
extern DisplayListStruct *  _selectedmaybe_dw_BlitVehicles_512D58;
extern int                  _drawdata_512D70;
extern int                  _drawdata_512D74;
extern char                 ResourcePath[];
extern char                 gRES_PATH[152];
extern char                 gMOVIES_RES_PATH[152];
extern char                 gMUSIC_RES_PATH[152];
extern char                 gMISSIONS_RES_PATH[152];
extern char                 gMAPS_RES_PATH[152];
extern int                  _gFilesOpen;
extern int                  _gFilesOpen2;
extern int                  _gFilesOpen2_0;
extern char                 _FontBinData[256];
extern FontHeader           _FontData[8];
extern int *                _FontPals[16];
extern char                 _isnot8bit_byte_515BB0;
extern HighScoreStruct      gHighScores[6];
extern char                 _shadowed_font_id;
extern char                 _GreenColor8;
extern short                _GreyColor16;
extern char                 _RedColor8;
extern char                 _YellowColor8;
extern SidebarButtonData    _SidebarButtons[15];
extern TacticalStruct       _TacticalData;
extern short                _radarcolor16_impassable;
extern short                _YellowColor16;
extern short                _RedColor16;
extern char                 _UnitGroupKeyState[10];
extern char                 _GreyColor8;
extern short                _radarcolor16_driveon;
extern char                 _AttribFileName[200];
extern short                _GreenColor16;
extern char                 _BloxFileName[200];
// extern int                  _TileTooltips[MAX_TILES]; // Replaced by mod
extern short                _radarcolor16_sand;
extern unsigned int         gGameTicks;
extern unsigned int         _NeutralUnitText;
extern char                 _radarcolor8_drive_on;
extern char                 _bool_missionfailed_517400;
extern int                  _UnitGroupTextIds[MAX_UNIT_TYPES];
extern short                _colormask3;
extern int                  _tooltipcolor_yellow;
extern char                 _cheatstates[MAX_SIDES];
extern TooltipStruct        _Tooltipdata;
extern TImage *             _TooltipBackupImage;
extern char                 _fontpal_index_green_flashing;
extern int                  _tooltipcolor_gray;
extern unsigned int         _NeutralStructureText;
extern char                 _IRValuesBackup[8];
extern unsigned int         _UnrevealedText;
extern int                  _BuildingGroupTextIds[MAX_BUILDING_TYPES];
extern unsigned int         _EnemyUnitText;
extern char                 _radarcolor8_spice;
extern unsigned int         _EnemyStructureText;
extern char                 _radarcolor8_sand;
extern char                 _radarcolor8_impassable;
extern short                _radarcolor16_spice;
extern int                  _StoredMouseCursorIndex;
extern char                 _blitflag;

extern TImage               *gBackBuf;
extern char                 _DebugPrintStuff;
extern char                 _DebugTiles;
extern short                _ScreenShakes;
extern char                 _musicbool_byte_5179D0;
extern char                 _circle_13x13grid[169];
extern char                 _circle_11x11grid[121];
extern char                 _circle_9x9grid[81];
extern char                 _circle_7x7grid[49];
extern CrateStruct          gCrates[MAX_CRATES];
extern char                 _circle_15x15grid[225];
extern GameMapStruct        gGameMap;
extern int                  gGameMapWidth;
extern int                  gGameMapHeight;
extern int                  _CellNumbersWidthSpan[128];
extern char *               _ptr_circles[8];
extern int                  _mapvisstate_548010;
extern char                 _circle_5x5grid[25];
extern char                 _circle_3x3grid[9];
extern char                 _circle_1x1grid[1];
extern char                 _NumCratesAllowed;
extern char                 _GameOver;
extern int                  _gEventCount; // Extended from char to int (mod)
extern char                 _somebool_6B7050;
// extern EventData            _gEventArray[64]; // Replaced by mod
extern char                 _persideflags_6B8258[MAX_SIDES];
extern int                  _gConditionCount; // Extended from char to int (mod)
extern bool                 _gUnitsExist[MAX_SIDES];
extern int                  _gTimerValue;
extern bool                 gWin;
extern bool                 gLose;
// extern ConditionData        _gConditionArray[48]; // Replaced by mod
extern bool                 _gBuildingsExist[MAX_SIDES];
extern MiscData             _gMiscData;
extern VariableStruct       _gVariables;
extern TechPosEntry         _TechPosdata[10][10];
extern char                 processorderbuffer[112];
extern OrderStruct          _OrderData[8];
extern char                 _someNameString[23];


// extern int                  _templates_AnimationArtFrames[MAX_EXPLOSION_TYPES]; // Replaced by mod
extern TImage *             _image_empty_icon;
extern GroupIDsStruct       _templates_GroupIDs;
extern TImage *             _SideBarPowerImages[4];
extern TImage *             _RadarMap1;
extern POINT                _SpawnLocations[MAX_SIDES];
extern TImage *             _images_crater[64][2];
extern int                  _tiledata[1000];
extern TImage *             _images_blobs[2];
extern TImage *             _RadarHouseImages[3];
extern short                _blitarray_6D8DA8[512];
extern unsigned short       _tangentValues[89];
extern TImage *             _UnitUIIcons[60];;
extern char                 _palettes_6D9350[2048];
extern char                 _templates_UnitGroupCount;
// extern TImage *             _images_tiles[MAX_TILES]; // Replaced by mod
extern char                 _templates_UnitGroupNameList[MAX_UNIT_TYPES][50];
extern char                 _templates_BulletNameList[MAX_WEAPON_TYPES][50];
extern TImage *             _images_unstealts[12];
extern TImage *             _image_spanner;

extern int                  _ViewportHeight;
extern BuildingAtrbStruct   _templates_buildattribs[MAX_BUILDING_TYPES];
extern TImage *             _images_small_numbers[10];
extern char                 _WarheadCount;
// extern TImage *             gExplosionElements[MAX_EXPLOSION_TYPES][40]; // Replaced by mod
extern char                 _palette_6E5620[256];
extern TImage *             _images_credit_numbers[11];
// extern int                  _templates_Explosiondata_AnimationArtFlags[MAX_EXPLOSION_TYPES]; // Replaced by mod
extern char                 _templates_BuildingGroupCount;
extern TImage *             _image_placement_marker_buildable_concrete;
extern TImage *             _images_unit_icon_construction[10];
extern TImage *             dataimage[480];
extern int                  _templates_BuildingArtDirections[120];
extern TImage *             gBuildingElements[120][32];
extern int                  _sinValues[16384];
extern char                 _MapName[200];
extern char                 _templates_BuildingNameList[MAX_BUILDING_TYPES][450];
extern int                  _cosValues[16384];
extern char                 _templates_BuildupArtFrames[MAX_BUILDING_TYPES];
extern TImage *             gBulletElements[64][32];
extern TImage *             _BuildingAnimationImages[MAX_BUILDING_TYPES][42];
extern TImage *             gUnitElements[90][35][32];
extern SmokeDataStruct      _SmokeDataStructs[MAX_BUILDING_TYPES];
extern UnitAtribStruct      _templates_unitattribs[MAX_UNIT_TYPES];
extern TImage *             _RadarMap2;
// extern ExploisonAtrbStruct  _templates_explosionattribs[MAX_EXPLOSION_TYPES]; // Replaced by mod
extern TImage *             _images_miscIcon[4];
extern BullAtrbStruct       _templates_bulletattribs[MAX_WEAPON_TYPES];
extern TImage *             _BlankRadarImage;
extern int                  _templates_UnitArtAnimationFrames[90];
extern char                 _FreeSpawnLocations[MAX_SIDES];
extern TImage *             _BuildupAnimationImages[MAX_BUILDING_TYPES][42];
extern uint16_t             _ColoursBinData[128];
extern int                  _ViewportWidth;
extern TImage *             _images_stealths[16];
// extern char                 _ArmourNames[MAX_ARMOUR_TYPES][50]; // Replaced by mod
extern TImage *             _image_placement_marker_buildable;
extern char                 _SpawnLocationCount;
extern char                 _radarcolor8_sidecolor[MAX_SIDES];
// extern unsigned int         _TileBitflags[MAX_TILES]; // Replaced by mod
extern TImage *             _BuildingUIIcons[100];
extern char                 _templates_BuildingGroupNameList[MAX_BUILDING_TYPES][50];
extern char                 _ArmourCount;
extern TImage *             _image_building_icon_construction;
extern TImage *             _images_healthbars[6];
extern char                 _templates_UnitNameList[MAX_UNIT_TYPES][450];
extern TImage *             _image_selection_bl;
extern TImage *             _image_selection_br;
// extern char                 _WarheadNames[MAX_WARHEAD_TYPES][50]; // Replaced by mod
extern char                 _blitarray_790110[1024];
extern char                 _DenseSpiceTileMapping[8][8];
// extern WarheadStruct        _WarheadData[MAX_WARHEAD_TYPES]; // Replaced by mod
extern TImage *             _gBuildingElementsDamaged[120][32];
// extern char                 _templates_ExplosionNameList[MAX_EXPLOSION_TYPES][50]; // Replaced by mod
extern float                _speed_values[MAX_TERRAIN_TYPES][MAX_VEHICLE_TYPES];
extern TImage *             _images_crate[8];
extern TImage *             _image_selection_tl;
extern int                  _templates_UnitArtDirectionFrames[90];
extern TImage *             _image_selection_tr;
extern int                  _templates_ProjectileArtDirections[MAX_WEAPON_TYPES];
extern TImage *             _image_placement_marker_nonbuildable;
extern char                 _templates_BuildingAnimationFrames[MAX_BUILDING_TYPES];
extern uint16_t             _radarcolor16_sidecolor[MAX_SIDES];
extern int                  gNumUnitElements;
extern int                  gNumBuildingElements;
extern int                  gNumBulletElements;
extern int                  gNumExplosionElements;
extern unsigned char        gUnitTypeNum;
extern unsigned char        gBuildingTypeNum;
extern unsigned char        gBulletTypeNum;
extern unsigned char        gExplosionTypeNum;
extern int                  _CreditsTextYPos;
extern void *               _tileset_resource_buffer;
extern char                 _musicboolbyte_795600;
extern ISampleManager *     _gSampleMgr;
extern int                  _samplemanunused;
extern char                 _SampleManagerInitDone;
extern char *               sample_filebuffer;
extern char *               sample_buffer;
extern TextTableStruct **   gTextTable;
extern SampleTableStruct ** gSampleTable;
extern int                  _sampletablecount;
extern char                 _Mouse_bool_797590;
extern CUIManager *         gUIMgr;
extern char                 gSendingToPlayer[104];

extern _DWORD               dword_797E18;
extern bool                 gRestartGame;
extern eGameType            gGameType;

extern char                 _KeyboardKeyState[256];
extern int                  _colormask1;
extern POINT                _MouseClickCoords;

extern char                 _KeyboardKeyDown[256];
extern POINT                _mouse_dword_798498;
extern unsigned char        gTotalPlayers;
extern char                 _IsMultiplayer;
extern char                 _DebugOn_Pathfind_WinLose_DebugNewGame;
extern bool                 BitsPerPixelChanged;

extern char *               _palette_ptr_7984DC;
extern unsigned char *      _PalettePtr;
extern char                 _DoQuicksave;

extern int                  _MouseLeftState;
extern int                  _MouseLeftDown;
extern int                  _MouseLeftUp;
extern int                  _MouseRightState;
extern int                  _MouseRightDown;
extern int                  _MouseRightUp;
extern int                  _ViewportXPos;
extern int                  _ViewportYPos;
extern int                  _MouseCursorID;
extern unsigned char        MySideID;
extern unsigned char        gSideId;
extern char                 _SidesToProcess;
extern char                 _NetPlayerNamesArray[MAX_SIDES][60];
extern char                 _gDiplomacy[MAX_SIDES][MAX_SIDES];
extern CSide                gSideArray[MAX_SIDES];
extern unsigned char        _IRValues[MAX_SIDES];
extern int                  OSMajorVersion;
extern int                  OSMinorVersion;

// ### Functions ###

// drawing
void            Load_Image(char *fileName, int unk);
void            Image__BlitClipTImage(int *unk1, int x, int y, int *image, int unk2, int unk3, int unk4);

// Others
bool __stdcall  IsLocalIp(char *Ip);
void            sosCODECInitStream(_SOS_COMPRESS_INFO *sSOSInfo);
void            sosCODECDecompressData(_SOS_COMPRESS_INFO *sSOSInfo, DWORD wBytes);

bool            IsCurrentlyShown(char *menu);
void            WOL__StartGuestINetGame();
void            WOL__StartHostINetGame();
void            SetgAllowPageUser(unsigned char a1);
BOOL            IsOnlineGame();
void            WOL__OpenWebsite(char *URL);
// AI
void __thiscall CAI__Init(CAI_ *this, eSideType side_id);
void __thiscall CAI__ActivateAI(CAI_ *this);
void __thiscall CAI__Do(CAI_ *this);
bool __thiscall CAI__CanBuildUnit(CAI_ *this, char type);
int  __thiscall CAI__FindBestUnitToBuild(CAI_ *this);
Building *__thiscall CAI__GetBestBuilding(CAI_ *this, eSideType side_id, char x, char y, float scale);
int  __thiscall CAI__GetBestUnit(CAI_ *this, eSideType side_id, unsigned char x, unsigned char y);
bool __thiscall CAI__ShouldIBuildNow(CAI_ *this, int a2);
void __thiscall CAI__DoRepairs(CAI_ *this);
void __thiscall CAI__DoBuildUnits(CAI_ *this);
void __thiscall CAI__DoBuildBuildings(CAI_ *this);
void __thiscall CAI__DoProtection(CAI_ *this);
void __thiscall CAI__DoDefence(CAI_ *this);
int  __thiscall CAI__GetGroupStrength(CAI_ *this, char group_id, eTaskType task);
char __thiscall CAI__FindFirstFreeGroup(CAI_ *this);
void __thiscall CAI__GroupNewUnits(CAI_ *this, char group_id, char activate_ai);
void __thiscall CAI__DoAttackBuildings(CAI_ *this);
bool __thiscall CAI__CreateSplinterGroup(CAI_ *this, char group_1_id, unsigned char group_2_id, int percent);
int  __thiscall CAI__GetUnitStrength(CAI_ *this, Unit *unit, eTaskType task);
void __thiscall CAI__GetSelected(CAI_ *this);
void __thiscall CAI__ResetSelected(CAI_ *this);
char __thiscall CAI__SelectedGroup(CAI_ *this, char group_id, char bool1);
bool __thiscall CAI__SelectUnit(CAI_ *this, unsigned short a2);
void __thiscall CAI__ClearUnits(CAI_ *this);
eSideType __thiscall CAI__GetBestSideToAttack(CAI_ *this);
eSideType __thiscall CAI__RecalculateSideToAttack(CAI_ *this);
void __thiscall CAI__MonitorGroups(CAI_ *this, char a2);
char __thiscall CAI__GetBestBasePosition(CAI_ *this, _BYTE *x, _BYTE *y);
bool __thiscall CAI__GroupStable(CAI_ *this, char group_id, int a3, int a4);
char __thiscall CAI__RecentlyInAction(CAI_ *this, char a2);
bool __thiscall CAI__UnitRecentlyInAction(CAI_ *this, Unit *unit);
bool __thiscall CAI__UnitRecentlyHit(CAI_ *this, Unit *unit);
void __thiscall CAI__ReturnToBase(CAI_ *this, int a2);
void __thiscall CAI__SendGroupToPoint(CAI_ *this, char x, char y, unsigned char group);
bool __thiscall CAI__MoraleCheck(CAI_ *this, unsigned char a2);
void __thiscall CAI__SetGroupToGuard(CAI_ *this, char group);
bool __thiscall CAI__GroupNearTarget(CAI_ *this, unsigned char group, int dist);
unsigned int __thiscall CAI__GetPercentage(CAI_ *this, char a2, char strength);
void __thiscall CAI__DoRepairUnits(CAI_ *this, int a2, char group_1, char group_2);
bool __thiscall CAI__GroupAtFullHealth(CAI_ *this, char a2);
bool __thiscall CAI__CanSpendCash(CAI_ *this, char job, int amount);
void __thiscall CAI__GetInitialBuildingPositions(CAI_ *this);
void __thiscall CAI__MonitorBuildings(CAI_ *this);
void __thiscall CAI__RebuildBuildings(CAI_ *this);
void __thiscall CAI__PlaceBuiltBuilding(CAI_ *this);
void __thiscall CAI__PickNextBuildingToBuild(CAI_ *this);
bool __thiscall CAI__concrete_41F5C0(CAI_ *this);
char __thiscall CAI__DoStopStartStuff(CAI_ *this, char a2, unsigned char arg4, bool a4);
bool __thiscall CAI__GroupExists(CAI_ *this, char a2);
void __thiscall CAI__CommenceOperation(CAI_ *this, char group);
void __thiscall CAI__SetUnitToGuard(CAI_ *this, Unit *unit);
bool __thiscall CAI__AttackBestBuilding(CAI_ *this, char group, eSideType side, char x, char y);
void __thiscall CAI__AttackObject(CAI_ *this, Unit *unit, eSideType side_id, short index);
void __thiscall CAI__FindMostAppropriateTarget(CAI_ *this, Unit *unit, _WORD *index_ptr, eSideType *side_id_ptr);
bool __thiscall CAI__ShouldIBuildHarvester(CAI_ *this);
bool __thiscall CAI__ShouldIBuildCarryall(CAI_ *this);
bool __thiscall CAI__ShouldIBuildUnit(CAI_ *this, unsigned char unit_type);
bool __thiscall CAI__DoBuildCarryalls(CAI_ *this);
char __thiscall CAI__FindGroupForDelivery(CAI_ *this, char a2);
void __thiscall CAI__DoAttackApproachers(CAI_ *this);
char __thiscall CAI__GetUnitInBase(CAI_ *this, eSideType side_id, Unit **unit_ptr);
char __thiscall CAI__NumberOfGroupsDoingTask(CAI_ *this, eTaskType task);
bool __thiscall CAI__GetNearestHostileThing(CAI_ *this, int a2, _BYTE *a3, _BYTE *a4, _WORD *result_index, unsigned char *result_side_id);
bool __thiscall CAI__AttackBestUnit(CAI_ *this, char group, eSideType side_id, char x, char y);
void __thiscall CAI__GetAveragePositionOfGroup(CAI_ *this, char group, _BYTE *x_ptr, _BYTE *y_ptr);
void __thiscall CAI__GetEnemyBaseWaypoint(CAI_ *this, char group, unsigned char *a2, unsigned char *a3, unsigned char a4, unsigned char a5);
bool __thiscall CAI__NoHostileUnitsWithinRange(CAI_ *, char a1, char a2, int a3);
void __thiscall CAI__DoUnitFacings(CAI_ *this, int a2);
char __thiscall CAI__GetBestBuildingToBuild(CAI_ *this);
bool __thiscall CAI__FindRandomBuildingPosition(CAI_ *this, _BYTE *a2, _BYTE *a3, char a4, int a5);
bool __thiscall CAI__CanAIPlaceBuilding(CAI_ *this, unsigned char building_type, unsigned char x, unsigned char y);
char __thiscall CAI__CanAIPlaceConcrete(CAI_ *this, unsigned char a2, unsigned char x, unsigned char y);
void __thiscall CAI__DoDefendChecks(CAI_ *this);
void __thiscall CAI__MergeGroups(CAI_ *this, unsigned char group_1, char group_2);
int             GetUnitFromUnitDistanceSquared(Unit *unit1, Unit *unit2);
int             GetUnitFromTileDistanceSquared(Unit *unit, unsigned char x, unsigned char y);
bool            side_421860(eSideType side_id, unsigned short index);
bool            side_4218A0(eSideType side_id, unsigned short index);
bool __thiscall CAI__NeedBuilding(CAI_ *this, char building_group);
bool __thiscall CAI__FindNewPositonForBuilding(CAI_ *this, _BYTE *x_ptr, _BYTE *y_ptr, char building_type, char a5);
bool __thiscall CAI__ConcreteAlready(CAI_ *this, unsigned char x, unsigned char y);
bool __thiscall CAI__FindAlternativePlace(CAI_ *, unsigned char *a1, _BYTE *a2);
void __thiscall CAI__UpgradeBuildings(CAI_ *this);
void __thiscall CAI__BuyUnitsFromStarport(CAI_ *this);
char __thiscall CAI__ShouldIBuyUnit(CAI_ *this, unsigned char unit_type);
void __thiscall CAI__MonitorHarvesters(CAI_ *this);
void __thiscall CAI__DoMCVs(CAI_ *this);
char __thiscall CAI__GetDefendGroupId(CAI_ *this, char a2);
void __thiscall CAI__DoSpecialWeapons(CAI_ *this);
bool __thiscall CAI__ItemReady(CAI_ *this, char behavior, char *item);
Building *__thiscall CAI__GetBestTarget(CAI_ *this, eSideType side_id, char unit_behavior);
void __thiscall CAI__DoSaboteur(CAI_ *this, char activate_ai);
void __thiscall CAI__DoFremen(CAI_ *this, char a2);
bool            CheckIfProducedUnitCanArriveFromBuilding(int unit_type, int side_id);
char __thiscall CAI__DoOverrides(CAI_ *this);
bool __thiscall CAI__InIconList(CAI_ *this, unsigned char unit_type);
void __thiscall CAI__DealWithMCV(CAI_ *this, Unit *unit);
bool __thiscall CAI__CanIDeployMCVHere(CAI_ *this, int a2, int a3);
bool __thiscall CAI__KickUnitsOutofArea(CAI_ *this, unsigned char x1, unsigned char y1, unsigned char x2, unsigned char y2, Unit *a6);
bool __thiscall CAI__GetPlaceToMoveTo(CAI_ *, unsigned char a1, unsigned char a2, unsigned char a3, unsigned char a4, unsigned char a5, _BYTE *a6, _BYTE *a7);
bool __thiscall CAI__SendNearestUnit(CAI_ *this, char group, char x, char y, int a5);
bool __thiscall CAI__SendSomeUnitsToAttackBuilding(CAI_ *this, char group, int a3, int a4, short a5, char a6, unsigned char a7);
char __thiscall CAI__NoFriendlyUnits(CAI_ *this, unsigned char a2, unsigned char x, unsigned char y);
void __thiscall CAI__TakeOver(CAI_ *this);
void __thiscall CAI__ValidateTargetUnitOfGroup(CAI_ *this, unsigned char group_id);
int             return_10000();
void            AIDebugPrint(char *str);
void __thiscall CAI__DoSetGoBerserk(CAI_ *this);
// Others
void            BlitWhereTooltipWas(TImage *img);
void            BlitWhereMouseWas(TImage *img);
void            BlitMouse(TImage *img, bool blit);
void            BlitTooltip(TImage *img);
void            BlitBandBox(TImage *img);
void            BlitTiles(TImage *img);
void            BlitShroud(TImage *img);
void            DebugFillSomeRect(TImage *img);
void            DebugBlitTileGrid(TImage *img);
void            DebugBlitPath(TImage *img);
void            DebugBlitFlaggedTiles(TImage *img);
void            DebugPrintOnScreen(TImage *img);
void            BlitCredits(TImage *img, RECT *rect, unsigned int credits, int x, int y, unsigned char digit_width);
void            BlitPlayerCredits(TImage *img);
void            InitMessageData();
void            BlitMessages(TImage *img);
void            QueueMessage(const char *message, int type);
void            FreeMessageSlot();
void            BlitPowerbar(TImage *img);
void            BlitColourFadeIn(short fade, TImage *img, int draw_x, int draw_y, TImage *src_img);
void            BlitRadarScore(TImage *img);
void            BlitRadarHouseImage(TImage *img);
void            BlitRadar(TImage *img);
void            UpdateIconImage(TImage *icon_image, TImage *construction_image, unsigned short build_progress_prev, unsigned short build_progress);
void            BlitUIIcons(TImage *img, int strip_bld_scroll_pos, int strip_bld_scroll_pos_prev, int strip_unit_scroll_pos, int strip_unit_scroll_pos_prev, bool full_redraw);
void            BlitUIStarportIcons(TImage *img, unsigned char side_id);
void            BlitUIUpgradeIcons(TImage *img, unsigned int tech_lvl, char full_redraw);
void            BlitSidebarButtons(TImage *img);
void            BlitBuildingFoundation(TImage *img);
void            BlitBullets(TImage *img);
void            BlitCursorPuffAnimations(TImage *img);
void            BlitExplosions(TImage *img, char a2);
bool            HandleBuildingPlacement(eSideType side_id, int tile_bitfield, int tile_bitfield_solid, TImage *img);
bool            HandleConcretePlacement(int tile_bitfield1, int tile_bitfield2, TImage *img, char bool1);
void            GetOwnershipStatusOfCell(int x, int y, char side, _BYTE *flags);
void            BlitGame(TImage *img);
void            BlitObjects(TImage *img);
void            BlitFlyingUnits(TImage *img, char a2);
char            AddToDisplayList(int xpos, int ypos, int flags, TImage *base_image, TImage *barrel_image, TImage *anim_image, _DWORD *list_pos_ptr, DisplayListStruct **list_item_ptr, RECT *viewport_rect, char side_id, char is_selected, char health_bar_size, int health, int max_health, char object_type, Building *object_ptr);
void            InitLensData(int count);
void            SetLensImage(int x, int y, TImage *lpTIFrom, TImage *lpTITo);
void            BlitInfantryBehindObjects(TImage *img);
void            DebugFatal(char *caption, char *format, ...);
void            AbortGame();
void            ReportFileError(char *message, bool no_fail_message);
bool            DoesFileExist(char *filename);
void            GAME_SET_RES_PATH(char *filename);
FILE *          _OpenFile(char * filename, char *mode, char *path);
void            CloseFile(FILE *Stream);
size_t          _ReadFile(void *buffer, size_t size, size_t count, FILE *file);
size_t          _WriteFile(void *buffer, size_t size, size_t count, FILE *file);
int             SeekFile(FILE *file, int offset, int origin);

// Graphlib
void            BlitRectRGB(TImage *img, RECT *rect, int color);
void            BlitHorizontalLineRGB(TImage *img, int x, int y, int length, int color);
void            BlitBeveledRectRGB(TImage *img, RECT *rect, int fill, int hightlight, int shadow);
void            BlitFontChars(TImage *img, char *string, int x, int y, unsigned char font, int color1, int color2);
void            Graphlib__DrawRightAlignedText(int *image, char *text, int x, int y, bool bold_unk, int color_unk, int unk2);
void            Graphlib__DrawTextWithBlackShadow(TImage *image, char *text, int x, int y, int unk, int color_unk);
int             GetStringPixelWidth(const char *string, unsigned char font);
void            GL_DrawStringCentered1Color_FF(TImage *img, char *buffer, int xpos, int ypos, int widthsub, unsigned __int8 font, int color);
void            GL_DrawStringCentered1Color(TImage *img, char *string, int xpos, int ypos, int widthsub, unsigned char font, unsigned char font_palette_index);
char            GetFontHeight(unsigned char font);

void *          GetFontPaletteHandle(unsigned char a1);
void            Graphlib__LoadFontFile();
void            FreeTImage(TImage *img);
TImage *        CreateTImageWithTGA(char *name, int colormask, _DWORD img, int a4, int a5, int a6);
uint16_t        GetColor16bit(int colormask, int color);
TImage *        CreateSurfaceWithBMP(char *file, int bit_depth, int colormask, int x_offset, int y_offset, int width, int height, char use_palette, char a9, char a10);
int             BlitDirectDrawSurface(LPDIRECTDRAWSURFACE dsurf, int scalew, TImage *img, int y_offset);
void            BlitTImage(TImage *lpTITo, int toX, int toY, TImage *lpTIFrom, RECT *rFrom, bool trans, int a7);
void            BlitClipTImage1(TImage *lpTITo, int toX, int toY, TImage *lpTIFrom, RECT *rect, bool trans, int a7);
void            BlitClipTImage2(TImage *lpTITo, RECT *rect, int toX, int toY, TImage *lpTIFrom, bool trans, int a7);
void            ClearTImage(TImage *a1, int color, int unusable);
char            DrawLineClipTImage(TImage *to, RECT *clip, int x1, int y1, int x2, int y2, short colour);
void            DrawRectClipTImage(TImage *img, RECT *clip, int x1, int y1, int x2, int y2, short color);
TImage *        TImage_430D90_convert(TImage *img, short a2);
void            BlitTImage_Flags_2(TImage *img, int colormask, RECT *rect, int x, int y, TImage *lpTIFrom);
void            BlitTImage_Flags_2_1(TImage *img, int colormask, RECT *rect, int x, int y, TImage *lpTIFrom);
void            BlitTImage_1(TImage *lpTITo, int a2, RECT *rect, int x, int y, TImage *lpTIFrom);
void            ReduceWholePaletteByHalf(char *buffer, char *palette);
void            image_palette_4318F0(char *buffer, char *palette, unsigned char count);
void            image_palette_4319B0(char *a1, unsigned char *palette, unsigned char a3);
void            image_palette_431AA0(char *a1, unsigned char *palette);
void            image_palette_431B50(char *a1, unsigned char *palette);
char            GetColor8bit(unsigned char red, unsigned char green, unsigned char blue, unsigned char *palette, char bool1, char bool2, char bool3);
void            image_palette_431D50(FILE *file, int arg4, unsigned char *a3, char *palette, unsigned char *a5, char a6, char a7);
void            BlitFontChar(TImage *img1, int x, int y, TImage *img2, char color1, short color2);
void            BlitFontChar_0(TImage *dest, int x, int y, TImage *src, _WORD *pal);
char            BlitFontChar_1(TImage *img, int x, int y, TImage *img2, char color1, short colormask, char color2);
void            BlitTImageCopy(TImage *lpTITo, RECT *rect, int toX, int toY, TImage *lpTIFrom);
void            BlitClipTImageColoured(TImage *img, RECT *rect, int x1, int y1, TImage *img2, int);
void            BlitTImage_4(TImage *img1, int colormask, RECT *rect, int x, int y, TImage *img2, TImage *img3);
void            BlitTImage_Flags_4(TImage *img, int colormask, RECT *rect, int x, int y, TImage *img2);
void            BlitTImage_Flags_40(TImage *img, int colormask, RECT *rect, int x, int y, TImage *img2);
void            BlitTImage_Flag_80(TImage *img, int colormask, RECT *rect, int x, int y, TImage *img2);
void            BlitTImage_Flags_10(TImage *img, int colormask, RECT *rect, int x, int y, TImage *img2);
void            BlitTImage_Shadow(TImage *img1, RECT *rect, int x, int y, TImage *img2);
TImagePalette *__cdecl SharePalette(TImagePalette *a1);
void            BlitTImage_Flag_200(TImage *img, int colormask, RECT *rect, int x, int y, TImage *img2);
void            BlitTImage_11(TImage *img1, int colormask, RECT *rect, int x, int y, TImage *img2, TImage *img3);
void            AdjustPalette(_WORD *a1, unsigned int a2);
void            BlitTImage_12(TImage *img1, int colormask, RECT *rect, int x, int y, TImage *img2, TImage *img3, unsigned char a8);
// Other
char            IsBuildingWithBehaviorBuilt(unsigned char a1, BuildingBehaviorType a2);
int             GetDifficultyCostPercentage(eSideType side_id);
unsigned int    GetUnitBuildSpeedPercentage(unsigned char unit_type, unsigned char side_id);
unsigned int    GetBuildingBuildSpeedPercentage(unsigned char side_id);
unsigned int    GetUnitCost(int type, eSideType side);
unsigned int    GetBuildingCost(int building_type, int num_upgrades, eSideType side_id);
Building *      GetBuildingProducedUnitWillArriveFrom(unsigned char unit_type, unsigned char side_id, _BYTE *exit1x_ptr, _BYTE *exit1y_ptr, _BYTE *exit2x_ptr, _BYTE *exit2y_ptr, char check_exit_tile_is_free);
char            HandleSidebarButton(int idx, bool pressed_down);
bool            CanUnitBeBuilt(unsigned char side_id, unsigned char unitType, char bool1);
bool            CanSideUpgradeBuildingGroup(eSideType side_id, eBuildingGroupType building_group);
char            CheckIfMCVCanBeDeployedOn(int xpos, int ypos);
char            MoreProductionBuildingsOfSameGroupExist(int buildingtype);
char            IsAnyStarportUnitPicked(unsigned char side_id);
int             GetRandomValue(char *, int);
void            DoCash();
void            SetUnitGroup(char group_id);
void            SetBuildingState17andFlags20000(Building *a1);
void            SetBuildingAsPrimary(eSideType side_id, int building_index);
void            SetMouseCursor(int cursor);
// Map
int             RevealMap();
void            Map__PlayerDefeated(uint8_t sideId);

void            LoadMapData(const CHAR *ArgList, char a2);
void            UpdateShroudInRegion(RECT *rect, unsigned char width, unsigned char height);
bool            FindNearestActiveThumper(unsigned char blockfromx, unsigned char blockfromy, _BYTE *targetx, _BYTE *targety);
bool            FindSandwormsTarget(unsigned char from_x, unsigned char from_y, unsigned char *target_x_ptr, unsigned char *target_y_ptr);
char            GetSpiceTileToHarvest(Unit *unit, eSideType side, _BYTE *x, _BYTE *y);
bool            spice_44D970(unsigned char *x, unsigned char *y);
unsigned int    FindFreeSpotForInfantry(TileFlags tile_flags);
void            GetBuildingOnConcreteCount(char side_id, unsigned char building_type, unsigned char x, unsigned char y, unsigned int *buildTileCount1, unsigned int *concreteTileCount1);
void            AddBuildingTileDataAndRadar(eSideType side_id, unsigned char building_type, unsigned char x, unsigned char y);
void            RemoveBuildingStuff(int building_type, int x, int y, eSideType side_id);
void            RemoveBuildingTileDataAndRadar(unsigned char building_type, unsigned char x, unsigned char y);
void            RemoveUnitTileData(Unit *a1);
void            RevealTilesSeenByBuilding(unsigned char building_type, unsigned char xpos, unsigned char ypos);
void            RevealCircle(int x, int y, int size);
bool            TileHasSpice(int x, int y);
bool            CoordinatesInsideMapArea(int x, int y);
char            TileHasWall(int x, int y);
char            ResolveWall(int x, int y);
void            UpdateWallFrameOnAdjacentBuildings(int x, int y);
void            InitCrates();
char            GetFreeCrateIndex();
void            PlaceCrate(int x, int y, int timing, eCrateType type, eCrateImage image, int respawn_count);
eCrateType      CheckCrateAt(int x, int y, char *crate_index);
eCrateType      GetCrateFromMap(int x, int y);
void            UpdateSpiceInRegion(RECT *a1);
void            SpiceMound(unsigned char xpos, unsigned char ypos, int range);
void            RecycleCrate(unsigned char index);
void            AddSkirt(unsigned char x, unsigned char y, unsigned char building_type);
void            RemoveSkirt(unsigned char x, unsigned char y, unsigned char building_type);
int             GetMapVisState();
// Memory
void *          Alloc(size_t size, char *debugString);
void            Free(LPVOID pointer);
// Mission

void            Mission__CheckEvents();
void            ReadVariables();

// Model
bool            EvaluateIfBuildingsOrUnitsExistForSide(eSideType side_id, char buildings_or_units);
bool            checksides_4553E0(eSideType a1, eSideType a2);
void            UncloakRemainingStealthUnit();
void            ModelBuildUnitPick(eSideType side_id, unsigned short unit_type);
void            ModelBuildUnitCancel(eSideType side, unsigned short a2);
index           ModelAddUnit(unsigned char side, unsigned char type, unsigned char add_at_x, unsigned char add_at_y, unsigned char move_to_x, unsigned char move_to_y, int pixel_offset_x, int pixel_offset_y);
int             ModelBuildBuildingPick(unsigned char a1, unsigned short buildingType);
void            ModelBuildBuildingCancel(eSideType side_id, unsigned short building_type);
void            ModelAddConcrete(eSideType side_id, char building_type, unsigned char xpos, int ypos, int a5, int tilebitmask);
signed short    ModelAddBuilding(eSideType side_id, char building_type, unsigned char x, unsigned char y, int initialsetup, bool captured, bool captured2);
signed short    ModelAddBullet(unsigned char side_id, unsigned char bulletype, int a3, short firer, unsigned short source_x, unsigned short source_y, unsigned short target_x, unsigned short target_y, short homing_index, char homing_side);
void            AddCursorPuffAnimationToQueue(int x, int y);
signed short    ModelAddExplosion(unsigned char side_id, unsigned char explosionType, unsigned short x, unsigned short y, int z, int extraFlags, char a7, int a8, int a9);
void            ModelBuildingSell(eSideType side_id, unsigned short objIndex);
void            ModelBuildingRepair(eSideType side, unsigned short objIndex);
void            ModelStarportPick(eSideType side_id, unsigned short objIndex);
void            ModelStarportUnpick(eSideType side_id, unsigned short objIndex);
void            ModelStarportPurchase(eSideType side_id);
void            ModelStarportCancel(eSideType side_id);
void            ModelUpgradePick(eSideType side_id, eBuildingGroupType buildingGroupType);
void            ModelUpgradeCancel(eSideType side_id, unsigned short building_type);
void            MoveUnitInRandomDirection(eSideType side, unsigned short objIndex);
void            StopUnit(unsigned char side_id, unsigned short unit_index);
void            StopBuilding(unsigned char a1, unsigned short objIndex);
char            CheckBuildingCanBePlacedAt(unsigned char building_type, unsigned char x, unsigned char y);
void            ProcessOrder(OrderEntry *order);
void            ModelUpdates();
void            GenerateUnitMoveOrder(char side_id, unsigned char x, unsigned char y);
void            GenerateDockWithRefineryOrder(char side_id, short refinery_index);
void            GenerateRepairSelectedUnitsOrder(char side_id, short repair_pad_index);
void            GenerateRepairSingleUnitOrder(char side_id, short unit_index);
void            GenerateUnitAttackUnitOrder(eSideType side_id, eSideType target_side_id, short target_unit_index);
void            GenerateUnitAttackBuildingOrder(char side_id, char target_side_id, short target_building_index);
void            GenerateUnitAttackTileOrder(char side_id, short x, short y);
void            GenerateUnitGuardOrder(char side_id);
void            GenerateUnitScatterOrder(char side_id);
void            GenerateUnitRetreatOrder(char side_id, unsigned char x, unsigned char y);
void            GenerateAllyOrder(unsigned char side_id);
void            GenerateStopOrder(char side_id);
void            GenerateBuildingAttackUnitOrder(eSideType attacker_side_id, eSideType target_side_id, short target_unit_index);
void            GenerateBuildingAttackBuildingOrder(char side_id, char target_side_id, short target_building_index);
void            GenerateBuildingSetPrimaryOrder(char side_id);
void            GenerateBuildBuildingPickOrder(char side_id, char building_type);
void            GenerateBuildBuildingCancelOrder(char side_id, char building_type);
void            GenerateBuildPlaceBuildingOrder(char side_id, char building_type, char x, char y);
void            GenerateBuildUnitPickOrder(char side_id, char unit_type);
void            GenerateBuildUnitCancelOrder(char side_id, char unit_type);
void            GenerateBuildingRepairOrder(char side_id, short building_index);
void            GenerateBuildingSellOrder(char side_id, short building_index);
void            GenerateStarportPickOrder(eSideType side_id, char unit_type);
void            GenerateStarportUnpickOrder(char side_id, char unit_type);
void            GenerateStarportPurchaseOrder(char side_id);
void            GenerateStarportCancelOrder(char side_id);
void            GenerateUpgradePickOrder(char side_id, eBuildingGroupType building_group);
void            GenerateUpgradeCancelOrder(char side_id, char building_group);
void            GenerateUnitDeployOrder(char side_id, short unit_index);
void            GenerateSpecialWeaponOrder(char side_id, char unit_behavior, char x, char y);
void            Model__ResetVars();
void            Orderdata_add(Orderdata *a1);
void            UpdateParticles(unsigned short x, unsigned short y);
bool            CanUnitUseSquare(dwXYStruct x, Unit *unit, eSideType side_id, char route_mode);
dwXYStruct      GetNextSquareInDirection(int x, int y, char facing);
char            GetFreeAdjacentTile(int x, int y, Unit *unit, int side_id, dwXYStruct *result_point, char ArgList);
char            GetFacing(int x1, int y1, int x2, int y2);
char            GetFacing_and_252(int x1, int y1, int x2, int y2);
// Setup
TImage *        SetTImageToResource(ResourceInfo *resource);
void            LoadDataResourceFile(char *filename);
void            Setup__LoadUIBBFile();

void            GetColourTables();
void            SetPixelOnRadar8(unsigned char x, unsigned char y, char color);
void            SetPixelOnRadar16(unsigned char x, unsigned char y, short color);
void            SetupRadarMap();
void            LoadTileset(char *tileset_name);
void            ReadDataTypes();

void            ReadSmokeData();
void            ReadArmour();
void            ReadSpeed();
// CSide
void __thiscall CSide__Init(CSide *this, unsigned char side_id, char house_id);
void __thiscall CSide__InitCash(CSide *this);
void *__thiscall CSide__GetNextFreeObject(CSide *this);
void __thiscall CSide__SetupObject(CSide *this, Unit *a1, eObjectType a2);
void __thiscall CSide__RemoveObject(CSide *this, Unit *obj);
void __thiscall CSide__UpdateBuildingAndUnitIconsAndBaseBoundaries(CSide *side);
char __thiscall CSide__MyVersionOfBuilding(CSide *this, char building_type, bool bool1);
uint8_t __thiscall CSide__MyVersionOfUnit(CSide *this, char unit, bool bool1);
int __thiscall CSide__ResetBuildingAndUnitIcons(CSide *this);
int __thiscall CSide__AddBuildingIcon(CSide *this, unsigned char icon);
int __thiscall CSide__AddUnitIcon(CSide *this, unsigned char a2);
char __thiscall CSide__SpendMoneyIfSufficient(CSide *this, int cost, char *source);
char __thiscall CSide__AddSpice(CSide *this, int spice);
void __thiscall CSide__AddCash(CSide *this, int a2);
void __thiscall CSide__UpdateCashDrip(CSide *this);
void __thiscall CSide__CalculatePower(CSide *this);
void __thiscall CSide__DeselectAllUnits(CSide *this);
void __thiscall CSide__DeselectAllBuildings(CSide *this);
char __thiscall CSide__SelectUnitsByGroupId(CSide *this, char group_id, char deselect_others);
void __thiscall CSide__CenterViewportOnFirstUnitFromGroupId(CSide *this, char group_id, int *viewport_x_ptr, int *viewport_y_ptr);
int8_t __thiscall CSide__GetQueuePos(CSide *this, Unit *unit);
bool __thiscall CSide__AddToQueue(CSide *this, Unit *unit, short unit_index, unsigned char queue_pos, char a5, int state);
int8_t __thiscall CSide__46CE00(CSide *this, int a2);
int8_t __thiscall CSide__46CE70(CSide *this, int a1, unsigned char a3);
int *__thiscall CSide__46CF10_HKEY_BattleFieldPos(CSide *this, int *x, int *y, char a4);
void __thiscall CSide__ProcessPickupQueue(CSide *this);
Unit *          ChangeUnitOwner(eSideType source_side_id, eSideType target_side_id, short source_unit_index, char bool1);
char            CaptureBuilding(eSideType source_side_id, eSideType target_side_id, short source_building_index);
void __thiscall CSide__FindOtherPrimaryBuilding(CSide *this, short building_type, short removed_building_index);
void __thiscall CSide__UpdateStarportStockAndCosts(CSide *this);
void __thiscall CSide__ProcessDeliveries(CSide *a1);
char __thiscall CSide__FindBestBasePosition(CSide *this, _BYTE *x, _BYTE *y);
void __thiscall CSide__BlowupAll_surrender(CSide *side);
int16_t         FindFirstBuildingByGroup(eBuildingGroupType building_group, unsigned char side_id, short skip_building_index);
void __thiscall CSide__InitStarportAndUpgradeIcons(CSide *this);
void __thiscall CSide__LetAITakeOver(CSide *this);
void            GenerateSurrenderOrder(bool unknown);
char __thiscall CSide__ReturnMoneyFromStarportOrder(CSide *this);
void __thiscall CSide__ResetStarportOrderCost(CSide *this);
void __thiscall CSide__ResetEnemyForSide(CSide *this, char a2);
// Sound
void            LoadSoundEffects();
WaveDataStruct *FindSoundEffectByFilename(char *filename);
size_t          LoadSoundEffect(WaveDataStruct *data, void *buffer);
void __thiscall ISampleManager__Init(ISampleManager *this, int handle_count, int a3);
void __thiscall ISampleManager__Allocate(ISampleManager *this);
void __thiscall ISampleManager__Deallocate(ISampleManager *this);
char __thiscall ISampleManager__LoadSampleCache(ISampleManager *this, int sound_id, int cache_id);
int __thiscall  ISampleManager__HandleCache(ISampleManager *this, int sound_id, int a2);
void __thiscall ISampleManager__PlaySample(ISampleManager *this, HSAMPLE sample, int handle_id, int sound_id, unsigned short loop_count, int pan, int volume);
short __thiscall ISampleManager__PlaySample_0(ISampleManager *this, int a1, int pan, unsigned int volume, unsigned int a4, unsigned int a5, int a6);
void __thiscall ISampleManager__setsamplevals(ISampleManager *this, int handle_id, HSAMPLE sample, int pan, int volume);
void __thiscall ISampleManager__SetSampleData(ISampleManager *this, int handle_id, int pan, int volume, int position, int rate, int a7, int a8);
void __thiscall ISampleManager__Deinit(ISampleManager *this);
void __thiscall ISampleManager__EndSamples(ISampleManager *this);
void __thiscall ISampleManager__EndSample(ISampleManager *this, int handle_id);
void            InitSampleManager();
void            DeinitSampleManager();
char            IsSoundPlaying(int sound_id);
void            PlaySoundAt(int id, unsigned char xpos, unsigned char ypos);
void            audio_priority_init_46F6A0();
bool            audio_priority_46F6C0(int a1);
char            audio_46F6E0();
char            is_audio_priority_46F700(int table_id, int priority);
char            audio_priority_46F770(int table_id, int priority);
bool            getqueuedsoundid(_DWORD *id);
void            QueueAudioToPlay(int id, char state, int time, int priority);
void            PlayMentatSound(int at_table, int or_table, int hark_table, char state, int time, int priority);
void            init_audio();
int             CopySample();
void            SoundLoop();
int __thiscall  ISampleManager__CopyStreamSample(ISampleManager *this, FILE *file, void *src, void *dest, int size);
bool __thiscall ISampleManager__InitStream(ISampleManager *this, char *filename);
void __thiscall ISampleManager__StreamLoop(ISampleManager *this);
void __thiscall ISampleManager__CloseStream(ISampleManager *this);
void __thiscall ISampleManager__SetStreamVolume(ISampleManager *this, int volume);
void            OpenAudioStream(char *filename);
void            CloseAudioStream();
// CUIManager
void __thiscall CUIManager__ReplaceWithOne_470E60(CUIManager *this, char *name, TImage *image);
void            CUIManager__JumpToMenu(char *menu);
unsigned int __thiscall CUIManager__invoke_473840(CUIManager *this, int a2, const char *a3, const char *a4);
void __thiscall CUIManager__LoadMission(CUIManager * cUIManagerObject, char *map);
void            CUIManager__LoadDune2000Cfg();
void            CUIManager__SaveDune2000Cfg();
void __thiscall CUIManager__StartGame(CUIManager * cUIManagerObject);

void            CUIManager__CreateWigNet();
void            CUIManager__GetCD(char *arg);
// Data
int             GetTextID(char *String1);
char *          GetTextString(int stringId, bool showError);
int             GetSoundTableID(const char *key);
char *          GetSampleFilename(int id);
// Other
char            CheckForCD(CMovie *uiobj, char set_state_to_5);
void            GetNextSquare(Unit *unit, eSideType side, char flags);
bool            TurnUnitInDirection(Unit *unit, unsigned char target_facing);
void            TurnUnitBarrelInDirection(Unit *unit, char facing);
void            TurnBuildingTurret(Building *building, unsigned char taget_facing);
void            SetUnitAnimationType(Unit *unit, signed int anim_type);
void            AnimateInfantryUnit(Unit *unit);
void            Unit_movement_494210(Unit *unit);
char            MoveUnit(Unit *unit, eSideType side, short index);
char            HandleDeathHand(Unit *unit, eSideType side_id, short myIndex);
char            Unit_movement_bullet_494FD0(Unit *unit, unsigned char side_id, unsigned short myIndex, bool speed_bool);
bool            UnitSetSpeed(Unit *a1, int a2);
char            TurnUnit(unsigned char face_what, Unit *unit);
char            MoveUnitSimple(Unit *a3, int a4, char arg8, char argC);
void            UnitShootTarget(Unit *unit, eSideType side, unsigned short index, int x, int y, eSideType enemySideId, short enemyIndex, char a8);
void            BuildingShootTarget(Building *building, eSideType side, unsigned short index, int x, int y, eSideType e_side, unsigned short e_index, int arg1C);
char            UnitAttack(Unit *unit, eSideType side, unsigned short index, eSideType *e_side, unsigned short *e_index);
char            BuildingAttack(Building *bld, eSideType side_id, int a3, unsigned char *a4, _WORD *a5);
char            UnitAttackUnit(Unit *unit, eSideType side, short target);
char            UnitAttackBuilding(Unit *unit, eSideType side, short index);
char            UnitAttackTile(Unit *unit, eSideType side, short index);
char            BuildingAttackTile(Building *building, eSideType side_id, unsigned short building_index);
bool            CheckDistance(unsigned short x1, unsigned short y1, unsigned short x2, unsigned short y2, unsigned short distance);
char            CanBuildingAttackTile(Building *building, char x, char y, char a4);
bool            CanUnitAttackTile(Unit *unit, int a2, int a3, int a4);
int             GetBuildingInRange(int a1, int a2, Building *building, char *a4, char *a5);
char            IsBuildingInRange(Building *a5, Building *a3, int *a4, int *argC);
char            IsBuildingInRange_0(Building *a1, Building *a2);
bool            CanUnitAttackBuilding(Unit *unit, Building *building, int *tile_x, int *tile_y);
char            BuildingAttackUnit(Building *building, unsigned char side_id, unsigned short building_index);
char            BuildingAttackBuilding(Building *building, unsigned char side_id, unsigned short building_index);
void            ReleaseInfantryFromBuilding(Building *building, eSideType side_id);
bool            GetRandomAdjacentTile(unsigned char *x_ptr, unsigned char *y_ptr);
bool            KickUnitsOutOfTile(Unit *unit, eSideType a2, int x, int y);
char            UpdateUnit(Unit *arg0, eSideType side_id, short myIndex);
bool            UpdateBuilding(Building *bld, int side_id, short building_index);
char            UpdateBullet(Bullet *bul, eSideType side_id);
void            DestroyBuilding(int side, int objIndex, char a3);
void            DestroyUnit(eSideType side, short index);
void            ClosestBuildingTile(Building *building, int xpos, int ypos, int *result_x, int *result_y);
char            UnitTileOccupiedByBuilding(Unit *unit);
char            DamageTiles(unsigned int xpos, unsigned int ypos, unsigned int zpos, unsigned char bulletType, unsigned char firer_side_id, short firer_index, char deviator);
bool            UpdateExplosion(Explosion *arg0, eSideType a1);
bool            UnitAdjustState(Unit *unit, eUnitState state);
bool            SetBuildingState(Building *bld, eBuildingState state);
bool            Unit_49E140(Unit *unit);
int             facing_49E160(int x, int y);
char            tile_driveon_49E290(eSideType side, unsigned char *x, unsigned char *y);
char            UnitDeliver(Unit *unit, int side_id);
char            GetFlyingUnitSpawnPositionAndFacing(_WORD *x, _WORD *y, char offset);
void            LaunchOrnithopters(unsigned char side_id, int xoff, int yoff, char target_x, char target_y);
void            LaunchDeathHand(eSideType side, char target_x, char target_y);
char            NewBestBullet(char primary_weapon, char type, unsigned int check, eSideType side, unsigned short enemyIndex, char armormode);
bool            PickupCrate(Unit *unit, unsigned char side_id);
void            MakeUnitsStealthInRange(unsigned char x, unsigned char y, eSideType side);
void            PlayUnitResponse(char a1);
void            SetUnitToFlicker(Unit *unit);
void            SetBuildingToFlicker(Building *bld);
char            UnmarkTileWithFlyingUnit(unsigned char x, unsigned char y);
char            MarkTileWithFlyingUnit(unsigned char x, unsigned char y);
int             GetSpeed(Unit *a1);
bool            CanUnitAcceptOrders(Unit *unit, int allow_awaiting_pickup_state);
int             RevealTilesSeenByBuildingsAndUnits(eSideType side);
char            UnitCloakStart(Unit *unit);
char            UnitUncloakStart(Unit *unit);
bool            UnitIsCloaked(Unit *unit);
void            UnitHandleCloaking(Unit *unit, eSideType side);
bool            ObjectsAbleToRevealStealthUnitsAreNearby(unsigned char x, unsigned char y, eSideType side, unsigned char radius);
void            NeutralBecomeHostile(eSideType side1, eSideType side2);
void            CrushUnit(Unit *unit, int side_id, int myIndex, int crusher_side, short crusher_index);
char            TryCrushUnit(Unit *unit, int side_id, int myIndex);
char            CanDeviatedUnitRevert(Unit *unit);


CSide *         GetSide(int sideId);
Unit *          GetUnit(eSideType side, index objIndex);
Building *      GetBuilding(eSideType side, index objIndex);
char            map_4A47F0(unsigned int x, unsigned int y, Building *bld, int *tile_x_ptr, int *tile_y_ptr);
char            EnemyUnitInRange(int x, int y, eSideType side_id, int a4, int *targ_x_ptr, int *targ_y_ptr, _BYTE *targ_side_id_ptr, short *targ_index_ptr, char prim_bullet, signed char sec_bullet, char a11, char a12, char a13);
char            EnemyBuildingInRange(int x, int y, eSideType side_id, _DWORD *targ_x_ptr, _DWORD *targ_y_ptr, char *targ_side_id_ptr, short *targ_index_ptr, char bullet1, char bullet2, bool isai);
bool            UnitOccupiesTile(Unit *unit, char x, char y);
Unit *          GetUnitOnTile(unsigned int x, unsigned int y, eSideType *side_id, _WORD *index, bool exclude_cloaked);
Unit *          GetNextUnitOnTile(unsigned int x, unsigned int y, unsigned int side, _WORD *unit_index);
bool            BuildingOccupiesTile(Building *building, unsigned char x, unsigned char y);
bool            GetBuildingOnTile_0(int x, int y, Building **building_ptr, eSideType *side_id, _WORD *index);
bool            GetBuildingOnTile_1(int x, int y, eSideType *side_id_ptr, int a3);
void            DeselectAllForAllSides();
char            IsAnyUnitSelected();
char            IsAnyUnitWithBehaviorSelected(UnitBehaviorType behavior);
char            IsAnyBuildingSelected();
Building *      GetSelectedBuildingWithBarrel();
char            IsAnyArmedUnitSelected();
char            IsAnyArmedUnitSelectedExceptThis(Unit *a1);
char            IsAnyVehicleSelected();
char            IsAnyInfantrySelected();
char            AllSelectedUnitsHaveBehavior(UnitBehaviorType behavior);
char            IsAnyCrusherSelected();
void            SelectUnit(unsigned char side_id, unsigned short unit_index, bool toggle_selection);
void            SelectBuilding(eSideType side_id, unsigned short objIndex);
bool            SelectAllUnitsInArea(int min_x, int min_y, int max_x, int max_y);
bool            CenterViewportOnSelectedUnits(eSideType side, int *x, int *y);
bool            CenterViewportOnSelectedBuildings(eSideType side, int *x, int *y);
void            SelectNextUnit();
int16_t         GetRefineryIndex(eSideType side_id);
Building *      GetNearestBuildingWithBehavior(unsigned char x, unsigned char y, eSideType side_id, BuildingBehaviorType behavior, _BYTE *exit_x1, _BYTE *exit_y1);
bool            GetNearestFreeTileForUnit(unsigned char *x, unsigned char *y, unsigned char a3);
void            cinit();
int             _filelength(int FileHandle);
int             __fileno(FILE *Stream);
