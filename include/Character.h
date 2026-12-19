/// \brief Character specific tools
#pragma once
#include "Structs.h"
#include "oct/cJSON.h"

// Returns a new cJSON object with the statblock
cJSON *serialize_statblock(Statblock *sb);

// Fills a statblock from a given cJSON, returns false if it fails
bool deserialize_statblock(cJSON *serial, Statblock *out);

// Sets sb to a minimal statblock
void base_statblock(Statblock *sb);

// Sets sb to a random statblock, obeying stat allocation rules
void random_statblock(Statblock *sb);

// Prints a statblock to the console
void print_statblock(Statblock *s);

// Does the boilerplatey stuff setting up a texture
void info_set_texture(ObjectInfo *info, Oct_Texture tex);

// Does the boilerplatey stuff setting up a sprite
void info_set_sprite(ObjectInfo *info, Oct_Sprite sprite);

// Does the boilerplatey stuff setting up a layered sprite
void info_set_random_sprite_layers(ObjectInfo *info);
void info_setup_sprite_layers(ObjectInfo *info);

// Draws trait icons for each trait specified (holy and occult are always drawn)
void traits_draw(Traits *traits, const Oct_Vec2 position, bool attack_traits, bool character_traits);

// Returns a pointer to the skill pip in the stat block for the given base stat and skill index
int32_t *get_skill_pip(Statblock *s, int32_t base_stat_index, int32_t skill_index);

// Returns skill name given the base stat and skill index
const char *get_skill_name(int32_t base_stat_index, int32_t skill_index);

// Does boilerplate to create a character in place, callers problem to make sure the position is free
void character_create(Statblock *starting_stats, Position position, Character *out);

// Gets a DC for a given base stat
int32_t statblock_get_dc(int32_t base_stat);

// Draws a character wherever specified
void character_draw(Character *c, Oct_Vec2 position, float alpha);

// Returns the current statblock for a character (initial stats + bonus)
void character_get_current_stats(Character *c, Statblock *out);

// Returns the actual maximum hp for a character
int32_t character_max_hp(Character *c);

// Returns the actual maximum mana for a character
int32_t character_max_mana(Character *c);

// Returns the actual movement score for a character
int32_t character_movement(Character *c);

// Returns the actual crit chance for a character
int32_t character_crit_chance(Character *c);

// Returns false if the character is dead
bool character_is_alive(Character *c);

// Returns actual damage taken
int32_t character_take_damage(Character *c, int32_t damage, Traits *source_traits, Character *attacker);

// Returns actual amount healed
int32_t character_heal(Character *c, int32_t healing);

// Returns actual evade pips
int32_t character_evade_pips(Character *c);

// Moves a character (including the visual portion and not just the logic). Returns false if the character can't move
bool character_move(Character *c, const Position new_position);

// Returns the base pips and dc associated with an attack, before the target's traits are factored into it.
// For instance, with a basic sword, this would return your "blades" stat as pips and martial DC.
void character_get_attack_base_stats(Character *c, const Traits *attack_traits, int32_t *out_pips, int32_t *out_dc);

// Takes an attacking character, a set of traits belonging to the target, and returns the pips that will
// be rolled on the attack as well as the DC for the attack.
AttackFavour character_get_attack_stats(Character *c, const Traits *attack_traits, Position target_position, const Traits *target_traits, int32_t *out_pips, int32_t *out_dc);

// Attempts an attack, returning true if it lands. See character_get_attack_stats to get the rolls involved
// out_bonus_damage is the difference between the result and dc in the event of a successful role, otherwise its set to 0
bool character_attempt_attack(Character *c, const Traits *attack_traits, Character *rcvr, int32_t base_attack_damage);

// Processes character turn, actions are determined by environment and traits
void character_take_turn(Character *c);

// Process all alarms on a character -- call this once per turn
void character_process_alarms(Character *c);

// Takes into account line of sight and traits that might ignore it in some cases
bool character_is_aware_of_other_character(Character *c, Character *other, bool consider_aggro_range);
