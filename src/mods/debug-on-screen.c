#include "macros/patch.h"
#include "dune2000.h"
#include "patch.h"
#include "../event-system/event-core.h"

int ai_side_to_debug = 8;
int debug_object_type = 0;
int debug_object_side_id = 0;
int debug_object_index = 0;
unsigned int debug_object_ticks = 0;

#define TOP_YPOS_OBJECT 64
#define TOP_YPOS_BULLET 256
#define TOP_YPOS_GAMEDATA 384

#define DEBUGCOLUMN(field, name, width, color) if (i == 0) {BlitFontChars(img, name, left, top+32, 0, _debugcolorGreen, -1);} sprintf(buffer, "%d", g->field); BlitFontChars(img, buffer, left, top+48 + i * 16, 0, color, -1); left += width;

void AIDebugPrintOnScreen(TImage *img, int side_id)
{
  CAI_ *ai = &_gAIArray[side_id];
  char buffer[200] = {0};
  int color;
  int left;
  int top = TOP_YPOS_GAMEDATA;
  // Print basic data
  sprintf(buffer, "AI %d", side_id);
  BlitFontChars(img, buffer, 8, top, 0, _debugcolorGreen, -1);
  sprintf(buffer, "Attack building delay: %d", ai->__AttackBuildingDelay);
  BlitFontChars(img, buffer, 40, top, 0, _debugcolorGreen, -1);
  sprintf(buffer, "Unit build delay: %d", ai->__BuildDelay_1D28);
  BlitFontChars(img, buffer, 200, top, 0, _debugcolorGreen, -1);
  sprintf(buffer, "Target side: %d", ai->c_field_2_BestTargetSide);
  BlitFontChars(img, buffer, 320, top, 0, _debugcolorGreen, -1);
  // Print building to build
  if (ai->__BuildingToBuildActive)
  {
    sprintf(buffer, "Building to build: %s   X: %d Y: %d concrete: %d wait: %d", _templates_BuildingNameList[(int)ai->__BuildingToBuildType], ai->__BuildingTobuildX, ai->__BuildingToBuildY, ai->__BuildingTobuildConcreteNeededBitfield, ai->__BuildingToBuildWaitingForFreeSpaceCount);
    BlitFontChars(img, buffer, 8, top+16, 0, _debugcolorGreen, -1);
  }
  // Print AI groups
  sprintf(buffer, "Groups");
  BlitFontChars(img, buffer, 8, top+32, 0, _debugcolorGreen, -1);
  int last_used_group = 9;
  for (int i = last_used_group + 1; i < 32; i++)
    if (ai->__AIGroups[i].__NotFree_26)
      last_used_group = i;
  for (int i = 0; i <= last_used_group; i++)
  {
    AIGroup *g = &ai->__AIGroups[i];
    color = g->__NotFree_26?_debugcolorGreen:_debugcolorBlue;
    sprintf(buffer, "Group %d", i);
    BlitFontChars(img, buffer, 8, top+48 + i * 16, 0, color, -1);
    left = 64;
    DEBUGCOLUMN(__NotFree_26,               "used",   32, color);
    DEBUGCOLUMN(Task_1C,                    "task",   32, color);
    DEBUGCOLUMN(__side,                     "side",   32, color);
    DEBUGCOLUMN(w_field_2_index,            "idx",    32, color);
    DEBUGCOLUMN(c_field_24_x,               "x",      32, color);
    DEBUGCOLUMN(c_field_25_y,               "y",      32, color);
    DEBUGCOLUMN(c_field_1D_delivery_index,  "deliv",  32, color);
    DEBUGCOLUMN(dw_field_20__flags,         "flags",  32, color);
    DEBUGCOLUMN(dw_field_4,                 "4",      32, color);
    DEBUGCOLUMN(dw_field_8_worthamount,     "8",      48, color);
    DEBUGCOLUMN(dw_field_C_morale_strength, "stren",  48, color);
    DEBUGCOLUMN(dw_field_10_morale_strength,"stren2", 48, color);
    DEBUGCOLUMN(dw_field_14,                "14",     32, color);
    DEBUGCOLUMN(dw_field_18_counter,        "cntr",   32, color);
  }
}

#ifdef AI_DEBUG_ENABLED
// Bypass check for DebugPrintAllowed variable
CLEAR(0x00423837, 0x90, 0x00423839);
// Replace call by custom function for writing log into file
CALL(0x00423840, _AIDebugLogToFile);

void AIDebugLogToFile(char *s)
{
  static FILE *f = NULL;
  if (!f)
    f = fopen("ai_debug.txt", "w");
  fprintf(f, "%d: %s", gGameTicks, s);
}
#endif

#define DEBUGFIELD(field, name, row, col) sprintf(buffer, "%s: %d", name, obj->field); BlitFontChars(img, buffer, col*16*6+8, row*16+top+16, 0, _debugcolorGreen, -1);
#define DEBUGFIELDF(field, name, row, col) sprintf(buffer, "%s: %.3f", name, obj->field); BlitFontChars(img, buffer, col*16*6+8, row*16+top+16, 0, _debugcolorGreen, -1);


void BulletDebugPrintOnScreen(TImage *img, int side_id, int index)
{
  int top = TOP_YPOS_BULLET;
  Bullet *obj = (Bullet *)&GetSide(side_id)->__ObjectArray[index];
  if (!obj)
    return;
  char buffer[128] = {0};
  sprintf(buffer, "Bullet %d (%p) Type %d Flags: ", index, obj, obj->Type);
  int l = strlen(buffer);
  memset(&buffer[l], ' ', 43);
  for (int i = 0; i < 32; i++)
    buffer[l + i + (i / 8)] = ((obj->Flags >> i & 1)?'X':'o');
  BlitFontChars(img, buffer, 8, top, 0, _debugcolorGreen, -1);

  DEBUGFIELDF(__PosX / 65536.0,           "PosX",               0, 0);
  DEBUGFIELDF(__PosY / 65536.0,           "PosY",               1, 0);
  DEBUGFIELDF(__PosZHeight / 65536.0,     "PosZ",               0, 1);
  DEBUGFIELDF(__Speed / 4096.0,           "Speed",              1, 1);
  DEBUGFIELDF(__SpeedX / 4096.0,          "SpeedX",             0, 2);
  DEBUGFIELDF(__SpeedY / 4096.0,          "SpeedY",             1, 2);
  DEBUGFIELD(__TargetXpos,                "TargetX",            0, 3);
  DEBUGFIELD(__TargetYpos,                "TargetY",            1, 3);
  DEBUGFIELDF(RailgunStepX,               "RgStepX",            0, 4);
  DEBUGFIELDF(RailgunStepY,               "RgStepY",            1, 4);
  DEBUGFIELD(RailgunAnimationFrame,       "RgAnimFrame",        0, 5);
  DEBUGFIELD(RailgunAnimationDelay,       "RgAnimDelay",        1, 5);

  DEBUGFIELD(Tag,                         "Tag",                2, 0);
  DEBUGFIELD(__FirerIndex,                "FirerIdx",           3, 0);
  DEBUGFIELD(__HomingSideId,              "HomingSide",         2, 1);
  DEBUGFIELD(__HomingIndex,               "HomingIdx",          3, 1);
  DEBUGFIELD(__MoveSteps,                 "MoveSteps",          2, 2);
  DEBUGFIELDF(__FallingSpeed / 4096.0,    "FallSpd",            3, 2);
  DEBUGFIELD(__AnimationFrame,            "AnimFrame",          2, 3);
  DEBUGFIELD(__Delay,                     "Delay",              3, 3);
  DEBUGFIELD(c_field_45,                  "Field45",            2, 4);
  DEBUGFIELD(c_field_46,                  "Field46",            3, 4);
  DEBUGFIELD(RailgunRepeatCount,          "RgRepeatCnt",        2, 5);
  DEBUGFIELD(RailgunNumSteps,             "RgNumSteps",         3, 5);

  DEBUGFIELD(custom_byte_1,               "CustB1",             4, 0);
  DEBUGFIELD(custom_byte_2,               "CustB2",             5, 0);
  DEBUGFIELD(custom_byte_3,               "CustB3",             4, 1);
  DEBUGFIELD(custom_byte_4,               "CustB4",             5, 1);
  DEBUGFIELD(custom_word_1,               "CustW1",             4, 2);
  DEBUGFIELD(custom_word_2,               "CustW2",             5, 2);
  DEBUGFIELD(custom_dword_1,              "CustD1",             4, 3);
  DEBUGFIELD(custom_dword_2,              "CustD2",             5, 3);
  DEBUGFIELD(custom_dword_3,              "CustD3",             4, 4);
  DEBUGFIELD(custom_dword_4,              "CustD4",             5, 4);
}

void UnitDebugPrintOnScreen(TImage *img, int side_id, int index)
{
  int top = TOP_YPOS_OBJECT;
  Unit *obj = GetUnit(side_id, index);
  if (!obj)
    return;
  char buffer[128] = {0};
  sprintf(buffer, "Unit %d (%p) Type %d HP %d State %d Flags: ", index, obj, obj->Type, obj->Health, obj->State);
  int l = strlen(buffer);
  memset(&buffer[l], ' ', 43);
  for (int i = 0; i < 32; i++)
    buffer[l + i + (i / 8)] = ((obj->Flags >> i & 1)?'X':'o');
  BlitFontChars(img, buffer, 8, top, 0, _debugcolorGreen, -1);

  DEBUGFIELD(BlockFromX,                  "BlockFromX",         0, 0);
  DEBUGFIELD(BlockFromY,                  "BlockFromY",         1, 0);
  DEBUGFIELD(BlockToX,                    "BlockToX",           0, 1);
  DEBUGFIELD(BlockToY,                    "BlockToY",           1, 1);
  DEBUGFIELD(__pos_stepsmax,              "pos_stepsmax",       0, 2);
  DEBUGFIELD(pos_steps,                   "pos_steps",          1, 2);
  DEBUGFIELD(__CellspotFrom,              "CellspotFrom",       0, 3);
  DEBUGFIELD(__CellspotTo,                "CellspotTo",         1, 3);
  DEBUGFIELD(TargetX,                     "TargetX",            0, 4);
  DEBUGFIELD(TargetY,                     "TargetY",            1, 4);
  DEBUGFIELD(__RememberPosX,              "RememberX",          0, 5);
  DEBUGFIELD(__RememberPosY,              "RememberY",          1, 5);

  DEBUGFIELDF(__PosX / 65536.0,           "PosX",               2, 0);
  DEBUGFIELDF(__PosY / 65536.0,           "PosY",               3, 0);
  DEBUGFIELDF(__posx2 / 65536.0,          "PosX2",              2, 1);
  DEBUGFIELDF(__posy2 / 65536.0,          "PosY2",              3, 1);
  DEBUGFIELDF(__PosZHeight / 65536.0,     "PosZ",               2, 2);
  DEBUGFIELDF(Speed / 4096.0,             "Speed",              3, 2);
  DEBUGFIELD(__RouteSteps,                "RouteSteps",         2, 3);
  DEBUGFIELD(__RouteTotalSteps,           "RtTotalSteps",       3, 3);
  DEBUGFIELD(RouteMode,                   "RouteMode",          2, 4);
  DEBUGFIELD(__RouteRetryDelayCounter,    "RtRetryDelay",       3, 4);
  DEBUGFIELD(RB_c_field_7A,               "RouteBlocked",       2, 5);

  DEBUGFIELD(__CurrentAnimFrame,          "AnimFrame",          4, 0);
  DEBUGFIELD(__CurrentAnimType,           "AnimType",           4, 1);
  DEBUGFIELD(__Lying,                     "Lying",              4, 2);
  DEBUGFIELD(__Facing,                    "Facing",             4, 3);
  DEBUGFIELD(__FacingTurret,              "FacingTurret",       4, 4);
  DEBUGFIELD(__FacingTurretTarget,        "FcTurrTarget",       4, 5);

  DEBUGFIELD(LastAttacked,                "LastAttack",         5, 0);
  DEBUGFIELD(LastFired,                   "LastFired",          6, 0);
  DEBUGFIELD(LastMoved,                   "LastMoved",          7, 0);
  DEBUGFIELD(__DeadStateTimeCounter,      "DeadCntr",           5, 1);
  DEBUGFIELD(__DeviatedTimeCounter,       "DeviatedCntr",       6, 1);
  DEBUGFIELD(__StealthUnCloakDelayCounter,"UnCloakCntr",        7, 1);
  DEBUGFIELD(__UnitTurnDelayCounter,      "UnitTurnCntr",       5, 2);
  DEBUGFIELD(__TurretTurnDelayCounter,    "TurrTurnCntr",       6, 2);
  DEBUGFIELD(__ReloadDelayCounter,        "ReloadCntr",         7, 2);
  DEBUGFIELD(__CurrentAnimDelayCounter_SandwormSleepTimeCounter,"AnimCntr", 5, 3);
  DEBUGFIELD(__MakeSmokeTimeCounter,      "SmokeCntr",          6, 3);
  DEBUGFIELD(__FlickerFrames,             "FlickerCntr",        7, 3);
  DEBUGFIELD(__SpecialPurpose,            "SpecialPurp",        5, 4);
  DEBUGFIELD(ShotsRemaining,              "ShotsRemain",        6, 4);
  DEBUGFIELD(LastUsedWeapon,              "LastWeapon",         7, 4);
  DEBUGFIELD(custom_byte_1,               "Custom1",            5, 5);
  DEBUGFIELD(custom_byte_2,               "Custom2",            6, 5);
  DEBUGFIELD(custom_byte_3,               "Custom3",            7, 5);

  DEBUGFIELD(EnemySide,                   "EnemySide",          8, 0);
  DEBUGFIELD(EnemyIndex,                  "EnemyIdx",           9, 0);
  DEBUGFIELD(__AttackerSide,              "AttckrSide",         8, 1);
  DEBUGFIELD(__AttackerIndex,             "AttckrIdx",          9, 1);
  DEBUGFIELD(RefineryIndex,               "RefineryIdx",        8, 2);
  DEBUGFIELD(RepairPadIndex,              "RepairPadIdx",       9, 2);
  DEBUGFIELD(OldSide,                     "OldSide",            8, 3);
  DEBUGFIELD(OldState,                    "OldState",           9, 3);
  DEBUGFIELD(__GroupID,                   "GroupID",            8, 4);
  DEBUGFIELD(Tag,                         "Tag",                9, 4);
  DEBUGFIELD(__IsSelected,                "IsSelected",         8, 5);
  DEBUGFIELD(PrevWasSelected,             "WasSelected",        9, 5);

  for (Bullet *bul = GetSide(side_id)->__FirstBulletPtr; bul; bul = bul->Next)
  {
    if (bul->__FirerIndex == index)
    {
      BulletDebugPrintOnScreen(img, side_id, bul->MyIndex);
      break;
    }
  }
}

void BuildingDebugPrintOnScreen(TImage *img, int side_id, int index)
{
  int top = TOP_YPOS_OBJECT;
  Building *obj = GetBuilding(side_id, index);
  if (!obj)
    return;
  char buffer[128] = {0};
  sprintf(buffer, "Building %d (%p) Type %d HP %d State %d Flags: ", index, obj, obj->Type, obj->Health, obj->__State);
  int l = strlen(buffer);
  memset(&buffer[l], ' ', 43);
  for (int i = 0; i < 32; i++)
    buffer[l + i + (i / 8)] = ((obj->Flags >> i & 1)?'X':'o');
  BlitFontChars(img, buffer, 8, top, 0, _debugcolorGreen, -1);

  DEBUGFIELDF(__PosX / 65536.0,           "PosX",               0, 0);
  DEBUGFIELDF(__PosY / 65536.0,           "PosY",               1, 0);
  DEBUGFIELD(__MinXPos,                   "MinX",               0, 1);
  DEBUGFIELD(__MinYPos,                   "MinY",               1, 1);
  DEBUGFIELD(__MaxXPos,                   "MaxX",               0, 2);
  DEBUGFIELD(__MaxYPos,                   "MaxY",               1, 2);
  DEBUGFIELD(__AttackTileX,               "AttackX",            0, 3);
  DEBUGFIELD(__AttackTileY,               "AttackY",            1, 3);
  DEBUGFIELD(RallyPointX,                 "RallyX",             0, 4);
  DEBUGFIELD(RallyPointY,                 "RallyY",             1, 4);

  DEBUGFIELD(__WallFrame,                 "WallFrame",          2, 0);
  DEBUGFIELD(__DirectionFrame,            "DirectFrame",        2, 1);
  DEBUGFIELD(__Facing,                    "Facing",             2, 2);
  DEBUGFIELD(SpecialPurpose,              "SpecialPurp",        2, 3);
  DEBUGFIELD(RallyPointEnabled,           "RallyEnabled",       2, 4);

  DEBUGFIELD(__LastAttacked,              "LastAttack",         3, 0);
  DEBUGFIELD(__DeadStateTimeCounter,      "DeadCntr",           4, 0);
  DEBUGFIELD(__BuildupAnimCounter,        "BuildupCntr",        3, 1);
  DEBUGFIELD(__BuildingAnimCounter,       "AnimCntr",           4, 1);
  DEBUGFIELD(__TurretTurnDelayCounter,    "TurrTurnCntr",       3, 2);
  DEBUGFIELD(__ReloadDelayCounter_refinery,"ReloadCntr",        4, 2);
  DEBUGFIELD(__MakeSmokeTimeCounter,      "SmokeCntr",          3, 3);
  DEBUGFIELD(__FlickerFrames,             "FlickerCntr",        4, 3);
  DEBUGFIELD(ShotsRemaining,              "ShotsRemain",        3, 4);
  DEBUGFIELD(LastUsedWeapon,              "LastWeapon",         4, 4);

  DEBUGFIELD(EnemySide,                   "EnemySide",          5, 0);
  DEBUGFIELD(EnemyIndex,                  "EnemyIdx",           6, 0);
  DEBUGFIELD(__AttackerSide,              "AttckrSide",         5, 1);
  DEBUGFIELD(__AttackerIndex,             "AttckrIdx",          6, 1);
  DEBUGFIELD(Tag,                         "Tag",                5, 2);
  DEBUGFIELD(__SmokeAnimActiveBitfield,   "SmokeBits",          6, 2);
  DEBUGFIELD(__IsSelected,                "IsSelected",         5, 3);
  DEBUGFIELD(PrevWasSelected,             "WasSelected",        6, 3);
  DEBUGFIELD(__addedonticks1,             "AddTicks1",          5, 4);
  DEBUGFIELD(__addedonticks2,             "AddTicks2",          6, 4);

  DEBUGFIELD(custom_byte_1,               "CustB1",             7, 0);
  DEBUGFIELD(custom_byte_2,               "CustB2",             8, 0);
  DEBUGFIELD(custom_byte_3,               "CustB3",             7, 1);
  DEBUGFIELD(custom_byte_4,               "CustB4",             8, 1);
  DEBUGFIELD(custom_word_1,               "CustW1",             7, 2);
  DEBUGFIELD(custom_word_2,               "CustW2",             8, 2);
  DEBUGFIELD(custom_dword_1,              "CustD1",             7, 3);
  DEBUGFIELD(custom_dword_2,              "CustD2",             8, 3);
  DEBUGFIELD(custom_dword_3,              "CustD3",             7, 4);
  DEBUGFIELD(custom_dword_4,              "CustD4",             8, 4);

  for (Bullet *bul = GetSide(side_id)->__FirstBulletPtr; bul; bul = bul->Next)
  {
    if (bul->__FirerIndex == index)
    {
      BulletDebugPrintOnScreen(img, side_id, bul->MyIndex);
      break;
    }
  }
}

void CrateDebugPrintOnScreen(TImage *img, int crate_index)
{
  int top = TOP_YPOS_OBJECT;
  CrateStruct *crate = &gCrates[crate_index];
  char buffer[128] = {0};
  sprintf(buffer, "Crate %d (%p) at %d , %d Type %d Image %d Ext data %d Respawns %d Timing: %d", crate_index, crate, crate->__x, crate->__y, crate->__type, crate->__image, crate->ext_data_field, crate->__times_to_respawn, crate->__timing);
  BlitFontChars(img, buffer, 8, top, 0, _debugcolorGreen, -1);
}

void TileDebugPrintOnScreen(TImage *img, int xpos, int ypos)
{
  int top = TOP_YPOS_OBJECT;
  GameMapTileStruct *tile = &gGameMap.map[xpos + _CellNumbersWidthSpan[ypos]];
  char buffer[128] = {0};
  sprintf(buffer, "Tile %d %d (%p) Idx %d Bkup %d Shroud %d Damage %d Uncrush %d Flags: ", xpos, ypos, tile, tile->__tile_index, tile->back_up_tile_index, tile->__shroud, tile->__damage, tile->num_uncrushable_infantry);
  int l = strlen(buffer);
  memset(&buffer[l], ' ', 43);
  for (int i = 0; i < 32; i++)
    buffer[l + i + (i / 8)] = ((tile->__tile_bitflags >> i & 1)?'X':'o');
  BlitFontChars(img, buffer, 8, top, 0, _debugcolorGreen, -1);
}

void ShowMemoryDataOnScreen(TImage *img, int top, unsigned char *data_ptr)
{
  char buffer[128];
  for (int j = 0; j < 16; j++)
  {
    memset(buffer, 0, sizeof(buffer));
    for (int i = 0; i < 32; i++)
    {
      sprintf(&buffer[2 * i + (i / 4) + (i / 16)], "%02X", data_ptr[i + j * 32]);
      if (i >= 4)
        buffer[9 * (i / 4) + (i / 16) - 1] = ' ';
      if (i >= 16)
        buffer[37 * (i / 16) - 2] = ' ';
    }
    BlitFontChars(img, buffer, 8, top + 16 * j, 0, _debugcolorGreen, -1);
  }
}

void SideDataDebugPrintOnScreen(TImage *img, int side_id, int offset)
{
  int top = TOP_YPOS_OBJECT;
  CSide *side = GetSide(side_id);
  char buffer[128] = {0};
  sprintf(buffer, "Side %d (%p) Cash %d %d Spice %d %d Storage %d PowerOutput %d PowerDrain %d", side_id, (char *)side + offset, side->CashDrip, side->CashReal, side->SpiceDrip, side->SpiceReal, side->__MaxStorage, side->__PowerOutput, side->__PowerDrained);
  BlitFontChars(img, buffer, 8, top, 0, _debugcolorGreen, -1);
  ShowMemoryDataOnScreen(img, top + 16, ((unsigned char *)side) + offset);
}

void AIDataDebugPrintOnScreen(TImage *img, int side_id, int offset)
{
  int top = TOP_YPOS_OBJECT;
  CAI_ *ai = &_gAIArray[side_id];
  char buffer[128] = {0};
  sprintf(buffer, "AI %d (%p) memory dump at offset %d", side_id, (char *)ai + offset, offset);
  BlitFontChars(img, buffer, 8, top, 0, _debugcolorGreen, -1);
  ShowMemoryDataOnScreen(img, top + 16, ((unsigned char *)ai) + offset);
}

void MemoryDataDebugPrintOnScreen(TImage *img, int address)
{
  int top = TOP_YPOS_OBJECT;
  char buffer[128] = {0};
  sprintf(buffer, "Memory dump at address %08X", address);
  BlitFontChars(img, buffer, 8, top, 0, _debugcolorGreen, -1);
  ShowMemoryDataOnScreen(img, top + 16, (unsigned char *)address);
}

void ProfilerDebugPrintOnScreen(TImage *img)
{
  int top = TOP_YPOS_GAMEDATA;
  char buffer[128] = {0};
  sprintf(buffer, "Event profiling (tick %d)", gGameTicks);
  BlitFontChars(img, buffer, 8, top, 0, _debugcolorGreen, -1);
  BlitFontChars(img, "Cur. tick", 128, top + 16, 0, _debugcolorGreen, -1);
  BlitFontChars(img, "Total",     192, top + 16, 0, _debugcolorGreen, -1);
  BlitFontChars(img, "Avg/tick",  256, top + 16, 0, _debugcolorGreen, -1);
  BlitFontChars(img, "Executed events:", 8, top + 32, 0, _debugcolorGreen, -1);
  BlitFontChars(img, "Filter checks:", 8, top + 48, 0, _debugcolorGreen, -1);
  BlitFontChars(img, "Line of sight checks:", 8, top + 64, 0, _debugcolorGreen, -1);
  sprintf(buffer, "%d", profiler_executed_events_cur_tick);
  BlitFontChars(img, buffer, 128, top + 32, 0, _debugcolorGreen, -1);
  sprintf(buffer, "%d", profiler_executed_events_total);
  BlitFontChars(img, buffer, 192, top + 32, 0, _debugcolorGreen, -1);
  sprintf(buffer, "%.3f", profiler_executed_events_total/(float)gGameTicks);
  BlitFontChars(img, buffer, 256, top + 32, 0, _debugcolorGreen, -1);
  sprintf(buffer, "%d", profiler_filter_check_cur_tick);
  BlitFontChars(img, buffer, 128, top + 48, 0, _debugcolorGreen, -1);
  sprintf(buffer, "%d", profiler_filter_check_total);
  BlitFontChars(img, buffer, 192, top + 48, 0, _debugcolorGreen, -1);
  sprintf(buffer, "%.3f", profiler_filter_check_total/(float)gGameTicks);
  BlitFontChars(img, buffer, 256, top + 48, 0, _debugcolorGreen, -1);
  sprintf(buffer, "%d", profiler_lineofsight_check_cur_tick);
  BlitFontChars(img, buffer, 128, top + 64, 0, _debugcolorGreen, -1);
  sprintf(buffer, "%d", profiler_lineofsight_check_total);
  BlitFontChars(img, buffer, 192, top + 64, 0, _debugcolorGreen, -1);
  sprintf(buffer, "%.3f", profiler_lineofsight_check_total/(float)gGameTicks);
  BlitFontChars(img, buffer, 256, top + 64, 0, _debugcolorGreen, -1);
}

void DoDebugOnScreen()
{
  // Debug object data
  if (debug_object_ticks == gGameTicks)
  {
    switch (debug_object_type)
    {
      case OBJECT_UNIT:     UnitDebugPrintOnScreen(gBackBuf, debug_object_side_id, debug_object_index); break;
      case OBJECT_BUILDING: BuildingDebugPrintOnScreen(gBackBuf, debug_object_side_id, debug_object_index); break;
      case OBJECT_CRATE:    CrateDebugPrintOnScreen(gBackBuf, debug_object_index); break;
      case OBJECT_TILE:     TileDebugPrintOnScreen(gBackBuf, debug_object_side_id, debug_object_index); break;
      case OBJECT_SIDE:     SideDataDebugPrintOnScreen(gBackBuf, debug_object_side_id, debug_object_index); break;
      case OBJECT_AI:       AIDataDebugPrintOnScreen(gBackBuf, debug_object_side_id, debug_object_index); break;
      case OBJECT_MEMORY:   MemoryDataDebugPrintOnScreen(gBackBuf, debug_object_index); break;
    }
  }
  // Debug game/AI data
  if (DebugFeatures & DEBUGFEATURE_DEBUG_GAME_DATA)
  {
    if (ai_side_to_debug >= 0 && ai_side_to_debug < MAX_SIDES)
      AIDebugPrintOnScreen(gBackBuf, ai_side_to_debug);
    else if (ai_side_to_debug == 8)
      DebugPrintOnScreen(gBackBuf);
  }
  if (ai_side_to_debug == 9 && ((DebugFeatures & DEBUGFEATURE_DEBUG_GAME_DATA) || (DebugFeatures & DEBUGFEATURE_ENABLE_EVENT_PROFILING)))
    ProfilerDebugPrintOnScreen(gBackBuf);
}
