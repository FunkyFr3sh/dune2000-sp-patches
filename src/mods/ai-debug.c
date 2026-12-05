#include "macros/patch.h"
#include "dune2000.h"

int ai_side_to_debug = 8;

CALL(0x004494B0, _AIDebugPrintOnScreen);

#define DEBUGCOLUMN(field, name, width, color) if (i == 0) {BlitFontChars(img, name, left, 80, 0, _debugcolorGreen, -1);} sprintf(buffer, "%d", g->field); BlitFontChars(img, buffer, left, 96 + i * 16, 0, color, -1); left += width;

void AIDebugPrintOnScreen(TImage *img)
{
  if (ai_side_to_debug == 8)
  {
    DebugPrintOnScreen(img);
    return;
  }
  CAI_ *ai = &_gAIArray[ai_side_to_debug];
  char buffer[200];
  int color;
  int left;
  // Print basic data
  sprintf(buffer, "AI %d", ai_side_to_debug);
  BlitFontChars(img, buffer, 8, 48, 0, _debugcolorGreen, -1);
  sprintf(buffer, "Attack building delay: %d", ai->__AttackBuildingDelay);
  BlitFontChars(img, buffer, 40, 48, 0, _debugcolorGreen, -1);
  sprintf(buffer, "Unit build delay: %d", ai->__BuildDelay_1D28);
  BlitFontChars(img, buffer, 200, 48, 0, _debugcolorGreen, -1);
  sprintf(buffer, "Target side: %d", ai->c_field_2_BestTargetSide);
  BlitFontChars(img, buffer, 320, 48, 0, _debugcolorGreen, -1);
  // Print building to build
  if (ai->__BuildingToBuildActive)
  {
    sprintf(buffer, "Building to build: %s   X: %d Y: %d concrete: %d wait: %d", _templates_BuildingNameList[(int)ai->__BuildingToBuildType], ai->__BuildingTobuildX, ai->__BuildingToBuildY, ai->__BuildingTobuildConcreteNeededBitfield, ai->__BuildingToBuildWaitingForFreeSpaceCount);
    BlitFontChars(img, buffer, 8, 64, 0, _debugcolorGreen, -1);
  }
  // Print AI groups
  sprintf(buffer, "Groups");
  BlitFontChars(img, buffer, 8, 80, 0, _debugcolorGreen, -1);
  int last_used_group = 9;
  for (int i = last_used_group + 1; i < 32; i++)
    if (ai->__AIGroups[i].__NotFree_26)
      last_used_group = i;
  for (int i = 0; i <= last_used_group; i++)
  {
    AIGroup *g = &ai->__AIGroups[i];
    color = g->__NotFree_26?_debugcolorGreen:_debugcolorBlue;
    sprintf(buffer, "Group %d", i);
    BlitFontChars(img, buffer, 8, 96 + i * 16, 0, color, -1);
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
