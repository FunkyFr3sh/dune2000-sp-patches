#include "macros/patch.h"
#include "dune2000.h"
#include "utils.h"
#include "extended-tileset.h"
#include "extended-templates.h"
#include "../event-system/event-core.h"

const int restrictions_check[32] =
{
  0x00110000,
  0x10010000,
  0x10010000,
  0x10010000,
  0x10010000,
  0x10010000,
  0x10010000,
  0x10010000,
  0x11000000,
  0x01000001,
  0x01000001,
  0x01000001,
  0x01000001,
  0x01000001,
  0x01000001,
  0x01000001,
  0x00000011,
  0x00000110,
  0x00000110,
  0x00000110,
  0x00000110,
  0x00000110,
  0x00000110,
  0x00000110,
  0x00001100,
  0x00101000,
  0x00101000,
  0x00101000,
  0x00101000,
  0x00101000,
  0x00101000,
  0x00101000
};

bool CheckLineOfSight(int x1, int y1, int x2, int y2, int restriction_type)
{
  profiler_lineofsight_check_cur_tick++;
  profiler_lineofsight_check_total++;
  int start_x = x1 / 32;
  int start_y = y1 / 32;
  int end_x = x2 / 32;
  int end_y = y2 / 32;
  if (abs(start_x - end_x) <= 1 && abs(start_y - end_y) <= 1)
    return true;
  int angle = GetFacing(x1, y1, x2, y2);
  int current_x;
  int current_y;
  int *current_x_ptr = &current_x;
  int *current_y_ptr = &current_y;
  if (x2 < x1)
  {
    int tmp_x = x2;
    x2 = x1;
    x1 = tmp_x;
    int tmp_y = y2;
    y2 = y1;
    y1 = tmp_y;
  }
  int step_y = 1;
  if (y2 < y1)
    step_y = -1;
  int dx = x2 - x1;
  int dy = (y2 - y1) * step_y;
  if (dy > dx)
  {
    int tmp_1 = x1;
    x1 = y1;
    y1 = tmp_1;
    int tmp_2 = x2;
    x2 = y2;
    y2 = tmp_2;
    current_x_ptr = &current_y;
    current_y_ptr = &current_x;
    if (x2 < x1)
    {
      int tmp_x = x2;
      x2 = x1;
      x1 = tmp_x;
      int tmp_y = y2;
      y2 = y1;
      y1 = tmp_y;
    }
    step_y = 1;
    if (y2 < y1)
      step_y = -1;
    dx = x2 - x1;
    dy = (y2 - y1) * step_y;
  }
  int dx2 = dx * 2;
  int dy2 = dy * 2;
  int predictor = dy2 - dx;
  current_y = y1;
  for (current_x = x1; current_x <= x2; current_x++)
  {
    int center_x = *current_x_ptr;
    int center_y = *current_y_ptr;
    int shifted_x = (center_x + _sinValues[4 + ((16 - angle + 8) & 31) * 512] / 2048) / 32;
    int shifted_y = (center_y + _cosValues[4 + ((16 - angle + 8) & 31) * 512] / 2048) / 32;
    if (!(shifted_x == start_x && shifted_y == start_y) && !(shifted_x == end_x && shifted_y == end_y))
    {
      int current_tile_restrictions = tile_restrictions[gGameMap.map[_CellNumbersWidthSpan[shifted_y] + shifted_x].back_up_tile_index];
      if (current_tile_restrictions & (restrictions_check[angle] << restriction_type))
        return false;
    }
    shifted_x = (center_x + _sinValues[4 + ((16 - angle - 8) & 31) * 512] / 2048) / 32;
    shifted_y = (center_y + _cosValues[4 + ((16 - angle - 8) & 31) * 512] / 2048) / 32;
    if (!(shifted_x == start_x && shifted_y == start_y) && !(shifted_x == end_x && shifted_y == end_y))
    {
      int current_tile_restrictions = tile_restrictions[gGameMap.map[_CellNumbersWidthSpan[shifted_y] + shifted_x].back_up_tile_index];
      if (current_tile_restrictions & (restrictions_check[angle] << restriction_type))
        return false;
    }
    if (predictor >= 0)
    {
      current_y += step_y;
      predictor = predictor + dy2 - dx2;
    }
    else
    {
      predictor = predictor + dy2;
    }
  }
  return true;
}

bool CanTargetBeAttacked(int source_xpos, int source_ypos, int target_xpos, int target_ypos, int primary_weapon_type, int secondary_weapon_type, int air_target)
{
  int distance_squared = (source_xpos - target_xpos) * (source_xpos - target_xpos) + (source_ypos - target_ypos) * (source_ypos - target_ypos);
  if (primary_weapon_type != -1)
  {
    BullAtrbStruct *primary_weapon_template = &_templates_bulletattribs[primary_weapon_type];
    if ((air_target && primary_weapon_template->AntiAircraft != 0) || (!air_target && primary_weapon_template->AntiAircraft != 2))
    {
      int primary_weapon_range = primary_weapon_template->__Range;
      int primary_weapon_min_range = primary_weapon_template->MinRange;
      int primary_weapon_restriction_type = (primary_weapon_template->Flags & BULFLAGS_1000_BLOCKED_BY_WALL)?1:2;
      if (primary_weapon_range * primary_weapon_range >= distance_squared && primary_weapon_min_range * primary_weapon_min_range < distance_squared && (air_target || CheckLineOfSight(source_xpos, source_ypos, target_xpos, target_ypos, primary_weapon_restriction_type)))
        return true;
    }
  }
  if (secondary_weapon_type != -1)
  {
    BullAtrbStruct *secondary_weapon_template = &_templates_bulletattribs[secondary_weapon_type];
    if ((air_target && secondary_weapon_template->AntiAircraft != 0) || (!air_target && secondary_weapon_template->AntiAircraft != 2))
    {
      int secondary_weapon_range = secondary_weapon_template->__Range;
      int secondary_weapon_min_range = secondary_weapon_template->MinRange;
      int secondary_weapon_restriction_type = (secondary_weapon_template->Flags & BULFLAGS_1000_BLOCKED_BY_WALL)?1:2;
      if (secondary_weapon_range * secondary_weapon_range >= distance_squared && secondary_weapon_min_range * secondary_weapon_min_range < distance_squared && (air_target || CheckLineOfSight(source_xpos, source_ypos, target_xpos, target_ypos, secondary_weapon_restriction_type)))
        return true;
    }
  }
  return false;
}

// Extended implementation of function NewBestBullet
char Ext__NewBestBullet(char primary_weapon, char secondary_weapon, int priority, int source_xpos, int source_ypos, int target_xpos, int target_ypos, char enemy_side_id, short enemy_index, char enemy_object_type)
{
  int distance_squared = (source_xpos - target_xpos) * (source_xpos - target_xpos) + (source_ypos - target_ypos) * (source_ypos - target_ypos);
  unsigned char armour_type = 0;
  char enemy_is_flying = 0;
  if ( enemy_index != -1 )
  {
    if ( enemy_object_type == OBJECT_UNIT )
    {
      CSide *enemy_side = GetSide(enemy_side_id);
      armour_type = _templates_unitattribs[enemy_side->__ObjectArray[enemy_index].Type].__Armour;
      if ( enemy_side->__ObjectArray[enemy_index].Flags & UFLAGS_40_FLYING )
      {
        enemy_is_flying = 1;
      }
    }
    else if ( enemy_object_type == OBJECT_BUILDING )
    {
      armour_type = _templates_buildattribs[LOBYTE(GetSide(enemy_side_id)->__ObjectArray[enemy_index].__PosX)].Armour;
    }
  }

  bool can_use_primary_weapon = false;
  bool can_use_secondary_weapon = false;
  BullAtrbStruct *primary_weapon_template = &_templates_bulletattribs[(int)primary_weapon];
  if ((enemy_is_flying && primary_weapon_template->AntiAircraft != 0) || (!enemy_is_flying && primary_weapon_template->AntiAircraft != 2))
  {
    int primary_weapon_range = primary_weapon_template->__Range;
    int primary_weapon_min_range = primary_weapon_template->MinRange;
    int primary_weapon_restriction_type = (primary_weapon_template->Flags & BULFLAGS_1000_BLOCKED_BY_WALL)?1:2;
    can_use_primary_weapon = primary_weapon_range * primary_weapon_range >= distance_squared && primary_weapon_min_range * primary_weapon_min_range < distance_squared && (enemy_is_flying || CheckLineOfSight(source_xpos, source_ypos, target_xpos, target_ypos, primary_weapon_restriction_type));
  }
  BullAtrbStruct *secondary_weapon_template = &_templates_bulletattribs[(int)secondary_weapon];
  if ((enemy_is_flying && secondary_weapon_template->AntiAircraft != 0) || (!enemy_is_flying && secondary_weapon_template->AntiAircraft != 2))
  {
    int secondary_weapon_range = secondary_weapon_template->__Range;
    int secondary_weapon_min_range = secondary_weapon_template->MinRange;
    int secondary_weapon_restriction_type = (secondary_weapon_template->Flags & BULFLAGS_1000_BLOCKED_BY_WALL)?1:2;
    can_use_secondary_weapon = secondary_weapon_range * secondary_weapon_range >= distance_squared && secondary_weapon_min_range * secondary_weapon_min_range < distance_squared && (enemy_is_flying || CheckLineOfSight(source_xpos, source_ypos, target_xpos, target_ypos, secondary_weapon_restriction_type));
  }
  if (!can_use_primary_weapon && !can_use_secondary_weapon)
    return -1;
  if (!can_use_primary_weapon)
    return secondary_weapon;
  if (!can_use_secondary_weapon)
    return primary_weapon;
  if (priority == 2)
    return secondary_weapon;
  if (priority == 1 || priority == 3)
    return primary_weapon;
  if ( _templates_bulletattribs[(int)primary_weapon].__Damage
     * (unsigned int)(unsigned char)_WarheadData[(unsigned char)_templates_bulletattribs[(int)primary_weapon].Warhead].Verses[armour_type] > _templates_bulletattribs[(int)secondary_weapon].__Damage * (unsigned int)(unsigned char)_WarheadData[(unsigned char)_templates_bulletattribs[(int)secondary_weapon].Warhead].Verses[armour_type] )
    return primary_weapon;
  else
    return secondary_weapon;
}

void ShootFromWeapon(int bullet_type, int firer_side_id, int firer_index, int firer_xpos, int firer_ypos, int target_side_id, int target_index, int target_xpos, int target_ypos, int direction, bool double_shot, int shoot_xoffset, int shoot_yoffset, int shoot_offset, int shoot_angle, int muzzle_flash_explosion_type, int muzzle_flash_ypos)
{
  // Play sound
  PlaySoundAt(_templates_bulletattribs[bullet_type].__FiringSound, firer_xpos >> 5, firer_ypos >> 5);
  // Get inaccuracy
  int distance_squared = (firer_ypos - target_ypos) * (firer_ypos - target_ypos) + (firer_xpos - target_xpos) * (firer_xpos - target_xpos);
  int distance = sqrt((double)distance_squared);
  int inaccuracy = ((_templates_bulletattribs[bullet_type].Inaccuracy?_templates_bulletattribs[bullet_type].Inaccuracy:16) * distance) / 128;
  bool is_muzzle_flash_explosion = (_templates_Explosiondata_AnimationArtFlags[muzzle_flash_explosion_type] & EXPFLAGS_400_MUZZLE_FLASH) != 0;
  // Single shot
  if ( !double_shot )
  {
    int source_xpos = (_sinValues[shoot_offset + ((16 - direction + shoot_angle) & 31) * 512] / 2048) + firer_xpos + shoot_xoffset;
    int source_ypos = (_cosValues[shoot_offset + ((16 - direction + shoot_angle) & 31) * 512] / 2048) + firer_ypos + shoot_yoffset;
    int dest_xpos;
    int dest_ypos;
    bool is_outside_of_map;
    int num_attempts = 0;
    do { // Make sure the bullet will not end up outside of map
      dest_xpos = target_xpos;
      dest_ypos = target_ypos;
      if ( inaccuracy )
      {
        dest_xpos += rand() % (2 * inaccuracy) - inaccuracy;
        dest_ypos += rand() % (2 * inaccuracy) - inaccuracy;
      }
      num_attempts++;
      is_outside_of_map = dest_xpos < 0 || dest_ypos < 0 || dest_xpos >= gGameMapWidth * 32 || dest_ypos >= gGameMapHeight * 32;
    } while (is_outside_of_map && num_attempts < 10);
    int bullet_index;
    if (!is_outside_of_map && ((bullet_index = ModelAddBullet(firer_side_id, bullet_type, 0, firer_index, source_xpos, source_ypos, dest_xpos, dest_ypos, target_index, target_side_id)) != -1))
    {
      int explosion_index;
      if ((muzzle_flash_explosion_type != -1) && ((explosion_index = ModelAddExplosion(firer_side_id, muzzle_flash_explosion_type, is_muzzle_flash_explosion?firer_xpos:source_xpos, is_muzzle_flash_explosion?muzzle_flash_ypos:source_ypos, is_muzzle_flash_explosion?0:0x60000, 0, 0, 0, 0)) != -1) && is_muzzle_flash_explosion)
      {
        Explosion *e = (Explosion *)&GetSide(firer_side_id)->__ObjectArray[explosion_index];
        e->__AnimationFrame = (direction - shoot_angle) & 31;
      }
    }
  }
  // Double shot
  else
  {
    int inaccuracy_x = 0;
    int inaccuracy_y = 0;
    bool synchronized_inaccuracy = (_templates_bulletattribs[bullet_type].Flags & BULFLAGS_1000000_SYNCHRONIZED_INACCURACY) != 0;
    // First shot
    if ( inaccuracy )
    {
      inaccuracy_x = rand() % (2 * inaccuracy) - inaccuracy;
      inaccuracy_y = rand() % (2 * inaccuracy) - inaccuracy;
    }
    int source_xpos = (_sinValues[shoot_offset + ((16 - direction + shoot_angle) & 31) * 512] / 2048) + firer_xpos + shoot_xoffset;
    int source_ypos = (_cosValues[shoot_offset + ((16 - direction + shoot_angle) & 31) * 512] / 2048) + firer_ypos + shoot_yoffset;
    int dest_xpos = target_xpos + (_sinValues[(shoot_angle * shoot_offset) / 8 + ((16 - direction + 8) & 31) * 512] / 2048) + inaccuracy_x;
    int dest_ypos = target_ypos + (_cosValues[(shoot_angle * shoot_offset) / 8 + ((16 - direction + 8) & 31) * 512] / 2048) + inaccuracy_y;
    int bullet_index;
    if ((bullet_index = ModelAddBullet(firer_side_id, bullet_type, 0, firer_index, source_xpos, source_ypos, dest_xpos, dest_ypos, target_index, target_side_id)) != -1)
    {
      int explosion_index;
      if ((muzzle_flash_explosion_type != -1) && ((explosion_index = ModelAddExplosion(firer_side_id, muzzle_flash_explosion_type, is_muzzle_flash_explosion?firer_xpos:source_xpos, is_muzzle_flash_explosion?muzzle_flash_ypos:source_ypos, is_muzzle_flash_explosion?0:0x60000, 0, 0, 0, 0)) != -1) && is_muzzle_flash_explosion)
      {
        Explosion *e = (Explosion *)&GetSide(firer_side_id)->__ObjectArray[explosion_index];
        e->__AnimationFrame = (direction + shoot_angle) & 31;
      }
    }
    // Second shot
    if ( inaccuracy && !synchronized_inaccuracy )
    {
      inaccuracy_x = rand() % (2 * inaccuracy) - inaccuracy;
      inaccuracy_y = rand() % (2 * inaccuracy) - inaccuracy;
    }
    source_xpos = (_sinValues[shoot_offset + ((16 - direction - shoot_angle) & 31) * 512] / 2048) + firer_xpos + shoot_xoffset;
    source_ypos = (_cosValues[shoot_offset + ((16 - direction - shoot_angle) & 31) * 512] / 2048) + firer_ypos + shoot_yoffset;
    dest_xpos = target_xpos + (_sinValues[(shoot_angle * shoot_offset) / 8 + ((16 - direction - 8) & 31) * 512] / 2048) + inaccuracy_x;
    dest_ypos = target_ypos + (_cosValues[(shoot_angle * shoot_offset) / 8 + ((16 - direction - 8) & 31) * 512] / 2048) + inaccuracy_y;
    if ((bullet_index = ModelAddBullet(firer_side_id, bullet_type, 0, firer_index, source_xpos, source_ypos, dest_xpos, dest_ypos, target_index, target_side_id)) != -1)
    {
      int explosion_index;
      if ((muzzle_flash_explosion_type != -1) && ((explosion_index = ModelAddExplosion(firer_side_id, muzzle_flash_explosion_type, is_muzzle_flash_explosion?firer_xpos:source_xpos, is_muzzle_flash_explosion?muzzle_flash_ypos:source_ypos, is_muzzle_flash_explosion?0:0x60000, 0, 0, 0, 0)) != -1) && is_muzzle_flash_explosion)
      {
        Explosion *e = (Explosion *)&GetSide(firer_side_id)->__ObjectArray[explosion_index];
        e->__AnimationFrame = (direction - shoot_angle) & 31;
      }
    }
  }
}

// Custom implementation of function EnemyUnitInRange
DETOUR(0x004A4900, 0x004A4FCF, _Mod__EnemyUnitInRange);

char Mod__EnemyUnitInRange(int xpos, int ypos, eSideType side_id, int radius, int *target_xpos_ptr, int *target_ypos_ptr, _BYTE *target_side_id_ptr, short *target_index_ptr, char primary_weapon_type, char secondary_weapon_type, char a11, char a12, char a13)
{
  int v13; // edi
  char v14; // cl
  int v15; // eax
  unsigned char v16[4]; // ebx
  int v17; // esi
  char v18; // dl
  TileFlags tile_flags; // eax
  int v20; // esi
  char secondary_weapon_type_; // dl
  int primary_weapon_type_; // eax
  char primary_weapon_antiaircraft; // cl
  int secondary_weapon_type___; // ecx
  unsigned int primary_weapon_range; // eax
  unsigned int secondary_weapon_range; // ecx
  unsigned char v30; // cl
  int v31; // eax
  int v32; // edx
  bool v33; // zf
  Unit *unit; // esi MAPDST
  unsigned int range_; // edi
  int secondary_weapon_type__; // edx
  unsigned char v39; // bl
  char v40; // cl
  int v41; // ebp
  short v43; // dx
  unsigned char v44; // [esp+10h] [ebp-24h]
  unsigned char v45; // [esp+10h] [ebp-24h]
  char v46; // [esp+10h] [ebp-24h]
  eSideType side_id_ptr; // [esp+11h] [ebp-23h]
  short index_ptr; // [esp+12h] [ebp-22h]
  unsigned char v49; // [esp+14h] [ebp-20h]
  unsigned char v50; // [esp+18h] [ebp-1Ch]
  unsigned char v51; // [esp+1Ch] [ebp-18h]
  int range; // [esp+20h] [ebp-14h]
  unsigned char v53; // [esp+24h] [ebp-10h]
  int v54; // [esp+28h] [ebp-Ch]
  int v55; // [esp+2Ch] [ebp-8h]
  int v56; // [esp+30h] [ebp-4h]
  unsigned int enemy_side_id; // [esp+60h] [ebp+2Ch] MAPDST

  BullAtrbStruct *primary_weapon_template = &_templates_bulletattribs[(int)primary_weapon_type];
  BullAtrbStruct *secondary_weapon_template = &_templates_bulletattribs[(int)secondary_weapon_type];
  *target_index_ptr = -1;
  if ( primary_weapon_type == -1 )
  {
    DebugFatal("EnemyUnitInRange", "Primary bullet invalid");
  }
  v13 = radius;
  if ( radius )
  {
    range = radius;
  }
  else if ( secondary_weapon_type == -1 )
  {
    range = primary_weapon_template->AntiAircraft == 2?-100:primary_weapon_template->__Range;
  }
  else if ( (unsigned int)primary_weapon_template->__Range <= (unsigned int)secondary_weapon_template->__Range && secondary_weapon_template->AntiAircraft != 2 )
  {
    range = secondary_weapon_template->__Range;
  }
  else
  {
    range = primary_weapon_template->AntiAircraft == 2?-100:primary_weapon_template->__Range;
  }
  int min_range;
  if ( secondary_weapon_type == -1 )
    min_range = primary_weapon_template->MinRange;
  else if (primary_weapon_template->MinRange > secondary_weapon_template->MinRange)
    min_range = secondary_weapon_template->MinRange;
  else
    min_range = primary_weapon_template->MinRange;

  v51 = 1;
  v44 = 1;
  v50 = 0;
  v56 = ypos / 32;
  v14 = ypos / 32;
  v15 = 2 * range / 32;
  v16[0] = xpos / 32;
  v17 = v15 + 2;
  v55 = xpos / 32;
  v54 = v15 + 2;
  if ( v15 + 2 > 1 )
  {
    while ( 1 )
    {
      v16[0] += _offsets_4EB2D8[0][v50];
      v18 = _offsets_4EB2D8[1][v50];
      v53 = v16[0];
      v49 = v18 + v14;
      if ( !--v44 )
      {
        v51 += _offsets_4EB2D8[2][v50];
        v44 = v51;
        v50 = (v50 + 1) & 3;
      }
      if ( v53 < gGameMap.width && v49 < gGameMap.height )
      {
        tile_flags = gGameMap.map[v53 + _CellNumbersWidthSpan[v49]].__tile_bitflags;
        if ( tile_flags & (TileFlags_200_CSPOT_TL|TileFlags_100_CSPOT_DL|TileFlags_80_CSPOT_DR|TileFlags_40_CSPOT_TR|TileFlags_20_CSPOT_MID|TileFlags_8_OCC_UNIT) )
        {
          if ( _gDiplomacy[(int)side_id][gGameMap.map[v53 + _CellNumbersWidthSpan[v49]].__tile_bitflags & 7] == 1 )
          {
            v13 = v49;
            v17 = v16[0];
            v20 = 32 * v17 + 16;
            v13 = 32 * v13 + 16;
            unit = GetUnitOnTile((unsigned short)v20, (unsigned short)v13, &side_id_ptr, &index_ptr, a11 == 0);
            if ( unit && unit->State != 17 &&
                ((!radius && CanTargetBeAttacked(xpos, ypos, v20, v13, primary_weapon_type, secondary_weapon_type, 0))
                || (radius && CheckDistance(xpos, ypos, v20, v13, radius) && !CheckDistance(xpos, ypos, v20, v13, min_range) && CheckLineOfSight(xpos, ypos, v20, v13, 3))) )
            {
              *target_xpos_ptr = unit->__PosX / 0x10000;
              v43 = index_ptr;
              *target_ypos_ptr = unit->__PosY / 0x10000;
              *target_index_ptr = v43;
              *target_side_id_ptr = side_id_ptr;
              return 1;
            }
            v17 = v54;
          }
        }
      }
      if ( v51 >= v17 )
      {
        v16[0] = v55;
        v13 = radius;
        break;
      }
      v14 = v49;
    }
  }
  if ( v13 )
  {
    return 0;
  }
  if ( !a12 )
  {
    goto LABEL_62;
  }
  secondary_weapon_type_ = secondary_weapon_type;
  primary_weapon_type_ = primary_weapon_type;
  primary_weapon_antiaircraft = _templates_bulletattribs[primary_weapon_type_].AntiAircraft;
  if ( !primary_weapon_antiaircraft
    && (secondary_weapon_type == -1 || !_templates_bulletattribs[(int)secondary_weapon_type].AntiAircraft) )
  {
LABEL_63:
    if ( a13 )
    {
      if ( secondary_weapon_type_ == -1 )
      {
        range_ = _templates_bulletattribs[(int)primary_weapon_type].__Range;
      }
      else
      {
        secondary_weapon_type__ = secondary_weapon_type_;
        range_ = _templates_bulletattribs[(int)primary_weapon_type].__Range;
        if ( range_ <= (unsigned int)_templates_bulletattribs[secondary_weapon_type__].__Range )
        {
          range_ = _templates_bulletattribs[secondary_weapon_type__].__Range;
        }
      }
      v39 = v55;
      v49 = v56;
      v40 = 1;
      v51 = 1;
      v46 = 1;
      v50 = 0;
      v41 = (signed int)(2 * range_) / 32 + 2;
      if ( v41 > 1 )
      {
        while ( 1 )
        {
          v39 += _offsets_4EB2D8[0][v50];
          v49 += _offsets_4EB2D8[1][v50];
          v33 = v46 == 1;
          v53 = v39;
          --v46;
          if ( v33 )
          {
            v40 += _offsets_4EB2D8[2][v50];
            v51 = v40;
            v46 = v40;
            v50 = (v50 + 1) & 3;
          }
          if ( v53 < gGameMap.width
            && v49 < gGameMap.height
            && gGameMap.map[v53 + _CellNumbersWidthSpan[v49]].__tile_bitflags & TileFlags_1000000_OCC_SANDWORM )
          {
            break;
          }
LABEL_84:
          if ( v51 >= v41 )
          {
            return 0;
          }
        }
        enemy_side_id = 0;
        while ( 1 )
        {
          unit = GetSide(enemy_side_id)->__FirstUnitPtr;
          if ( unit )
          {
            break;
          }
LABEL_82:
          if ( ++enemy_side_id >= 8 )
          {
            v40 = v51;
            goto LABEL_84;
          }
        }
        while ( unit->State != UNIT_STATE_27_WANDERING
             || unit->Flags & UFLAGS_4_CLOAKED
             || unit->BlockFromX != v39
             || unit->BlockFromY != v49
             || !CanTargetBeAttacked(xpos, ypos, 32 * v39 + 16, 32 * v49 + 16, primary_weapon_type, secondary_weapon_type, (unit->Flags & UFLAGS_40_FLYING) != 0) )
        {
          unit = unit->Next;
          if ( !unit )
          {
            goto LABEL_82;
          }
        }
        *target_xpos_ptr = unit->__PosX / 0x10000;
        *target_ypos_ptr = unit->__PosY / 0x10000;
        *target_index_ptr = unit->MyIndex;
        *target_side_id_ptr = enemy_side_id;
        return 1;
      }
    }
    return 0;
  }
  if ( secondary_weapon_type != -1
    && primary_weapon_antiaircraft
    && (secondary_weapon_type___ = secondary_weapon_type, _templates_bulletattribs[secondary_weapon_type___].AntiAircraft) )
  {
    primary_weapon_range = _templates_bulletattribs[primary_weapon_type_].__Range;
    secondary_weapon_range = _templates_bulletattribs[secondary_weapon_type___].__Range;
    if ( primary_weapon_range <= secondary_weapon_range )
    {
      range = secondary_weapon_range;
      goto LABEL_38;
    }
  }
  else
  {
    if ( !_templates_bulletattribs[primary_weapon_type_].AntiAircraft )
    {
      goto LABEL_38;
    }
    primary_weapon_range = _templates_bulletattribs[primary_weapon_type_].__Range;
  }
  range = primary_weapon_range;
LABEL_38:
  v30 = v56;
  v51 = 1;
  v45 = 1;
  v50 = 0;
  v31 = 2 * range / 32;
  v32 = v31 + 2;
  v54 = v31 + 2;
  if ( v31 + 2 <= 1 )
  {
LABEL_62:
    secondary_weapon_type_ = secondary_weapon_type;
    goto LABEL_63;
  }
  while ( 1 )
  {
    v16[0] += _offsets_4EB2D8[0][v50];
    v49 = _offsets_4EB2D8[1][v50] + v30;
    v33 = v45 == 1;
    v53 = v16[0];
    --v45;
    if ( v33 )
    {
      v51 += _offsets_4EB2D8[2][v50];
      v45 = v51;
      v50 = (v50 + 1) & 3;
    }
    if ( v53 < gGameMap.width
      && v49 < gGameMap.height
      && (unsigned int)&gSideArray[2].__ObjectArray[726].__dw_field_88_ptr & gGameMap.map[v53
                                                                                        + _CellNumbersWidthSpan[v49]].__tile_bitflags )
    {
      break;
    }
LABEL_59:
    if ( v51 >= v32 )
    {
      goto LABEL_62;
    }
    v30 = v49;
  }
  enemy_side_id = 0;
  enemy_side_id = 0;
  while ( 1 )
  {
    if ( _gDiplomacy[(int)side_id][enemy_side_id] == 1 )
    {
      unit = GetSide(enemy_side_id)->__FirstUnitPtr;
      if ( unit )
      {
        break;
      }
    }
LABEL_57:
    if ( ++enemy_side_id >= 8 )
    {
      v32 = v54;
      goto LABEL_59;
    }
  }
  while ( !(unit->Flags & UFLAGS_40_FLYING)
       // New logic start
       // Do not target invulnerable carryalls which bring a delivery
       || unit->Flags & UFLAGS_8000000_INVULNERABLE
       // New logic end
       || unit->Type == _templates_GroupIDs.Frigate
       || (unit->BlockToX != v16[0] && unit->BlockFromX != v16[0])
       || (unit->BlockFromY != v49 && unit->BlockToY != v49)
       || !CanTargetBeAttacked(xpos, ypos, 32 * v16[0] + 16, 32 * v49 + 16, primary_weapon_type, secondary_weapon_type, 1) )
  {
    unit = unit->Next;
    if ( !unit )
    {
      goto LABEL_57;
    }
  }
  *target_xpos_ptr = unit->__PosX / 0x10000;
  *target_ypos_ptr = unit->__PosY / 0x10000;
  *target_index_ptr = unit->MyIndex;
  *target_side_id_ptr = enemy_side_id;
  return 1;
}

// Custom implementation of function EnemyBuildingInRange
DETOUR(0x004A4FD0, 0x004A51FC, _Mod__EnemyBuildingInRange);

char Mod__EnemyBuildingInRange(int xpos, int ypos, eSideType side_id, _DWORD *target_xpos_ptr, _DWORD *target_ypos_ptr, char *target_side_id_ptr, short *target_index_ptr, char primary_weapon_type, char secondary_weapon_type, bool isai)
{
  unsigned int primary_weapon_range; // ecx
  unsigned int secondary_weapon_range; // eax
  unsigned int range; // ebp
  int v13; // eax
  unsigned char v14[4]; // ebx
  int v15; // edi
  short v16[2]; // esi
  TileFlags tile_flags; // eax
  BuildingBehaviorType behavior; // al
  int v19; // edi
  int v20; // esi
  unsigned char v21; // dl
  bool v22; // zf
  short v24; // ax
  char v25; // dl
  short index; // [esp+12h] [ebp-1Ah]
  unsigned char tile_y[4]; // [esp+14h] [ebp-18h]
  unsigned char v28; // [esp+18h] [ebp-14h]
  unsigned char v29; // [esp+1Ch] [ebp-10h]
  Building *building; // [esp+20h] [ebp-Ch]
  unsigned char tile_x[4]; // [esp+24h] [ebp-8h]
  int v32; // [esp+28h] [ebp-4h]
  char bullet1a; // [esp+4Ch] [ebp+20h]
  eSideType enemy_side_id;

  *target_index_ptr = -1;
  *target_side_id_ptr = 0;
  primary_weapon_range = _templates_bulletattribs[(int)primary_weapon_type].__Range;
  building = 0;
  if ( secondary_weapon_type == -1 )
  {
    secondary_weapon_range = 0;
  }
  else
  {
    secondary_weapon_range = _templates_bulletattribs[(int)secondary_weapon_type].__Range;
  }
  range = secondary_weapon_range;
  if ( secondary_weapon_range <= primary_weapon_range )
  {
    range = primary_weapon_range;
  }

  v29 = 1;
  bullet1a = 1;
  v28 = 0;
  tile_y[0] = ypos / 32;
  v13 = (signed int)(2 * range) / 32;
  v14[0] = xpos / 32;
  v15 = v13 + 2;
  tile_x[0] = xpos / 32;
  v32 = v13 + 2;
  if ( v13 + 2 > 1 )
  {
    while ( 1 )
    {
      if ( tile_x[0] < gGameMap.width && tile_y[0] < gGameMap.height )
      {
        tile_flags = gGameMap.map[tile_x[0] + _CellNumbersWidthSpan[tile_y[0]]].__tile_bitflags;
        if ( tile_flags & TileFlags_10_OCC_BUILDING )
        {
          if ( _gDiplomacy[(int)side_id][gGameMap.map[tile_x[0] + _CellNumbersWidthSpan[tile_y[0]]].__tile_bitflags & 7] == 1
            && GetBuildingOnTile_0(
                 tile_x[0],
                 tile_y[0],
                 &building,
                 &enemy_side_id,
                 &index) )
          {
            behavior = _templates_buildattribs[building->Type].__Behavior;
            if ( behavior != BuildingBehavior_WALL && (!isai || behavior == BuildingBehavior_TURRET) )
            {
              v15 = tile_y[0];
              v16[0] = v14[0];
              v19 = 32 * v15 + 16;
              v20 = 32 * v16[0] + 16;
              if ( CanTargetBeAttacked(xpos, ypos, v20, v19, primary_weapon_type, secondary_weapon_type, 0) )
              {
                v24 = index;
                *target_xpos_ptr = (unsigned short)v20;
                *target_ypos_ptr = (unsigned short)v19;
                v25 = enemy_side_id;
                *target_index_ptr = v24;
                *target_side_id_ptr = v25;
                return 1;
              }
              v15 = v32;
            }
          }
        }
      }
      v14[0] += _offsets_4EB2D8[0][v28];
      v21 = _offsets_4EB2D8[1][v28] + tile_y[0];
      v22 = bullet1a == 1;
      tile_x[0] = v14[0];
      tile_y[0] = v21;
      --bullet1a;
      if ( v22 )
      {
        v29 += _offsets_4EB2D8[2][v28];
        bullet1a = v29;
        v28 = (v28 + 1) & 3;
      }
      if ( v29 >= v15 )
      {
        return 0;
      }
    }
  }
  return 0;
}
