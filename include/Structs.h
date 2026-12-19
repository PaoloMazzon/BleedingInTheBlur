/// \brief All the structs and other related datatypes in the game
#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <oct/Octarine.h>
#include "Constants.h"

#ifndef nullptr
#define nullptr NULL
#endif // nullptr

// Types
typedef struct Character_s Character;
typedef struct Traits_s Traits;
typedef bool (*AlarmCallback)(Character *);
typedef bool (*AlarmTurnCallback)(Character *, int32_t); // false means cancel the alarm
typedef bool (*ItemEnterInventoryCallback)(Character *);
typedef bool (*ItemExitInventoryCallback)(Character *);
typedef bool (*ItemUseCallback)(Character *);
typedef bool (*ItemGetTraitsCallback)(Character *, Traits *, int32_t *);
typedef void (*MenuOptionDrawCallback)(Oct_Vec2, int32_t index);
typedef void (*MenuOptionChangeCallback)(int32_t index);
typedef int32_t Position[2];
typedef int32_t IntRange[2];

// These are a combination of an index into the popup stack and the generation of the popup
typedef uint64_t PopupWeaponSelectPointer;
typedef uint64_t PopupConfirmPointer;
typedef uint64_t PopupItemSelectPointer;
typedef uint64_t PopupInputPointer;

// Stats are a mess, just collapse them in your editor
typedef struct Statblock_s {
    // Base stats can be accessed via their name or base_stat[BASE_STAT_TYPE_*]
    union {
        struct {
            int32_t grit;
            int32_t learning;
            int32_t wits;
            int32_t martial;
        };
        int32_t base_stats[4];
    };

    // Same for derivative stats
    union {
        struct {
            int32_t suffer;
            int32_t healing;
            int32_t deaths_door;
            int32_t attrition;
        };
        int32_t grit_stats[4];
    };

    union {
        struct {
            int32_t occult;
            int32_t herbalism;
            int32_t tactics;
            int32_t cartography;
        };
        int32_t learning_stats[4];
    };

    union {
        struct {
            int32_t perception;
            int32_t escape;
            int32_t deception;
            int32_t trapping;
        };
        int32_t wits_stats[4];
    };

    union {
        struct {
            int32_t blades;
            int32_t marksman;
            int32_t grappler;
            int32_t evade;
        };
        int32_t martial_stats[4];
    };
} Statblock;
typedef enum {
    BASE_STAT_TYPE_GRIT     = 0,
    BASE_STAT_TYPE_LEARNING = 1,
    BASE_STAT_TYPE_WITS     = 2,
    BASE_STAT_TYPE_MARTIAL  = 3,
    BASE_STAT_TYPE_MAX      = 4
} BaseStatType;
typedef enum {
    GRIT_STAT_TYPE_SUFFER      = 0,
    GRIT_STAT_TYPE_HEALING     = 1,
    GRIT_STAT_TYPE_DEATHS_DOOR = 2,
    GRIT_STAT_TYPE_ATTRITION   = 3,
    GRIT_STAT_TYPE_MAX         = 4
} GritStatType;
typedef enum {
    LEARNING_STAT_TYPE_OCCULT      = 0,
    LEARNING_STAT_TYPE_HERBALISM   = 1,
    LEARNING_STAT_TYPE_TACTICS     = 2,
    LEARNING_STAT_TYPE_CARTOGRAPHY = 3,
    LEARNING_STAT_TYPE_MAX         = 4
} LearningStatType;
typedef enum {
    WITS_STAT_TYPE_PERCEPTION = 0,
    WITS_STAT_TYPE_ESCAPE     = 1,
    WITS_STAT_TYPE_DECEPTION  = 2,
    WITS_STAT_TYPE_TRAPPING   = 3,
    WITS_STAT_TYPE_MAX        = 4
} WitsStatType;
typedef enum {
    MARTIAL_STAT_TYPE_BLADES   = 0,
    MARTIAL_STAT_TYPE_MARKSMAN = 1,
    MARTIAL_STAT_TYPE_GRAPPLER = 2,
    MARTIAL_STAT_TYPE_EVADE    = 3,
    MARTIAL_STAT_TYPE_MAX      = 4
} MartialStatType;
typedef enum {
    LEVEL_INDEX_MENU        = 0,
    LEVEL_INDEX_FLOOR_1     = 1,
    LEVEL_INDEX_FLOOR_2     = 2,
    LEVEL_INDEX_FLOOR_3     = 3,
    LEVEL_INDEX_FLOOR_4     = 4,
    LEVEL_INDEX_FLOOR_5     = 5,
    LEVEL_INDEX_FLOOR_FINAL = 6,
    LEVEL_INDEX_QUIT        = 7, // quit the game
    LEVEL_INDEX_NONE        = 8, // transition with no target
} LevelIndex;
typedef enum {
    DRAWN_TYPE_TEXTURE   = 0,
    DRAWN_TYPE_SPRITE    = 1,
    DRAWN_TYPE_CHARACTER = 2, // mix and match character
} DrawnType;
typedef enum {
    TILE_CONTENTS_TYPE_NONE      = 0,
    TILE_CONTENTS_TYPE_CHARACTER = 1, // characters can not exist in the same tile as walls
    TILE_CONTENTS_TYPE_WALL      = 2, // can also be a door, opening a door sets the tile type to none
    TILE_CONTENTS_TYPE_LOW_WALL  = 3, // something that arrows and the like can go over
} TileContentsType;
typedef enum {
    TILE_EXTRA_CONTENTS_TYPE_NONE   = 0, // nothing on the ground here
    TILE_EXTRA_CONTENTS_TYPE_ITEM   = 1, // item crate on the ground
    TILE_EXTRA_CONTENTS_TYPE_WEAPON = 2, // weapon crate on the ground
    TILE_EXTRA_CONTENTS_TYPE_STAIRS = 3, // stairs to the next floor
} TileExtraContentsType;
typedef enum {
    WEAPON_TYPE_NONE     = 0,
    WEAPON_TYPE_SWORD    = 1,
    WEAPON_TYPE_SPEAR    = 2,
    WEAPON_TYPE_BOW      = 3,
    WEAPON_TYPE_CROSSBOW = 4,
    WEAPON_TYPE_DAGGER   = 5,
    WEAPON_TYPE_OTHER    = 6, // Things like monster claws
    WEAPON_TYPE_MAX      = 6,
} WeaponType;
typedef enum {
    RARITY_COMMON   = 0,
    RARITY_UNCOMMON = 1,
    RARITY_RARE     = 2,
    RARITY_MYTHIC   = 3,
    RARITY_MAX      = 4,
} Rarity;
typedef enum {
    ATTACK_FAVOUR_NEUTRAL = 0, // no change to pips
    ATTACK_FAVOUR_GOOD    = 1, // the circumstances result in extra pips
    ATTACK_FAVOUR_BAD     = 2, // the circumstances result in fewer pips
} AttackFavour;
typedef enum {
    TILE_VISIBILITY_NOT_VISIBLE       = 0,
    TILE_VISIBILITY_PARTIALLY_VISIBLE = 1, // player saw it recently
    TILE_VISIBILITY_FULLY_VISIBLE     = 2, // player currently sees it
} TileVisibility;
typedef enum {
    SCALE_MODE_INTEGER      = 0, // Integer scaling
    SCALE_MODE_ASPECT_RATIO = 1, // Maintain aspect ratio
    SCALE_MODE_STRETCH      = 2, // Stretch to fit the screen
    SCALE_MODE_MAX          = 3,
} ScaleMode;
typedef enum {
    ITEM_TYPE_NONE          = 0, // not a valid item
    ITEM_TYPE_POTION        = 1, // some sort of potion, could be garbage
    ITEM_TYPE_ATTACK_SPELL  = 2, // spell with x charges, the use ability is used by attack view to initiate the spell
    ITEM_TYPE_UTILITY_SPELL = 3, // spell that doesn't require a target, basically
    ITEM_TYPE_USABLE        = 4, // usable item with x charges
} ItemType;
typedef enum {
    ANIMATION_SPEED_NONE   = 0, // (almost) no animations for combat
    ANIMATION_SPEED_FULL   = 1, // intended animation speed
    ANIMATION_SPEED_FAST   = 2, // faster than intended animation speed
    ANIMATION_SPEED_FASTER = 3, // fastest without disappearing completely
    ANIMATION_SPEED_MAX    = 4,
} AnimationSpeed;
typedef enum {
    MENU_OPTION_TYPE_SELECT           = 0, // Clicking it immediately produces its effect
    MENU_OPTION_TYPE_CYCLE_HORIZONTAL = 1, // Clicking lets the user cycle left and right
    MENU_OPTION_TYPE_CYCLE_INFINITE   = 2, // Clicking lets the user move the index by +/- 1
} MenuOptionType;

// These should all be bools
struct Traits_s {
    struct {
        bool melee; // melee attack
        bool ranged; // ranged attack
        bool blade; // bladed weapon
        bool improvised; // improvised attack
        bool heavy; // better against lazy, might apply crushed hand status effect that reduces marksman
        bool intricate; // this attack is not simple, ie it uses character's learning dc
        bool rusted; // might hurt the attacker (25%)
        bool vengeful; // +1D against characters that just attacked you
        bool lightning; // attack involves lightning magic
        bool fire; // attack involves fire magic
        bool blood; // attack involves blood magic
        bool blur; // attacks get +2D but deal 2 damage to wielder
        bool precise; // for ranged attacks, -1 if the target is only 1 away (+1 if 3 or more away), for melee +1 if the target is within 1
        bool withering; // damage taken impacts max hp
        bool exploit; // all attacks get -1 but all bonuses (good and bad) are 2x
    } Attack; // traits for attacks/weapons

    struct {
        bool human;
        bool undying; // doesn't die
        bool hostile; // attacks the player
        bool lazy; // will only pursue the player if the player is close
        bool nimble; // good against ranged
        bool scared; // runs away if aggro'd
        bool abyssal; // -1D to hit an abyssal creature near death
        bool dumb; // -1D against blood magic, 25% change to get -1D
        bool wet; // -1D against lightning magic
        bool friendly; // attacks non-player characters
        bool berserker; // attacks whoever is nearest
        bool sleeping; // doing nothing until something happens
        bool blood_thirsty; // health on kills
        bool sharp; // can "hear" (see) through walls up to 3 blocks away
        bool haunted; // passes through walls                                        NOT IMPLEMENTED
        bool soul_bind; // always knows where the player is (usually for friendlies) NOT IMPLEMENTED
    } Character; // traits for characters

    // Traits that can be either
    bool occult;
    bool holy;
};

// A selectable option in a menu
typedef struct MenuOption_s {
    MenuOptionType type;
    uint64_t id;
    Oct_Vec2 drawn_position; // position to draw this element
    Oct_Vec2 tween_position; // where this will actually be drawn
    const char *name; // name that will be drawn at drawn_position
    int32_t index; // if the option can be cycled this will be the value thats cycling
    int32_t max_index; // maximum value of index + 1
    MenuOptionDrawCallback draw_callback; // for drawing additional things other than the text
    MenuOptionChangeCallback change_callback; // called whenever the option is cycled or selected. index is invalid if its not cycling, its in the range [0, max_index) if its cycling and either -1 or +1 if its infinitely cycling
    float bounce_amount; // for tweening when cycling
} MenuOption;

// A tab in a menu, can be cycled between
typedef struct MenuSystemTab_s {
    MenuOption menu_options[MAX_MENU_ELEMENTS];
    int32_t menu_option_count;
    int32_t menu_grid[MAX_MENU_ELEMENTS]; // 2-d array of indices into menu_options for the purpose of user navigation
    Position cursor_pos;
    bool selected_current_option; // if its a cycling option they can lock the cursor
} MenuSystemTab;

// Top-level menuing system
// This is slightly convoluted. You will specify menu_options by appending to the menu_options list then in menu_grid
// you will point to specific indices into menu_options so the menu knows how to let the user navigate with the arrow keys.
typedef struct MenuSystem_s {
    MenuSystemTab *tabs;
    int32_t tab_count;
    int32_t current_tab;
} MenuSystem;

// These are countdowns, above 0 means its active this turn
typedef struct StatusEffects_s {
    int32_t grappled; // can't move, attackers get +1D
    int32_t poisoned; // damage each turn
} StatusEffects;

// For accessing sprite layers in a Sprite_s
typedef enum {
    SPRITE_LAYER_BODY      = 0,
    SPRITE_LAYER_SHOES     = 1,
    SPRITE_LAYER_PANTS     = 2,
    SPRITE_LAYER_SHIRT     = 3,
    SPRITE_LAYER_HEAD      = 4,
    SPRITE_LAYER_ACCESSORY = 5,
} SpriteLayer;

// Anything drawn as an object, could be a texture sprite or some weird shit
typedef struct Sprite_s {
    DrawnType drawn_type;
    union {
        struct {
            Oct_Sprite sprite;
            Oct_SpriteInstance sprite_instance;
        };
        struct {
            int32_t layers[MAX_SPRITE_LAYERS]; // indexes into g_game.layers
            int32_t layer_colours[MAX_SPRITE_LAYERS]; // indexes into g_game.layer_colours
            Oct_SpriteInstance layers_instance; // they should all have identical frame counts and sizes and all that
        };
        Oct_Texture texture;
    };
} Sprite;

// Information about any in-game object, like sprite and name and traits
typedef struct ObjectInfo_s {
    // Every object has a name
    const char *name;

    // For Octarine interpolation
    uint64_t id;

    Sprite sprite;

    // To easily lerp characters/items to where they should be
    Oct_Vec2 target_position;
    Oct_Vec2 actual_position;
    float rotation;
    float scale_x;
    float facing_direction;
    float actual_alpha; // for fading in and out when visible/not visible

    // These matter for skills and items and other things
    Traits traits;
} ObjectInfo;

// Something like a wall or door or trap
typedef struct Tile_s {
    bool door;
    bool door_open; // only applies if its a door
    bool room_edge;
    bool room_floor;
} Tile;

typedef struct Item_s {
    ObjectInfo info;
    bool identified; // if the player successfully identified it
    const char *real_name; // what the player sees if they identify it
    ItemType type;
    int32_t mana_requirement;
    int32_t charges;
    int32_t charges_remaining;
    ItemEnterInventoryCallback enter_inventory_callback;
    ItemExitInventoryCallback exit_inventory_callback;
    ItemUseCallback use_callback;
    ItemGetTraitsCallback get_traits_callback; // for spell attacks to determine their attack stats

} Item;

// Decoration in the level
typedef struct Prop_s {
    bool active;
    Position pos; // top left, since props are 16x16
    int32_t prop_index;
} Prop;

// For keeping track of time (in terms of frames)
typedef struct Timer_s {
    int32_t start_frame;
    int32_t end_frame;
} Timer;

typedef struct Alarm_s {
    int32_t turns_left;
    Oct_Texture icon; // icon for this particular status
    AlarmTurnCallback turn_callback; // Called each turn
    AlarmCallback callback;
} Alarm;

typedef struct Weapon_s {
    ObjectInfo info;
    Oct_Texture icon;
    WeaponType type;
    Statblock bonus_stats;
    int32_t damage;
    int32_t range;
} Weapon;

typedef struct LevelGenerationParameters_s {
    IntRange level_size;
    IntRange room_min_size;
    IntRange room_max_size;
    IntRange start_room_size;
    IntRange room_count;
    IntRange extra_hallways;
} LevelGenerationParameters;

// A character in the game
struct Character_s {
    ObjectInfo info;
    Position pos;
    Statblock initial_statblock; // this should never change
    Statblock bonus_statblock; // additive to base
    Alarm alarms[MAX_ALARMS];
    Item items[INVENTORY_SIZE];
    StatusEffects status_effects; // status effects are decremented every turn
    int32_t aggro_range;
    int32_t aggro_timer; // how many turns since a character last attacked them
    Character *aggrod_character; // who attacked them
    int32_t deaths_door_cooldown; // cant happen ad nauseam

    // Weapons
    union {
        struct {
            Weapon starting_weapon;
            Weapon soul_bound_weapon;
        };
        Weapon weapons[2];
    };
    int32_t active_weapon;

    // At 100 the character gets an extra turn
    int32_t cumulative_movement;

    // The base values are not recorded as they are derived from the current stat block
    int32_t bonus_movement; // raw 0-100
    int32_t bonus_crit_chance; // 1 = 1%, additive not multiplicative
    int32_t bonus_max_hp;
    int32_t bonus_max_mana;

    // Max hp and mana are derived from the current statblock
    int32_t current_hp;
    int32_t current_mana;

    // Timer to control when the character can start facing another way after attacking
    Timer face_away_timer;

    // Characters can only benefit/use from their selected item
    int32_t selected_item;
    float actual_selected; // for tweening
};

// Configurable game options
typedef struct Options_s {
    float music_volume; // normalized 0-1
    float sfx_volume; // normalized 0-1
    AnimationSpeed animation_speed;
    bool auto_pick_up_item; // pick up items without asking when there is free inventory space
    bool animate_enemy_movement; // should the camera look at enemies when they are close by
    bool fullscreen;
    ScaleMode scale_mode;
    bool enable_debug_logs;
    Statblock last_stats;
} Options;

// Things that can be on a tile in the dungeon
typedef struct TileContents_s {
    TileContentsType type;
    TileExtraContentsType extra_contents_type;
    union {
        Character *character;
        // this is considered the valid one if tile type is none
        Tile tile; // tiles are owned by the TileContents they reside in
    };
    union {
        Item *item;
        Weapon *weapon;
    };
} TileContents;

typedef struct Label_s {
    const char *label;
    Oct_Vec2 position;
    bool needs_to_be_freed;
    int32_t max_ticks;
    int32_t ticks_remaining;
    Oct_Colour colour;
    bool dice_font;
} Label;

typedef enum {
    INPUT_LEFT  = 1,
    INPUT_RIGHT = 2,
    INPUT_UP    = 3,
    INPUT_DOWN  = 4,
    INPUT_MAX   = 5,
} Input;

typedef struct InputIndividualState_s {
    Oct_Key key_bind;
    Oct_GamepadButton button_bind;
    bool active;
    float last_press;
} InputIndividualState;

typedef struct InputState_s {
    InputIndividualState *inputs;
    float hold_delay;
} InputState;

typedef enum {
    POPUP_TYPE_WEAPON_SELECT = 0,
    POPUP_TYPE_ITEM_SELECT   = 1,
    POPUP_TYPE_MESSAGE       = 2,
    POPUP_TYPE_TEXT_INPUT    = 3,
    POPUP_TYPE_TEXT_CONFIRM  = 4,
} PopupType;

// Pop-up like an input dialogue or dice rolling
typedef struct Popup_s {
    PopupType type;

    // Generation is incremented when the value is grabbed. value_available is set to true
    // when the value is made ready (dice finish rolling for example), and it is set to
    // false when the user grabs a value out of it. This means that the value grabbing function
    // can be absolutely sure the value coming out of the popup belongs to it, and popups
    // are only reused once value_available is false again.
    uint32_t generation;
    bool value_available;

    // For tweening
    float alpha;

    union {
        struct {
            Weapon *weapon;
            bool selected_yes;
            Oct_Vec2 actual_pointer_pos;
            float actual_pointer_rotation;
        } Weapon;
        struct {
            Item *item;
            int32_t index;
            float actual_pointer_x;
            PopupConfirmPointer confirm_pointer; // for dropping old items
        } Item;
        struct {
            const char *message;
            bool needs_to_be_freed;
        } Message;
        struct {
            const char *message;
            Oct_Colour c;
            Oct_Vec2 cursor_position;
            bool yes;
            bool needs_to_be_freed;
        } Confirm;
        struct {
            const char *message;
            bool needs_to_be_freed;
            char user_input[MAX_USER_INPUT_SIZE];
        } TextInput;
    };
} Popup;

// Information for the level to track the player's attack view
typedef struct AttackView_s {
    Position attack_cursor;
    Oct_Vec2 cursor_real_pos; // for tweening
    Item *spell; // if this is non-null, the attack is a weapon attack. Otherwise, it is a spell attack and the item use function will be used to initiate the attack
} AttackView;

// Type of level transitions
typedef enum {
    TRANSITION_TYPE_FADE_IN  = 0,
    TRANSITION_TYPE_FADE_OUT = 1,
} TransitionType;

// Level transitions
typedef struct TransitionState_s {
    TransitionType type;
    LevelIndex next_level; // level we're going to
    int32_t start_frame;   // frame the transition was requested
    int32_t duration;      // duration requested in frames
    bool in_transition;    // if there is an active transition right now
} TransitionState;

// Different tabs the player can be in while in the in-game menu
typedef enum {
    MENU_TAB_STATS   = 0,
    MENU_TAB_ITEMS   = 1,
    MENU_TAB_WEAPONS = 2,
    MENU_TAB_OPTIONS = 3,
    MENU_TAB_MAX     = 4,
} MenuTab;

// Information for the menu state
typedef struct LevelMenu_s {
    MenuTab tab;
    float real_y; // for tweening
    PopupConfirmPointer confirm_pointer;
    int32_t cursor_x;
    int32_t cursor_y;
    float cursor_real_x;
    float cursor_real_y;
} LevelMenu;

typedef enum {
    ATTACK_ANIMATION_TYPE_MELEE  = 0, // general melee attack
    ATTACK_ANIMATION_TYPE_RANGED = 1, // general ranged attack, uses a projectile
} AttackAnimationType;

typedef enum {
    // Player may move, pause, trigger the attack view, attack an adjacent tile, or pass
    LEVEL_STATE_PLAYER_INTERACTION = 0,

    // Player is browsing their inventory
    LEVEL_STATE_PLAYER_INVENTORY = 1,

    // Player is browsing their stats
    LEVEL_STATE_PLAYER_MENU = 2,

    // Player may select a spell then move to the attack view
    LEVEL_STATE_PLAYER_SPELLS = 3,

    // Player is in attack view and may choose a tile within range to attack with a weapon or spell
    LEVEL_STATE_PLAYER_ATTACK = 4,

    // Enemies will take their turns sequentially, also has a brief pause at the start to allow player's turn to unwind
    LEVEL_STATE_ENEMY_TURN = 5,

    // Player is dead and may return to menu
    LEVEL_STATE_PLAYER_DEATH = 6,
} LevelState;

// Levels are a state machine where the state is stored in state
// HOWEVER. If there is something in the popup stack then that takes priority
// until the popup stack is empty
typedef struct Level_s {
    // Array of tile contents representing the whole level grid, size is width * height
    TileContents *tiles;
    int32_t level_width;
    int32_t level_height;

    LevelMenu menu;

    // Current state of the level, user interaction and phases are FSM
    LevelState state;
    Popup popup_stack[MAX_POPUP_STACK]; // there can be multiple in a row
    int32_t popup_stack_pointer;
    AttackView attack_view;
    Position *spawn_points; // spaces things can safely be spawned
    int32_t spawn_points_count; // current count of spawn points, size is effectively redundant

    // For drawing
    Oct_Tilemap tilemap;
    Oct_Tilemap decorations; // drawn above tilemap
    bool stats_toggle; // toggle for drawing player stats
    Oct_Texture level_tex;
    int32_t *tile_visibilities; // keeping track of what the player is aware of
    int32_t *tile_visibilities_turn; // keeping track of what the player is looking at

    Character characters[MAX_CHARACTERS];
    Item items[MAX_ITEMS];
    Weapon weapons[MAX_ITEMS];
    Label labels[MAX_LABELS];
    Prop props[MAX_PROPS];

    // For the player to sense characters through walls
    Character *known_character_locations[MAX_CHARACTERS];
    int32_t known_character_location_count;

    // If the player does something, and it isn't an extra turn, the world gets a turn
    bool world_turn;
    bool enemy_turn_can_uptick_turn;
    Timer enemy_move_timer; // for showing enemies in range moving
    Timer enemy_delayed_turn_timer; // to let the camera pan over before taking the turn
    int32_t turn; // amount of turns that have taken place this level
    int32_t enemy_turn;

    // For attack animations
    struct {
        int32_t damage;
        bool successful;
        Timer animation_timer;
        AttackAnimationType attack_animation_type;
        Oct_Texture tex; // projectile texture
        Character *attacker;
        Character *receiver; // may be null for some animations
        Position target_tile;
        Traits traits; // traits associated with the attack
        char buffer[MAX_BUFFER_LENGTH + 1];

        // Ranged specific
        Oct_Vec2 projectile_position;
        Oct_Vec2 projectile_velocity;
        float projectile_rotation;
        float percent_time_before_fadeout;
    } Attack;

    // For showing the player's item bar popup
    Timer player_item_bar_popup_timer;
    float player_item_bar_actual_y; // for tweening

    // For displaying enemy information
    Timer enemy_display_timer;
    Character *enemy_displayed;
    float actual_displayed_health; // for tweening

    // Player popup management
    PopupWeaponSelectPointer weapon_popup;
    PopupItemSelectPointer item_popup;

    // For general transitions to death or other levels
    float death_screen_real_y;
    PopupConfirmPointer confirm_go_to_next_floor_pointer;
} Level;

typedef struct Game_s {
    Oct_AssetBundle assets;
    Oct_Allocator allocator;
    Oct_Texture backbuffer; // for drawing upscaled
    Oct_Camera world_camera; // in-game-world camera
    Oct_Camera ui_camera; // ui camera (it'll be virtual screen size)
    Oct_Camera render_camera; // for the final backbuffer
    Options options;
    InputState input_state;
    TransitionState level_transitions;

    // Level in the dungeon
    Level current_level;
    LevelIndex level_index;

    // Where the camera is looking
    Position camera_center;
    float zoom; // usually 1

    // Single source of truth for the player, everything else is a reference to this
    Character player;

    // For customizable characters
    Oct_Colour layer_colours[MAX_COLOURS];
    Oct_Sprite *layers_sprites[MAX_SPRITE_LAYERS];
    int32_t layer_sprite_counts[MAX_SPRITE_LAYERS];

    int32_t frame; // increments 1x per frame
} Game;
