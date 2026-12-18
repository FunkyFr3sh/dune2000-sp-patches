
// Event-related structs

typedef struct EventData
{
  uint8_t coord_x[4];
  uint8_t coord_y[4];
  int32_t value;
  uint8_t num_conditions;
  uint8_t event_type;
  uint8_t args[5];
  uint8_t condition_index[12];
  uint8_t coord_var_flags;
  uint8_t arg_var_flags;
  uint8_t condition_negation[12];
  uint8_t filter_skip;
  uint8_t event_flags;
  char data[25];
} EventData;

typedef struct EventExtraData
{
  int next_event_index;
  int else_event_index;
} EventExtraData;

typedef struct EventContext
{
  int event_type;
  int event_index;
  int coord_x[4];
  int coord_y[4];
  int args[7];
  char *data;
  int object_index;
} EventContext;

typedef struct MapScrollData
{
  unsigned int lock_ticks;
  int target_xpos;
  int target_ypos;
  int scroll_speed;
} MapScrollData;

typedef enum eEventBlockType
{
  EBT_GLOBAL,
  EBT_BLOCK,
  EBT_CONDITION,
  EBT_LOOP
} eEventBlockType;

enum EventFlags
{
  EVENTFLAG_AUTO_BLOCK = 1,
  EVENTFLAG_BLOCKED = 2,
  EVENTFLAG_CONDITIONS_OR = 4,
  EVENTFLAG_OBJECT_INDEX = 8,
  EVENTFLAG_SKIP_VAR = 16,
  EVENTFLAG_LIMIT_VAR = 32
};

enum EventTypes
{
  // Vanilla / General
  ET_REINFORCEMENT,
  ET_STARPORT_DELIVERY,
  ET_ALLEGIANCE,
  ET_LEAVE,
  ET_BESERK,
  ET_PLAYSOUND,
  ET_SETBUILDRATE,
  ET_SETATTACKBUILDINGRATE,
  ET_SETCASH,
  ET_SETTECH,
  ET_WIN,
  ET_LOSE,
  ET_SWITCH_MY_SIDE,
  ET_HIDE_MAP,
  ET_REVEAL,
  ET_SETTIMER,
  ET_HIDETIMER,
  ET_SHOWMESSAGE,
  ET_UNIT_SPAWN,
  ET_SET_FLAG,
  ET_UN_BLOCK_EVENT,
  ET_PLAY_MUSIC,
  ET_DAMAGE_TILES,
  ET_ADD_UNIT,
  ET_ADD_BUILDING,
  ET_ADD_BULLET,
  ET_ADD_EXPLOSION,
  ET_ADD_CRATE,
  ET_ADD_CONCRETE,
  ET_SPICE_BLOOM,
  ET_SHAKE_SCREEN,
  ET_CHANGE_VIEWPORT,
  ET_CHANGE_MAP_BLOCK,
  ET_TRANSFORM_TILES,
  ET_ADD_BUILDING_DESTRUCT,
  ET_ADD_HOMING_BULLET,
  ET_ACTIVATE_TIMER,
  ET_REMOVE_MESSAGE,
  ET_SET_MESSAGE_COLOR,
  ET_SET_TOOLTIP,
  // Side manipulation
  ET_TRANSFER_CREDITS,
  ET_SET_BUILDING_UPGRADES,
  ET_SET_STARPORT_STOCK,
  ET_SET_STARPORT_COST,
  ET_CHANGE_STARPORT_UNIT,
  ET_SHOW_SIDE_DATA,
  // AI manipulation
  ET_SET_AI_PROPERTY,
  ET_SHOW_AI_DATA,
  // Memory manipulation
  ET_SET_MEMORY_DATA,
  ET_SHOW_MEMORY_DATA,
  // Unit manipulation
  ET_DESTROY_UNIT,
  ET_DAMAGE_HEAL_UNIT,
  ET_CHANGE_UNIT_OWNER,
  ET_CHANGE_UNIT_TYPE,
  ET_SET_UNIT_FLAG,
  ET_SET_UNIT_PROPERTY,
  ET_SELECT_UNIT,
  ET_AIRLIFT_UNIT,
  ET_58,
  ET_SHOW_UNIT_DATA,
  // Building manipulation
  ET_DESTROY_BUILDING,
  ET_DAMAGE_HEAL_BUILDING,
  ET_CHANGE_BUILDING_OWNER,
  ET_CHANGE_BUILDING_TYPE,
  ET_SET_BUILDING_FLAG,
  ET_SET_BUILDING_PROPERTY,
  ET_SELECT_BUILDING,
  ET_SHOW_BUILDING_DATA,
  // Bullet manipulation
  ET_SET_BULLET_PROPERTY,
  // Explosion manipulation
  ET_SET_EXPLOSION_PROPERTY,
  // Crate manipulation
  ET_REMOVE_CRATE,
  ET_PICKUP_CRATE,
  ET_SET_CRATE_PROPERTY,
  ET_SHOW_CRATE_DATA,
  // Tile manipulation
  ET_CHANGE_TILE,
  ET_SET_TILE_ATTRIBUTE,
  ET_SET_TILE_PROPERTY,
  ET_REVEAL_TILE,
  ET_HIDE_TILE,
  ET_SHOW_TILE_DATA,
  // Orders
  ET_ORDER_UNIT_MOVE,
  ET_ORDER_DOCK_WITH_REFINERY,
  ET_ORDER_REPAIR_SELECTED_UNITS,
  ET_ORDER_REPAIR_SINGLE_UNIT,
  ET_ORDER_UNIT_ATTACK_UNIT,
  ET_ORDER_UNIT_ATTACK_BUILDING,
  ET_ORDER_UNIT_ATTACK_TILE,
  ET_ORDER_UNIT_GUARD,
  ET_ORDER_UNIT_SCATTER,
  ET_ORDER_UNIT_RETREAT,
  ET_ORDER_UNIT_DEPLOY,
  ET_ORDER_BUILDING_ATTACK_UNIT,
  ET_ORDER_BUILDING_ATTACK_BUILDING,
  ET_ORDER_BUILDING_SET_PRIMARY,
  ET_ORDER_BUILDING_REPAIR,
  ET_ORDER_BUILDING_SELL,
  ET_ORDER_STOP,
  ET_ORDER_BUILD_BUILDING_PICK,
  ET_ORDER_BUILD_BUILDING_CANCEL,
  ET_ORDER_BUILD_PLACE_BUILDING,
  ET_ORDER_BUILD_UNIT_PICK,
  ET_ORDER_BUILD_UNIT_CANCEL,
  ET_ORDER_STARPORT_PICK,
  ET_ORDER_STARPORT_UNPICK,
  ET_ORDER_STARPORT_PURCHASE,
  ET_ORDER_STARPORT_CANCEL,
  ET_ORDER_UPGRADE_PICK,
  ET_ORDER_UPGRADE_CANCEL,
  ET_ORDER_SPECIAL_WEAPON,
  ET_ORDER_BUILDING_SET_RALLY_POINT,
  // Game modifications
  ET_SET_UNIT_TEMPLATE_PROPERTY,
  ET_SET_BUILDING_TEMPLATE_PROPERTY,
  ET_SET_WEAPON_TEMPLATE_PROPERTY,
  ET_SET_EXPLOSION_TEMPLATE_PROPERTY,
  ET_SET_ARMOUR_VALUE,
  ET_SET_SPEED_VALUE,
  ET_SET_RULE,
  ET_117,
  ET_118,
  // Miscellaneous
  ET_ADD_RADAR_MARKER,
  // Variable operations
  ET_SET_VARIABLE,
  ET_GET_VARIABLE,
  ET_SET_FLOAT_VARIABLE,
  ET_CONVERT_VARIABLE,
  ET_DEBUG_VARIABLES,
  ET_GET_RANDOM_VALUE,
  ET_GET_RANDOM_COORDS,
  ET_GET_VALUE_FROM_LIST,
  ET_GET_COORDS_FROM_LIST,
  ET_GET_AREA_FROM_LIST,
  ET_GET_UNIT_COUNT,
  ET_GET_BUILDING_COUNT,
  ET_GET_BULLET_COUNT,
  ET_GET_EXPLOSION_COUNT,
  ET_GET_CRATE_COUNT,
  ET_GET_TILE_COUNT,
  ET_GET_SIDE_COUNT,
  ET_GET_SPICE_COUNT,
  ET_GET_DAMAGE_COUNT,
  ET_139,
  ET_GET_UNIT_PROPERTY,
  ET_GET_BUILDING_PROPERTY,
  ET_GET_BULLET_PROPERTY,
  ET_GET_EXPLOSION_PROPERTY,
  ET_GET_CRATE_PROPERTY,
  ET_GET_TILE_PROPERTY,
  ET_GET_SIDE_PROPERTY,
  ET_GET_AI_PROPERTY,
  ET_GET_MEMORY_DATA,
  ET_149,
  ET_GET_UNIT_TEMPLATE_PROPERTY,
  ET_GET_BUILDING_TEMPLATE_PROPERTY,
  ET_GET_WEAPON_TEMPLATE_PROPERTY,
  ET_GET_EXPLOSION_TEMPLATE_PROPERTY,
  ET_GET_ARMOUR_VALUE,
  ET_GET_SPEED_VALUE,
  ET_GET_GROUP_ID_VALUE,
  ET_157,
  ET_GET_UNIT_TYPE,
  ET_GET_BUILDING_TYPE,
  ET_GET_GAME_TICKS,
  ET_GET_MY_SIDE_ID,
  ET_GET_DIFFICULTY,
  ET_GET_RULE,
  ET_GET_DIPLOMACY,
  ET_GET_TECH,
  ET_GET_HOUSE_ID,
  ET_167,
  ET_GET_CREDITS,
  ET_GET_POWER,
  ET_GET_BUILDING_UPGRADES,
  ET_GET_STARPORT_STOCK,
  ET_GET_STARPORT_COST,
  ET_GET_STARPORT_PICK,
  ET_GET_BUILDING_QUEUE_STATE,
  ET_GET_UNIT_QUEUE_STATE,
  ET_GET_UPGRADE_QUEUE_STATE,
  ET_GET_SPICE_HARVESTED,
  ET_GET_UNITS_BUILT,
  ET_GET_BUILDINGS_BUILT,
  ET_GET_UNITS_LOST,
  ET_GET_BUILDINGS_LOST,
  ET_GET_UNITS_KILLED,
  ET_GET_BUILDINGS_KILLED,
  ET_GET_MOUSE_POSITION,
  ET_GET_KEYBOARD_MOUSE_STATE,
  ET_GET_UNIT_UNDER_CURSOR,
  ET_GET_BUILDING_UNDER_CURSOR,
  ET_GET_SIDEBAR_BUTTON_UNDER_CURSOR,
  ET_GET_GAME_INTERFACE_DATA,
  ET_GET_OBJECT_POSITION,
  ET_GET_DIRECTION,
  ET_GET_POSITION_ON_CIRCLE,
  ET_GET_NEAREST_BUILDING_TILE,
  ET_GET_DISTANCE,
  ET_CHECK_DISTANCE,
  ET_196,
  ET_197,
  ET_198,
  ET_199,
  ET_200,
  ET_201,
  ET_202,
  ET_203,
  ET_204,
  ET_205,
  ET_206,
  ET_207,
  ET_208,
  ET_209,
  ET_210,
  ET_211,
  ET_212,
  ET_213,
  ET_214,
  ET_215,
  ET_216,
  ET_217,
  ET_218,
  ET_219,
  ET_220,
  ET_221,
  ET_222,
  ET_223,
  ET_224,
  ET_225,
  ET_226,
  ET_227,
  ET_228,
  ET_229,
  ET_230,
  ET_231,
  ET_232,
  // Blocks
  ET_CALLABLE_BLOCK_START,
  ET_HOOK_BLOCK_START,
  ET_EXECUTE_BLOCK,
  ET_EXIT_FROM_BLOCK,
  // Conditional expression
  ET_IF,
  ET_ELSE_IF,
  ET_ELSE,
  // Loops
  ET_LOOP_WHILE,
  ET_LOOP_VALUES_FROM_RANGE,
  ET_LOOP_COORDS_FROM_AREA,
  ET_LOOP_VALUES_FROM_LIST,
  ET_LOOP_COORDS_FROM_LIST,
  ET_LOOP_AREAS_FROM_LIST,
  ET_LOOP_UNITS,
  ET_LOOP_BUILDINGS,
  ET_LOOP_BULLETS,
  ET_LOOP_EXPLOSIONS,
  ET_LOOP_CRATES,
  ET_LOOP_TILES,
  ET_LOOP_SIDES,
  ET_BREAK_LOOP,
  ET_CONTINUE_LOOP,
  // End
  ET_END
};

#define HOOK_TYPE_COUNT 19

enum HookTypes
{
  HOOK_SETUPMAPSTUFF,
  HOOK_KEYBOARD_MOUSE_DOWN,
  HOOK_KEYBOARD_MOUSE_UP,
  HOOK_SETMOUSECURSOR,
  HOOK_HANDLETOOLTIP,
  HOOK_PREUPDATEUNIT,
  HOOK_POSTUPDATEUNIT,
  HOOK_PREUPDATEBUILDING,
  HOOK_POSTUPDATEBUILDING,
  HOOK_PREUPDATEBULLET,
  HOOK_POSTUPDATEBULLET,
  HOOK_PREUPDATEEXPLOSION,
  HOOK_POSTUPDATEEXPLOSION,
  HOOK_GETUNITBUILDSPEEDPERCENTAGE,
  HOOK_GETBUILDINGBUILDSPEEDPERCENTAGE,
  HOOK_GETUNITCOST,
  HOOK_GETBUILDINGCOST,
  HOOK_CANUNITUSESQUARE,
  HOOK_HANDLEBUILDINGPLACEMENT
};

// Condition-related structs

typedef struct ConditionData
{
  int32_t val2; //__time_amount;
  int32_t val1; //__start_delay;
  int32_t val3; //__value;
  uint8_t coord_x[2];
  uint8_t coord_var_flags;
  uint8_t arg_var_flags;
  uint8_t coord_y[2];
  uint8_t unused1;
  uint8_t unused2;
  union
  {
    int32_t val4;
    float   float_val; //__casualties_ratio;
  };
  uint8_t side_id; //__side_id;
  uint8_t condition_type;
  uint8_t arg1; //__building_type;
  uint8_t arg2; //__unit_type_or_comparison_function;
} ConditionData;

enum ConditionTypes
{
  // Vanilla / General
  CT_BUILDINGEXISTS,
  CT_UNITEXISTS,
  CT_INTERVAL,
  CT_TIMER,
  CT_CASUALTIES,
  CT_BASEDESTROYED,
  CT_UNITSDESTROYED,
  CT_REVEALED,
  CT_CREDITS,
  CT_FLAG,
  CT_RANDOMCHANCE,
  CT_RANDOMINTERVAL,
  CT_DIPLOMACY,
  CT_DIFFICULTY,
  // Environment checking
  CT_CHECKUNITS,
  CT_CHECKBUILDINGS,
  CT_CHECKCRATES,
  CT_CHECKTILES,
  CT_SPICE_IN_AREA,
  CT_DAMAGE_IN_AREA,
  // Side related
  CT_POWER,
  CT_BUILDING_UPGRADES,
  CT_STARPORT_STOCK,
  CT_STARPORT_COST,
  CT_STARPORT_PICK,
  CT_STARPORT_DELIVERY,
  CT_26,
  CT_BUILDING_ICON,
  CT_UNIT_ICON,
  CT_UPGRADE_ICON,
  CT_SPICE_HARVESTED,
  CT_UNITS_BUILT,
  CT_BUILDINGS_BUILT,
  CT_UNITS_LOST,
  CT_BUILDINGS_LOST,
  CT_UNITS_KILLED,
  CT_BUILDINGS_KILLED,
  CT_SIDE_PROPERTY,
  // AI related
  CT_AI_PROPERTY,
  // Memory related
  CT_MEMORY_VALUE,
  // Variable related
  CT_VARIABLE_VALUE,
  CT_VARIABLE_CHANGED
};

enum ConditionFilterFlags
{
  CONDITIONFILTERFLAG_STRICT_EQUAL = 1
};

typedef struct EventVariable
{
  int value;
  int old_value;
  unsigned int ticks;
} EventVariable;

// Variables

#define MAX_EVENTS 16384
#define MAX_CONDITIONS 256
#define MAX_EVENT_VARIABLES 256

extern EventData _gEventArray[MAX_EVENTS];
extern EventExtraData gEventExtraData[MAX_EVENTS];
extern ConditionData _gConditionArray[MAX_CONDITIONS];
extern EventVariable gEventVariableArray[MAX_EVENT_VARIABLES];

extern int tick_random_value;
extern int event_hooks[HOOK_TYPE_COUNT];
extern int break_count;
extern MapScrollData map_scroll_data;

// Profiling variables

extern int profiler_executed_events_cur_tick;
extern int profiler_executed_events_total;
extern int profiler_executed_events[MAX_EVENTS + 1];
extern int profiler_filter_check_cur_tick;
extern int profiler_filter_check_total;
extern int profiler_filter_check[MAX_EVENTS + 1];
extern int profiler_lineofsight_check_cur_tick;
extern int profiler_lineofsight_check_total;

// Functions

bool EvaluateCondition(int condition_index);
bool IsStartBlockEvent(int event_index);
int FindEndMarkerForBlockEvent(int event_index);
void ExecuteEventsInRange(int min_event_index, int max_event_index, eEventBlockType block_type);
void ExecuteEventBlock(int event_index, eEventBlockType block_type);
void ExecuteEvent(int event_index);
void ExecuteEventAction(EventContext *e);
int ExecuteEventHook(int hook_type, int num_vars, int var0, int var1, int var2, int var3, int var4);
int GetVariableValueOrConst(int flags, int flag_index, int var_index_or_const);
void SetVariableValue(int event_index, int var_index, int value);
int GetVariableValue(int event_index, int var_index);
