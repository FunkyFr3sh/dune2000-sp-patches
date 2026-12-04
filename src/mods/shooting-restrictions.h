extern const int restrictions_check[32];

bool CanTargetBeAttacked(int source_xpos, int source_ypos, int target_xpos, int target_ypos, int primary_weapon_type, int secondary_weapon_type, int air_target);
char Ext__NewBestBullet(char primary_weapon, char secondary_weapon, int priority, int source_xpos, int source_ypos, int target_xpos, int target_ypos, char enemy_side_id, short enemy_index, char enemy_object_type);
void ShootFromWeapon(int bullet_type, int firer_side_id, int firer_index, int firer_xpos, int firer_ypos, int target_side_id, int target_index, int target_xpos, int target_ypos, int direction, bool double_shot, int shoot_xoffset, int shoot_yoffset, int shoot_offset, int shoot_angle, int muzzle_flash_explosion_type, int muzzle_flash_ypos);
